**Calcentials is a set of essential commands for Calcite servers.** It gives you homes, warps, teleport requests, mail, an economy, mutes, jails, kits, AFK and the other everyday features that EssentialsX gives Paper servers.

The name is Calcite and Essentials put together. It is one native Calx file.

## Features

- **Homes:** `/sethome`, `/home`, `/delhome`, `/renamehome`, `/homes`, with a per-player limit, and `player:home` for other players' homes
- **Warps:** `/setwarp`, `/warp`, `/delwarp`, `/warps`, `/warpinfo`, with optional per-warp permissions
- **Spawn:** `/setspawn`, `/spawn`, `/delspawn`, a spawn for each world if you want one, first-join spawn, and respawning at spawn
- **Teleporting:** `/back`, `/tpself`, `/tpr` (random teleport) with `/settpr`, `/tpoffline`, `/top`, `/bottom`, `/jump`, and teleport delays and cooldowns
- **Teleport requests:** `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto`, `/tpaall`
- **Messages:** `/r` for vanilla `/msg`, `/mail` to offline players, `/ignore`, `/msgtoggle`, `/helpop`, `/socialspy`
- **Chat:** a chat format with the player's prefix, name and world, `@name` mentions, `/staffchat`, `/clearchat`, `/mutechat`, a wait between messages, and chat hidden from players who `/ignore` the sender
- **Messages that match:** one look for every message, with colours you can change, clickable homes, warps, kits, names and commands, and announcements on a timer
- **Money:** `/balance`, `/pay`, `/paytoggle`, `/baltop`, `/eco`, and an economy service other plugins can use, as Vault is used on Paper
- **Selling:** `/sell`, `/worth`, `/setworth`, with prices in the config
- **Moderation:** `/mute`, `/unmute`, `/tempban`, `/kickall`
- **Jails:** `/setjail`, `/deljail`, `/jails`, `/jail`, `/unjail`, with times and allowed commands
- **Information:** `/seen`, `/playtime`, `/whois`, `/near`, `/getpos`, `/compass`, `/depth`, `/ping`, `/rules`, `/motd`
- **Kits:** `/kit`, `/kits`, `/showkit`, `/createkit`, `/delkit`, with cooldowns, per-kit permissions and a first-join kit. Kits made in game keep enchantments and names.
- **AFK:** `/afk [message]`, auto-AFK when a player stands still, an optional AFK kick, and an optional `[AFK]` tag in the tab list
- **Admin:** `/heal`, `/feed`, `/broadcast`, `/broadcastworld`, `/god`, `/fly`, `/speed`, `/flyspeed`, `/walkspeed`, `/repair`, `/kitreset`, `/lightning`, `/suicide`
- **Import:** `/calcentials import essentials` brings warps over from EssentialsX, and each player's homes and balance when they're next online
- **Join and quit:** custom join and quit messages, a first-join welcome and the message of the day
- **Languages:** English, Simplified Chinese, Japanese, Spanish and Brazilian Portuguese

As in EssentialsX, most commands take another player's name, with a `.others` permission, and work from the console: `/fly Alex`, `/god Alex off`, `/speed 5 Alex`, `/spawn Alex`, `/home Alex:base`, `/kit starter Alex`.

Calcentials does not copy commands that Calcite or vanilla already has. Use Calcite's `/gmc`, `/gms`, `/gma` and `/gmsp`, and vanilla's `/msg`, `/tell`, `/w`, `/time`, `/weather`, `/tp`, `/give`, `/ban`, `/kick` and `/effect`.

Every permission node has the form `calcentials.<command>`.

## What works today

Calcentials targets the Calcite plugin API `calcite_v1` and is built for Calcite main from 2026-12-20. The 2026-12-18 nightly runs console commands for plugins, tells them which item a player holds, sets hunger, and sends them vanilla teleports and commands. So `/feed`, `/heal`, the kicks, `/tempban`, `/sell hand`, `/back` after vanilla `/tp` and mutes for `/msg` work there, along with homes, warps, the spawns, teleport requests, `/tpr` on loaded local terrain, jails, kits, the economy and chat formatting. From the 2026-12-20 nightly on, `/tempban` uses Calcite's own ban list, and from the next one `/tpr` loads places without moving the player. On an older nightly, from 2026-12-16 on, the rest works, and a command that needs something newer says so. The [status page](https://github.com/TrygveDev/calcentials/blob/main/docs/status.md) has the details.

## Why it's fast

A Calcite plugin runs in the server process, in each region's tick. Calcentials follows Calcite's rules for fast plugins:

- **It keeps no global state.** Data is in host-owned records. Server records that many players change, such as balances and mail, are written only in the global phase, so regions never race.
- **It handles no movement, damage or death events.** The movement, combat and mob death paths have no plugin code. Auto-AFK checks the player list every 20 seconds instead.
- **It makes no cross-region calls.** A teleport request or a reply is a message to the other player's region.
- **It reads each record once.** A command reads each record it needs once and writes it once at most.

## Install

1. Stop the server. Put `calcentials.calcite` in its `plugins/` folder. Do not unpack the file.
2. Add `calcentials` to `trusted-plugins` in `calcite.properties`. That grants the `console` and `moderation` capabilities, which `/heal`'s effects, `/suicide`, `/lightning`, `/tempban`, `/kickall` and the AFK kick need. Older Calcite nightlies also need it to load any prebuilt plugin.
3. Start the server. Calcentials writes its config to `plugins/calcentials/config.toml`.

The [documentation](https://github.com/TrygveDev/calcentials#documentation) lists every command, permission and config option, and how to move over from EssentialsX.

Calcentials is MIT-licensed and not affiliated with EssentialsX.
