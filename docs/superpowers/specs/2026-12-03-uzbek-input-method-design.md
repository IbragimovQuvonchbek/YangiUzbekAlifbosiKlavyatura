# Yangi o'zbek harflari uchun kiritish usuli: loyiha hujjati

Sana: 2026-12-03. Holati: tasdiqlangan (2026-12-03).

"(taklif)" belgili bandlar dastlab taklif sifatida kiritilgan va hujjat bilan birga tasdiqlangan.

**O'zgarish (2026-12-03):** qabul qilish tugmasi Tab emas, **o'ng Shift** (yakka bosib,
yarim soniya ichida qo'yib yuborish). Tab odatdagidek ishlaydi. Quyida "Tab" deyilgan
joylar shu qoida bilan o'qiladi.

## Maqsad
O'zbek alifbosi o'zgardi va odamlar yangi harflarni yozishda qiynalyapti.
Dastur istalgan matn maydonida (Word, Telegram, Instagram va h.k.) eski yozuvni
sezib, yangi harfni taklif qiladi. Tab bosilsa almashtiradi.

## Qamrov
- Windows, macOS, Linux.
- To'rt harf, katta va kichik shakllari: Ö ö, Ğ ğ, Ş ş, Ç ç.
- Birinchi ishga tushirishda sozlash bosqichma-bosqich tushuntiriladi.

### Qamrovga kirmaydi (taklif)
Imlo tekshirish, lug'at, avtomatik (Tabsiz) tuzatish, tayyor matnni o'girish,
kirill yozuvi, telefon ilovalari, internetga ulanish va statistika yig'ish.

### Bo'lmasligi shart
- Foydalanuvchi so'ramagan o'zgarish.
- Yo'qolgan, takrorlangan yoki o'rni almashgan belgi.
- Yozishning sezilarli sekinlashishi.
- Yozilgan matnni saqlash yoki yuborish.

## Xatti-harakat

| Yozildi | Taklif |
|---|---|
| `o'` `O'` | `ö` `Ö` |
| `g'` `G'` | `ğ` `Ğ` |
| `sh` `Sh` `SH` | `ş` `Ş` `Ş` |
| `ch` `Ch` `CH` | `ç` `Ç` `Ç` |

- Apostrof o'rnida quyidagilarning har biri qabul qilinadi (taklif):
  `'` U+0027, `` ` `` U+0060, `ʻ` U+02BB, `ʼ` U+02BC, `‘` U+2018, `’` U+2019.
- Harfning katta-kichikligi juftlikning birinchi harfidan olinadi.
  `sH`, `cH` uchun taklif chiqmaydi (taklif).
- Taklif juftlik yozilishi bilan chiqadi. So'z o'rtasida ham ishlaydi.
- O'chirib qayta yozilganda yoki kursor harf yoniga qaytarilib `'`/`h` yozilganda ham
  chiqadi (2026-12-03 da qo'shildi). Kursor holati uchun ilova atrofdagi matnni
  berishi kerak. Xotirada ko'pi bilan oxirgi 16 belgi turadi.
- **Tab:** juftlik yangi harfga almashadi, Tab ilovaga uzatilmaydi.
- **Boshqa tugma:** taklif yopiladi, tugma odatdagidek ishlaydi.
- **Esc:** taklif yopiladi, matn o'zgarmaydi (taklif).
- Kursor ko'chsa yoki oyna almashsa, taklif yopiladi.
- Taklif yo'q paytda Tab odatdagidek ishlaydi.
- Ctrl, Alt, Super (Cmd) bilan bosilgan tugmalarga aralashilmaydi.
- Parol maydonlarida o'chiq. Tizim maydon turini bildirmasa, aniqlab bo'lmaydi.
- Terminalda o'chiq, aniqlash imkoni bo'lsa (taklif). Sababi: u yerda Tab
  buyruqni to'ldirish uchun kerak.
- Taklif oynasi imkon qadar kursor yonida. Joyi noma'lum bo'lsa, zaxira joyda
  chiqadi va Tab baribir ishlaydi.
- Yoqish va o'chirish tizimning til almashtirgichi orqali.
- Asosiy klaviatura joylashuvi: lotin QWERTY (taklif).

## Ko'rib chiqilgan yo'llar

| Yo'l | Foydasi | Narxi |
|---|---|---|
| A. Hamma tizimda klaviaturani kuzatish (Python) | Tez yoziladi | Wayland'da kursor joyi bilinmaydi, xavfsizlik susayadi |
| **B. Har tizimda haqiqiy kiritish usuli** | Eng silliq va ishonchli | Uchta modul, C++ va Swift |
| C. Windows/macOS'da kuzatish, Linuxda IBus | Deyarli hammasi Python | Almashtirish ba'zan adashishi mumkin |

**Tanlandi: B.** Foydalanuvchi sifatni afzal ko'rdi va Python shart emasligini aytdi.

## Tuzilishi
1. **Umumiy mantiq (C++).** Kiritilgan belgilarni oladi va "taklif bor/yo'q,
   nechta belgi nimaga almashadi" degan javob qaytaradi. Tizimga bog'liq emas,
   C interfeysi orqali ulanadi, alohida testlanadi. Faqat oxirgi kerakli
   belgilarni xotirada ushlaydi.
2. **Linux moduli (C++, IBus).**
3. **Windows moduli (C++, TSF).**
4. **macOS moduli (Swift, InputMethodKit).**

Har bir modul tugmalarni mantiqqa uzatadi, oynani ko'rsatadi va almashtirishni bajaradi.

## Sozlash (birinchi ishga tushirish)
Tizim sozlamasi foydalanuvchining roziligisiz o'zgartirilmaydi.
- **Linux:** kiritish manbasini qo'shish.
- **Windows:** o'rnatuvchi modulni ro'yxatdan o'tkazadi, keyin klaviatura tanlanadi.
- **macOS:** System Settings'da kiritish manbasi qo'shiladi.

## Bosqichlar
Har bir bosqich uchun alohida reja tuziladi.
1. Umumiy mantiq va Linux. Sinov muhiti: Kali, GNOME, Wayland.
2. Windows. Sinash uchun Windows kompyuter kerak.
3. macOS. Sinash uchun Mac kerak.

## Xavflar
- **Almashtirish usuli.** Yozilgan harfni keyin o'zgartirishni ("atrofdagi matn")
  hamma ilova qo'llamaydi. Muqobili: harfni tasdiqlanmagan (tagiga chizilgan)
  holda ushlab turish, bu ko'rinishni o'zgartiradi. 1-bosqich boshida ikkalasi
  kichik sinov bilan tekshiriladi va natija foydalanuvchiga ko'rsatiladi.
- Chrome va Electron ilovalari Wayland'da IBus bilan qo'shimcha sozlash talab
  qilishi mumkin.
- Windows va macOS paketlarini imzolash pullik sertifikat talab qilishi mumkin.

## Muhit
- Tizimdagi mavjud kompilyator va Python versiyalari o'zgartirilmaydi.
- `cmake` va `ninja` loyihadagi `.venv`ga o'rnatiladi (taklif).
- IBus kutubxonasi (`libibus-1.0-dev`) `apt` orqali qo'shiladi, o'rnatishdan
  oldin ruxsat so'raladi (taklif).

## Tayyor deb hisoblash mezoni (1-bosqich)
- Jadvaldagi har bir holat uchun avtomatik test o'tadi.
- Matn muharriri, Telegram, brauzerdagi maydon va LibreOffice'da qo'lda
  sinalganda Tab almashtiradi, boshqa holatda matn o'zgarmaydi.
- Parol maydonida taklif chiqmaydi.

## Quruvchiga qoldirilgan
Kod tuzilishi, test kutubxonasi, oyna ko'rinishi, Linux paket formati.

## Hali ochiq
Dasturni kim ishlatishi va qanday tarqatilishi. Hozircha taxmin: keng ommaga,
bepul (taklif). 1-bosqichga ta'sir qilmaydi.
