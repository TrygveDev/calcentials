# Changelog

All notable changes to Calcentials are listed here. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and Calcentials uses [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- Import homes and warps from EssentialsX with `/calcentials import essentials`, mapping world names with the `import_worlds` config option. Needs the `files` capability

## [0.1.0] - 2026-12-12

### Added

- Homes: `/sethome`, `/home`, `/delhome`, `/homes`, with a configurable limit and `calcentials.sethome.unlimited`
- Warps: `/setwarp`, `/warp`, `/delwarp`, `/warps`
- Spawn: `/setspawn`, `/spawn`, and new players go to spawn on their first join
- `/back` to where a player was before a teleport, or where they died
- Teleport requests: `/tpa`, `/tpahere`, `/tpaccept` (`/tpyes`), `/tpdeny` (`/tpno`), with a timeout
- `/r` (`/reply`), which works with vanilla `/msg`, `/tell` and `/w`
- Kits from the config, with a cooldown: `/kit`, `/kits`
- `/heal`, `/feed`, `/broadcast` (`/bc`), `/god`, `/top`, `/afk`, `/motd`, `/ping`
- Permission nodes of the form `calcentials.<command>`

[Unreleased]: https://github.com/TrygveDev/calcentials/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/TrygveDev/calcentials/releases/tag/v0.1.0
