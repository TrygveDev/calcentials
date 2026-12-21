# Configuration

On first start, Calcentials writes `plugins/calcentials/config.toml` with every option and a comment for each. Edit the file and restart the server to apply the changes.

Messages use Calcite's markup: colours such as `<green>` and `<gold>`, and styles such as `<bold>` and `<italic>`. In a message, `%player%` is the player's name.

| Option | Default | What it does |
| --- | --- | --- |
| `language` | `"en"` | [Language](#language) for the console, RCON and players whose client language is unknown or unsupported. |
| `max_homes` | `3` | How many homes a player can set. `calcentials.sethome.unlimited` removes the limit. |
| `warp_permissions` | `false` | Whether each warp also needs its own node, `calcentials.warps.<name>`, to use it and see it in `/warps`. |
| `teleport_delay_seconds` | `0` | How long a player stands still before `/home`, `/warp`, `/spawn`, `/back`, `/tpself`, `/tpr`, `/jump` or an accepted request teleports them. If they move, it's cancelled. `0` teleports at once. |
| `teleport_cooldown_seconds` | `0` | How long a player waits between teleports. `0` means no wait. |
| `tpa_timeout_seconds` | `120` | How long a teleport request stays open. |
| `tpr_radius` | `5000` | How far from the middle of the world `/tpr` can send a player, in blocks, in worlds where `/settpr` hasn't set a range. |
| `tpr_cooldown_seconds` | `300` | How long a player waits before using `/tpr` again. |
| `max_fly_speed` | `0.8` | How fast `/flyspeed 10` flies, from `0.2` to `1`, as in EssentialsX, where `1` is the fastest the game allows. `calcentials.speed.bypass` always gets `1`. |
| `max_walk_speed` | `0.8` | How fast `/walkspeed 10` walks, from `0.2` to `1`, as with `max_fly_speed`. |
| `spawn_on_first_join` | `true` | Whether new players go to the spawn when they first join. This only works if a spawn is set. |
| `respawn_at_spawn` | `false` | Whether players respawn at the spawn instead of at their bed, respawn anchor or the world spawn. A player who died in a world with its own spawn, from `/setspawn world`, respawns there. This only works if a spawn is set. |
| `motd` | two lines | The message of the day, one string for each line. Players see it on join and with `/motd`. |
| `rules` | three lines | The rules, one string for each line, shown with `/rules`. |
| `join_message` | `""` | What everyone sees when a player joins. `""` keeps vanilla's message. |
| `quit_message` | `""` | What everyone sees when a player leaves. `""` keeps vanilla's message. |
| `broadcast_format` | `<dark_red>[<red>Broadcast<dark_red>] <white>%message%` | The format for `/broadcast`. `%message%` is the message. |
| `first_join_message` | `<light_purple>Welcome <white>%player%<light_purple> to the server!` | Sent to everyone when a player joins for the first time. Set it to `""` to turn it off. |
| `afk_after_minutes` | `5` | How long a player stands still before they're marked AFK. `0` turns auto-AFK off. |
| `afk_kick_minutes` | `0` | How long a player stands still before they're kicked. `0` never kicks. It needs auto-AFK on. `calcentials.afk.kickexempt` is never kicked. |
| `cancel_afk_on_move` | `false` | Brings an AFK player back as soon as they walk into another block, as EssentialsX's `cancel-afk-on-move` does, and cancels a teleport delay as soon as the player moves. Without it, both wait for a check: AFK every 20 seconds, a teleport delay when it ends. It's off by default because while it's on, Calcite does extra work for every block every player walks across. Restart Calcentials after changing it. |
| `afk_prefix` | `""` | Shown before an AFK player's name in the tab list, in chat and above their head, such as `"<gray>[AFK] "`, as EssentialsX's `afk-list-name` does. `""` shows nothing. It's Calcentials's own prefix layer, so it goes in front of another plugin's prefix, such as a rank, and comes off when the player is back. On a Calcite from before prefix layers, it takes the place of the player's prefix instead. It needs the `virtual` capability. |
| `kits` | a starter kit | The kits, one item on each line: `kit item count`. Kits made in game with `/createkit` are saved apart from the config. |
| `kit_cooldown_seconds` | `86400` | How long a player waits before taking the same kit again. `0` means no wait. A kit made with `/createkit` can have its own cooldown. |
| `kit_permissions` | `false` | Whether each kit also needs its own node, `calcentials.kits.<name>`. |
| `first_join_kit` | `"starter"` | The kit new players get when they first join. `""` gives none. |
| `starting_balance` | `0.0` | The balance new players start with, such as `100` or `12.5`, rounded to the nearest cent. |
| `currency_symbol` | `"$"` | What's written before amounts of money. |
| `worth` | five items | What `/sell` pays for one of an item, one item on each line: `item=price`. |
| `jail_allowed_commands` | `msg`, `tell`, `w`, `r`, `reply`, `mail`, `rules`, `helpop` | The commands a jailed player can still use, without the slash. |
| `jump_max_distance` | `120` | How far `/jump` looks for a block, in blocks. |
| `chat_format` | `""` | The chat format. `%player%` is the player's name, `%world%` the world and `%message%` the message. `""` keeps vanilla's chat. |
| `import_worlds` | Paper's three worlds | For `/calcentials import essentials`: each EssentialsX world name and the world it is on this server, one `old=new` per line. |

## Language

Set `language` to `en` (English), `zh` (Simplified Chinese), `ja` (Japanese), `es` (Spanish) or `pt` (Brazilian Portuguese). Region tags such as `zh-CN`, `es_mx` and `pt-BR` also work. An unknown setting falls back to English.

Calcentials checks each player's client language when they join. If Calcite doesn't provide it, everyone uses `language` from `plugins/calcentials/config.toml`. This setting is separate from `calcite.properties`. Rejoin after changing the client language.

For example, with `language = "ja"`, the console gets Japanese replies. On a host that provides client languages, a Spanish player can send a teleport request to a Brazilian player. The sender gets confirmation in Spanish and the recipient gets the request in Portuguese.

Calcentials translates the defaults for `motd`, `rules`, `first_join_message` and `broadcast_format`. If you change one of these settings, everyone sees your version. For `motd` and `rules`, changing any line replaces the whole translation. Commands, item IDs, player messages and moderation reasons stay as written.

## Kits

Each line of `kits` adds one item to a kit. The lines are `kit item count`. All lines with the same kit name make one kit:

```toml
kits = [
    "starter minecraft:stone_sword 1",
    "starter minecraft:stone_pickaxe 1",
    "starter minecraft:bread 16",
    "builder minecraft:oak_planks 64",
    "builder minecraft:glass 32",
]
kit_cooldown_seconds = 86400
```

If you leave out `count`, it is 1. A player needs a free main-inventory slot for each line of the kit. A kit with an item ID that doesn't exist gives nothing, and the player is told which item is wrong.

For a kit with enchanted or named items, hold the items and use [`/createkit`](commands.md#kits) instead.

## Prices

Each line of `worth` sets what `/sell` pays for one of an item. The price is text with up to two decimals, such as `"0.50"`:

```toml
worth = [
    "minecraft:diamond=100",
    "minecraft:iron_ingot=5",
    "minecraft:wheat=0.50",
]
```

`/setworth` sets a price in game. It wins over the line in the config. An item with no price can't be sold.

## Chat format

`chat_format` is empty by default, which keeps vanilla's chat. Set it to format chat:

```toml
chat_format = "<gray>[%world%] <white>%player%<gray>: <white>%message%"
```

`%world%` is the world's name without `minecraft:`, such as `overworld`. Markup in the message is shown as typed. Calcite never changes a signed chat message, so Calcentials cancels each one and sends the formatted line to every player who doesn't `/ignore` the sender. Without `chat_format`, a message whose sender someone online ignores is sent the same way, as `<name> message`. Calcite has no call to read a player's prefix yet, so there is no prefix placeholder.

## Where data is stored

Calcite stores Calcentials's data. The server operator does not need to set anything up.

- **For each player:** homes, the `/back` location, kit cooldowns, whether they joined before, `/tptoggle`, `/tpauto`, when they last used `/tpr`, and where they were when they were jailed.
- **For the server:** the spawn, each world's own spawn, the warps and the jails; a directory of every player who has joined, with their first and last join, play time and where they left; balances; prices from `/setworth`; mail; and mutes, temporary bans, jailed players, ignore lists and who turned messages or payments off.
- **For each online player, until they leave:** AFK, god mode, the `/r` target, teleport requests, the last teleport and a waiting teleport delay.

Places are stored with the world's name, so they stay valid after a restart. Players are stored by UUID, so a player who changes their name keeps their balance, mail and history.

The first time Calcentials loads after an update from 0.3.1 or older, it moves the directory, balances, mail and moderation to a new format. Back up the `plugins-data` folder, beside the world's, first. An older Calcentials doesn't see data that has moved, so to go back, restore the backup too.

## Importing from EssentialsX

`import_worlds` maps the world names in EssentialsX homes and warps to this server's worlds, one mapping per line:

```toml
import_worlds = [
    "world=minecraft:overworld",
    "world_nether=minecraft:the_nether",
    "world_the_end=minecraft:the_end",
    "plots=minecraft:overworld",
]
```

A world with no mapping keeps its name. [Importing homes, warps and balances](migrating-from-essentialsx.md#importing-homes-warps-and-balances) has the steps.
