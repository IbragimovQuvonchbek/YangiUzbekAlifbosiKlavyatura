# Windows TSF moduli Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Windows'da `o' g' sh ch` yozilganda `ö ğ ş ç` taklif qilinadi va Tab bilan almashadi.

**Architecture:** `core/` o'zgarishsiz statik ulanadi; `windows/` dagi TSF DLL tugma, matn va oynani boshqaradi; NSIS o'rnatuvchi ro'yxatdan o'tkazadi.

**Tech Stack:** C++17, MinGW-w64 (x86_64, i686), CMake, NSIS, Wine (faqat testlar).

**Spec:** `docs/superpowers/specs/2026-12-03-windows-tsf-design.md`

## Global Constraints
- `_WIN32_WINNT=0x0601`; `-static`; DLL faqat tizim DLL'larini import qiladi.
- Imzosiz. ARM yo'q. Matn logga, diskka, tarmoqqa chiqmaydi.
- Til: `0x0443` (uz-Latn-UZ), nom "O'zbek (yangi)", joylashuv `0x04090409`.
- DLL begona jarayon ichida ishlaydi: istisno tashqariga chiqmaydi (`new (std::nothrow)`, chegarada `catch(...)`), xato bo'lsa tugma o'tkazib yuboriladi.
- Linux testlari o'tishda davom etadi: `./scripts/build.sh`, `./scripts/test-engine.sh`.

## Review Focus
1. `OnTestKeyDown` ikki marta kelsa yoki umuman kelmasa, belgi sessiyaga bir marta kiradi (2-vazifa).
2. Sichqoncha bilan ko'chib Tab: boshqa joy o'zgarmaydi, juftlik qayta tekshiriladi (4-vazifa, qo'lda).
3. Matn belgilab qo'yilgan: almashtirilmaydi (4-vazifa, qo'lda).
4. 32 bitli ilovada ham ishlaydi (5-vazifa, qo'lda).
5. O'chirishda DLL band bo'lsa, qayta yoqishda o'chiriladi (5-vazifa, qo'lda).

## Fayllar
```
cmake/mingw-x64.cmake  cmake/mingw-x86.cmake  scripts/build-windows.sh
windows/CMakeLists.txt  windows/guids.h  windows/dll.cpp  windows/register.cpp
windows/service.h  windows/service.cpp  windows/text.cpp  windows/popup.cpp
windows/keys.h  windows/keys.cpp  windows/test_keys.cpp
windows/uzbek-new.def  windows/installer.nsi  docs/spike-windows.md
```

---

### Task 1: Windows uchun yig'ish

**Files:** Create: `cmake/mingw-x64.cmake`, `cmake/mingw-x86.cmake`, `scripts/build-windows.sh`, `windows/CMakeLists.txt`; Modify: `CMakeLists.txt` (Linux qismi `if(NOT WIN32)`, `if(WIN32) add_subdirectory(windows)`)

**Produces:** `build/win-x64/`, `build/win-x86/`; `./scripts/build-windows.sh` ikkalasini yig'ib, `test_*.exe` larni Wine'da ishga tushiradi.

- [ ] **Step 1:** Toolchain va skript (`.venv` dagi cmake/ninja, `WINEPREFIX=build/wine`, `WINEDEBUG=-all`).
- [ ] **Step 2:** Run: `./scripts/build-windows.sh` — Expected: ikki arxitekturada `test_uzcore.exe` o'tadi.
- [ ] **Step 3:** `git commit -m "build: windows cross compile"`

### Task 2: Tugmalar mantig'i (Windows'ga bog'liq bo'lmagan qism)

**Files:** Modify: `core/uzcore.h`, `core/uzcore.cpp`, `core/test_uzcore.cpp`; Create: `windows/keys.h`, `windows/keys.cpp`, `windows/test_keys.cpp`

**Produces:**
```cpp
int uz_session_pending(const uz_session *);            // taklif ochiqmi
uz_key_kind uz_vk_kind(unsigned vk, wchar_t ch);       // VK kodidan tur
struct UzKeyFlow {                                     // bitta tugma bir marta ishlanadi
  uz_session *s;
  // true: tugma ushlanadi, natija KeyDown'da olinadi
  bool test(uz_key_kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out);
  bool down(uz_key_kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out);
};
```
`stamp` = `lParam` (takroriy chaqiruvni aniqlash; `up()` uni tozalaydi: `void up();`). `test` faqat ochiq taklifdagi Tab/Esc ni ushlaydi va ularni sessiyaga bermaydi; boshqalarni darhol beradi.

- [ ] **Step 1:** Testlar: `VK_TAB→UZ_KEY_TAB`, `VK_ESCAPE→ESCAPE`, `VK_BACK→BACKSPACE`, `VK_SHIFT, VK_CAPITAL→MODIFIER`, `VK_LEFT`(ch=0)`→OTHER`, harf→`CHAR`; `s`,`h`: `test` ikki marta chaqirilsa ham `h` bir marta kiradi va keyingi `test(TAB)` true, `down(TAB)` `UZ_REPLACE`; `down` `test`siz chaqirilsa belgi baribir kiradi; `up()` dan keyin bir xil `stamp` yangi bosish.
- [ ] **Step 2:** Run: `./scripts/build-windows.sh` — Expected: FAIL.
- [ ] **Step 3:** Yozish.
- [ ] **Step 4:** Run: `./scripts/build-windows.sh && ./scripts/build.sh` — Expected: PASS.
- [ ] **Step 5:** `git commit -m "feat: windows key flow"`

