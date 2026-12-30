"""Writes assets/translations.json, the Calcite plugin directory's listing in the other languages it
has: Simplified Chinese, Japanese, Spanish, Brazilian Portuguese, Norwegian, Swedish, German and
Polish. English is the listing in plugin.toml and assets/description.md. The first four follow the
terms of Calcentials's own messages. The plugin itself doesn't speak the last four, and they say so.

    python scripts/translations.py
"""

import json
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
DOCS = "https://github.com/TrygveDev/calcentials/blob/main/docs"
ISSUES = "https://github.com/TrygveDev/calcentials/issues"
INSTALL = "```\n/plugin install calcentials\n```"

ZH = {
    "summary": "开服需要的 101 条指令：/sethome、传送点、礼包、/tpa、随机传送 (/rtp)、经济、/sell、聊天、管理聊天、禁言、封禁、监狱、/fly 和 /god，还有可点击的菜单、公告和每日消息。可从 EssentialsX 导入家。",
    "description": f"""**玩家第一天就会用到的功能，一个插件全都有。** 家、传送点、`/tpa`、随机传送、礼包、经济、邮件、聊天和管理：101 条指令，用法和你熟悉的 EssentialsX 一样。

## 安装

在服务器控制台运行下面的指令，然后重启：

{INSTALL}

装好就能用。想改什么，就改 `plugins/calcentials/config.toml`。

## 玩家能用什么

- **家：** `/sethome`、`/home`，还有菜单形式的 `/homes`，每个家是一张床，点一下就到。
- **到处走：** `/warp`、`/spawn`、`/back`，去随机地点的 `/rtp`，以及带接受和拒绝按钮的 `/tpa`。
- **礼包：** 在菜单里领取，右键可以先看看里面有什么。新玩家会得到新手礼包。
- **经济：** `/balance`、`/pay`、`/sell` 和 `/baltop`。
- **保持联系：** 离线玩家也能收到的 `/mail`、`/r`、`/ignore`、`@玩家名` 提及和 `/afk`。
- **小功能：** `/hat`、`/trash`、`/seen`、`/playtime` 和 `/ping`。

## 管理人员能用什么

- **管理：** 可设时长的 `/mute`、`/tempban` 和 `/jail`，以及 `/invsee`、`/socialspy`、`/staffchat`、`/clearchat` 和 `/mutechat`。
- **日常工具：** `/fly`、`/god`、`/speed`、`/heal`、`/feed`、`/repair`、`/more`、`/itemname`、`/day`、`/sun` 和 `/broadcast`。
- **在游戏里做礼包：** 把物品放进背包，运行 `/createkit`。附魔和名称都会保留。
- **规则由你定：** 不同等级的家数量、传送延迟和冷却、价格、聊天格式、公告、每日消息和加入消息。
- **也能用在其他玩家身上：** 大多数指令可以带上玩家名，也能在控制台使用，例如 `/fly Alex` 或 `/kit starter Alex`。

## 从 EssentialsX 迁移？

`/calcentials import essentials` 会立刻导入传送点，每位玩家的家和余额会在下次加入时导入。[迁移指南]({DOCS}/migrating-from-essentialsx.md)里有步骤和权限节点对照。

## 其他说明

- **语言：** 玩家看到的是自己游戏设置的语言：英语、简体中文、日语、西班牙语或巴西葡萄牙语。
- **速度：** 有 4,000 名玩家的存档时，加入、聊天和指令的开销与 100 名时相同。默认情况下，玩家移动或战斗时不会运行任何代码。
- **其他插件：** 商店和职业插件可以使用同一份余额，聊天会显示权限组插件给的前缀。
- **权限：** 每条指令都有节点 `calcentials.<指令>`，默认值可以直接使用。
- **免费开源，** 采用 MIT 许可证。

[指令]({DOCS}/commands.md) · [权限]({DOCS}/permissions.md) · [配置]({DOCS}/configuration.md) · [反馈问题或建议指令]({ISSUES})

Calcentials 与 EssentialsX 无关。
""",
}

