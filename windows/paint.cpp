#include "paint.h"

namespace {

int px(double value, double scale) { return static_cast<int>(value * scale + 0.5); }

void round_box(HDC dc, RECT r, int radius, COLORREF fill, COLORREF border) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ old_brush = SelectObject(dc, brush);
    HGDIOBJ old_pen = SelectObject(dc, pen);
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, old_brush);
    SelectObject(dc, old_pen);
    DeleteObject(brush);
    DeleteObject(pen);
}

void label(HDC dc, const wchar_t *text, RECT r, int height, int weight, COLORREF color) {
    HFONT font = CreateFontW(-height, 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                             CLEARTYPE_QUALITY, 0, L"Segoe UI");
    HGDIOBJ old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextW(dc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, old);
    DeleteObject(font);
}

}  // namespace

SIZE uz_popup_size(double scale) { return {px(164, scale), px(44, scale)}; }

// Oq karta: chapda ko'k kvadratda yangi harf, o'ngda bosiladigan tugma.
void uz_popup_paint(HDC dc, wchar_t letter, double scale) {
    const SIZE size = uz_popup_size(scale);
    const RECT card = {0, 0, size.cx, size.cy};
    round_box(dc, card, px(14, scale), RGB(255, 255, 255), RGB(208, 213, 224));

    const RECT badge = {px(6, scale), px(6, scale), px(38, scale), px(38, scale)};
    round_box(dc, badge, px(10, scale), RGB(37, 99, 235), RGB(37, 99, 235));
    const wchar_t text[2] = {letter, 0};
    RECT glyph = badge;
    glyph.bottom -= px(3, scale);
    label(dc, text, glyph, px(23, scale), FW_SEMIBOLD, RGB(255, 255, 255));

    const RECT key = {px(46, scale), px(10, scale), size.cx - px(8, scale), px(34, scale)};
    round_box(dc, key, px(8, scale), RGB(243, 244, 248), RGB(214, 218, 228));
    label(dc, L"\x21E7  o'ng Shift", key, px(13, scale), FW_NORMAL, RGB(55, 65, 81));
}
