# Coming from EssentialsX

Calcentials is a port of the most-used parts of EssentialsX for Calcite. It is not a full port. This page shows what maps over and what is different.

## What carries over

- **Command names and aliases.** `/sethome`, `/home`, `/warp`, `/spawn`, `/back`, `/tpa`, `/tpaccept`, `/tpyes`, `/tpr`, `/r`, `/mail`, `/ignore`, `/bal`, `/pay`, `/baltop`, `/eco`, `/sell`, `/worth`, `/seen`, `/whois`, `/mute`, `/tempban`, `/jail`, `/jump`, `/kit`, `/bc` and the others work as in EssentialsX.
- **Behaviour.** Homes are per player, warps are server-wide, `/back` covers teleports and deaths, teleport requests time out, teleports can have a delay and a cooldown, mail reaches offline players, jailed players stay in jail until their time is up, and players go AFK when they stand still.
- **Spawns.** `/setspawn` and `/spawn` work as in EssentialsX. Calcentials also gives each world its own spawn if you want: `/setspawn world` sets one for the world you stand in, and `/delspawn` removes it. EssentialsX sets spawns per permission group, not per world, so this one is new.
- **Other players and the console.** Staff with a `.others` node can use commands on someone else, as in EssentialsX: `/fly Alex`, `/god Alex off`, `/speed 5 Alex`, `/home Alex:base`, `/warp hub Alex`, `/kit starter Alex`, `/spawn Alex`, `/back Alex`, `/heal Alex` and the toggles such as `/tptoggle Alex off`. The console can run them with a player name, so vote and reward plugins can keep calling `/kit <kit> <player>`.

## What does not carry over