JA = {
    "summary": "サーバー運営に必要な 101 個のコマンド：/sethome、ワープ地点、キット、/tpa、ランダムテレポート (/rtp)、経済、/sell、チャット、スタッフチャット、ミュート、BAN、牢屋、/fly、/god。クリックできるメニュー、お知らせ、MOTD も。EssentialsX からホームを移行できます。",
    "description": f"""**初日からプレイヤーに求められる機能を、プラグイン 1 つで。** ホーム、ワープ地点、`/tpa`、ランダムテレポート、キット、経済、メール、チャット、モデレーション。101 個のコマンドが、EssentialsX と同じ感覚で使えます。

## インストール

サーバーのコンソールで次のコマンドを実行し、再起動します：

{INSTALL}

そのままで動きます。変えたいところは `plugins/calcentials/config.toml` で変更できます。

## プレイヤーが使えるもの

- **ホーム：** `/sethome`、`/home`、そしてホームごとにベッドが並ぶメニューの `/homes`。クリックすればすぐ移動します。
- **移動：** `/warp`、`/spawn`、`/back`、ランダムな場所へ行く `/rtp`、承認と拒否のボタンが付いた `/tpa`。
- **キット：** メニューから受け取れます。右クリックで先に中身を確認できます。初めて参加したプレイヤーはスターターキットをもらえます。
- **経済：** `/balance`、`/pay`、`/sell`、`/baltop`。
- **連絡：** オフラインのプレイヤーにも届く `/mail`、`/r`、`/ignore`、`@名前` でのメンション、`/afk`。
- **ちょっとした機能：** `/hat`、`/trash`、`/seen`、`/playtime`、`/ping`。

## スタッフが使えるもの

- **モデレーション：** 期間を指定できる `/mute`、`/tempban`、`/jail`、それに `/invsee`、`/socialspy`、`/staffchat`、`/clearchat`、`/mutechat`。
- **日常の道具：** `/fly`、`/god`、`/speed`、`/heal`、`/feed`、`/repair`、`/more`、`/itemname`、`/day`、`/sun`、`/broadcast`。
- **ゲーム内でキット作り：** インベントリに入れて `/createkit` を実行するだけ。エンチャントと名前も残ります。
- **ルールは自由に：** ランクごとのホーム数、テレポートの待機時間とクールダウン、価格、チャット書式、お知らせ、MOTD、参加メッセージ。
- **他のプレイヤーにも：** ほとんどのコマンドはプレイヤー名を指定でき、コンソールからも使えます。例：`/fly Alex`、`/kit starter Alex`。

## EssentialsX から移行しますか？

`/calcentials import essentials` でワープ地点はすぐに、各プレイヤーのホームと残高は次に参加したときに移行します。手順と権限ノードの対応は[移行ガイド]({DOCS}/migrating-from-essentialsx.md)にあります。

## 知っておくと便利

- **言語：** プレイヤーには、ゲームの言語設定に合わせて表示されます。英語、簡体字中国語、日本語、スペイン語、ブラジルポルトガル語に対応しています。
- **速さ：** 参加、チャット、コマンドの負荷は、保存されたプレイヤーが 4,000 人でも 100 人でも同じです。初期設定では、移動や戦闘のたびに動くコードはありません。
- **他のプラグイン：** ショップや職業のプラグインが同じ残高を使えます。チャットには、ランクのプラグインが付けた接頭辞が表示されます。
- **権限：** すべてのコマンドに `calcentials.<コマンド>` のノードがあり、初期値のまま始められます。
- **無料のオープンソース**で、MIT ライセンスです。

[コマンド]({DOCS}/commands.md) · [権限]({DOCS}/permissions.md) · [設定]({DOCS}/configuration.md) · [不具合の報告やコマンドの要望]({ISSUES})

Calcentials は EssentialsX とは関係ありません。
""",
}

