# GNOME kiritish manbalari bilan ishlash. ui.sh dan keyin ulanadi.
SCHEMA=org.gnome.desktop.input-sources

is_gnome() {
    command -v gsettings >/dev/null && echo "${XDG_CURRENT_DESKTOP:-}" | grep -q GNOME
}

# $1: add yoki remove, $2: sources.py yo'li
change_sources() {
    layout=$(localectl status 2>/dev/null | sed -n 's/.*X11 Layout: *\([^,]*\).*/\1/p') || layout=
    old=$(gsettings get $SCHEMA sources) || return 1
    if [ "$1" = add ]; then
        new=$(python3 -I "$2" add "$old" "${layout:-us}") || return 1
    else
        new=$(python3 -I "$2" remove "$old") || return 1
    fi
    gsettings set $SCHEMA sources "$new"
}
