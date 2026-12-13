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
3. **Stored data.** Three records that the host owns:
   - `@save(per: Owner.Player) EssData` is saved for each player: homes, `/back` and kit cooldowns.
   - `@session(per: Owner.Player) EssLive` is kept in memory for each online player: AFK, god mode, the `/r` target and an open teleport request.
   - `@save(per: Owner.Global) ServerData` is saved for the server: the spawn and the warps.
   - `@session(per: Owner.Global) ImportState` is kept for the server while an EssentialsX import runs: its step, the files left to read, and its totals. It is cleared when the import finishes.
4. **Permissions.** One `@permission` struct for each node.
5. **Helpers.** Small functions that the commands share.
6. **Features.** Each feature is in its own section with its commands, messages and events.
7. **Events.** Join, teleport, chat, damage and death.

## Rules the code follows

**No state in the plugin.** Region threads run at the same time, so a global variable in a plugin is a data race. Calcentials keeps every value in a host-owned record. The host saves and loads these records, so a plugin reload or a server restart loses nothing.

**Each record once.** A command reads each record it needs once. It changes the value and writes it once at most. A session record is written only if it changed.

**Messages, not calls, across regions.** `/tpa` and `/r` affect a player who can be in another region. Calcentials sends a message (`TpaAsk`, `TpaGo`, `PrivateMsg`, `ReplyLink`), and Calcite delivers it in that player's region tick. `/tpaccept` for `/tpahere` uses two messages. The first goes to the region of the player who asked, to read where they stand. The second goes to the region of the player who accepted, to teleport them.

**Few events, and no movement events.** Movement events fire for every player on every tick. Calcentials does not use them. AFK ends when a player chats, not when they move. The damage handler is the busiest one. For a mob, it costs one entity snapshot call. For a player, it also reads one session record.

**Config off the hot path.** Only commands and the join handler read the config. The damage, death and teleport handlers do not.

## The SDK

`vendor/calcite-sdk` is a copy of `plugins/sdk` from Calcite, pinned in `vendor/calcite-sdk.rev`. `vendor/patches/` holds the fixes that Calcite has not merged yet. `scripts/update-sdk.sh` downloads the pinned commit and applies the patches.

To see the code that the attributes generate, run `calx expand calcentials.calx`.

## Tests

`test/run.sh` puts `calcentials.calx` and `test/runner_main.calx` into one program. It links the program against `test/host.c`, a mock Calcite host that records each call. Then it runs commands and events, and prints what the host saw. The mock has no world, so world calls such as teleports return "unsupported". The test checks registration, config, permissions, sessions, messages and replies.