ES = {
    "summary": "101 comandos para llevar un servidor: /sethome, warps, kits, /tpa, teletransporte aleatorio (/rtp), dinero, /sell, chat, chat del staff, moderación, bans, cárceles, /fly y /god, con menús para hacer clic. Importa casas de EssentialsX.",
    "description": f"""**Todo lo que los jugadores piden el primer día, en un solo plugin.** Casas, puntos de teletransporte, `/tpa`, teletransporte aleatorio, kits, dinero, correo, chat y moderación: 101 comandos que funcionan como los conoces de EssentialsX.

## Instalación

Ejecuta esto en la consola del servidor y reinicia:

{INSTALL}

Funciona tal cual. Cambia lo que quieras en `plugins/calcentials/config.toml`.

## Lo que tienen tus jugadores

- **Casas:** `/sethome`, `/home` y `/homes`, un menú con una cama por cada casa. Haz clic en una y ya estás allí.
- **Moverse:** `/warp`, `/spawn`, `/back`, `/rtp` a un lugar al azar y `/tpa` con botones para aceptar o rechazar.
- **Kits:** se reclaman en un menú, y con el clic derecho se ve antes lo que hay dentro. Los jugadores nuevos reciben un kit inicial.
- **Dinero:** `/balance`, `/pay`, `/sell` y `/baltop`.
- **Estar en contacto:** `/mail`, que espera a los jugadores desconectados, `/r`, `/ignore`, menciones con `@nombre` y `/afk`.
- **Pequeños detalles:** `/hat`, `/trash`, `/seen`, `/playtime` y `/ping`.

## Lo que tiene tu staff

- **Moderación:** `/mute`, `/tempban` y `/jail` con duración, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` y `/mutechat`.
- **Herramientas del día a día:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` y `/broadcast`.
- **Kits creados en el juego:** llena tu inventario y usa `/createkit`. Se conservan los encantamientos y los nombres.
- **Tus propias reglas:** casas por rango, esperas y tiempos de recarga, precios, formato del chat, anuncios, mensaje del día y mensajes de entrada.
- **También para otros jugadores:** la mayoría de los comandos aceptan el nombre de un jugador y funcionan desde la consola, como `/fly Alex` o `/kit starter Alex`.

## ¿Vienes de EssentialsX?

`/calcentials import essentials` trae tus puntos de teletransporte al momento, y las casas y el saldo de cada jugador cuando vuelve a entrar. [La guía]({DOCS}/migrating-from-essentialsx.md) tiene los pasos y los nodos de permiso.

## Conviene saber

- **Idiomas:** cada jugador lee Calcentials en el idioma de su juego: inglés, chino simplificado, japonés, español o portugués de Brasil.
- **Velocidad:** las entradas, el chat y los comandos cuestan lo mismo con 4000 jugadores guardados que con 100. Por defecto no se ejecuta código cuando los jugadores se mueven o luchan.
- **Otros plugins:** las tiendas y los trabajos pueden usar los mismos saldos, y el chat muestra el prefijo que da tu plugin de rangos.
- **Permisos:** cada comando tiene un nodo, `calcentials.<comando>`, con valores con los que puedes empezar.
- **Gratis y de código abierto,** con licencia MIT.

[Comandos]({DOCS}/commands.md) · [Permisos]({DOCS}/permissions.md) · [Configuración]({DOCS}/configuration.md) · [Informar de un error o pedir un comando]({ISSUES})

Calcentials no está afiliado a EssentialsX.
""",
}

