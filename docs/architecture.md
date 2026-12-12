# Architecture

Calcentials is one file, [`calcentials.calx`](../calcentials.calx). This page explains how the file is laid out, and why.

## How a Calcite plugin runs

Calcite splits the world into regions and ticks each region on its own thread. A plugin is a native library that the server loads into its own process. The server calls the plugin in one of two scopes:

- **Region scope.** A player's command, or an event in a region. The plugin sees only that region's players, entities and blocks.
- **Global scope.** Console commands, timers and service calls, between region ticks.

The Calx SDK makes these scopes types (`RegionCtx` and `GlobalCtx`). Code that tries to use a region-only call from global scope does not compile.

## Layout of `calcentials.calx`

The file is in sections, in this order:

1. **The plugin.** `@plugin struct Calcentials` lists every part. Calcite registers the parts in this order when it loads the plugin.
2. **Config.** `@config struct Config`. The SDK writes the default `config.toml` from this struct and its doc comments.
3. **Stored data.** Records that the host owns:
   - `@save(per: Owner.Player) EssData` is saved for each player: homes, `/back`, kit cooldowns, `/tptoggle`, `/tpauto` and the last `/tpr`.
   - `@session(per: Owner.Player) EssLive` is kept in memory for each online player: AFK, god mode, the `/r` target, teleport requests, the last teleport and a waiting teleport delay.
   - `@save(per: Owner.Global) ServerData` is saved for the server: the spawn and the warps.
   - `@save(per: Owner.Global) Directory` lists every player who has joined: name, UUID, first and last join, play time and where they left. `/seen`, `/whois`, `/playtime` and every command that takes an offline player's name read it.
   - `@save(per: Owner.Global) Bank` holds balances in cents, by UUID.
   - `@save(per: Owner.Global) Mailboxes` holds mail, by UUID.
   - `@save(per: Owner.Global) Moderation` holds mutes, temporary bans, ignore lists and who turned messages or payments off.
   - `@session(per: Owner.Global) Idle` is the auto-AFK check's view of where each online player stood.
4. **Permissions.** One `@permission` struct for each node.
5. **Helpers.** Small functions that the commands share.
6. **Features.** Each feature is in its own section with its commands, messages and events.
7. **The player directory and the timer.** The `SeenJoin` and `SeenQuit` messages, and `heartbeat`, which runs every 20 seconds.
8. **Events.** Join, quit, respawn, commands, teleport, chat, damage and death.

## Rules the code follows

**No state in the plugin.** Region threads run at the same time, so a global variable in a plugin is a data race. Calcentials keeps every value in a host-owned record. The host saves and loads these records, so a plugin reload or a server restart loses nothing.

**Server-wide records change in the global phase.** The directory, the bank, mail and moderation change when many players do things at once. Region threads run at the same time, so two regions that read a server record, change it and write it back would lose one change. Calcentials writes these records only in the global phase, which runs one thing at a time: the commands that change them take `GlobalCtx`, and region events send a message to the global instance (`SeenJoin`, `SeenQuit`, `AfkSync`). Regions only read them, for example to check a mute when a player chats.

**Each record once.** A command reads each record it needs once. It changes the value and writes it once at most. A session record is written only if it changed.

**Messages, not calls, across regions.** `/tpa` and `/r` affect a player who can be in another region. Calcentials sends a message (`TpaAsk`, `TpaGo`, `PrivateMsg`, `ReplyLink`), and Calcite delivers it in that player's region tick. `/tpaccept` for `/tpahere` uses two messages. The first goes to the region of the player who asked, to read where they stand. The second goes to the region of the player who accepted, to teleport them.

**Few events, and no movement events.** Movement events fire for every player on every tick. Calcentials does not use them. Auto-AFK instead compares positions from the player list every 20 seconds, in one global timer. A teleport delay checks whether the player moved once, when it ends, in a task that follows the player. The damage handler is the busiest one. For a mob, it costs one entity snapshot call. For a player, it also reads one session record. The chat handler reads the moderation record to check mutes.

**Config off the hot path.** Only commands, the join, quit and respawn handlers and the timer read the config. The damage, death, chat and teleport handlers do not.

## The SDK

`vendor/calcite-sdk` is a copy of `plugins/sdk` from Calcite, pinned in `vendor/calcite-sdk.rev`. `vendor/patches/` holds the fixes that Calcite has not merged yet. `scripts/update-sdk.sh` downloads the pinned commit and applies the patches.

To see the code that the attributes generate, run `calx expand calcentials.calx`.

## Tests

`test/run.sh` puts `calcentials.calx` and `test/runner_main.calx` into one program. It links the program against `test/host.c`, a mock Calcite host that records each call. Then it runs commands and events, and prints what the host saw. The mock has two players, Steve and Alex, but no world, so calls such as teleports and inventories return "unsupported". The test checks registration, config, permissions, stored records, messages, replies, console commands, the economy, mail, moderation, join and quit, and one run of the timer.
