#!/bin/sh
# O'rnatishni bekor qiladi.
set -eu
cd "$(dirname "$0")/.."
. linux/ui.sh
BIN=/usr/local/libexec/ibus-engine-uzbek-new
XML=/usr/share/ibus/component/uzbek-new.xml
SCHEMA=org.gnome.desktop.input-sources

banner "O'chirish"

if [ "$(id -u)" = 0 ]; then
    fail "Skriptni sudo'siz ishga tushiring."
    exit 1
fi

step 1/2 "Kiritish manbasini olib tashlash"
if ! command -v gsettings >/dev/null || ! echo "${XDG_CURRENT_DESKTOP:-}" | grep -q GNOME; then
    warn "GNOME topilmadi. Manbani qo'lda olib tashlang."
elif ask "'O'zbek (yangi)' ro'yxatdan olib tashlansinmi?"; then
    # Bu qadam xato bersa ham, fayllarni o'chirish davom etadi.
    if old=$(gsettings get $SCHEMA sources) &&
        new=$(python3 -I linux/sources.py remove "$old") &&
        gsettings set $SCHEMA sources "$new"; then
        ok "Olib tashlandi"
    else
        warn "O'zgartirib bo'lmadi: sozlamalardan qo'lda olib tashlang."
    fi
fi

step 2/2 "Dastur fayllarini o'chirish"
info "$BIN"
info "$XML"
if ask "O'chirilsinmi? (administrator paroli kerak)"; then
    sudo rm -f "$BIN" "$XML"
    ok "Fayllar o'chirildi"
    ibus restart || warn "Tizimdan chiqib, qayta kiring."
else
    warn "Fayllar qoldirildi."
fi
printf '\n'
