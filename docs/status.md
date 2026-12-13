# Status

Calcentials is written against `calcite_v1`, the stable plugin API in Calcite. The plugin compiles and passes its tests. Calcite's server does not yet do everything that the API describes, so Calcentials cannot run on a live server today.

## What Calcite needs

| Feature | Calcentials uses it for | Upstream |
| --- | --- | --- |
| Online-player directory, `player_join` dispatch, `player_name` | MOTD, first join, names | Merged in [ellipog/calcite#175](https://github.com/ellipog/calcite/pull/175) |
| `player_by_name`, `player_by_uuid`, `player_online`, `player_location`, `player_game_mode` | `/tpa`, `/r`, `/top`, saving places | [ellipog/calcite#186](https://github.com/ellipog/calcite/pull/186) |
| `player_send` | Feedback to other players, `/r`, teleport requests | [ellipog/calcite#187](https://github.com/ellipog/calcite/pull/187) |
| `player_set_game_mode` | Not used by Calcentials, part of the same work | [ellipog/calcite#188](https://github.com/ellipog/calcite/pull/188) |
| `player_teleport` | Homes, warps, spawn, `/back`, `/tpa`, `/top` | [ellipog/calcite#189](https://github.com/ellipog/calcite/pull/189) |
| Commands with no arguments in the SDK | `/warps`, `/kits` | Merged in [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) |
| Plugin commands in the server's command tree | Every command | In progress |
| Other event dispatch (`command_preprocess`, `player_teleport`, `player_chat`, `entity_damage`, `entity_death`) and cancelling them | `/r`, `/back`, AFK, god mode, jails, chat formatting | Not started |
| Other event dispatch (`player_quit`, `player_respawn`) and event fields (`message`, `at`, `world`, `to`, `to_world`) | Join and quit messages, the directory, `respawn_at_spawn`, jails, chat formatting | `player_quit` and join and quit messages in [ellipog/calcite#193](https://github.com/ellipog/calcite/pull/193). `player_respawn` in progress |
| Service calls (data, sessions, config, messages, tasks and timers) | Every feature, teleport delays, auto-AFK, temporary bans | [ellipog/calcite#191](https://github.com/ellipog/calcite/pull/191) |
| `world_name`, `world_by_name`, `world_top_y`, `block_get`, `block_state_name`, `server_broadcast`, `server_players` | Saved places, `/tpr`, `/top`, `/jump`, broadcasts, `/near`, auto-AFK, chat formatting | In progress |
| `player_inventory`, `inventory_size`, `inventory_get`, `inventory_set`, `item_make`, `id_resolve` | Kits, `/sell`, `/worth`, `/setworth` | Inventories in [ellipog/calcite#192](https://github.com/ellipog/calcite/pull/192). `item_make` in progress |
| The item a player holds | `/sell hand`, `/worth` for the held item | [ellipog/calcite#184](https://github.com/ellipog/calcite/pull/184) adds the player's entity |
| `i64` and `f64` settings in `@config` | `starting_balance` as a number | Merged in [ellipog/calcite#190](https://github.com/ellipog/calcite/pull/190) |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The smoke test passes against the mock host. It covers registration (65 commands and 15 aliases, 56 permissions, 8 events), the default config, sessions, `/r` linking from vanilla `/msg`, mutes blocking `/msg` and `/r`, the economy, `/sell` and `/worth`, mail, `/ignore`, moderation, jails, `/jump`, chat formatting, information commands, teleport requests, join, quit, the timer, console commands and broadcasts, and a full EssentialsX import (folder listing, per-file reads, world mapping, `EssData` and `ServerData` writes, skips) against canned files in the mock host.
- Release builds pass on Linux x64, Linux Arm64 and Windows x64 in CI. macOS builds do not link yet (see [#4](https://github.com/TrygveDev/calcentials/issues/4)).
