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
    mkdir -p out/native
    calx build --plugin --release calcentials.calx -o "out/native/$os-$arch.$ext"
    echo "built out/native/$os-$arch.$ext"
    if [ "${1:-}" = "--build-only" ]; then
        exit 0
    fi
fi

rm -rf out/package dist
mkdir -p out/package/native dist
cp plugin.toml out/package/
cp out/native/* out/package/native/
# Windows builds leave an import library beside the DLL; a bundle holds only the libraries.
rm -f out/package/native/*.lib out/package/native/*.exp out/package/native/*.pdb out/package/native/*.h
# zip where it's installed, else Python's zipfile (Git Bash on Windows has no zip).
if command -v zip > /dev/null; then
    (cd out/package && zip -q -r "$root/dist/calcentials.calcite" plugin.toml native)
else
    py=""
    for c in python3 python; do
        if "$c" -c "" > /dev/null 2>&1; then py=$c; break; fi
    done
    [ -n "$py" ] || { echo "package.sh: needs zip or Python" >&2; exit 1; }
    (cd out/package && "$py" -c 'import sys, zipfile, os
with zipfile.ZipFile(sys.argv[1], "w", zipfile.ZIP_DEFLATED) as z:
    z.write("plugin.toml")
    for f in sorted(os.listdir("native")):
        z.write("native/" + f)' "$root/dist/calcentials.calcite")
fi
if command -v unzip > /dev/null; then
    unzip -Z1 dist/calcentials.calcite
fi
echo "dist/calcentials.calcite is ready"
