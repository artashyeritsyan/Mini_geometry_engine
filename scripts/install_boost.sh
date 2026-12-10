#!/usr/bin/env bash
# Installs Boost.Beast into third_party/boost (run once). JSON comes from nlohmann-json3-dev.
# Builds Boost from the release, so the version does not depend on the system.
set -euo pipefail

VERSION=1.87.0
SHA256=7da75f171837577a52bbf217e17f8ea576c7c246e4594d617bfde7fafd408be5
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PREFIX="$ROOT/third_party/boost"
WORK="$ROOT/third_party/boost-build"
ARCHIVE="$WORK/boost-$VERSION-cmake.tar.xz"

mkdir -p "$WORK"
if [ ! -f "$ARCHIVE" ]; then
    curl -fL -o "$ARCHIVE" \
        "https://github.com/boostorg/boost/releases/download/boost-$VERSION/boost-$VERSION-cmake.tar.xz"
fi
echo "$SHA256  $ARCHIVE" | sha256sum -c -

tar -xf "$ARCHIVE" -C "$WORK"
cmake -S "$WORK/boost-$VERSION" -B "$WORK/build" \
    -DBOOST_INCLUDE_LIBRARIES="beast" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$PREFIX"
cmake --build "$WORK/build" -j"$(nproc)"
cmake --install "$WORK/build"

rm -rf "$WORK"
echo "Boost installed in $PREFIX"
