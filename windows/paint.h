#pragma once
#include <windows.h>

// Taklif oynasining ko'rinishi. scale: ekran DPI / 96.
SIZE uz_popup_size(double scale);
void uz_popup_paint(HDC dc, wchar_t letter, double scale);
