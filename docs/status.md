# Status

Calcentials is written against `calcite_v1`, the stable plugin API in Calcite. The plugin compiles and passes its tests. Since [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200), a live Calcite server runs plugin commands, for players, the console and RCON, with tab completion and permissions. Since [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207), it also has world names and each player's client language. So homes, warps, the spawns, `/tpa` and sending players to jail work there, and `/back` returns from any teleport Calcentials makes. Since [ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263), other plugins can use the [economy service](economy-service.md). Since [ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503), which is newer than the 2026-12-15 nightly, Calcite sends chat to plugins, so `chat_format`, mutes and `/ignore` work for chat. Calcite's live server doesn't do everything the API describes yet, so some commands still fail there with "unsupported". The biggest gaps are reading blocks in commands, for `/tpr`, `/top`, `/bottom` and `/jump`, and running console commands, for `/heal`, `/feed` and the others in the table below.

Where Calcentials can do the same thing with calls that work today, it does. Broadcasts fall back to a message to each player, kits put items in the inventory as plain stacks, and Calcentials's own teleports set `/back` themselves, so none of these waits for Calcite.

## What Calcite needs

| Feature | Calcentials uses it for | Upstream |
| --- | --- | --- |
| Online-player directory, `player_join` dispatch, `player_name` | MOTD, first join, names | Merged in [ellipog/calcite#175](https://github.com/ellipog/calcite/pull/175) |
| `player_by_name`, `player_by_uuid`, `player_online`, `player_location`, `player_game_mode` | `/tpa`, `/r`, `/top`, `/fly`, saving places | Merged in [ellipog/calcite#186](https://github.com/ellipog/calcite/pull/186) |
| `player_send` | Feedback to other players, `/r`, teleport requests | Merged in [ellipog/calcite#187](https://github.com/ellipog/calcite/pull/187) |
| `player_locale` | Select each player's language at join | Merged in [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207). On hosts that return "unsupported", players get [the fallback language](configuration.md#language) from `config.toml`. |
| `player_teleport` | Homes, warps, spawn, `/back`, `/tpself`, `/tpa`, `/top` | Merged in [ellipog/calcite#189](https://github.com/ellipog/calcite/pull/189) |
| `player_abilities`, `player_set_abilities` | `/fly`, `/speed`, `/god` | Merged in [ellipog/calcite#185](https://github.com/ellipog/calcite/pull/185) |
| Service calls (data, sessions, config, messages, tasks and timers) | Every feature, teleport delays, auto-AFK, temporary bans | Merged in [ellipog/calcite#191](https://github.com/ellipog/calcite/pull/191) |
| `player_quit` dispatch, changing join and quit messages | Join and quit messages, the directory | Merged in [ellipog/calcite#193](https://github.com/ellipog/calcite/pull/193) |
| `player_inventory`, `inventory_size`, `inventory_get`, `inventory_set`, `id_resolve` | Kits, `/sell`, `/worth`, `/setworth` | Merged in [ellipog/calcite#192](https://github.com/ellipog/calcite/pull/192) |
| Commands with no arguments in the SDK, `i64` and `f64` settings in `@config` | `/warps`, `/kits`, `starting_balance` | Merged in [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) and [ellipog/calcite#190](https://github.com/ellipog/calcite/pull/190) |
| Reading files off the tick (`async_file`) on a live server | The EssentialsX import | Merged in [ellipog/calcite#198](https://github.com/ellipog/calcite/pull/198) |
| Plugin commands in the server's command tree | Every command | Merged in [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200) |
| `world_by_name`, and `world_name` outside permission checks | Saved places: homes, warps, the spawns, `/back`, teleport requests, jails, `/getpos`, `/broadcastworld` | Merged in [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207) |
| `player_move_block` dispatch | `cancel_afk_on_move`, which is off by default | Merged in [ellipog/calcite#208](https://github.com/ellipog/calcite/pull/208) |
| `service_export`, and the calling plugin's ID in each service call | The [economy service](economy-service.md) for other plugins | Merged in [ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263). On an older Calcite, Calcentials loads without the service and logs why. |
| `player_chat` dispatch and cancelling it | Chat formatting, mutes and `/ignore` in chat | Merged in [ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503), after the 2026-12-15 nightly |
| `player_set_prefix` | `afk_prefix`, which is off by default | In the live server |
| `world_top_y`, `block_get` in commands and tasks | `/tpr`, `/top`, `/bottom`, `/jump` | In progress in [ellipog/calcite#477](https://github.com/ellipog/calcite/pull/477). Calcite reads blocks only for mob AI, combat and custom block callbacks so far. `block_state_name` works. |
| `server_broadcast` | Broadcasts, `/helpop`, AFK and join announcements | Not in the live server yet. Until then, each online player gets the line as a message and the server log gets it too, which works today. |
| `command_run_console` | `/heal`, `/feed`, `/suicide`, `/lightning`, `/tempban`, `/kickall`, the AFK kick | Not in the live server yet |
| Other event dispatch (`command_preprocess`, `player_teleport`, `player_respawn`, `entity_death`) and cancelling them | `/r` after vanilla `/msg`, mutes and `/ignore` for `/msg`, `/back` after vanilla teleports and deaths, keeping jailed players in, `respawn_at_spawn` | Not started |
| The item a player holds | `/sell hand`, `/worth` for the held item | Not started. A player's entity ([ellipog/calcite#184](https://github.com/ellipog/calcite/pull/184)) doesn't say which hotbar slot is selected. |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The mock host checks all five languages, mixed-language commands and broadcasts, custom messages, unsupported client locales and a missing `player_locale` call.
- The smoke test passes against the mock host. It covers registration (82 commands and 28 aliases, 89 permissions, 7 events), the default config, sessions, `/r` linking from vanilla `/msg`, mutes blocking `/msg` and `/r`, the economy, `/sell` and `/worth`, mail, `/ignore`, `/socialspy`, moderation, jails, `/jump`, `/tpself` and its cooldown, `/tpr` landing at once, waiting above a place that's loading, moving past water, giving up and a player leaving while they wait, `cancel_afk_on_move` with walking ending AFK and a teleport delay, `afk_prefix` with and without the `virtual` capability, `/bottom` with one read of the column, `/repair`, `/settpr`, `/tpoffline`, chat formatting, chat hidden from players who ignore the sender without a format, information commands, the server spawn and a world's own spawn with `/setspawn world` and `/delspawn`, the economy service's reads, changes and errors, with the caller's ID in each call and an unknown function, `/god`, also after a player comes back without their session, `/fly` and the speeds, commands on other players and their `.others` permissions, other players' homes, kits from the config and from `/createkit` with their cooldowns, teleport requests, join, quit, the timer, which writes only what changed and goes on where the host can't run console commands, the AFK kick, console commands, broadcasts with and without the host's broadcast, and an EssentialsX import against canned files in old and new formats, with homes and balances arriving as players join.
- On the 2026-12-15 nightly for Windows x64, the bundle loads, its console commands answer, broadcasts and `/helpop` reach the server log, and `calcite plugin reload calcentials` keeps saved data. No player joined that test, so commands that need one weren't tried there.
- Release builds pass on Linux x64, Linux Arm64, Windows x64 and macOS on Apple Silicon in CI, and `calcentials.calcite` holds all four.
