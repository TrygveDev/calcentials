# Permissions

Calcentials uses the EssentialsX permission node names. If you already granted `essentials.home` or `essentials.tpa` in a permission plugin, those grants work for Calcentials.

Calcite checks a node in this order. First it asks the permission provider, if a plugin has claimed it. If there is no provider, it uses the node's default. **Everyone** means every player has the node. **Op 2** means operators of level 2 or higher have it.

| Node | Default | Commands |
| --- | --- | --- |
| `essentials.home` | Everyone | `/home`, `/homes` |
| `essentials.sethome` | Everyone | `/sethome`, `/delhome` |
| `essentials.sethome.unlimited` | Op 2 | No limit on homes for `/sethome` |
| `essentials.warp` | Everyone | `/warp`, `/warps` |
| `essentials.setwarp` | Op 2 | `/setwarp`, `/delwarp` |
| `essentials.spawn` | Everyone | `/spawn` |
| `essentials.setspawn` | Op 2 | `/setspawn` |
| `essentials.back` | Everyone | `/back` |
| `essentials.tpa` | Everyone | `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny` |
| `essentials.msg` | Everyone | `/r` |
| `essentials.heal` | Op 2 | `/heal`, `/feed` |
| `essentials.broadcast` | Op 2 | `/broadcast` |
| `essentials.afk` | Everyone | `/afk` |
| `essentials.god` | Op 2 | `/god` |
| `essentials.motd` | Everyone | `/motd` |
| `essentials.kit` | Everyone | `/kit`, `/kits` |
| `essentials.top` | Op 2 | `/top` |
| `essentials.ping` | Everyone | `/ping` |

## Differences from EssentialsX

- EssentialsX has one node for each kit (`essentials.kits.<name>`). Calcentials uses `essentials.kit` for all kits.
- EssentialsX has numbered home limits (`essentials.sethome.multiple.<group>`). Calcentials has one limit in `max_homes` and the `essentials.sethome.unlimited` node.
- `/heal` and `/feed` use one node, `essentials.heal`, for yourself and for other players.

If you need any of these, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose).
