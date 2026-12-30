**Everything players ask for on day one, in one plugin.** Homes, warps, `/tpa`, random teleport, kits, money, mail, chat and moderation: 101 commands that work the way you know them from EssentialsX.

## Install

Run this in the server console, then restart:

```
/plugin install calcentials
```

It works as it is. Change what you like in `plugins/calcentials/config.toml`.

## What your players get

- **Homes:** `/sethome`, `/home`, and `/homes` as a menu with a bed for each home. Click one and you're there.
- **Getting around:** `/warp`, `/spawn`, `/back`, `/rtp` for a random place, and `/tpa` with buttons to accept or decline.
- **Kits:** take one from a menu, or right-click it to look inside first. New players get a starter kit.
- **Money:** `/balance`, `/pay`, `/sell` and `/baltop`.
- **Keeping in touch:** `/mail` that waits for players who are offline, `/r`, `/ignore`, `@name` mentions and `/afk`.
- **Small things:** `/hat`, `/trash`, `/seen`, `/playtime` and `/ping`.

## What your staff gets

- **Moderation:** `/mute`, `/tempban` and `/jail` with times, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` and `/mutechat`.
- **Everyday tools:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` and `/broadcast`.
- **Kits made in game:** fill your inventory and run `/createkit`. Enchantments and names are kept.
- **Your own rules:** homes per rank, teleport delays and cooldowns, prices, the chat format, announcements, the MOTD and join messages.
- **Other players too:** most commands take a player's name and work from the console, such as `/fly Alex` or `/kit starter Alex`.

## Moving from EssentialsX?

`/calcentials import essentials` brings your warps at once, and each player's homes and balance when they next join. [The guide](https://github.com/TrygveDev/calcentials/blob/main/docs/migrating-from-essentialsx.md) has the steps and the permission nodes.

## Good to know

- **Languages:** players read Calcentials in the language their game is set to: English, Simplified Chinese, Japanese, Spanish or Brazilian Portuguese.
- **Speed:** joins, chat and commands cost the same with 4,000 saved players as with 100. By default no code runs when players move or fight.
- **Other plugins:** shops and jobs can use the same balances, and chat shows the prefix your rank plugin gives.
- **Permissions:** every command has a node, `calcentials.<command>`, with defaults you can start with.
- **Free and open source,** under the MIT license.

[Commands](https://github.com/TrygveDev/calcentials/blob/main/docs/commands.md) · [Permissions](https://github.com/TrygveDev/calcentials/blob/main/docs/permissions.md) · [Configuration](https://github.com/TrygveDev/calcentials/blob/main/docs/configuration.md) · [Report a bug or ask for a command](https://github.com/TrygveDev/calcentials/issues)

Calcentials is not affiliated with EssentialsX.
