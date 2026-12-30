# Permissions

Every Calcentials node has the form `calcentials.<command>`. Most players need only the defaults. Grant or take away nodes in your permission plugin to change who can use what. As in EssentialsX, a `.others` node lets a player use a command on someone else.

Calcite checks a node in this order. First it asks the permission provider, if a plugin has claimed it. If there is no provider, it uses the node's default. **Everyone** means every player has the node. **Op 2** means operators of level 2 or higher have it. **Nobody** means no one has it until it's granted.

| Node | Default | Commands |
| --- | --- | --- |
| `calcentials.home` | Everyone | `/home`, `/homes` |
| `calcentials.home.others` | Op 2 | `/home player:name`, `/homes <player>` |
| `calcentials.sethome` | Everyone | `/sethome`, `/delhome`, `/renamehome` |
| `calcentials.sethome.others` | Op 2 | `/sethome player:name`, `/renamehome player:name` |
| `calcentials.delhome.others` | Op 2 | `/delhome player:name` |
| `calcentials.sethome.unlimited` | Op 2 | No limit on homes for `/sethome` |
| `calcentials.sethome.multiple.<name>` | Nobody | The number of homes [`home_limits`](configuration.md#more-homes-for-some-players) gives `<name>` |
| `calcentials.warp` | Everyone | `/warp`, `/warps` |
| `calcentials.warp.others` | Op 2 | `/warp <name> <player>` |
| `calcentials.warpinfo` | Op 2 | `/warpinfo` |
| `calcentials.setwarp` | Op 2 | `/setwarp`, `/delwarp`, `/warpicon` |
| `calcentials.spawn` | Everyone | `/spawn` |
| `calcentials.spawn.others` | Op 2 | `/spawn <player>` |
| `calcentials.setspawn` | Op 2 | `/setspawn`, `/delspawn` |
| `calcentials.back` | Everyone | `/back` |
| `calcentials.back.others` | Op 2 | `/back <player>` |
| `calcentials.tpself` | Everyone | `/tpself` |
| `calcentials.tpa` | Everyone | `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto` |
| `calcentials.tpaall` | Op 2 | `/tpaall` |
| `calcentials.tptoggle.others` | Op 2 | `/tptoggle <player>`, `/tpauto <player>` |
| `calcentials.tpr` | Everyone | `/tpr` |
| `calcentials.settpr` | Op 2 | `/settpr` |
| `calcentials.tpoffline` | Op 2 | `/tpoffline` |
| `calcentials.teleport.bypass` | Op 2 | No teleport delay or cooldown, and no `/tpr` cooldown |
| `calcentials.reply` | Everyone | `/r` |
| `calcentials.mail` | Everyone | `/mail` |
| `calcentials.mail.sendall` | Op 2 | `/mail sendall` |
| `calcentials.mail.clearall` | Op 2 | `/mail clearall` |
| `calcentials.ignore` | Everyone | `/ignore` |
| `calcentials.msgtoggle` | Everyone | `/msgtoggle` |
| `calcentials.msgtoggle.others` | Op 2 | `/msgtoggle <player>` |
| `calcentials.socialspy` | Op 2 | `/socialspy` |
| `calcentials.socialspy.others` | Op 2 | `/socialspy <player>` |
| `calcentials.helpop` | Everyone | `/helpop` |
| `calcentials.helpop.receive` | Op 2 | Gets `/helpop` messages |
| `calcentials.staffchat` | Op 2 | `/staffchat`, and reading it |
| `calcentials.clearchat` | Op 2 | `/clearchat` |
| `calcentials.mutechat` | Op 2 | `/mutechat` |
| `calcentials.chat.bypass` | Op 2 | Chats while `/mutechat` is on, with no `chat_cooldown_seconds`, and keeps their chat after `/clearchat` |
| `calcentials.heal` | Op 2 | `/heal` |
| `calcentials.heal.others` | Op 2 | `/heal <player>` |
| `calcentials.feed` | Op 2 | `/feed` |
| `calcentials.feed.others` | Op 2 | `/feed <player>` |
| `calcentials.broadcast` | Op 2 | `/broadcast` |
| `calcentials.broadcastworld` | Op 2 | `/broadcastworld` |
| `calcentials.afk` | Everyone | `/afk` |
| `calcentials.afk.others` | Op 2 | `/afk <player>` |
| `calcentials.afk.kickexempt` | Op 2 | Never kicked for being AFK |
| `calcentials.god` | Op 2 | `/god` |
| `calcentials.god.others` | Op 2 | `/god <player>` |
| `calcentials.fly` | Op 2 | `/fly` |
| `calcentials.fly.others` | Op 2 | `/fly <player>` |
| `calcentials.speed` | Op 2 | `/speed`, `/flyspeed`, `/walkspeed` |
| `calcentials.speed.others` | Op 2 | `/speed`, `/flyspeed` and `/walkspeed` with a player |
| `calcentials.speed.bypass` | Op 2 | Speeds up to the game's fastest, past `max_fly_speed` and `max_walk_speed` |
| `calcentials.repair` | Op 2 | `/repair` |
| `calcentials.hat` | Everyone | `/hat` |
| `calcentials.trash` | Everyone | `/trash` |
| `calcentials.more` | Op 2 | `/more` |
| `calcentials.itemname` | Op 2 | `/itemname` |
| `calcentials.itemlore` | Op 2 | `/itemlore` |
| `calcentials.invsee` | Op 2 | `/invsee` |
| `calcentials.time` | Op 2 | `/day`, `/noon`, `/night`, `/midnight` |
| `calcentials.weather` | Op 2 | `/sun`, `/rain`, `/thunder` |
| `calcentials.ptime` | Op 2 | `/ptime` |
| `calcentials.pweather` | Op 2 | `/pweather` |
| `calcentials.motd` | Everyone | `/motd` |
| `calcentials.rules` | Everyone | `/rules` |
| `calcentials.kit` | Everyone | `/kit`, `/kits`, `/showkit` |
| `calcentials.kit.others` | Op 2 | `/kit <name> <player>` |
| `calcentials.kitreset` | Op 2 | `/kitreset` |
| `calcentials.kitreset.others` | Op 2 | `/kitreset <name> <player>` |
| `calcentials.createkit` | Op 2 | `/createkit` |
| `calcentials.delkit` | Op 2 | `/delkit` |
| `calcentials.top` | Op 2 | `/top` |
| `calcentials.bottom` | Op 2 | `/bottom` |
| `calcentials.ping` | Everyone | `/ping` |
| `calcentials.seen` | Everyone | `/seen` |
| `calcentials.whois` | Op 2 | `/whois` |
| `calcentials.playtime` | Everyone | `/playtime` |
| `calcentials.near` | Op 2 | `/near` |
| `calcentials.getpos` | Everyone | `/getpos` |
| `calcentials.getpos.others` | Op 2 | `/getpos <player>` |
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
| `calcentials.paytoggle.others` | Op 2 | `/paytoggle <player>` |
| `calcentials.baltop` | Everyone | `/baltop` |
| `calcentials.eco` | Op 3 | `/eco` |
| `calcentials.worth` | Everyone | `/worth` |
| `calcentials.sell` | Everyone | `/sell` |
| `calcentials.setworth` | Op 3 | `/setworth` |
| `calcentials.import` | Op 3 | `/calcentials import essentials` |

## Notes

- `calcentials.kit` covers every kit. With `kit_permissions = true` in the [config](configuration.md), each kit also needs `calcentials.kits.<name>`, such as `calcentials.kits.starter`. These nodes aren't registered, so without a permission plugin only operators of level 4 have them.
- `max_homes` in the [config](configuration.md) is the home limit for everyone. `home_limits` raises it for players with `calcentials.sethome.multiple.<name>`, and `calcentials.sethome.unlimited` removes it.
- With `warp_permissions = true`, each warp also needs `calcentials.warps.<name>`, such as `calcentials.warps.hub`. Like the kit nodes, these aren't registered.
- The console can use every command that names a player, without the `.others` nodes.

Coming from EssentialsX? [Coming from EssentialsX](migrating-from-essentialsx.md#permission-nodes) shows which Calcentials node to grant in place of each EssentialsX node.

If you need a node that is not here, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose).
