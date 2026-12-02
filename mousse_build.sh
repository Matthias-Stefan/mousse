#!/usr/bin/env bash
set -euo pipefail

project_folder="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build_folder="$project_folder/build"
protocol_folder="$project_folder/src/mousse/platform/linux/wayland/protocols"
protocol_object_folder="$build_folder/protocol_objects"

warning_flags=(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wundef -Werror)
compile_flags=(-std=c++23 -g -O0 "-fmacro-prefix-map=$project_folder/src/=")

# ASan is opt-in (mousse_build.sh asan), it replaces operator new and disables the memory tracker
sanitizer_flags=()
if [[ "${1:-}" == "asan" ]]; then
    sanitizer_flags=(-fsanitize=address,undefined)
fi

# Stop a still running instance, otherwise the output file may be locked
pkill -x mousse 2>/dev/null || true

# Start clean so no stale protocol objects get linked
rm -rf "$protocol_object_folder"
mkdir -p "$build_folder" "$protocol_object_folder"

# Compile generated protocol code (plain C, not ours: no warning flags)
protocol_objects=()
for protocol_source in "$protocol_folder"/*-protocol.c; do
    protocol_object="$protocol_object_folder/$(basename "${protocol_source%.c}").o"
    clang -c -g -O0 -I"$protocol_folder" "$protocol_source" -o "$protocol_object"
    protocol_objects+=("$protocol_object")
done

# Collect all .cpp files below src/ except the Windows backend (null-separated, safe for spaces)
mapfile -d '' sources < <(find "$project_folder/src" -name '*.cpp' \
    -not -path '*/platform/backends/windows/*' -print0)

# shellcheck disable=SC2046
if ! clang++ "${compile_flags[@]}" "${warning_flags[@]}" "${sanitizer_flags[@]}" \
    -I"$project_folder/src" \
    -isystem "$protocol_folder" \
    $(pkg-config --cflags wayland-client libdecor-0) \
    "${sources[@]}" \
    "${protocol_objects[@]}" \
    $(pkg-config --libs wayland-client libdecor-0) \
    -o "$build_folder/mousse"; then
    echo "Build failed."
    exit 1
fi

echo "Build succeeded."
