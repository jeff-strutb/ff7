# The game's data for an app: what package_app.sh, package_ios.sh and package_android.sh do alike. To be
# read with ". native/platform/host/appdata.sh" in the source tree's folder. They have die(), $CALLED (the
# folder they were called in), and
#   DATA   the game's data folder, from the player's install or disc (battle, field, ...)
#   MADE   what native/tools made from the player's discs: psx/ (psxsound.py, psxmovies.py), ja/ (japanese.py,
#          japanese_fields.py), and field/ and wm/, the uncensored script (uncensor.py), which take the originals'
#          places
full() { case $1 in /*) echo "$1" ;; *) echo "$CALLED/$1" ;; esac; }

# are they whole?
data_check() {
    [ -n "$DATA" ] || die "say where your game's data folder is: --data DIR"
    DATA=$(full "$DATA")
    # an install's or a disc's own folder will do: the data is in it
    if [ ! -d "$DATA/field" ] && [ -d "$DATA/data/field" ]; then DATA=$DATA/data; fi
    for f in battle/battle.lgp field/flevel.lgp field/char.lgp kernel/KERNEL.BIN menu/menu_us.lgp wm/world_us.lgp; do
        [ -n "$(find "$DATA/" -maxdepth 2 -ipath "*/$f" 2>/dev/null | head -1)" ] || die "$DATA has no $f"
    done
    [ -d "$MADE/psx/movies" ] || die "no films at $MADE/psx/movies (native/tools/psxmovies.py)"
    [ -f "$MADE/psx/INSTR.ALL" ] || die "no music and sound in $MADE/psx (native/tools/psxsound.py)"
    [ -f "$MADE/field/flevel.lgp" ] && [ -f "$MADE/wm/world_us.lgp" ] ||
        die "no uncensored script in $MADE (native/tools/uncensor.py)"
}

# -c: on one APFS disk the copy takes no room until one of the two changes
data_copy() { cp -Rc "$1/." "$2/" 2>/dev/null || cp -R "$1/." "$2/"; }

# data_put DIR: all of it as the folder DIR, the PlayStation's under DIR/psx
data_put() {
    mkdir -p "$1"
    data_copy "$DATA" "$1"
    chmod -R u+w "$1"                    # (a disc's files are read-only)
    # the PC's films, songs and effects: the PlayStation's take their place, and nothing reads these
    find "$1" -mindepth 1 -maxdepth 1 -type d \( -iname movies -o -iname midi -o -iname music -o -iname sound \) \
        -exec rm -rf {} +
    mkdir -p "$1/psx"
    data_copy "$MADE/psx" "$1/psx"
    if [ -d "$MADE/ja" ]; then           # the Japanese texts, when there was a Japanese disc
        mkdir -p "$1/ja"
        data_copy "$MADE/ja" "$1/ja"
    fi
    for f in field/flevel.lgp wm/world_us.lgp; do
        old=$(find "$1/" -maxdepth 2 -ipath "*/$f" | head -1)
        cp "$MADE/$f" "$old"
    done
    find "$1" -name .DS_Store -delete
}

# the icon in the player's ff7.exe, as pictures in build/native/icon
icon_make() {
    [ -f build/native/icon/game.ico ] && [ -f build/native/icon/phone.png ] || [ ! -f orig/ff7.exe ] ||
        python3 native/platform/host/icon.py orig/ff7.exe build/native/icon
}
