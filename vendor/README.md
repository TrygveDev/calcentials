# Vendored code

`calcite-sdk/` is Calcite's plugin SDK (`plugins/sdk` in [ellipog/calcite](https://github.com/ellipog/calcite)), at the commit in `calcite-sdk.rev`, under its MIT license. Do not edit it directly. To update it, run `sh scripts/update-sdk.sh [commit]`.

`patches/` holds SDK fixes that Calcite has not merged yet. `update-sdk.sh` applies them. When Calcite merges a fix, delete the patch here.

| Patch | Upstream |
| --- | --- |
| `0001-sdk-command-no-args.patch` | [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) |
