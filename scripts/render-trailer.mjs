// Renders assets/directory/trailer.webm from assets/src/render.html#trailer. The Calcite plugin
// directory takes only WebM trailers. Needs Node 22 or later, ffmpeg with VP9, the internet for the
// fonts, and Chrome, Chromium or Edge: BROWSER points at one that isn't found.
//
//   node scripts/render-trailer.mjs
//
// The page draws any second of the trailer with window.frame(t), so four browsers each draw a part
// of it, and ffmpeg joins the parts.
import { spawn, spawnSync } from "node:child_process";
import { existsSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join, resolve } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

const root = resolve(fileURLToPath(import.meta.url), "../..");
const page = pathToFileURL(join(root, "assets/src/render.html")).href + "#trailer";
const out = join(root, "assets/directory/trailer.webm");
const FPS = 30, PARTS = 4;

const browser = process.env.BROWSER ?? [
  "/usr/bin/google-chrome", "/usr/bin/chromium", "/usr/bin/chromium-browser",
  "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
  "C:/Program Files/Google/Chrome/Application/chrome.exe",
  "C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe",
].find(existsSync);
if (!browser) { console.error("render-trailer.mjs: no Chrome, Chromium or Edge found; set BROWSER"); process.exit(1); }

const work = mkdtempSync(join(tmpdir(), "calcentials-trailer-"));
const sleep = (ms) => new Promise((done) => setTimeout(done, ms));

// A browser with the trailer open. `run` evaluates an expression in it.
async function open(n) {
  const profile = join(work, `profile-${n}`), port = join(profile, "DevToolsActivePort");
  const chrome = spawn(browser, ["--headless", "--disable-gpu", "--no-first-run", "--hide-scrollbars", "--disable-lcd-text", "--remote-debugging-port=0", `--user-data-dir=${profile}`, "about:blank"], { stdio: "ignore" });
  const gone = new Promise((done) => chrome.on("exit", done));
  for (let i = 0; i < 100 && !existsSync(port); i++) await sleep(100);
  await sleep(200);
  const [number, path] = readFileSync(port, "utf8").trim().split("\n");
  const socket = new WebSocket(`ws://127.0.0.1:${number}${path}`);
  await new Promise((done) => { socket.onopen = done; });
  let last = 0;
  const waiting = new Map();
  socket.onmessage = (e) => { const m = JSON.parse(e.data); waiting.get(m.id)?.(m.result); waiting.delete(m.id); };
  const send = (method, params = {}, sessionId) => new Promise((done) => { waiting.set(++last, done); socket.send(JSON.stringify({ id: last, method, params, sessionId })); });
  const { targetId } = await send("Target.createTarget", { url: "about:blank" });
  const { sessionId } = await send("Target.attachToTarget", { targetId, flatten: true });
  await send("Emulation.setDeviceMetricsOverride", { width: 1920, height: 1080, deviceScaleFactor: 1, mobile: false }, sessionId);
  await send("Page.navigate", { url: page }, sessionId);
  const run = async (expression) => (await send("Runtime.evaluate", { expression, awaitPromise: true }, sessionId))?.result?.value;
  for (let i = 0; i < 300 && (await run("document.title")) !== "ready"; i++) await sleep(100);
  return {
    run,
    shot: async () => Buffer.from((await send("Page.captureScreenshot", { format: "png", optimizeForSpeed: true }, sessionId)).data, "base64"),
    close: async () => {
      // On Windows, `kill` leaves the browser's child processes, which hold its profile.
      if (process.platform === "win32") spawnSync("taskkill", ["/pid", String(chrome.pid), "/t", "/f"]);
      else { await Promise.race([send("Browser.close"), sleep(2000)]); chrome.kill(); }
      await Promise.race([gone, sleep(5000)]);
    },
  };
}

async function part(n) {
  const tab = await open(n), frames = Math.round((await tab.run("window.LENGTH")) * FPS);
  const from = Math.round((frames * n) / PARTS), to = Math.round((frames * (n + 1)) / PARTS), file = join(work, `${n}.webm`);
  const ffmpeg = spawn("ffmpeg", ["-v", "error", "-y", "-f", "image2pipe", "-framerate", String(FPS), "-c:v", "png", "-i", "-", "-vf", "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709",
    "-c:v", "libvpx-vp9", "-crf", "20", "-b:v", "0", "-deadline", "good", "-cpu-used", "4", "-row-mt", "1", "-tune-content", "screen", file], { stdio: ["pipe", "inherit", "inherit"] });
  for (let i = from; i < to; i++) {
    await tab.run(`window.frame(${i / FPS})`);
    if (!ffmpeg.stdin.write(await tab.shot())) await new Promise((done) => ffmpeg.stdin.once("drain", done));
  }
  ffmpeg.stdin.end();
  const code = await new Promise((done) => ffmpeg.on("close", done));
  await tab.close();
  if (code !== 0) throw new Error(`ffmpeg stopped with ${code}`);
}

try {
  await Promise.all(Array.from({ length: PARTS }, (_, n) => part(n)));
  writeFileSync(join(work, "parts.txt"), Array.from({ length: PARTS }, (_, n) => `file '${n}.webm'\n`).join(""));
  const joined = spawnSync("ffmpeg", ["-v", "error", "-y", "-f", "concat", "-safe", "0", "-i", join(work, "parts.txt"), "-c", "copy", out], { stdio: "inherit" });
  if (joined.status !== 0) throw new Error("ffmpeg couldn't join the parts");
  console.log("assets/directory/trailer.webm");
} finally {
  // Windows can take a few seconds to let go of the browsers' files.
  for (let tries = 1; existsSync(work); tries++) {
    try { rmSync(work, { recursive: true, force: true }); } catch (e) { if (tries === 40) throw e; await sleep(250); }
  }
}
process.exit(0);
