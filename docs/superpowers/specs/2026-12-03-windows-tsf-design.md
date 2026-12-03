# Windows moduli: loyiha hujjati

Sana: 2026-12-03. Holati: tasdiqlangan (2026-12-03).
Asosiy hujjat: `2026-12-03-uzbek-input-method-design.md`. Xatti-harakat qoidalari
o'sha yerdagidek, bu hujjat faqat Windows'ga xos narsalarni yozadi.

<<<<<<< HEAD
=======
**O'zgarish (2026-12-03):** qabul qilish tugmasi Tab emas, **o'ng Shift** (yakka bosib,
yarim soniya ichida qo'yib yuborish). Tab odatdagidek ishlaydi. Quyida "Tab" deyilgan
joylar shu qoida bilan o'qiladi.

>>>>>>> feat/windows-tsf
## Maqsad
Linuxdagi xatti-harakat Windows 7, 8, 8.1, 10 va 11 da: `o' g' sh ch` yozilganda
`ö ğ ş ç` taklif qilinadi, Tab almashtiradi, Esc yopadi. Harf yoniga qaytib
`'` yoki `h` yozilganda ham taklif chiqadi.

## Kelishilgan qarorlar
- Birinchi versiya **imzosiz**. Windows 8+ dagi Store ilovalari va Start qidiruvida
  ishlamaydi. Windows "noma'lum nashriyotchi" deb ogohlantiradi.
- C++ va TSF. Harflar mantig'i `core/` dan o'zgarishsiz olinadi.

## Tuzilishi
- **Kiritish moduli (DLL), 32 va 64 bit.** Tugmalarni yadroga uzatadi, kursor
  oldidagi matnni o'qiydi, Tab bosilganda juftlikni almashtiradi.
- **Taklif oynasi.** Kursor yonida kichik oyna: `ş   ⇥ Tab`. Kursor joyi
  noma'lum bo'lsa, faol oynaning pastki qismida.
- **O'rnatuvchi `setup.exe` (NSIS).** Administrator huquqi bilan Program Files'ga
  o'rnatadi, modulni ro'yxatdan o'tkazadi, muallif va havolalarni ko'rsatadi,
  tilni qo'shishdan oldin so'raydi. O'chirish "Programs and Features" orqali.
- Klaviatura: o'zbek (lotin) tili ostida "O'zbek (yangi)", AQSh joylashuvi.
  Almashtirish: Win+Space (7 da Alt+Shift).

## Xavfsizlik
- Modul har bir ilova ichida ishlaydi, uning xatosi ilovani yopib qo'yishi mumkin.
  Shuning uchun xato bo'lsa, modul hech narsa qilmaydi va tugmani o'tkazib yuboradi.
- Parol maydonida va konsol oynalarida o'chiq (aniqlash imkoni bo'lsa).
- Matn saqlanmaydi, logga yozilmaydi, tarmoqqa chiqmaydi.

## Yig'ish yo'llari
| Yo'l | Foydasi | Narxi |
|---|---|---|
| **Linuxda MinGW bilan (tanlov, taklif)** | Vositalar tayyor, tizim o'zgarmaydi | Microsoft misollari moslashtirilishi kerak |
| Virtual mashinada Visual Studio | Windows uchun odatiy yo'l | Katta o'rnatish, Windows 7 uchun eski vositalar, har safar qo'lda yig'ish |

Kutubxonalar dasturga statik qo'shiladi, Windows 7 dan yangi funksiyalar ishlatilmaydi.

## Sinov
- Yadro testlari Linuxda va Wine'da.
- Haqiqiy xatti-harakat faqat virtual mashinada qo'lda: Notepad, WordPad yoki Word,
  Telegram Desktop, Chrome/Edge, parol maydoni, cmd. Wine buni tekshira olmaydi.
- `setup.exe` virtual mashinaga foydalanuvchi ko'chiradi.
- Birinchi bosqich kichik sinov modulidan boshlanadi: Windows 10 da taklif va
  almashtirish ishlashi tasdiqlanmaguncha qolgani yozilmaydi.

## Tayyor deb hisoblash mezoni
Windows 10 da yuqoridagi ilovalarda ishlaydi, o'chirgandan keyin tizimda qoldiq
qolmaydi. 7, 8, 8.1, 11 sinalmaguncha "sinalmagan" deb e'lon qilinadi.

## Xavflar
- Ba'zi ilovalar kursor oldidagi matnni bermaydi yoki almashtirishni qo'llamaydi.
- Antiviruslar imzosiz modulni bloklashi mumkin.
- ARM qurilmalari qamrovga kirmaydi (taklif).
