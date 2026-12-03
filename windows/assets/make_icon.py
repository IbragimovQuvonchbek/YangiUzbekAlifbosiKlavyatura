"""Ikonka va o'rnatuvchi rasmlarini chizadi (Pillow). Natijalar repozitoriyda saqlanadi."""
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

HERE = Path(__file__).parent
FONT = "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"
TOP, BOTTOM = (37, 99, 235), (6, 182, 164)  # ko'k -> firuza
INK = (23, 37, 84)
S = 1024


def font(size):
    return ImageFont.truetype(FONT, size)


def gradient(size, a, b):
    w, h = size
    strip = Image.new("RGB", (1, h))
    for y in range(h):
        t = y / max(h - 1, 1)
        strip.putpixel((0, y), tuple(round(a[i] + (b[i] - a[i]) * t) for i in range(3)))
    return strip.resize(size)


def centered(draw, center, text, size, fill):
    draw.text(center, text, font=font(size), fill=fill, anchor="mm")


def icon(with_row=True):
    """Klaviatura tugmasi ustida yangi harflar: til dasturi ekani darrov bilinsin."""
    image = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    mask = Image.new("L", (S, S), 0)
    ImageDraw.Draw(mask).rounded_rectangle((24, 24, S - 24, S - 24), 220, fill=255)
    image.paste(gradient((S, S), TOP, BOTTOM), (0, 0), mask)

    top, bottom = (150, 110) if with_row else (170, 170)
    key = (170, top, S - 170, 700 if with_row else S - bottom)
    shadow = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    ImageDraw.Draw(shadow).rounded_rectangle((key[0], key[1] + 36, key[2], key[3] + 36), 120,
                                             fill=(10, 20, 60, 120))
    image.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(24)))
    draw = ImageDraw.Draw(image)
    draw.rounded_rectangle(key, 120, fill=(214, 224, 242, 255))
    draw.rounded_rectangle((key[0], key[1], key[2], key[3] - 36), 120, fill=(255, 255, 255, 255))
    centered(draw, (S // 2, (key[1] + key[3] - 36) // 2), "Ö", 420 if with_row else 520, INK)
    if with_row:
        for i, letter in enumerate("ĞŞÇ"):
            x = 270 + i * 242
            draw.rounded_rectangle((x - 100, 752, x + 100, 940), 52, fill=(255, 255, 255, 235))
            centered(draw, (x, 842), letter, 124, INK)
    return image


def sidebar():
    """Xush kelibsiz sahifasining chap rasmi (164x314)."""
    scale = 4
    image = gradient((164 * scale, 314 * scale), TOP, BOTTOM).convert("RGBA")
    badge = icon().resize((128 * scale, 128 * scale), Image.LANCZOS)
    image.alpha_composite(badge, (18 * scale, 40 * scale))
    draw = ImageDraw.Draw(image)
    centered(draw, (82 * scale, 205 * scale), "Yangi o'zbek", 17 * scale, "white")
    centered(draw, (82 * scale, 228 * scale), "harflari", 17 * scale, "white")
    centered(draw, (82 * scale, 280 * scale), "Ö  Ğ  Ş  Ç", 18 * scale, (220, 252, 245))
    return image.resize((164, 314), Image.LANCZOS).convert("RGB")


def header():
    image = Image.new("RGBA", (150, 57), "white")
    image.alpha_composite(icon().resize((49, 49), Image.LANCZOS), (96, 4))
    return image.convert("RGB")


if __name__ == "__main__":
    full, simple = icon(), icon(with_row=False)
    full.save(HERE / "icon.png")
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    frames = [(full if n >= 48 else simple).resize((n, n), Image.LANCZOS) for n in sizes]
    frames[-1].save(HERE / "icon.ico", sizes=[(n, n) for n in sizes], append_images=frames[:-1])
    sidebar().save(HERE / "sidebar.bmp")
    header().save(HERE / "header.bmp")
