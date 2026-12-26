# lock DIR: one program at a time past this line; a second one waits for the first to end.
# To be read with ". lock.sh". The lock goes when the script ends, and one whose owner died is taken over.
lock() {
    LOCK=$1
    while ! mkdir "$LOCK" 2>/dev/null; do
        owner=$(cat "$LOCK/pid" 2>/dev/null) || owner=
        if [ -n "$owner" ] && ! kill -0 "$owner" 2>/dev/null; then
            # taken by its name's change, so that only one of those who wait clears it away
            mv "$LOCK" "$LOCK.$$" 2>/dev/null && rm -rf "$LOCK.$$"
        else
            [ -n "$LOCK_SAID" ] || echo "waiting for another run (${owner:-just begun}) to end" >&2
            LOCK_SAID=1
            sleep 1
        fi
    done
    echo $$ > "$LOCK/pid"
    trap 'rm -rf "$LOCK"' EXIT
    trap 'exit 130' INT TERM HUP
}
