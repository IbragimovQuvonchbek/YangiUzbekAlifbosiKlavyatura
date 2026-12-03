#include <wchar.h>
#include "diag.h"
#include "service.h"

namespace {

const wchar_t kClass[] = L"UzbekNewSuggestion";
const int kWidth = 168, kHeight = 34;

LRESULT CALLBACK popup_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (message != WM_PAINT) return DefWindowProcW(window, message, wparam, lparam);

    PAINTSTRUCT paint;
    HDC dc = BeginPaint(window, &paint);
    RECT area;
    GetClientRect(window, &area);
    HBRUSH background = CreateSolidBrush(RGB(32, 36, 46));
    HBRUSH accent = CreateSolidBrush(RGB(0, 175, 255));
    FillRect(dc, &area, background);
    RECT stripe = {0, 0, 4, area.bottom};
    FillRect(dc, &stripe, accent);

    wchar_t text[32] = {};
    GetWindowTextW(window, text, 31);
    HFONT font = CreateFontW(-18, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                             CLEARTYPE_QUALITY, 0, L"Segoe UI");
    HGDIOBJ previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    DrawTextW(dc, text, -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dc, previous);
    DeleteObject(font);
    DeleteObject(accent);
    DeleteObject(background);
    EndPaint(window, &paint);
    return 0;
}

void register_class() {
    WNDCLASSEXW info = {};
    info.cbSize = sizeof(info);
    info.style = CS_DROPSHADOW;
    info.lpfnWndProc = popup_proc;
    info.hInstance = g_module;
    info.lpszClassName = kClass;
    RegisterClassExW(&info);  // allaqachon bor bo'lsa, xato bermasdan o'tamiz
}

bool system_caret(POINT *at) {
    GUITHREADINFO info = {};
    info.cbSize = sizeof(info);
    if (!GetGUIThreadInfo(GetCurrentThreadId(), &info) || !info.hwndCaret ||
        info.rcCaret.bottom <= info.rcCaret.top)
        return false;
    POINT point = {info.rcCaret.left, info.rcCaret.bottom + 4};
    if (!ClientToScreen(info.hwndCaret, &point)) return false;
    *at = point;
    return true;
}

// Kursor joyi noma'lum bo'lsa: faol oynaning pastki qismi.
POINT place(ITfContext *context, TfClientId client) {
    POINT at = {0, 0};
    RECT rect;
    const bool caret = uz_caret_rect(context, client, &rect);
    UZ_LOG("popup: caret=%d", caret);
    if (caret) {
        at.x = rect.left;
        at.y = rect.bottom + 4;
    } else if (system_caret(&at)) {
    } else if (GetWindowRect(GetForegroundWindow(), &rect)) {
        at.x = (rect.left + rect.right - kWidth) / 2;
        at.y = rect.bottom - kHeight - 24;
    }
    MONITORINFO monitor = {};
    monitor.cbSize = sizeof(monitor);
    if (GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &monitor)) {
        const RECT &work = monitor.rcWork;
        if (at.x + kWidth > work.right) at.x = work.right - kWidth;
        if (at.x < work.left) at.x = work.left;
        if (at.y + kHeight > work.bottom) at.y -= kHeight + 28;  // satr ustiga
        if (at.y < work.top) at.y = work.top;
    }
    return at;
}

}  // namespace

void UzPopup::show(ITfContext *context, TfClientId client, uint32_t replacement) {
    if (!window_ || !IsWindow(window_)) {
        register_class();
        window_ = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClass, L"",
                                  WS_POPUP, 0, 0, kWidth, kHeight, nullptr, nullptr, g_module,
                                  nullptr);
        if (!window_) {
            UZ_LOG("popup: create failed err=%lu", GetLastError());
            return;
        }
    }
    wchar_t text[32];
    _snwprintf(text, 31, L"%lc   \x21E7 o'ng Shift", static_cast<wint_t>(replacement));
    text[31] = 0;
    SetWindowTextW(window_, text);
    const POINT at = place(context, client);
    SetWindowPos(window_, HWND_TOPMOST, at.x, at.y, kWidth, kHeight,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    UZ_LOG("popup: x=%ld y=%ld visible=%d", at.x, at.y, IsWindowVisible(window_));
    InvalidateRect(window_, nullptr, TRUE);
    UpdateWindow(window_);
}

void UzPopup::hide() {
    if (window_ && IsWindow(window_)) ShowWindow(window_, SW_HIDE);
}

UzPopup::~UzPopup() {
    if (window_ && IsWindow(window_)) DestroyWindow(window_);
}

void uz_popup_unregister() { UnregisterClassW(kClass, g_module); }
