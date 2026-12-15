# Economy service

Calcentials shares its economy with other plugins as the service `calcentials.economy`. Shops, jobs, vote rewards and other plugins can read and change balances through it, the way Paper plugins use Vault with EssentialsX. This page is for plugin authors.

> [!NOTE]
> Calcite shares services between plugins since [ellipog/calcite#263](https://github.com/ellipog/calcite/pull/263). On an older Calcite, Calcentials logs `Other plugins can't use the economy: this Calcite can't share services between plugins yet.` when it loads, and everything else works as usual.

## Setting up

Your plugin needs the `messaging` capability to call a service. List Calcentials as a dependency too, so Calcite loads it first. Use `[dependencies]` instead if your plugin can't run without it.

```toml
capabilities = ["messaging"]

[soft-dependencies]
calcentials = ">=0.1"
```

Calcentials needs `messaging` as well. If the server doesn't grant it, Calcentials logs that other plugins can't use the economy and loads without the service.

## Calling it

Find the service with `service_lookup`, by Calcentials's plugin ID, the service's name and a version requirement. Then call function `0` with an NBT compound, written as the Calcite API passes NBT. The answer is an NBT compound too. The service has no other functions: a call to any other index fails with `STATUS_NOT_FOUND`.

This example, in Calx, charges a player for a purchase:

```calx
import calcite.{AbiError, GlobalCtx}
import calcite.kit.{compound, field, from_bytes, str_field, to_bytes}
import std.nbt.{Tag}

/// Asks Calcentials's economy one thing, and gives back the answer's fields.
pub fn economy(ctx: GlobalCtx, request: LinkedMap<String, Tag>) -> LinkedMap<String, Tag> ! AbiError {
    let service = try ctx.service_lookup(String("calcentials"), String("calcentials.economy"), String("^1.0"))
    let bytes = try ctx.service_call(service, 0, to_bytes(Tag.Compound(request.copy())))
    return match compound(try from_bytes(bytes)) {
        ok(m) => m,
        err(_) => LinkedMap<String, Tag>(),
    }
}

/// Takes `cents` from the player with `uuid` for a purchase. Gives back why it didn't work, or
/// `none` if it did.
pub fn charge(ctx: GlobalCtx, uuid: String, cents: i64) -> String? ! AbiError {
    var request = LinkedMap<String, Tag>()
    request.insert(String("op"), Tag.String(String("withdraw")))
    request.insert(String("player"), Tag.String(uuid.copy()))
    request.insert(String("amount"), Tag.Long(cents))
    let answer = try economy(ctx, request)
    let worked = match field<i64>(answer, ["ok"]) {
        ok(v) => v ?? 0,
        err(_) => 0,
    }
    if worked == 1 {
        return none
    }
    return match str_field(answer, ["error"]) {
        ok(v) => some(v ?? String("unknown")),
        err(_) => some(String("unknown")),
    }
}
```

`service_lookup` and `service_call` fail with a status, not an answer, when the call can't be made at all: `STATUS_NOT_FOUND` when Calcentials isn't installed or its version doesn't meet yours, `STATUS_UNSUPPORTED` when Calcite can't share services, and `STATUS_MISSING_CAPABILITY` when your plugin doesn't have `messaging`.

## What you can ask

Every request has `op`, the operation. The other fields depend on it:

| `op` | Fields | Answer | Where |
| --- | --- | --- | --- |
| `balance` | `player` | `balance` | Anywhere |
| `has` | `player`, `amount` | `balance`, and `has`: `1` if the balance is at least `amount`, else `0` | Anywhere |
| `deposit` | `player`, `amount` | `balance` after the deposit | Global phase |
| `withdraw` | `player`, `amount` | `balance` after the withdrawal | Global phase |
| `transfer` | `player`, `to`, `amount` | `balance` of `player` after the transfer | Global phase |
| `format` | `amount` | `text`, the amount as players see it, such as `$12.50`, and `symbol`, the server's `currency_symbol` | Anywhere |

- **`player` and `to`** are UUIDs as text with dashes, such as `069a79f4-44e9-4726-a5be-fca90e38aaf5`. A player Calcentials hasn't seen yet has `starting_balance`, as with `/eco`.
- **`amount`** is a whole number of cents: `1250` is 12.50. It can be from 0 up to `100000000000000`, a trillion of the currency, which is also the most a balance can hold.
- **`balance`** is in cents too. Use `format` to show an amount to players the way Calcentials does.

Every answer has `ok`, `1` or `0`. When it's `0`, `error` says why:

| `error` | Why |
| --- | --- |
| `bad_input` | The request isn't an NBT compound. |
| `unknown_op` | `op` is missing or isn't one of the above. |
| `bad_player` | `player` or `to` is missing or isn't a UUID. |
| `bad_amount` | `amount` is missing, negative or over the most a balance can hold. |
| `global_only` | A deposit, withdrawal or transfer came from region code. |
| `insufficient_funds` | The player has less than `amount`. Nothing changed. |
| `too_much` | The deposit or transfer would put a balance over the most it can hold. Nothing changed. |

## Changes happen in the global phase

Reads work from region and global code. Deposits, withdrawals and transfers only work when your plugin calls from its global phase, such as from a console command, a timer or a message to your global instance. Calcentials writes balances only in the global phase, which runs one thing at a time, so two regions never change the same balance at once and lose money. From region code, send a message to your global instance and call the service there. A call from region code answers `global_only` and changes nothing.

A change is saved at once, and `/balance`, `/baltop` and `/pay` see it. Calcentials doesn't tell the player about it, so tell them yourself. A transfer to the same player changes nothing and answers `ok`.

## Versions

The service is version `1.0.0`. New operations or fields will raise the minor version. A change that breaks callers would raise the major version, so ask for `^1.0`.

## Coming from Vault

| Vault | `calcentials.economy` |
| --- | --- |
| `getBalance(player)` | `balance` |
| `has(player, amount)` | `has` |
| `depositPlayer(player, amount)` | `deposit` |
| `withdrawPlayer(player, amount)` | `withdraw` |
| `format(amount)` | `format` |

Vault passes amounts as decimals. Here they are whole cents, so `12.5` is `1250`. A transfer between two players is one `transfer`, so the money is never taken without being given.
