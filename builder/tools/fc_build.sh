#!/bin/sh
# fc_build.sh OUT [compiler flags]: the converter alone (fc_main), for compare.sh
set -e
cd "$(dirname "$0")/../src"
O=$1; shift
python3 ../tools/tables.py "$O.tables.c"
${CC:-cc} -std=gnu11 -O2 -Wall -Wextra -Wshadow -Wno-missing-field-initializers "$@" -Icore -Iconvert ../tools/fc_main.c convert/*.c \
    "$O.tables.c" core/util.c core/md5.c -o "$O"
