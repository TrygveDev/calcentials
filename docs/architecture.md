# Architecture

Calcentials is one file, [`calcentials.calx`](../calcentials.calx). This page explains how the file is laid out, and why.

## How a Calcite plugin runs

Calcite splits the world into regions and ticks each region on its own thread. A plugin is a native library that the server loads into its own process. The server calls the plugin in one of two scopes:

- **Region scope.** A player's command, or an event in a region. The plugin sees only that region's players, entities and blocks.
- **Global scope.** Console commands, timers and messages to the global instance, between region ticks.

A call to a service runs in the scope of whoever called it: a plugin's region code calls in region scope, and its global code in global scope.

The Calx SDK makes these scopes types (`RegionCtx` and `GlobalCtx`). Code that tries to use a region-only call from global scope does not compile.

## Layout of `calcentials.calx`

The file is in sections, in this order:

1. **The plugin.** `@plugin struct Calcentials` lists every part. Calcite registers the parts in this order when it loads the plugin.
2. **Config.** `@config struct Config`. The SDK writes the default `config.toml` from this struct and its doc comments.
3. **Stored data.** Records that the host owns:
   - `@save(per: Owner.Player) EssData` is saved for each player: homes, `/back`, kit cooldowns, `/tptoggle`, `/tpauto`, the last `/tpr`, and where they were jailed from.
   - `@session(per: Owner.Player) EssLive` is kept in memory for each online player: AFK, god mode, the `/r` target, teleport requests, the last teleport, a waiting teleport delay, and a pending `/tpr` search.
   - `@session(per: Owner.Player) Language` holds the language selected at join. Only a region can call `player_locale`. A separate record lets global commands and other regions read the language without loading `EssLive`.
   - `@save(per: Owner.Global) ServerData` is saved for the server: the spawn, each world's own spawn, the warps and the jails.
   - `@save(per: Owner.Global) Directory` lists every player who has joined: name, UUID, first and last join, play time and where they left. `/seen`, `/whois`, `/playtime` and every command that takes an offline player's name read it.
   - `@save(per: Owner.Global) Bank` holds balances in cents, by UUID.
   - `@save(per: Owner.Global) Prices` holds the prices set with `/setworth`, in cents, by item ID.
   - `@save(per: Owner.Global) MadeKits` holds the kits made with `/createkit`: each item's NBT as the game saved it, and the kit's cooldown. Admins set it, as they set warps, and only the kit commands and a first join read it.
   - `@save(per: Owner.Global) Mailboxes` holds mail, by UUID.
   - `@save(per: Owner.Global) Moderation` holds mutes, temporary bans, jailed players, ignore lists and who turned messages or payments off.
   - `@session(per: Owner.Global) QuickSettings` holds frequently used settings and the config text that produced them. The global timer refreshes it for configs up to 16 KiB. Readers compare the full text from Calcite and parse any change immediately. Larger configs and servers without a cache use the normal parser.
   - `@session(per: Owner.Global) Idle` is the auto-AFK check's view of where each online player stood.
   - `@session(per: Owner.Global) EssImport` is the EssentialsX import's queue of files to read. It's cleared when the queue is empty. `ServerData.ess_import` says when the import last ran, and `EssData.ess_import` which run a player's file was read for, so each player's file is read once when they're next online.
   - `@save(per: Owner.Global) EssMoney` lists whose EssentialsX balance was imported, so a second import doesn't overwrite money earned since.
4. **Permissions.** One `@permission` struct for each node.
5. **Helpers.** Small functions that the commands share.
6. **Features.** Each feature is in its own section with its commands, messages and events. The economy's section also has `EconomyService`, the part that answers other plugins (see below).
7. **The player directory and the timer.** The `SeenJoin` and `SeenQuit` messages, and `heartbeat`, which runs every 20 seconds.
8. **Events.** Join, quit, respawn, commands, teleport and chat.

## Rules the code follows

**No state in the plugin.** Region threads run at the same time, so a global variable in a plugin is a data race. Calcentials keeps every value in a host-owned record. The host saves and loads these records, so a plugin reload or a server restart loses nothing.

**Server-wide records change in the global phase.** The directory, the bank, prices, mail and moderation change when many players do things at once. Region threads run at the same time, so two regions that read a server record, change it and write it back would lose one change. Calcentials writes these records only in the global phase, which runs one thing at a time: the commands that change them take `GlobalCtx`, and region code sends a message to the global instance (`SeenJoin`, `SeenQuit`, `AfkSync`, and `Sale` for `/sell`). Regions only read them, for example to check a mute when a player chats or a jail when a player teleports.

Jails follow the same rule. `/jail`, `/unjail` and the timer change who is jailed, in `Moderation`, in the global phase. They send `JailSend` or `JailFree` to the player's region, which teleports the player and keeps where they were jailed from in the player's own record. A player who is released while offline goes back when they next join.

**Each record once.** A command reads each record it needs once. It changes the value and writes it once at most. A session record is written only if it changed. The one exception is `/back`: a teleport reads the player's saved record again and writes it only if `/back` changed, because the `player_teleport` handler sets it too, as Calcite sends that event from the 2026-12-18 nightly on.

**Messages, not calls, across regions.** `/tpa` and `/r` affect a player who can be in another region. Calcentials sends a message (`TpaAsk`, `Travel`, `PrivateMsg`, `ReplyLink`), and Calcite delivers it in that player's region tick. `/tpaccept` for `/tpahere` uses two messages. The first goes to the region of the player who asked, to read where they stand. The second goes to the region of the player who accepted, to teleport them.

