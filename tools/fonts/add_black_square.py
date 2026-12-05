#!/usr/bin/env python3
"""Adds «■» (U+25A0) to the Heroika fonts of the text boxes (data/fonts/Heroika-*.otf).

Heroika has no ■, so «■■■■» (his name, hidden) was drawn by the system's fallback font: another width on every OS
(Symbola here, others on the CI runners), and the layout tests around it passed on one machine and failed on another
(01_meeting/03_list/Common.h:54 EN glue on ubuntu, 01_meeting/03_list/Morning.cpp:39 ladder on macOS and Windows, 2026-11-24). With the glyph in the
font the width is the same everywhere. OFL 1.1 allows it; the font has no reserved name.

    python3 tools/fonts/add_black_square.py        # idempotent: a font that has ■ already is left alone
"""
from pathlib import Path

from fontTools.pens.t2CharStringPen import T2CharStringPen
from fontTools.ttLib import TTFont

ROOT = Path(__file__).resolve().parents[2]
CODE = 0x25A0
NAME = "uni25A0"
# about the width of «Н» (562 regular, 584 bold), a little under the cap height (670): a solid block in a word
ADVANCE = 600
LEFT, RIGHT, BOTTOM, TOP = 50, 550, 0, 560


def add(path: Path):
    font = TTFont(path)
    if CODE in font.getBestCmap():
        print(f"{path.name}: has ■ already")
        return
    cff = font["CFF "].cff
    top = cff.topDictIndex[0]
    private = top.Private
    pen = T2CharStringPen(ADVANCE - getattr(private, "nominalWidthX", 0), None)
    pen.moveTo((LEFT, BOTTOM))
    pen.lineTo((RIGHT, BOTTOM))
    pen.lineTo((RIGHT, TOP))
    pen.lineTo((LEFT, TOP))
    pen.closePath()
    charString = pen.getCharString(private=private, globalSubrs=cff.GlobalSubrs)

    strings = top.CharStrings
    strings.charStringsIndex.append(charString)
    strings.charStrings[NAME] = len(strings.charStringsIndex) - 1
    font.setGlyphOrder(font.getGlyphOrder() + [NAME])
    top.charset = font.getGlyphOrder()
    font["hmtx"][NAME] = (ADVANCE, LEFT)
    font["maxp"].numGlyphs = len(font.getGlyphOrder())
    for table in font["cmap"].tables:
        if table.isUnicode():
            table.cmap[CODE] = NAME
    font.save(path)
    print(f"{path.name}: ■ added")


for name in ("Heroika-Regular.otf", "Heroika-Bold.otf"):
    add(ROOT / "data/fonts" / name)
