# Permissions

Every Calcentials node has the form `calcentials.<command>`. Most players need only the defaults. Grant or take away nodes in your permission plugin to change who can use what.

Calcite checks a node in this order. First it asks the permission provider, if a plugin has claimed it. If there is no provider, it uses the node's default. **Everyone** means every player has the node. **Op 2** means operators of level 2 or higher have it.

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
| `calcentials.tpa` | Everyone | `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny` |
| `calcentials.reply` | Everyone | `/r` |
| `calcentials.heal` | Op 2 | `/heal` |
| `calcentials.feed` | Op 2 | `/feed` |
| `calcentials.broadcast` | Op 2 | `/broadcast` |
| `calcentials.afk` | Everyone | `/afk` |
| `calcentials.god` | Op 2 | `/god` |
| `calcentials.motd` | Everyone | `/motd` |
| `calcentials.kit` | Everyone | `/kit`, `/kits` |
| `calcentials.top` | Op 2 | `/top` |
| `calcentials.ping` | Everyone | `/ping` |
| `calcentials.import` | Op 2 | `/calcentials import essentials` |

## Notes

- `calcentials.kit` covers every kit. There is no node for each kit yet ([#6](https://github.com/TrygveDev/calcentials/issues/6)).
- There is one home limit, `max_homes` in the [config](configuration.md). `calcentials.sethome.unlimited` removes it.
- `/heal` and `/feed` work on yourself and on other players with the same node.

Coming from EssentialsX? [Coming from EssentialsX](migrating-from-essentialsx.md#permission-nodes) shows which Calcentials node to grant in place of each EssentialsX node.

If you need a node that is not here, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose).
