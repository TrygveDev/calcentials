# Vendored code

`calcite-sdk/` is Calcite's plugin SDK (`plugins/sdk` in [ellipog/calcite](https://github.com/ellipog/calcite)), at the commit in `calcite-sdk.rev`, under its MIT license. Do not edit it directly. To update it, run `sh scripts/update-sdk.sh [commit]`.

`patches/` holds SDK fixes that Calcite has not merged yet. `update-sdk.sh` applies them. When Calcite merges a fix, delete the patch here.

- `sdk-command-dispatch.patch` finds the command a call is for without decoding its input. The generated code decoded the whole input again for each of the plugin's commands until one matched, which was most of what a Calcentials command cost. Delete it when Calcite's SDK does this.
- `sdk-shim-without-lto.patch` compiles the SDK's C shim without LTO. With thin LTO, ld64 on macOS drops the shim's `calcite_v1_` functions and the plugin doesn't link ([#4](https://github.com/TrygveDev/calcentials/issues/4)). Delete it when Calcite's SDK or Calx fixes this.
