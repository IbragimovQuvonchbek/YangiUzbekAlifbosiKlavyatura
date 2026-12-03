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

struct T {
    uz_session *s = uz_session_new();
    ~T() { uz_session_free(s); }
    uz_result ch(uint32_t c) { return uz_session_key(s, UZ_KEY_CHAR, c, 0); }
    uz_result k(uz_key_kind kind) { return uz_session_key(s, kind, 0, 0); }
};

static void test_tab_replaces_once() {
    T t;
    t.ch('o');
    uz_result r = t.ch('\'');
    assert(r.action == UZ_SHOW && !r.consumed && r.replacement == 0xF6);
    r = t.k(UZ_KEY_TAB);
    assert(r.action == UZ_REPLACE && r.consumed && r.typed[0] == 'o' && r.typed[1] == '\'');
    assert(r.replacement == 0xF6);
    r = t.k(UZ_KEY_TAB);
    assert(r.action == UZ_NONE && !r.consumed);
}

static void test_keep_typing_hides() {
    T t;
    t.ch('s'); t.ch('h');
    uz_result r = t.ch('a');
    assert(r.action == UZ_HIDE && !r.consumed);
    assert(!t.k(UZ_KEY_TAB).consumed);
}

static void test_escape() {
    T t;
    t.ch('c'); t.ch('h');
    uz_result r = t.k(UZ_KEY_ESCAPE);
    assert(r.action == UZ_HIDE && r.consumed);
    assert(!t.k(UZ_KEY_TAB).consumed);
    assert(!t.k(UZ_KEY_ESCAPE).consumed);
}

static void test_shift_between_letters() {
    T t;
    t.ch('S'); t.k(UZ_KEY_MODIFIER);
    assert(t.ch('h').replacement == 0x15E);
    assert(t.k(UZ_KEY_MODIFIER).action == UZ_NONE);
    assert(t.k(UZ_KEY_TAB).action == UZ_REPLACE);
}

static void test_backspace_correction() {
    T t;
    t.ch('s'); t.ch('x'); t.k(UZ_KEY_BACKSPACE);
    assert(t.ch('h').action == UZ_SHOW);
    uz_result r = t.k(UZ_KEY_BACKSPACE);
    assert(r.action == UZ_HIDE && !r.consumed);
}

static void test_clearing() {
    { T t; t.ch('s'); uz_session_key(t.s, UZ_KEY_CHAR, 'a', 1); assert(t.ch('h').action == UZ_NONE); }
    { T t; t.ch('s'); t.k(UZ_KEY_OTHER); assert(t.ch('h').action == UZ_NONE); }
    { T t; t.ch('s'); uz_session_reset(t.s); assert(t.ch('h').action == UZ_NONE); }
    { T t; t.ch('s'); t.ch('h'); assert(uz_session_reset(t.s).action == UZ_HIDE);
      assert(!t.k(UZ_KEY_TAB).consumed); }
}

static void test_many_backspaces() {
    T t;
    t.ch('o'); t.ch('x'); t.ch('y'); t.ch('z');
    for (int i = 0; i < 3; i++) t.k(UZ_KEY_BACKSPACE);
    assert(t.ch('\'').replacement == 0xF6);
}

static void test_letter_before_cursor() {
    { T t; uz_session_set_before(t.s, 'o');
      uz_result r = t.ch('\'');
      assert(r.action == UZ_SHOW && r.typed[0] == 'o' && r.replacement == 0xF6);
      assert(t.k(UZ_KEY_TAB).action == UZ_REPLACE); }
    { T t; t.ch('a'); uz_session_set_before(t.s, 'S'); assert(t.ch('h').replacement == 0x15E); }
    // faqat keyingi bitta belgiga amal qiladi
    { T t; uz_session_set_before(t.s, 's'); t.ch('a'); t.k(UZ_KEY_OTHER);
      assert(t.ch('h').action == UZ_NONE); }
    // ilova eskirgan matn bersa ham, hozirgina yozilgan juftlik yo'qolmaydi
    { T t; t.ch('s'); uz_session_set_before(t.s, 'a'); assert(t.ch('h').action == UZ_SHOW); }
}

int main() {
    test_pairs();
    test_tab_replaces_once();
    test_keep_typing_hides();
    test_escape();
    test_shift_between_letters();
    test_backspace_correction();
    test_clearing();
    test_many_backspaces();
    test_letter_before_cursor();
}
