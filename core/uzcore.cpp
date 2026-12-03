#include "uzcore.h"

#include <string>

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

// Oxirgi bir necha belgi xotirada turadi (o'chirishlarni hisobga olish uchun).
struct uz_session {
    static const size_t kHistory = 16;
    std::u32string history;
    uint32_t before = 0;  // ilova aytgan, kursor oldidagi belgi
    bool offered = false;
    uint32_t typed[2] = {0, 0};
    bool holding = false;  // o'ng Shift bosib turilibdi
    bool armed = false;    // u taklif ochiq paytda, yakka bosilgan
    uint64_t pressed_at = 0;

    void release_accept() { holding = armed = false; }

    void clear() {
        history.clear();
        before = 0;
        offered = false;
        release_accept();
    }

    // Oxirgi ikki belgi juftlik bo'lsa, taklifni ochadi.
    bool offer() {
        const size_t n = history.size();
        offered = n >= 2 && uz_match(history[n - 2], history[n - 1]) != 0;
        if (offered) {
            typed[0] = history[n - 2];
            typed[1] = history[n - 1];
        }
        return offered;
    }

    uz_result suggestion(uz_action action) const {
        return {action, 0, {typed[0], typed[1]}, uz_match(typed[0], typed[1])};
    }
};

uz_session *uz_session_new(void) { return new uz_session(); }

void uz_session_free(uz_session *s) { delete s; }

int uz_session_pending(const uz_session *s) { return s->offered; }

uz_result uz_session_reset(uz_session *s) {
    uz_result r = {};
    if (s->offered) r.action = UZ_HIDE;
    s->clear();
    return r;
}

void uz_session_set_before(uz_session *s, uint32_t codepoint) { s->before = codepoint; }

void uz_session_accept_down(uz_session *s, uint64_t time_ms) {
    if (s->holding) return;  // avtotakror
    s->holding = true;
    s->armed = s->offered;
    s->pressed_at = time_ms;
}

uz_result uz_session_accept_up(uz_session *s, uint64_t time_ms) {
    const bool tapped = s->armed && s->offered && time_ms - s->pressed_at <= 500;
    s->release_accept();
    if (!tapped) return {};
    const uz_result r = s->suggestion(UZ_REPLACE);
    s->clear();
    return r;
}

uz_result uz_session_key(uz_session *s, uz_key_kind kind, uint32_t codepoint, int command_modifier) {
    s->release_accept();  // boshqa tugma bosildi: Shift oddiy Shift sifatida ishlatilyapti
    if (kind == UZ_KEY_MODIFIER) return {};
    if (command_modifier) return uz_session_reset(s);

    const bool was_pending = s->offered;
    const uint32_t before = s->before;
    s->before = 0;
    uz_result r = {};

    switch (kind) {
        case UZ_KEY_CHAR: {
            std::u32string &h = s->history;
            const bool typed_pair = !h.empty() && uz_match(h.back(), codepoint);
            // Foydalanuvchi kursorni harf yoniga qaytargan bo'lishi mumkin.
            if (!typed_pair && before && uz_match(before, codepoint)) h.assign(1, before);
            h.push_back(codepoint);
            if (h.size() > uz_session::kHistory) h.erase(0, 1);
            if (s->offer()) return s->suggestion(UZ_SHOW);
            if (was_pending) r.action = UZ_HIDE;
            return r;
        }
        case UZ_KEY_ESCAPE:
            if (!was_pending) break;
            r = uz_session_reset(s);
            r.consumed = 1;
            return r;
        case UZ_KEY_BACKSPACE:
            if (!s->history.empty()) s->history.pop_back();
            s->offered = false;
            if (was_pending) r.action = UZ_HIDE;
            return r;
        default:
            break;
    }
    return uz_session_reset(s);
}
