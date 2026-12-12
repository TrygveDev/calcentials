# Brand

Calcentials looks like a sibling of [Calcite](https://calcitemc.com): two colours, a heavy lowercase wordmark, dotted rules and pixel art. It does not use Calcite's own logo or images.

<p>
  <img src="../assets/logo.svg" alt="The Calcentials logo: a pixel house with a chimney, a window and a door" width="96">
  &nbsp;
  <img src="../assets/wordmark-light.png" alt="The Calcentials wordmark" width="420">
</p>

## Colours

| Name | Hex | Use |
| --- | --- | --- |
| Paper | `#f8f8f5` | Backgrounds. Text on ink. |
| Ink | `#1838d0` | The logo, the wordmark, rules and pixel art. Backgrounds of dark images. |
| Deep | `#1a2766` | Body text on paper, such as the tagline. |

Use only these colours. Images are paper and ink, or ink and paper. Do not use gradients or shadows.

## Fonts

| Font | Use | License |
| --- | --- | --- |
| [Bricolage Grotesque](https://fonts.google.com/specimen/Bricolage+Grotesque) | The wordmark (weight 800, tight tracking, lowercase) and taglines (weight 500) | SIL Open Font License |
| [DM Mono](https://fonts.google.com/specimen/DM+Mono) | Commands, labels and small notes | SIL Open Font License |

GitHub pages cannot load custom fonts, so the fonts appear only in the images.

## The logo

The logo is a house on a 16 × 16 pixel grid: a solid roof with a chimney, dithered walls, a framed window and a door. It stands for home, the command most players use first.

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

## Change the images

All the images come from one page, [`assets/src/render.html`](../assets/src/render.html). It draws the logo, the wordmark and a seeded, dithered landscape, so every render is the same. Open it in a browser with a hash to see one image, for example `render.html#banner-light`.

To render them again, you need Chrome, Chromium or Edge, and the internet for the fonts:

```sh
sh scripts/render-assets.sh
```

Set `BROWSER` to the browser's path if the script does not find one. Commit the changed PNGs with the change to `render.html`.
