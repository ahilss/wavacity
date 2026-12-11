#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only

from io import BytesIO
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont


DIRECTORY = Path(__file__).resolve().parent
CELL_WIDTH = 74
CELL_HEIGHT = 54
COLUMNS = 4
TOOL_OUTLINE_SCALE = 16
GLYPHS = (
    ("Pause", 0xF44B),
    ("Play", 0xF446),
    ("Stop", 0xF447),
    ("Rewind", 0xF448),
    ("FFwd", 0xF449),
    ("Record", 0xF44A),
    ("Loop", 0xEF1F),
    ("ZoomIn", 0xEF18),
    ("ZoomOut", 0xEF16),
    ("ZoomSel", 0xF439),
    ("ZoomFit", 0xF438),
    ("ZoomToggle", 0xF437),
    ("Trim", 0xF43B),
    ("Silence", 0xF43A),
    ("Undo", 0xEF19),
    ("Redo", 0xEF1A),
    ("Cut", 0xF39A),
    ("Copy", 0xF398),
    ("Paste", 0xF399),
    ("IBeam", 0xF418),
    ("Mic", 0xF41B),
    ("Speaker", 0xEF4E),
    ("Cogwheel", 0xEF55),
    ("Setup", 0xEF4E),
)

TOOLS = ("Envelope", "Draw", "Multi")

font = ImageFont.truetype(str(DIRECTORY / "ToolbarGlyphs.ttf"), 384)
rows = (len(GLYPHS) + len(TOOLS) + COLUMNS - 1) // COLUMNS
alpha = Image.new("L", (CELL_WIDTH * COLUMNS, CELL_HEIGHT * rows))


def paste_glyph(codepoint, bounds, origin):
    x, y, right, bottom = bounds
    width, height = (right - x) * 2, (bottom - y) * 2
    glyph = font.getmask(chr(codepoint), mode="L")
    mask = Image.frombytes("L", glyph.size, bytes(glyph))
    mask = mask.crop(mask.getbbox())
    mask.thumbnail((width, height), Image.Resampling.LANCZOS)
    left = origin[0] + x * 2 + (width - mask.width) // 2
    top = origin[1] + y * 2 + (height - mask.height) // 2
    alpha.paste(mask, (left, top))


def tool_outline(name, size):
    scale = TOOL_OUTLINE_SCALE
    mask = Image.new("L", (size[0] * scale, size[1] * scale))
    draw = ImageDraw.Draw(mask)

    def points(vertices):
        return [(round(x * scale), round(y * scale)) for x, y in vertices]

    if name == "Envelope":
        draw.line(
            points(((3.625, 18.5), (9, 18.5), (18, 9.5), (23.375, 9.5))),
            fill=255,
            width=scale,
        )
        for x, y in ((9, 18.5), (18, 9.5)):
            draw.ellipse(
                points(((x - 2.65, y - 2.65), (x + 2.65, y + 2.65))),
                fill=255,
            )
    elif name == "Draw":
        draw.polygon(
            points(((5.75, 21.875), (7, 17), (17.5, 6.5), (21, 10),
                    (10.5625, 20.3125))),
            fill=255,
        )
        draw.ellipse(points(((16.65, 6.05), (21.55, 10.95))), fill=255)
        draw.polygon(
            points(((8.4375, 16.9375), (16.7, 8.7), (18.75, 10.75),
                    (10.4375, 18.9375), (9.8125, 17.5625))),
            fill=0,
        )
        # The exposed wood is a separate opening beside the graphite tip.
        draw.polygon(
            points(((7.6875, 18.375), (8.9375, 17.9375),
                    (9.4375, 19.6875), (7.1875, 20.125))),
            fill=0,
        )
        draw.polygon(
            points(((17.4, 8.05), (18.25, 7.3), (19.2, 7.2), (20.05, 7.55),
                    (20.55, 8.35), (20.45, 9.15), (19.75, 9.95))),
            fill=0,
        )
    else:
        for start, end, width in (
            ((13.5, 6.125), (13.5, 21.875), 1.0),
            ((7, 10.15), (20, 17.85), 1.1),
            ((7, 17.85), (20, 10.15), 1.1),
        ):
            draw.line(
                points((start, end)), fill=255, width=round(width * scale)
            )

    return mask.resize((size[0] * 2, size[1] * 2), Image.Resampling.LANCZOS)


templates = DIRECTORY.parent / "light" / "Components"
pairs = []

for index, (name, codepoint) in enumerate(GLYPHS):
    origin = ((index % COLUMNS) * CELL_WIDTH, (index // COLUMNS) * CELL_HEIGHT)
    with Image.open(templates / (name + ".png")) as image:
        mask = image.convert("RGBA").getchannel("A")

    if name == "Setup":
        # Keep the icon and dropdown arrow in their original regions.
        paste_glyph(codepoint, mask.crop((0, 0, 24, 18)).getbbox(), origin)
        x, y, right, bottom = mask.crop((24, 0, 37, 18)).getbbox()
        paste_glyph(0xEF12, (x + 24, y, right + 24, bottom), origin)
    else:
        paste_glyph(codepoint, mask.getbbox(), origin)

    disabled = f"bmp{name}Disabled" if (
        templates / f"{name}Disabled.png"
    ).is_file() else "-1"
    pairs.append(f"      {{ bmp{name}, {disabled} }},")

for index, name in enumerate(TOOLS, start=len(GLYPHS)):
    origin = ((index % COLUMNS) * CELL_WIDTH, (index // COLUMNS) * CELL_HEIGHT)
    with Image.open(templates / (name + ".png")) as image:
        alpha.paste(tool_outline(name, image.size), origin)
    pairs.append(f"      {{ bmp{name}, -1 }},")

atlas = Image.new("RGBA", alpha.size, "white")
atlas.putalpha(alpha)
png = BytesIO()
atlas.save(png, format="PNG", optimize=True)

data = png.getvalue()
lines = (
    "   " + ", ".join(f"0x{value:02X}" for value in data[i:i + 12]) + ","
    for i in range(0, len(data), 12)
)
include = DIRECTORY.parent.parent / "lib-theme" / "BrowserToolbarGlyphs.inc"
include.write_text(
    "// SPDX-License-Identifier: GPL-3.0-only\n"
    "// Generated by lib-theme-resources/audacity4/generate-toolbar-glyphs.py.\n"
    f"constexpr int ToolbarGlyphColumns = {COLUMNS};\n"
    f"constexpr int ToolbarGlyphWidth = {CELL_WIDTH};\n"
    f"constexpr int ToolbarGlyphHeight = {CELL_HEIGHT};\n"
    "const auto& ToolbarGlyphIds()\n{\n"
    "   static const teBmps glyphs[][2] = {\n"
    + "\n".join(pairs)
    + "\n   };\n   return glyphs;\n}\n"
    "static const unsigned char ToolbarGlyphAtlas[] = {\n"
    + "\n".join(lines)
    + "\n};\n"
)
