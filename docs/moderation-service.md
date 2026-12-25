# Moderation service

Calcentials tells other plugins whether a player is jailed, through the service `calcentials.moderation`. Jailed players can't use most commands, but a plugin can also act on a click, such as a trade or a chest shop. With this service it can refuse them there too. This page is for plugin authors.

## Setting up

It works like the [economy service](economy-service.md#setting-up). Your plugin needs the `messaging` capability, and should list Calcentials in `[soft-dependencies]` or `[dependencies]`.

## Calling it

Find the service with `service_lookup`, by Calcentials's plugin ID, the service's name and a version requirement. Then call function `0` with an NBT compound. The answer is an NBT compound too. A call to any other function fails with `STATUS_NOT_FOUND`.

```calx
import calcite.{RegionCtx}
import calcite.kit.{call_service, lookup_service}
import std.nbt.{Tag}

/// Whether the player with `uuid` is jailed. False if Calcentials isn't there to ask.
pub fn jailed(ctx: RegionCtx, uuid: String) -> bool {
    let ok(service) = lookup_service(ctx, String("calcentials"), "calcentials.moderation", "^1.0") else return false
    var request = LinkedMap<String, Tag>()
    request.insert("op", Tag.String("jailed"))
    request.insert("player", Tag.String(uuid.copy()))
    let ok(Tag.Compound(answer)) = call_service(ctx, service, 0, Tag.Compound(request)) else return false
    let Tag.Byte(n) = answer.find("jailed") else return false
    return n == 1
}
```

`service_lookup` fails with `STATUS_NOT_FOUND` when Calcentials isn't installed, or is older than this service.

## What you can ask

| `op` | Fields | Answer | Where |
| --- | --- | --- | --- |
| `jailed` | `player` | `jailed`: `1` if the player is in jail, else `0`. When it's `1`, also `until` | Anywhere |

- **`player`** is a UUID as text with dashes, such as `069a79f4-44e9-4726-a5be-fca90e38aaf5`. The player can be offline.
- **`until`** is when their time is up, in milliseconds since 1970, or `0` if they stay until `/unjail`. The timer lets players out every 20 seconds, so `jailed` can be `1` for a moment after `until`.

Every answer has `ok`, `1` or `0`. When it's `0`, `error` says why:

| `error` | Why |
| --- | --- |
| `bad_input` | The request isn't an NBT compound. |
| `unknown_op` | `op` is missing or isn't `jailed`. |
| `bad_player` | `player` is missing or isn't a UUID. |

The service only reads. Use `/jail` and `/unjail` to change who is jailed.

## Versions

The service is version `1.0.0`. New operations or fields will raise the minor version. A change that breaks callers would raise the major version, so ask for `^1.0`.
