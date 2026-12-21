"""Writes assets/translations.json, the Calcite plugin directory's listing in Calcentials's other
languages: Simplified Chinese, Japanese, Spanish and Brazilian Portuguese. English is the listing
in plugin.toml and assets/description.md. The terms follow Calcentials's own messages.

    python scripts/translations.py
"""

import json
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent

ZH = {
    "summary": "Calcite 服务器的必备指令：家、传送点、出生点、/back、传送请求、邮件、经济、礼包、监狱、禁言和暂离，全部在一个原生 Calx 文件里。",
    "description": """**Calcentials 是 Calcite 服务器的一套必备指令。** 它提供家、传送点、传送请求、邮件、经济、禁言、监狱、礼包、暂离，以及 EssentialsX 为 Paper 服务器提供的其他日常功能。

名字由 Calcite 和 Essentials 组合而成。整个插件是一个原生 Calx 文件。

## 功能

- **家：** `/sethome`、`/home`、`/delhome`、`/renamehome`、`/homes`，可限制每位玩家的数量，并可用 `玩家:家` 前往其他玩家的家
- **传送点：** `/setwarp`、`/warp`、`/delwarp`、`/warps`、`/warpinfo`，可为每个传送点设置权限
- **出生点：** `/setspawn`、`/spawn`、`/delspawn`，可为每个世界设置出生点，支持首次加入出生点和在出生点重生
- **传送：** `/back`、`/tpself`、`/tpr`（随机传送）和 `/settpr`、`/tpoffline`、`/top`、`/bottom`、`/jump`，以及传送延迟和冷却
- **传送请求：** `/tpa`、`/tpahere`、`/tpaccept`、`/tpdeny`、`/tpacancel`、`/tptoggle`、`/tpauto`、`/tpaall`
- **消息：** 回复原版 `/msg` 的 `/r`、发给离线玩家的 `/mail`、`/ignore`、`/msgtoggle`、`/helpop`、`/socialspy`
- **聊天：** 带前缀、玩家名和世界的聊天格式，`@玩家名` 提及，`/staffchat`、`/clearchat`、`/mutechat`，发言间隔，屏蔽了发送者的玩家看不到其消息
- **统一的消息：** 所有消息外观一致，颜色可以修改，家、传送点、礼包、名字和指令都可以点击，并可定时发送公告
- **经济：** `/balance`、`/pay`、`/paytoggle`、`/baltop`、`/eco`，以及供其他插件使用的经济服务，就像 Paper 上的 Vault
- **出售：** `/sell`、`/worth`、`/setworth`，价格写在配置中
- **管理：** `/mute`、`/unmute`、`/tempban`、`/kickall`
- **监狱：** `/setjail`、`/deljail`、`/jails`、`/jail`、`/unjail`，支持时长和允许的指令
- **信息：** `/seen`、`/playtime`、`/whois`、`/near`、`/getpos`、`/compass`、`/depth`、`/ping`、`/rules`、`/motd`
- **礼包：** `/kit`、`/kits`、`/showkit`、`/createkit`、`/delkit`，支持冷却、每个礼包的权限和首次加入礼包。游戏内创建的礼包会保留附魔和名称。
- **暂离：** `/afk [消息]`，玩家静止不动时自动暂离，可选暂离踢出，以及在 Tab 列表中可选的 `[AFK]` 标签
- **管理员：** `/heal`、`/feed`、`/broadcast`、`/broadcastworld`、`/god`、`/fly`、`/speed`、`/flyspeed`、`/walkspeed`、`/repair`、`/kitreset`、`/lightning`、`/suicide`
- **导入：** `/calcentials import essentials` 从 EssentialsX 导入传送点，并在每位玩家下次上线时导入其家和余额
- **加入和退出：** 自定义加入和退出消息、首次加入欢迎语和每日消息
- **语言：** 英语、简体中文、日语、西班牙语和巴西葡萄牙语

与 EssentialsX 一样，大多数指令可以带上其他玩家的名字（需要 `.others` 权限），也可以在控制台使用：`/fly Alex`、`/god Alex off`、`/speed 5 Alex`、`/spawn Alex`、`/home Alex:base`、`/kit starter Alex`。

Calcentials 不重复 Calcite 或原版已有的指令。请使用 Calcite 的 `/gmc`、`/gms`、`/gma`、`/gmsp`，以及原版的 `/msg`、`/tell`、`/w`、`/time`、`/weather`、`/tp`、`/give`、`/ban`、`/kick` 和 `/effect`。

每个权限节点的格式都是 `calcentials.<指令>`。

## 目前可用的功能

Calcentials 面向 Calcite 插件 API `calcite_v1`，为 2026-12-20 的 Calcite main 分支构建。2026-12-18 的每夜版可以为插件运行控制台指令、告知玩家手持的物品、设置饥饿值，并把原版传送和指令发给插件。因此在该版本上，`/feed`、`/heal`、踢出、`/tempban`、`/sell hand`、原版 `/tp` 之后的 `/back` 以及对 `/msg` 的禁言都可以使用，家、传送点、出生点、传送请求、已加载的本地区块内的 `/tpr`、监狱、礼包、经济和聊天格式也同样可用。从 2026-12-20 的每夜版起，`/tempban` 使用 Calcite 自己的封禁列表；从下一个每夜版起，`/tpr` 会在不移动玩家的情况下加载目的地。在 2026-12-16 及之后的较旧每夜版上，其余功能可以使用，需要更新版本的指令会给出提示。详情见[状态页面](https://github.com/TrygveDev/calcentials/blob/main/docs/status.md)。

## 为什么快

Calcite 插件在服务器进程中、在每个区域的 tick 里运行。Calcentials 遵循 Calcite 对高性能插件的规则：

- **没有全局状态。** 数据保存在宿主管理的记录中。余额和邮件这类由许多玩家修改的服务器记录只在全局阶段写入，因此区域之间不会竞争。
- **不处理移动、伤害或死亡事件。** 移动、战斗和生物死亡路径上没有插件代码。自动暂离改为每 20 秒检查一次玩家列表。
- **没有跨区域调用。** 传送请求或回复是发往对方玩家所在区域的消息。
- **每条记录只读一次。** 一条指令对所需的每条记录只读一次，最多写一次。

## 安装

1. 停止服务器。把 `calcentials.calcite` 放进 `plugins/` 文件夹，不要解压。
2. 在 `calcite.properties` 的 `trusted-plugins` 中加入 `calcentials`。这样会授予 `console` 和 `moderation` 能力，`/heal` 的效果、`/suicide`、`/lightning`、`/tempban`、`/kickall` 和暂离踢出都需要它们。较旧的 Calcite 每夜版还需要这一设置才能加载预编译插件。
3. 启动服务器。Calcentials 会把配置写到 `plugins/calcentials/config.toml`。

[文档](https://github.com/TrygveDev/calcentials#documentation)列出了每条指令、权限和配置项，以及如何从 EssentialsX 迁移。

Calcentials 采用 MIT 许可证，与 EssentialsX 无关。
""",
}

