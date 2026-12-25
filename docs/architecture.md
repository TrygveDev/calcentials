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
   - `@save(per: Owner.Player) EssData` is saved for each player: homes, `/back`, kit cooldowns, `/tptoggle`, `/tpauto`, the last `/tpr`, where they were jailed from, and what they've sold with `/sell` in total.
   - `@session(per: Owner.Player) EssLive` is kept in memory for each online player: AFK, god mode, the `/r` target, teleport requests, the last teleport, a waiting teleport delay, a pending `/tpr` search, and when they last chatted.
   - `@session(per: Owner.Player) Language` holds the language selected at join. Only a region can call `player_locale`. A separate record lets global commands and other regions read the language without loading `EssLive`.
   - `@save(per: Owner.Global) ServerData` is saved for the server: the spawn, each world's own spawn, the warps and the jails.
   - What the server keeps about each player, online or not, is in small global records, one for each player, named by what they hold and whose they are. `read_one` and `write_one` read and write them:
     - `Seen/<lower-case name>` is a `PlayerEntry`: name, UUID, first and last join, which visit that was, play time and where they left. `/seen`, `/whois`, `/playtime` and every command that takes an offline player's name read it. `SeenAs/<uuid>` is the name they last joined with, to find the entry by UUID.
     - `Account/<uuid>` is their balance in cents, whether their EssentialsX balance was imported, so a second import doesn't overwrite money earned since, and how much of what they've sold is in it.
     - `Mailbox/<uuid>` is their mail.
     - `Standing/<uuid>` is their mute, their jail, who they ignore, who ignores them, and whether they turned messages or payments off. A player with none of these has no record.
   - `@save(per: Owner.Global) Census` counts the players who have joined.
   - `@save(per: Owner.Global) Ranks` holds the 40 richest accounts for `/baltop`, and `AccountList/<n>` lists the UUIDs of all accounts, 64 to a record.
   - `@save(per: Owner.Global) MailAll` holds the letters from `/mail sendall`. A mailbox gets them when it's next opened.
   - `@save(per: Owner.Global) Sanctions` holds when mutes, jailings and temporary bans end, for the timer.
   - `@save(per: Owner.Global) Spies` lists who turned `/socialspy` on.
   - `@save(per: Owner.Global) Prices` holds the prices set with `/setworth`, in cents, by item ID.
   - `@save(per: Owner.Global) MadeKits` holds the kits made with `/createkit`: each item's NBT as the game saved it, and the kit's cooldown. Admins set it, as they set warps, and only the kit commands and a first join read it.
   - `@session(per: Owner.Global) QuickSettings` holds the settings that commands and events use most, and `ParsedConfig` the whole config, parsed. Both hold a 64-bit mark of the config text they came from. The load and the global timer write them. Readers compare the mark with the text Calcite has now, and parse any change immediately.
   - `@session(per: Owner.Global) Palette` holds the colours from the config when they aren't the default ones, `ChatLock` whether `/mutechat` is on, and `Announcer` which announcement is next and when the last one went out.
   - `@session(per: Owner.Global) Idle` is the auto-AFK check's view of where each online player stood.
   - `@session(per: Owner.Global) EssImport` is the EssentialsX import's queue of files to read. It's cleared when the queue is empty. `ServerData.ess_import` says when the import last ran, and `EssData.ess_import` which run a player's file was read for, so each player's file is read once when they're next online.
4. **Permissions.** One `@permission` struct for each node.
5. **How messages look, and helpers.** The colours, clickable text and the functions every reply goes through, then small functions that the commands share. The section "how messages look" is right after the languages.
6. **Features.** Each feature is in its own section with its commands, messages and events. The economy's section also has `EconomyService`, the part that answers other plugins, and jails have `ModerationService` (see below).
7. **The player directory and the timer.** The `SeenJoin` and `SeenQuit` messages, `check_directory`, which finds those that were lost, and `heartbeat`, which runs every 20 seconds.
8. **Events.** Join, quit, respawn, commands, teleport and chat.

## Rules the code follows

**No state in the plugin.** Region threads run at the same time, so a global variable in a plugin is a data race. Calcentials keeps every value in a host-owned record. The host saves and loads these records, so a plugin reload or a server restart loses nothing.

**No record holds every player.** Calcite hands a plugin a whole record at a time, so a chat message that reads one record about everyone costs more with each player who ever joined. Calcite also stores at most 1 MiB in a record, and gives a plugin 10 ms in a tick. Calcentials 0.3 kept the directory, balances, mail and moderation in one record each. With 4,000 players a join or a quit took 7 ms or more against the mock host, and the directory was close to 1 MiB. Now a command reads the records of the players it's about. What needs everyone keeps a small summary beside them: `Ranks` for `/baltop`, `Census` for `/mail sendall`'s count, `Sanctions` for the timer. `/ignore` writes both players' `Standing`, so chat finds in the sender's own record who to hide the message from.

`set_balances` is the only function that writes a balance, and it keeps `Ranks` right. `Ranks` keeps 40 accounts and `/baltop` shows ten, so the ten are known until more than 30 of the 40 have dropped out. Then the timer and `/baltop` read the accounts again, a thousand at a time.

