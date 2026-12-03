#include "engine.h"
#include "uzcore.h"

// Logga faqat hodisa nomlari yoziladi, yozilgan matn hech qachon yozilmaydi.

struct UzEngine {
    IBusEngine parent;
    uz_session *session;
};
struct UzEngineClass {
    IBusEngineClass parent;
};

G_DEFINE_TYPE(UzEngine, uz_engine, IBUS_TYPE_ENGINE)

#define UZ_ENGINE(o) (reinterpret_cast<UzEngine *>(o))

static const guint kCommandMask =
    IBUS_CONTROL_MASK | IBUS_MOD1_MASK | IBUS_SUPER_MASK | IBUS_META_MASK | IBUS_MOD5_MASK;
static const guint kBackspaceKeycode = 14;

static uz_key_kind classify(guint keyval, gunichar c) {
    if (keyval == IBUS_KEY_Tab) return UZ_KEY_TAB;
    if (keyval == IBUS_KEY_Escape) return UZ_KEY_ESCAPE;
    if (keyval == IBUS_KEY_BackSpace) return UZ_KEY_BACKSPACE;
    if ((keyval >= IBUS_KEY_Shift_L && keyval <= IBUS_KEY_Hyper_R) ||
        keyval == IBUS_KEY_ISO_Level3_Shift || keyval == IBUS_KEY_Num_Lock)
        return UZ_KEY_MODIFIER;
    if (c >= 0x20 && c != 0x7f) return UZ_KEY_CHAR;
    return UZ_KEY_OTHER;
}

static void show(IBusEngine *engine, gunichar replacement) {
    gchar letter[8] = {0};
    g_unichar_to_utf8(replacement, letter);
    gchar *label = g_strdup_printf("%s   ⇥ Tab", letter);
    ibus_engine_update_auxiliary_text(engine, ibus_text_new_from_string(label), TRUE);
    g_free(label);
}

static void replace(IBusEngine *engine, gunichar replacement) {
    ibus_engine_hide_auxiliary_text(engine);
    if (engine->client_capabilities & IBUS_CAP_SURROUNDING_TEXT) {
        g_message("replace: surrounding-text");
        ibus_engine_delete_surrounding_text(engine, -2, 2);
    } else {
        g_message("replace: backspace");
        for (int i = 0; i < 2; i++) {
            ibus_engine_forward_key_event(engine, IBUS_KEY_BackSpace, kBackspaceKeycode, 0);
            ibus_engine_forward_key_event(engine, IBUS_KEY_BackSpace, kBackspaceKeycode,
                                          IBUS_RELEASE_MASK);
        }
    }
    ibus_engine_commit_text(engine, ibus_text_new_from_unichar(replacement));
}

static void apply(IBusEngine *engine, const uz_result &r) {
    switch (r.action) {
        case UZ_SHOW: show(engine, r.replacement); break;
        case UZ_HIDE: ibus_engine_hide_auxiliary_text(engine); break;
        case UZ_REPLACE: replace(engine, r.replacement); break;
        case UZ_NONE: break;
    }
}

static gboolean process_key_event(IBusEngine *engine, guint keyval, guint, guint state) {
    if (state & IBUS_RELEASE_MASK) return FALSE;
    const gunichar c = ibus_keyval_to_unicode(keyval);
    const uz_result r = uz_session_key(UZ_ENGINE(engine)->session, classify(keyval, c), c,
                                       (state & kCommandMask) != 0);
    apply(engine, r);
    return r.consumed ? TRUE : FALSE;
}

static void clear(IBusEngine *engine, const char *event) {
    g_message("%s", event);
    apply(engine, uz_session_reset(UZ_ENGINE(engine)->session));
}

static void focus_in(IBusEngine *engine) {
    clear(engine, "focus_in");
    // Mijozdan atrofdagi matnni yuborib turishini so'raydi.
    ibus_engine_get_surrounding_text(engine, nullptr, nullptr, nullptr);
    g_message("surrounding-text support: %s",
              (engine->client_capabilities & IBUS_CAP_SURROUNDING_TEXT) ? "yes" : "no");
}
static void focus_out(IBusEngine *engine) { clear(engine, "focus_out"); }
static void reset(IBusEngine *engine) { clear(engine, "reset"); }
static void enable(IBusEngine *engine) {
    clear(engine, "enable");
    ibus_engine_get_surrounding_text(engine, nullptr, nullptr, nullptr);
}
static void disable(IBusEngine *engine) { clear(engine, "disable"); }

static void destroy(IBusObject *object) {
    UzEngine *self = UZ_ENGINE(object);
    if (self->session) uz_session_free(self->session);
    self->session = nullptr;
    IBUS_OBJECT_CLASS(uz_engine_parent_class)->destroy(object);
}

static void uz_engine_class_init(UzEngineClass *klass) {
    IBusEngineClass *engine = IBUS_ENGINE_CLASS(klass);
    engine->process_key_event = process_key_event;
    engine->focus_in = focus_in;
    engine->focus_out = focus_out;
    engine->reset = reset;
    engine->enable = enable;
    engine->disable = disable;
    IBUS_OBJECT_CLASS(klass)->destroy = destroy;
}

static void uz_engine_init(UzEngine *self) { self->session = uz_session_new(); }
