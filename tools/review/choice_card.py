"""The choice page of a review dump (tools/review/dump.sh, letter_dump.sh): every option of one choice of the route, the one
taken marked, the closed roads (kn::Option::crossedOut) struck through, the hints (kn::Option::hint) under their option.
A blind reviewer sees what the alternatives were, not only the page after the pick (reports/choices_audit.md §5.9).

`choice` is one entry of route.json (engine/src/kn/ui/PageDump.cpp): options, crossedOut, hints, taken.
`lang` maps a Russian text to the reader's language ({} = Russian), `en` says the card's own words in English.
"""
import re

from PIL import Image, ImageDraw, ImageFont

FONT = "data/fonts/Heroika-Regular.otf"
PAPER, INK, DIM = (250, 247, 242), (20, 20, 22), (120, 120, 126)

WORDS = {
    "ВЫБОР": "CHOICE",
    "взято": "taken",
    "закрыто": "closed",
    "этот выбор игра задаёт на предыдущей странице, до реплики героя: реплика там — уже взятый ответ": "the game asks this on the previous page, before the hero's line: that line is already the answer taken",
    "[запретное слово]": "[forbidden word]",
}


def card(size, choice, lang=None, en=False):
    lang = lang or {}
    word = (lambda t: WORDS.get(t, t)) if en else (lambda t: t)
    # the card font has no «■»: the censored name reads as a word there (as on the cards of dump.sh)
    text = lambda t: re.sub("■+", word("[запретное слово]"), lang.get(t, t))
    w, h = size
    page = Image.new("RGB", size, PAPER)
    d = ImageDraw.Draw(page)
    font = lambda k: ImageFont.truetype(FONT, int(w * k))

    def wrap(t, f, width):
        rows, cur = [], ""
        for part in t.split(" "):
            nxt = (cur + " " + part).strip()
            if cur and d.textlength(nxt, font=f) > width:
                rows.append(cur)
                cur = part
            else:
                cur = nxt
        return rows + [cur]

    # (row text, font, colour, struck through)
    rows = [(word("ВЫБОР"), font(0.075), INK, False), ("", font(0.03), INK, False)]
    hints = choice.get("hints") or []
    for i, option in enumerate(choice["options"]):
        mark = "> " if i == choice.get("taken") else ""   # the card font has no arrows nor bullets
        tail = f"   ({word('взято')})" if i == choice.get("taken") else ""
        for r in wrap(mark + text(option) + tail, font(0.042), w * 0.8):
            rows.append((r, font(0.042), INK, False))
        if i < len(hints) and hints[i]:
            for r in wrap(text(hints[i]), font(0.03), w * 0.74):
                rows.append((r, font(0.03), DIM, False))
        rows.append(("", font(0.02), INK, False))
    for option in choice.get("crossedOut") or []:
        for r in wrap(text(option) + f"   ({word('закрыто')})", font(0.042), w * 0.8):
            rows.append((r, font(0.042), DIM, True))
        rows.append(("", font(0.02), INK, False))
    # a dump page is the whole page, the pick already on it: all four r10 readers (2026-12-07) read the card as a choice
    # asked after the line was said
    rows += [("", font(0.03), INK, False), (word("этот выбор игра задаёт на предыдущей странице, до реплики героя: реплика там — уже взятый ответ"), font(0.03), DIM, False)]

    y = h * 0.5 - sum(f.size * 1.4 for _, f, _, _ in rows) / 2
    for r, f, colour, struck in rows:
        x = (w - d.textlength(r, font=f)) / 2
        d.text((x, y), r, font=f, fill=colour)
        if struck and r:
            mid = y + f.size * 0.6
            d.line([(x, mid), (x + d.textlength(r, font=f), mid)], fill=colour, width=max(2, f.size // 12))
        y += f.size * 1.4
    return page


def after_pages(route, pages, page_json):
    """For each page (in order), the route choices asked on it: its card goes right after it. A choice is asked on the
    first page (from the one of the choice before) whose texts start with the texts the page had when it was asked
    (`asked`) and that has at least `at` choices behind it; the page goes on after the pick, so the page of the dump is
    its final state. The choices the walk ends on (no page after them) come back in the second list."""
    after = [[] for _ in pages]
    texts = [[b["text"] for b in page_json(p).get("bubbles", [])] for p in pages]
    counts = [len(page_json(p).get("choices", [])) for p in pages]
    rest, start = [], 0
    for c in sorted(route, key=lambda c: c.get("at", 0)):
        asked, at = c.get("asked") or [], c.get("at", 0)
        found = next((i for i in range(start, len(pages)) if counts[i] >= at and texts[i][:len(asked)] == asked), None)
        if found is None:
            rest.append(c)
            continue
        after[found].append(c)
        start = found
    return after, rest