**Commands on other players run in the global phase.** As in EssentialsX, most commands can name another player, and the console can run them. Such a command takes `GlobalCtx`, checks the `.others` node, and sends a message to the target's region: `Travel` for `/spawn`, `/warp`, `/back` and accepted requests, `Change` for `/god`, `/fly`, the speeds, the teleport toggles and `/heal`'s health, `HomeEdit` for homes, `KitGive` for kits and `AfkSet` for `/afk`. The region changes the player's own record, tells the player, and reports back to whoever asked: a `Notify` to a player, or the server log for the console. Only a player's own region writes that player's records.

**Translate for the recipient.** Use `Lang.text` for fixed phrases in `en`, `zh`, `ja`, `es`, `pt` order. For sentences with values, match all five `Lang` variants so each language can put the values in its own order. A shared announcement uses one broadcast when everyone has the same language. Otherwise each player gets a `Notify` in their language, and the server log gets it in the `language` setting.

**Few events, and no movement events by default.** While any plugin listens for `player_move_block`, Calcite does extra work for every block every player walks across. So auto-AFK compares positions from the player list every 20 seconds, in one global timer, which writes `Idle` only when someone moved, left or went AFK, and a teleport delay checks whether the player moved once, when it ends, in a task that follows the player. Only `cancel_afk_on_move` subscribes to walking, when Calcentials loads. That is why `MoveWatch` is written out instead of made with `@on`. Its handler reads one session record per step and writes only when it ends AFK or a teleport delay. There is no damage handler, because damage is the busiest event: `/god` sets vanilla's invulnerable flag, which the server checks before plugins would hear of a hit, and saves with the player. There is no death handler either: Calcite sends `entity_death` for every mob that dies but not for players, so a handler would cost a call for each mob and catch no player. The respawn handler sets `/back` instead, as a player is still where they died until they respawn. The chat handler reads the moderation record to check mutes and ignores, and the config for `chat_format`. It reads the player list only when chat is formatted or someone ignores someone. The command, teleport and respawn handlers read the moderation record to check jails, and the respawn handler reads the player's saved record and writes it if `/back` changed.

**Random teleport.** A pending `/tpr` requests one loading ticket for its chunk and checks it on tick 1, tick 5 and every 5 ticks after that for up to 15 seconds. Pending checks skip config parsing, language lookup and saved player data. The player stays in place. The search belongs to their session, so leaving cancels it. Each candidate needs safe ground and clear space for the player's feet and head. Only a checked destination starts the teleport delay or moves the player. A delayed teleport checks the column again.

**Chat formatting cancels and sends again.** Calcite never changes signed chat ([D45](https://github.com/ellipog/calcite/blob/main/docs/decisions.md)). With `chat_format` set, the chat handler cancels the message and sends the formatted line as a `Notify` message to each online player who doesn't ignore the sender.

**The teleport handler runs late.** It used to observe. Observers can't cancel, and it cancels a jailed player's teleports away from their jail.

**Other plugins reach the economy through a service.** `EconomyService` exports `calcentials.economy` when the plugin loads. [Economy service](economy-service.md) is the guide for plugin authors. Reads work in either scope. Changes follow the rule above: they only work when the caller is in its global phase, so the bank is still written one thing at a time. The part is written by hand instead of with `@export_service`, so that a Calcite that can't export services yet, or a server that didn't grant `messaging`, still loads the rest of Calcentials and logs why the economy isn't shared.

**Config reads.** Commands share parsed settings with their teleport helpers and language fallback. A pending chunk check skips config until it needs a destination or a message. The command event reads config only for a jailed player, and the teleport event skips it for normal travel.

## The SDK

`vendor/calcite-sdk` is a copy of `plugins/sdk` from Calcite, pinned in `vendor/calcite-sdk.rev`. `vendor/patches/` holds the fixes that Calcite has not merged yet. `scripts/update-sdk.sh` downloads the pinned commit and applies the patches.

To see the code that the attributes generate, run `calx expand calcentials.calx`.

## Tests

`test/run.sh` puts `calcentials.calx` and `test/runner_main.calx` into one program. It links the program against `test/host.c`, a mock Calcite host that records each call. Then it runs commands and events, and prints what the host saw. The mock has two players, Steve and Alex, Steve's inventory, and a world that is air but for a wall of stone. It records teleports instead of doing them. Calls it doesn't have, such as `item_make`, return "unsupported". The runner can turn off its broadcasts, console commands, hunger, prefix layers and held slot, and turn on its ban list and terrain reads, to test what Calcentials does on an older or newer Calcite. The runner calls some message handlers directly, since the mock doesn't deliver messages. The test checks registration, config, permissions, stored records, messages, replies, console commands, the economy, selling, mail, moderation, jails, `/jump`, chat formatting, join and quit, and one run of the timer.

### Teleport benchmark

Run `BENCH=1 sh test/run.sh` to time a release build against the mock host. It runs 3,000 calls each for loaded `/tpr`, `/home`, `/back` and `/warp`, including delivery of travel messages. It also times 200 calls to `/tpaall` with 100 recipients, counting the outgoing requests. The benchmark checks the number of teleports and messages and reports config reads, record reads and writes per call. It excludes the server's tick queue, chunk generation, network and client rendering.
