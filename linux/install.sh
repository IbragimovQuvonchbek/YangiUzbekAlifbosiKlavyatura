#!/bin/sh
# O'rnatuvchi: har bir qadamdan oldin nima qilishini aytadi va rozilik so'raydi.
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
    echo "Skriptni sudo'siz ishga tushiring. Kerak joyda parol o'zi so'raladi."
    exit 1
fi
if [ ! -x build/ibus-engine-uzbek-new ]; then
    echo "Avval dasturni yig'ing: ./scripts/setup-deps.sh && ./scripts/build.sh"
    exit 1
fi

if ask "1/3. Dastur $BIN ga, tavsifi $XML ga nusxalanadi (administrator paroli kerak). Davom etamizmi?"; then
    sudo install -D -m 755 build/ibus-engine-uzbek-new "$BIN"
    sed "s|@BIN@|$BIN|" linux/uzbek-new.xml.in | sudo tee "$XML" >/dev/null
    sudo chmod 644 "$XML"
else
    echo "Hech narsa o'rnatilmadi."
    exit 0
fi

if ask "2/3. IBus qayta ishga tushiriladi, yangi modul ko'rinishi uchun. Davom etamizmi?"; then
    ibus restart || echo "Qayta ishga tushmadi. Tizimdan chiqib, qayta kiring."
fi

if ! command -v gsettings >/dev/null || ! echo "${XDG_CURRENT_DESKTOP:-}" | grep -q GNOME; then
    echo "3/3. GNOME topilmadi. IBus sozlamalaridan (ibus-setup) 'O'zbek (yangi)' ni qo'lda qo'shing."
elif ask "3/3. Kiritish manbalaringizga 'O'zbek (yangi)' qo'shiladi, mavjudlari qoladi. Davom etamizmi?"; then
    old=$(gsettings get $SCHEMA sources)
    layout=$(localectl status 2>/dev/null | sed -n 's/.*X11 Layout: *\([^,]*\).*/\1/p')
    new=$(python3 -I linux/sources.py add "$old" "${layout:-us}")
    gsettings set $SCHEMA sources "$new"
    echo "Tayyor. Super+Space bilan 'O'zbek (yangi)' ni tanlang."
    echo "Ro'yxatda ko'rinmasa, tizimdan chiqib qayta kiring."
fi
