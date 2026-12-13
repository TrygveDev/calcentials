# Configuration

On first start, Calcentials writes `plugins/calcentials/config.toml` with every option and a comment for each. Edit the file and restart the server to apply the changes.

Messages use Calcite's markup: colours such as `<green>` and `<gold>`, and styles such as `<bold>` and `<italic>`. In a message, `%player%` is the player's name.

| Option | Default | What it does |
| --- | --- | --- |
| `max_homes` | `3` | How many homes a player can set. `calcentials.sethome.unlimited` removes the limit. |
| `tpa_timeout_seconds` | `120` | How long a teleport request stays open. |
| `spawn_on_first_join` | `true` | Whether new players go to the spawn when they first join. This only works if a spawn is set. |
| `motd` | two lines | The message of the day, one string for each line. Players see it on join and with `/motd`. |
| `broadcast_format` | `<dark_red>[<red>Broadcast<dark_red>] <white>%message%` | The format for `/broadcast`. `%message%` is the message. |
| `first_join_message` | `<light_purple>Welcome <white>%player%<light_purple> to the server!` | Sent to everyone when a player joins for the first time. Set it to `""` to turn it off. |
| `kits` | a starter kit | The kits, one item on each line: `kit item count`. |
| `kit_cooldown_seconds` | `86400` | How long a player waits before taking the same kit again. `0` means no wait. |
| `import_worlds` | Paper defaults | EssentialsX world names and the Calcite worlds they import into, one `old=new` per line, for `/calcentials import essentials`. |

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

If you leave out `count`, it is 1. A player needs a free main-inventory slot for each line of the kit.

## Where data is stored

Calcite stores Calcentials's data. The server operator does not need to set anything up.

- **For each player:** homes, the `/back` location, kit cooldowns, and whether they joined before.
- **For the server:** the spawn and the warps.
- **For each online player, until they leave:** AFK, god mode, the `/r` target and an open teleport request.

Places are stored with the world's name, so they stay valid after a restart.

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

A world with no mapping keeps its EssentialsX name. [Importing homes and warps](migrating-from-essentialsx.md#importing-homes-and-warps) has the full steps.
