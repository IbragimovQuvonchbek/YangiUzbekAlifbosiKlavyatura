#include <cassert>
#include <ibus.h>
#include "policy.h"

int main() {
    assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_PASSWORD));
    assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_PIN));
    assert(!uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_TERMINAL));
    assert(uz_enabled_for_purpose(IBUS_INPUT_PURPOSE_FREE_FORM));

    const uint32_t t[] = {'a', 's', 'h', 'b'}, p[] = {'s', 'h'};
    assert(uz_text_matches(t, 3, p));
    assert(!uz_text_matches(t, 4, p));  // kursor ko'chgan
    assert(!uz_text_matches(t, 1, p));  // oldida 2 belgi yo'q
}
