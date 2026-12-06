#!/bin/sh
set -eu

repo_dir=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
build_dir=${1:-"$repo_dir/build"}
build_type=${LSW2_BUILD_TYPE:-Release}

cmake -S "$repo_dir" -B "$build_dir" -DLSW2_BUILD_SDL=ON -DLSW2_MACOS_BUNDLE=ON \
    -DCMAKE_BUILD_TYPE="$build_type"
cmake --build "$build_dir" --config "$build_type" \
    --parallel "${CMAKE_BUILD_PARALLEL_LEVEL:-$(getconf _NPROCESSORS_ONLN)}"
cmake --install "$build_dir" --config "$build_type" --prefix /Applications
codesign --verify --deep --strict /Applications/lsw2-native.app
