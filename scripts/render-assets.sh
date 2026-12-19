#!/bin/sh
# Renders the images in assets/ from assets/src/render.html with a headless Chrome, Chromium or
# Edge. Needs the internet for the fonts (Bricolage Grotesque and DM Mono, from Google Fonts).
#
#   sh scripts/render-assets.sh
#
# BROWSER points at a browser where none is found.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"

find_browser() {
    if [ -n "${BROWSER:-}" ]; then echo "$BROWSER"; return; fi
    for b in google-chrome chromium chromium-browser microsoft-edge \
        "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" \
        "/c/Program Files/Google/Chrome/Application/chrome.exe" \
        "/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe"; do
        if command -v "$b" > /dev/null 2>&1 || [ -x "$b" ]; then echo "$b"; return; fi
    done
    echo "render-assets.sh: no Chrome, Chromium or Edge found; set BROWSER" >&2
    exit 1
}
browser=$(find_browser)

# Paths as the browser wants them: Windows paths under Git Bash.
native() { if command -v cygpath > /dev/null; then cygpath -w "$1"; else echo "$1"; fi; }
page="file:///$(native "$root/assets/src/render.html" | sed 's#\\#/#g; s#^/##')"
profile=$(mktemp -d)
trap 'rm -rf "$profile"' EXIT

# render NAME WIDTH HEIGHT SCALE FILE
render() {
    "$browser" --headless --disable-gpu --no-first-run --hide-scrollbars \
        --user-data-dir="$(native "$profile")" --default-background-color=00000000 \
        --force-device-scale-factor="$4" --window-size="$2,$3" --virtual-time-budget=10000 \
        --screenshot="$(native "$root/assets/$5")" "$page#$1" > /dev/null 2>&1
    echo "assets/$5"
}

render banner-light 1600 640 2 banner-light.png
render banner-dark 1600 640 2 banner-dark.png
render social 1280 640 1 social-preview.png
render wordmark-light 680 132 1 wordmark-light.png
render wordmark-dark 680 132 1 wordmark-dark.png
render logo 512 512 1 logo.png
render logo-dark 512 512 1 logo-dark.png

# The Calcite plugin directory's icon and gallery, uploaded in the directory's Studio.
mkdir -p assets/directory
render icon 512 512 2 directory/icon.png
for g in hero homes tpa money kits fast import; do
    render "gallery-$g" 1920 1080 1 "directory/gallery-$g.png"
done

# The logo as SVG: the page prints the source, and the browser dumps it.
"$browser" --headless --disable-gpu --no-first-run --user-data-dir="$(native "$profile")" \
    --virtual-time-budget=10000 --dump-dom "$page#svg" 2> /dev/null |
    sed -n 's#.*<pre id="svg">\(.*\)</pre>.*#\1#p' | sed 's/&lt;/</g; s/&gt;/>/g; s/&quot;/"/g; s/&amp;/\&/g' \
    > assets/logo.svg
[ -s assets/logo.svg ] || { echo "render-assets.sh: the SVG logo came out empty" >&2; exit 1; }
echo "assets/logo.svg"