PT = {
    "summary": "101 comandos para cuidar de um servidor: /sethome, warps, kits, /tpa, teleporte aleatório (/rtp), dinheiro, /sell, chat, chat da equipe, moderação, banimentos, prisões, /fly e /god, com menus clicáveis. Importa casas do EssentialsX.",
    "description": f"""**Tudo o que os jogadores pedem no primeiro dia, em um só plugin.** Casas, warps, `/tpa`, teleporte aleatório, kits, dinheiro, mensagens, chat e moderação: 101 comandos que funcionam como você já conhece do EssentialsX.

## Instalação

Rode isto no console do servidor e reinicie:

{INSTALL}

Já funciona assim. Mude o que quiser em `plugins/calcentials/config.toml`.

## O que seus jogadores ganham

- **Casas:** `/sethome`, `/home` e `/homes`, um menu com uma cama para cada casa. Clique em uma e pronto.
- **Ir e vir:** `/warp`, `/spawn`, `/back`, `/rtp` para um lugar aleatório e `/tpa` com botões para aceitar ou recusar.
- **Kits:** pegue em um menu, ou clique com o botão direito para ver antes o que tem dentro. Jogadores novos ganham um kit inicial.
- **Dinheiro:** `/balance`, `/pay`, `/sell` e `/baltop`.
- **Manter contato:** `/mail`, que espera por quem está offline, `/r`, `/ignore`, menções com `@nome` e `/afk`.
- **Coisas pequenas:** `/hat`, `/trash`, `/seen`, `/playtime` e `/ping`.

## O que sua equipe ganha

- **Moderação:** `/mute`, `/tempban` e `/jail` com duração, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` e `/mutechat`.
- **Ferramentas do dia a dia:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` e `/broadcast`.
- **Kits criados no jogo:** encha o inventário e use `/createkit`. Encantamentos e nomes são mantidos.
- **Suas próprias regras:** casas por cargo, atrasos e tempos de recarga de teleporte, preços, formato do chat, anúncios, mensagem do dia e mensagens de entrada.
- **Outros jogadores também:** a maioria dos comandos aceita o nome de um jogador e funciona pelo console, como `/fly Alex` ou `/kit starter Alex`.

## Vindo do EssentialsX?

`/calcentials import essentials` traz suas warps na hora, e as casas e o saldo de cada jogador quando ele entrar de novo. [O guia]({DOCS}/migrating-from-essentialsx.md) tem os passos e os nós de permissão.

## Bom saber

- **Idiomas:** cada jogador lê o Calcentials no idioma do jogo dele: inglês, chinês simplificado, japonês, espanhol ou português do Brasil.
- **Velocidade:** entradas, chat e comandos custam o mesmo com 4.000 jogadores salvos ou com 100. Por padrão, nenhum código roda quando os jogadores se movem ou lutam.
- **Outros plugins:** lojas e empregos podem usar os mesmos saldos, e o chat mostra o prefixo que o seu plugin de cargos dá.
- **Permissões:** cada comando tem um nó, `calcentials.<comando>`, com padrões que já servem para começar.
- **Gratuito e de código aberto,** com licença MIT.

[Comandos]({DOCS}/commands.md) · [Permissões]({DOCS}/permissions.md) · [Configuração]({DOCS}/configuration.md) · [Relatar um erro ou pedir um comando]({ISSUES})

O Calcentials não é afiliado ao EssentialsX.
""",
}

NB = {
    "summary": "101 kommandoer for å drive en server: /sethome, warps, kits, /tpa, tilfeldig teleportering (/rtp), penger, /sell, chat, stabchat, moderering, utestenging, fengsler, /fly og /god, med menyer du kan klikke i. Importerer hjem fra EssentialsX.",
    "description": f"""**Alt spillerne spør etter den første dagen, i én plugin.** Hjem, warps, `/tpa`, tilfeldig teleportering, kits, penger, post, chat og moderering: 101 kommandoer som virker slik du kjenner dem fra EssentialsX.

## Installer

Kjør dette i serverkonsollen, og start på nytt:

{INSTALL}

Den virker som den er. Endre det du vil i `plugins/calcentials/config.toml`.

## Dette får spillerne

- **Hjem:** `/sethome`, `/home` og `/homes` som en meny med en seng for hvert hjem. Klikk på en, så er du der.
- **Komme seg rundt:** `/warp`, `/spawn`, `/back`, `/rtp` til et tilfeldig sted og `/tpa` med knapper for å godta eller avslå.
- **Kits:** ta et fra en meny, eller høyreklikk for å se hva som er i det først. Nye spillere får et startkit.
- **Penger:** `/balance`, `/pay`, `/sell` og `/baltop`.
- **Holde kontakten:** `/mail` som venter på spillere som er offline, `/r`, `/ignore`, `@navn` i chatten og `/afk`.
- **Småting:** `/hat`, `/trash`, `/seen`, `/playtime` og `/ping`.

## Dette får staben

- **Moderering:** `/mute`, `/tempban` og `/jail` med varighet, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` og `/mutechat`.
- **Hverdagsverktøy:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` og `/broadcast`.
- **Kits laget i spillet:** fyll inventaret og kjør `/createkit`. Fortryllelser og navn blir med.
- **Dine egne regler:** hjem per rang, ventetid på teleportering, priser, chatformat, kunngjøringer, dagens melding og velkomstmeldinger.
- **Andre spillere også:** de fleste kommandoene tar et spillernavn og virker fra konsollen, som `/fly Alex` eller `/kit starter Alex`.

## Flytter du fra EssentialsX?

`/calcentials import essentials` henter warpene med en gang, og hjemmene og saldoen til hver spiller neste gang de er innom. [Veiledningen]({DOCS}/migrating-from-essentialsx.md) har stegene og tillatelsene.

## Greit å vite

- **Språk:** spillerne leser Calcentials på språket spillet deres er satt til: engelsk, forenklet kinesisk, japansk, spansk eller brasiliansk portugisisk. Alle andre får engelsk.
- **Fart:** innlogging, chat og kommandoer koster det samme med 4000 lagrede spillere som med 100. Som standard kjører ingen kode når spillere går eller slåss.
- **Andre plugins:** butikker og jobber kan bruke de samme saldoene, og chatten viser prefikset rang-pluginen din gir.
- **Tillatelser:** hver kommando har en node, `calcentials.<kommando>`, med standardverdier du kan starte med.
- **Gratis og åpen kildekode,** med MIT-lisens.

[Kommandoer]({DOCS}/commands.md) · [Tillatelser]({DOCS}/permissions.md) · [Innstillinger]({DOCS}/configuration.md) · [Meld en feil eller be om en kommando]({ISSUES})

Calcentials er ikke tilknyttet EssentialsX.
""",
}

