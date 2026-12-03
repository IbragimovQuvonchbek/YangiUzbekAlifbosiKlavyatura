# Yangi o'zbek harflari (Linux)

`o'`, `g'`, `sh`, `ch` yozilganda `ö`, `ğ`, `ş`, `ç` taklif qilinadi.
Kursorni `o`, `g`, `s`, `c` yoniga qaytarib `'` yoki `h` yozsangiz ham taklif chiqadi
(ilova kursor atrofidagi matnni bersa).
**Tab** almashtiradi, **Esc** taklifni yopadi, yozishda davom etsangiz matn o'zgarmaydi.
Parol, PIN va terminal maydonlarida (ilova maydon turini bildirsa) o'chiq.
Yozilgan matn saqlanmaydi va hech qayerga yuborilmaydi.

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

## Muallif
Ibragimov Kuvonchbek · [GitHub](https://github.com/IbragimovQuvonchbek) · [Telegram](https://t.me/IbragimovQuvonchbek)
