#!/bin/sh
# Builds Calcentials for this system and packs it into dist/calcentials.calcite.
#
#   sh scripts/package.sh                 # build for this system, then pack out/native
#   sh scripts/package.sh --build-only    # only build (CI builds on each system...)
#   sh scripts/package.sh --pack-only     # ...then packs every system's build into one bundle
#
# Each build lands in out/native/<os>-<arch>.<ext>, the name Calcite looks for in a bundle.
set -eu
root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"

if [ "${1:-}" != "--pack-only" ]; then
    case "$(uname -s)" in
        Linux) os=linux ext=so ;;
        Darwin) os=macos ext=dylib ;;
        MINGW* | MSYS* | CYGWIN*) os=windows ext=dll ;;
        *) echo "package.sh: unsupported system $(uname -s)" >&2; exit 1 ;;
    esac
    case "$(uname -m)" in
        x86_64 | amd64) arch=x64 ;;
        aarch64 | arm64) arch=arm64 ;;
        *) echo "package.sh: unsupported CPU $(uname -m)" >&2; exit 1 ;;
    esac
    # Git Bash runs translated on Windows for Arm64: its CPU is x86_64, and only its system says ARM64.
    case "$(uname -s)" in *-ARM64*) arch=arm64 ;; esac
    # Calx counts on AVX2 unless told otherwise. x86-64-v2 is what Calcite's Legacy builds need, so
    # the plugin runs on every processor Calcite does.
    cpu=""
    if [ "$arch" = x64 ]; then cpu="--cpu x86-64-v2"; fi
    mkdir -p out/native
    calx build --plugin --release $cpu calcentials.calx -o "out/native/$os-$arch.$ext"
    echo "built out/native/$os-$arch.$ext"
    if [ "${1:-}" = "--build-only" ]; then
        exit 0
    fi
fi

rm -rf out/package dist
stage=out/package/calcentials
mkdir -p "$stage/native" "$stage/assets" dist
cp plugin.toml "$stage/"
# The plugin directory's description and translations, which plugin.toml names.
cp assets/description.md assets/translations.json "$stage/assets/"
cp out/native/* "$stage/native/"
# Windows builds leave an import library beside the DLL; a bundle holds only the libraries.
rm -f "$stage"/native/*.lib "$stage"/native/*.exp "$stage"/native/*.pdb "$stage"/native/*.h
# Calcite packs the bundle where it's installed, or where CALCITE names it: the plugin directory
# takes only archives `calcite --pack-plugin` wrote. Otherwise zip, or Python's zipfile (Git Bash on
# Windows has no zip), which a server loads all the same.
calcite=${CALCITE:-$(command -v calcite || true)}
if [ -n "$calcite" ]; then
    (cd out/package && "$calcite" --pack-plugin calcentials)
    mv out/package/calcentials.calcite dist/
elif command -v zip > /dev/null; then
    (cd "$stage" && zip -q -r "$root/dist/calcentials.calcite" plugin.toml assets native)
else
    py=""
    for c in python3 python; do
        if "$c" -c "" > /dev/null 2>&1; then py=$c; break; fi
    done
    [ -n "$py" ] || { echo "package.sh: needs Calcite, zip or Python" >&2; exit 1; }
    (cd "$stage" && "$py" -c 'import sys, zipfile, os
with zipfile.ZipFile(sys.argv[1], "w", zipfile.ZIP_DEFLATED) as z:
    z.write("plugin.toml")
    for d in ("assets", "native"):
        for f in sorted(os.listdir(d)):
            z.write(d + "/" + f)' "$root/dist/calcentials.calcite")
fi
if command -v unzip > /dev/null; then
    unzip -Z1 dist/calcentials.calcite
fi
echo "dist/calcentials.calcite is ready"
