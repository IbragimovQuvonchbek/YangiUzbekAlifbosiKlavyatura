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
