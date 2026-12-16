#!/bin/sh
# Fails when the legacy exe imports a function that is not on the reviewed Windows XP list.
# A single unknown import (for example a Vista-only one pulled in by a newer toolchain)
# keeps the program from starting on XP, so review any addition before extending the list.
set -eu
exe=${1:-build/OptimizingDuckLegacy.exe}
objdump=${OBJDUMP:-i686-w64-mingw32-objdump}
dir=$(dirname "$0")

"$objdump" -p "$exe" | awk '
    /DLL Name:/ { dll = toupper($3); next }
    /^$/ { dll = "" }
    # Binutils versions differ in their hint/ordinal columns; the name is always last.
    dll != "" && NF >= 3 && $1 ~ /^[0-9a-f]+$/ && $NF !~ /^[0-9a-f]+$/ { print dll ":" $NF }
' | sort -u > "$dir/build/imports.txt"

if unknown=$(comm -23 "$dir/build/imports.txt" "$dir/xp-imports.txt") && [ -n "$unknown" ]; then
    echo "Imports not on the Windows XP list:" >&2
    echo "$unknown" >&2
    exit 1
fi
echo "All $(wc -l < "$dir/build/imports.txt") imports are on the Windows XP list."
