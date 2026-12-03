#!/bin/sh
# .deb paketni yig'ib, ichini va sozlash buyrug'ini tekshiradi. Hech narsa o'rnatilmaydi.
set -eu
cd "$(dirname "$0")/.."
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
fail() { echo "XATO: $1"; exit 1; }

./scripts/package-deb.sh >"$T/build.log" 2>&1 || { cat "$T/build.log"; exit 1; }
VERSION=$(sed -n 's/^VERSION=//p' scripts/package-deb.sh)
DEB=build/uzbek-new_${VERSION}_$(dpkg --print-architecture).deb
[ "$(dpkg-deb -f "$DEB" Package)" = uzbek-new ] || fail "paket nomi"
dpkg-deb -f "$DEB" Depends | grep -q 'ibus' || fail "ibus bog'liqligi"
dpkg-deb -c "$DEB" | awk '{print $2}' | grep -vq '^root/root$' && fail "fayl egasi root emas"
dpkg-deb -x "$DEB" "$T/root"
[ -x "$T/root/usr/libexec/ibus-engine-uzbek-new" ] || fail "engine yo'q"
grep -q '<exec>/usr/libexec/ibus-engine-uzbek-new --ibus</exec>' \
    "$T/root/usr/share/ibus/component/uzbek-new.xml" || fail "XML'dagi yo'l"
[ -x "$T/root/usr/bin/uzbek-new-setup" ] || fail "sozlash buyrug'i yo'q"
[ -z "$(find "$T/root" -name '__pycache__' -o -name 'test_*')" ] || fail "ortiqcha fayllar"

# Sozlash buyrug'i: soxta gsettings/ibus bilan.
mkdir "$T/bin"
printf '#!/bin/sh\necho "ibus $*" >>"%s/calls"\n' "$T" >"$T/bin/ibus"
printf '#!/bin/sh\necho "gsettings $*" >>"%s/calls"\n[ "$1" = get ] && echo "[(%s)]"\nexit 0\n' \
    "$T" "'xkb', 'us'" >"$T/bin/gsettings"
chmod +x "$T/bin/"*
setup() {
    : >"$T/calls"
    printf "$1" | PATH="$T/bin:$PATH" XDG_CURRENT_DESKTOP=GNOME UZBEK_NEW_SHARE="$T/root/usr/share/uzbek-new" \
        "$T/root/usr/bin/uzbek-new-setup" ${2:-} >"$T/out" 2>&1
}
setup 'y\n'
grep -q 'Ibragimov Kuvonchbek' "$T/out" || fail "muallif ko'rinmadi"
grep -q '^gsettings set' "$T/calls" && fail "rad etilganda sozlama o'zgardi"
setup 'h\n'
grep -q "^gsettings set .*'uzbek-new'" "$T/calls" || fail "manba qo'shilmadi"
setup 'h\n' --remove
grep -q "^gsettings set .*sources \[('xkb', 'us')\]" "$T/calls" || fail "manba olib tashlanmadi"
echo "deb paket testlari o'tdi"
