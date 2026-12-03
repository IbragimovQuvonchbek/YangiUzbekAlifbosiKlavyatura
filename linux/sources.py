"""GNOME kiritish manbalari ro'yxatiga 'uzbek-new' ni qo'shadi yoki olib tashlaydi.

Ishlatilishi: sources.py add|remove "<gsettings qiymati>" [joylashuv]  -> yangi qiymat chiqadi.
"""
import ast
import sys

ENTRY = ("ibus", "uzbek-new")


def _parse(value):
    return ast.literal_eval(value.strip().removeprefix("@a(ss)").strip())


def _format(sources):
    return str(sources) if sources else "@a(ss) []"


def add(value, layout="us"):
    # Ro'yxat bo'sh bo'lsa GNOME tizim joylashuvini ishlatadi: uni saqlab qolamiz.
    sources = _parse(value) or [("xkb", layout)]
    return _format(sources if ENTRY in sources else sources + [ENTRY])


def remove(value):
    return _format([s for s in _parse(value) if s != ENTRY])


if __name__ == "__main__":
    print({"add": add, "remove": remove}[sys.argv[1]](*sys.argv[2:]))