**Server-wide records change in the global phase.** The directory, balances, prices, mail and moderation change when many players do things at once. Region threads run at the same time, so two regions that read a server record, change it and write it back would lose one change. Calcentials writes these records only in the global phase, which runs one thing at a time: the commands that change them take `GlobalCtx`, and region code sends a message to the global instance (`SeenJoin`, `SeenQuit`, `AfkSync`, and `Sale` for `/sell`). Regions only read them, for example to check a mute when a player chats or a jail when a player teleports.

Jails follow the same rule. `/jail`, `/unjail` and the timer change who is jailed, in `Standing` and `Sanctions`, in the global phase. They send `JailSend` or `JailFree` to the player's region, which teleports the player and keeps where they were jailed from in the player's own record. A player who is released while offline goes back when they next join.

**Each record once.** A command reads each record it needs once. It changes the value and writes it once at most. A session record is written only if it changed. The one exception is `/back`: a teleport reads the player's saved record again and writes it only if `/back` changed, because the `player_teleport` handler sets it too, as Calcite sends that event from the 2026-12-18 nightly on.

**Messages, not calls, across regions.** `/tpa` and `/r` affect a player who can be in another region. Calcentials sends a message (`TpaAsk`, `Travel`, `PrivateMsg`, `ReplyLink`), and Calcite delivers it in that player's region tick. `/tpaccept` for `/tpahere` uses two messages. The first goes to the region of the player who asked, to read where they stand. The second goes to the region of the player who accepted, to teleport them.

**Commands on other players run in the global phase.** As in EssentialsX, most commands can name another player, and the console can run them. Such a command takes `GlobalCtx`, checks the `.others` node, and sends a message to the target's region: `Travel` for `/spawn`, `/warp`, `/back` and accepted requests, `Change` for `/god`, `/fly`, the speeds, the teleport toggles and `/heal`'s health, `HomeEdit` for homes, `KitGive` for kits and `AfkSet` for `/afk`. The region changes the player's own record, tells the player, and reports back to whoever asked: a `Notify` to a player, or the server log for the console. Only a player's own region writes that player's records.

**Translate for the recipient.** Use `Lang.text` for fixed phrases in `en`, `zh`, `ja`, `es`, `pt` order. For sentences with values, match all five `Lang` variants so each language can put the values in its own order. A shared announcement uses one broadcast when everyone has the same language. Otherwise each player gets a `Notify` in their language, and the server log gets it in the `language` setting.

**What must not be lost makes up for itself.** Calcite runs a tick's messages only while the tick has time left, and drops the rest without an error. On a real server that happened to about 1 in 20 messages while players joined. For most commands the player sees that nothing happened and tries again. Joins, quits and money from `/sell` can't work like that:

- A sale adds to `EssData.sold`, a total that only grows, with the items taken in the same call. `Sale` carries the total, and the account remembers how much of it has been paid, so a lost message is made up for by the next one and a repeated one pays nothing. The `sale_again` task sends it again every two seconds until `SalePaid` comes back, and the quit and the next join carry it too.
- The timer compares the player list with `Present`, the players whose join the directory has. For one it doesn't have, it asks their region to send the join again (`JoinAgain`). For one who's gone while their visit is still open, it ends the visit. It reads the entries only of those who came or left since the last run.

Use the same approach for a new message that carries money, items or anything else the player can't just do again.

**Messages name a role, not a colour.** `<primary>`, `<text>`, `<value>`, `<success>`, `<error>` and `<muted>` are the only colours in Calcentials's own messages, so they match and the config can change them. `good` starts a reply with ✔, `bad` with ✖ and turns what comes after the first sentence into a hint, and `news` starts what nobody asked for with ». `heading` and `listed` make every list look the same. Use them instead of writing the marks and colours in a message.

**Only Calcentials and the config make clickable text.** Calcite's `text_parse` has no clicks, so `put_rich` builds the component when a message has them, and every other message still goes through `text_parse`. A click or hover tag counts only when it holds the byte `TAG_MARK` after its `<`. `linked` and `trusted` add it to Calcentials's own tags and to texts from the config, and `plain` takes it out of what a player typed. Without this, a player could mail an admin a word that runs `/op` when it's clicked. Always put what a player typed through `plain`. If Calcite refuses a component, such as one with a link that isn't a URL, the message goes out as words.

**Few events, and no movement events by default.** While any plugin listens for `player_move_block`, Calcite does extra work for every block every player walks across. So auto-AFK compares positions from the player list every 20 seconds, in one global timer, which writes `Idle` only when someone moved, left or went AFK, and a teleport delay checks whether the player moved once, when it ends, in a task that follows the player. Only `cancel_afk_on_move` subscribes to walking, when Calcentials loads. That is why `MoveWatch` is written out instead of made with `@on`. Its handler reads one session record per step and writes only when it ends AFK or a teleport delay. There is no damage handler, because damage is the busiest event: `/god` sets vanilla's invulnerable flag, which the server checks before plugins would hear of a hit, and saves with the player. There is no death handler either: Calcite sends `entity_death` for every mob that dies but not for players, so a handler would cost a call for each mob and catch no player. The respawn handler sets `/back` instead, as a player is still where they died until they respawn. The chat handler reads the moderation record to check mutes and ignores, and the config for `chat_format`. It reads the player list only when someone ignores the sender or another plugin keeps the message from someone. The command, teleport and respawn handlers read the moderation record to check jails, and the respawn handler reads the player's saved record and writes it if `/back` changed.

