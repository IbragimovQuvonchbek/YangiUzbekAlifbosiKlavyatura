#include <new>
#include "diag.h"
#include "keys.h"
#include "service.h"

namespace {

// Parol maydoni, konsol yoki klaviatura o'chirilgan joyda modul aralashmaydi.
bool blocked(ITfContext *context, TfClientId client) {
    const HWND focus = GetFocus();
    wchar_t name[128] = {};
    if (focus && GetClassNameW(focus, name, 127) &&
        (uz_blocked_window_class(name) ||
         uz_is_password_edit(name, GetWindowLongW(focus, GWL_STYLE))))
    {
        UZ_LOG("blocked: focus window");
        return true;
    }
    wchar_t top[128] = {};
    if (GetClassNameW(GetForegroundWindow(), top, 127) && uz_blocked_window_class(top)) {
        UZ_LOG("blocked: console");
        return true;
    }

    ITfCompartmentMgr *manager = nullptr;
    bool disabled = false;
    if (SUCCEEDED(context->QueryInterface(IID_ITfCompartmentMgr, (void **)&manager))) {
        ITfCompartment *compartment = nullptr;
        if (SUCCEEDED(manager->GetCompartment(GUID_COMPARTMENT_KEYBOARD_DISABLED, &compartment))) {
            VARIANT value;
            VariantInit(&value);
            disabled = compartment->GetValue(&value) == S_OK && value.vt == VT_I4 && value.lVal;
            VariantClear(&value);
            compartment->Release();
        }
        manager->Release();
    }
    const bool password = uz_has_password_scope(context, client);
    if (disabled || password) UZ_LOG("blocked: disabled=%d password=%d", disabled, password);
    return disabled || password;
}

// Sichqoncha bosilganini sezish: kursor ko'chgan bo'lishi mumkin, taklif eskiradi.
long g_clicks = 0;

LRESULT CALLBACK mouse_hook(int code, WPARAM message, LPARAM data) {
    if (code >= 0 && (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN ||
                      message == WM_MBUTTONDOWN || message == WM_NCLBUTTONDOWN))
        InterlockedIncrement(&g_clicks);
    return CallNextHookEx(nullptr, code, message, data);
}

class Service final : public ITfTextInputProcessor,
                public ITfKeyEventSink,
                public ITfThreadMgrEventSink {
public:
    Service() : session_(uz_session_new()), flow_{session_} { InterlockedIncrement(&g_objects); }

    STDMETHODIMP QueryInterface(REFIID iid, void **out) override {
        if (iid == IID_IUnknown || iid == IID_ITfTextInputProcessor)
            *out = static_cast<ITfTextInputProcessor *>(this);
        else if (iid == IID_ITfKeyEventSink)
            *out = static_cast<ITfKeyEventSink *>(this);
        else if (iid == IID_ITfThreadMgrEventSink)
            *out = static_cast<ITfThreadMgrEventSink *>(this);
        else {
            *out = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const long left = InterlockedDecrement(&refs_);
        if (!left) delete this;
        return left;
    }

    // ITfTextInputProcessor
    STDMETHODIMP Activate(ITfThreadMgr *manager, TfClientId client) override {
        manager_ = manager;
        manager_->AddRef();
        client_ = client;
        // Faqat shu oqim xabarlari; boshqa dasturlarga tegmaydi.
        mouse_ = SetWindowsHookExW(WH_MOUSE, mouse_hook, g_module, GetCurrentThreadId());
        ITfKeystrokeMgr *keys = nullptr;
        if (FAILED(manager_->QueryInterface(IID_ITfKeystrokeMgr, (void **)&keys))) return E_FAIL;
        const HRESULT hr = keys->AdviseKeyEventSink(client_, this, TRUE);
        keys->Release();
        ITfSource *source = nullptr;
        if (SUCCEEDED(manager_->QueryInterface(IID_ITfSource, (void **)&source))) {
            source->AdviseSink(IID_ITfThreadMgrEventSink,
                               static_cast<ITfThreadMgrEventSink *>(this), &cookie_);
            source->Release();
        }
        UZ_LOG("activate: key sink hr=%08lx", hr);
        return hr;
    }
    STDMETHODIMP Deactivate() override {
        if (mouse_) UnhookWindowsHookEx(mouse_);
        mouse_ = nullptr;
        if (!manager_) return S_OK;
        ITfKeystrokeMgr *keys = nullptr;
        if (SUCCEEDED(manager_->QueryInterface(IID_ITfKeystrokeMgr, (void **)&keys))) {
            keys->UnadviseKeyEventSink(client_);
            keys->Release();
        }
        ITfSource *source = nullptr;
        if (cookie_ != TF_INVALID_COOKIE &&
            SUCCEEDED(manager_->QueryInterface(IID_ITfSource, (void **)&source))) {
            source->UnadviseSink(cookie_);
            source->Release();
        }
        cookie_ = TF_INVALID_COOKIE;
        manager_->Release();
        manager_ = nullptr;
        reset();
        return S_OK;
    }

    // ITfKeyEventSink
    STDMETHODIMP OnSetFocus(BOOL) override {
        reset();
        return S_OK;
    }
    STDMETHODIMP OnTestKeyDown(ITfContext *context, WPARAM vk, LPARAM info, BOOL *eaten) override {
        handle(context, vk, info, false, eaten);
        return S_OK;
    }
    STDMETHODIMP OnKeyDown(ITfContext *context, WPARAM vk, LPARAM info, BOOL *eaten) override {
        handle(context, vk, info, true, eaten);
        return S_OK;
    }
    STDMETHODIMP OnTestKeyUp(ITfContext *context, WPARAM vk, LPARAM info, BOOL *eaten) override {
        release(context, vk, info);
        *eaten = FALSE;
        return S_OK;
    }
    STDMETHODIMP OnKeyUp(ITfContext *context, WPARAM vk, LPARAM info, BOOL *eaten) override {
        release(context, vk, info);
        *eaten = FALSE;
        return S_OK;
    }
    STDMETHODIMP OnPreservedKey(ITfContext *, REFGUID, BOOL *eaten) override {
        *eaten = FALSE;
        return S_OK;
    }

    // ITfThreadMgrEventSink: fokus almashsa bufer tozalanadi.
    STDMETHODIMP OnInitDocumentMgr(ITfDocumentMgr *) override { return S_OK; }
    STDMETHODIMP OnUninitDocumentMgr(ITfDocumentMgr *) override { return S_OK; }
    STDMETHODIMP OnSetFocus(ITfDocumentMgr *, ITfDocumentMgr *) override {
        reset();
        return S_OK;
    }
    STDMETHODIMP OnPushContext(ITfContext *) override { return S_OK; }
    STDMETHODIMP OnPopContext(ITfContext *) override { return S_OK; }

private:
    ~Service() {
        // Deactivate chaqirilmagan bo'lsa ham hook qolib ketmasin.
        if (mouse_) UnhookWindowsHookEx(mouse_);
        if (manager_) manager_->Release();
        uz_session_free(session_);
        InterlockedDecrement(&g_objects);
    }

    void reset() {
        uz_session_reset(session_);
        flow_.up();
        popup_.hide();
    }

    // O'ng Shift qo'yib yuborilganda taklif qabul qilinadi. Ikki marta chaqirilsa,
    // yadro ikkinchisida hech narsa qilmaydi.
    void release(ITfContext *context, WPARAM vk, LPARAM info) {
        flow_.up();
        if (vk == VK_SHIFT || vk == VK_RSHIFT)
            UZ_LOG("shift up: vk=%02x scan=%02x", (unsigned)vk, (unsigned)((info >> 16) & 0xff));
        if (!context || !uz_is_right_shift(static_cast<unsigned>(vk), static_cast<long>(info)))
            return;
        try {
            const uz_result r = uz_session_accept_up(session_, GetTickCount());
            UZ_LOG("rshift up: action=%d offered=%d", r.action, uz_session_pending(session_));
            if (r.action != UZ_REPLACE) return;
            popup_.hide();
            if (clicks_ != g_clicks) {
                UZ_LOG("replace: skipped after mouse click");
                return;
            }
            const UzReplace status = uz_replace(context, client_, r.typed, r.replacement);
            UZ_LOG("replace: status=%d", static_cast<int>(status));
            if (status == UzReplace::Unsupported) send_fallback(r.replacement);
        } catch (...) {
        }
    }

    void send_fallback(uint32_t replacement) {
        // Ctrl yoki Alt bosiq bo'lsa, Backspace butun so'zni o'chirishi mumkin.
        if ((GetKeyState(VK_CONTROL) | GetKeyState(VK_MENU) | GetKeyState(VK_SHIFT)) & 0x8000) {
            UZ_LOG("fallback: modifier still down");
            return;
        }
        const HWND focus = GetFocus();
        wchar_t name[128] = {};
        if (focus) GetClassNameW(focus, name, 127);
        // Faqat oyna turi nomi va navbat holati; matn yo'q.
        UZ_LOG("fallback: focus=%d class=%ls queue=%04x", focus != nullptr, name,
               (unsigned)HIWORD(GetQueueStatus(QS_KEY)));
        if (!focus || !GetClassNameW(focus, name, 127) ||
            !uz_fallback_allowed(name, HIWORD(GetQueueStatus(QS_KEY)) != 0))
        {
            UZ_LOG("fallback: refused");
            return;
        }
        INPUT inputs[6];
        uz_fallback_inputs(replacement, inputs);
        const UINT sent = SendInput(6, inputs, sizeof(INPUT));
        UZ_LOG("fallback: sent=%u", sent);
        (void)sent;
    }

    // Begona jarayon ichidamiz: istisno tashqariga chiqmasin, xatoda tugma o'tib ketsin.
    void handle(ITfContext *context, WPARAM vk, LPARAM info, bool down, BOOL *eaten) {
        *eaten = FALSE;
        if (!context) return;
        try {
            BYTE state[256] = {};
            if (!GetKeyboardState(state)) return;
            wchar_t text[4] = {};
            const int n = ToUnicodeEx(static_cast<UINT>(vk), (info >> 16) & 0xff, state, text, 4,
                                      0, GetKeyboardLayout(0));
            const wchar_t ch = n == 1 ? text[0] : 0;
            const bool command =
                (state[VK_CONTROL] | state[VK_MENU] | state[VK_LWIN] | state[VK_RWIN]) & 0x80;
            const uz_key_kind kind = uz_vk_kind(static_cast<unsigned>(vk), ch);
            const uint64_t stamp = uz_key_stamp(static_cast<long>(info), GetMessageTime());

            if (blocked(context, client_)) {
                reset();
                return;
            }

            if (kind == UZ_KEY_CHAR && !command && !(flow_.fed && flow_.fed_stamp == stamp)) {
                wchar_t before = 0;
                const bool read = uz_read_before(context, client_, &before);
                UZ_LOG("read before: ok=%d", read);
                (void)read;
                uz_session_set_before(session_, before);
            }

            if (vk == VK_SHIFT || vk == VK_RSHIFT)
                UZ_LOG("shift down(%d): scan=%02x command=%d offered=%d", down,
                       (unsigned)((info >> 16) & 0xff), command, uz_session_pending(session_));
            if (uz_is_right_shift(static_cast<unsigned>(vk), static_cast<long>(info)) && !command) {
                uz_session_accept_down(session_, GetTickCount());
                return;
            }

            if (seen_clicks_ != g_clicks) {  // kursor ko'chgan: eski bufer yaroqsiz
                seen_clicks_ = g_clicks;
                uz_session_reset(session_);
                popup_.hide();
                if (kind == UZ_KEY_CHAR && !command) {
                    wchar_t before = 0;
                    uz_read_before(context, client_, &before);
                    uz_session_set_before(session_, before);
                }
            }

            uz_result r = {};
            *eaten = down ? flow_.down(kind, ch, command, stamp, &r)
                          : flow_.test(kind, ch, command, stamp, &r);
            if (r.action != UZ_NONE) UZ_LOG("key(%d): action=%d", down, r.action);
            if (r.action == UZ_SHOW) {
                clicks_ = g_clicks;
                popup_.show(context, client_, r.replacement);
            }
            if (r.action == UZ_HIDE) popup_.hide();
        } catch (...) {
            *eaten = FALSE;
        }
    }

    long refs_ = 1;
    ITfThreadMgr *manager_ = nullptr;
    TfClientId client_ = 0;
    DWORD cookie_ = TF_INVALID_COOKIE;
    uz_session *session_;
    UzKeyFlow flow_;
    UzPopup popup_;
    HHOOK mouse_ = nullptr;
    long clicks_ = 0;
    long seen_clicks_ = 0;
};

}  // namespace

IUnknown *uz_create_service() {
    try {
        return static_cast<ITfTextInputProcessor *>(new Service());
    } catch (...) {
        return nullptr;
    }
}
