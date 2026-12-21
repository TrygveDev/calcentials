# Status

Calcentials is written against `calcite_v1`, the stable plugin API in Calcite, at API version 1.5. It builds against Calcite main from 2026-12-20 ([`ebc63ba`](https://github.com/ellipog/calcite/commit/ebc63baf6c2ff05902111837a5a35bea28642b87)) with Calx `0.1.0-nightly.202612171854`, and passes its tests. Since [ellipog/calcite#200](https://github.com/ellipog/calcite/pull/200), a live Calcite server runs plugin commands, for players, the console and RCON, with tab completion and permissions. Since [ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207), it also has world names and each player's client language. So homes, warps, the spawns, `/tpa` and sending players to jail work there, and `/back` returns from any teleport Calcentials makes. Since [ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263), other plugins can use the [economy service](economy-service.md).

The 2026-12-16 nightly adds more of what Calcentials needs:

- Calcite sends chat to plugins ([ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503)), so `chat_format`, mutes and `/ignore` work for chat.
- Commands and tasks can read blocks ([ellipog/calcite#477](https://github.com/ellipog/calcite/pull/477)), so `/tpr`, `/top`, `/bottom` and `/jump` work.
- Plugins can heal players ([ellipog/calcite#542](https://github.com/ellipog/calcite/pull/542)), so `/heal` restores health.
- Calcite tells plugins when a player respawns, and lets them choose where ([ellipog/calcite#529](https://github.com/ellipog/calcite/pull/529)). So `respawn_at_spawn` works, jailed players respawn in their jail, and `/back` returns to where a player died.

The 2026-12-18 nightly closes most of the rest:

- Calcite runs console commands for plugins ([ellipog/calcite#871](https://github.com/ellipog/calcite/pull/871)) and broadcasts for them. So `/suicide`, `/lightning`, `/tempban`, `/kickall`, the AFK kick and `/heal`'s effects work, and broadcasts go out as one broadcast instead of a message to each player.
- It sends `command_preprocess` and `player_teleport` to plugins. So `/r` works after vanilla `/msg`, mutes and `/ignore` apply to `/msg`, `/back` returns from vanilla `/tp`, and jailed players can't teleport out.
- Plugins can set hunger ([ellipog/calcite#1129](https://github.com/ellipog/calcite/pull/1129)), so `/feed` and `/heal` fill it in the player's region without the console.
- Plugins can read the selected hotbar slot ([ellipog/calcite#899](https://github.com/ellipog/calcite/pull/899)), so `/sell hand`, `/worth` for the item in hand and `/repair hand` work.
- Plugins get prefix layers of their own ([ellipog/calcite#902](https://github.com/ellipog/calcite/pull/902)), so `afk_prefix` goes in front of another plugin's prefix instead of replacing it.

After that:

- Plugins can ban players with Calcite's own ban list ([ellipog/calcite#1209](https://github.com/ellipog/calcite/pull/1209)), in the 2026-12-20 nightly. So `/tempban` bans by UUID with an end that Calcite keeps, without the console or Calcentials's timer, and `/whois` shows bans. It needs the `moderation` capability, which a trusted plugin gets.
- Plugins can read terrain in other regions and have a chunk loaded without moving anyone ([ellipog/calcite#1222](https://github.com/ellipog/calcite/pull/1222)), on main after the 2026-12-20 nightly. So `/tpr` lands at once on a place that's loaded in another region, and has one that isn't loaded while the player stays where they are, then sends them straight to the ground.
- To clear fall damage from before a teleport, the server needs the fix in [ellipog/calcite#1339](https://github.com/ellipog/calcite/pull/1339). A successful Calcentials teleport ends the current fall. A refused teleport leaves it intact, and a new fall after arrival can still hurt.

Calcentials still loads on older nightlies. Where a call isn't there yet, it does the same thing another way where it can: broadcasts become a message to each player, `/tempban` uses vanilla's `/ban`, `/tpr` can use a loaded column in the player's region, its own teleports set `/back` themselves, `/heal` restores health without the console or the hunger call, and `afk_prefix` takes the player's prefix. Otherwise the command says it needs a newer Calcite.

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
| `player_chat` dispatch and cancelling it | Chat formatting, mutes and `/ignore` in chat | Merged in [ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503), in the 2026-12-16 nightly |
| `player_set_prefix` | `afk_prefix`, which is off by default | In the live server |
| `world_top_y`, `block_get` and `blocks_read` in commands and tasks | `/tpr`, `/top`, `/bottom`, `/jump` | Merged in [ellipog/calcite#477](https://github.com/ellipog/calcite/pull/477), in the 2026-12-16 nightly. These calls only let `/tpr` check loaded columns in the player's region. |
| `player_heal` | `/heal`'s health | Merged in [ellipog/calcite#542](https://github.com/ellipog/calcite/pull/542), in the 2026-12-16 nightly |
| `player_respawn` dispatch and choosing where a player respawns | `respawn_at_spawn`, jailed players respawning in jail, `/back` after a death | Merged in [ellipog/calcite#529](https://github.com/ellipog/calcite/pull/529), in the 2026-12-16 nightly. Calcite's `entity_death` ([ellipog/calcite#566](https://github.com/ellipog/calcite/pull/566)) is for mobs only, so Calcentials sets `/back` when a player respawns, to where they died. |
| `server_broadcast` | Broadcasts, `/helpop`, AFK and join announcements | In the live server from the 2026-12-17 nightly on. On an older one, each online player gets the line as a message and the server log gets it too. |
| `command_run_console` | `/suicide`, `/lightning`, `/tempban`, `/kickall`, the AFK kick, and `/heal`'s effects | Merged in [ellipog/calcite#871](https://github.com/ellipog/calcite/pull/871), in the live server from the 2026-12-17 nightly on |
| `command_preprocess` and `player_teleport` dispatch, and cancelling them | `/r` after vanilla `/msg`, mutes and `/ignore` for `/msg`, `/back` after vanilla teleports, keeping jailed players in | In the live server from the 2026-12-17 nightly on. On an older one, Calcentials's own teleports set `/back` themselves. |
| `player_set_food` | `/feed`, and `/heal`'s hunger | Merged in [ellipog/calcite#1129](https://github.com/ellipog/calcite/pull/1129), in the 2026-12-18 nightly |
| `player_selected_slot` | `/sell hand`, `/worth` for the held item, `/repair hand` | Merged in [ellipog/calcite#899](https://github.com/ellipog/calcite/pull/899), in the 2026-12-18 nightly |
| `player_set_prefix_layer` | `afk_prefix` in front of another plugin's prefix | Merged in [ellipog/calcite#902](https://github.com/ellipog/calcite/pull/902). On an older Calcite, `afk_prefix` takes the player's prefix. |
| `player_ban_create`, `player_ban_read` | `/tempban` in Calcite's ban list, bans in `/whois` | Merged in [ellipog/calcite#1209](https://github.com/ellipog/calcite/pull/1209), in the 2026-12-20 nightly, with the `moderation` capability. Without it, `/tempban` uses vanilla's `/ban` and Calcentials's timer lifts it. |
| `terrain_top_y`, `terrain_block_get`, `terrain_request` | `/tpr` reading and loading places in other regions | Merged in [ellipog/calcite#1222](https://github.com/ellipog/calcite/pull/1222), on main after the 2026-12-20 nightly. If loading is unavailable or all 16 tickets are in use, the player stays put and can retry without a cooldown. |

This table changes as Calcite adds these features. To help, see Calcite's [plugin design](https://github.com/ellipog/calcite/blob/main/docs/plugins/DESIGN.md).

## Tested

- `calx check --plugin` passes, so the plugin meets the safe-only rules for plugins
- `calx fmt --check` passes
- The mock host checks all five languages, mixed-language commands and broadcasts, custom messages, unsupported client locales and a missing `player_locale` call.
- The smoke test passes against the mock host. It covers registration (82 commands and 28 aliases, 89 permissions, 6 events), the default config, sessions, `/r` linking from vanilla `/msg`, mutes blocking `/msg` and `/r`, the economy, `/sell` and `/worth`, mail, `/ignore`, `/socialspy`, moderation, jails, respawning, with `/back` set to where the player died and `respawn_at_spawn`, `/heal` with and without console commands, `/jump`, `/tpself` and its cooldown, `cancel_afk_on_move` with walking ending AFK and a teleport delay, `afk_prefix` with and without the `virtual` capability, `/bottom` with one read of the column, `/repair`, `/settpr`, `/tpoffline`, chat formatting, chat hidden from players who ignore the sender without a format, information commands, the server spawn and a world's own spawn with `/setspawn world` and `/delspawn`, the economy service's reads, changes and errors, with the caller's ID in each call and an unknown function, `/god`, also after a player comes back without their session, `/fly` and the speeds, commands on other players and their `.others` permissions, other players' homes, kits from the config and from `/createkit` with their cooldowns, teleport requests, join, quit, the timer, which writes only what changed and goes on where the host can't run console commands, the AFK kick, console commands, broadcasts with and without the host's broadcast, `/feed` and `/heal` with and without `player_set_food`, `/sell hand`, `/worth` and `/repair hand` with the held slot, an empty hand and a host that can't tell, `afk_prefix` as a prefix layer and as the player's prefix on a host without layers, `/tempban` in Calcite's ban list, kicking an online player, refusing a second ban and showing the ban in `/whois`, `/tpr` on loaded and pending terrain, unsafe ground, blocked headroom, delays, disconnects, timeouts, older hosts and exhausted load tickets, data from Calcentials 0.3 moving to the new format on load, `/mail sendall` for players who join before and after it, `/baltop` after the richest lose their money, and an EssentialsX import against canned files in old and new formats, with homes and balances arriving as players join.
- On the 2026-12-18 nightly for Windows x64, the bundle packed with `calcite --pack-plugin` loads in about 40 ms, its console commands answer over RCON, `/broadcast` goes out as Calcite's own broadcast, and the EssentialsX import runs. No player joined that test, so commands that need one, such as `/feed`, `/heal`, `/sell hand`, `/tpr` and `/jump`, weren't tried there.
- Release builds pass on Linux x64, Linux Arm64, Windows x64 and macOS on Apple Silicon in CI, and `calcentials.calcite` holds all four.
