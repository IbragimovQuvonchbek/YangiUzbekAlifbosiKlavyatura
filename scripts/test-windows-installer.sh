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
for f in 0.2.0/x64/uzbek-new.dll 0.2.0/x86/uzbek-new.dll 0.2.0/language.ps1 uninstall.exe icon.ico; do
    [ -f "$DIR/$f" ] || fail "o'rnatilmadi: $f"
done
grep -qF "$KEY" "$WINEPREFIX/system.reg" || fail "modul ro'yxatga olinmadi"
grep -q 'Ibragimov Kuvonchbek' "$WINEPREFIX/system.reg" || fail "Programs and Features yozuvi yo'q"

wine "$DIR/uninstall.exe" /S _?='C:\Program Files\UzbekNew'; wineserver -w
[ ! -f "$DIR/0.2.0/x64/uzbek-new.dll" ] || fail "DLL qoldi"
if grep -qF "$KEY" "$WINEPREFIX/system.reg"; then fail "registr yozuvi qoldi"; fi
if grep -q 'Ibragimov Kuvonchbek' "$WINEPREFIX/system.reg"; then fail "dastur yozuvi qoldi"; fi
echo "windows o'rnatuvchi testlari o'tdi"
