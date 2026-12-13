<h1 align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/banner-dark.png">
    <img src="assets/banner-light.png" alt="Calcentials: essential commands for Calcite servers. /home, /warp, /spawn, /back, /tpa, /kit and /r, over a pixel landscape with a house." width="100%">
  </picture>
</h1>

**Calcentials is a set of essential commands for [Calcite](https://calcitemc.com) servers.** It gives you homes, warps, spawn, `/back`, teleport requests, kits and other features that EssentialsX gives Paper servers.

The name is Calcite and Essentials put together. It is one native [Calx](https://calxlang.com) file.

[![CI](https://github.com/TrygveDev/calcentials/actions/workflows/ci.yml/badge.svg)](https://github.com/TrygveDev/calcentials/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

> [!IMPORTANT]
> Calcentials targets the Calcite plugin API `calcite_v1`. Calcite's host does not run plugin commands, events and player calls yet; that work is in progress upstream. Calcentials builds and passes its tests today, and it will work on a server when Calcite's host supports these features. See [Status](docs/status.md).

## Features

| | Commands |
| --- | --- |
| **Homes** | `/sethome`, `/home`, `/delhome`, `/homes`, with a per-player limit |
| **Warps** | `/setwarp`, `/warp`, `/delwarp`, `/warps` |
| **Spawn** | `/setspawn`, `/spawn`, and new players go to spawn on their first join |
| **Back** | `/back` to where you were before a teleport, or where you died |
| **Teleport requests** | `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, with a timeout |
| **Reply** | `/r` answers the last player you talked to with vanilla `/msg`, `/tell` or `/w` |
| **Kits** | `/kit`, `/kits`, set in the config, with a cooldown |
| **Admin** | `/heal`, `/feed`, `/broadcast`, `/god`, `/top`, plus `/calcentials import essentials` for homes and warps from a Paper server |
| **Social** | `/afk`, `/motd`, `/ping`, a message of the day and a first-join welcome |

Calcentials does not copy commands that Calcite or vanilla already has. Use Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp` and `/calcite flyspeed`. Use vanilla's `/msg`, `/tell`, `/w`, `/time`, `/weather`, `/tp` and `/effect`.

Every permission node has the form `calcentials.<command>`. [Permissions](docs/permissions.md) lists them with their defaults.

## Why one file?

A Calcite plugin runs in the server process, in each region's tick. Calcentials follows Calcite's rules for fast plugins:

- **It keeps no global state.** Player data is in host-owned records: one saved record and one session record per player, and one saved record for the server.
- **It handles no movement events.** It subscribes only to join, command, teleport, chat, damage and death, so the movement path has no plugin code.
- **It makes no cross-region calls.** A teleport request or a reply is a message to the other player's region.
- **It reads each record once.** A command reads each record it needs once and writes it once at most.

All of this fits in [`calcentials.calx`](calcentials.calx), about 900 lines. You can read the whole plugin in one sitting. [Architecture](docs/architecture.md) has the details.

## Install

1. Download `calcentials.calcite` from the [latest release](https://github.com/TrygveDev/calcentials/releases/latest).
2. Stop the server. Put `calcentials.calcite` in its `plugins/` folder. Do not unpack the file.
3. Add `calcentials` to `trusted-plugins` in `calcite.properties`. Calcite needs this for every prebuilt plugin. `/heal` and `/feed` also need it, because they run console commands.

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

Contributions are welcome: bug reports, ports of more EssentialsX features, docs and tests. Read [CONTRIBUTING.md](CONTRIBUTING.md) to get started. Good first issues have the [`good first issue`](https://github.com/TrygveDev/calcentials/labels/good%20first%20issue) label.

This project follows a [Code of Conduct](CODE_OF_CONDUCT.md). To report a security issue, see [SECURITY.md](SECURITY.md).

## License

[MIT](LICENSE). The vendored Calcite SDK in `vendor/calcite-sdk` is MIT-licensed by its authors. See [`vendor/calcite-sdk/LICENSE`](vendor/calcite-sdk/LICENSE).

Calcentials is not affiliated with EssentialsX.
