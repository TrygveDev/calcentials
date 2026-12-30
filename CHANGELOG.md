# Changelog

All notable changes to Calcentials are listed here. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and Calcentials uses [Semantic Versioning](https://semver.org/).

## [Unreleased]

## [0.6.0] - 2026-12-30

### Added

- `/day`, `/noon`, `/night` and `/midnight` set the time, and `/sun`, `/rain` (`/storm`) and `/thunder` the weather, for everyone. The console can use them too.
- New permissions, for operators of level 2: `calcentials.time` and `calcentials.weather`.

## [0.5.1] - 2026-12-29

### Changed

- The Calcite SDK is from 2026-12-29.

### Fixed

- Calcentials crashed servers on processors without AVX2, such as Intel's from before 2013. It now runs on every processor Calcite's Legacy builds run on.

## [0.5.0] - 2026-12-28

Calcentials 0.5.0 needs Calcite 1.0 or later. Restart the server to update: it asks for one more capability, `player_admin`, so `/plugin reload` can't load it.

### Added

- `/homes`, `/warps` and `/kits` open as menus. A home is a bed whose colour comes from its name, and a click goes there. A right-click on a kit shows what's in it. `/home`, `/warp` and `/kit` without a name open them too. With `menus = false`, or on a Calcite that can't show them, they answer in chat as before.
- `/showkit` shows the kit's real items, with their enchantments and names.
- `/warpicon` sets the item a warp has in the menu.
- `/hat`, `/more`, `/itemname`, `/itemlore` and `/trash`.
- `/invsee` shows what another player carries and wears, as it was when you opened it.
- `/ptime` and `/pweather` change the time and weather for you alone.
- `home_limits` gives more homes to players with `calcentials.sethome.multiple.<name>`, such as a rank.
- A teleport delay counts down over the hotbar. It stops within a second when the player walks off, instead of at the end.
- Tab completion for homes, warps, kits, jails, items and players, in the commands that take them.
- Other plugins can ask whether a player is jailed, through the service `calcentials.moderation`. A trade or shop plugin can then refuse jailed players. [Moderation service](docs/moderation-service.md) is the guide for plugin authors ([#23](https://github.com/TrygveDev/calcentials/pull/23), thanks to [GHE-Dev](https://github.com/GHE-Dev)).
- A build for Windows on Arm64.
- New permissions. For everyone: `calcentials.hat` and `calcentials.trash`. For operators of level 2: `calcentials.more`, `calcentials.itemname`, `calcentials.itemlore`, `calcentials.invsee`, `calcentials.ptime` and `calcentials.pweather`.

### Changed

- `/kit <name> <player>` and `/warp <name> <player>` take a player's name, `@s` or `@p`, and no other selectors.
- The Calcite SDK is from 2026-12-27.
- The logo, banner and images have a warm look: orange instead of blue.

### Fixed

- `/fly`, `/god`, `/speed`, `/fspeed` and `/walkspeed` failed on Calcite 1.0, which asks plugins for the `player_admin` capability to change what a player can do.
- Names of homes, warps, kits and jails can have letters outside a to z, such as `主城`, and `player:home` works again. Calcite 1.0 refused both before the command ran.

## [0.4.0] - 2026-12-21

Back up the `plugins-data` folder, beside the world's, before you update. Calcentials moves its data to a new format the first time it loads, and an older version doesn't see data that has moved.

### Added

- `/staffchat` (`/sc`) for the staff, `/clearchat` (`/cc`), and `/mutechat` (`/lockchat`) to turn public chat off and back on.
- `@name` in chat tells that player, over their hotbar and with a sound. Turn it off with `chat_mentions`.
- `announcements` go out to everyone in turn, one every `announcement_minutes`.
- `chat_cooldown_seconds` makes players wait between chat messages.
- `%prefix%` in `chat_format` is the prefix another plugin gave the player, such as a rank.
- Messages have parts to click: homes, warps, kits, `/baltop`'s pages, the commands in hints, players' names, and buttons on a teleport request. Your own messages in `config.toml` can have links and commands too, with `<click:...>` and `<hover:show_text:...>`. What players type never becomes clickable.
- `/baltop [page]` shows up to the 40 richest.
- `/tpaccept [player]` and `/tpdeny [player]` answer only that player's request, so an old button can't accept someone else.
- A player who is online hears of new mail, `/mail sendall` too, and payments at once, with a sound. `sounds = false` turns the sounds off.
- New permissions, for operators of level 2: `calcentials.staffchat`, `calcentials.clearchat`, `calcentials.mutechat` and `calcentials.chat.bypass`.

### Changed

- Every message has a new look. They share six colours, start with ✔ when something worked and ✖ when it didn't, and give the hint after it in grey. Lists, headings and announcements look the same everywhere. Change the colours with `color_primary`, `color_text`, `color_value`, `color_success`, `color_error` and `color_muted`.
- The default `motd`, `rules`, `broadcast_format` and `first_join_message` have the new look too. If `config.toml` still has the old defaults, players get the new ones.
- With `chat_format`, a message goes out as one broadcast instead of a message to each player, unless someone online ignores the sender.
- When someone ignores the sender and there's no `chat_format`, chat now stays signed, where Calcite can leave players out of a message.
- Joins, quits, chat, commands, teleports and payments no longer cost more with each player who has ever joined. The directory, balances, mail and moderation were one record each for the whole server, read in full every time. They're now a small record for each player.
- Commands start faster, as the SDK no longer decodes a command's input once for each command Calcentials has.
- The parsed config is kept between commands. A reload still takes effect at once.
- New images, icon and trailer.
- `/mail sendall` counts everyone who has joined, also those whose mailbox is full. A player who missed more than 50 letters to everyone gets the newest 50.

### Fixed

- `/sell` could take the items and not pay. Calcite drops a message between a plugin's parts when a tick has no time left, as when several players join at once, and the money was in one. A sale now counts until it's in the account, and pays once.
- Joins and quits could be lost the same way. Then `/seen` said that a player had been online for over 20,000 days, `/playtime` missed that visit, and `/mail` and `/pay` didn't know a new player. The timer now finds them within 20 seconds.
- On a server that thousands of players have joined, a join or a quit could take longer than the 10 ms Calcite gives a plugin in a tick. Five of those within a minute turn the plugin off until the server restarts.
- Chat works with other plugins' chat filters. Calcentials leaves a message alone if another plugin cancelled it, and `chat_format` and `/ignore` no longer undo a filter's work: hidden words show as `#`, and players a plugin leaves out stay left out.
- A message that ends in `\` no longer shows a colour tag as text after it.
- The directory could reach the 1 MiB Calcite stores in one record, at a little over 4,000 players. After that, joins and quits would no longer have been saved.

## [0.3.1] - 2026-12-21

### Changed

- Teleports reuse player data and parsed settings. `/rtp` checks newly requested chunks on the next tick, and `/tpaall` prepares the shared part of the request once for everyone.

### Fixed

- `/rtp`, `/tpr` and `/wild` keep players in place while the destination chunk loads. They check the ground and space for the player before teleporting, including after a teleport delay. A failed load or unsafe destination no longer sends the player into the sky or uses their cooldown.

### Server compatibility

- Loading new chunks requires [Calcite #1222](https://github.com/ellipog/calcite/pull/1222). Older builds can use already loaded terrain in the player's region.
- Clearing fall damage from before a successful plugin teleport requires the server fix in [Calcite #1339](https://github.com/ellipog/calcite/pull/1339). Updating Calcentials alone cannot clear a fall.

## [0.3.0] - 2026-12-20

### Added

- `/whois` shows whether a player is banned, for how long and why: from Calcite's ban list, or a `/tempban` on a server without plugin bans.

### Changed

- `/tempban` puts the ban in Calcite's own ban list, with its end, where the server has plugin bans ([ellipog/calcite#1209](https://github.com/ellipog/calcite/pull/1209), in the 2026-12-20 nightly) and grants `moderation`. Calcite lifts the ban when the time is up, so it no longer waits for Calcentials's timer or needs the console. The ban is by UUID, so it holds if the player changes their name. A player who's online is kicked with the console where it can. Calcite won't replace a ban, so `/tempban` on a player who's banned already says to `/pardon` them first. Calcentials now asks for the `moderation` capability, and uses vanilla's `/ban` as before where it isn't granted.
- `/tpr` reads places in other regions with Calcite's terrain reads ([ellipog/calcite#1222](https://github.com/ellipog/calcite/pull/1222)), so a place that's loaded there is landed on at once. A place that isn't loaded yet is loaded while the player stays where they are, and they go straight to the ground once it's there, with any teleport delay, instead of waiting high above it. If it doesn't load within 15 seconds, or every place it tries is unsafe, the player hears why and can use `/tpr` again at once. Where Calcite can't do this, or is loading as many places this way as it will at once, the player waits above the place as before.
- Calcentials builds against Calcite main from 2026-12-20 ([`ebc63ba`](https://github.com/ellipog/calcite/commit/ebc63baf6c2ff05902111837a5a35bea28642b87)), with Calx `0.1.0-nightly.202612171854`, and declares `api_version = "1.5"`. It still loads on older nightlies, from 2026-12-16 on.
- `/sell`'s usage in the plugin directory listing shows `hand`.

## [0.2.0] - 2026-12-19

### Added

- `/sell hand` sells the stack in your hand, `/worth` shows what the item in your hand sells for, with `/worth all` for your whole inventory, and `/repair hand` repairs the item in your hand. They read the selected hotbar slot with Calcite's `player_selected_slot` ([ellipog/calcite#899](https://github.com/ellipog/calcite/pull/899)), in the 2026-12-18 nightly.
- Calcentials now supports English, Simplified Chinese, Japanese, Spanish and Brazilian Portuguese. It uses each player's client language when available and the `language` setting otherwise.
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
- `/worth`, `/sell` and `/setworth`, with prices in `worth` in the config
- `chat_format`, which formats chat by cancelling each message and sending it again. Players who `/ignore` the sender don't see it.
- `/fly` and `/speed`, which change a player's abilities
- Commands take another player's name, as in EssentialsX, with a `.others` node for each: `/god`, `/fly`, `/speed`, `/heal`, `/feed`, `/spawn`, `/warp`, `/back`, `/kit`, `/afk`, `/getpos`, `/tptoggle`, `/tpauto`, `/msgtoggle`, `/paytoggle` and `/socialspy`. They also work from the console, which reports to the server log.
- `on` and `off` for the toggles, such as `/fly Alex off` and `/god on`
- Other players' homes with `player:home`, for `/home`, `/sethome`, `/delhome` and `/homes`, and `/renamehome`
- `/flyspeed` and `/walkspeed`, `max_fly_speed`, `max_walk_speed` and `calcentials.speed.bypass`
- `/warpinfo`, `warp_permissions` for a node per warp, and `/warp` with no name lists the warps
- `/settpr`, which sets where `/tpr` sends players in each world
- `/tpoffline`, `/bottom`, `/repair` (`/fix`), `/kitreset` and `/broadcastworld` (`/bcw`)
- `/socialspy`, and `/mail clearall` to clear everyone's mail
- `/kit` and `/ignore` with no name list kits and ignored players
- Aliases from EssentialsX: `/godmode`, `/tgm`, `/strike`, `/thor` and `/bcast`
- `/createkit` and `/delkit`. Kits made in game keep each item whole, with enchantments and names, and can have their own cooldown or be taken once.
- `/calcentials import essentials` imports each player's balance with their homes, once
- An economy service, `calcentials.economy`, so other plugins can read balances and make deposits, withdrawals and transfers, as Vault does on Paper. [Economy service](docs/economy-service.md) is the guide. Calcentials now asks for the `messaging` capability, and loads without the service where Calcite can't share services yet.
- A spawn for each world: `/setspawn world` sets the spawn of the world you stand in, and `/delspawn [world]` removes it. `/spawn` and `respawn_at_spawn` use a world's own spawn where it has one.
- `afk_prefix`, as EssentialsX's `afk-list-name`: shown before an AFK player's name in the tab list, in chat and above their head. It's off by default. Calcentials now asks for the `virtual` capability for it.
- `cancel_afk_on_move`, as in EssentialsX: an AFK player is back as soon as they walk into another block, and moving cancels a teleport delay at once. It's off by default, because Calcite does extra work for every step while a plugin listens for walking.

### Changed

- `/god` is vanilla's invulnerable flag alone, and Calcentials no longer listens for damage, the busiest event, so hits cost no plugin call. The server saves the flag with the player, so god mode now lasts until it's turned off, as in EssentialsX. As in creative, it doesn't save a player from the void or `/kill`.
- `/ignore` hides public chat without `chat_format` too. Chat stays signed unless an online player ignores the sender, and then that message goes to everyone else as `<name> message`.
- `/bottom` reads the column below the player in one call instead of a call for each block, and finds places in worlds that go lower than y -64
- The 20-second timer writes the auto-AFK record only when someone moved, left or went AFK
- Calcentials builds against Calcite's 2026-12-18 nightly ([`f95637c`](https://github.com/ellipog/calcite/commit/f95637c0e544e6843db247b9683d0c78e40c3362)), with Calx `0.1.0-nightly.202612171854`, and declares `api_version = "1.1"`. It still loads on older nightlies. Calcite from the 2026-12-17 nightly on runs console commands for plugins ([ellipog/calcite#871](https://github.com/ellipog/calcite/pull/871)) and broadcasts for them, and sends them `command_preprocess` and `player_teleport`. So `/suicide`, `/lightning`, `/tempban`, `/kickall`, the AFK kick and `/heal`'s effects work on a live server, `/r` works after vanilla `/msg`, mutes and `/ignore` apply to `/msg`, `/back` returns from vanilla `/tp`, and jailed players can't teleport out.
- On a live server, Calcite from the 2026-12-16 nightly on has world names and player languages ([ellipog/calcite#207](https://github.com/ellipog/calcite/pull/207)), so homes, warps, the spawns, `/tpa` and sending players to jail work there. It shares services between plugins ([ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263)), so the economy service works, and sends chat to plugins ([ellipog/calcite#503](https://github.com/ellipog/calcite/pull/503)), so `chat_format`, mutes and `/ignore` work for chat. Commands and tasks can read blocks ([ellipog/calcite#477](https://github.com/ellipog/calcite/pull/477)), so `/tpr`, `/top`, `/bottom` and `/jump` work there, and it tells plugins when a player respawns ([ellipog/calcite#529](https://github.com/ellipog/calcite/pull/529)), so `respawn_at_spawn` works and jailed players respawn in their jail.
- `/heal` fills health with Calcite's `player_heal` ([ellipog/calcite#542](https://github.com/ellipog/calcite/pull/542)), in the player's region, and runs console commands only to clear effects and fill hunger. So it restores health on a live server, where Calcite can't run console commands for plugins yet.
- A player's death becomes their `/back` when they respawn, and Calcentials no longer listens for `entity_death`. Calcite sends that event for every mob that dies but not for players ([ellipog/calcite#566](https://github.com/ellipog/calcite/pull/566)), so the handler cost a plugin call for each mob and never set `/back`. Now `/back` after a death works on a live server.
- Calcentials's own teleports set `/back` themselves, so `/back` works on a live server, where Calcite doesn't send `player_teleport` to plugins yet. `/top` and `/bottom` now set `/back` too.
- `starting_balance` is a number, such as `12.5`, instead of text. Change `starting_balance = "12.50"` to `starting_balance = 12.5` in `config.toml`.
- The `player_teleport` handler runs at `Late` priority instead of `Observe`, so it can cancel a jailed player's teleports
- `/god` also makes the player invulnerable, so it works while Calcite doesn't send damage events to plugins
- Social spy is a toggle, `/socialspy`, instead of a permission, and `calcentials.socialspy` defaults to operators
- `/heal` clears all effects, as in EssentialsX
- `/feed` and `/heal`'s hunger use Calcite's `player_set_food` ([ellipog/calcite#1129](https://github.com/ellipog/calcite/pull/1129)) in the player's region, instead of a console command. `/feed` gives saturation 10, as EssentialsX does. `/heal` still clears effects as the console.
- `afk_prefix` is a prefix layer of Calcentials's own ([ellipog/calcite#902](https://github.com/ellipog/calcite/pull/902)), in front of another plugin's prefix, such as a rank, instead of taking its place. On an older Calcite it takes the player's prefix, as before.
- `/repair` with anything but `hand` or `all` says how to use it
- `/kit` tells the player when one of the kit's items doesn't exist, and gives nothing, instead of giving part of the kit
- Kits from the config no longer need Calcite's `item_make`, so they work on a live server today
- Broadcasts, `/helpop` and AFK and join announcements reach each player as a message when Calcite's live server can't broadcast for plugins yet
- The Calcite SDK is updated to Calcite's main branch, which runs plugin commands on a live server

### Fixed

- `/god` turned god mode on for a player who came back with it still on. It now goes by the player's invulnerable flag.
- With `afk_kick_minutes` set, a server that can't run console commands stopped the 20-second timer at the kick, so auto-AFK and the end of mutes and jails stopped too. The timer now goes on, and a temporary ban the console can't lift yet is tried again.
- `/bottom` on a server that can't read blocks says the server refused it, instead of that there's nowhere lower to stand
- Broadcasts, `/helpop` and join messages show in the server log on servers that can't broadcast for plugins, as they would with a real broadcast. A `/broadcast` from the console with no one online showed nothing at all.
- The economy service reads its calls as Calcite sends them now, with the calling plugin's ID before the arguments. A call to a function other than `0` fails with `not_found`.
- `/tpr` works on a live server, where the random place is rarely loaded. The player waits above the place until it loads, then lands on the ground. If it's unsafe, they move above another place, and if nothing works out within 15 seconds, they go back. The landing doesn't change `/back`, and a player who leaves while waiting goes back where they started when they join.
- A `/tpr` that the teleport cooldown stopped no longer starts the `/tpr` cooldown
- `/tpr` to a place in the player's own region that isn't loaded yet waits above it, as it does for a place in another region, instead of failing with `not_found`
- macOS builds link, so releases include macOS on Apple Silicon. The SDK's C shim is compiled without LTO, which made ld64 drop its functions ([#4](https://github.com/TrygveDev/calcentials/issues/4)).
- Commands no longer treat an offline player as online. Calcite finds players who have left by name, so Calcentials checks that they're online.
- A first-join kit that Calcite couldn't make stopped the join handler. The player now gets the welcome and a message about the kit.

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

[Unreleased]: https://github.com/TrygveDev/calcentials/compare/v0.6.0...HEAD
[0.6.0]: https://github.com/TrygveDev/calcentials/compare/v0.5.1...v0.6.0
[0.5.1]: https://github.com/TrygveDev/calcentials/compare/v0.5.0...v0.5.1
[0.5.0]: https://github.com/TrygveDev/calcentials/compare/v0.4.0...v0.5.0
[0.4.0]: https://github.com/TrygveDev/calcentials/compare/v0.3.1...v0.4.0
[0.3.1]: https://github.com/TrygveDev/calcentials/compare/v0.3.0...v0.3.1
[0.3.0]: https://github.com/TrygveDev/calcentials/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/TrygveDev/calcentials/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/TrygveDev/calcentials/releases/tag/v0.1.0