SV = {
    "summary": "101 kommandon för att driva en server: /sethome, warps, kits, /tpa, slumpmässig teleportering (/rtp), pengar, /sell, chatt, personalchatt, moderering, avstängningar, fängelser, /fly och /god, med menyer att klicka i. Importerar hem från EssentialsX.",
    "description": f"""**Allt spelarna frågar efter första dagen, i ett enda plugin.** Hem, warps, `/tpa`, slumpmässig teleportering, kits, pengar, post, chatt och moderering: 101 kommandon som fungerar så som du känner dem från EssentialsX.

## Installera

Kör det här i serverkonsolen och starta om:

{INSTALL}

Det fungerar som det är. Ändra det du vill i `plugins/calcentials/config.toml`.

## Det här får spelarna

- **Hem:** `/sethome`, `/home` och `/homes` som en meny med en säng för varje hem. Klicka på en så är du där.
- **Ta sig runt:** `/warp`, `/spawn`, `/back`, `/rtp` till en slumpmässig plats och `/tpa` med knappar för att godta eller avböja.
- **Kits:** ta ett från en meny, eller högerklicka för att se vad som finns i det först. Nya spelare får ett startkit.
- **Pengar:** `/balance`, `/pay`, `/sell` och `/baltop`.
- **Hålla kontakten:** `/mail` som väntar på spelare som är offline, `/r`, `/ignore`, `@namn` i chatten och `/afk`.
- **Småsaker:** `/hat`, `/trash`, `/seen`, `/playtime` och `/ping`.

## Det här får personalen

- **Moderering:** `/mute`, `/tempban` och `/jail` med tidsgräns, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` och `/mutechat`.
- **Vardagsverktyg:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` och `/broadcast`.
- **Kits gjorda i spelet:** fyll ditt förråd och kör `/createkit`. Förtrollningar och namn följer med.
- **Dina egna regler:** hem per rang, väntetider för teleportering, priser, chattformat, meddelanden på timer, dagens meddelande och välkomstmeddelanden.
- **Andra spelare också:** de flesta kommandon tar ett spelarnamn och fungerar från konsolen, som `/fly Alex` eller `/kit starter Alex`.

## Flyttar du från EssentialsX?

`/calcentials import essentials` hämtar dina warps direkt, och varje spelares hem och saldo nästa gång de är inne. [Guiden]({DOCS}/migrating-from-essentialsx.md) har stegen och behörigheterna.

## Bra att veta

- **Språk:** spelarna läser Calcentials på det språk deras spel är inställt på: engelska, förenklad kinesiska, japanska, spanska eller brasiliansk portugisiska. Alla andra får engelska.
- **Fart:** inloggningar, chatt och kommandon kostar lika mycket med 4 000 sparade spelare som med 100. Som standard körs ingen kod när spelare rör sig eller slåss.
- **Andra plugins:** butiker och jobb kan använda samma saldon, och chatten visar prefixet som ditt rangplugin ger.
- **Behörigheter:** varje kommando har en nod, `calcentials.<kommando>`, med standardvärden du kan börja med.
- **Gratis och öppen källkod,** med MIT-licens.

[Kommandon]({DOCS}/commands.md) · [Behörigheter]({DOCS}/permissions.md) · [Inställningar]({DOCS}/configuration.md) · [Rapportera ett fel eller be om ett kommando]({ISSUES})

Calcentials är inte anslutet till EssentialsX.
""",
}

