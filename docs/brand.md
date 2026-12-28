# Brand

Calcentials is a village at golden hour: warm orange, a heavy lowercase wordmark and dithered pixel art. The type and the pixels make it a sibling of [Calcite](https://calcitemc.com), and the colours make it stand out among plugins in Calcite's blue. It does not use Calcite's own logo or images.

<p>
  <img src="../assets/logo.svg" alt="The Calcentials logo: a pixel house with a chimney, a window and a door" width="96">
  &nbsp;
  <img src="../assets/wordmark-light.png" alt="The Calcentials wordmark" width="420">
</p>

## Colours

| Name | Hex | Use |
| --- | --- | --- |
| Paper | `#fff3d6` | Backgrounds. Text on ink. |
| Ink | `#ee4b1a` | The logo, the wordmark, headings and pixel art. Backgrounds of dusk images. |
| Deep | `#5a1a3a` | Body text on paper, and outlines. |
| Sky | `#ffc043` | Skies, hills, light and small details in pixel art. |
| Night | `#2a0f35` | Backgrounds of night images, chat and command labels. |
| Blue | `#1838d0` | An accent: portals, doors, awnings and clothes. |
| Light blue | `#8ea2ff` | The same, where it needs to be lighter. `color_primary` in the plugin's messages. |

An image has one of three backgrounds: day (paper), dusk (ink) or night. Use a mix of them in a row of images. Chat in an image has the colours the plugin's own messages have, and nothing else does. Do not use gradients or shadows: dither from one colour to the next.

## Fonts

| Font | Use | License |
| --- | --- | --- |
| [Bricolage Grotesque](https://fonts.google.com/specimen/Bricolage+Grotesque) | The wordmark (weight 800, tight tracking, lowercase) and taglines (weight 500) | SIL Open Font License |
| [Jersey 20](https://fonts.google.com/specimen/Jersey+20) | Commands, labels and chat in images | SIL Open Font License |
| [DM Mono](https://fonts.google.com/specimen/DM+Mono) | The config file in images | SIL Open Font License |
| [Noto Sans SC](https://fonts.google.com/noto/specimen/Noto+Sans+SC) and [Noto Sans JP](https://fonts.google.com/noto/specimen/Noto+Sans+JP) | Chinese and Japanese | SIL Open Font License |

GitHub pages cannot load custom fonts, so the fonts appear only in the images.

## The logo

The logo is a house on a 16 × 16 pixel grid: a solid roof with a chimney, a row of dots under the eaves, solid walls, a window and an open door. It stands for home, the command most players use first.

- Always show it with square, sharp pixels. Scale it in whole steps (16, 32, 48 px and so on) where you can.
- Keep at least two logo pixels of space around it.
- Use it in ink on paper, or in paper on ink. Do not recolour, rotate or outline it.

## Files

| File | Size | Use |
| --- | --- | --- |
| `assets/banner-light.png`, `assets/banner-dark.png` | 3200 × 1280 | The top of the README, for light and dark themes |
| `assets/social-preview.png` | 1280 × 640 | GitHub's social preview, in **Settings → General → Social preview** |
| `assets/logo.svg` | 16 × 16 grid | The logo, sharp at every size |
| `assets/logo.png`, `assets/logo-dark.png` | 512 × 512 | The logo on paper, and on ink |
| `assets/wordmark-light.png`, `assets/wordmark-dark.png` | 680 × 132 | The logo and name, on a transparent background |
| `assets/directory/icon.png` | 1024 × 1024 | The icon in the Calcite plugin directory |
| `assets/directory/gallery-*.png` | 1920 × 1080 | The gallery in the directory. Each shows one part of the plugin. |
| `assets/directory/trailer.webm` | 1920 × 1080, 33 seconds | The trailer in the directory, without sound |

What the images say is what the plugin does: commands, prices, replies and settings are copied from the plugin and its default config. If one of those changes, change the image too. The numbers in `gallery-fast.png` come from `BENCH=scale sh test/run.sh`.

## Change the images

All the images come from one page, [`assets/src/render.html`](../assets/src/render.html). It draws the pixel art from code with a fixed seed, so every render is the same. Open it in a browser with a hash to see one image, for example `render.html#banner-light`.

To render them again, you need Chrome, Chromium or Edge, and the internet for the fonts:

```sh
sh scripts/render-assets.sh
```

The trailer also needs Node 22 or later and ffmpeg:

```sh
node scripts/render-trailer.mjs
```

Set `BROWSER` to the browser's path if a script does not find one. Commit the changed images with the change to `render.html`.
