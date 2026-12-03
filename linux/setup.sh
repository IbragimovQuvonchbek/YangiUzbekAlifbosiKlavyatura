#!/bin/sh
# uzbek-new-setup: paket o'rnatilgach, joriy foydalanuvchi uchun klaviaturani yoqadi.
# uzbek-new-setup --remove: ro'yxatdan olib tashlaydi.
set -eu
SHARE=${UZBEK_NEW_SHARE:-/usr/share/uzbek-new}
. "$SHARE/ui.sh"
. "$SHARE/gnome.sh"

case ${1:-} in
    '') action=add; title="Sozlash"; question="'O'zbek (yangi)' klaviaturalaringizga qo'shilsinmi?" ;;
    --remove) action=remove; title="O'chirish"; question="'O'zbek (yangi)' ro'yxatdan olib tashlansinmi?" ;;
    *) echo "Ishlatilishi: uzbek-new-setup [--remove]"; exit 2 ;;
esac

banner "$title"
if [ "$(id -u)" = 0 ]; then
    fail "Bu buyruqni sudo'siz ishga tushiring."
    exit 1
fi
if ! is_gnome; then
    warn "GNOME topilmadi. ibus-setup orqali 'O'zbek (yangi)' ni qo'lda sozlang."
    exit 0
fi
info "Boshqa klaviaturalaringiz o'zgarmaydi."
if ! ask "$question"; then
    warn "Hech narsa o'zgarmadi."
    exit 0
fi
[ $action = remove ] || ibus restart || warn "IBus qayta ishga tushmadi: tizimga qayta kiring."
if ! change_sources $action "$SHARE/sources.py"; then
    fail "Ro'yxatni o'zgartirib bo'lmadi."
    exit 1
fi
if [ $action = add ]; then
    ok "Qo'shildi. Super + Space bilan 'O'zbek (yangi)' ni tanlang."
    info "Ro'yxatda ko'rinmasa, tizimdan chiqib qayta kiring."
else
    ok "Olib tashlandi. Paketni o'chirish: sudo apt remove uzbek-new"
fi
printf '\n'
