#pragma once
#include <wchar.h>
#include "uzcore.h"

// Virtual-key kodi va undan chiqqan belgi bo'yicha tugma turi.
uz_key_kind uz_vk_kind(unsigned vk, wchar_t ch);

// TSF bitta bosish uchun OnTestKeyDown va OnKeyDown ni (ba'zan takroran yoki faqat bittasini)
// chaqiradi. Har bosish sessiyaga aynan bir marta berilishini ta'minlaydi.
struct UzKeyFlow {
    uz_session *s;
    bool fed = false;
    unsigned fed_stamp = 0;

    // true: tugma ushlanadi, natija down'da olinadi
    bool test(uz_key_kind kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out);
    bool down(uz_key_kind kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out);
    void up() { fed = false; }
};
