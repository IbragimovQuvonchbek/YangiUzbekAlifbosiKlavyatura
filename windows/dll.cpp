#include "guids.h"
#include "service.h"

HINSTANCE g_module = nullptr;
long g_objects = 0;

namespace {

class Factory : public IClassFactory {
public:
    STDMETHODIMP QueryInterface(REFIID iid, void **out) override {
        if (iid == IID_IUnknown || iid == IID_IClassFactory) {
            *out = static_cast<IClassFactory *>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    // Statik obyekt: hisoblagich faqat DLL bandligini bildiradi.
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&g_objects) + 1; }
    STDMETHODIMP_(ULONG) Release() override { return InterlockedDecrement(&g_objects) + 1; }
    STDMETHODIMP CreateInstance(IUnknown *outer, REFIID iid, void **out) override {
        *out = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        IUnknown *service = uz_create_service();
        if (!service) return E_OUTOFMEMORY;
        const HRESULT hr = service->QueryInterface(iid, out);
        service->Release();
        return hr;
    }
    STDMETHODIMP LockServer(BOOL lock) override {
        lock ? InterlockedIncrement(&g_objects) : InterlockedDecrement(&g_objects);
        return S_OK;
    }
};

Factory g_factory;

}  // namespace

extern "C" BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) g_module = module;
    // Faqat DLL bo'shatilganda (jarayon yopilayotganda emas).
    if (reason == DLL_PROCESS_DETACH && !reserved) uz_popup_unregister();
    return TRUE;
}

STDAPI DllGetClassObject(REFCLSID clsid, REFIID iid, void **out) {
    if (clsid == CLSID_UzbekNew) return g_factory.QueryInterface(iid, out);
    *out = nullptr;
    return CLASS_E_CLASSNOTAVAILABLE;
}

STDAPI DllCanUnloadNow() { return g_objects == 0 ? S_OK : S_FALSE; }
