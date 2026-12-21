#!/bin/sh
# Smoke test: builds calcentials.calx with a mock Calcite host (host.c), drives its commands and events,
# and compares what the host saw with test/expected.txt.
#
#   sh test/run.sh            # run and compare
#   BENCH=1 sh test/run.sh    # time teleport commands in a release build
#   BENCH=scale sh test/run.sh    # time joins, chat, commands and the timer on servers of different sizes
#   UPDATE=1 sh test/run.sh   # run and write test/expected.txt (check the diff before committing)
#
# CALCITE_SDK points at another SDK checkout, such as a Calcite clone's plugins/sdk.
set -e
here=$(cd "$(dirname "$0")" && pwd)
sdk=$(cd "${CALCITE_SDK:-$here/../vendor/calcite-sdk}" && (pwd -W 2>/dev/null || pwd))
build="$here/build"
rm -rf "$build"
mkdir -p "$build"
cp "$here/host.c" "$build/host.c"
cat "$here/../calcentials.calx" > "$build/calcentials.calx"
if [ -n "${BENCH:-}" ]; then
    sed 's/^fn main()/pub fn smoke()/' "$here/runner_main.calx" >> "$build/calcentials.calx"
    if [ "$BENCH" = scale ]; then
        cat "$here/scale.calx" >> "$build/calcentials.calx"
    else
        cat "$here/bench.calx" >> "$build/calcentials.calx"
    fi
else
    cat "$here/runner_main.calx" >> "$build/calcentials.calx"
fi
cat > "$build/calx.toml" <<TOML
[package]
name = "runner"
version = "0.1.0"
allow_unsafe_modules = ["calcite.abi"]

[dependencies]
calcite = { path = '$sdk' }

[c]
sources = ["host.c"]
include = ['$sdk/include']
TOML
if [ -n "${BENCH:-}" ]; then
    cd "$build"
    exec calx run --release calcentials.calx
fi
if ! (cd "$build" && calx run calcentials.calx) > "$build/raw.txt"; then
    cat "$build/raw.txt"
    echo "smoke test failed: the runner didn't build, or it crashed" >&2
    exit 1
fi
tr -d '\r' < "$build/raw.txt" > "$build/output.txt"

if [ -n "${UPDATE:-}" ]; then
    cp "$build/output.txt" "$here/expected.txt"
    echo "wrote test/expected.txt"
    exit 0
fi
if diff -u "$here/expected.txt" "$build/output.txt"; then
    echo "smoke test passed"
else
    echo "smoke test failed: the output above differs from test/expected.txt" >&2
    echo "if the change is intended, run UPDATE=1 sh test/run.sh and commit test/expected.txt" >&2
    exit 1
fi
