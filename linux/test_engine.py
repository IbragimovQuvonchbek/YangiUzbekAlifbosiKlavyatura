"""Engine'ni IBus orqali tekshiradi. Faqat scripts/test-engine.sh ichidan ishga tushiriladi."""
import gi

gi.require_version("IBus", "1.0")
from gi.repository import IBus, GLib  # noqa: E402

IBus.init()
bus = IBus.Bus()
TAB = IBus.KEY_Tab
ACCEPT = "RSHIFT"  # o'ng Shift'ni bosib qo'yib yuborish
BASE = IBus.Capabilite.FOCUS | IBus.Capabilite.AUXILIARY_TEXT
SURROUNDING = BASE | IBus.Capabilite.SURROUNDING_TEXT


def pump():
    end = GLib.get_monotonic_time() + 300000
    while GLib.get_monotonic_time() < end:
        GLib.MainContext.default().iteration(False)


def run(keys, cap=BASE, purpose=None, surround=None, state=None):
    """Kalitlarni yuboradi; (oxirgi tugma ushlandimi, yozilgan matn, taklif chiqdimi) qaytaradi."""
    ctx = bus.create_input_context("uz-test")
    commits, offers = [], []
    ctx.connect("commit-text", lambda c, t: commits.append(t.get_text()))
    ctx.connect("update-auxiliary-text", lambda c, t, v: offers.append(t.get_text()))
    ctx.set_capabilities(cap)
    ctx.focus_in()
    pump()
    assert bus.set_global_engine("uzbek-new"), "engine ochilmadi"
    pump()
    if purpose is not None:
        ctx.set_content_type(purpose, 0)
        pump()
    handled = False
    for key in keys:
        if key == "REFOCUS":
            ctx.focus_out()
            pump()
            ctx.focus_in()
            pump()
            continue
        if isinstance(key, tuple):  # (matn, kursor): ilova atrofdagi matnni yuboradi
            ctx.set_surrounding_text(IBus.Text.new_from_string(key[0]), key[1], key[1])
            pump()
            continue
        if key == ACCEPT and surround is not None:
            ctx.set_surrounding_text(IBus.Text.new_from_string(surround[0]), *surround[1:])
            pump()
        if key == ACCEPT:
            handled = ctx.process_key_event(IBus.KEY_Shift_R, 54, 0)
            ctx.process_key_event(IBus.KEY_Shift_R, 54,
                                  IBus.ModifierType.SHIFT_MASK | IBus.ModifierType.RELEASE_MASK)
            pump()
            continue
        value = key if isinstance(key, int) else IBus.unicode_to_keyval(key)
        handled = ctx.process_key_event(value, 0, (state or {}).get(key, 0))
        pump()
    ctx.focus_out()
    pump()
    return handled, "".join(commits), any(offers)


SH = ["s", "h", ACCEPT]
assert run(SH) == (False, "ş", True), "surrounding text'siz almashtirish"
assert run(["o", "'", ACCEPT]) == (False, "ö", True), "apostrofli juftlik"
assert run(["s", "h", TAB]) == (False, "", True), "Tab odatdagidek"
PASSWORD = IBus.InputPurpose.PASSWORD
assert run(SH, purpose=PASSWORD) == (False, "", False), "parol maydoni"
assert run(SH, purpose=IBus.InputPurpose.TERMINAL) == (False, "", False), "terminal"
assert run(SH, cap=SURROUNDING, surround=("ash", 3, 3)) == (False, "ş", True), "matn mos"
assert run(SH, cap=SURROUNDING, surround=("ashxyz", 6, 6)) == (False, "", True), "kursor ko'chgan"
assert run(SH, cap=SURROUNDING, surround=("ash", 3, 0)) == (False, "", True), "matn belgilangan"
assert run(["s", "h", "a", ACCEPT]) == (False, "", True), "yozishda davom etilgan"
assert run(["REFOCUS"] + SH, purpose=PASSWORD) == (False, "", False), "parol: fokus qaytgach"
assert run(SH, state={"s": IBus.ModifierType.MOD4_MASK}) == (False, "", False), "Super+s"
assert run([("o", 1), "'", ("o'", 2), ACCEPT], cap=SURROUNDING) == (False, "ö", True), "o yoniga qaytib"
assert run([("push wash", 8), "s", ("push washs", 9), "h", ("push wash", 4), ACCEPT],
           cap=SURROUNDING) == (False, "", True), "boshqa joydagi bir xil juftlik"
print("engine testlari o'tdi")
