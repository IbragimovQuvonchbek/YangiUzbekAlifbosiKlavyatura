# Linux sinovi (spike) natijalari

## Avtomatik sinov (IBus orqali sun'iy tugmalar, 2026-12-03)
Bu haqiqiy ilovalar emas: matn maydonida ekranda nima chiqishi tekshirilmagan.

| Holat | Mijoz imkoniyati | Natija |
|---|---|---|
| `o'` + Tab | surrounding text yo'q | taklif chiqdi, 2 ta BackSpace va `ö` yuborildi |
| `S`, Shift, `h` + Tab | surrounding text bor | taklif `Ş`, 2 belgi o'chirildi, `Ş` yozildi |
| `s h a` + Tab | surrounding text yo'q | taklif yopildi, Tab ilovaga o'tdi |

Beqarorlik: ketma-ket sinovlarda ba'zi urinishlarda taklif chiqmadi. Logda o'sha
paytda `focus_in`/`focus_out` almashib turgan (ish stolidagi oyna bilan sinov
konteksti navbatlashgan). Sabab shu deb taxmin qilinadi, isbotlanmagan.

## Qo'lda sinov (foydalanuvchi, 2026-12-03)
`sh` + taklif ishladi. Telegram, brauzer maydoni va LibreOffice sinovi so'ralganda
javob: "hammasida ishladi". Ilova bo'yicha tafsilot (surrounding text, oyna joyi)
yozib olinmagan. Almashtirish usuli o'zgartirilmaydi.

Xavfsizlik qoidalaridan keyingi qo'lda sinov (7 holat, foydalanuvchi, 2026-12-03): "hammasi ishladi".

## Tasdiqlanmagan holatlar (yakuniy tekshiruvdan)
- Qo'lda sinovlarda ilova bo'yicha tafsilot yozib olinmagan.
- Atrofdagi matnni bermaydigan ilovalarda BackSpace va yangi harf tartibi tez
  yozishda buzilishi mumkin (taxmin, sinalmagan).
