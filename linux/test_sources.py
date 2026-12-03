from sources import add, remove

US = "[('xkb', 'us')]"
BOTH = "[('xkb', 'us'), ('ibus', 'uzbek-new')]"
assert add(US) == BOTH
assert add(BOTH) == BOTH  # ikki marta qo'shilmaydi
# ro'yxat bo'sh bo'lsa, amaldagi joylashuv yo'qolmasin
assert add("@a(ss) []") == BOTH
assert add("@a(ss) []", "ru") == "[('xkb', 'ru'), ('ibus', 'uzbek-new')]"
assert remove(BOTH) == US
assert remove(US) == US
assert remove("[('ibus', 'uzbek-new')]") == "@a(ss) []"
print("sources testlari o'tdi")
