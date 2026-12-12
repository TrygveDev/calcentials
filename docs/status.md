# Status

Mortar is written against `calcite_v1`, the stable plugin API in Calcite. The plugin compiles and passes its tests. Calcite's server does not yet do everything that the API describes, so Mortar cannot run on a live server today.

## What Calcite needs

| Feature | Mortar uses it for | Upstream |
| --- | --- | --- |
| Plugin commands in the server's command tree | Every command | In progress |
| Event dispatch (`player_join`, `command_preprocess`, `player_teleport`, `player_chat`, `entity_damage`, `entity_death`) | MOTD, `/r`, `/back`, AFK, god mode | In progress |
| Service calls (data, sessions, config, permissions, messages) | Every feature | In progress |
| Player calls (`player_teleport`, `player_name`, `player_inventory` and others) | Teleports, names, kits | In progress |
| Commands with no arguments in the SDK | `/warps`, `/kits` | [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) (patched in `vendor/patches`) |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The smoke test passes against the mock host. It covers registration (26 commands and 4 aliases, 18 permissions, 6 events), the default config, sessions, `/r` linking from vanilla `/msg`, console commands and broadcasts.
- Release builds pass on Linux x64, Linux Arm64 and Windows x64 in CI. macOS builds do not link yet (see [#4](https://github.com/TrygveDev/mortar/issues/4)).
