# Coming from EssentialsX

Mortar is a port of the most-used parts of EssentialsX for Calcite. It is not a full port. This page shows what maps over and what is different.

## What carries over

- **Permission nodes.** Mortar uses the same `essentials.*` node names, so existing grants work. See [Permissions](permissions.md) for the differences.
- **Command names and aliases.** `/sethome`, `/home`, `/warp`, `/spawn`, `/back`, `/tpa`, `/tpaccept`, `/tpyes`, `/r`, `/kit`, `/bc` and the others work as in EssentialsX.
- **Behaviour.** Homes are per player, warps are server-wide, `/back` covers teleports and deaths, and teleport requests time out.

## What does not carry over

- **Data files.** Mortar does not import EssentialsX `userdata/*.yml` or `warps/*.yml` yet. Players set their homes again. An importer is welcome as a contribution.
- **Config.** EssentialsX's `config.yml` and Mortar's `config.toml` have different formats. [Configuration](configuration.md) lists Mortar's options.
- **Kits.** In Mortar, kits are lines in `config.toml`, not `kits.yml`. Items have no NBT, enchantments or names yet.

## Commands Mortar leaves to Calcite and vanilla

Calcite and vanilla Minecraft already have many EssentialsX commands. Mortar does not add them a second time. [Commands](commands.md#not-in-mortar) has the full list. The main ones:

- Game modes: Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`
- Private messages: vanilla `/msg`, `/tell`, `/w`. Mortar's `/r` works with them.
- Time and weather: vanilla `/time` and `/weather`

## Not ported yet

These EssentialsX features are not in Mortar yet. Each one is a good place to start contributing:

- Economy (`/balance`, `/pay`, `/eco`): this needs a Calcite economy service first
- Mail, `/seen`, `/whois`, `/realname`, `/nick`
- `/sudo`, `/invsee`, `/enderchest`, `/hat`, `/repair`
- Jails, mutes and the `/ban` extensions
- Signs (`[warp]`, `[kit]` and others)
- Teleport warmup and cooldown, and per-world spawns

Before you start, [open an issue](https://github.com/TrygveDev/mortar/issues/new/choose) so that others know what you are working on.
