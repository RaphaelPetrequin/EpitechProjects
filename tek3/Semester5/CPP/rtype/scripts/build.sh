#!/usr/bin/env bash

set -euo pipefail

usage() {
    cat <<'EOF'
Usage: build.sh [options]

Options:
  --debug, --release, --type <Debug|Release>   Select build configuration (default: Debug)
  --engine                                     Build engine libraries only
  --renderer                                   Build renderer library only
  --network                                    Build networking library only
  --game                                       Build game shared libraries only
  --client                                     Build client executable (and dependencies)
  --server                                     Build server executable (and dependencies)
  --all                                        Build every module (default behaviour)
  -h, --help                                   Show this help message

Examples:
  ./scripts/build.sh --release                 Build everything in Release mode (default)
  ./scripts/build.sh --engine                  Configure CMake to build only the engine (and required deps)
  ./scripts/build.sh --client --debug          Build the client (Debug)
EOF
}

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "${ROOT_DIR}"

BUILD_TYPE="Release"
declare -a REQUESTED_MODULES=()
ALL_MODULES=(engine renderer network game client server)

while [[ $# -gt 0 ]]; do
    case "$1" in
        --help|-h)
            usage
            exit 0
            ;;
        --type)
            if [[ $# -lt 2 ]]; then
                echo "Error: --type expects an argument" >&2
                exit 1
            fi
            BUILD_TYPE="$2"
            shift 2
            ;;
        --debug)
            BUILD_TYPE="Debug"
            shift
            ;;
        --release)
            BUILD_TYPE="Release"
            shift
            ;;
        --engine|--renderer|--network|--game|--client|--server)
            REQUESTED_MODULES+=("${1#--}")
            shift
            ;;
        --all)
            REQUESTED_MODULES=("${ALL_MODULES[@]}")
            shift
            ;;
        Debug|Release)
            BUILD_TYPE="$1"
            shift
            ;;
        *)
            echo "Unknown argument: $1" >&2
            usage
            exit 1
            ;;
    esac
done

if ((${#REQUESTED_MODULES[@]})); then
    uniq_modules=()
    for module in "${REQUESTED_MODULES[@]}"; do
        already_present=0
        for existing in "${uniq_modules[@]}"; do
            if [[ "$existing" == "$module" ]]; then
                already_present=1
                break
            fi
        done
        if [[ $already_present -eq 0 ]]; then
            uniq_modules+=("$module")
        fi
    done
    REQUESTED_MODULES=("${uniq_modules[@]}")
fi

module_requested() {
    local target="$1"
    for existing in "${REQUESTED_MODULES[@]}"; do
        if [[ "$existing" == "$target" ]]; then
            return 0
        fi
    done
    return 1
}

declare -a CMAKE_FLAGS=(
    "-DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake"
    "-DCMAKE_BUILD_TYPE=${BUILD_TYPE}"
)

if ((${#REQUESTED_MODULES[@]})); then
    for module in "${ALL_MODULES[@]}"; do
        opt_name="RTYPE_BUILD_$(echo "${module}" | tr '[:lower:]' '[:upper:]')"
        if module_requested "$module"; then
            CMAKE_FLAGS+=("-D${opt_name}=ON")
        else
            CMAKE_FLAGS+=("-D${opt_name}=OFF")
        fi
    done
fi

echo ">>> Configuring (${BUILD_TYPE})"
rm -rf build
cmake -S . -B build "${CMAKE_FLAGS[@]}"

echo ">>> Building"
cmake --build build -j16

copy_if_exists() {
    local src="$1"
    local dst="$2"
    if [[ -f "$src" ]]; then
        cp "$src" "$dst"
        echo "Copied $(basename "$src") -> $dst"
    fi
}

copy_if_exists "build/client/r-type_client" "r-type_client"
copy_if_exists "build/server/r-type_server" "r-type_server"

if [[ "$OSTYPE" == "darwin"* ]]; then
    copy_if_exists "build/libr-type_game.dylib" "libr-type_game.dylib"
    copy_if_exists "build/libr-type_game_server.dylib" "libr-type_game_server.dylib"
    copy_if_exists "build/libr-type_renderer.dylib" "libr-type_renderer.dylib"
else
    copy_if_exists "build/R-TypeGame/libr-type_game.so" "libr-type_game.so"
    copy_if_exists "build/R-TypeGame/libr-type_game_server.so" "libr-type_game_server.so"
    copy_if_exists "build/renderer/libr-type_renderer.so" "libr-type_renderer.so"
    copy_if_exists "build/engine/libr-type_engine.so" "libr-type_engine.so"
    copy_if_exists "build/engine/libr-type_engine_server.so" "libr-type_engine_server.so"
fi