JA = {
    "summary": "Calcite サーバーの必須コマンド集：ホーム、ワープ地点、スポーン、/back、テレポートリクエスト、メール、経済、キット、牢屋、ミュート、離席。すべてネイティブ Calx ファイル 1 つで。",
    "description": """**Calcentials は Calcite サーバー向けの必須コマンド集です。** ホーム、ワープ地点、テレポートリクエスト、メール、経済、ミュート、牢屋、キット、離席など、EssentialsX が Paper サーバーに提供している日常的な機能を揃えています。

名前は Calcite と Essentials を合わせたものです。プラグイン全体がネイティブ Calx ファイル 1 つです。

## 機能

- **ホーム：** `/sethome`、`/home`、`/delhome`、`/renamehome`、`/homes`。プレイヤーごとの上限と、他のプレイヤーのホームを指す `プレイヤー:ホーム` に対応
- **ワープ地点：** `/setwarp`、`/warp`、`/delwarp`、`/warps`、`/warpinfo`。ワープ地点ごとの権限も設定可能
- **スポーン：** `/setspawn`、`/spawn`、`/delspawn`。ワールドごとのスポーン、初回参加時のスポーン、スポーンでのリスポーン
- **テレポート：** `/back`、`/tpself`、`/tpr`（ランダムテレポート）と `/settpr`、`/tpoffline`、`/top`、`/bottom`、`/jump`、テレポートの待機時間とクールダウン
- **テレポートリクエスト：** `/tpa`、`/tpahere`、`/tpaccept`、`/tpdeny`、`/tpacancel`、`/tptoggle`、`/tpauto`、`/tpaall`
- **メッセージ：** バニラの `/msg` に返信する `/r`、オフラインのプレイヤーにも届く `/mail`、`/ignore`、`/msgtoggle`、`/helpop`、`/socialspy`
- **チャット：** 接頭辞、プレイヤー名、ワールドを含むチャット書式、`@名前` でのメンション、`/staffchat`、`/clearchat`、`/mutechat`、発言の間隔。送信者を `/ignore` したプレイヤーにはそのチャットが表示されません
- **そろったメッセージ：** すべてのメッセージが同じ見た目で、色を変更できます。ホーム、ワープ地点、キット、名前、コマンドはクリックでき、お知らせを定期的に送れます
- **経済：** `/balance`、`/pay`、`/paytoggle`、`/baltop`、`/eco`。Paper の Vault のように、他のプラグインが使える経済サービスもあります
- **売却：** `/sell`、`/worth`、`/setworth`。価格は設定ファイルで指定
- **モデレーション：** `/mute`、`/unmute`、`/tempban`、`/kickall`
- **牢屋：** `/setjail`、`/deljail`、`/jails`、`/jail`、`/unjail`。期間と使用できるコマンドを指定可能
- **情報：** `/seen`、`/playtime`、`/whois`、`/near`、`/getpos`、`/compass`、`/depth`、`/ping`、`/rules`、`/motd`
- **キット：** `/kit`、`/kits`、`/showkit`、`/createkit`、`/delkit`。クールダウン、キットごとの権限、初回参加キットに対応。ゲーム内で作ったキットはエンチャントと名前を保持します。
- **離席：** `/afk [メッセージ]`、動かないプレイヤーの自動離席、任意の離席キック、Tab リストの任意の `[AFK]` 表示
- **管理：** `/heal`、`/feed`、`/broadcast`、`/broadcastworld`、`/god`、`/fly`、`/speed`、`/flyspeed`、`/walkspeed`、`/repair`、`/kitreset`、`/lightning`、`/suicide`
- **インポート：** `/calcentials import essentials` で EssentialsX のワープ地点を移行し、各プレイヤーのホームと残高は次回ログイン時に移行します
- **参加と退出：** 参加・退出メッセージのカスタマイズ、初回参加時の歓迎メッセージ、MOTD
- **言語：** 英語、簡体字中国語、日本語、スペイン語、ブラジルポルトガル語

EssentialsX と同じく、ほとんどのコマンドは `.others` 権限があれば他のプレイヤー名を指定でき、コンソールからも使えます：`/fly Alex`、`/god Alex off`、`/speed 5 Alex`、`/spawn Alex`、`/home Alex:base`、`/kit starter Alex`。

Calcentials は Calcite やバニラにすでにあるコマンドを重複して実装しません。Calcite の `/gmc`、`/gms`、`/gma`、`/gmsp` と、バニラの `/msg`、`/tell`、`/w`、`/time`、`/weather`、`/tp`、`/give`、`/ban`、`/kick`、`/effect` を使ってください。

権限ノードはすべて `calcentials.<コマンド>` の形式です。

## 現在動作する機能

Calcentials は Calcite プラグイン API `calcite_v1` を対象とし、2026-12-20 時点の Calcite main 向けにビルドされています。2026-12-18 のナイトリー版では、プラグインからコンソールコマンドを実行でき、プレイヤーが手に持っているアイテムを判別でき、満腹度を設定でき、原版のテレポートとコマンドがプラグインに届きます。そのため、`/feed`、`/heal`、キック、`/tempban`、`/sell hand`、原版の `/tp` の後の `/back`、`/msg` のミュートが、ホーム、ワープ地点、スポーン、テレポートリクエスト、同じリージョンの読み込み済みチャンクへの `/tpr`、牢屋、キット、経済、チャット書式とともに動作します。2026-12-20 のナイトリー版からは `/tempban` が Calcite 自身の BAN リストを使い、次のナイトリー版からは `/tpr` がプレイヤーを動かさずに目的地を読み込みます。2026-12-16 以降の古いナイトリー版では、それ以外は動作し、新しい版が必要なコマンドはその旨を表示します。詳しくは[ステータスページ](https://github.com/TrygveDev/calcentials/blob/main/docs/status.md)をご覧ください。

## 速さの理由

Calcite プラグインはサーバープロセス内で、各リージョンの tick の中で動きます。Calcentials は高速なプラグインのための Calcite のルールに従っています：

- **グローバルな状態を持ちません。** データはホストが管理するレコードに保存します。残高やメールのように多くのプレイヤーが変更するサーバーレコードはグローバルフェーズでのみ書き込むため、リージョン同士が競合しません。
- **移動、ダメージ、死亡のイベントを処理しません。** 移動、戦闘、モブの死亡の処理経路にプラグインのコードはありません。自動離席は代わりに 20 秒ごとにプレイヤー一覧を確認します。
- **リージョンをまたぐ呼び出しをしません。** テレポートリクエストやその返答は、相手プレイヤーのリージョンへのメッセージです。
- **各レコードは一度だけ読みます。** コマンドは必要なレコードをそれぞれ一度だけ読み、書き込みも多くて一度です。

## インストール

1. サーバーを停止します。`calcentials.calcite` を `plugins/` フォルダに置きます。ファイルは展開しないでください。
2. `calcite.properties` の `trusted-plugins` に `calcentials` を追加します。これで `console` と `moderation` の権限が付与されます。`/heal` の効果、`/suicide`、`/lightning`、`/tempban`、`/kickall`、離席キックにはこれが必要です。古い Calcite のナイトリー版では、ビルド済みのプラグインを読み込むためにもこの設定が必要です。
3. サーバーを起動します。Calcentials は設定を `plugins/calcentials/config.toml` に書き出します。

[ドキュメント](https://github.com/TrygveDev/calcentials#documentation)には、すべてのコマンド、権限、設定項目と、EssentialsX からの移行方法が載っています。

Calcentials は MIT ライセンスで、EssentialsX とは関係ありません。
""",
}

