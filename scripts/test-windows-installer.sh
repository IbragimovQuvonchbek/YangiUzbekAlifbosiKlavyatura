#!/bin/sh
# setup.exe ni Wine'da jimgina o'rnatib, o'chirib tekshiradi (alohida prefiksda).
set -eu
cd "$(dirname "$0")/.."
SETUP=$PWD/build/uzbek-new-setup-0.2.0.exe
export WINEPREFIX="$PWD/build/wine-setup" WINEDEBUG=-all
rm -rf "$WINEPREFIX"
fail() { echo "XATO: $1"; exit 1; }
[ -f "$SETUP" ] || fail "setup.exe yo'q"
DIR="$WINEPREFIX/drive_c/Program Files/UzbekNew"
KEY='[Software\\Classes\\CLSID\\{EB872D18-CAD9-4047-A0B5-68DE19B93E80}\\InprocServer32]'

wineboot -i >/dev/null 2>&1; wineserver -w
wine "$SETUP" /S; wineserver -w
for f in language.ps1 uninstall.exe icon.ico; do
    [ -f "$DIR/$f" ] || fail "o'rnatilmadi: $f"
done
modules() { find "$DIR" -name uzbek-new.dll 2>/dev/null | wc -l; }
[ "$(modules)" = 2 ] || fail "modul fayllari"
# qayta o'rnatish yangi papkaga tushadi: band yoki o'chirishga belgilangan faylga tegmaydi
wine "$SETUP" /S; wineserver -w
[ "$(modules)" = 4 ] || fail "qayta o'rnatish eski papkani qayta yozdi"
grep -qF "$KEY" "$WINEPREFIX/system.reg" || fail "modul ro'yxatga olinmadi"
grep -q 'Ibragimov Kuvonchbek' "$WINEPREFIX/system.reg" || fail "Programs and Features yozuvi yo'q"

wine "$DIR/uninstall.exe" /S _?='C:\Program Files\UzbekNew'; wineserver -w
[ "$(modules)" = 0 ] || fail "eski yoki yangi DLL qoldi"
if grep -qF "$KEY" "$WINEPREFIX/system.reg"; then fail "registr yozuvi qoldi"; fi
if grep -q 'Ibragimov Kuvonchbek' "$WINEPREFIX/system.reg"; then fail "dastur yozuvi qoldi"; fi
echo "windows o'rnatuvchi testlari o'tdi"
