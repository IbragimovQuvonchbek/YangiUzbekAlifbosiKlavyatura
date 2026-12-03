#include <cassert>
#include "uzcore.h"

static void test_pairs() {
    const uint32_t apo[] = {0x27, 0x60, 0x2BB, 0x2BC, 0x2018, 0x2019};
    for (uint32_t a : apo) {
        assert(uz_match('o', a) == 0xF6);
        assert(uz_match('O', a) == 0xD6);
        assert(uz_match('g', a) == 0x11F);
        assert(uz_match('G', a) == 0x11E);
    }
    assert(uz_match('s', 'h') == 0x15F);
    assert(uz_match('S', 'h') == 0x15E);
    assert(uz_match('S', 'H') == 0x15E);
    assert(uz_match('c', 'h') == 0xE7);
    assert(uz_match('C', 'h') == 0xC7);
    assert(uz_match('C', 'H') == 0xC7);
    assert(uz_match('s', 'H') == 0);
    assert(uz_match('c', 'H') == 0);
    assert(uz_match('a', 'h') == 0);
    assert(uz_match('o', 'h') == 0);
}

int main() {
    test_pairs();
}