ES = {
    "summary": "Comandos esenciales para servidores Calcite: casas, puntos de teletransporte, spawn, /back, solicitudes de teletransporte, correo, economía, kits, cárceles, silencios y AFK, en un solo archivo Calx nativo.",
    "description": """**Calcentials es un conjunto de comandos esenciales para servidores Calcite.** Te da casas, puntos de teletransporte, solicitudes de teletransporte, correo, economía, silencios, cárceles, kits, AFK y las demás funciones cotidianas que EssentialsX da a los servidores Paper.

El nombre une Calcite y Essentials. Es un solo archivo Calx nativo.

## Funciones

- **Casas:** `/sethome`, `/home`, `/delhome`, `/renamehome`, `/homes`, con un límite por jugador y `jugador:casa` para las casas de otros jugadores
- **Puntos de teletransporte:** `/setwarp`, `/warp`, `/delwarp`, `/warps`, `/warpinfo`, con permisos opcionales para cada uno
- **Spawn:** `/setspawn`, `/spawn`, `/delspawn`, un spawn por mundo si lo quieres, spawn de primera entrada y reaparición en el spawn
- **Teletransporte:** `/back`, `/tpself`, `/tpr` (teletransporte aleatorio) con `/settpr`, `/tpoffline`, `/top`, `/bottom`, `/jump`, y esperas y tiempos de recarga
- **Solicitudes de teletransporte:** `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto`, `/tpaall`
- **Mensajes:** `/r` para el `/msg` vanilla, `/mail` para jugadores desconectados, `/ignore`, `/msgtoggle`, `/helpop`, `/socialspy`
- **Chat:** un formato de chat con el prefijo, el nombre y el mundo del jugador, menciones con `@nombre`, `/staffchat`, `/clearchat`, `/mutechat`, una espera entre mensajes, y chat oculto para quienes ignoran al remitente con `/ignore`
- **Mensajes uniformes:** todos los mensajes tienen el mismo aspecto, con colores que puedes cambiar, casas, puntos de teletransporte, kits, nombres y comandos en los que se puede hacer clic, y anuncios periódicos
- **Dinero:** `/balance`, `/pay`, `/paytoggle`, `/baltop`, `/eco`, y un servicio de economía que otros plugins pueden usar, como se usa Vault en Paper
- **Venta:** `/sell`, `/worth`, `/setworth`, con precios en la configuración
- **Moderación:** `/mute`, `/unmute`, `/tempban`, `/kickall`
- **Cárceles:** `/setjail`, `/deljail`, `/jails`, `/jail`, `/unjail`, con tiempos y comandos permitidos
- **Información:** `/seen`, `/playtime`, `/whois`, `/near`, `/getpos`, `/compass`, `/depth`, `/ping`, `/rules`, `/motd`
- **Kits:** `/kit`, `/kits`, `/showkit`, `/createkit`, `/delkit`, con tiempos de recarga, permisos por kit y un kit de primera entrada. Los kits creados en el juego conservan encantamientos y nombres.
- **AFK:** `/afk [mensaje]`, AFK automático cuando un jugador no se mueve, expulsión opcional por AFK y una etiqueta `[AFK]` opcional en la lista de jugadores
- **Administración:** `/heal`, `/feed`, `/broadcast`, `/broadcastworld`, `/god`, `/fly`, `/speed`, `/flyspeed`, `/walkspeed`, `/repair`, `/kitreset`, `/lightning`, `/suicide`
- **Importación:** `/calcentials import essentials` trae los puntos de teletransporte de EssentialsX, y las casas y el saldo de cada jugador cuando vuelve a conectarse
- **Entrada y salida:** mensajes de entrada y salida personalizados, bienvenida de primera entrada y mensaje del día
- **Idiomas:** inglés, chino simplificado, japonés, español y portugués de Brasil

Como en EssentialsX, la mayoría de los comandos aceptan el nombre de otro jugador, con un permiso `.others`, y funcionan desde la consola: `/fly Alex`, `/god Alex off`, `/speed 5 Alex`, `/spawn Alex`, `/home Alex:base`, `/kit starter Alex`.

Calcentials no copia comandos que Calcite o vanilla ya tienen. Usa `/gmc`, `/gms`, `/gma` y `/gmsp` de Calcite, y `/msg`, `/tell`, `/w`, `/time`, `/weather`, `/tp`, `/give`, `/ban`, `/kick` y `/effect` de vanilla.

Cada nodo de permiso tiene la forma `calcentials.<comando>`.

## Qué funciona hoy

Calcentials usa la API de plugins de Calcite `calcite_v1` y está compilado para la rama main de Calcite del 2026-12-20. La versión nightly del 2026-12-18 ejecuta comandos de consola para los plugins, les dice qué objeto tiene un jugador en la mano, cambia el hambre y les envía los teletransportes y comandos de vanilla. Por eso allí funcionan `/feed`, `/heal`, las expulsiones, `/tempban`, `/sell hand`, `/back` después de un `/tp` de vanilla y los silencios en `/msg`, junto con las casas, los puntos de teletransporte, los spawns, las solicitudes de teletransporte, `/tpr` en terreno ya cargado de la misma región, las cárceles, los kits, la economía y el formato de chat. Desde la versión nightly del 2026-12-20, `/tempban` usa la propia lista de bloqueos de Calcite, y desde la siguiente, `/tpr` carga el destino sin mover al jugador. En una versión nightly anterior, desde la del 2026-12-16, el resto funciona y los comandos que necesitan algo más reciente lo indican. La [página de estado](https://github.com/TrygveDev/calcentials/blob/main/docs/status.md) tiene los detalles.

## Por qué es rápido

Un plugin de Calcite se ejecuta dentro del proceso del servidor, en el tick de cada región. Calcentials sigue las reglas de Calcite para plugins rápidos:

- **No guarda estado global.** Los datos están en registros que gestiona el servidor. Los registros que cambian muchos jugadores, como los saldos y el correo, solo se escriben en la fase global, así que las regiones nunca compiten.
- **No maneja eventos de movimiento, daño ni muerte.** Las rutas de movimiento, combate y muerte de criaturas no tienen código del plugin. El AFK automático revisa la lista de jugadores cada 20 segundos.
- **No hace llamadas entre regiones.** Una solicitud de teletransporte o una respuesta es un mensaje a la región del otro jugador.
- **Lee cada registro una sola vez.** Un comando lee una vez cada registro que necesita y lo escribe como mucho una vez.

## Instalación

1. Detén el servidor. Pon `calcentials.calcite` en su carpeta `plugins/`. No descomprimas el archivo.
2. Añade `calcentials` a `trusted-plugins` en `calcite.properties`. Así obtiene las capacidades `console` y `moderation`, que necesitan los efectos de `/heal`, `/suicide`, `/lightning`, `/tempban`, `/kickall` y la expulsión por AFK. Las versiones nightly antiguas de Calcite también lo exigen para cargar cualquier plugin precompilado.
3. Inicia el servidor. Calcentials escribe su configuración en `plugins/calcentials/config.toml`.

La [documentación](https://github.com/TrygveDev/calcentials#documentation) enumera cada comando, permiso y opción de configuración, y explica cómo migrar desde EssentialsX.

Calcentials tiene licencia MIT y no está afiliado a EssentialsX.
""",
}

