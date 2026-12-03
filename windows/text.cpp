#include <new>
#include "service.h"

namespace {

// Edit session ichida bajariladigan ish.
struct Job {
    virtual bool run(ITfContext *context, TfEditCookie cookie) = 0;
};

class EditSession final : public ITfEditSession {
public:
    EditSession(ITfContext *context, Job *job) : context_(context), job_(job) {
        context_->AddRef();
        InterlockedIncrement(&g_objects);
    }
    bool ok = false;

    STDMETHODIMP QueryInterface(REFIID iid, void **out) override {
        if (iid == IID_IUnknown || iid == IID_ITfEditSession) {
            *out = static_cast<ITfEditSession *>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const long left = InterlockedDecrement(&refs_);
        if (!left) delete this;
        return left;
    }
    STDMETHODIMP DoEditSession(TfEditCookie cookie) override {
        if (job_) ok = job_->run(context_, cookie);
        job_ = nullptr;  // job stekda turadi, ikkinchi marta ishlatilmaydi
        return S_OK;
    }

private:
    ~EditSession() {
        context_->Release();
        InterlockedDecrement(&g_objects);
    }
    ITfContext *context_;
    Job *job_;
    long refs_ = 1;
};

bool run_sync(ITfContext *context, TfClientId client, DWORD access, Job &job) {
    EditSession *session = new (std::nothrow) EditSession(context, &job);
    if (!session) return false;
    HRESULT result = E_FAIL;
    const HRESULT hr =
        context->RequestEditSession(client, session, TF_ES_SYNC | access, &result);
    const bool ok = SUCCEEDED(hr) && SUCCEEDED(result) && session->ok;
    session->Release();
    return ok;
}

// Kursor oldidagi `count` belgini qamrab oladigan oraliq. Belgilangan matn bo'lsa nullptr.
ITfRange *range_before(ITfContext *context, TfEditCookie cookie, LONG count, wchar_t *text) {
    TF_SELECTION selection = {};
    ULONG fetched = 0;
    if (FAILED(context->GetSelection(cookie, TF_DEFAULT_SELECTION, 1, &selection, &fetched)) ||
        fetched != 1)
        return nullptr;
    ITfRange *range = selection.range;
    BOOL empty = FALSE;
    LONG moved = 0;
    ULONG got = 0;
    if (SUCCEEDED(range->IsEmpty(cookie, &empty)) && empty &&
        SUCCEEDED(range->ShiftStart(cookie, -count, &moved, nullptr)) && moved == -count &&
        SUCCEEDED(range->GetText(cookie, 0, text, count, &got)) &&
        got == static_cast<ULONG>(count))
        return range;
    range->Release();
    return nullptr;
}

struct ReadJob : Job {
    wchar_t found = 0;
    bool run(ITfContext *context, TfEditCookie cookie) override {
        ITfRange *range = range_before(context, cookie, 1, &found);
        if (!range) return false;
        range->Release();
        return true;
    }
};

struct ReplaceJob : Job {
    const uint32_t *typed;
    wchar_t replacement;
    bool run(ITfContext *context, TfEditCookie cookie) override {
        wchar_t text[2] = {};
        ITfRange *range = range_before(context, cookie, 2, text);
        if (!range) return false;
        bool ok = static_cast<uint32_t>(text[0]) == typed[0] &&
                  static_cast<uint32_t>(text[1]) == typed[1] &&
                  SUCCEEDED(range->SetText(cookie, 0, &replacement, 1));
        if (ok && SUCCEEDED(range->Collapse(cookie, TF_ANCHOR_END))) {
            TF_SELECTION selection = {};
            selection.range = range;
            selection.style.ase = TF_AE_NONE;
            selection.style.fInterimChar = FALSE;
            context->SetSelection(cookie, 1, &selection);
        }
        range->Release();
        return ok;
    }
};

}  // namespace

bool uz_read_before(ITfContext *context, TfClientId client, wchar_t *out) {
    ReadJob job;
    if (!run_sync(context, client, TF_ES_READ, job)) return false;
    *out = job.found;
    return true;
}

bool uz_replace(ITfContext *context, TfClientId client, const uint32_t typed[2],
                uint32_t replacement) {
    ReplaceJob job;
    job.typed = typed;
    job.replacement = static_cast<wchar_t>(replacement);  // to'rt harf ham BMP ichida
    return run_sync(context, client, TF_ES_READWRITE, job);
}
