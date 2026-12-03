#include <windows.h>
#include <wchar.h>
#include <wctype.h>
#include "keys.h"

uz_key_kind uz_vk_kind(unsigned vk, wchar_t ch) {
    switch (vk) {
        case VK_ESCAPE: return UZ_KEY_ESCAPE;
        case VK_BACK: return UZ_KEY_BACKSPACE;
        case VK_SHIFT: case VK_LSHIFT: case VK_RSHIFT:
        case VK_CONTROL: case VK_LCONTROL: case VK_RCONTROL:
        case VK_MENU: case VK_LMENU: case VK_RMENU:
        case VK_LWIN: case VK_RWIN:
        case VK_CAPITAL: case VK_NUMLOCK:
            return UZ_KEY_MODIFIER;
    }
    return ch >= 0x20 && ch != 0x7f ? UZ_KEY_CHAR : UZ_KEY_OTHER;
}

bool UzKeyFlow::test(uz_key_kind kind, uint32_t cp, bool cmd, uint64_t stamp, uz_result *out) {
    *out = {};
    if (!cmd && kind == UZ_KEY_ESCAPE && uz_session_pending(s)) return true;
    if (fed && fed_stamp == stamp) return false;
    *out = uz_session_key(s, kind, cp, cmd);
    fed = true;
    fed_stamp = stamp;
    return false;
}

bool UzKeyFlow::down(uz_key_kind kind, uint32_t cp, bool cmd, uint64_t stamp, uz_result *out) {
    *out = {};
    if (fed && fed_stamp == stamp) return false;
    *out = uz_session_key(s, kind, cp, cmd);
    fed = true;
    fed_stamp = stamp;
    return out->consumed != 0;
}

bool uz_blocked_window_class(const wchar_t *name) {
    return !wcscmp(name, L"ConsoleWindowClass") || !wcscmp(name, L"CASCADIA_HOSTING_WINDOW_CLASS");
}

bool uz_is_password_edit(const wchar_t *class_name, long style) {
    wchar_t upper[128] = {};
    for (int i = 0; i < 127 && class_name[i]; i++) upper[i] = towupper(class_name[i]);
    return wcsstr(upper, L"EDIT") && (style & ES_PASSWORD);
}

bool uz_is_right_shift(unsigned vk, long info) {
    return (vk == VK_SHIFT && ((info >> 16) & 0xff) == 0x36) || vk == VK_RSHIFT;
}

void uz_fallback_inputs(uint32_t replacement, INPUT out[6]) {
    for (int i = 0; i < 6; i++) {
        out[i] = INPUT();
        out[i].type = INPUT_KEYBOARD;
        const bool up = i % 2 == 1;
        if (i < 4) {
            out[i].ki.wVk = VK_BACK;
            out[i].ki.wScan = 0x0E;
            out[i].ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
        } else {
            out[i].ki.wScan = static_cast<WORD>(replacement);
            out[i].ki.dwFlags = KEYEVENTF_UNICODE | (up ? KEYEVENTF_KEYUP : 0);
        }
    }
}

uint64_t uz_key_stamp(long info, long message_time) {
    return (static_cast<uint64_t>(static_cast<uint32_t>(message_time)) << 32) |
           static_cast<uint32_t>(info);
}

bool uz_fallback_allowed(const wchar_t *focus_class, bool keys_pending) {
    // Navbatdagi tugma Backspace'dan oldin yetib borsa, boshqa harf o'chadi.
    // Ro'yxat va daraxt oynalarida Backspace orqaga qaytaradi.
    return !keys_pending && wcscmp(focus_class, L"SysListView32") &&
           wcscmp(focus_class, L"SysTreeView32");
}

bool uz_keydown_pending() {
    MSG msg;
    return PeekMessageW(&msg, nullptr, WM_KEYDOWN, WM_KEYDOWN, PM_NOREMOVE | PM_NOYIELD) != 0;
}