**Random teleport.** A pending `/tpr` requests one loading ticket for its chunk and checks it on tick 1, tick 5 and every 5 ticks after that for up to 15 seconds. Pending checks skip config parsing, language lookup and saved player data. The player stays in place. The search belongs to their session, so leaving cancels it. Each candidate needs safe ground and clear space for the player's feet and head. Only a checked destination starts the teleport delay or moves the player. A delayed teleport checks the column again.

**Chat formatting cancels and sends again.** Calcite never changes signed chat ([D45](https://github.com/ellipog/calcite/blob/main/docs/decisions.md)). With `chat_format` set, the chat handler cancels the message and sends the formatted line as one broadcast, or, when someone ignores the sender, as a `Notify` message to each online player who doesn't. Without a format, the handler gives Calcite the players who ignore the sender in `excluded_recipients`, and the message stays signed. The handler runs at `Priority.Late` and skips cancelled messages, so filters go first. It keeps their work: `excluded_recipients` from another plugin still count, and what `filter_mask` hides is sent as `#`. A mention goes to the player's region as a `Nudge`. Finding who is mentioned looks up each `@name`, at most five, so it doesn't cost more with more players online.

**The teleport handler runs late.** It used to observe. Observers can't cancel, and it cancels a jailed player's teleports away from their jail.

**Other plugins reach the economy through a service.** `EconomyService` exports `calcentials.economy` when the plugin loads. [Economy service](economy-service.md) is the guide for plugin authors. Reads work in either scope. Changes follow the rule above: they only work when the caller is in its global phase, so balances are still written one thing at a time. The part is written by hand instead of with `@export_service`, so that a Calcite that can't export services yet, or a server that didn't grant `messaging`, still loads the rest of Calcentials and logs why the economy isn't shared.

**Other plugins ask about jails through a service too.** `ModerationService` exports `calcentials.moderation`, written the same way as `EconomyService`. [Moderation service](moderation-service.md) is the guide. It only reads the player's `Standing`, so it works in either scope.

**Data from older versions moves once.** `Upgrade` runs as Calcentials loads. It reads the records 0.3 and older kept for everyone, stores them as a record for each player and removes them. Calcite drops everything a failed load wrote, so the old records are only gone once the new ones are stored. An old record that can't be read is logged and left where it is.

**Config reads.** Commands share parsed settings with their teleport helpers and language fallback. A pending chunk check skips config until it needs a destination or a message. The command event reads config only for a jailed player, and the teleport event skips it for normal travel.

## The SDK

`vendor/calcite-sdk` is a copy of `plugins/sdk` from Calcite, pinned in `vendor/calcite-sdk.rev`. `vendor/patches/` holds the fixes that Calcite has not merged yet. `scripts/update-sdk.sh` downloads the pinned commit and applies the patches.

To see the code that the attributes generate, run `calx expand calcentials.calx`.

## Tests

`test/run.sh` puts `calcentials.calx` and `test/runner_main.calx` into one program. It links the program against `test/host.c`, a mock Calcite host that records each call. Then it runs commands and events, and prints what the host saw. The mock has two players, Steve and Alex, Steve's inventory, and a world that is air but for a wall of stone. It records teleports instead of doing them. Calls it doesn't have, such as `item_make`, return "unsupported". The runner can turn off its broadcasts, console commands, hunger, prefix layers and held slot, and turn on its ban list and terrain reads, to test what Calcentials does on an older or newer Calcite. The runner calls some message handlers directly, since the mock doesn't deliver messages. It writes components as readable text: `[label](action value | hover)`. The test checks registration, config, permissions, stored records, messages, replies, clickable text, console commands, the economy, selling, mail, moderation, jails, `/jump`, chat formatting, join and quit, messages that get lost, and the timer.

### Benchmarks

Run `BENCH=scale sh test/run.sh` to time what players do all the time, on a server that 100 players have joined and on one that 4,000 have: joins, quits, chat, commands, teleports, the economy, mail and the timer. It stores the data as 0.3 did, so it times moving it too. Each line has the fastest batch's nanoseconds per call, with the messages a call leads to, and the records and bytes it read and wrote. The two servers should cost about the same.

Run `BENCH=1 sh test/run.sh` to time teleport commands in a release build against the mock host. It runs 3,000 calls each for loaded `/tpr`, `/home`, `/back` and `/warp`, including delivery of travel messages. It also times 200 calls to `/tpaall` with 100 recipients, counting the outgoing requests. The benchmark checks the number of teleports and messages and reports config reads, record reads and writes per call. It excludes the server's tick queue, chunk generation, network and client rendering.
