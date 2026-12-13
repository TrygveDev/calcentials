# Status

Calcentials is written against `calcite_v1`, the stable plugin API in Calcite. The plugin compiles and passes its tests. Calcite's server does not yet do everything that the API describes. Most of what Calcentials needs is now merged, but plugin commands can't be run on a live server until [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200) lands, so Calcentials cannot run on a live server today.

## What Calcite needs

| Feature | Calcentials uses it for | Upstream |
| --- | --- | --- |
| Online-player directory, `player_join` dispatch, `player_name` | MOTD, first join, names | Merged in [ellipog/calcite#175](https://github.com/ellipog/calcite/pull/175) |
| `player_by_name`, `player_by_uuid`, `player_online`, `player_location`, `player_game_mode` | `/tpa`, `/r`, `/top`, `/fly`, saving places | Merged in [ellipog/calcite#186](https://github.com/ellipog/calcite/pull/186) |
| `player_send` | Feedback to other players, `/r`, teleport requests | Merged in [ellipog/calcite#187](https://github.com/ellipog/calcite/pull/187) |
| `player_teleport` | Homes, warps, spawn, `/back`, `/tpself`, `/tpa`, `/top` | Merged in [ellipog/calcite#189](https://github.com/ellipog/calcite/pull/189) |
| `player_abilities`, `player_set_abilities` | `/fly`, `/speed`, `/god` | Merged in [ellipog/calcite#185](https://github.com/ellipog/calcite/pull/185) |
| Service calls (data, sessions, config, messages, tasks and timers) | Every feature, teleport delays, auto-AFK, temporary bans | Merged in [ellipog/calcite#191](https://github.com/ellipog/calcite/pull/191) |
| `player_quit` dispatch, changing join and quit messages | Join and quit messages, the directory | Merged in [ellipog/calcite#193](https://github.com/ellipog/calcite/pull/193) |
| `player_inventory`, `inventory_size`, `inventory_get`, `inventory_set`, `id_resolve` | Kits, `/sell`, `/worth`, `/setworth` | Merged in [ellipog/calcite#192](https://github.com/ellipog/calcite/pull/192) |
| Commands with no arguments in the SDK, `i64` and `f64` settings in `@config` | `/warps`, `/kits`, `starting_balance` | Merged in [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) and [ellipog/calcite#190](https://github.com/ellipog/calcite/pull/190) |
| Reading files off the tick (`async_file`) on a live server | The EssentialsX import | Merged in [ellipog/calcite#198](https://github.com/ellipog/calcite/pull/198) |
| Plugin commands in the server's command tree | Every command | [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200) |
| `world_by_name` | Saved places | [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207) |
| `world_top_y`, `block_get`, `block_state_name`, `server_broadcast`, `item_make` | `/tpr`, `/top`, `/jump`, broadcasts, AFK and join announcements, chat formatting, kits | In progress |
| Other event dispatch (`command_preprocess`, `player_teleport`, `player_chat`, `player_respawn`, `entity_damage`, `entity_death`) and cancelling them | `/r` after vanilla `/msg`, mutes, `/back`, jails, chat formatting, `respawn_at_spawn` | Not started |
| The item a player holds | `/sell hand`, `/worth` for the held item | Not started. A player's entity ([ellipog/calcite#184](https://github.com/ellipog/calcite/pull/184)) doesn't say which hotbar slot is selected. |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The smoke test passes against the mock host. It covers registration (79 commands and 24 aliases, 87 permissions, 8 events), the default config, sessions, `/r` linking from vanilla `/msg`, mutes blocking `/msg` and `/r`, the economy, `/sell` and `/worth`, mail, `/ignore`, `/socialspy`, moderation, jails, `/jump`, `/tpself` and its cooldown, `/bottom`, `/repair`, `/settpr`, `/tpoffline`, chat formatting, information commands, `/god`, `/fly` and the speeds, commands on other players and their `.others` permissions, other players' homes, kits, teleport requests, join, quit, the timer, console commands and broadcasts, and an EssentialsX import against canned files in old and new formats, with homes arriving as players join.
- Release builds pass on Linux x64, Linux Arm64 and Windows x64 in CI. macOS builds do not link yet (see [#4](https://github.com/TrygveDev/calcentials/issues/4)).