DE = {
    "summary": "101 Befehle für deinen Server: /sethome, Warps, Kits, /tpa, zufälliges Teleportieren (/rtp), Geld, /sell, Chat, Team-Chat, Moderation, Banns, Gefängnisse, /fly und /god, mit Menüs zum Anklicken. Importiert Homes aus EssentialsX.",
    "description": f"""**Alles, wonach Spieler am ersten Tag fragen, in einem Plugin.** Homes, Warps, `/tpa`, zufälliges Teleportieren, Kits, Geld, Post, Chat und Moderation: 101 Befehle, die so funktionieren, wie du sie von EssentialsX kennst.

## Installieren

Gib das in der Serverkonsole ein und starte neu:

{INSTALL}

Es läuft sofort. Was du ändern willst, steht in `plugins/calcentials/config.toml`.

## Das bekommen deine Spieler

- **Homes:** `/sethome`, `/home` und `/homes` als Menü mit einem Bett für jedes Home. Ein Klick, und du bist da.
- **Herumkommen:** `/warp`, `/spawn`, `/back`, `/rtp` an einen zufälligen Ort und `/tpa` mit Knöpfen zum Annehmen oder Ablehnen.
- **Kits:** im Menü abholen oder mit Rechtsklick vorher hineinschauen. Neue Spieler bekommen ein Starter-Kit.
- **Geld:** `/balance`, `/pay`, `/sell` und `/baltop`.
- **In Kontakt bleiben:** `/mail`, das auf Spieler wartet, die offline sind, `/r`, `/ignore`, `@Name` im Chat und `/afk`.
- **Kleinigkeiten:** `/hat`, `/trash`, `/seen`, `/playtime` und `/ping`.

## Das bekommt dein Team

- **Moderation:** `/mute`, `/tempban` und `/jail` auf Zeit, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` und `/mutechat`.
- **Werkzeuge für jeden Tag:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` und `/broadcast`.
- **Kits aus dem Spiel:** Inventar füllen und `/createkit` eingeben. Verzauberungen und Namen bleiben erhalten.
- **Deine eigenen Regeln:** Homes pro Rang, Wartezeiten beim Teleportieren, Preise, Chatformat, Ankündigungen, Nachricht des Tages und Beitrittsnachrichten.
- **Auch für andere Spieler:** Die meisten Befehle nehmen einen Spielernamen und laufen in der Konsole, etwa `/fly Alex` oder `/kit starter Alex`.

## Umzug von EssentialsX?

`/calcentials import essentials` holt deine Warps sofort und die Homes und das Guthaben jedes Spielers, sobald er wieder da ist. [Die Anleitung]({DOCS}/migrating-from-essentialsx.md) nennt die Schritte und die Rechte.

## Gut zu wissen

- **Sprachen:** Spieler lesen Calcentials in der Sprache ihres Spiels: Englisch, vereinfachtes Chinesisch, Japanisch, Spanisch oder brasilianisches Portugiesisch. Alle anderen sehen Englisch.
- **Tempo:** Beitritte, Chat und Befehle kosten mit 4.000 gespeicherten Spielern so viel wie mit 100. Standardmäßig läuft kein Code, wenn Spieler sich bewegen oder kämpfen.
- **Andere Plugins:** Shops und Jobs können dieselben Guthaben nutzen, und der Chat zeigt das Präfix aus deinem Rang-Plugin.
- **Rechte:** Jeder Befehl hat einen Knoten, `calcentials.<befehl>`, mit Voreinstellungen, mit denen du loslegen kannst.
- **Kostenlos und Open Source,** unter der MIT-Lizenz.

[Befehle]({DOCS}/commands.md) · [Rechte]({DOCS}/permissions.md) · [Konfiguration]({DOCS}/configuration.md) · [Fehler melden oder Befehl wünschen]({ISSUES})

Calcentials gehört nicht zu EssentialsX.
""",
}

