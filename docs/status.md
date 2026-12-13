# Status

Calcentials is written against `calcite_v1`, the stable plugin API in Calcite. The plugin compiles and passes its tests. Calcite's server does not yet do everything that the API describes, so Calcentials cannot run on a live server today.

## What Calcite needs

| Feature | Calcentials uses it for | Upstream |
| --- | --- | --- |
| Online-player directory, `player_join` dispatch, `player_name` | MOTD, first join, names | [ellipog/calcite#175](https://github.com/ellipog/calcite/pull/175) |
| `player_by_name`, `player_by_uuid`, `player_online`, `player_location`, `player_game_mode` | `/tpa`, `/r`, `/top`, saving places | [ellipog/calcite#186](https://github.com/ellipog/calcite/pull/186) |
| `player_send` | Feedback to other players, `/r`, teleport requests | [ellipog/calcite#187](https://github.com/ellipog/calcite/pull/187) |
| `player_set_game_mode` | Not used by Calcentials, part of the same work | [ellipog/calcite#188](https://github.com/ellipog/calcite/pull/188) |
| `player_teleport` | Homes, warps, spawn, `/back`, `/tpa`, `/top` | [ellipog/calcite#189](https://github.com/ellipog/calcite/pull/189) |
| Commands with no arguments in the SDK | `/warps`, `/kits` | [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) (patched in `vendor/patches`) |
| Plugin commands in the server's command tree | Every command | Not started |
| Other event dispatch (`command_preprocess`, `player_teleport`, `player_chat`, `entity_damage`, `entity_death`) | `/r`, `/back`, AFK, god mode | Not started |
| Service calls (data, sessions, config, messages) | Every feature | Not started |
| `world_name`, `world_by_name`, `server_broadcast`, inventories | Saved places, broadcasts, kits | Not started |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The smoke test passes against the mock host. It covers registration (27 commands and 4 aliases, 20 permissions, 6 events), the default config, sessions, `/r` linking from vanilla `/msg`, console commands and broadcasts, and a full EssentialsX import (folder listing, per-file reads, world mapping, `EssData` and `ServerData` writes, skips) against canned files in the mock host.
- Release builds pass on Linux x64, Linux Arm64 and Windows x64 in CI. macOS builds do not link yet (see [#4](https://github.com/TrygveDev/calcentials/issues/4)).
