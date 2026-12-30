# Commands

`<angle brackets>` are required arguments and `[square brackets]` are optional. Players can run every command. The commands marked **console** can also be run from the server console.

Names of homes, warps, jails, kits, items and players are not case-sensitive. `/home Base` and `/home base` go to the same home.

Commands that take a player name, such as `/mail send`, `/pay`, `/seen`, `/mute` and `/jail`, work for offline players too, if they have joined the server before.

As in EssentialsX, staff can use many commands on another player, such as `/fly Alex` or `/warp hub Alex`. That needs the command's `.others` node, such as `calcentials.fly.others`. The console can always name a player. Commands that turn something on or off, such as `/fly`, `/god` and `/tptoggle`, take `on` or `off` after the player. Without it they switch to the other state. The player who is changed is told, and so is whoever changed them. From the console, the answer goes to the server log.

Times, such as for `/mute`, `/jail` and `/tempban`, are written like `30s`, `10m`, `2h`, `1d`, `1w` or `1d12h`. A bare number is minutes.

## Homes

| Command | Permission | What it does |
| --- | --- | --- |
| `/sethome [[player:]name]` | `calcentials.sethome` | Sets a home where you stand. The default name is `home`. If you are at your limit, you can only replace an existing home. |
| `/home [[player:]name]` | `calcentials.home` | Teleports you to a home. Without a name, it goes to your only home or to `home`, and otherwise opens the menu. If you have no home with that name, it lists your homes. |
| `/delhome <[player:]name>` | `calcentials.sethome` | Deletes a home. |
| `/renamehome <[player:]name> <new name>` | `calcentials.sethome` | Renames a home. |
| `/homes [player]` | `calcentials.home` | Opens [a menu](#menus) with your homes, or lists another player's. |

`max_homes` in the [config](configuration.md) sets how many homes a player can have, and [`home_limits`](configuration.md#more-homes-for-some-players) gives some players more. Players with `calcentials.sethome.unlimited` have no limit.

`player:name` is another player's home, as in EssentialsX: `/home Alex:base` teleports you to Alex's home `base`. Using someone else's homes needs `calcentials.home.others` (`/home`, `/homes`), `calcentials.sethome.others` (`/sethome`, `/renamehome`) or `calcentials.delhome.others` (`/delhome`). The other player has to be online, because Calcite keeps a player's records only while they are.

## Warps

| Command | Permission | What it does |
| --- | --- | --- |
| `/setwarp <name>` | `calcentials.setwarp` | Sets a warp where you stand, or moves an existing one. |
| `/warp [name] [player]` | `calcentials.warp` | Teleports you to a warp, or another player with `calcentials.warp.others`. Without a name, it opens the menu. **console** |
| `/delwarp <name>` | `calcentials.setwarp` | Deletes a warp. |
| `/warps` | `calcentials.warp` | Opens [a menu](#menus) with the warps. The console gets a list. **console** |
| `/warpinfo <name>` | `calcentials.warpinfo` | Shows where a warp is. **console** |
| `/warpicon <name> [item\|reset]` | `calcentials.setwarp` | Sets the item a warp has in the menu. Without an item, it's the one in your hand. `reset` goes back to the usual one. |

With `warp_permissions` on, each warp also needs its own node, `calcentials.warps.<name>`, to use it and to see it in the list.

## Spawn, back and random teleport

| Command | Permission | What it does |
| --- | --- | --- |
| `/setspawn [world]` | `calcentials.setspawn` | Sets the server spawn where you stand. With `world`, sets the spawn of the world you're in instead. |
| `/delspawn [world]` | `calcentials.setspawn` | Removes a world's own spawn, so `/spawn` there goes to the server spawn again. Without a name, it's the world you're in. **console** |
| `/spawn [player]` | `calcentials.spawn` | Teleports you to the spawn, or another player with `calcentials.spawn.others`. **console** |
| `/back [player]` | `calcentials.back` | Teleports you back to where you were before your last teleport, or to where you died. Another player needs `calcentials.back.others`. **console** |
| `/tpself` | `calcentials.tpself` | Teleports you to where you were when you ran the command. Like any teleport, it updates `/back`. |
| `/tpr` (`/rtp`, `/wild`) | `calcentials.tpr` | Teleports you to a random place in your world. It skips water, lava and fire, and doesn't work in the Nether. |
| `/settpr <center\|minrange\|maxrange> [blocks]` | `calcentials.settpr` | Sets where `/tpr` sends players in your world: around where you stand, and how near and far from there. |
| `/tpoffline <player>` | `calcentials.tpoffline` | Teleports you to where an offline player last left. |
| `/jump` (`/jumpto`) | `calcentials.jump` | Teleports you onto the block you're looking at, up to `jump_max_distance` blocks away. If there's a block above it, you land higher up, where there's room to stand. |
| `/top` | `calcentials.top` | Teleports you to the highest block above you. |
| `/bottom` | `calcentials.bottom` | Teleports you to the lowest place you can stand below you. |

`/spawn` goes to the spawn of the world the player is in, if that world has one, and to the server spawn otherwise. So does respawning with `respawn_at_spawn`, for the world the player died in. New players and players let out of jail go to the server spawn. `/delspawn` takes a world's name, such as `the_nether` or `minecraft:the_nether`, and if that world has no spawn of its own it lists the worlds that do.

Without `/settpr`, `/tpr` sends players up to `tpr_radius` blocks from the middle of the world. Like EssentialsX, it picks a random direction and a random distance.

You stay where you are while Calcite loads the destination chunk. `/tpr` checks the ground and requires two clear blocks above it. It tries up to eight places, skipping hazards such as water, lava, fire, magma, cactus and powder snow. If a teleport delay is set, it checks the spot again just before you move. `/back` returns you to where you were before the teleport.

Loading a new chunk requires [Calcite's terrain API](https://github.com/ellipog/calcite/pull/1222). Older builds can still use a loaded spot in your region. If the server can't load a chunk, the load takes more than 15 seconds, or no safe place turns up, you stay put and can try again immediately. Leaving cancels a pending search.

When staff or the console send another player somewhere, that player goes at once, without a delay or cooldown.

`/back` remembers teleports from Calcentials, vanilla `/tp` and other plugins. Calcentials records them in Calcite's `player_teleport` event. A death becomes `/back` when the player respawns.

## Teleport delays and cooldowns

`teleport_delay_seconds` makes `/home`, `/warp`, `/spawn`, `/back`, `/tpself`, `/tpr`, `/jump` and accepted teleport requests wait before they teleport. The seconds count down over the hotbar. If the player moves in that time, the teleport is cancelled within a second. `teleport_cooldown_seconds` sets the time between a player's teleports. Both are off by default. Players with `calcentials.teleport.bypass` skip both.

## Teleport requests

| Command | Permission | What it does |
| --- | --- | --- |
| `/tpa <player>` | `calcentials.tpa` | Asks to teleport to a player. |
| `/tpahere <player>` | `calcentials.tpa` | Asks a player to teleport to you. |
| `/tpaccept [player]` (`/tpyes`) | `calcentials.tpa` | Accepts your open request. With a name, only a request from that player. |
| `/tpdeny [player]` (`/tpno`) | `calcentials.tpa` | Turns down your open request. With a name, only a request from that player. |
| `/tpacancel` | `calcentials.tpa` | Takes back the last request you sent. |
| `/tptoggle [player] [on\|off]` | `calcentials.tpa` | Turns requests to you off, or back on. Players who send you one are told. Another player needs `calcentials.tptoggle.others`. **console** |
| `/tpauto [player] [on\|off]` | `calcentials.tpa` | Accepts requests to you without asking, or stops. Another player needs `calcentials.tptoggle.others`. **console** |
| `/tpaall` | `calcentials.tpaall` | Asks every online player to teleport to you. |

A request has two buttons, `/tpaccept` and `/tpdeny`, and plays a sound. The buttons name who asked, so an old one never accepts someone else. A request stays open for `tpa_timeout_seconds`. A new request replaces the old one. Requests from a player you `/ignore` never reach you.

## Messages and mail

| Command | Permission | What it does |
| --- | --- | --- |
| `/r <message>` (`/reply`) | `calcentials.reply` | Replies to the last player you talked to. |
| `/mail` | `calcentials.mail` | Reads your mail. |
| `/mail send <player> <message>` | `calcentials.mail` | Sends a letter to a player, online or offline. They see it when they next join. |
| `/mail clear [number]` | `calcentials.mail` | Deletes one letter, or all of them. |
| `/mail sendall <message>` | `calcentials.mail.sendall` | Sends a letter to every player who has joined. Players online hear of it at once. |
| `/mail clearall` | `calcentials.mail.clearall` | Deletes everyone's mail. |
| `/ignore [player]` (`/unignore`) | `calcentials.ignore` | Stops a player's private messages, replies, mail and teleport requests reaching you, or lets them through again. Without a player, it lists who you ignore. |
| `/msgtoggle [player] [on\|off]` | `calcentials.msgtoggle` | Turns private messages to you off, or back on. Another player needs `calcentials.msgtoggle.others`. **console** |
| `/socialspy [player] [on\|off]` | `calcentials.socialspy` | Shows you every private message, or stops. Another player needs `calcentials.socialspy.others`. **console** |
| `/helpop <message>` | `calcentials.helpop` | Sends a message to the staff online: everyone with `calcentials.helpop.receive`. **console** |

Vanilla's `/msg`, `/tell` and `/w` send private messages. Calcentials watches these commands. When you message a player or a player messages you, `/r` goes to that player. Replies look like vanilla whispers. Mutes, `/ignore` and `/msgtoggle` apply to vanilla's commands too.

Social spy stays on until it's turned off, also across restarts. Spies don't see messages they send or get themselves.

`/ignore` hides public chat too. See [Chat](#chat).

Each player's mailbox holds 50 letters. A player who is online hears of a new letter at once. In `/mail`, click a name to write back.

## Money

| Command | Permission | What it does |
| --- | --- | --- |
| `/balance [player]` (`/bal`, `/money`) | `calcentials.balance` | Shows your balance. Another player's needs `calcentials.balance.others`. **console** |
| `/pay <player> <amount>` | `calcentials.pay` | Gives a player money from your balance, such as `/pay Alex 12.50`. |
| `/paytoggle [player] [on\|off]` | `calcentials.pay` | Turns payments to you off, or back on. Another player needs `calcentials.paytoggle.others`. **console** |
| `/baltop [page]` (`/balancetop`) | `calcentials.baltop` | Lists the richest players, ten to a page, up to the 40 richest. Click « or » for the page before or after. **console** |
| `/eco <give\|take\|set\|reset> <player> [amount]` | `calcentials.eco` | Changes a player's balance. `reset` sets it to `starting_balance`. **console** |

Amounts have up to two decimals. New players start with `starting_balance`, and `currency_symbol` goes before amounts.

Other plugins, such as shops, jobs and vote rewards, can read and change balances through Calcentials's economy service. [Economy service](economy-service.md) is the guide for plugin authors.

## Selling

| Command | Permission | What it does |
| --- | --- | --- |
| `/worth [hand\|all\|item]` | `calcentials.worth` | Shows what one of an item sells for. Without an item, shows what the item in your hand sells for, or everything in your inventory if your hand is empty. `all` shows what everything in your inventory sells for. |
| `/sell <hand\|all\|item> [amount]` | `calcentials.sell` | Sells items from your main inventory and adds the money to your balance. `hand` sells the stack in your hand, and `all` sells everything that has a price. Without an amount, it sells every one of the item you have, or the whole stack in your hand. |
| `/setworth <item> <price\|reset>` | `calcentials.setworth` | Sets what one of an item sells for. It wins over the price in the config. `0` stops the item being sold, and `reset` goes back to the config's price. **console** |

Items are written like `diamond` or `minecraft:diamond`. Prices come from `worth` in the [config](configuration.md), and from `/setworth`. An item with no price can't be sold. `/sell` doesn't take armour you wear or the item in your off hand.

## Information

| Command | Permission | What it does |
| --- | --- | --- |
| `/seen <player>` | `calcentials.seen` | Shows how long ago a player was last online, or how long they have been online. **console** |
| `/playtime [player]` | `calcentials.playtime` | Shows how long you, or another player, have played on the server. **console** |
| `/whois <player>` | `calcentials.whois` | Shows a player's UUID, first join, play time, last location, balance, mute, ban and jail. **console** |
| `/near [radius]` | `calcentials.near` | Lists the players near you, nearest first. The radius is 200 blocks unless you give one, up to 1000. |
| `/getpos [player]` (`/coords`, `/whereami`) | `calcentials.getpos` | Shows your coordinates and world, or another player's with `calcentials.getpos.others`. **console** |
| `/compass` | `calcentials.compass` | Shows which way you're facing. |
| `/depth` | `calcentials.depth` | Shows how far above or below sea level you are. |
| `/ping` | `calcentials.ping` | Shows your latency. |
| `/motd` | `calcentials.motd` | Shows the message of the day. Players also see it when they join. **console** |
| `/rules` | `calcentials.rules` | Shows the server's rules. **console** |

## Kits

| Command | Permission | What it does |
| --- | --- | --- |
| `/kit [name] [player]` | `calcentials.kit` | Gives you a kit if you have enough free slots and the kit is not on cooldown. Another player needs `calcentials.kit.others`, and gets it without a cooldown. Without a name, it opens the menu. **console** |
| `/kits` | `calcentials.kit` | Opens [a menu](#menus) with the kits and when you can take each one. The console gets a list. **console** |
| `/showkit <name>` (`/kitpreview`) | `calcentials.kit` | Shows what's in a kit, with the items as you'd get them. The console gets a list. **console** |
| `/kitreset <name> [player]` | `calcentials.kitreset` | Ends a kit's cooldown, so the player can take it again at once. Another player needs `calcentials.kitreset.others`. **console** |
| `/createkit <name> [cooldown]` (`/kitcreate`) | `calcentials.createkit` | Saves everything you carry and wear as a kit, as it is, with enchantments, names and the rest. The cooldown is in seconds, as in EssentialsX, or a time such as `1h`. `-1` or `once` lets each player take it once. Without a cooldown, the kit uses `kit_cooldown_seconds`. Making a kit again with the same name replaces it. |
| `/delkit <name>` (`/remkit`, `/kitdelete`, `/deletekit`) | `calcentials.delkit` | Deletes a kit made with `/createkit`. **console** |

There are two kinds of kit. Kits in `config.toml` are lists of plain items. Kits made with `/createkit` keep each item exactly as it was, and can't share a name with a kit in the config. Both work the same with `/kit`, `/kits`, `/showkit` and `/kitreset`.

With `kit_permissions` on, each kit also needs its own node, `calcentials.kits.<name>`. New players get `first_join_kit` when they first join, which can be either kind of kit.

## Items

| Command | Permission | What it does |
| --- | --- | --- |
| `/hat` | `calcentials.hat` | Puts one of the item in your hand on your head. With an empty hand, takes your hat off. A helmet with Curse of Binding stays on. |
| `/more` | `calcentials.more` | Fills the stack in your hand. |
| `/itemname [name]` (`/itemrename`) | `calcentials.itemname` | Names the item in your hand. You can use markup, such as `<gold>`. Without a name, the item gets its own name back. |
| `/itemlore <add <text>\|set <line> <text>\|clear>` (`/lore`) | `calcentials.itemlore` | Adds, changes or removes the lines under the name of the item in your hand. You can use markup. |
| `/repair [hand\|all]` (`/fix`) | `calcentials.repair` | Repairs the item in your hand, or everything you carry and wear. Plain `/repair` repairs everything. |
| `/trash` (`/disposal`) | `calcentials.trash` | Opens an empty chest. What's in it when you close it is gone. |
| `/invsee <player>` | `calcentials.invsee` | Shows what an online player carries and wears. It's how it was when you opened it: click the spyglass to look again. You can't take anything. The console gets a list. **console** |

## Time and weather

| Command | Permission | What it does |
| --- | --- | --- |
| `/day` | `calcentials.time` | Makes it morning. **console** |
| `/noon` | `calcentials.time` | Makes it noon. **console** |
| `/night` | `calcentials.time` | Makes it night. **console** |
| `/midnight` | `calcentials.time` | Makes it midnight. **console** |
| `/sun` | `calcentials.weather` | Clears the weather. **console** |
| `/rain` (`/storm`) | `calcentials.weather` | Makes it rain. **console** |
| `/thunder` | `calcentials.weather` | Starts a thunderstorm. **console** |

These run vanilla's `/time set` and `/weather` as the console, so they change the overworld for everyone, wherever you are. The time moves forward to the next morning, noon, night or midnight, and the weather lasts as long as vanilla's does. Use vanilla's `/time` and `/weather` for an exact time or length.

## Your own time and weather

| Command | Permission | What it does |
| --- | --- | --- |
| `/ptime <time\|reset>` (`/playertime`) | `calcentials.ptime` | Holds the time of day for you alone, such as `noon`, `night`, `18:30` or ticks from `0` to `23999`. |
| `/pweather <clear\|rain\|thunder\|reset>` (`/playerweather`) | `calcentials.pweather` | Changes the weather for you alone. |

Both last until `reset` or until you leave. The world itself doesn't change.

## AFK

| Command | Permission | What it does |
| --- | --- | --- |
| `/afk [player] [message]` | `calcentials.afk` | Marks you as away, or back, and tells everyone, with your message if you give one. With `calcentials.afk.others`, a first word that names an online player marks them instead. **console** |

A player who chats or moves is back: at the next check, up to 20 seconds later, or as soon as they walk into another block with `cancel_afk_on_move` on. A player who stands still for `afk_after_minutes` is marked AFK automatically, and is kicked after `afk_kick_minutes` if that is set. Players with `calcentials.afk.kickexempt` are never kicked. With [`afk_prefix`](configuration.md) set, AFK players have it before their name in the tab list, in chat and above their head.

## Moderation

| Command | Permission | What it does |
| --- | --- | --- |
| `/mute <player> [time] [reason]` | `calcentials.mute` | Stops a player chatting, sending private messages and sending mail, for a time or until `/unmute`. **console** |
| `/unmute <player>` | `calcentials.mute` | Lifts a mute. **console** |
| `/tempban <player> <time> [reason]` | `calcentials.tempban` | Bans a player for a time. Where Calcite has plugin bans and grants `moderation`, the ban goes in Calcite's own ban list, by UUID, and Calcite lifts it when the time runs out. Otherwise it uses vanilla's `/ban`, and Calcentials lifts it. Vanilla `/pardon` lifts it early. A player who's banned already must be pardoned first. **console** |
| `/kickall [reason]` | `calcentials.kickall` | Kicks every player but you. **console** |

## Jails

| Command | Permission | What it does |
| --- | --- | --- |
| `/setjail <name>` | `calcentials.setjail` | Sets a jail where you stand, or moves an existing one. |
| `/deljail <name>` | `calcentials.setjail` | Deletes a jail. Players in it stay where it was. |
| `/jails` | `calcentials.jail` | Lists the jails and how many players are jailed. **console** |
| `/jail <player> <jail> [time] [reason]` | `calcentials.jail` | Sends a player to a jail, for a time or until `/unjail`. **console** |
| `/unjail <player>` | `calcentials.jail` | Lets a player out of jail. **console** |

A jailed player goes to the jail when they're jailed, when they join and when they respawn. They can't teleport out, and they can only use the commands in `jail_allowed_commands`. When their time is up, or they're let out, they go back to where they were when they were jailed. A player who is let out while offline goes back when they next join.

Players with `calcentials.jail.exempt` can't be jailed while they're online.

Other plugins, such as trades and shops, can ask whether a player is jailed. [Moderation service](moderation-service.md) is the guide for plugin authors.

## Admin

| Command | Permission | What it does |
| --- | --- | --- |
| `/heal [player]` | `calcentials.heal` | Restores health and hunger and clears effects. Where the server can't run console commands, effects stay. Another player needs `calcentials.heal.others`. **console** |
| `/feed [player]` | `calcentials.feed` | Fills hunger, and saturation as EssentialsX does. Another player needs `calcentials.feed.others`. **console** |
| `/broadcast <message>` (`/bc`, `/bcast`) | `calcentials.broadcast` | Sends a message to every player in `broadcast_format`. You can use markup in the message. **console** |
| `/broadcastworld [world] <message>` (`/bcw`) | `calcentials.broadcastworld` | Sends a message to every player in one world: the one you name, such as `the_nether` or `world_nether`, or your own. **console** |
| `/god [player] [on\|off]` (`/godmode`, `/tgm`) | `calcentials.god` | Turns damage off, or back on, with vanilla's invulnerable flag, as creative does. The server saves it with the player, so it lasts until it's turned off, as in EssentialsX. Like creative, it doesn't save a player from the void or `/kill`. Another player needs `calcentials.god.others`. **console** |
| `/fly [player] [on\|off]` | `calcentials.fly` | Lets a player fly, or takes it away. Changing game mode resets it, as in vanilla. Another player needs `calcentials.fly.others`. **console** |
| `/speed <0-10> [player]` | `calcentials.speed` | Sets flying speed while the player flies, or walking speed otherwise. Another player needs `calcentials.speed.others`. **console** |
| `/flyspeed <0-10> [player]` (`/fspeed`) | `calcentials.speed` | Sets flying speed. **console** |
| `/walkspeed <0-10> [player]` (`/wspeed`) | `calcentials.speed` | Sets walking speed. **console** |
| `/lightning <player>` (`/smite`, `/strike`, `/thor`) | `calcentials.lightning` | Strikes a player with lightning. **console** |
| `/suicide` | `calcentials.suicide` | Kills you. |
| `/calcentials import essentials` | `calcentials.import` | Imports homes, warps and balances from EssentialsX ([how](migrating-from-essentialsx.md#importing-homes-warps-and-balances)). **console** |

Calcite 1.0 has a `/flyspeed` of its own, which answers first. Use `/fspeed` there.

Speeds work as in EssentialsX: 1 is vanilla's speed, below 1 is slower, and 10 is `max_fly_speed` or `max_walk_speed`. Players with `calcentials.speed.bypass` go up to the fastest the game allows. EssentialsX's `/speed fly 5` is `/flyspeed 5` here.

`/heal` and `/feed` fill health and hunger in the player's region, with Calcite's `player_heal` and `player_set_food`. `/suicide`, `/lightning`, `/tempban`, `/kickall`, the time and weather commands, the auto-AFK kick and `/heal`'s effects run vanilla commands as the console, so they need the `console` capability. Calcite gives it unless the server has `require-trusted-plugins=true` ([Status](status.md)).

## Chat

| Command | Permission | What it does |
| --- | --- | --- |
| `/staffchat <message>` (`/sc`) | `calcentials.staffchat` | Talks to the staff online: everyone with `calcentials.staffchat`. **console** |
| `/clearchat` (`/cc`) | `calcentials.clearchat` | Clears everyone's chat window. Players with `calcentials.chat.bypass` keep theirs. **console** |
| `/mutechat [on\|off]` (`/lockchat`) | `calcentials.mutechat` | Turns public chat off for everyone without `calcentials.chat.bypass`, or back on. A restart turns it back on too. **console** |

Write `@` and an online player's name to call them, such as `@Alex`. They get a line over their hotbar and a sound. A message can call up to five players, and nobody hears from a player they `/ignore`. Set `chat_mentions` to `false` to turn this off.

`chat_cooldown_seconds` makes players wait between messages. `calcentials.chat.bypass` skips it.

Set `chat_format` in the [config](configuration.md#chat-format) to format chat, such as `%prefix%<value>%player% <muted>» <text>%message%`. Calcite never changes a signed chat message, so Calcentials cancels each message and sends the formatted line to every player instead. Players who `/ignore` the sender don't see it. Without `chat_format`, chat stays signed, and Calcite leaves out the players who ignore the sender. On a Calcite that can't do that, the message goes to everyone else as vanilla shows chat, `<name> message`. Muted players still can't chat.

## Menus

`/homes`, `/warps`, `/kits` and `/showkit` open a chest you click in:

- **Homes:** a bed for each home in the overworld, in a colour that comes from its name, a respawn anchor in the Nether and an end crystal in the End. It shows where the home is and how far away. A click goes there.
- **Warps:** the item from `/warpicon`, or a block of the world the warp is in. A click goes there.
- **Kits:** the kit's first item, and when you can take it. A click takes it, and a right-click shows what's in it.

A menu has 28 places. More homes, warps or kits go on the next page. A click does the same as the command, with the same permissions, delays and cooldowns.

With `menus = false` in the [config](configuration.md), and on a Calcite that can't show menus, the lists come in chat, where you can click the names.

## Clickable messages

Messages have parts you can click, and hovering shows what a click does:

- A home, a warp or a kit in a list takes you there, or gives you the kit.
- A player's name starts a private message to them.
- A command in a hint runs, or is typed for you if it needs more.
- In `/whois`, the UUID is copied, and the coordinates are typed as a teleport command.

What a player types is never clickable, so nobody can make a message that runs a command for whoever clicks it.

## Not in Calcentials

Calcite or vanilla already has these commands, so Calcentials does not add them:

| EssentialsX | Use instead |
| --- | --- |
| `/gmc`, `/gms`, `/gma`, `/gmsp`, `/gamemode` | Calcite's `/gmc`, `/gms`, `/gma`, `/gmsp`, or vanilla `/gamemode` |
| `/msg`, `/tell`, `/w`, `/whisper` | Vanilla `/msg`, `/tell`, `/w` |
| `/time`, `/weather` | Vanilla `/time` and `/weather`, or [the short commands](#time-and-weather) |
| `/tp`, `/tphere`, `/tpall`, `/tppos`, `/tpo` | Vanilla `/tp` |
| `/give`, `/item`, `/kill`, `/clear`, `/clearinventory`, `/enchant`, `/exp` | Vanilla `/give`, `/kill`, `/clear`, `/enchant`, `/xp` |
| `/ban`, `/banip`, `/unban`, `/kick`, `/list`, `/me` | Vanilla commands with the same names, and `/pardon` |
| `/spawnmob`, `/potion` | Vanilla `/summon` and `/effect` |
| `/tps`, `/gc`, `/lag` | Calcite's `/tps` and `/mspt` |

Some EssentialsX commands can't be built on Calcite's plugin API yet. [Coming from EssentialsX](migrating-from-essentialsx.md#not-ported-yet) lists them and why.
