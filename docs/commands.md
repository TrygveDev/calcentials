# Commands

`<angle brackets>` are required arguments and `[square brackets]` are optional. Players can run every command. The commands marked **console** can also be run from the server console.

Names of homes, warps and kits are not case-sensitive. `/home Base` and `/home base` go to the same home.

## Homes

| Command | Permission | What it does |
| --- | --- | --- |
| `/sethome [name]` | `calcentials.sethome` | Sets a home where you stand. The default name is `home`. If you are at your limit, you can only replace an existing home. |
| `/home [name]` | `calcentials.home` | Teleports you to a home. If you have no home with that name, it lists your homes. |
| `/delhome <name>` | `calcentials.sethome` | Deletes a home. |
| `/homes` | `calcentials.home` | Lists your homes. |

`max_homes` in the [config](configuration.md) sets how many homes a player can have. Players with `calcentials.sethome.unlimited` have no limit.

## Warps

| Command | Permission | What it does |
| --- | --- | --- |
| `/setwarp <name>` | `calcentials.setwarp` | Sets a warp where you stand, or moves an existing one. |
| `/warp <name>` | `calcentials.warp` | Teleports you to a warp. |
| `/delwarp <name>` | `calcentials.setwarp` | Deletes a warp. |
| `/warps` | `calcentials.warp` | Lists the warps. **console** |

## Spawn and back

| Command | Permission | What it does |
| --- | --- | --- |
| `/setspawn` | `calcentials.setspawn` | Sets the server spawn where you stand. |
| `/spawn` | `calcentials.spawn` | Teleports you to the spawn. |
| `/back` | `calcentials.back` | Teleports you back to where you were before your last teleport, or to where you died. |

`/back` remembers teleports from Calcentials, vanilla `/tp` and other plugins. Calcentials records them in the `player_teleport` event.

## Teleport requests

| Command | Permission | What it does |
| --- | --- | --- |
| `/tpa <player>` | `calcentials.tpa` | Asks to teleport to a player. |
| `/tpahere <player>` | `calcentials.tpa` | Asks a player to teleport to you. |
| `/tpaccept` (`/tpyes`) | `calcentials.tpa` | Accepts your open request. |
| `/tpdeny` (`/tpno`) | `calcentials.tpa` | Turns down your open request. |

A request stays open for `tpa_timeout_seconds`. A new request replaces the old one.

## Messaging

| Command | Permission | What it does |
| --- | --- | --- |
| `/r <message>` (`/reply`) | `calcentials.reply` | Replies to the last player you talked to. |

Vanilla's `/msg`, `/tell` and `/w` send private messages. Calcentials watches these commands. When you message a player or a player messages you, `/r` goes to that player. Replies look like vanilla whispers.

## Admin

| Command | Permission | What it does |
| --- | --- | --- |
| `/heal [player]` | `calcentials.heal` | Restores health and removes poison and wither. **console** |
| `/feed [player]` | `calcentials.feed` | Fills hunger and saturation. **console** |
| `/broadcast <message>` (`/bc`) | `calcentials.broadcast` | Sends a message to every player in `broadcast_format`. You can use markup in the message. **console** |
| `/god` | `calcentials.god` | Turns damage off for you, or back on. It lasts until you log out. |
| `/top` | `calcentials.top` | Teleports you to the highest block above you. |
| `/calcentials import essentials` | `calcentials.import` | Imports homes and warps from EssentialsX files in `plugins/calcentials/files/essentials/`, in the background. Progress goes to the server log. **console** |

From the console, `/heal` and `/feed` need a player name. They run vanilla `/effect` as the console, so Calcentials must be in `trusted-plugins`.

## Everyone

| Command | Permission | What it does |
| --- | --- | --- |
| `/afk` | `calcentials.afk` | Marks you as away, or back, and tells everyone. If you chat, you are back. |
| `/motd` | `calcentials.motd` | Shows the message of the day. Players also see it when they join. |
| `/kit <name>` | `calcentials.kit` | Gives you a kit if you have enough free slots and the kit is not on cooldown. |
| `/kits` | `calcentials.kit` | Lists the kits. **console** |
| `/ping` | `calcentials.ping` | Shows your latency. |

## Not in Calcentials

Calcite or vanilla already has these commands, so Calcentials does not add them:

| EssentialsX | Use instead |
| --- | --- |
| `/gmc`, `/gms`, `/gma`, `/gmsp`, `/gamemode` | Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`, or vanilla `/gamemode` |
| `/fly`, `/speed` | Calcite's `/calcite flyspeed` |
| `/msg`, `/tell`, `/w`, `/whisper` | Vanilla `/msg`, `/tell`, `/w` |
| `/day`, `/night`, `/time` | Vanilla `/time set day`, `/time set night` |
| `/sun`, `/storm`, `/weather` | Vanilla `/weather clear`, `/weather thunder` |
| `/tp`, `/tphere`, `/tppos` | Vanilla `/tp` |
| `/effect`, `/give`, `/kill`, `/clear` | Vanilla commands with the same names |
| `/tps` | Calcite's `/tps` and `/mspt` |
