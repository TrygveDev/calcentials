# Configuration

On first start, Calcentials writes `plugins/calcentials/config.toml` with every option and a comment for each. Edit the file and restart the server to apply the changes.

Messages use Calcite's markup: colours such as `<green>`, `<gold>` and `<#8ea2ff>`, and styles such as `<bold>` and `<italic>`. They can also use [Calcentials's own colours](#colours) and [clickable text](#clickable-text). In a message, `%player%` is the player's name.

| Option | Default | What it does |
| --- | --- | --- |
| `language` | `"en"` | [Language](#language) for the console, RCON and players whose client language is unknown or unsupported. |
| `color_primary`, `color_text`, `color_value`, `color_success`, `color_error`, `color_muted` | blue, light grey, white, green, red, grey | [The colours](#colours) of every message. |
| `sounds` | `true` | Whether a teleport request, new mail, a payment and a mention play a sound. |
| `menus` | `true` | Whether `/homes`, `/warps`, `/kits` and `/showkit` open as [menus](commands.md#menus). With `false`, they answer in chat. |
| `max_homes` | `3` | How many homes a player can set. `calcentials.sethome.unlimited` removes the limit. |
| `home_limits` | `[]` | [More homes for some players](#more-homes-for-some-players), such as a rank, one `name=count` per line. |
| `warp_permissions` | `false` | Whether each warp also needs its own node, `calcentials.warps.<name>`, to use it and see it in `/warps`. |
| `teleport_delay_seconds` | `0` | How long a player stands still before `/home`, `/warp`, `/spawn`, `/back`, `/tpself`, `/tpr`, `/jump` or an accepted request teleports them. The seconds show over the hotbar. If they move, it's cancelled. `0` teleports at once. |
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
| `broadcast_format` | `<primary><bold>Broadcast</bold> <muted>» <value>%message%` | The format for `/broadcast`. `%message%` is the message. |
| `first_join_message` | `<primary>Welcome <value>%player%<primary> to the server!` | Sent to everyone when a player joins for the first time. Set it to `""` to turn it off. |
| `announcements` | `[]` | Lines everyone gets in turn, such as a reminder to vote. Nothing is sent while no one is online. |
| `announcement_minutes` | `15` | Minutes between announcements. `0` sends none. |
| `afk_after_minutes` | `5` | How long a player stands still before they're marked AFK. `0` turns auto-AFK off. |
| `afk_kick_minutes` | `0` | How long a player stands still before they're kicked. `0` never kicks. It needs auto-AFK on. `calcentials.afk.kickexempt` is never kicked. |
| `cancel_afk_on_move` | `false` | Brings an AFK player back as soon as they walk into another block, as EssentialsX's `cancel-afk-on-move` does, and cancels a teleport delay as soon as the player moves. Without it, both wait for a check: AFK every 20 seconds, a teleport delay every second. It's off by default because while it's on, Calcite does extra work for every block every player walks across. Restart Calcentials after changing it. |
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
| `chat_format` | `""` | [The chat format](#chat-format). `""` keeps vanilla's chat. |
| `chat_mentions` | `true` | Whether `@` and a player's name in chat tells that player, over their hotbar and with a sound. `chat_format` also colours the name. |
| `chat_cooldown_seconds` | `0` | How long a player waits between chat messages. `0` means no wait. `calcentials.chat.bypass` skips it. |
| `import_worlds` | Paper's three worlds | For `/calcentials import essentials`: each EssentialsX world name and the world it is on this server, one `old=new` per line. |

## Language

Set `language` to `en` (English), `zh` (Simplified Chinese), `ja` (Japanese), `es` (Spanish) or `pt` (Brazilian Portuguese). Region tags such as `zh-CN`, `es_mx` and `pt-BR` also work. An unknown setting falls back to English.

Calcentials checks each player's client language when they join. If Calcite doesn't provide it, everyone uses `language` from `plugins/calcentials/config.toml`. This setting is separate from `calcite.properties`. Rejoin after changing the client language.

For example, with `language = "ja"`, the console gets Japanese replies. On a host that provides client languages, a Spanish player can send a teleport request to a Brazilian player. The sender gets confirmation in Spanish and the recipient gets the request in Portuguese.

Calcentials translates the defaults for `motd`, `rules`, `first_join_message` and `broadcast_format`. If you change one of these settings, everyone sees your version. For `motd` and `rules`, changing any line replaces the whole translation. Commands, item IDs, player messages and moderation reasons stay as written.

Messages that an older Calcentials wrote to `config.toml` and nobody changed count as the defaults too. So after an update, players get today's version in their own language.

## Colours

Every message uses six colours. Change them once, and every message follows:

| Option | Default | Name in a message | Used for |
| --- | --- | --- | --- |
| `color_primary` | `#8ea2ff` | `<primary>` | Headings and labels |
| `color_text` | `#c9d1e6` | `<text>` | Sentences |
| `color_value` | `white` | `<value>` | Names, numbers and places |
| `color_success` | `#7bd88f` | `<success>` | ✔ before what worked, and `on` |
| `color_error` | `#ff7b7b` | `<error>` | ✖ and what didn't work, and `off` |
| `color_muted` | `#8a91a8` | `<muted>` | Hints and less important lines |

A colour is one of vanilla's 16 names, such as `gold`, or `#rrggbb`. Anything else keeps the default. The names also work in your own messages:

```toml
color_primary = "gold"
join_message = "<success>+ <value>%player%"
```

## Clickable text

Your own messages can have links and commands to click, and text to show on hover, as in MiniMessage:

```toml
announcements = [
    "<primary>Vote for us with <click:run_command:/vote><value>/vote</click>",
    "<primary>Our site: <click:open_url:https://example.com><hover:show_text:'Click to open'><value>example.com</hover></click>",
]
```

| Tag | What a click does |
| --- | --- |
| `<click:run_command:/spawn>` | Runs the command as the player |
| `<click:suggest_command:/msg >` | Types it in the chat box |
| `<click:open_url:https://example.com>` | Opens the page. It must start with `https://` or `http://`. |
| `<click:copy_to_clipboard:text>` | Copies the text |

Put a value that has a `>` in single quotes. It works in `motd`, `rules`, `announcements`, `join_message`, `quit_message`, `first_join_message`, `broadcast_format` and `chat_format`. It doesn't work in what players type, or in `/broadcast` and `/broadcastworld` messages.

## More homes for some players

Each line of `home_limits` gives a number of homes to the players with one permission, as EssentialsX's `sethome-multiple` does:

```toml
max_homes = 3
home_limits = [
    "vip=10",
    "builder=25",
]
```

A player with `calcentials.sethome.multiple.vip` can set 10 homes, and one with `calcentials.sethome.multiple.builder` 25. If a player has more than one, the highest counts, and nobody gets fewer than `max_homes`. Give the nodes to your ranks in your permission plugin. They aren't registered, so without a permission plugin only operators of level 4 have them.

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
chat_format = "%prefix%<value>%player% <muted>» <text>%message%"
```

| Placeholder | What it is |
| --- | --- |
| `%player%` | The player's name. Clicking it starts a private message, unless the format has clickable text of its own. |
| `%prefix%` | The prefix another plugin gave the player, such as a rank, with its colours. Put the space after it in the prefix. |
| `%world%` | The world's name without `minecraft:`, such as `overworld` |
| `%message%` | The message |

Markup in the message is shown as typed. Calcite never changes a signed chat message, so Calcentials cancels each one and sends the formatted line to every player who doesn't `/ignore` the sender. Without `chat_format`, chat stays signed.

## Where data is stored

Calcite stores Calcentials's data. The server operator does not need to set anything up.

- **For each player:** homes, the `/back` location, kit cooldowns, whether they joined before, `/tptoggle`, `/tpauto`, when they last used `/tpr`, and where they were when they were jailed.
- **For the server:** the spawn, each world's own spawn, the warps and the jails; a directory of every player who has joined, with their first and last join, play time and where they left; balances; prices from `/setworth`; mail; and mutes, temporary bans, jailed players, ignore lists and who turned messages or payments off.
- **For each online player, until they leave:** AFK, god mode, the `/r` target, teleport requests, the last teleport, a waiting teleport delay and when they last chatted.
- **Until the server restarts:** whether `/mutechat` is on, and which announcement is next.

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
