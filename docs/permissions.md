# Permissions

Every Calcentials node has the form `calcentials.<command>`. Most players need only the defaults. Grant or take away nodes in your permission plugin to change who can use what.

Calcite checks a node in this order. First it asks the permission provider, if a plugin has claimed it. If there is no provider, it uses the node's default. **Everyone** means every player has the node. **Op 2** means operators of level 2 or higher have it. **Nobody** means no one has it until it's granted.

| Node | Default | Commands |
| --- | --- | --- |
| `calcentials.home` | Everyone | `/home`, `/homes` |
| `calcentials.sethome` | Everyone | `/sethome`, `/delhome` |
| `calcentials.sethome.unlimited` | Op 2 | No limit on homes for `/sethome` |
| `calcentials.warp` | Everyone | `/warp`, `/warps` |
| `calcentials.setwarp` | Op 2 | `/setwarp`, `/delwarp` |
| `calcentials.spawn` | Everyone | `/spawn` |
| `calcentials.setspawn` | Op 2 | `/setspawn` |
| `calcentials.back` | Everyone | `/back` |
| `calcentials.tpself` | Everyone | `/tpself` |
| `calcentials.tpa` | Everyone | `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto` |
| `calcentials.tpaall` | Op 2 | `/tpaall` |
| `calcentials.tpr` | Everyone | `/tpr` |
| `calcentials.teleport.bypass` | Op 2 | No teleport delay or cooldown, and no `/tpr` cooldown |
| `calcentials.reply` | Everyone | `/r` |
| `calcentials.mail` | Everyone | `/mail` |
| `calcentials.mail.sendall` | Op 2 | `/mail sendall` |
| `calcentials.ignore` | Everyone | `/ignore` |
| `calcentials.msgtoggle` | Everyone | `/msgtoggle` |
| `calcentials.socialspy` | Nobody | Sees every private message |
| `calcentials.helpop` | Everyone | `/helpop` |
| `calcentials.helpop.receive` | Op 2 | Gets `/helpop` messages |
| `calcentials.heal` | Op 2 | `/heal` |
| `calcentials.feed` | Op 2 | `/feed` |
| `calcentials.broadcast` | Op 2 | `/broadcast` |
| `calcentials.afk` | Everyone | `/afk` |
| `calcentials.afk.kickexempt` | Op 2 | Never kicked for being AFK |
| `calcentials.god` | Op 2 | `/god` |
| `calcentials.fly` | Op 2 | `/fly` |
| `calcentials.speed` | Op 2 | `/speed` |
| `calcentials.motd` | Everyone | `/motd` |
| `calcentials.rules` | Everyone | `/rules` |
| `calcentials.kit` | Everyone | `/kit`, `/kits`, `/showkit` |
| `calcentials.top` | Op 2 | `/top` |
| `calcentials.ping` | Everyone | `/ping` |
| `calcentials.seen` | Everyone | `/seen` |
| `calcentials.whois` | Op 2 | `/whois` |
| `calcentials.playtime` | Everyone | `/playtime` |
| `calcentials.near` | Op 2 | `/near` |
| `calcentials.getpos` | Everyone | `/getpos` |
| `calcentials.compass` | Everyone | `/compass` |
| `calcentials.depth` | Everyone | `/depth` |
| `calcentials.suicide` | Everyone | `/suicide` |
| `calcentials.lightning` | Op 2 | `/lightning` |
| `calcentials.mute` | Op 2 | `/mute`, `/unmute` |
| `calcentials.tempban` | Op 3 | `/tempban` |
| `calcentials.kickall` | Op 3 | `/kickall` |
| `calcentials.jail` | Op 2 | `/jail`, `/unjail`, `/jails` |
| `calcentials.setjail` | Op 2 | `/setjail`, `/deljail` |
| `calcentials.jail.exempt` | Op 2 | Can't be jailed while online |
| `calcentials.jump` | Op 2 | `/jump` |
| `calcentials.balance` | Everyone | `/balance` |
| `calcentials.balance.others` | Op 2 | `/balance <player>` |
| `calcentials.pay` | Everyone | `/pay`, `/paytoggle` |
| `calcentials.baltop` | Everyone | `/baltop` |
| `calcentials.eco` | Op 3 | `/eco` |
| `calcentials.worth` | Everyone | `/worth` |
| `calcentials.sell` | Everyone | `/sell` |
| `calcentials.setworth` | Op 3 | `/setworth` |
| `calcentials.import` | Op 3 | `/calcentials import essentials` |

## Notes

- `calcentials.kit` covers every kit. With `kit_permissions = true` in the [config](configuration.md), each kit also needs `calcentials.kits.<name>`, such as `calcentials.kits.starter`. These nodes aren't registered, so without a permission plugin only operators of level 4 have them.
- There is one home limit, `max_homes` in the [config](configuration.md). `calcentials.sethome.unlimited` removes it.
- `/heal` and `/feed` work on yourself and on other players with the same node.

Coming from EssentialsX? [Coming from EssentialsX](migrating-from-essentialsx.md#permission-nodes) shows which Calcentials node to grant in place of each EssentialsX node.

If you need a node that is not here, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose).
