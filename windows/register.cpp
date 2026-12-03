#include <stdio.h>
#include <wchar.h>
#include "guids.h"
#include "service.h"

namespace {

const wchar_t kName[] = L"O'zbek (yangi)";
const HKL kUsLayout = reinterpret_cast<HKL>(static_cast<ULONG_PTR>(0x04090409));

void clsid_key(wchar_t *out, size_t size) {
    wchar_t id[64] = {};
    StringFromGUID2(CLSID_UzbekNew, id, 64);
    _snwprintf(out, size - 1, L"CLSID\\%ls", id);
    out[size - 1] = 0;
}

bool set_string(HKEY key, const wchar_t *name, const wchar_t *value) {
    return RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE *>(value),
                          (wcslen(value) + 1) * sizeof(wchar_t)) == ERROR_SUCCESS;
}

bool register_com() {
    wchar_t path[MAX_PATH] = {}, base[128], sub[160];
    const DWORD n = GetModuleFileNameW(g_module, path, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return false;
    clsid_key(base, 128);
    _snwprintf(sub, 159, L"%ls\\InprocServer32", base);
    sub[159] = 0;
    HKEY key;
    if (RegCreateKeyExW(HKEY_CLASSES_ROOT, sub, 0, nullptr, 0, KEY_WRITE, nullptr, &key,
                        nullptr) != ERROR_SUCCESS)
        return false;
    const bool ok = set_string(key, nullptr, path) && set_string(key, L"ThreadingModel", L"Apartment");
    RegCloseKey(key);
    return ok;
}

void unregister_com() {
    wchar_t base[128], sub[160];
    clsid_key(base, 128);
    _snwprintf(sub, 159, L"%ls\\InprocServer32", base);
    sub[159] = 0;
    RegDeleteKeyW(HKEY_CLASSES_ROOT, sub);
    RegDeleteKeyW(HKEY_CLASSES_ROOT, base);
}

HRESULT register_profile() {
    ITfInputProcessorProfiles *profiles = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_TF_InputProcessorProfiles, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_ITfInputProcessorProfiles, (void **)&profiles);
    if (FAILED(hr)) return hr;
    hr = profiles->Register(CLSID_UzbekNew);
    if (SUCCEEDED(hr))
        hr = profiles->AddLanguageProfile(CLSID_UzbekNew, kUzbekLangId, GUID_UzbekNewProfile,
                                          kName, wcslen(kName), nullptr, 0, 0);
    // Qo'shimcha sozlama: bajarilmasa ham modul ishlaydi (masalan, Wine'da yo'q).
    if (SUCCEEDED(hr))
        profiles->SubstituteKeyboardLayout(CLSID_UzbekNew, kUzbekLangId, GUID_UzbekNewProfile,
                                           kUsLayout);
    profiles->Release();
    if (FAILED(hr)) return hr;

    ITfCategoryMgr *categories = nullptr;
    hr = CoCreateInstance(CLSID_TF_CategoryMgr, nullptr, CLSCTX_INPROC_SERVER, IID_ITfCategoryMgr,
                          (void **)&categories);
    if (FAILED(hr)) return hr;
    hr = categories->RegisterCategory(CLSID_UzbekNew, GUID_TFCAT_TIP_KEYBOARD, CLSID_UzbekNew);
    categories->Release();
    return hr;
}

void unregister_profile() {
    ITfCategoryMgr *categories = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_TF_CategoryMgr, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_ITfCategoryMgr, (void **)&categories))) {
        categories->UnregisterCategory(CLSID_UzbekNew, GUID_TFCAT_TIP_KEYBOARD, CLSID_UzbekNew);
        categories->Release();
    }
    ITfInputProcessorProfiles *profiles = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_TF_InputProcessorProfiles, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_ITfInputProcessorProfiles, (void **)&profiles))) {
        profiles->Unregister(CLSID_UzbekNew);
        profiles->Release();
    }
}

}  // namespace

STDAPI DllRegisterServer() {
    const HRESULT init = CoInitialize(nullptr);
    HRESULT hr = register_com() ? register_profile() : E_FAIL;
    if (FAILED(hr)) {
        unregister_profile();
        unregister_com();
    }
    if (SUCCEEDED(init)) CoUninitialize();
    return hr;
}

STDAPI DllUnregisterServer() {
    const HRESULT init = CoInitialize(nullptr);
    unregister_profile();
    unregister_com();
    if (SUCCEEDED(init)) CoUninitialize();
    return S_OK;
}
