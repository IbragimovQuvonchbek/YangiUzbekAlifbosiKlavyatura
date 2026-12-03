#include <windows.h>
#include <cassert>
#include "keys.h"

int main() {
    // Shift'ning qo'yib yuborilishi navbatda tursa ham zaxira yo'l to'silmaydi;
    // faqat keyingi bosish to'sadi.
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // navbatni yaratadi
    assert(!uz_keydown_pending());
    PostThreadMessageW(GetCurrentThreadId(), WM_KEYUP, VK_SHIFT, 0);
    assert(!uz_keydown_pending());
    PostThreadMessageW(GetCurrentThreadId(), WM_KEYDOWN, 'A', 0);
    assert(uz_keydown_pending());
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {}
    assert(!uz_keydown_pending());

    // bir xabarning takror chaqiruvi bir xil, avtotakrorning keyingi bosishi boshqa
    assert(uz_key_stamp(0x40100001, 500) == uz_key_stamp(0x40100001, 500));
    assert(uz_key_stamp(0x40100001, 500) != uz_key_stamp(0x40100001, 533));
    // zaxira o'chirish: navbatda tugma kutib turgan yoki ro'yxat oynasi bo'lsa mumkin emas
    assert(uz_fallback_allowed(L"KsoViewWnd", false));
    assert(!uz_fallback_allowed(L"KsoViewWnd", true));
    assert(!uz_fallback_allowed(L"SysListView32", false));
    assert(!uz_fallback_allowed(L"SysTreeView32", false));

    // matn bermaydigan ilova uchun: 2 ta Backspace, keyin yangi harf
    INPUT in[6];
    uz_fallback_inputs(0x15F, in);
    for (int i = 0; i < 6; i++) assert(in[i].type == INPUT_KEYBOARD);
    for (int i = 0; i < 4; i++) {
        assert(in[i].ki.wVk == VK_BACK);
        assert(((in[i].ki.dwFlags & KEYEVENTF_KEYUP) != 0) == (i % 2 == 1));
    }
    assert(in[4].ki.wScan == 0x15F && in[4].ki.dwFlags == KEYEVENTF_UNICODE);
    assert(in[5].ki.wScan == 0x15F && in[5].ki.dwFlags == (KEYEVENTF_UNICODE | KEYEVENTF_KEYUP));

    assert(uz_blocked_window_class(L"ConsoleWindowClass"));
    assert(uz_blocked_window_class(L"CASCADIA_HOSTING_WINDOW_CLASS"));
    assert(!uz_blocked_window_class(L"Notepad"));
    assert(uz_is_password_edit(L"Edit", ES_PASSWORD));
    assert(uz_is_password_edit(L"WindowsForms10.EDIT.app.0", ES_PASSWORD));
    assert(!uz_is_password_edit(L"Edit", 0));
    assert(!uz_is_password_edit(L"Button", ES_PASSWORD));  // boshqa turda bit ma'nosi boshqa

    assert(uz_vk_kind(VK_TAB, L'\t') == UZ_KEY_OTHER);
    assert(uz_is_right_shift(VK_SHIFT, 0x36 << 16));
    assert(!uz_is_right_shift(VK_SHIFT, 0x2A << 16));  // chap Shift
    assert(!uz_is_right_shift(VK_CONTROL, 0x36 << 16));
    assert(uz_vk_kind(VK_ESCAPE, 27) == UZ_KEY_ESCAPE);
    assert(uz_vk_kind(VK_BACK, 8) == UZ_KEY_BACKSPACE);
    assert(uz_vk_kind(VK_SHIFT, 0) == UZ_KEY_MODIFIER);
    assert(uz_vk_kind(VK_CAPITAL, 0) == UZ_KEY_MODIFIER);
    assert(uz_vk_kind(VK_CONTROL, 0) == UZ_KEY_MODIFIER);
    assert(uz_vk_kind(VK_LEFT, 0) == UZ_KEY_OTHER);
    assert(uz_vk_kind(VK_RETURN, L'\r') == UZ_KEY_OTHER);
    assert(uz_vk_kind('S', L's') == UZ_KEY_CHAR);

    uz_session *s = uz_session_new();
    UzKeyFlow flow{s};
    uz_result r = {};
    // test ikki marta chaqirilsa ham belgi bir marta kiradi
    assert(!flow.test(UZ_KEY_CHAR, 's', false, 1, &r));
    assert(!flow.test(UZ_KEY_CHAR, 's', false, 1, &r));
    flow.up();
    assert(!flow.test(UZ_KEY_CHAR, 'h', false, 2, &r) && r.action == UZ_SHOW);
    assert(!flow.test(UZ_KEY_CHAR, 'h', false, 2, &r));
    assert(!flow.down(UZ_KEY_CHAR, 'h', false, 2, &r) && r.action == UZ_NONE);
    flow.up();
    assert(uz_session_pending(s));
    // Esc ushlanadi, lekin faqat down'da bajariladi
    assert(flow.test(UZ_KEY_ESCAPE, 0, false, 3, &r) && r.action == UZ_NONE);
    assert(uz_session_pending(s));
    assert(flow.down(UZ_KEY_ESCAPE, 0, false, 3, &r) && r.action == UZ_HIDE);
    assert(!uz_session_pending(s));
    flow.up();
    // down test'siz chaqirilsa ham belgi kiradi; up'dan keyin bir xil stamp yangi bosish
    flow.down(UZ_KEY_CHAR, 'c', false, 4, &r);
    flow.up();
    flow.down(UZ_KEY_CHAR, 'h', false, 4, &r);
    assert(r.action == UZ_SHOW);
    flow.up();
    // Ctrl+Esc ushlanmaydi
    assert(!flow.test(UZ_KEY_ESCAPE, 0, true, 5, &r) && !uz_session_pending(s));
    uz_session_free(s);
}
