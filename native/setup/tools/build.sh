#!/bin/sh
# build.sh OUT [compiler flags]: the converter alone (fc_main), for compare.sh and release/build.sh
set -e
S=$(cd "$(dirname "$0")/.." && pwd)
O=$1; shift
python3 "$S/tools/tables.py" "$O.tables.c"
${CC:-cc} -std=gnu11 -O2 -Wall -Wextra -Wshadow -Wno-missing-field-initializers "$@" -I"$S" -I"$S/convert" "$S/tools/fc_main.c" \
    "$S"/convert/*.c "$O.tables.c" "$S/files.c" "$S/md5.c" -o "$O"
