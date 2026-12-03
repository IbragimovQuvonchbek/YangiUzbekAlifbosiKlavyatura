# 🇺🇿 Yangi O‘zbek Alifbosi Klaviaturasi — v0.2.0

Yangi o‘zbek alifbosidagi **Ö, Ğ, Ş, Ç** harflarini kompyuter klaviaturasi orqali oson, tez va qulay yozish imkonini beruvchi bepul dastur.

Mavjud klaviaturangizni o‘zgartirmasdan, odatiy harf birikmalarini yozish orqali yangi alifbo harflaridan foydalanishingiz mumkin.

Dastur **Windows va Linux** operatsion tizimlari uchun mavjud.

## ✨ v0.2.0 versiyasidagi yangiliklar

- 🪟 Windows uchun o‘rnatish dasturi taqdim etildi.
- ⌨️ Harf almashtirish taklifini **o‘ng Shift (Right Shift)** tugmasi orqali qabul qilish imkoniyati qo‘shildi.
- ✅ Tab tugmasi o‘zining odatiy vazifasini bajaradi.
- ❌ Esc tugmasi orqali taklifni bekor qilish mumkin.
- 🚀 Linux uchun bitta terminal buyrug‘i orqali tezkor o‘rnatish imkoniyati mavjud.

---

## 🪟 Windows uchun

### 📥 Yuklab olish

