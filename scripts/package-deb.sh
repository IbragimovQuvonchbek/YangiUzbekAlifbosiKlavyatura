#!/bin/sh
# build/uzbek-new_<versiya>_<arxitektura>.deb paketini yig'adi. Root kerak emas.
set -eu
cd "$(dirname "$0")/.."
VERSION=0.2.0
ARCH=$(dpkg --print-architecture)
./scripts/build.sh
[ -x build/ibus-engine-uzbek-new ] || { echo "Avval ./scripts/setup-deps.sh"; exit 1; }

ROOT=build/deb
rm -rf "$ROOT"
umask 022
install -D -m 755 build/ibus-engine-uzbek-new "$ROOT/usr/libexec/ibus-engine-uzbek-new"
strip "$ROOT/usr/libexec/ibus-engine-uzbek-new"
install -D -m 755 linux/setup.sh "$ROOT/usr/bin/uzbek-new-setup"
for f in ui.sh gnome.sh sources.py; do
    install -D -m 644 "linux/$f" "$ROOT/usr/share/uzbek-new/$f"
done
install -d "$ROOT/usr/share/ibus/component" "$ROOT/DEBIAN"
sed 's|@BIN@|/usr/libexec/ibus-engine-uzbek-new|' linux/uzbek-new.xml.in \
    >"$ROOT/usr/share/ibus/component/uzbek-new.xml"

cat >"$ROOT/DEBIAN/control" <<CONTROL
Package: uzbek-new
Version: $VERSION
Architecture: $ARCH
Maintainer: Ibragimov Kuvonchbek
Section: utils
Priority: optional
Homepage: https://github.com/IbragimovQuvonchbek/YangiUzbekAlifbosiKlavyatura
Depends: ibus, libibus-1.0-5, libglib2.0-0t64 | libglib2.0-0, libc6 (>= 2.34), libstdc++6 (>= 12), python3 (>= 3.9)
Installed-Size: $(du -sk "$ROOT/usr" | cut -f1)
Description: Yangi o'zbek harflari uchun kiritish usuli
 o', g', sh, ch yozilganda yangi harflarni taklif qiladi, o'ng Shift almashtiradi.
CONTROL
cat >"$ROOT/DEBIAN/postinst" <<'POSTINST'
#!/bin/sh
set -e
if [ "$1" = configure ]; then
    echo "Yangi o'zbek harflari o'rnatildi. Endi sudo'siz ishga tushiring: uzbek-new-setup"
fi
POSTINST
chmod 755 "$ROOT/DEBIAN/postinst"
dpkg-deb --root-owner-group --build "$ROOT" "build/uzbek-new_${VERSION}_$ARCH.deb"