PT = {
    "summary": "Comandos essenciais para servidores Calcite: casas, warps, spawn, /back, pedidos de teleporte, mensagens, economia, kits, prisões, silenciamentos e AFK, em um único arquivo Calx nativo.",
    "description": """**Calcentials é um conjunto de comandos essenciais para servidores Calcite.** Ele oferece casas, warps, pedidos de teleporte, mensagens, economia, silenciamentos, prisões, kits, AFK e os outros recursos do dia a dia que o EssentialsX oferece aos servidores Paper.

O nome junta Calcite e Essentials. É um único arquivo Calx nativo.

## Recursos

- **Casas:** `/sethome`, `/home`, `/delhome`, `/renamehome`, `/homes`, com limite por jogador e `jogador:casa` para as casas de outros jogadores
- **Warps:** `/setwarp`, `/warp`, `/delwarp`, `/warps`, `/warpinfo`, com permissões opcionais por warp
- **Spawn:** `/setspawn`, `/spawn`, `/delspawn`, um spawn por mundo se você quiser, spawn de primeira entrada e renascimento no spawn
- **Teleporte:** `/back`, `/tpself`, `/tpr` (teleporte aleatório) com `/settpr`, `/tpoffline`, `/top`, `/bottom`, `/jump`, e atrasos e tempos de recarga de teleporte
- **Pedidos de teleporte:** `/tpa`, `/tpahere`, `/tpaccept`, `/tpdeny`, `/tpacancel`, `/tptoggle`, `/tpauto`, `/tpaall`
- **Mensagens:** `/r` para o `/msg` vanilla, `/mail` para jogadores offline, `/ignore`, `/msgtoggle`, `/helpop`, `/socialspy`
- **Chat:** um formato de chat com o prefixo, o nome e o mundo do jogador, menções com `@nome`, `/staffchat`, `/clearchat`, `/mutechat`, uma espera entre mensagens, e chat oculto para quem ignora o remetente com `/ignore`
- **Mensagens uniformes:** todas as mensagens têm a mesma aparência, com cores que você pode mudar, casas, warps, kits, nomes e comandos clicáveis, e anúncios periódicos
- **Dinheiro:** `/balance`, `/pay`, `/paytoggle`, `/baltop`, `/eco`, e um serviço de economia que outros plugins podem usar, como o Vault é usado no Paper
- **Venda:** `/sell`, `/worth`, `/setworth`, com preços na configuração
- **Moderação:** `/mute`, `/unmute`, `/tempban`, `/kickall`
- **Prisões:** `/setjail`, `/deljail`, `/jails`, `/jail`, `/unjail`, com tempos e comandos permitidos
- **Informações:** `/seen`, `/playtime`, `/whois`, `/near`, `/getpos`, `/compass`, `/depth`, `/ping`, `/rules`, `/motd`
- **Kits:** `/kit`, `/kits`, `/showkit`, `/createkit`, `/delkit`, com tempos de recarga, permissões por kit e um kit de primeira entrada. Kits criados no jogo mantêm encantamentos e nomes.
- **AFK:** `/afk [mensagem]`, AFK automático quando o jogador fica parado, expulsão opcional por AFK e uma marca `[AFK]` opcional na lista de jogadores
- **Administração:** `/heal`, `/feed`, `/broadcast`, `/broadcastworld`, `/god`, `/fly`, `/speed`, `/flyspeed`, `/walkspeed`, `/repair`, `/kitreset`, `/lightning`, `/suicide`
- **Importação:** `/calcentials import essentials` traz as warps do EssentialsX, e as casas e o saldo de cada jogador quando ele entrar de novo
- **Entrada e saída:** mensagens de entrada e saída personalizadas, boas-vindas na primeira entrada e a mensagem do dia
- **Idiomas:** inglês, chinês simplificado, japonês, espanhol e português do Brasil

Como no EssentialsX, a maioria dos comandos aceita o nome de outro jogador, com uma permissão `.others`, e funciona pelo console: `/fly Alex`, `/god Alex off`, `/speed 5 Alex`, `/spawn Alex`, `/home Alex:base`, `/kit starter Alex`.

O Calcentials não copia comandos que o Calcite ou o vanilla já têm. Use `/gmc`, `/gms`, `/gma` e `/gmsp` do Calcite, e `/msg`, `/tell`, `/w`, `/time`, `/weather`, `/tp`, `/give`, `/ban`, `/kick` e `/effect` do vanilla.

Todo nó de permissão tem a forma `calcentials.<comando>`.

## O que funciona hoje

O Calcentials usa a API de plugins do Calcite `calcite_v1` e é compilado para a branch main do Calcite de 2026-12-20. A versão nightly de 2026-12-18 executa comandos de console para plugins, informa qual item o jogador está segurando, altera a fome e envia aos plugins os teleportes e comandos do vanilla. Por isso, lá funcionam `/feed`, `/heal`, as expulsões, `/tempban`, `/sell hand`, `/back` depois de um `/tp` do vanilla e o silenciamento no `/msg`, junto com casas, warps, spawns, pedidos de teleporte, `/tpr` em terrenos já carregados na mesma região, prisões, kits, a economia e o formato de chat. A partir da versão nightly de 2026-12-20, o `/tempban` usa a própria lista de banimentos do Calcite, e a partir da seguinte, o `/tpr` carrega o destino sem mover o jogador. Em uma versão nightly anterior, a partir da de 2026-12-16, o resto funciona e os comandos que precisam de algo mais novo avisam. A [página de status](https://github.com/TrygveDev/calcentials/blob/main/docs/status.md) tem os detalhes.

## Por que é rápido

Um plugin do Calcite roda dentro do processo do servidor, no tick de cada região. O Calcentials segue as regras do Calcite para plugins rápidos:

- **Não guarda estado global.** Os dados ficam em registros mantidos pelo servidor. Registros que muitos jogadores alteram, como saldos e mensagens, só são gravados na fase global, então as regiões nunca disputam entre si.
- **Não trata eventos de movimento, dano ou morte.** Os caminhos de movimento, combate e morte de criaturas não têm código do plugin. O AFK automático verifica a lista de jogadores a cada 20 segundos.
- **Não faz chamadas entre regiões.** Um pedido de teleporte ou uma resposta é uma mensagem para a região do outro jogador.
- **Lê cada registro uma vez.** Um comando lê uma vez cada registro de que precisa e o grava no máximo uma vez.

## Instalação

1. Pare o servidor. Coloque `calcentials.calcite` na pasta `plugins/`. Não descompacte o arquivo.
2. Adicione `calcentials` a `trusted-plugins` em `calcite.properties`. Isso concede as capacidades `console` e `moderation`, de que precisam os efeitos do `/heal`, `/suicide`, `/lightning`, `/tempban`, `/kickall` e a expulsão por AFK. Versões nightly antigas do Calcite também exigem isso para carregar qualquer plugin pré-compilado.
3. Inicie o servidor. O Calcentials grava a configuração em `plugins/calcentials/config.toml`.

A [documentação](https://github.com/TrygveDev/calcentials#documentation) lista cada comando, permissão e opção de configuração, e explica como migrar do EssentialsX.

O Calcentials tem licença MIT e não é afiliado ao EssentialsX.
""",
}


def main() -> None:
    out = {"zh": ZH, "ja": JA, "es": ES, "pt": PT}
    for lang, t in out.items():
        assert len(t["summary"]) <= 256, (lang, len(t["summary"]))
        assert len(t["description"]) <= 20000, (lang, len(t["description"]))
    path = ROOT / "assets" / "translations.json"
    path.write_text(json.dumps(out, ensure_ascii=False, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(path.relative_to(ROOT))


if __name__ == "__main__":
    main()
