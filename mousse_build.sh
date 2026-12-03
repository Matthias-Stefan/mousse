#!/usr/bin/env bash
set -euo pipefail

project_folder="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
build_folder="$project_folder/build"
protocol_folder="$project_folder/src/mousse/platform/backends/linux/wayland/protocols"
protocol_object_folder="$build_folder/protocol_objects"
object_folder="$build_folder/objects"
failed_marker="$build_folder/compile_failed"
source_prefix="$project_folder/src/"
max_jobs="$(nproc)"

warning_flags=(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wundef -Werror)
compile_flags=(-std=c++23 -g -O0 "-fmacro-prefix-map=$project_folder/src/=")

# ASan is opt-in (mousse_build.sh asan), it replaces operator new and disables the memory tracker
sanitizer_flags=()
if [[ "${1:-}" == "asan" ]]; then
    sanitizer_flags=(-fsanitize=address,undefined)
fi

# Stop a still running instance, otherwise the output file may be locked
pkill -x mousse 2>/dev/null || true

# Start clean so no stale objects get linked
rm -rf "$protocol_object_folder" "$object_folder" "$failed_marker"
mkdir -p "$build_folder" "$protocol_object_folder" "$object_folder"

# Compile generated protocol code (plain C, not ours: no warning flags)
protocol_objects=()
for protocol_source in "$protocol_folder"/*-protocol.c; do
    protocol_object="$protocol_object_folder/$(basename "${protocol_source%.c}").o"
    clang -c -g -O0 -I"$protocol_folder" "$protocol_source" -o "$protocol_object"
    protocol_objects+=("$protocol_object")
done

read -ra package_cflags <<< "$(pkg-config --cflags wayland-client libdecor-0)"
read -ra package_libs <<< "$(pkg-config --libs wayland-client libdecor-0)"

# Collect all .cpp files below src/ except the Windows backend (null-separated, safe for spaces)
mapfile -d '' sources < <(find "$project_folder/src" -name '*.cpp' \
    -not -path '*/platform/backends/windows/*' -print0)

# Compile every source in its own process, at most max_jobs at a time
objects=()
for source in "${sources[@]}"; do
    relative_source="${source#"$source_prefix"}"
    object="$object_folder/${relative_source//\//__}.o"
    objects+=("$object")

    echo "Compiling $relative_source"
    (
        clang++ -c "${compile_flags[@]}" "${warning_flags[@]}" "${sanitizer_flags[@]}" \
            -I"$project_folder/src" \
            -isystem "$protocol_folder" \
            "${package_cflags[@]}" \
            "$source" -o "$object" || touch "$failed_marker"
    ) &

    while (( $(jobs -rp | wc -l) >= max_jobs )); do
        wait -n || true
    done
done
wait

if [[ -e "$failed_marker" ]]; then
    echo "Build failed."
    exit 1
fi

if ! clang++ "${sanitizer_flags[@]}" \
    "${objects[@]}" \
    "${protocol_objects[@]}" \
    "${package_libs[@]}" \
    -o "$build_folder/mousse"; then
    echo "Build failed."
    exit 1
fi

echo "Build succeeded."
