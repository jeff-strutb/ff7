#!/bin/sh
# compare.sh MADE REF PC: whether the converter's output (MADE, by fc_main) is what native/tools makes from the same
# discs (REF, with psx, ja, field and wm) and the PC disc's own data folder (PC)
set -e
[ $# = 3 ] || { sed -n "2,3s/^# //p" "$0" >&2; exit 2; }
BAD=0 N=0
one() { N=$((N + 1)); cmp -s "$1" "$2" || { echo "differs: $1"; BAD=1; }; }
LIST=$(mktemp); trap 'rm -f "$LIST"' EXIT
(cd "$2" && find . -type f ! -name .DS_Store) > "$LIST"
while read -r f; do one "$1/$f" "$2/$f"; done < "$LIST"
(cd "$3" && find . -type f | grep -viE '^\./(movies|midi|music|sound)/|/(flevel|world_us)\.lgp$') > "$LIST"
while read -r f; do one "$1/$(echo "$f" | tr A-Z a-z)" "$3/$f"; done < "$LIST"
one "$1/program.bin" "$(dirname "$0")/../../gen/data.bin"
HAVE=$(find "$1" -type f | wc -l)
[ $HAVE -eq $N ] || { echo "$HAVE files made, $N expected"; BAD=1; }
[ $BAD = 0 ] && echo "$N files, all the same"
