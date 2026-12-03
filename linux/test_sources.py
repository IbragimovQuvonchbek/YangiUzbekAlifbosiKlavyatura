from sources import add, remove

US = "[('xkb', 'us')]"
BOTH = "[('xkb', 'us'), ('ibus', 'uzbek-new')]"
assert add(US) == BOTH
assert add(BOTH) == BOTH  # ikki marta qo'shilmaydi
assert add("@a(ss) []") == "[('ibus', 'uzbek-new')]"
assert remove(BOTH) == US
assert remove(US) == US
assert remove("[('ibus', 'uzbek-new')]") == "@a(ss) []"
print("sources testlari o'tdi")
