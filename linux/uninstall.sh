#!/bin/sh
# O'rnatishni bekor qiladi.
set -eu
cd "$(dirname "$0")/.."
BIN=/usr/local/libexec/ibus-engine-uzbek-new
XML=/usr/share/ibus/component/uzbek-new.xml
SCHEMA=org.gnome.desktop.input-sources

ask() {
    printf '\n%s [ha/yo'\''q] ' "$1"
    read -r answer || answer=
    [ "$answer" = ha ]
}

if [ "$(id -u)" = 0 ]; then
    echo "Skriptni sudo'siz ishga tushiring."
    exit 1
fi

if command -v gsettings >/dev/null && echo "${XDG_CURRENT_DESKTOP:-}" | grep -q GNOME &&
    ask "'O'zbek (yangi)' kiritish manbalaridan olib tashlansinmi?"; then
    # Bu qadam xato bersa ham, fayllarni o'chirish davom etadi.
    { old=$(gsettings get $SCHEMA sources) &&
        new=$(python3 -I linux/sources.py remove "$old") &&
        gsettings set $SCHEMA sources "$new"; } ||
        echo "Ro'yxatni o'zgartirib bo'lmadi: sozlamalardan qo'lda olib tashlang."
fi

if ask "$BIN va $XML o'chirilsinmi (administrator paroli kerak)?"; then
    sudo rm -f "$BIN" "$XML"
    ibus restart || echo "Tizimdan chiqib, qayta kiring."
fi
