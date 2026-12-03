#include <new>
#include <inputscope.h>
#include "diag.h"
#include "service.h"

namespace {
// MinGW kutubxonalarida yo'q bo'lishi mumkin, shuning uchun shu yerda.
const GUID kPropInputScope = {0x1713dd5a, 0x68e7, 0x4a5b,
                              {0x9a, 0xf6, 0x59, 0x2a, 0x59, 0x5c, 0x77, 0x8d}};
const GUID kIidInputScope = {0xfde1eaee, 0x6924, 0x4cdf,
                             {0x91, 0xe7, 0xda, 0x38, 0xcf, 0xf5, 0x55, 0x9d}};
}  // namespace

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
    bool ran = false;       // DoEditSession chaqirildi
    bool answered = false;  // belgilash o'qildi: javob ishonchli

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
        if (job_) {
            ran = true;
            TF_SELECTION selection = {};
            ULONG fetched = 0;
            if (SUCCEEDED(context_->GetSelection(cookie, TF_DEFAULT_SELECTION, 1, &selection,
                                                 &fetched)) &&
                fetched == 1) {
                answered = true;
                selection.range->Release();
            }
            ok = job_->run(context_, cookie);
        }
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

// reached: sessiya ishladi va ilova belgilashni berdi (job natijasidan qat'i nazar).
bool run_sync(ITfContext *context, TfClientId client, DWORD access, Job &job,
              bool *reached = nullptr) {
    EditSession *session = new (std::nothrow) EditSession(context, &job);
    if (!session) return false;
    HRESULT result = E_FAIL;
    const HRESULT hr =
        context->RequestEditSession(client, session, TF_ES_SYNC | access, &result);
    const bool ok = SUCCEEDED(hr) && SUCCEEDED(result) && session->ok;
    if (!ok) UZ_LOG("edit session: access=%lx hr=%08lx result=%08lx job=%d", access, hr, result, session->ok);
    if (reached)
        *reached = SUCCEEDED(hr) && SUCCEEDED(result) && session->ran && session->answered;
    session->Release();
    return ok;
}

// Kursor oldidagi `count` belgini qamrab oladigan oraliq. Belgilangan matn bo'lsa nullptr.
ITfRange *range_before(ITfContext *context, TfEditCookie cookie, LONG count, wchar_t *text,
                       bool *selected = nullptr) {
    TF_SELECTION selection = {};
    ULONG fetched = 0;
    if (FAILED(context->GetSelection(cookie, TF_DEFAULT_SELECTION, 1, &selection, &fetched)) ||
        fetched != 1)
        return nullptr;
    ITfRange *range = selection.range;
    BOOL empty = FALSE;
    LONG moved = 0;
    ULONG got = 0;
    const bool known = SUCCEEDED(range->IsEmpty(cookie, &empty));
    if (known && !empty && selected) *selected = true;
    if (known && empty &&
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
    UzReplace status = UzReplace::Unsupported;
    bool run(ITfContext *context, TfEditCookie cookie) override {
        wchar_t text[2] = {};
        bool selected = false;
        ITfRange *range = range_before(context, cookie, 2, text, &selected);
        if (!range) {
            if (selected) status = UzReplace::Mismatch;
            return false;
        }
        const bool same = static_cast<uint32_t>(text[0]) == typed[0] &&
                          static_cast<uint32_t>(text[1]) == typed[1];
        if (!same) status = UzReplace::Mismatch;
        bool ok = same && SUCCEEDED(range->SetText(cookie, 0, &replacement, 1));
        if (ok) status = UzReplace::Done;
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

// Maydon o'zini parol deb e'lon qilganmi (InputScope).
struct ScopeJob : Job {
    bool password = false;
    bool run(ITfContext *context, TfEditCookie cookie) override {
        TF_SELECTION selection = {};
        ULONG fetched = 0;
        if (FAILED(context->GetSelection(cookie, TF_DEFAULT_SELECTION, 1, &selection, &fetched)) ||
            fetched != 1)
            return false;
        ITfReadOnlyProperty *property = nullptr;
        if (SUCCEEDED(context->GetAppProperty(kPropInputScope, &property))) {
            VARIANT value;
            VariantInit(&value);
            if (SUCCEEDED(property->GetValue(cookie, selection.range, &value)) &&
                value.vt == VT_UNKNOWN && value.punkVal) {
                ITfInputScope *scope = nullptr;
                if (SUCCEEDED(value.punkVal->QueryInterface(kIidInputScope, (void **)&scope))) {
                    InputScope *list = nullptr;
                    UINT count = 0;
                    if (SUCCEEDED(scope->GetInputScopes(&list, &count))) {
                        for (UINT i = 0; i < count; i++)
                            if (static_cast<int>(list[i]) == 31) password = true;  // IS_PASSWORD
                        CoTaskMemFree(list);
                    }
                    scope->Release();
                }
            }
            VariantClear(&value);
            property->Release();
        }
        selection.range->Release();
        return true;
    }
};

struct CaretJob : Job {
    RECT rect = {};
    bool run(ITfContext *context, TfEditCookie cookie) override {
        TF_SELECTION selection = {};
        ULONG fetched = 0;
        if (FAILED(context->GetSelection(cookie, TF_DEFAULT_SELECTION, 1, &selection, &fetched)) ||
            fetched != 1)
            return false;
        bool ok = false;
        ITfContextView *view = nullptr;
        if (SUCCEEDED(context->GetActiveView(&view))) {
            BOOL clipped = FALSE;
            ok = view->GetTextExt(cookie, selection.range, &rect, &clipped) == S_OK &&
                 rect.bottom > rect.top;
            view->Release();
        }
        selection.range->Release();
        return ok;
    }
};

}  // namespace

bool uz_has_password_scope(ITfContext *context, TfClientId client) {
    ScopeJob job;
    // Javob olinmasa, parol emasligiga kafolat yo'q: modul aralashmaydi.
    return !run_sync(context, client, TF_ES_READ, job) || job.password;
}

bool uz_caret_rect(ITfContext *context, TfClientId client, RECT *out) {
    CaretJob job;
    if (!run_sync(context, client, TF_ES_READ, job)) return false;
    *out = job.rect;
    return true;
}

bool uz_read_before(ITfContext *context, TfClientId client, wchar_t *out) {
    ReadJob job;
    if (!run_sync(context, client, TF_ES_READ, job)) return false;
    *out = job.found;
    return true;
}

UzReplace uz_replace(ITfContext *context, TfClientId client, const uint32_t typed[2],
                     uint32_t replacement) {
    ReplaceJob job;
    job.typed = typed;
    job.replacement = static_cast<wchar_t>(replacement);  // to'rt harf ham BMP ichida
    bool reached = false;
    run_sync(context, client, TF_ES_READWRITE, job, &reached);
    UZ_LOG("replace: reached=%d job status=%d", reached, static_cast<int>(job.status));
    // Sessiya rad etilgan bo'lsa, hech narsa o'chirilmaydi.
    if (!reached && job.status == UzReplace::Unsupported) return UzReplace::Mismatch;
    return job.status;
}
