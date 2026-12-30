# Status

Calcentials 0.6.0 needs Calcite 1.0 or later. It's written against `calcite_v1`, Calcite's stable plugin API, at API version 1.25. It builds against Calcite main from 2026-12-29 ([`f6dfca0`](https://github.com/ellipog/calcite/commit/f6dfca060660adfdd4dfe58157570e6c0eb90261)) with Calx `0.1.0-nightly.202612252353`. On an older Calcite, stay on Calcentials 0.4.0.

Calcite 1.0 has everything the [commands](commands.md) need.

Calcite gives a plugin the capabilities it asks for, unless `calcite.properties` has `require-trusted-plugins=true`. Then add `calcentials` to `trusted-plugins`, or grant them in `plugins/capabilities.toml`. Without them:

| Capability | What stops working |
| --- | --- |
| `player_admin` | `/fly`, `/god`, `/speed`, `/fspeed`, `/walkspeed` |
| `console` | `/suicide`, `/lightning`, `/kickall`, the time and weather commands, the AFK kick and `/heal`'s effects |
| `moderation` | `/tempban` in Calcite's own ban list. With `console`, it uses vanilla's `/ban` instead. |
| `virtual` | The menus, which come as lists in chat instead, `/trash` and `afk_prefix` |

Calcentials 0.4.0 doesn't ask for `player_admin`, so its `/fly`, `/god` and speed commands fail on Calcite 1.0: update to 0.5.0. As 0.5.0 asks for one more capability, Calcite loads it at the next restart and not with `/plugin reload`.

## The parts of Calcite it uses

| Feature | Calcentials uses it for | Upstream |
| --- | --- | --- |
| Online-player directory, `player_join` dispatch, `player_name` | MOTD, first join, names | Merged in [ellipog/calcite#175](https://github.com/ellipog/calcite/pull/175) |
| `player_by_name`, `player_by_uuid`, `player_online`, `player_location`, `player_game_mode` | `/tpa`, `/r`, `/top`, `/fly`, saving places | Merged in [ellipog/calcite#186](https://github.com/ellipog/calcite/pull/186) |
| `player_send` | Feedback to other players, `/r`, teleport requests | Merged in [ellipog/calcite#187](https://github.com/ellipog/calcite/pull/187) |
| `player_locale` | Select each player's language at join | Merged in [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207). On hosts that return "unsupported", players get [the fallback language](configuration.md#language) from `config.toml`. |
| `player_teleport` | Homes, warps, spawn, `/back`, `/tpself`, `/tpa`, `/top` | Merged in [ellipog/calcite#189](https://github.com/ellipog/calcite/pull/189) |
| `player_abilities`, `player_set_abilities`, with the `player_admin` capability | `/fly`, `/speed`, `/god` | Merged in [ellipog/calcite#185](https://github.com/ellipog/calcite/pull/185) |
| Service calls (data, sessions, config, messages, tasks and timers) | Every feature, teleport delays, auto-AFK, temporary bans | Merged in [ellipog/calcite#191](https://github.com/ellipog/calcite/pull/191) |
| `player_quit` dispatch, changing join and quit messages | Join and quit messages, the directory | Merged in [ellipog/calcite#193](https://github.com/ellipog/calcite/pull/193) |
| `player_inventory`, `inventory_size`, `inventory_get`, `inventory_set`, `id_resolve` | Kits, `/sell`, `/worth`, `/setworth` | Merged in [ellipog/calcite#192](https://github.com/ellipog/calcite/pull/192) |
| Commands with no arguments in the SDK, `i64` and `f64` settings in `@config` | `/warps`, `/kits`, `starting_balance` | Merged in [ellipog/calcite#183](https://github.com/ellipog/calcite/pull/183) and [ellipog/calcite#190](https://github.com/ellipog/calcite/pull/190) |
| Reading files off the tick (`async_file`) on a live server | The EssentialsX import | Merged in [ellipog/calcite#198](https://github.com/ellipog/calcite/pull/198) |
| Plugin commands in the server's command tree | Every command | Merged in [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200) |
| `world_by_name`, and `world_name` outside permission checks | Saved places: homes, warps, the spawns, `/back`, teleport requests, jails, `/getpos`, `/broadcastworld` | Merged in [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207) |
| `player_move_block` dispatch | `cancel_afk_on_move`, which is off by default | Merged in [ellipog/calcite#208](https://github.com/ellipog/calcite/pull/208) |
| `service_export`, and the calling plugin's ID in each service call | The [economy](economy-service.md) and [moderation](moderation-service.md) services for other plugins | Merged in [ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263). On an older Calcite, Calcentials loads without the service and logs why. |
| `player_chat` dispatch and cancelling it | Chat formatting, mutes and `/ignore` in chat | Merged in [ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503), in the 2026-12-16 nightly |
| `player_set_prefix` | `afk_prefix`, which is off by default | In the live server |
| `player_prefix` | `%prefix%` in `chat_format` | In the live server. Without it, `%prefix%` is empty. |
| `player_play_sound` | The sound of a request, mail, a payment and a mention | In the live server. Without it, the message comes without a sound. |
| `excluded_recipients` in `player_chat` | `/ignore` in chat without `chat_format`, with chat still signed | In the live server. Without it, the message is cancelled and sent again to everyone else. |
| `world_top_y`, `block_get` and `blocks_read` in commands and tasks | `/tpr`, `/top`, `/bottom`, `/jump` | Merged in [ellipog/calcite#477](https://github.com/ellipog/calcite/pull/477), in the 2026-12-16 nightly. These calls only let `/tpr` check loaded columns in the player's region. |
| `player_heal` | `/heal`'s health | Merged in [ellipog/calcite#542](https://github.com/ellipog/calcite/pull/542), in the 2026-12-16 nightly |
| `player_respawn` dispatch and choosing where a player respawns | `respawn_at_spawn`, jailed players respawning in jail, `/back` after a death | Merged in [ellipog/calcite#529](https://github.com/ellipog/calcite/pull/529), in the 2026-12-16 nightly. Calcite's `entity_death` ([ellipog/calcite#566](https://github.com/ellipog/calcite/pull/566)) is for mobs only, so Calcentials sets `/back` when a player respawns, to where they died. |
| `server_broadcast` | Broadcasts, `/helpop`, AFK and join announcements | In the live server from the 2026-12-17 nightly on. On an older one, each online player gets the line as a message and the server log gets it too. |
| `command_run_console` | `/suicide`, `/lightning`, `/tempban`, `/kickall`, the time and weather commands, the AFK kick, and `/heal`'s effects | Merged in [ellipog/calcite#871](https://github.com/ellipog/calcite/pull/871), in the live server from the 2026-12-17 nightly on |
| `command_preprocess` and `player_teleport` dispatch, and cancelling them | `/r` after vanilla `/msg`, mutes and `/ignore` for `/msg`, `/back` after vanilla teleports, keeping jailed players in | In the live server from the 2026-12-17 nightly on. On an older one, Calcentials's own teleports set `/back` themselves. |
| `player_set_food` | `/feed`, and `/heal`'s hunger | Merged in [ellipog/calcite#1129](https://github.com/ellipog/calcite/pull/1129), in the 2026-12-18 nightly |
| `player_selected_slot` | `/sell hand`, `/worth` for the held item, `/repair hand` | Merged in [ellipog/calcite#899](https://github.com/ellipog/calcite/pull/899), in the 2026-12-18 nightly |
| `player_set_prefix_layer` | `afk_prefix` in front of another plugin's prefix | Merged in [ellipog/calcite#902](https://github.com/ellipog/calcite/pull/902). On an older Calcite, `afk_prefix` takes the player's prefix. |
| `player_ban_create`, `player_ban_read` | `/tempban` in Calcite's ban list, bans in `/whois` | Merged in [ellipog/calcite#1209](https://github.com/ellipog/calcite/pull/1209), in the 2026-12-20 nightly, with the `moderation` capability. Without it, `/tempban` uses vanilla's `/ban` and Calcentials's timer lifts it. |
| `terrain_top_y`, `terrain_block_get`, `terrain_request` | `/tpr` reading and loading places in other regions | Merged in [ellipog/calcite#1222](https://github.com/ellipog/calcite/pull/1222), on main after the 2026-12-20 nightly. If loading is unavailable or all 16 tickets are in use, the player stays put and can retry without a cooldown. |

All of these are in Calcite 1.0.

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The mock host checks all five languages, mixed-language commands and broadcasts, custom messages, unsupported client locales and a missing `player_locale` call.
- The smoke test passes against the mock host. It covers registration (101 commands and 37 aliases, 103 permissions, 7 events), the default config, sessions, `/r` linking from vanilla `/msg`, mutes blocking `/msg` and `/r`, the economy, `/sell` and `/worth`, mail, `/ignore`, `/socialspy`, moderation, jails, respawning, with `/back` set to where the player died and `respawn_at_spawn`, `/heal` with and without console commands, `/jump`, `/tpself` and its cooldown, `cancel_afk_on_move` with walking ending AFK and a teleport delay, `afk_prefix` with and without the `virtual` capability, `/bottom` with one read of the column, `/repair`, `/settpr`, `/tpoffline`, chat formatting with a prefix, chat hidden from players who ignore the sender with and without the host's `excluded_recipients`, mentions, `/staffchat`, `/clearchat`, `/mutechat`, the wait between messages, announcements, colours from the config, clickable text and players who try to make their own, links the host refuses, messages an older config had, information commands, the server spawn and a world's own spawn with `/setspawn world` and `/delspawn`, the economy service's reads, changes and errors, with the caller's ID in each call and an unknown function, the moderation service's answers for a jailed and a free player and its errors, `/god`, also after a player comes back without their session, `/fly` and the speeds, commands on other players and their `.others` permissions, other players' homes, kits from the config and from `/createkit` with their cooldowns, teleport requests, join, quit, the timer, which writes only what changed and goes on where the host can't run console commands, the AFK kick, console commands, broadcasts with and without the host's broadcast, `/feed` and `/heal` with and without `player_set_food`, `/sell hand`, `/worth` and `/repair hand` with the held slot, an empty hand and a host that can't tell, `afk_prefix` as a prefix layer and as the player's prefix on a host without layers, `/tempban` in Calcite's ban list, kicking an online player, refusing a second ban and showing the ban in `/whois`, `/tpr` on loaded and pending terrain, unsafe ground, blocked headroom, delays, disconnects, timeouts, older hosts and exhausted load tickets, data from Calcentials 0.3 moving to the new format on load, `/mail sendall` for players who join before and after it, `/baltop` after the richest lose their money, joins, quits and sales whose messages the server dropped, and an EssentialsX import against canned files in old and new formats, with homes and balances arriving as players join.
- The same test covers the menus and what a click, a right-click, a full page and a closed menu do, tab completion, `/hat`, `/more`, `/itemname`, `/itemlore`, `/trash`, `/invsee`, `/ptime`, `/pweather` and `/warpicon`, `home_limits`, the countdown, and names with letters outside a to z.
- On Calcite 1.0.2 for Windows x64, a test player opened the menus and clicked in them, waited out a teleport delay and walked off during another, and used `/hat`, `/more`, `/itemlore`, `/trash`, `/invsee`, `/ptime` and `/pweather`.
- On the same server, `/day`, `/noon`, `/night`, `/midnight`, `/sun`, `/rain` and `/thunder` worked for an operator, also from the Nether, and `/night` and `/thunder` from the console. A player who isn't an operator couldn't use them, and vanilla's `/time` and `/weather` worked afterwards.
- On the 2026-12-18 nightly for Windows x64, the bundle packed with `calcite --pack-plugin` loads in about 40 ms, its console commands answer over RCON, `/broadcast` goes out as Calcite's own broadcast, and the EssentialsX import runs. No player joined that test, so commands that need one, such as `/feed`, `/heal`, `/sell hand`, `/tpr` and `/jump`, weren't tried there.
- On a Windows x64 build of Calcite from 2026-12-21, four test players joined with data from Calcentials 0.3.1. After the update, and after another restart, their homes, warps, balances, `/baltop`, mail, ignored players, mute, jail sentence and kits were the same as before. Teleport request buttons, `/staffchat`, `/clearchat`, `/mutechat`, mentions, `/r`, `/mail`, `/afk`, `/broadcast` and `chat_format` worked between two of them.
- On the same build, one player sold 200 items while seven others joined and left together. Calcentials 0.3.1 paid for 189 of them, and 0.4.0 for all 200.
- On an emulated processor without AVX, the Linux x64 build loads on the Legacy builds of Calcite 1.0.2 and the 2026-12-29 nightly, and its console commands run.
- Release builds pass on Linux x64, Linux Arm64, Windows x64, Windows Arm64 and macOS on Apple Silicon in CI, and `calcentials.calcite` holds all five.
