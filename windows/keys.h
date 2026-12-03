#pragma once
#include <windows.h>
#include <wchar.h>
#include "uzcore.h"

// Virtual-key kodi va undan chiqqan belgi bo'yicha tugma turi.
uz_key_kind uz_vk_kind(unsigned vk, wchar_t ch);

// Matnni o'qishga ruxsat bermaydigan ilovalar (masalan, WPS) uchun yuboriladigan tugmalar.
void uz_fallback_inputs(uint32_t replacement, INPUT out[6]);

// Qabul qilish tugmasi: o'ng Shift (skan kodi lParam ichida).
bool uz_is_right_shift(unsigned vk, long info);

// Konsol oynalarida modul aralashmaydi: u yerda Tab buyruqni to'ldiradi.
bool uz_blocked_window_class(const wchar_t *name);
// Oddiy Windows matn maydoni parol rejimidami.
bool uz_is_password_edit(const wchar_t *class_name, long style);

// Bir klaviatura xabarini tanituvchi son: takror chaqiruvda bir xil, avtotakrorda har xil.
uint64_t uz_key_stamp(long info, long message_time);

// Navbatda hali ishlanmagan tugma bosilishi bormi (qo'yib yuborishlar hisobga olinmaydi).
bool uz_keydown_pending();

// Matnni tekshirmay o'chirish (zaxira yo'l) mumkinmi.
bool uz_fallback_allowed(const wchar_t *focus_class, bool keys_pending);

// TSF bitta bosish uchun OnTestKeyDown va OnKeyDown ni (ba'zan takroran yoki faqat bittasini)
// chaqiradi. Har bosish sessiyaga aynan bir marta berilishini ta'minlaydi.
struct UzKeyFlow {
    uz_session *s;
    bool fed = false;
    uint64_t fed_stamp = 0;

    // true: tugma ushlanadi, natija down'da olinadi (faqat ochiq taklifdagi Esc)
    bool test(uz_key_kind kind, uint32_t cp, bool cmd, uint64_t stamp, uz_result *out);
    bool down(uz_key_kind kind, uint32_t cp, bool cmd, uint64_t stamp, uz_result *out);
    void up() { fed = false; }
};
