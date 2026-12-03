#!/bin/sh
# O'rnatuvchi: har bir qadamdan oldin nima qilishini aytadi va rozilik so'raydi.
set -eu
cd "$(dirname "$0")/.."
. linux/ui.sh
BIN=/usr/local/libexec/ibus-engine-uzbek-new
XML=/usr/share/ibus/component/uzbek-new.xml
SCHEMA=org.gnome.desktop.input-sources

banner "O'rnatish"

if [ "$(id -u)" = 0 ]; then
    fail "Skriptni sudo'siz ishga tushiring. Kerak joyda parol o'zi so'raladi."
    exit 1
fi
if [ ! -x build/ibus-engine-uzbek-new ]; then
    fail "Avval dasturni yig'ing: ./scripts/setup-deps.sh && ./scripts/build.sh"
    exit 1
fi
trap 'status=$?; [ $status = 0 ] || fail "O'\''rnatish tugallanmadi (kod $status)."' EXIT

step 1/3 "Dastur fayllarini nusxalash"
info "$BIN"
info "$XML"
info "Administrator paroli kerak bo'ladi."
if ! ask "Davom etamizmi?"; then
    warn "Hech narsa o'rnatilmadi."
    exit 0
fi
sudo install -D -m 755 build/ibus-engine-uzbek-new "$BIN"
sed "s|@BIN@|$BIN|" linux/uzbek-new.xml.in | sudo tee "$XML" >/dev/null
sudo chmod 644 "$XML"
ok "Fayllar nusxalandi"

step 2/3 "IBus'ni qayta ishga tushirish"
info "Yangi modul ko'rinishi uchun kerak."
if ! ask "Davom etamizmi?"; then
    warn "O'tkazib yuborildi: tizimga qayta kirganingizdan keyin ko'rinadi."
elif ibus restart; then
    ok "IBus qayta ishga tushdi"
else
    warn "Qayta ishga tushmadi. Tizimdan chiqib, qayta kiring."
fi

step 3/3 "Kiritish manbasini qo'shish"
added=no
if ! command -v gsettings >/dev/null || ! echo "${XDG_CURRENT_DESKTOP:-}" | grep -q GNOME; then
    warn "GNOME topilmadi. ibus-setup orqali 'O'zbek (yangi)' ni qo'lda qo'shing."
else
    info "Mavjud manbalaringiz o'zgarmaydi."
    if ask "'O'zbek (yangi)' qo'shilsinmi?"; then
        old=$(gsettings get $SCHEMA sources)
        layout=$(localectl status 2>/dev/null | sed -n 's/.*X11 Layout: *\([^,]*\).*/\1/p')
        new=$(python3 -I linux/sources.py add "$old" "${layout:-us}")
        gsettings set $SCHEMA sources "$new"
        ok "Qo'shildi"
        added=yes
    else
        warn "Qo'shilmadi. Sozlamalar → Klaviatura bo'limidan qo'shishingiz mumkin."
    fi
fi

printf '\n'
line "$GREEN"
printf '%s\n' "   $B${GREEN}O'rnatish tugadi$R"
if [ $added = yes ]; then
    printf '%s\n' "   $B Super + Space $R bilan 'O'zbek (yangi)' ni tanlang."
    printf '%s\n' "   Keyin ${B}sh$R yozib ${B}Tab$R bosing → ${B}${CYAN}ş$R"
    info "Ro'yxatda ko'rinmasa, tizimdan chiqib qayta kiring."
fi
line "$GREEN"
printf '\n'
