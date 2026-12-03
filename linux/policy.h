#pragma once
#include <ibus.h>
#include <stddef.h>
#include <stdint.h>

// Parol, PIN va terminal maydonlarida modul aralashmaydi.
inline bool uz_enabled_for_purpose(unsigned purpose) {
    return purpose != IBUS_INPUT_PURPOSE_PASSWORD && purpose != IBUS_INPUT_PURPOSE_PIN &&
           purpose != IBUS_INPUT_PURPOSE_TERMINAL;
}

// Kursor oldida aynan shu juftlik turibdimi. cursor matn uzunligidan oshmasligi kerak.
inline bool uz_text_matches(const uint32_t *text, size_t cursor, const uint32_t typed[2]) {
    return cursor >= 2 && text[cursor - 2] == typed[0] && text[cursor - 1] == typed[1];
}