### Task 3: Sinov moduli (spike) — oxirida to'xtash

**Files:** Create: `windows/guids.h`, `dll.cpp`, `register.cpp`, `service.h`, `service.cpp`, `text.cpp`, `uzbek-new.def`, `docs/spike-windows.md`

**Consumes:** `UzKeyFlow`, `uz_session_set_before`.
**Produces:**
```cpp
// text.cpp, sinxron edit session orqali; false: ilova qo'llamaydi
bool uz_read_before(ITfContext *, TfClientId, wchar_t *out /*1 belgi*/);
bool uz_replace(ITfContext *, TfClientId, const uint32_t typed[2], uint32_t replacement);
```
`uz_replace` belgilash bo'sh bo'lishini va kursor oldidagi 2 belgi `typed` ga tengligini tekshiradi.

- [ ] **Step 1:** `ITfTextInputProcessor`, `ITfKeyEventSink`, `ITfThreadMgrEventSink` (fokus almashsa reset); `DllRegisterServer`: COM (`Apartment`), `ITfInputProcessorProfiles` + `SubstituteKeyboardLayout`, `GUID_TFCAT_TIP_KEYBOARD`; `DllUnregisterServer` teskarisi. Sinovda taklif ko'rsatilmaydi, faqat Tab ishlaydi. Yangi GUID'lar `uuidgen` bilan.
- [ ] **Step 2:** Run: `./scripts/build-windows.sh`, `x86_64-w64-mingw32-objdump -p build/win-x64/windows/uzbek-new.dll | grep 'DLL Name'` — Expected: faqat tizim DLL'lari; 4 ta `Dll*` eksport (x86 da bezaksiz).
- [ ] **Step 3:** Foydalanuvchi VM'da (avval snapshot): `regsvr32` bilan ro'yxatga olib, tilni qo'shib, Notepad, WordPad, Chrome, Telegram'da `sh`+Tab. Natija `docs/spike-windows.md` ga.
- [ ] **Step 4:** `git commit -m "spike: windows tsf engine"`
- [ ] **Step 5: TO'XTASH.** Almashtirish ishlamagan ilova bo'lsa, muqobil usul tanlanmaguncha davom etilmaydi.

### Task 4: Taklif oynasi va xavfsizlik

**Files:** Create: `windows/popup.cpp`; Modify: `service.cpp`, `text.cpp`, `keys.h`, `keys.cpp`, `test_keys.cpp`

**Produces:**
```cpp
bool uz_blocked_window_class(const wchar_t *);   // ConsoleWindowClass, CASCADIA_HOSTING_WINDOW_CLASS
void uz_popup_show(ITfContext *, TfClientId, uint32_t replacement);
void uz_popup_hide();
```

- [ ] **Step 1:** Test: ikki sinf nomi true, `Notepad` false. FAIL ko'rib, yozib, PASS.
- [ ] **Step 2:** Oyna: `ş   ⇥ Tab`, `WS_EX_NOACTIVATE|WS_EX_TOPMOST|WS_EX_TOOLWINDOW`, joyi `ITfContextView::GetTextExt`, bo'lmasa faol oyna pastida. Parol: `GUID_PROP_INPUTSCOPE` da `IS_PASSWORD` yoki `ES_PASSWORD` uslubi; `GUID_COMPARTMENT_KEYBOARD_DISABLED`.
- [ ] **Step 3:** VM'da: parol maydoni, cmd, sichqoncha bilan ko'chish, belgilangan matn, harf yoniga qaytish, tez Tab.
- [ ] **Step 4:** `git commit -m "feat: windows popup and safety rules"`

### Task 5: O'rnatuvchi

**Files:** Create: `windows/installer.nsi`; Modify: `scripts/build-windows.sh`, `README.md`

**Produces:** `build/uzbek-new-setup-0.2.0.exe`

- [ ] **Step 1:** NSIS MUI2, admin, `Program Files\UzbekNew\{x64,x86}` (32 bitli Windows'da faqat x86), mos `regsvr32`; xush kelibsiz sahifasida "Ibragimov Kuvonchbek", GitHub va Telegram havolalari; "Klaviaturaga qo'shish" belgisi (`input.dll` `InstallLayoutOrTip`, `0443:{CLSID}{PROFILE}`); o'chirishda teskarisi, `Delete /REBOOTOK`.
- [ ] **Step 2:** Run: `./scripts/build-windows.sh` — Expected: `.exe` hosil bo'ladi.
- [ ] **Step 3:** VM'da: o'rnatish, 64 va 32 bitli ilovada `sh`+Tab, o'chirish, qayta yoqish, qoldiq yo'qligi.
- [ ] **Step 4:** `git commit -m "feat: windows installer"`
