#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for size in 1 3 42 4096; do
    "${CC:-cc}" -Wall -Wextra -Werror -D BUFFER_SIZE="$size" -I. \
        get_next_line.c git_next_line_utiles.c tests/smoke.c -o "$tmp/smoke"
    "$tmp/smoke"
done
