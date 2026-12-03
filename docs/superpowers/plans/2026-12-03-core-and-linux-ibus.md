# Umumiy mantiq va Linux (IBus) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Linuxda istalgan matn maydonida `o' g' sh ch` yozilganda `ö ğ ş ç` taklif qilinadi va Tab bilan almashadi.

**Architecture:** Tizimga bog'liq bo'lmagan C++ yadro (C interfeysli) tugmalarni oladi va nima qilishni aytadi. IBus moduli faqat tugmalarni uzatadi va natijani bajaradi.

**Tech Stack:** C++17, CMake, IBus 1.5 (GObject C API), Docker (`debian:trixie`), CTest.

**Spec:** `docs/superpowers/specs/2026-12-03-uzbek-input-method-design.md`

## Global Constraints
- Tizim paketlari va kompilyator/Python versiyalari o'zgartirilmaydi. Yig'ish faqat Docker ichida (`debian:trixie`, host'dan eski glibc, natija host'da ishlaydi). Bu spec'dagi `.venv`/`apt` taklifining o'rnini bosadi: `apt` IBus'ni yangilab yuborishi mumkin.
- Juftliklar: `o' O' → ö Ö`, `g' G' → ğ Ğ`, `sh Sh SH → ş Ş Ş`, `ch Ch CH → ç Ç Ç`. `sH cH` uchun taklif yo'q.
- Apostroflar: U+0027, U+0060, U+02BB, U+02BC, U+2018, U+2019.
- Yozilgan matn diskka yozilmaydi, logga tushmaydi, tarmoqqa chiqmaydi (tarmoq kodi umuman yo'q).
- Tizim sozlamasi foydalanuvchi roziligisiz o'zgartirilmaydi.
- Engine nomi `uzbek-new`, joylashuv `us`.

## Review Focus
1. Sichqoncha bilan kursor ko'chirilgach Tab: boshqa joydagi matn o'chmasligi kerak (4-vazifa).
2. `S`, Shift qo'yib yuborildi, `h`: taklif `Ş` chiqishi kerak; modifikator taklifni yopmaydi (2-vazifa).
3. Juftlikdan keyin darhol, tez Tab: belgi yo'qolmaydi va o'rni almashmaydi (4-vazifa, qo'lda).
4. Matn belgilab qo'yilgan holda yozish: belgilangan matndan ortig'i o'chmaydi (4-vazifa, qo'lda).
5. Oyna almashgach eski bufer bilan taklif chiqmasligi: `s`, fokus o'zgardi, `h` → taklif yo'q (2 va 4-vazifa).

## Fayllar
```
CMakeLists.txt
Dockerfile
scripts/build.sh            # Docker ichida yig'ish va test
core/uzcore.h  core/uzcore.cpp  core/test_uzcore.cpp
linux/main.cpp  linux/engine.cpp  linux/engine.h
linux/uzbek-new.xml.in  linux/install.sh  linux/uninstall.sh
docs/spike-linux.md
```

---

### Task 1: Loyiha asosi va juftliklar jadvali

**Files:** Create: `.gitignore` (`.venv/`, `build/`), `Dockerfile`, `scripts/build.sh`, `CMakeLists.txt`, `core/uzcore.h`, `core/uzcore.cpp`, `core/test_uzcore.cpp`

**Interfaces — Produces:**
```c
/* extern "C"; juftlik mos kelsa yangi harf kodi, aks holda 0 */
uint32_t uz_match(uint32_t first, uint32_t second);
```

- [ ] **Step 1:** `git init`, `.gitignore`. `Dockerfile`: `debian:trixie` + `g++ cmake ninja-build pkg-config libibus-1.0-dev`. `scripts/build.sh`: image'ni yig'adi, joriy foydalanuvchi uid'i bilan `cmake -S . -B build -G Ninja`, `cmake --build build`, `ctest --test-dir build --output-on-failure`. CMake'da C++17; `uzcore` statik kutubxona; testlarda `-UNDEBUG`.
- [ ] **Step 2:** Test yozish (`assert` bilan oddiy `main`):
```cpp
const uint32_t apo[] = {0x27,0x60,0x2BB,0x2BC,0x2018,0x2019};
for (uint32_t a : apo) {
  assert(uz_match('o',a)==0xF6);  assert(uz_match('O',a)==0xD6);
  assert(uz_match('g',a)==0x11F); assert(uz_match('G',a)==0x11E);
}
assert(uz_match('s','h')==0x15F); assert(uz_match('S','h')==0x15E); assert(uz_match('S','H')==0x15E);
assert(uz_match('c','h')==0xE7);  assert(uz_match('C','h')==0xC7);  assert(uz_match('C','H')==0xC7);
assert(uz_match('s','H')==0);     assert(uz_match('c','H')==0);
assert(uz_match('a','h')==0);     assert(uz_match('o','h')==0);
```
- [ ] **Step 3:** Run: `./scripts/build.sh` — Expected: FAIL (`uz_match` yo'q).
- [ ] **Step 4:** `uz_match` ni yozish.
- [ ] **Step 5:** Run: `./scripts/build.sh` — Expected: `100% tests passed`.
- [ ] **Step 6:** `git add -A && git commit -m "feat: letter pair table and build setup"` (spec va reja ham kiradi).

### Task 2: Sessiya (tugmalar xatti-harakati)

**Files:** Modify: `core/uzcore.h`, `core/uzcore.cpp`, `core/test_uzcore.cpp`

**Interfaces — Produces:**
```c
typedef enum { UZ_KEY_CHAR, UZ_KEY_TAB, UZ_KEY_ESCAPE, UZ_KEY_BACKSPACE,
               UZ_KEY_MODIFIER, UZ_KEY_OTHER } uz_key_kind;
typedef enum { UZ_NONE, UZ_SHOW, UZ_HIDE, UZ_REPLACE } uz_action;
typedef struct {
  uz_action action;
  int consumed;          /* 1: tugma ilovaga uzatilmaydi */
  uint32_t typed[2];     /* SHOW/REPLACE: almashtiriladigan juftlik */
  uint32_t replacement;  /* SHOW/REPLACE: yangi harf */
} uz_result;
typedef struct uz_session uz_session;
uz_session *uz_session_new(void);
void uz_session_free(uz_session *);
uz_result uz_session_key(uz_session *, uz_key_kind, uint32_t codepoint, int command_modifier);
uz_result uz_session_reset(uz_session *);  /* HIDE, agar taklif ochiq bo'lsa */
```

Qoidalar: faqat oxirgi 2 belgi saqlanadi. `MODIFIER` hech narsani o'zgartirmaydi. `command_modifier` va `OTHER` buferni tozalaydi. `TAB` ochiq taklif bo'lsa `REPLACE`, consumed=1, bufer tozalanadi. `ESCAPE` ochiq taklif bo'lsa `HIDE`, consumed=1. `BACKSPACE` oxirgi belgini buferdan oladi va taklifni yopadi, consumed=0. Taklif yopiladigan har holda `HIDE`.

- [ ] **Step 1:** Testlar (`ch(c)` = `uz_session_key(s, UZ_KEY_CHAR, c, 0)`, `k(kind)` = codepoint 0; har test yangi sessiya):
```cpp
// taklif va Tab
ch('o'); r=ch('\''); assert(r.action==UZ_SHOW && !r.consumed && r.replacement==0xF6);
r=k(UZ_KEY_TAB); assert(r.action==UZ_REPLACE && r.consumed && r.typed[0]=='o' && r.typed[1]=='\'');
r=k(UZ_KEY_TAB); assert(r.action==UZ_NONE && !r.consumed);
// davom etib yozish
ch('s'); ch('h'); r=ch('a'); assert(r.action==UZ_HIDE && !r.consumed);
// Esc
ch('c'); ch('h'); r=k(UZ_KEY_ESCAPE); assert(r.action==UZ_HIDE && r.consumed);
assert(!k(UZ_KEY_TAB).consumed);
assert(!k(UZ_KEY_ESCAPE).consumed);
// Shift taklifga xalaqit bermaydi
ch('S'); k(UZ_KEY_MODIFIER); assert(ch('h').replacement==0x15E);
// Backspace bilan tuzatish
ch('s'); ch('x'); k(UZ_KEY_BACKSPACE); assert(ch('h').action==UZ_SHOW);
// Ctrl+tugma va reset buferni tozalaydi
ch('s'); uz_session_key(s,UZ_KEY_CHAR,'a',1); assert(ch('h').action==UZ_NONE);
ch('s'); uz_session_reset(s); assert(ch('h').action==UZ_NONE);
```
- [ ] **Step 2:** Run: `./scripts/build.sh` — Expected: FAIL.
- [ ] **Step 3:** Sessiya funksiyalarini yozish.
- [ ] **Step 4:** Run: `./scripts/build.sh` — Expected: PASS.
- [ ] **Step 5:** `git commit -am "feat: input session behaviour"`

### Task 3: IBus sinov moduli (spike) — oxirida to'xtash

**Files:** Create: `linux/main.cpp`, `linux/engine.cpp`, `linux/engine.h`, `docs/spike-linux.md`; Modify: `CMakeLists.txt`

**Interfaces — Produces:** `GType uz_engine_get_type(void);` va `build/ibus-engine-uzbek-new`. `--dev` argumenti komponentni ishlab turgan IBus'ga vaqtincha ro'yxatdan o'tkazadi (`ibus_bus_register_component`), tizimga hech narsa o'rnatilmaydi. `--ibus` argumentida `org.freedesktop.IBus.UzbekNew` nomini so'raydi.

- [ ] **Step 1:** `process_key_event` sessiyaga ulanadi. Qo'yib yuborish hodisalari (`IBUS_RELEASE_MASK`) e'tiborsiz. `ibus_keyval_to_unicode` bilan belgi olinadi. Command modifier: Control, Mod1, Super, Meta, Mod5. Taklif: auxiliary text `"ö   ⇥ Tab"`. Almashtirish: klientda `IBUS_CAP_SURROUNDING_TEXT` bo'lsa `ibus_engine_delete_surrounding_text(e,-2,2)`, aks holda `ibus_engine_forward_key_event` bilan 2 marta BackSpace (bosish va qo'yib yuborish); keyin `ibus_engine_commit_text`.
- [ ] **Step 2:** Run: `./scripts/build.sh && ./build/ibus-engine-uzbek-new --dev &` so'ng `ibus engine uzbek-new`. Expected: matn muharririda `sh` + Tab → `ş`. Qaytarish: `ibus engine xkb:us::eng`.
- [ ] **Step 3:** Foydalanuvchi bilan sinash: matn muharriri, Telegram, brauzer maydoni, LibreOffice. `docs/spike-linux.md` ga har biri uchun: surrounding text bormi, almashtirish to'g'rimi, oyna qayerda chiqdi, `reset` qachon keladi (logda faqat hodisa nomi, matn emas).
- [ ] **Step 4:** `git add -A && git commit -m "spike: ibus replacement behaviour"`
- [ ] **Step 5: TO'XTASH.** Natijani foydalanuvchiga ko'rsatish. Biror asosiy ilovada ishlamasa, preedit usuli sinaladi va 4-vazifa qayta yoziladi.

### Task 4: IBus modulini yakunlash

**Files:** Modify: `linux/engine.cpp`, `linux/engine.h`, `core/test_uzcore.cpp` yoki Create: `linux/test_policy.cpp`; Create: `linux/policy.h`

**Interfaces — Produces:**
```cpp
bool uz_enabled_for_purpose(unsigned purpose);               // IBusInputPurpose
bool uz_text_matches(const uint32_t *text, size_t cursor, const uint32_t typed[2]);
```

- [ ] **Step 1:** Testlar:
```cpp
assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_PASSWORD));
assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_PIN));
assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_TERMINAL));
assert(uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_FREE_FORM));
const uint32_t t[]={'a','s','h','b'}, p[]={'s','h'};
assert(uz_text_matches(t,3,p));
assert(!uz_text_matches(t,4,p));   // kursor ko'chgan
assert(!uz_text_matches(t,1,p));   // oldida 2 belgi yo'q
```
- [ ] **Step 2:** Run: `./scripts/build.sh` — Expected: FAIL.
- [ ] **Step 3:** Yozish va engine'ga ulash: `set_content_type` o'chirilgan turda barcha tugmalarni o'tkazadi; `focus_in`, `focus_out`, `reset`, `disable` sessiyani tozalaydi va oynani yopadi (spike'da `reset` ortiqcha kelishi aniqlansa, o'sha holatga moslanadi). Surrounding text bor va juftlik mos kelmasa yoki matn belgilangan bo'lsa, almashtirilmaydi va Tab ilovaga o'tadi.
- [ ] **Step 4:** Run: `./scripts/build.sh` — Expected: PASS.
- [ ] **Step 5:** Qo'lda: parol maydoni (taklif yo'q); sichqoncha bilan ko'chib Tab (matn o'chmaydi); juftlikdan keyin darhol Tab; belgilangan matn ustiga yozish; `s`, oyna almashtirish, `h` (taklif yo'q). Natijani `docs/spike-linux.md` ga yozish.
- [ ] **Step 6:** `git add -A && git commit -m "feat: ibus engine safety rules"`

### Task 5: O'rnatish va birinchi sozlash

**Files:** Create: `linux/uzbek-new.xml.in`, `linux/install.sh`, `linux/uninstall.sh`, `README.md`

**Interfaces — Consumes:** `build/ibus-engine-uzbek-new --ibus`.

- [ ] **Step 1:** `install.sh` har qadamdan oldin nima qilishini o'zbekcha aytadi va `[ha/yo'q]` so'raydi: (1) binarni `/usr/local/libexec/`, XML'ni `/usr/share/ibus/component/` ga `sudo` bilan nusxalash; (2) `ibus restart`; (3) `gsettings` orqali `org.gnome.desktop.input-sources sources` oxiriga `('ibus','uzbek-new')` qo'shish, mavjudlari saqlanadi. GNOME bo'lmasa qo'lda qo'shish yo'li chiqariladi. `uninstall.sh` teskarisini qiladi.
- [ ] **Step 2:** Run: `bash -n linux/install.sh linux/uninstall.sh` — Expected: chiqish yo'q.
- [ ] **Step 3:** Foydalanuvchi ruxsati bilan o'rnatish. Expected: Super+Space ro'yxatida yangi manba; `sh` + Tab → `ş`; o'chirgach manbalar avvalgi holida.
- [ ] **Step 4:** `README.md`: yig'ish, o'rnatish, o'chirish, Chrome/Electron uchun sinovda aniqlangan sozlamalar.
- [ ] **Step 5:** `git add -A && git commit -m "feat: linux installer"`