[⬇️ Windows uchun yuklab olish — v0.2.0 (.exe)](https://github.com/IbragimovQuvonchbek/YangiUzbekAlifbosiKlavyatura/releases/download/v0.2.0/uzbek-new-setup-0.2.0.exe)

### ⚙️ O‘rnatish tartibi

1. `uzbek-new-setup-0.2.0.exe` faylini yuklab oling.
2. Yuklab olingan faylni ishga tushiring.
3. Dastur hozircha raqamli imzoga ega emas. Agar Windows SmartScreen ogohlantirish oynasini ko‘rsatsa va fayl manbasiga ishonsangiz, **More info → Run anyway** tugmalarini bosing.
4. O‘rnatish jarayonini yakunlang.
5. Kompyuter qayta ishga tushirilgach, dasturdan foydalanishingiz mumkin.

> ⚠️ **Muhim:** O‘rnatishdan oldin barcha ochiq hujjatlaringizni saqlang. O‘rnatish yakunlangach, kompyuter avtomatik ravishda qayta ishga tushiriladi.

### 💻 Tizim bilan mosligi

| Operatsion tizim | Holati |
|---|---|
| Windows 11 | ⚪ Hali sinalmagan |
| Windows 10 | 🟢 Sinalgan |
| Windows 8.1 | ⚪ Hali sinalmagan |
| Windows 8 | ⚪ Hali sinalmagan |
| Windows 7 | ⚪ Hali sinalmagan |

### ⚠️ Ma’lum cheklovlar

- Microsoft Store ilovalari va Windows Start menyusining qidiruv maydonida ishlamaydi.
- Ayrim dasturlarda (Notepad, WPS Office) kursorni avval yozilgan harf yoniga qaytarib, harfni almashtirish ishlamasligi mumkin.
- Bunday dasturlarda almashtirish taklifi paydo bo‘lgandan so‘ng kursor joylashuvini o‘zgartirsangiz, o‘ng Shift tugmasini bosmang.

### 🗑️ Dasturni o‘chirish

Windows tizimida quyidagi bo‘limga o‘ting:

**Control Panel → Programs and Features → Yangi o'zbek harflari → Uninstall**

---

## 🐧 Linux uchun

Linux versiyasi **AMD64 (x86-64)** arxitekturasi, **GNOME** ish stoli muhiti va **IBus** kiritish tizimi uchun mo‘ljallangan.

### 🚀 Tezkor avtomatik o‘rnatish (tavsiya etiladi)

Terminalni oching (`Ctrl + Alt + T`) va quyidagi buyruqni to‘liq nusxalab, terminalga joylashtiring:

```bash
sudo apt update && \
sudo apt install -y wget && \
wget -O /tmp/uzbek-new_0.2.0_amd64.deb https://github.com/IbragimovQuvonchbek/YangiUzbekAlifbosiKlavyatura/releases/download/v0.2.0/uzbek-new_0.2.0_amd64.deb && \
sudo apt install -y /tmp/uzbek-new_0.2.0_amd64.deb && \
ibus restart && \
uzbek-new-setup
```

Ushbu buyruq avtomatik ravishda:

- Paketlar ro‘yxatini yangilaydi.
- Kerakli `wget` dasturini o‘rnatadi.
- GitHub orqali dasturni yuklab oladi.
- Dasturni va kerakli bog‘liqliklarni o‘rnatadi.
- IBus xizmatini qayta ishga tushiradi.
- Klaviaturani sozlash buyrug‘ini bajaradi.

O‘rnatish yakunlangach, **Super + Space** tugmalar birikmasi orqali **O‘zbek (yangi)** klaviaturasini tanlang.

> Super — klaviaturadagi Windows logotipi tushirilgan tugma.

### 📥 Qo‘lda yuklab olish va o‘rnatish

[⬇️ Linux uchun yuklab olish — v0.2.0 (.deb)](https://github.com/IbragimovQuvonchbek/YangiUzbekAlifbosiKlavyatura/releases/download/v0.2.0/uzbek-new_0.2.0_amd64.deb)

Terminalni yuklab olingan fayl joylashgan papkada oching va quyidagi buyruqlarni bajaring:

```bash
sudo apt install ./uzbek-new_0.2.0_amd64.deb
ibus restart
```

Agar dasturni birinchi marta o‘rnatayotgan bo‘lsangiz:

```bash
uzbek-new-setup
```

So‘ng **Super + Space** orqali **O‘zbek (yangi)** klaviaturasini tanlang.

### 💻 Tizim bilan mosligi

| Linux distributivi | Holati |
|---|---|
| Kali Linux (GNOME) | 🟢 Sinalgan |
| Ubuntu | ⚪ Hali sinalmagan |
| Debian | ⚪ Hali sinalmagan |
| Linux Mint | ⚪ Hali sinalmagan |
| Boshqa distributivlar | ⚪ Hali sinalmagan |

### 🗑️ Tezkor o‘chirish

Dasturni tizimdan olib tashlash uchun quyidagi buyruqni terminalga nusxalang:

```bash
uzbek-new-setup --remove && \
sudo apt remove -y uzbek-new && \
ibus restart
```

Ushbu buyruq klaviatura sozlamalarini olib tashlaydi, dastur paketini o‘chiradi va IBus xizmatini qayta ishga tushiradi.

---

## ⌨️ Klaviaturadan qanday foydalaniladi?

Kerakli harf birikmasini yozing. Almashtirish taklifi paydo bo‘lgach, **o‘ng Shift tugmasini bir marta bosib, qo‘yib yuboring.**

| Yoziladigan birikma | Natija |
|---|---|
| `O'` | Ö |
| `o'` | ö |
| `G'` | Ğ |
| `g'` | ğ |
| `Sh` | Ş |
| `sh` | ş |
| `Ch` | Ç |
| `ch` | ç |

### 🎮 Boshqaruv tugmalari

| Tugma | Vazifasi |
|---|---|
| Right Shift | Almashtirish taklifini qabul qilish |
| Esc | Almashtirish taklifini bekor qilish |
| Tab | Odatiy vazifasini bajarish |

### 📝 Amaliy misollar

| Odatiy yozuv | Yangi alifboda |
|---|---|
| O'zbekiston | Özbekiston |
| O'zbek tili | Özbek tili |
| O'quvchi | Öquvçi |
| G'alaba | Ğalaba |
| Shahar | Şahar |
| Chiroyli | Çiroyli |
| O'qituvchi | Öqituvçi |
| Bog'cha | Boğça |
| Qo'shiq | Qöşiq |

---

## 🛠️ Koddan yig‘ish (dasturchilar uchun)

Debian asosidagi Linux (Kali’da sinalgan) kerak. Windows fayllari ham Linuxda yig‘iladi.

```bash
./scripts/setup-deps.sh      # yig‘ish vositalari, root kerak emas
./scripts/build.sh           # Linux moduli va testlar
./scripts/package-deb.sh     # .deb paket
./scripts/build-windows.sh   # Windows .exe (MinGW, NSIS va Wine kerak)
```

---

## 🐞 Xatoliklar va takliflar

Dastur rivojlantirilmoqda. Agar dasturdan foydalanish davomida biror xatolikka duch kelsangiz, yangi imkoniyatlar bo‘yicha takliflaringiz bo‘lsa yoki boshqa operatsion tizimda muvaffaqiyatli sinab ko‘rgan bo‘lsangiz, bizga xabar bering.

[🐞 GitHub Issues — xatolik yoki taklif yuborish](https://github.com/IbragimovQuvonchbek/YangiUzbekAlifbosiKlavyatura/issues)

## ⭐ Loyihani qo‘llab-quvvatlash

Agar ushbu dastur sizga foydali bo‘lsa, GitHub repozitoriysiga **Star ⭐** bosish orqali loyihani qo‘llab-quvvatlashingiz mumkin.

Dasturni do‘stlaringiz, hamkasblaringiz va o‘zbek tilida yozuvchi boshqa foydalanuvchilar bilan ulashing!

## 👨‍💻 Muallif va bog‘lanish

- **Muallif:** Ibragimov Kuvonchbek
- **Telegram:** [@IbragimovQuvonchbek](https://t.me/IbragimovQuvonchbek)
- **GitHub:** [IbragimovQuvonchbek](https://github.com/IbragimovQuvonchbek)

---

🇺🇿 **O‘zbek tilining raqamli kelajagi sari bir qadam!**

*Özbek tilining raqamli kelajagi sari bir qadam!*
