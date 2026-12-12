#!/bin/sh
# Refreshes vendor/calcite-sdk from Calcite's plugins/sdk at a commit, then applies the patches in
# vendor/patches that haven't landed upstream yet.
#
#   sh scripts/update-sdk.sh            # the commit in vendor/calcite-sdk.rev
#   sh scripts/update-sdk.sh <commit>   # another commit, which becomes the new pin
#
# Needs git. Delete a patch from vendor/patches once Calcite has merged it.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
rev=${1:-$(cat "$root/vendor/calcite-sdk.rev")}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

git -C "$work" init -q
git -C "$work" remote add origin https://github.com/ellipog/calcite.git
git -C "$work" sparse-checkout set plugins/sdk
git -C "$work" fetch -q --depth 1 --filter=blob:none origin "$rev"
git -C "$work" checkout -q FETCH_HEAD
git -C "$work" show FETCH_HEAD:LICENSE > "$work/LICENSE"

for p in "$root"/vendor/patches/*.patch; do
    [ -e "$p" ] || continue
    echo "applying $(basename "$p")"
    git -C "$work" apply "$p"
done

rm -rf "$root/vendor/calcite-sdk"
cp -R "$work/plugins/sdk" "$root/vendor/calcite-sdk"
cp "$work/LICENSE" "$root/vendor/calcite-sdk/LICENSE"
git -C "$work" rev-parse FETCH_HEAD > "$root/vendor/calcite-sdk.rev"
echo "vendor/calcite-sdk is now at $(cat "$root/vendor/calcite-sdk.rev")"
