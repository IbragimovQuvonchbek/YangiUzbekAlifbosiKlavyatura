#pragma once
#include <windows.h>
#include <msctf.h>
#include "uzcore.h"

extern HINSTANCE g_module;
extern long g_objects;  // DLL ni bo'shatish mumkinligini bilish uchun

IUnknown *uz_create_service();

// text.cpp: sinxron edit session orqali. false: ilova qo'llamaydi yoki matn mos emas.
bool uz_read_before(ITfContext *context, TfClientId client, wchar_t *out);
bool uz_replace(ITfContext *context, TfClientId client, const uint32_t typed[2],
                uint32_t replacement);
