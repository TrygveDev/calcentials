<h1 align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.png">
    <img src="assets/banner-light.png" alt="Calcentials: essential commands for Calcite servers. A pixel village with a portal, a chest, a house, a market stall and a jail." width="100%">
  </picture>
</h1>

**Calcentials is a set of essential commands for [Calcite](https://calcitemc.com) servers.** It gives you homes, warps, teleport requests, mail, an economy, mutes, jails, kits, AFK and the other everyday features that EssentialsX gives Paper servers.

The name is Calcite and Essentials put together. It is one native [Calx](https://calxlang.com) file.

[![CI](https://github.com/TrygveDev/calcentials/actions/workflows/ci.yml/badge.svg)](https://github.com/TrygveDev/calcentials/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

> [!IMPORTANT]
> Calcentials targets the Calcite plugin API `calcite_v1` and is built for Calcite main from 2026-12-20. The 2026-12-18 nightly runs console commands for plugins, tells them which item a player holds, sets hunger, and sends them vanilla teleports and commands. So `/feed`, `/heal`, the kicks, `/tempban`, `/sell hand`, `/back` after vanilla `/tp` and mutes for `/msg` work there, along with homes, warps, the spawns, teleport requests, `/tpr` on loaded local terrain, jails, kits, the economy and chat formatting. From the 2026-12-20 nightly on, `/tempban` uses Calcite's own ban list, and from the next one `/tpr` loads places without moving the player. On an older nightly, from 2026-12-16 on, the rest works, and a command that needs something newer says so. See [Status](docs/status.md).

## Features

| | Commands |
| --- | --- |
| **Homes** | `/sethome`, `/home`, `/delhome`, `/renamehome`, `/homes`, with a per-player limit, and `player:home` for other players' homes |
| **Warps** | `/setwarp`, `/warp`, `/delwarp`, `/warps`, `/warpinfo`, with optional per-warp permissions |
| **Spawn** | `/setspawn`, `/spawn`, `/delspawn`, a spawn for each world if you want one, first-join spawn, and respawning at spawn |
| **Teleporting** | `/back`, `/tpself` (zero-distance teleport), `/tpr` (random teleport) with `/settpr`, `/tpoffline`, `/top`, `/bottom`, `/jump`, and teleport delays and cooldowns |
| **Teleport requests** | Buttons to accept or decline, `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto`, `/tpaall` |
| **Messages** | `/r` for vanilla `/msg`, `/mail` to offline players, `/ignore`, `/msgtoggle`, `/helpop`, `/socialspy` |
| **Chat** | A chat format with the player's prefix, name and world, `@name` mentions, `/staffchat`, `/clearchat`, `/mutechat`, a wait between messages, and chat hidden from players who `/ignore` the sender |
| **Messages that match** | One look for every message, with [colours you can change](docs/configuration.md#colours), clickable homes, warps, kits, names and commands, and [announcements](docs/configuration.md) on a timer |
| **Money** | `/balance`, `/pay`, `/paytoggle`, `/baltop`, `/eco`, and an [economy service](docs/economy-service.md) other plugins can use, as Vault is used on Paper |
| **Selling** | `/sell`, `/worth`, `/setworth`, with prices in the config |
| **Moderation** | `/mute`, `/unmute`, `/tempban`, `/kickall` |
| **Jails** | `/setjail`, `/deljail`, `/jails`, `/jail`, `/unjail`, with times and allowed commands |
| **Information** | `/seen`, `/playtime`, `/whois`, `/near`, `/getpos`, `/compass`, `/depth`, `/ping`, `/rules`, `/motd` |
| **Kits** | `/kit`, `/kits`, `/showkit`, `/createkit`, `/delkit`, with cooldowns, per-kit permissions and a first-join kit. Kits made in game keep enchantments and names. |
| **AFK** | `/afk [message]`, auto-AFK when a player stands still, an optional AFK kick, and an optional `[AFK]` tag in the tab list |
| **Admin** | `/heal`, `/feed`, `/broadcast`, `/broadcastworld`, `/god`, `/fly`, `/speed`, `/flyspeed`, `/walkspeed`, `/repair`, `/kitreset`, `/lightning`, `/suicide` |
| **Import** | `/calcentials import essentials` brings warps over from EssentialsX, and each player's homes and balance when they're next online |
| **Join and quit** | Custom join and quit messages, a first-join welcome and the message of the day |
| **Languages** | English, Simplified Chinese, Japanese, Spanish and Brazilian Portuguese. Set the [fallback language](docs/configuration.md#language) in `config.toml`. |

As in EssentialsX, most commands take another player's name, with a `.others` permission, and work from the console: `/fly Alex`, `/god Alex off`, `/speed 5 Alex`, `/spawn Alex`, `/home Alex:base`, `/kit starter Alex`.

Calcentials does not copy commands that Calcite or vanilla already has. Use Calcite's `/gmc`, `/gms`, `/gma` and `/gmsp`. Use vanilla's `/msg`, `/tell`, `/w`, `/time`, `/weather`, `/tp`, `/give`, `/ban`, `/kick` and `/effect`.

Every permission node has the form `calcentials.<command>`. [Permissions](docs/permissions.md) lists them with their defaults.

| | |
| --- | --- |
| ![Homes: a farm, a house and a mine, with /home farm, /home and /home mine](assets/directory/gallery-homes.png) | ![A map with /spawn, /warp market, /tpa Alex, /tpr and /back](assets/directory/gallery-travel.png) |
| ![An economy: /baltop's three richest players and a stall for /sell](assets/directory/gallery-money.png) | ![Mutes, bans and jails that end when the time is up](assets/directory/gallery-staff.png) |

## Why one file?

A Calcite plugin runs in the server process, in each region's tick. Calcentials follows Calcite's rules for fast plugins:

- **It keeps no global state.** Data is in host-owned records: small records for each player, and a few for the server. No record holds every player, so chat, joins and payments cost the same however many have joined. Balances, mail and other data that many players change are written only in the global phase, so regions never race.
- **It handles no movement, damage or death events.** It subscribes only to join, quit, respawn, command, teleport and chat, so the movement, combat and mob death paths have no plugin code. Auto-AFK checks the player list every 20 seconds instead, god mode is vanilla's invulnerable flag, and respawning sets `/back` to where the player died.
- **It makes no cross-region calls.** A teleport request or a reply is a message to the other player's region.
- **It reads each record once.** A command reads each record it needs once and writes it once at most.

All of this fits in [`calcentials.calx`](calcentials.calx). [Architecture](docs/architecture.md) has the details.

## Install

1. Download `calcentials.calcite` from the [latest release](https://github.com/TrygveDev/calcentials/releases/latest).
2. Stop the server. Put `calcentials.calcite` in its `plugins/` folder. Do not unpack the file.
3. Add `calcentials` to `trusted-plugins` in `calcite.properties`. Calcite from 2026-12-19 on loads it without this, but only a trusted plugin gets the `console` and `moderation` capabilities. `/heal`'s effects, `/suicide`, `/lightning`, `/kickall` and the AFK kick need `console`, and `/tempban` needs `moderation` or `console`. You can grant them in `plugins/capabilities.toml` instead.

   ```properties
   trusted-plugins=calcentials
   ```

4. Start the server. Calcentials writes its config to `plugins/calcentials/config.toml`.

You can also build Calcentials from source. See [Building](#building).

## Documentation

- [Commands](docs/commands.md): every command, its arguments and permission
- [Permissions](docs/permissions.md): nodes, defaults and which commands use them
- [Configuration](docs/configuration.md): every option in `config.toml`
- [Coming from EssentialsX](docs/migrating-from-essentialsx.md): what maps over and what is different
- [Economy service](docs/economy-service.md): how other plugins read and change balances
- [Moderation service](docs/moderation-service.md): how other plugins ask whether a player is jailed
- [Architecture](docs/architecture.md): how the plugin is built and why
- [Status](docs/status.md): what works on Calcite today
- [Brand](docs/brand.md): the logo, colours and fonts

## Building

You need [Calx](https://calxlang.com). Use the version in [`.calx-version`](.calx-version).

```sh
# Linux and macOS
curl -fsSL https://calxlang.com/install.sh | CALX_VERSION=$(cat .calx-version) sh
```

```powershell
# Windows
$env:CALX_VERSION = Get-Content .calx-version; irm https://calxlang.com/install.ps1 | iex
```

Then:

```sh
calx check --plugin calcentials.calx   # type-check
sh test/run.sh                    # smoke test against a mock Calcite host
sh scripts/package.sh             # build dist/calcentials.calcite for this system
```

The Calcite SDK is in [`vendor/calcite-sdk`](vendor/), pinned to a Calcite commit. [`scripts/update-sdk.sh`](scripts/update-sdk.sh) updates it.

## Contributing

Contributions are welcome: bug reports, ports of more EssentialsX features, docs and tests. Read [CONTRIBUTING.md](CONTRIBUTING.md) to get started.

This project follows a [Code of Conduct](CODE_OF_CONDUCT.md). To report a security issue, see [SECURITY.md](SECURITY.md).

## License

[MIT](LICENSE). The vendored Calcite SDK in `vendor/calcite-sdk` is MIT-licensed by its authors. See [`vendor/calcite-sdk/LICENSE`](vendor/calcite-sdk/LICENSE).

Calcentials is not affiliated with EssentialsX.
