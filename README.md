# Yangi o'zbek harflari (Linux)

`o'`, `g'`, `sh`, `ch` yozilganda `ö`, `ğ`, `ş`, `ç` taklif qilinadi.
Kursorni `o`, `g`, `s`, `c` yoniga qaytarib `'` yoki `h` yozsangiz ham taklif chiqadi
(ilova kursor atrofidagi matnni bersa).
**o'ng Shift**ni bir bosib qo'yib yuborsangiz almashadi (Tab odatdagidek ishlaydi), **Esc** taklifni yopadi, yozishda davom etsangiz matn o'zgarmaydi.
Parol, PIN va terminal maydonlarida (ilova maydon turini bildirsa) o'chiq.
Yozilgan matn saqlanmaydi va hech qayerga yuborilmaydi.

## Paketdan o'rnatish (Debian, Ubuntu, Kali, amd64)

    sudo apt install ./uzbek-new_0.2.0_amd64.deb
    uzbek-new-setup                # sudo'siz

O'chirish:

    uzbek-new-setup --remove
    sudo apt remove uzbek-new

Paket Kali'da yig'ilgan; boshqa distributivlarda hali sinalmagan.
Paketni o'zingiz yig'ish: `./scripts/package-deb.sh` (avval `setup-deps.sh`).

## Yig'ish
Debian asosidagi tizim (Kali'da sinalgan), `g++`, `python3-venv`, IBus kerak.
Root kerak emas.

    ./scripts/setup-deps.sh
    ./scripts/build.sh
    ./scripts/test-engine.sh     # python3-gi kerak

## O'rnatish va o'chirish

    ./linux/install.sh
    ./linux/uninstall.sh

## O'rnatmasdan sinash

    ./build/ibus-engine-uzbek-new --dev     # 1-terminal
    ibus engine uzbek-new                   # 2-terminal
    ibus engine xkb:us::eng                 # qaytarish

## Cheklovlar
- Ilova kursor atrofidagi matnni bermasa, kursor ko'chganini tekshirib bo'lmaydi.
- Qo'lda sinov GNOME Wayland'da qilingan. KDE va boshqa muhitlar sinalmagan.
- Chrome/Electron uchun maxsus sozlash qayd etilmagan.

## Windows (sinov bosqichida)
`uzbek-new-setup-0.2.0.exe` ni ishga tushiring. "Asosiy til qilib o'rnatish" belgisini
xohishingizga qarab qo'ying; tugagach kompyuter qayta yoqiladi. O'chirish:
"Programs and Features". Imzosiz, shuning uchun Windows ogohlantiradi. Microsoft Store
ilovalari va Start qidiruvida ishlamaydi. Windows 10 da sinalmoqda; 7, 8, 8.1, 11 sinalmagan.

Yig'ish (Linuxda; MinGW va NSIS kerak): `./scripts/build-windows.sh`.

## Muallif
Ibragimov Kuvonchbek · [GitHub](https://github.com/IbragimovQuvonchbek) · [Telegram](https://t.me/IbragimovQuvonchbek)