PL = {
    "summary": "101 komendy do prowadzenia serwera: /sethome, warpy, zestawy, /tpa, losowa teleportacja (/rtp), pieniądze, /sell, czat, czat ekipy, moderacja, bany, więzienia, /fly i /god, z menu do klikania. Importuje domy z EssentialsX.",
    "description": f"""**Wszystko, o co gracze pytają pierwszego dnia, w jednym pluginie.** Domy, warpy, `/tpa`, losowa teleportacja, zestawy, pieniądze, poczta, czat i moderacja: 101 komendy, które działają tak, jak znasz je z EssentialsX.

## Instalacja

Wpisz to w konsoli serwera i uruchom go ponownie:

{INSTALL}

Działa od razu. Co chcesz, zmienisz w `plugins/calcentials/config.toml`.

## Co dostają gracze

- **Domy:** `/sethome`, `/home` oraz `/homes` jako menu z łóżkiem dla każdego domu. Kliknij i już tam jesteś.
- **Podróże:** `/warp`, `/spawn`, `/back`, `/rtp` w losowe miejsce i `/tpa` z przyciskami, by przyjąć lub odrzucić.
- **Zestawy:** odbierz z menu albo kliknij prawym przyciskiem, by najpierw zajrzeć do środka. Nowi gracze dostają zestaw startowy.
- **Pieniądze:** `/balance`, `/pay`, `/sell` i `/baltop`.
- **Kontakt:** `/mail`, który czeka na graczy offline, `/r`, `/ignore`, wzmianki `@nick` i `/afk`.
- **Drobiazgi:** `/hat`, `/trash`, `/seen`, `/playtime` i `/ping`.

## Co dostaje ekipa

- **Moderacja:** `/mute`, `/tempban` i `/jail` na czas, `/invsee`, `/socialspy`, `/staffchat`, `/clearchat` i `/mutechat`.
- **Narzędzia na co dzień:** `/fly`, `/god`, `/speed`, `/heal`, `/feed`, `/repair`, `/more`, `/itemname`, `/day`, `/sun` i `/broadcast`.
- **Zestawy tworzone w grze:** napełnij ekwipunek i wpisz `/createkit`. Zaklęcia i nazwy zostają.
- **Własne zasady:** liczba domów dla rangi, opóźnienia teleportacji, ceny, format czatu, ogłoszenia, wiadomość dnia i wiadomości powitalne.
- **Także dla innych graczy:** większość komend przyjmuje nick gracza i działa z konsoli, na przykład `/fly Alex` albo `/kit starter Alex`.

## Przenosisz się z EssentialsX?

`/calcentials import essentials` od razu przenosi warpy, a domy i stan konta każdego gracza, gdy znów wejdzie. [Poradnik]({DOCS}/migrating-from-essentialsx.md) opisuje kroki i uprawnienia.

## Warto wiedzieć

- **Języki:** gracze widzą Calcentials w języku swojej gry: angielskim, chińskim uproszczonym, japońskim, hiszpańskim lub brazylijskim portugalskim. Pozostali widzą angielski.
- **Szybkość:** wejścia, czat i komendy kosztują tyle samo przy 4000 zapisanych graczy co przy 100. Domyślnie żaden kod nie działa, gdy gracze chodzą lub walczą.
- **Inne pluginy:** sklepy i prace mogą używać tych samych kont, a czat pokazuje prefiks z twojego pluginu rang.
- **Uprawnienia:** każda komenda ma węzeł `calcentials.<komenda>` z domyślnymi ustawieniami na start.
- **Darmowy i otwarty,** na licencji MIT.

[Komendy]({DOCS}/commands.md) · [Uprawnienia]({DOCS}/permissions.md) · [Konfiguracja]({DOCS}/configuration.md) · [Zgłoś błąd lub poproś o komendę]({ISSUES})

Calcentials nie jest powiązany z EssentialsX.
""",
}


def main() -> None:
    out = {"zh": ZH, "ja": JA, "es": ES, "pt": PT, "nb": NB, "sv": SV, "de": DE, "pl": PL}
    for lang, t in out.items():
        assert len(t["summary"]) <= 256, (lang, len(t["summary"]))
        assert len(t["description"]) <= 20000, (lang, len(t["description"]))
    path = ROOT / "assets" / "translations.json"
    path.write_text(json.dumps(out, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(path.relative_to(ROOT))


if __name__ == "__main__":
    main()
