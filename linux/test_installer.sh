#!/bin/sh
# O'rnatuvchini soxta sudo/gsettings/ibus bilan tekshiradi: tizimga tegmaydi.
set -eu
cd "$(dirname "$0")/.."
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
for cmd in sudo ibus gsettings localectl; do
    printf '#!/bin/sh\necho "%s $*" >>"%s/calls"\n[ "%s" = sudo ] && [ "$1" = tee ] && cat >/dev/null\n[ "%s $1" = "gsettings get" ] && echo "[(%s)]"\nexit 0\n' \
        "$cmd" "$T" "$cmd" "$cmd" "'xkb', 'us'" >"$T/$cmd"
    chmod +x "$T/$cmd"
done
run() { : >"$T/calls"; printf "$2" | PATH="$T:$PATH" XDG_CURRENT_DESKTOP=GNOME sh "linux/$1" >"$T/out" 2>&1; }
has() { grep -qF -- "$1" "$T/out" || { echo "YO'Q: $1"; cat "$T/out"; exit 1; }; }
fail() { echo "XATO: $1"; exit 1; }

for script in install.sh uninstall.sh; do
    run "$script" "y\ny\n"
    has "Ibragimov Kuvonchbek"
    has "https://github.com/IbragimovQuvonchbek"
    has "https://t.me/IbragimovQuvonchbek"
    ! grep -q "$(printf '\033')" "$T/out" || fail "$script: terminal bo'lmasa rang chiqmasin"
    ! grep -q '^sudo' "$T/calls" || fail "$script: rad etilganda sudo chaqirildi"
done

run install.sh "y\n"
has "[h/y]"
run install.sh "h\nH\nh\n"
grep -q '^sudo install ' "$T/calls" || fail "nusxalanmadi"
grep -q '^ibus restart' "$T/calls" || fail "ibus qayta ishga tushmadi"
grep -q "^gsettings set .*'uzbek-new'" "$T/calls" || fail "manba qo'shilmadi"
has "Super"

run uninstall.sh "h\nh\n"
grep -q '^sudo rm -f ' "$T/calls" || fail "fayllar o'chirilmadi"
echo "o'rnatuvchi testlari o'tdi"