- **Data files.** Homes, warps and balances import with `/calcentials import essentials` (see [below](#importing-homes-warps-and-balances)). The rest of EssentialsX's data files does not carry over.
- **Permission nodes.** Calcentials has its own `calcentials.*` nodes. Grant them in place of the EssentialsX ones. The table below maps them.
- **Config.** EssentialsX's `config.yml` and Calcentials's `config.toml` have different formats. [Configuration](configuration.md) lists Calcentials's options.
- **Looking in inventories.** `/invsee` shows what a player carries and wears, but you can't take or change anything in it.
- **Kits.** `kits.yml` doesn't import. Make each kit again in game: put its items in your inventory and run `/createkit <name> <delay>`, as in EssentialsX. These kits keep enchantments and names. Simple kits can also be lines in `config.toml`.
- **Prices.** In Calcentials, prices are lines in `config.toml`, not `worth.yml`. `/setworth` works as in EssentialsX.
- **Speed types.** EssentialsX's `/speed fly 5` is `/fspeed 5`, and `/speed walk 5` is `/walkspeed 5`. Plain `/speed 5` works as in EssentialsX.
- **Vault.** Plugins that took money through Vault and EssentialsX call Calcentials's economy service, `calcentials.economy`, instead. Amounts are whole cents. [Economy service](economy-service.md) maps Vault's calls to it.
- **Chat format.** `chat_format` uses `%prefix%`, `%player%`, `%world%` and `%message%`, not `{PREFIX}`, `{DISPLAYNAME}`, `{WORLDNAME}` and `{MESSAGE}`.

## Importing homes, warps and balances

Calcentials imports EssentialsX homes, warps and balances with one command, which you run once:

1. Copy EssentialsX's `userdata` and `warps` folders from `plugins/Essentials/` on the old server into `plugins/calcentials/files/essentials/`. Calcentials can only read files inside its own folder.
2. If your Paper worlds had names other than `world`, `world_nether` and `world_the_end`, add them to `import_worlds` in `plugins/calcentials/config.toml`, one `old=new` line each.
3. Run `/calcentials import essentials` from the console. Players with `calcentials.import` can run it too.

The log says how many files it found. Then:

- **Warps** import right away. Each gets the name of its EssentialsX file, which is the warp's name in lowercase with spaces and other symbols turned into `_`, so `Spawn Hub` becomes `spawn_hub`. Warps already set here keep their place.
- **Homes** import for each player the next time they're online, because Calcite keeps a player's records only while they're online. Players online when you run the command get theirs at once. Each player's file is read once, their homes keep their names, and they get a message that their homes are here. Homes a player has already set here keep their place, and imported homes don't count against `max_homes`.
- **Balances** import with the homes, when each player is next online, so `/baltop` fills up as players come back. A player's EssentialsX balance replaces the one they have here, once: running the import again never changes it, so money earned here since stays.
- **Skipped entries** get a warning in the log. Usually the warning names a world this server doesn't have. Map it in `import_worlds` and run the command again.

Keep the files where they are until your players have come back. Running the command again is safe: it reads every player's file once more, and only adds homes and warps that are missing, including ones deleted since. Balances import only once for each player.

Players EssentialsX knew skip the first-join welcome, spawn teleport and first-join kit. For a player who is new here, those wait until the import has checked for their file, which takes a moment.

Only homes, warps and balances import. Kits, kit cooldowns and the rest of EssentialsX's data stay behind.

## Permission nodes

| EssentialsX node | Calcentials node |
| --- | --- |
| `essentials.home` | `calcentials.home` |
| `essentials.home.others` | `calcentials.home.others` |
| `essentials.sethome`, `essentials.delhome`, `essentials.renamehome` | `calcentials.sethome` |
| `essentials.sethome.others`, `essentials.renamehome.others` | `calcentials.sethome.others` |
| `essentials.delhome.others` | `calcentials.delhome.others` |
| `essentials.sethome.multiple.unlimited` | `calcentials.sethome.unlimited` |
| `essentials.sethome.multiple.<name>` | `calcentials.sethome.multiple.<name>`, with [`home_limits`](configuration.md#more-homes-for-some-players) |
| `essentials.warp`, `essentials.warp.list` | `calcentials.warp` |
| `essentials.warps.<name>` | `calcentials.warps.<name>`, with `warp_permissions = true` |
| `essentials.warp.otherplayers` | `calcentials.warp.others` |
| `essentials.warpinfo` | `calcentials.warpinfo` |
| `essentials.setwarp`, `essentials.delwarp` | `calcentials.setwarp` |
| `essentials.spawn` | `calcentials.spawn` |
| `essentials.spawn.others` | `calcentials.spawn.others` |
| `essentials.setspawn` | `calcentials.setspawn` |
| `essentials.back`, `essentials.back.ondeath` | `calcentials.back` |
| `essentials.back.others` | `calcentials.back.others` |
| `essentials.tpa`, `essentials.tpahere`, `essentials.tpaccept`, `essentials.tpdeny` | `calcentials.tpa` |
| `essentials.msg` (for `/r`) | `calcentials.reply` |
| `essentials.heal` | `calcentials.heal` |
| `essentials.heal.others` | `calcentials.heal.others` |
| `essentials.feed` | `calcentials.feed` |
| `essentials.feed.others` | `calcentials.feed.others` |
| `essentials.broadcast` | `calcentials.broadcast` |
| `essentials.broadcastworld` | `calcentials.broadcastworld` |
| `essentials.afk` | `calcentials.afk` |
| `essentials.afk.others` | `calcentials.afk.others` |
| `essentials.god` | `calcentials.god` |
| `essentials.god.others` | `calcentials.god.others` |
| `essentials.fly` | `calcentials.fly` |
| `essentials.fly.others` | `calcentials.fly.others` |
| `essentials.speed`, `essentials.speed.fly`, `essentials.speed.walk` | `calcentials.speed` |
| `essentials.speed.others` | `calcentials.speed.others` |
| `essentials.speed.bypass` | `calcentials.speed.bypass` |
| `essentials.repair`, `essentials.repair.all` | `calcentials.repair` |
| `essentials.hat` | `calcentials.hat` |
| `essentials.more` | `calcentials.more` |
| `essentials.itemname` | `calcentials.itemname` |
| `essentials.itemlore` | `calcentials.itemlore` |
| `essentials.disposal` | `calcentials.trash` |
| `essentials.invsee` | `calcentials.invsee` |
| `essentials.time.set` | `calcentials.time` |
| `essentials.weather`, `essentials.thunder` | `calcentials.weather` |
| `essentials.ptime` | `calcentials.ptime` |
| `essentials.pweather` | `calcentials.pweather` |
| `essentials.motd` | `calcentials.motd` |
| `essentials.kit`, `essentials.kits` | `calcentials.kit` |
| `essentials.kits.<name>` | `calcentials.kits.<name>`, with `kit_permissions = true` |
| `essentials.kit.others` | `calcentials.kit.others` |
| `essentials.kitreset` | `calcentials.kitreset` |
| `essentials.kitreset.others` | `calcentials.kitreset.others` |
| `essentials.createkit` | `calcentials.createkit` |
| `essentials.delkit` | `calcentials.delkit` |
| `essentials.tpaall` | `calcentials.tpaall` |
| `essentials.tpacancel`, `essentials.tptoggle`, `essentials.tpauto` | `calcentials.tpa` |
| `essentials.tptoggle.others`, `essentials.tpauto.others` | `calcentials.tptoggle.others` |
| `essentials.tpr` | `calcentials.tpr` |
| `essentials.settpr` | `calcentials.settpr` |
| `essentials.tpoffline` | `calcentials.tpoffline` |
| `essentials.teleport.cooldown.bypass`, `essentials.teleport.timer.bypass` | `calcentials.teleport.bypass` |
| `essentials.mail`, `essentials.mail.send` | `calcentials.mail` |
| `essentials.mail.sendall` | `calcentials.mail.sendall` |
| `essentials.mail.clearall` | `calcentials.mail.clearall` |
| `essentials.ignore` | `calcentials.ignore` |
| `essentials.msgtoggle` | `calcentials.msgtoggle` |
| `essentials.msgtoggle.others` | `calcentials.msgtoggle.others` |
| `essentials.socialspy` | `calcentials.socialspy` |
| `essentials.socialspy.others` | `calcentials.socialspy.others` |
| `essentials.helpop` | `calcentials.helpop` |
| `essentials.helpop.receive` | `calcentials.helpop.receive` |
| `essentials.afk.kickexempt` | `calcentials.afk.kickexempt` |
| `essentials.rules` | `calcentials.rules` |
| `essentials.balance` | `calcentials.balance` |
| `essentials.balance.others` | `calcentials.balance.others` |
| `essentials.pay`, `essentials.paytoggle` | `calcentials.pay` |
| `essentials.paytoggle.others` | `calcentials.paytoggle.others` |
| `essentials.balancetop` | `calcentials.baltop` |
| `essentials.eco` | `calcentials.eco` |
| `essentials.seen` | `calcentials.seen` |
| `essentials.whois` | `calcentials.whois` |
| `essentials.playtime` | `calcentials.playtime` |
| `essentials.near` | `calcentials.near` |
| `essentials.getpos` | `calcentials.getpos` |
| `essentials.getpos.others` | `calcentials.getpos.others` |
| `essentials.compass` | `calcentials.compass` |
| `essentials.depth` | `calcentials.depth` |
| `essentials.mute` | `calcentials.mute` |
| `essentials.tempban` | `calcentials.tempban` |
| `essentials.kickall` | `calcentials.kickall` |
| `essentials.jail`, `essentials.togglejail`, `essentials.jails` | `calcentials.jail` |
| `essentials.setjail`, `essentials.deljail` | `calcentials.setjail` |
| `essentials.jail.exempt` | `calcentials.jail.exempt` |
| `essentials.jump` | `calcentials.jump` |
| `essentials.worth` | `calcentials.worth` |
| `essentials.sell` | `calcentials.sell` |
| `essentials.setworth` | `calcentials.setworth` |
| `essentials.lightning` | `calcentials.lightning` |
| `essentials.suicide` | `calcentials.suicide` |
| `essentials.top` | `calcentials.top` |
| `essentials.bottom` | `calcentials.bottom` |
| `essentials.ping` | `calcentials.ping` |

## Commands Calcentials leaves to Calcite and vanilla

Calcite and vanilla Minecraft already have many EssentialsX commands. Calcentials does not add them a second time. [Commands](commands.md#not-in-calcentials) has the full list. The main ones:

- Game modes: Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`
- Private messages: vanilla `/msg`, `/tell`, `/w`. Calcentials's `/r` works with them.
- Time and weather with an argument: vanilla `/time` and `/weather`. Calcentials has `/day`, `/night`, `/sun`, `/rain` and [a few more](commands.md#time-and-weather).

## Not ported yet

These EssentialsX features are not in Calcentials yet. Most need something Calcite's plugin API doesn't have yet.

- `/nick` and `/realname`: Calcite keeps signed chat as the player sent it ([D45](https://github.com/ellipog/calcite/blob/main/docs/decisions.md)), and has no call to change the name a player shows with. Chat formatting works: with `chat_format` set, Calcentials cancels each message and sends the formatted line itself, with the prefix another plugin gave the player.
- `/vanish`, `/powertool`, `/condense`, `/skull`, `/book`: not written yet.
- `/workbench`, `/anvil`, `/enderchest`: virtual menus are plugin-run containers, without vanilla's crafting or a live view of another inventory.
- `/sudo`: there's no call to run a command as a player.
- `/burn` and `/ext`: Calcite can't change an entity's data for plugins yet, which setting a player's fire needs.
- Spawns for each permission group (`/setspawn <group>`): plugins can check a player's permissions, but can't read which group they're in.
- `/home` and `/sethome` for offline players: Calcite keeps a player's records only while they're online.
- Signs (`[warp]`, `[kit]` and others): there's no call to read a sign's text.

Missing something you need? [Open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose).
