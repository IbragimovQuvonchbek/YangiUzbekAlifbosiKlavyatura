#include "uzcore.h"

namespace {
bool is_apostrophe(uint32_t c) {
    return c == 0x27 || c == 0x60 || c == 0x2BB || c == 0x2BC || c == 0x2018 || c == 0x2019;
}
}  // namespace

uint32_t uz_match(uint32_t first, uint32_t second) {
    if (is_apostrophe(second)) {
        switch (first) {
            case 'o': return 0xF6;
            case 'O': return 0xD6;
            case 'g': return 0x11F;
            case 'G': return 0x11E;
        }
        return 0;
    }
    // Katta-kichiklik birinchi harfdan olinadi; sH va cH taklif bermaydi.
    if (second == 'h' || second == 'H') {
        switch (first) {
            case 's': return second == 'h' ? 0x15F : 0;
            case 'S': return 0x15E;
            case 'c': return second == 'h' ? 0xE7 : 0;
            case 'C': return 0xC7;
        }
    }
    return 0;
}

// Faqat oxirgi ikki belgi xotirada turadi.
struct uz_session {
    uint32_t prev = 0;
    uint32_t last = 0;

    uint32_t pending() const { return uz_match(prev, last); }
    void clear() { prev = last = 0; }

    uz_result suggestion(uz_action action) const {
        return {action, 0, {prev, last}, pending()};
    }
};

uz_session *uz_session_new(void) { return new uz_session(); }

void uz_session_free(uz_session *s) { delete s; }

uz_result uz_session_reset(uz_session *s) {
    uz_result r = {};
    if (s->pending()) r.action = UZ_HIDE;
    s->clear();
    return r;
}

uz_result uz_session_key(uz_session *s, uz_key_kind kind, uint32_t codepoint, int command_modifier) {
    if (kind == UZ_KEY_MODIFIER) return {};
    if (command_modifier) return uz_session_reset(s);

    const bool was_pending = s->pending() != 0;
    uz_result r = {};

    switch (kind) {
        case UZ_KEY_CHAR:
            s->prev = s->last;
            s->last = codepoint;
            if (s->pending()) return s->suggestion(UZ_SHOW);
            if (was_pending) r.action = UZ_HIDE;
            return r;
        case UZ_KEY_TAB:
            if (!was_pending) break;
            r = s->suggestion(UZ_REPLACE);
            r.consumed = 1;
            s->clear();
            return r;
        case UZ_KEY_ESCAPE:
            if (!was_pending) break;
            r = uz_session_reset(s);
            r.consumed = 1;
            return r;
        case UZ_KEY_BACKSPACE:
            s->last = s->prev;
            s->prev = 0;
            if (was_pending) r.action = UZ_HIDE;
            return r;
        default:
            break;
    }
    return uz_session_reset(s);
}
