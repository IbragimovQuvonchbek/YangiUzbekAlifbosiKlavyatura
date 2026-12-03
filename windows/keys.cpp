#include <windows.h>
#include "keys.h"

uz_key_kind uz_vk_kind(unsigned vk, wchar_t ch) {
    switch (vk) {
        case VK_TAB: return UZ_KEY_TAB;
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

bool UzKeyFlow::test(uz_key_kind kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out) {
    *out = {};
    if (!cmd && (kind == UZ_KEY_TAB || kind == UZ_KEY_ESCAPE) && uz_session_pending(s)) return true;
    if (fed && fed_stamp == stamp) return false;
    *out = uz_session_key(s, kind, cp, cmd);
    fed = true;
    fed_stamp = stamp;
    return false;
}

bool UzKeyFlow::down(uz_key_kind kind, uint32_t cp, bool cmd, unsigned stamp, uz_result *out) {
    *out = {};
    if (fed && fed_stamp == stamp) return false;
    *out = uz_session_key(s, kind, cp, cmd);
    fed = true;
    fed_stamp = stamp;
    return out->consumed != 0;
}
