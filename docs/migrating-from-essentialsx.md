# Coming from EssentialsX

Calcentials is a port of the most-used parts of EssentialsX for Calcite. It is not a full port. This page shows what maps over and what is different.

## What carries over

- **Command names and aliases.** `/sethome`, `/home`, `/warp`, `/spawn`, `/back`, `/tpa`, `/tpaccept`, `/tpyes`, `/r`, `/kit`, `/bc` and the others work as in EssentialsX.
- **Behaviour.** Homes are per player, warps are server-wide, `/back` covers teleports and deaths, and teleport requests time out.

## What does not carry over

- **Data files.** Homes and warps import with `/calcentials import essentials` (see [below](#importing-homes-and-warps)). Everything else in EssentialsX's data files does not carry over.
- **Permission nodes.** Calcentials has its own `calcentials.*` nodes. Grant them in place of the EssentialsX ones. The table below maps them.
- **Config.** EssentialsX's `config.yml` and Calcentials's `config.toml` have different formats. [Configuration](configuration.md) lists Calcentials's options.
- **Kits.** In Calcentials, kits are lines in `config.toml`, not `kits.yml`. Items have no NBT, enchantments or names yet.

## Importing homes and warps

Calcentials imports EssentialsX homes (`userdata/<uuid>.yml`) and warps (`warps/<name>.yml`) in one run:

1. Stop the server.
2. Copy EssentialsX's `userdata` and `warps` folders into `plugins/calcentials/files/essentials/`, so the files are at `plugins/calcentials/files/essentials/userdata/<uuid>.yml` and `plugins/calcentials/files/essentials/warps/<name>.yml`. Calcentials can only read inside its own folder.
3. Check that `import_worlds` in `plugins/calcentials/config.toml` maps each Paper world name to the world it has on this server (one `old=new` per line). The defaults cover Paper's `world`, `world_nether` and `world_the_end`. A name with no mapping is used as it is.
4. Start the server and run `/calcentials import essentials` from the console, or as a player with the `calcentials.import` permission. This needs the `files` capability, which Calcentials requests in `plugin.toml`.

The import runs in the background, one file at a time, and logs what it does. Each home goes into that player's record and each warp into the server's, under the same name (name matching ignores case, as everywhere in Calcentials). Entries already there with the same name are replaced; other entries are kept, so it is safe to run the import again after fixing the config.

Two kinds of entry are skipped, with a warning in the log for each:

- A home or warp in a world that is not loaded on this server. Add a line to `import_worlds` for it and run the import again.
- The homes of a player who has not joined this server yet. Calcentials writes a player's homes under the player record the server knows by UUID, so that player needs to join once first. Run the import again afterwards to pick their homes up.

Only homes and warps import. Money, last login, kit cooldowns and the rest of EssentialsX's userdata stay behind. A player whose homes imported counts as having joined before, so they do not get the first-join welcome or spawn teleport.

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
| `essentials.kit`, `essentials.kits.*` | `calcentials.kit` |
| `essentials.top` | `calcentials.top` |
| `essentials.ping` | `calcentials.ping` |

## Commands Calcentials leaves to Calcite and vanilla

Calcite and vanilla Minecraft already have many EssentialsX commands. Calcentials does not add them a second time. [Commands](commands.md#not-in-calcentials) has the full list. The main ones:

- Game modes: Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`
- Private messages: vanilla `/msg`, `/tell`, `/w`. Calcentials's `/r` works with them.
- Time and weather: vanilla `/time` and `/weather`

## Not ported yet

These EssentialsX features are not in Calcentials yet. Each one is a good place to start contributing:

- Economy (`/balance`, `/pay`, `/eco`): this needs a Calcite economy service first
- Mail, `/seen`, `/whois`, `/realname`, `/nick`
- `/sudo`, `/invsee`, `/enderchest`, `/hat`, `/repair`
- Jails, mutes and the `/ban` extensions
- Signs (`[warp]`, `[kit]` and others)
- Teleport warmup and cooldown, and per-world spawns

Before you start, [open an issue](https://github.com/TrygveDev/calcentials/issues/new/choose) so that others know what you are working on.
