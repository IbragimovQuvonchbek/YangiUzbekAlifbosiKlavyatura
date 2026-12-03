#include <wchar.h>
#include "diag.h"
#include "paint.h"
#include "service.h"

namespace {

// Masshtabni bilmaydigan ilovada Windows oynani cho'zib xiralashtiradi. Windows 10 1607+
// da oyna o'zini DPI'dan xabardor deb yaratadi; eski tizimlarda hech narsa o'zgarmaydi.
struct SharpScope {
    typedef HANDLE(WINAPI *Setter)(HANDLE);
    Setter set = nullptr;
    HANDLE previous = nullptr;
    SharpScope() {
        const FARPROC found = GetProcAddress(GetModuleHandleW(L"user32.dll"),
                                             "SetThreadDpiAwarenessContext");
        set = reinterpret_cast<Setter>(reinterpret_cast<void *>(found));
        if (set) previous = set(reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-2)));
    }
    ~SharpScope() {
        if (set && previous) set(previous);
    }
};

const wchar_t kClass[] = L"UzbekNewSuggestion";
double screen_scale() {
    HDC screen = GetDC(nullptr);
    const int dpi = screen ? GetDeviceCaps(screen, LOGPIXELSY) : 96;
    if (screen) ReleaseDC(nullptr, screen);
    return dpi / 96.0;
}

LRESULT CALLBACK popup_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (message != WM_PAINT) return DefWindowProcW(window, message, wparam, lparam);

    const SharpScope sharp;
    PAINTSTRUCT paint;
    HDC dc = BeginPaint(window, &paint);
    wchar_t text[2] = {};
    GetWindowTextW(window, text, 2);
    uz_popup_paint(dc, text[0], screen_scale());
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
POINT place(ITfContext *context, TfClientId client, SIZE size) {
    POINT at = {0, 0};
    RECT rect;
    const bool caret = uz_caret_rect(context, client, &rect);
    UZ_LOG("popup: caret=%d", caret);
    if (caret) {
        at.x = rect.left;
        at.y = rect.bottom + 4;
    } else if (system_caret(&at)) {
    } else if (GetWindowRect(GetForegroundWindow(), &rect)) {
        at.x = (rect.left + rect.right - size.cx) / 2;
        at.y = rect.bottom - size.cy - 24;
    }
    MONITORINFO monitor = {};
    monitor.cbSize = sizeof(monitor);
    if (GetMonitorInfoW(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &monitor)) {
        const RECT &work = monitor.rcWork;
        if (at.x + size.cx > work.right) at.x = work.right - size.cx;
        if (at.x < work.left) at.x = work.left;
        if (at.y + size.cy > work.bottom) at.y -= size.cy + 28;  // satr ustiga
        if (at.y < work.top) at.y = work.top;
    }
    return at;
}

}  // namespace

void UzPopup::show(ITfContext *context, TfClientId client, uint32_t replacement) {
    const SharpScope sharp;
    const double scale = screen_scale();
    const SIZE size = uz_popup_size(scale);
    if (!window_ || !IsWindow(window_)) {
        register_class();
        window_ = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClass, L"",
                                  WS_POPUP, 0, 0, size.cx, size.cy, nullptr, nullptr, g_module,
                                  nullptr);
        if (!window_) {
            UZ_LOG("popup: create failed err=%lu", GetLastError());
            return;
        }
    }
    const wchar_t text[2] = {static_cast<wchar_t>(replacement), 0};
    SetWindowTextW(window_, text);
    const POINT at = place(context, client, size);
    SetWindowPos(window_, HWND_TOPMOST, at.x, at.y, size.cx, size.cy,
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
