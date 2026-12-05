"""Chroma-key cutout of a sprite: a flat green (#00FF00) background -> alpha, despilled, trimmed, scaled to a height.

The white-background floodfill of generate.py (`cutout`) leaves a white rim between thin hair strands and white islands
it cannot reach (between the legs): reader wave 3 E #1 / F #1 on `03_memory/04_edge/kuni_corridor`. For a sprite with loose hair ask
gemini to repaint only the background flat green, then cut it out here:

    python3 -I tools/art/chroma_key.py green.png data/img/03_memory/04_edge/kuni_corridor.webp 1188

`--largest` keeps only the biggest solid piece of the sprite: gemini leaves faded "afterimages" of a swung bat beside
the figure (02_world/02_workshop/foe_laziness_windup), half green, so the key makes them half transparent instead of gone.

    python3 -I tools/art/chroma_key.py --largest green.png data/img/02_world/02_workshop/foe_laziness_windup.webp 1200

`--keep-frame` keeps the whole canvas instead of trimming it to the sprite: the frames of one animation, generated on
one canvas size (02_world/02_workshop/clicker_papik and clicker_papik_punch_right), stay aligned.
"""
import sys
from collections import deque

from PIL import Image, ImageFilter

LO, HI = 40, 140   # green excess (g - max(r, b)) where the alpha starts to fall and where it is gone


def alpha_of(excess):
    if excess <= LO:
        return 255
    if excess >= HI:
        return 0
    return int(255 * (HI - excess) / (HI - LO))


SOLID = 200   # alpha of the pixels the pieces are made of (an afterimage is fainter)
RIM = 7       # px of soft edge kept around the biggest piece (MaxFilter size)


def largest_piece(alpha):
    """A mask (L) of the biggest 4-connected piece of pixels with alpha >= SOLID, grown by its soft rim."""
    w, h = alpha.size
    a = alpha.load()
    seen = bytearray(w * h)
    best = []
    for y0 in range(h):
        for x0 in range(w):
            if seen[y0 * w + x0] or a[x0, y0] < SOLID:
                continue
            piece, todo = [], deque([(x0, y0)])
            seen[y0 * w + x0] = 1
            while todo:
                x, y = todo.popleft()
                piece.append((x, y))
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not seen[ny * w + nx] and a[nx, ny] >= SOLID:
                        seen[ny * w + nx] = 1
                        todo.append((nx, ny))
            if len(piece) > len(best):
                best = piece
    mask = Image.new("L", alpha.size)
    m = mask.load()
    for x, y in best:
        m[x, y] = 255
    return mask.filter(ImageFilter.MaxFilter(RIM))


def main(src, dst, height, largest=False, keep_frame=False):
    im = Image.open(src).convert("RGB")
    px = im.load()
    out = Image.new("RGBA", im.size)
    po = out.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b = px[x, y]
            excess = g - max(r, b)
            po[x, y] = (r, min(g, max(r, b)), b, alpha_of(excess))   # despill: no green tint on the edges
    if largest:
        alpha = out.getchannel("A")
        out.putalpha(Image.composite(alpha, Image.new("L", alpha.size), largest_piece(alpha)))
    if not keep_frame:   # frames of one animation keep their whole canvas, so they stay aligned
        out = out.crop(out.getchannel("A").point(lambda v: 255 if v > 24 else 0).getbbox())
    out = out.resize((round(out.width * height / out.height), height), Image.LANCZOS)
    out.save(dst, quality=92, alpha_quality=100)
    print(f"{dst}: {out.size[0]}x{out.size[1]}")


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    main(args[0], args[1], int(args[2]), largest="--largest" in sys.argv, keep_frame="--keep-frame" in sys.argv)
