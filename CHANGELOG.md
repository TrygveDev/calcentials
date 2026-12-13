# Changelog

All notable changes to Calcentials are listed here. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and Calcentials uses [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- `/calcentials import essentials` imports warps from EssentialsX, and each player's homes when they're next online, with `import_worlds` for world names ([#8](https://github.com/TrygveDev/calcentials/issues/8))
- Teleport delays and cooldowns for `/home`, `/warp`, `/spawn`, `/back`, `/tpr` and teleport requests, with `calcentials.teleport.bypass` ([#7](https://github.com/TrygveDev/calcentials/issues/7))
- `/tpself` teleports you to your current location without having to look up your coordinates
- `/tpr` (`/rtp`, `/wild`), a random teleport with its own cooldown
- `/tpacancel`, `/tptoggle`, `/tpauto` and `/tpaall`
- `/mail` to read, send, clear and mail everyone, reaching offline players
- `/ignore`, `/msgtoggle`, `/helpop` and social spy (`calcentials.socialspy`); mutes, ignores and `/msgtoggle` apply to vanilla `/msg`, `/tell` and `/w`
- An economy: `/balance`, `/pay`, `/paytoggle`, `/baltop` and `/eco`, with `starting_balance` and `currency_symbol`
- `/mute`, `/unmute`, `/tempban` and `/kickall`
- `/seen`, `/playtime`, `/whois`, `/near`, `/getpos`, `/compass`, `/depth` and `/rules` ([#5](https://github.com/TrygveDev/calcentials/issues/5))
- `/showkit`, per-kit permissions with `kit_permissions` ([#6](https://github.com/TrygveDev/calcentials/issues/6)), and a first-join kit
- `/afk [message]`, auto-AFK after `afk_after_minutes` standing still, and an optional AFK kick
- Custom join and quit messages, `respawn_at_spawn`, `/lightning` and `/suicide`
- A directory of every player who has joined, so commands work with offline players' names
- Jails: `/setjail`, `/deljail`, `/jails`, `/jail` and `/unjail`, with times, `jail_allowed_commands` and `calcentials.jail.exempt`. Jailed players go back to the jail when they join or respawn, can't teleport out, and go back to where they were when they're let out. `/whois` shows jails.
- `/jump` (`/jumpto`), which teleports a player onto the block they're looking at, up to `jump_max_distance`
- `/worth`, `/sell` and `/setworth`, with prices in `worth` in the config. `/sell hand` waits for Calcite to tell plugins which item a player holds.
- `chat_format`, which formats chat by cancelling each message and sending it again. Players who `/ignore` the sender don't see it.
- `/fly` and `/speed`, which change a player's abilities

### Changed

- `starting_balance` is a number, such as `12.5`, instead of text. Change `starting_balance = "12.50"` to `starting_balance = 12.5` in `config.toml`.
- The `player_teleport` handler runs at `Late` priority instead of `Observe`, so it can cancel a jailed player's teleports
- `/god` also makes the player invulnerable, so it works while Calcite doesn't send damage events to plugins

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
