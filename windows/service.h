#pragma once
#include <windows.h>
#include <msctf.h>
#include "uzcore.h"

extern HINSTANCE g_module;
extern long g_objects;  // DLL ni bo'shatish mumkinligini bilish uchun

IUnknown *uz_create_service();

// text.cpp
bool uz_has_password_scope(ITfContext *context, TfClientId client);
bool uz_caret_rect(ITfContext *context, TfClientId client, RECT *out);

// popup.cpp: kursor yonidagi "ş   ⇥ Tab" oynasi.
class UzPopup {
public:
    ~UzPopup();
    void show(ITfContext *context, TfClientId client, uint32_t replacement);
    void hide();

private:
    HWND window_ = nullptr;
};
void uz_popup_unregister();

// text.cpp: sinxron edit session orqali. false: ilova qo'llamaydi yoki matn mos emas.
bool uz_read_before(ITfContext *context, TfClientId client, wchar_t *out);
// Unsupported: ilova matnni bermaydi. Mismatch: matn belgilangan yoki juftlik boshqa.
enum class UzReplace { Done, Mismatch, Unsupported };
UzReplace uz_replace(ITfContext *context, TfClientId client, const uint32_t typed[2],
                     uint32_t replacement);
