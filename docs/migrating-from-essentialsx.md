# Coming from EssentialsX

Calcentials is a port of the most-used parts of EssentialsX for Calcite. It is not a full port. This page shows what maps over and what is different.

## What carries over

- **Command names and aliases.** `/sethome`, `/home`, `/warp`, `/spawn`, `/back`, `/tpa`, `/tpaccept`, `/tpyes`, `/tpr`, `/r`, `/mail`, `/ignore`, `/bal`, `/pay`, `/baltop`, `/eco`, `/seen`, `/whois`, `/mute`, `/tempban`, `/kit`, `/bc` and the others work as in EssentialsX.
- **Behaviour.** Homes are per player, warps are server-wide, `/back` covers teleports and deaths, teleport requests time out, teleports can have a delay and a cooldown, mail reaches offline players, and players go AFK when they stand still.

## What does not carry over

- **Data files.** Calcentials does not import EssentialsX `userdata/*.yml` or `warps/*.yml` yet. Players set their homes again, and balances start at `starting_balance`. An importer is welcome as a contribution ([#8](https://github.com/TrygveDev/calcentials/issues/8)).
- **Permission nodes.** Calcentials has its own `calcentials.*` nodes. Grant them in place of the EssentialsX ones. The table below maps them.
- **Config.** EssentialsX's `config.yml` and Calcentials's `config.toml` have different formats. [Configuration](configuration.md) lists Calcentials's options.
- **Kits.** In Calcentials, kits are lines in `config.toml`, not `kits.yml`. Items have no NBT, enchantments or names yet.

## Permission nodes

| EssentialsX node | Calcentials node |
| --- | --- |
| `essentials.home` | `calcentials.home` |
| `essentials.sethome` | `calcentials.sethome` |
| `essentials.sethome.multiple.unlimited` | `calcentials.sethome.unlimited` |
| `essentials.warp`, `essentials.warps.*` | `calcentials.warp` |
| `essentials.setwarp`, `essentials.delwarp` | `calcentials.setwarp` |
| `essentials.spawn` | `calcentials.spawn` |
| `essentials.setspawn` | `calcentials.setspawn` |
| `essentials.back`, `essentials.back.ondeath` | `calcentials.back` |
| `essentials.tpa`, `essentials.tpahere`, `essentials.tpaccept`, `essentials.tpdeny` | `calcentials.tpa` |
| `essentials.msg` (for `/r`) | `calcentials.reply` |
| `essentials.heal`, `essentials.heal.others` | `calcentials.heal` |
| `essentials.feed`, `essentials.feed.others` | `calcentials.feed` |
| `essentials.broadcast` | `calcentials.broadcast` |
| `essentials.afk` | `calcentials.afk` |
| `essentials.god` | `calcentials.god` |
| `essentials.motd` | `calcentials.motd` |
| `essentials.kit` | `calcentials.kit` |
| `essentials.kits.<name>` | `calcentials.kits.<name>`, with `kit_permissions = true` |
| `essentials.tpaall` | `calcentials.tpaall` |
| `essentials.tpacancel`, `essentials.tptoggle`, `essentials.tpauto` | `calcentials.tpa` |
| `essentials.tpr` | `calcentials.tpr` |
| `essentials.teleport.cooldown.bypass`, `essentials.teleport.timer.bypass` | `calcentials.teleport.bypass` |
| `essentials.mail`, `essentials.mail.send` | `calcentials.mail` |
| `essentials.mail.sendall` | `calcentials.mail.sendall` |
| `essentials.ignore` | `calcentials.ignore` |
| `essentials.msgtoggle` | `calcentials.msgtoggle` |
| `essentials.socialspy` | `calcentials.socialspy` |
| `essentials.helpop` | `calcentials.helpop` |
| `essentials.helpop.receive` | `calcentials.helpop.receive` |
| `essentials.afk.kickexempt` | `calcentials.afk.kickexempt` |
| `essentials.rules` | `calcentials.rules` |
| `essentials.balance` | `calcentials.balance` |
| `essentials.balance.others` | `calcentials.balance.others` |
| `essentials.pay`, `essentials.paytoggle` | `calcentials.pay` |
| `essentials.balancetop` | `calcentials.baltop` |
| `essentials.eco` | `calcentials.eco` |
| `essentials.seen` | `calcentials.seen` |
| `essentials.whois` | `calcentials.whois` |
| `essentials.playtime` | `calcentials.playtime` |
| `essentials.near` | `calcentials.near` |
| `essentials.getpos` | `calcentials.getpos` |
| `essentials.compass` | `calcentials.compass` |
| `essentials.depth` | `calcentials.depth` |
| `essentials.mute` | `calcentials.mute` |
| `essentials.tempban` | `calcentials.tempban` |
| `essentials.kickall` | `calcentials.kickall` |
| `essentials.lightning` | `calcentials.lightning` |
| `essentials.suicide` | `calcentials.suicide` |
| `essentials.top` | `calcentials.top` |
| `essentials.ping` | `calcentials.ping` |

## Commands Calcentials leaves to Calcite and vanilla

Calcite and vanilla Minecraft already have many EssentialsX commands. Calcentials does not add them a second time. [Commands](commands.md#not-in-calcentials) has the full list. The main ones:

- Game modes: Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`
- Private messages: vanilla `/msg`, `/tell`, `/w`. Calcentials's `/r` works with them.
- Time and weather: vanilla `/time` and `/weather`

## Not ported yet

These EssentialsX features are not in Calcentials yet. Some can be built today and are a good place to start contributing. Others need something Calcite's plugin API doesn't have yet.

Can be built today:

- Jails (`/setjail`, `/jail`, `/unjail`)
- `/jump`, `/bottom`, `/tpoffline`, `/renamehome`, `/warpinfo`, `/broadcastworld`
- An economy service other plugins can call, and `/sell` and `/worth`
- Importing EssentialsX homes, warps and balances ([#8](https://github.com/TrygveDev/calcentials/issues/8))
- Per-world spawns

Needs Calcite first:

- `/nick`, `/realname` and chat formatting: Calcite keeps signed chat as the player sent it ([D45](https://github.com/ellipog/calcite/blob/main/docs/decisions.md)), so a plugin can't change the name or format in it. For the same reason `/ignore` can't hide public chat.
- `/fly` and `/speed walk`: there's no call to change a player's abilities yet ([ellipog/calcite#185](https://github.com/ellipog/calcite/pull/185)).
- `/hat`, `/repair`, `/more`, `/itemname`, `/itemlore`, `/powertool`, `/condense`, `/skull`, `/book`: there's no way to read which item a player holds yet ([ellipog/calcite#184](https://github.com/ellipog/calcite/pull/184) adds the player's entity, which has it).
- `/workbench`, `/anvil`, `/enderchest`, `/invsee`, `/disposal`: virtual menus are plugin-run containers, without vanilla's crafting or a live view of another inventory.
- `/vanish`, `/ptime`, `/pweather`: these need per-player visibility, time and weather.
- `/sudo`: there's no call to run a command as a player.
- Signs (`[warp]`, `[kit]` and others): there's no call to read a sign's text.

Before you start, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose) so that others know what you are working on.
