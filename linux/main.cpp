#include <cstring>
#include "engine.h"

static void on_disconnected(IBusBus *, gpointer) { ibus_quit(); }

int main(int argc, char **argv) {
    const bool dev = argc > 1 && std::strcmp(argv[1], "--dev") == 0;
    ibus_init();
    IBusBus *bus = ibus_bus_new();
    if (!ibus_bus_is_connected(bus)) {
        g_printerr("IBus ishlamayapti.\n");
        return 1;
    }
    g_signal_connect(bus, "disconnected", G_CALLBACK(on_disconnected), nullptr);

    IBusFactory *factory = ibus_factory_new(ibus_bus_get_connection(bus));
    g_object_ref_sink(factory);
    ibus_factory_add_engine(factory, "uzbek-new", uz_engine_get_type());

    if (dev) {
        IBusComponent *component = ibus_component_new(
            "org.freedesktop.IBus.UzbekNew", "Yangi o'zbek harflari", "0.1", "MIT",
            "uzbek-new", "", "", "uzbek-new");
        ibus_component_add_engine(
            component, ibus_engine_desc_new("uzbek-new", "O'zbek (yangi)", "Yangi o'zbek harflari",
                                            "uz", "MIT", "uzbek-new", "", "us"));
        if (!ibus_bus_register_component(bus, component)) {
            g_printerr("Komponentni ro'yxatdan o'tkazib bo'lmadi.\n");
            return 1;
        }
    } else {
        ibus_bus_request_name(bus, "org.freedesktop.IBus.UzbekNew", 0);
    }
    ibus_main();
    return 0;
}
