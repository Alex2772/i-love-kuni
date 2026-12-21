#!/usr/bin/env python3
"""The ends of Kuni's hair recoloured in place: nothing else in the picture moves (the face, the ears, the clothes, the tail).

Blue -> pink (the default): the `_pink` twin of a picture that must not be redrawn (a frame the author approved). The light-blue
ends turn pink, a hue shift of the blue, light pixels of the lower hair, weighted by height and lightness.

    python3 -I tools/art/pink_tips.py picture.png night_kiss_pink.png [--from 0.58 --to 0.80] [--lossless]

`--from` / `--to`: where the ends begin and where they are fully pink, in fractions of the height (the default is a close-up of
her face: below her cheeks, so the ears and the crown are never touched). The tips must be the only light blue thing that low in
the frame: a blue shirt or a blue screen there would turn pink too.

Pink -> blue (`--blue`): the blue base of a frame drawn pink at once (the night 6.6 exists only with the pink ends kept, so its
pictures were drawn pink and their base is made from them). Her hair there runs navy -> violet -> pink; all of it from the
violet down takes the colour blue hair has at that lightness, measured on the blue-tipped frames of the same night, its dark
outlines included. The strand is found as one thing, from its plainly pink pixels along the gradient, not pixel by pixel, or
the violet of the transition and the outlines stay (author 2026-12-20: «палится какая-то фиолетовая история на переходе»).
It is followed up through its navy too, for the top of the transition is dark; but the recolour is whole only by the plainly
pink and fades along the strand further up, so her crown and her bangs, navy in both versions, stay as drawn.
Where the ends meet their outline, skin or a sheet, the pixels of the edge are a blend: each is made the same blend of the
blue. What tells the pink of the ends from skin is not the hue, they meet there: her hair keeps its blue above its green, and
skin, a blush and the lips do not, so they keep their colour. What is not hair by its colour though it looks like it (a
canopy, an ear lit warm enough to turn magenta) is left alone: `--keep x0 y0 x1 y1`, fractions of the frame, one box per flag;
so is a speck that lies apart from the hair. A piece of a strand that something in front of it cuts off (a bed rail) is pale
and apart too, and is hair all the same: `--strand x0 y0 x1 y1`, one box per flag.

    python3 -I tools/art/pink_tips.py night_push_pink.webp night_push.webp --blue --keep 0 0 1 0.36

In a warm light her tips are salmon, with their green above their blue like skin, only redder: `--salmon x0 y0 x1 y1` names
the part of the frame where they are (04_crisis/01_crisis/night_hand: `--salmon 0.3 0 1 1 --salmon 0 0 1 0.75`). There salmon
is hair too, and the other warm colours of the box, which are those of lit skin, only as a speck the strand encloses. By
colour alone salmon tips and lit skin are one: outside the box skin stays skin.

A `.webp` result is written with the quality of tools/art/generate.py (88) unless `--lossless`: the twin of a frame the author
stores lossless is lossless too. The result is a hand-made file for the game repo: its entry in docs/art keeps `gen: edit
<source>` and gets `- frozen:`, then `tools/art/generate.py --adopt <id>` writes its spec. Examples: 04_crisis/01_crisis/
night_kiss_pink (blue -> pink), night_push (pink -> blue, of night_push_pink).
"""
import argparse
import colorsys
from pathlib import Path

from PIL import Image, ImageFilter

# The colour of blue hair by lightness, measured on night_hover and night_kiss, the blue-tipped frames of the night.
BLUE_LIGHTNESS = (0.10, 0.25, 0.40, 0.50, 0.60, 0.70, 0.85)
BLUE_HUE = (233, 233, 222, 213, 205, 201, 205)
BLUE_SATURATION = (0.40, 0.30, 0.26, 0.25, 0.22, 0.20, 0.17)

ISLAND_MINIMUM = 40     # plainly pink or violet pixels: fewer is a speck, not hair
PLAINLY = 40            # the chroma of a plainly pink pixel, one the hair is grown from; by lamplight it is no plainer
PLAIN_CHROMA = 12       # a pixel whose channels differ less than this has no colour of hair at all: grey, black, white
CORE_FROM = 236         # hue: from the violet side of her navy; 258 and beyond it is wholly the hair to recolour
CORE_LIGHTNESS = 26     # hair is lighter than this: what is darker still is line art, whatever its colour
SKIN_GAP = 4            # blue above green: her hair is magenta-minded, skin and a blush are not (their green is above blue)
LIGHT, LIGHT_CHROMA = 160, 26   # a light pixel is hair only with this much colour: less is a sheet, a pillow, the room, tinted violet
WARM_HUE = 11           # a warm light takes her tips from magenta round to this hue of red: salmon, as skin only redder
SALMON_GAP = 12         # ... where their blue may fall this far below their green (skin's falls further)
SALMON_CHROMA = 36     # ... with this much colour, and no lighter than skin
SALMON_LIGHT = 198
DARK_LIGHTNESS = 77     # the line art of the hair is darker than this, and dark of a strong colour: her navy and the violet
LINE_CHROMA = 36        # of the transition are dark too, but grey beside the maroon of a line
NEAR = 2                # px: line art and blends count only this near the hair
STEP = 36               # a strand is followed while the colour changes less than this between two neighbouring pixels
CONFIDENT = 43          # the chroma of a pixel that is hair whatever lies beside it (a highlight, the far side of an outline)
SAME_LIGHT = 64         # ... if it is this near the hair in lightness too: an ear lit pink beside her navy is not a highlight
ENCLOSED = 3            # of the four pixels beside a salmon speck, this many are hair: it lies in the strand, not by its edge
ENCLOSED_ISLAND = 20    # a part of the strand not taken is hair too while for this many of its sides on the hair, at most
                        # one lies on anything else
REACH, FADE = 0.20, 0.10   # of the shorter side of the frame: the recolour is whole this far from the plainly pink along the
                           # strand, and fades out over the next of it

CORE, TIPS, DARK, EDGE, WARM = 1, 2, 3, 4, 5   # the violet to pink of the hair, the dark navy-grey of the transition included;
                                                # its salmon in a warm light; its line art; a blend of the ends with what lies
                                                # beside them; what else is warm inside a salmon box, the colour of lit skin
HAIR = (CORE, TIPS, WARM)
SOFT = (EDGE, WARM, TIPS)   # the soft edge of the ends, left to the last pass: each pixel made the blend it is


def smooth(a, b, x):
    """0 below a, 1 above b, an S-curve between."""
    t = min(1.0, max(0.0, (x - a) / (b - a)))
    return t * t * (3 - 2 * t)


def between(points, values, x):
    """A curve given by its points, at x."""
    for i, last in enumerate(points[1:]):
        if x <= last:
            return values[i] + (values[i + 1] - values[i]) * (x - points[i]) / (last - points[i])
    return values[-1]


def blue_hue(l):
    return between(BLUE_LIGHTNESS, BLUE_HUE, l)


def blue_saturation(l):
    return between(BLUE_LIGHTNESS, BLUE_SATURATION, l)


def beside(j, size):
    """The pixels left, right, above and below `j` (-1 for none)."""
    w, h = size
    x, y = j % w, j // w
    return (j - 1) if x > 0 else -1, (j + 1) if x + 1 < w else -1, (j - w) if y > 0 else -1, (j + w) if y + 1 < h else -1


def within_reach(i, reach, size):
    """The pixels within `reach` px of `i` that lie in the frame."""
    w, h = size
    x, y = i % w, i // w
    for yy in range(max(0, y - reach), min(h, y + reach + 1)):
        for xx in range(max(0, x - reach), min(w, x + reach + 1)):
            yield yy * w + xx


def pink_ends(r, g, b, by_height):
    """The pixel with the ends of her hair turned pink; `by_height` is how far down the picture it is (0 to 1)."""
    hh, l, s = colorsys.rgb_to_hls(r / 255, g / 255, b / 255)
    hue = hh * 360
    blue = smooth(185, 205, hue) * (1 - smooth(228, 240, hue))   # the sky blue of the ends, not the navy of the crown
    t = blue * smooth(0.30, 0.46, l) * by_height
    if t <= 0.004:
        return r, g, b
    h_ = ((hue + 128 * t) % 360) / 360
    s_ = min(1.0, s + (0.55 - s) * t * 0.9)
    l_ = min(1.0, l * (1 + 0.30 * t))
    return tuple(round(c * 255) for c in colorsys.hls_to_rgb(h_, l_, s_))


def classify(data, size, keep, salmon, strand):
    """What every pixel is by its colour: CORE, the violet to pink of her hair; TIPS, its salmon in a warm light; DARK, its
    line art, the maroon of an outline and not a dark strand; EDGE, a blend of the ends with what lies beside them, or a
    shadow on skin of their colour; WARM, what else is warm inside a `salmon` box; or 0, everything else (skin, the navy of
    her crown, the room). With them the chroma and the lightness of each pixel, and `strong`: the plainly pink or salmon
    pixels the hair is grown from, and inside a `strand` box every violet, pink and salmon pixel: what lies in front of a
    strand (a bed rail) cuts off a pale piece of it, hair all the same. What tells the ends from skin is not the hue, they meet there: her hair keeps its blue
    above its green. The salmon of a tip is the colour of skin only redder, so it is found only inside a salmon box, and the
    rest of the box's warm colours are hair only as a speck enclosed by the strand. A light pixel of little colour is not
    hair either: a sheet, a pillow, the night room take a violet tint."""
    w, h = size
    cls, chroma, light, strong = bytearray(w * h), bytearray(w * h), bytearray(w * h), bytearray(w * h)
    for y in range(h):
        row = y * w
        kept = [(box[0] * w, box[2] * w) for box in keep if box[1] * h <= y < box[3] * h]
        warm_boxes = [(box[0] * w, box[2] * w) for box in salmon if box[1] * h <= y < box[3] * h]
        strand_boxes = [(box[0] * w, box[2] * w) for box in strand if box[1] * h <= y < box[3] * h]
        for x in range(w):
            i = (row + x) * 3
            r, g, b = data[i], data[i + 1], data[i + 2]
            c = max(r, g, b) - min(r, g, b)
            if c < PLAIN_CHROMA or any(x0 <= x < x1 for x0, x1 in kept):
                continue
            hue, l, _ = colorsys.rgb_to_hls(r / 255, g / 255, b / 255)
            hue *= 360
            warm = any(x0 <= x < x1 for x0, x1 in warm_boxes)
            if l < 0.04:
                continue
            if not (hue >= CORE_FROM or warm or (hue < 20 and l * 255 < DARK_LIGHTNESS)):
                continue   # the hues of 20 to 235, and of red where nothing says her hair goes there: skin, her crown, the room
            chroma[row + x], light[row + x] = c, round(l * 255)
            hair_like = hue >= CORE_FROM and b >= g + SKIN_GAP
            tips = (warm and (hue < WARM_HUE or hue >= CORE_FROM) and b >= g - SALMON_GAP
                    and c >= SALMON_CHROMA and l * 255 <= SALMON_LIGHT)   # red, from either side of the hue wheel
            lit = l * 255 >= CORE_LIGHTNESS and (c >= LIGHT_CHROMA or l * 255 < LIGHT)   # hair, not its line art nor a pale tint
            if l * 255 < DARK_LIGHTNESS and (c >= LINE_CHROMA or l * 255 < CORE_LIGHTNESS):
                cls[row + x] = DARK
            elif hair_like and lit:
                cls[row + x] = CORE
                strong[row + x] = l >= 0.15 and ((hue >= 262 and c > PLAINLY) or any(x0 <= x < x1 for x0, x1 in strand_boxes))
            elif tips and lit:
                cls[row + x] = TIPS
                strong[row + x] = l >= 0.15 and (c > PLAINLY or any(x0 <= x < x1 for x0, x1 in strand_boxes))
            elif warm:
                cls[row + x] = WARM
    return cls, chroma, light, strong


def halo(marks, size):
    """`marks`, a byte per pixel, spread over the NEAR px about each pixel that has any."""
    return Image.frombytes("L", size, bytes(marks)).filter(ImageFilter.MaxFilter(NEAR * 2 + 1)).tobytes()


def hair_region(cls, chroma, strong, light, data, size):
    """The hair to recolour: every island of plainly pink pixels with the whole strand joined to it. The strand is followed
    while the colour changes little from one pixel to the next, as a gradient or a soft edge does, and a plainly violet or pink
    pixel is taken wherever it lies by the hair, across a highlight or its own dark outline; the outline itself is crossed too;
    a salmon speck only enclosed by it. A darker streak the walk did not reach is taken whole when nothing lies about it
    but the hair.
    Skin, the room and a shadow on skin are a step in colour or another class: they are not entered.
    Each pixel of it is marked with its class, so line art is recoloured only where it bounds the hair."""
    w, h = size
    region, queued = bytearray(w * h), bytearray(w * h)

    def within(i, kinds):
        """Whether a pixel of the region whose class is in `kinds` lies within NEAR px of `i`."""
        return any(region[j] in kinds for j in within_reach(i, NEAR, size))

    def joined(j):
        """Whether `j` continues the hair beside it."""
        kind = cls[j]
        if kind == EDGE:
            return False
        if kind == DARK:
            return within(j, HAIR + (DARK,))
        if kind == CORE and chroma[j] >= CONFIDENT:
            # violet and pink are the hair's alone: a highlight, the far side of an outline; not an ear lit pink beside her navy
            return any(region[k] == CORE and abs(light[j] - light[k]) <= SAME_LIGHT for k in within_reach(j, NEAR + 1, size))
        if kind == WARM:   # the colour of lit skin, of a door: only a speck enclosed by the strand, never by its edge
            return sum(1 for k in beside(j, size) if k >= 0 and region[k] in HAIR) >= ENCLOSED
        i = j * 3
        for k in beside(j, size):   # a salmon tip continues only what it is like: skin and a door are the colour of lit hair too
            if k >= 0 and region[k] in HAIR:
                m = k * 3
                if abs(data[i] - data[m]) < STEP and abs(data[i + 1] - data[m + 1]) < STEP and abs(data[i + 2] - data[m + 2]) < STEP:
                    return True
        return False

    def walk(seeds):
        """Marks the hair joined to `seeds`; returns the pixels it took and whether they touch the hair found before."""
        stack = [i for i in seeds if not (region[i] or queued[i])]
        for i in stack:
            queued[i] = 1
        taken, plain, touches = [], 0, False
        while stack:
            i = stack.pop()
            region[i] = cls[i]
            taken.append(i)
            plain += strong[i]
            for j in beside(i, size):
                if j < 0 or queued[j]:
                    continue
                if region[j]:
                    touches = True   # the hair of an earlier walk: the same island
                elif cls[j] and joined(j):
                    queued[j] = 1
                    stack.append(j)
        return taken, plain, touches

    for seed in range(w * h):
        if not strong[seed] or region[seed] or queued[seed]:
            continue
        taken, plain, touches = walk([seed])
        if plain < ISLAND_MINIMUM and not touches:
            for i in taken:   # a speck: a shadow on skin, a sheet
                region[i] = queued[i] = 0

    def streaks():
        """Takes whole the parts of the strand the walk did not reach or took for line art, being dark, though no pink lies
        by them: a darker streak, a highlight. Only with nothing about them but the hair: the line art of the strand is
        thin, and lies within NEAR of the pink."""
        def left(i):
            return (not region[i] and cls[i] in (CORE, TIPS)) or (region[i] == DARK and not near[i])

        seen = bytearray(w * h)
        for start in range(w * h):
            if seen[start] or not left(start):
                continue
            stack, island, on_hair, on_other = [start], [], 0, 0
            seen[start] = 1
            while stack:
                i = stack.pop()
                island.append(i)
                for j in beside(i, size):
                    if j < 0:
                        on_other += 1   # the edge of the picture
                    elif left(j):
                        if not seen[j]:
                            seen[j] = 1
                            stack.append(j)
                    elif region[j]:
                        on_hair += 1
                    else:
                        on_other += 1
            if on_other * ENCLOSED_ISLAND <= on_hair:
                for i in island:
                    region[i] = cls[i] = CORE

    near = halo(bytes(255 if c in HAIR else 0 for c in region), size)
    streaks()
    return region


def pull_of(region, strong, size):
    """How much of the recolour each pixel of the hair takes, 0 to 255: the whole of it where the hair is plainly pink or
    salmon, and from there along the strand REACH of the frame's shorter side; over the next FADE of it it fades out. Her
    crown and her bangs are navy in both versions: far up the strand, they stay as drawn."""
    w, h = size
    dist = [-1] * (w * h)
    queue = [i for i in range(w * h) if region[i] and strong[i]]
    for i in queue:
        dist[i] = 0
    head = 0
    while head < len(queue):
        i = queue[head]
        head += 1
        d = dist[i] + 1
        for j in beside(i, size):
            if j >= 0 and region[j] and dist[j] < 0:
                dist[j] = d
                queue.append(j)
    reach, fade = REACH * min(size), FADE * min(size)
    return bytes(255 if 0 <= d <= reach else round(255 * (1 - smooth(reach, reach + fade, d))) if d >= 0 else 0 for d in dist)


def recolour(data, size, region, cls, light, strong):
    """The picture with the hair of the region turned blue as far as `pull_of` says, and the blends at its edge made blends
    of the blue."""
    w, h = size
    out = bytearray(data)
    pull = pull_of(region, strong, size)

    def hls(i):
        return colorsys.rgb_to_hls(data[i * 3] / 255, data[i * 3 + 1] / 255, data[i * 3 + 2] / 255)

    def hair_hue(hue):
        """The hue of a hair pixel, from CORE_FROM: the salmon of a warm light lies past magenta, not before it."""
        return hue + 360 if hue < CORE_FROM else hue

    # the saturation of her hair by hue in this picture: a pixel fainter than that is partly what lies behind it, and keeps its share
    bins, every = [[] for _ in range(10)], []   # 12 degrees of hue each, from CORE_FROM
    for i in range(w * h):
        if region[i] in HAIR and pull[i] and light[i] > 51:
            bins[min(9, int((hair_hue(hls(i)[0] * 360) - CORE_FROM) / 12))].append(hls(i)[2])
            every.append(hls(i)[2])
    bins, every = [sorted(b) for b in bins], sorted(every)

    def reference(i):
        """The saturation of hair of the hue of `i`; 0 when this picture has too little of it to tell."""
        for values in (bins[min(9, int((hair_hue(hls(i)[0] * 360) - CORE_FROM) / 12))], every):
            if len(values) >= 200:
                return values[len(values) * 3 // 4]
        return 0.0

    def after(i):
        """The colour of pixel `i` once recoloured."""
        i3 = i * 3
        return out[i3] / 255, out[i3 + 1] / 255, out[i3 + 2] / 255

    def paint(i, turned, kept, share):
        """The pixel `i`: `kept` to the share 1 - `share`, `turned` to the share `share`."""
        i3 = i * 3
        for n in range(3):
            out[i3 + n] = round(255 * (kept[n] + share * (turned[n] - kept[n])))

    def turned(i):
        """The hair pixel `i` with the colour blue hair has at its hue and lightness."""
        hue, l, s = hls(i)
        hue = hair_hue(hue * 360)
        t = smooth(CORE_FROM, 258, hue)
        full = reference(i)
        share = min(1.0, s / full) if full else 1.0   # how much of the pixel is hair, the rest being what lies behind it
        s += t * (blue_saturation(l) * share - s)
        return colorsys.hls_to_rgb((hue + t * (blue_hue(l) - hue)) / 360, l, s)

    def blend(i, toward, base):
        """The pixel `i`, a blend of two pixels beside it, `toward` and `base`: the same share of each, `toward` turned blue."""
        i3, t3, b3 = i * 3, toward * 3, base * 3
        way = [data[t3 + n] - data[b3 + n] for n in range(3)]
        length = sum(c * c for c in way)
        if length < 900:   # the two are one colour here: nothing to split
            return
        share = max(0.0, min(1.0, sum((data[i3 + n] - data[b3 + n]) * way[n] for n in range(3)) / length))
        paint(i, after(toward), after(base), share)

    def lean(i, toward, base):
        """The pixel `i` as much the hair pixel `toward` as it is nearer to it than to the pixel `base` behind the hair: by
        their distance, not along the line between them, for skin and a door shade into the strand gradually."""
        i3, t3, b3 = i * 3, toward * 3, base * 3
        to_hair = sum((data[i3 + n] - data[t3 + n]) ** 2 for n in range(3))
        to_base = sum((data[i3 + n] - data[b3 + n]) ** 2 for n in range(3))
        paint(i, after(toward), after(base), to_base / (to_hair + to_base))   # at the hair itself 1, behind it 0

    def shade(i, hair):
        """The pixel `i`, the hair pixel `hair` darkened by its outline: the blue as much darker."""
        k = min(1.0, sum(data[i * 3:i * 3 + 3]) / max(1, sum(data[hair * 3:hair * 3 + 3])))
        paint(i, after(hair), (0.0, 0.0, 0.0), k)

    def nearest(i, test):
        """The nearest pixel within NEAR + 1 px of `i` that passes `test`: its squared distance and it, or None."""
        found = None
        x, y = i % w, i // w
        for j in within_reach(i, NEAR + 1, size):
            d = (j % w - x) ** 2 + (j // w - y) ** 2
            if test(j) and (found is None or d < found[0]):
                found = (d, j)
        return found

    # the share of the recolour about each pixel: what lies within NEAR of the hair takes the most the hair has there
    around = halo(bytes(pull[i] if region[i] in HAIR else 0 for i in range(w * h)), size)
    for i in range(w * h):
        kind = region[i]
        if kind in HAIR and pull[i]:
            paint(i, turned(i), tuple(c / 255 for c in data[i * 3:i * 3 + 3]), pull[i] / 255)
        elif kind == DARK and around[i]:
            _, l, _ = hls(i)
            paint(i, colorsys.hls_to_rgb(blue_hue(l) / 360, l, blue_saturation(l)), tuple(c / 255 for c in data[i * 3:i * 3 + 3]),
                  around[i] / 255)

    def hair_near(j):
        return region[j] in HAIR and light[j] > 64 and pull[j] > 0

    def line_near(j):
        return region[j] == DARK and around[j] > 0

    def room_near(j):
        """What lies behind the ends, well clear of them: skin, the room, a shadow on skin."""
        return not region[j] and (cls[j] not in SOFT or not around[j])

    for i in range(w * h):
        if region[i] or not around[i] or cls[i] not in SOFT:
            continue
        hair = nearest(i, hair_near)
        if cls[i] != EDGE:   # by a salmon strand: the strand's soft edge, a highlight of it, or skin or the door beside it
            if hair is None:
                continue
            line = nearest(i, line_near)
            behind = nearest(i, room_near)
            if line:
                blend(i, hair[1], line[1])
            elif behind is None:
                paint(i, turned(i), tuple(c / 255 for c in data[i * 3:i * 3 + 3]), around[i] / 255)   # a pocket of the strand's own light
            else:
                lean(i, hair[1], behind[1])
            continue
        line = nearest(i, line_near)
        behind = nearest(i, lambda j: not region[j] and cls[j] != EDGE)   # skin, the room, a shadow on skin
        if hair and hair[0] <= NEAR:   # by the hair: the ends blend into their outline or into what lies behind them
            i3, k3 = i * 3, hair[1] * 3
            darker = sum(data[i3:i3 + 3]) < sum(data[k3:k3 + 3]) - 3 * 25
            if line:
                blend(i, hair[1], line[1])
            elif darker:
                shade(i, hair[1])
            elif behind:
                blend(i, hair[1], behind[1])
        elif line and behind:          # by the outline only: the outline blends into skin or the room
            blend(i, line[1], behind[1])
    return Image.frombytes("RGB", size, bytes(out))


def to_blue(im, keep, salmon, strand=()):
    """The picture with the ends of her hair turned blue; `keep`, `salmon` and `strand` are boxes of the frame (fractions): what
    must not change, where a warm light made her tips salmon, and where something in front of the hair cuts off a piece of it."""
    data = im.tobytes()
    cls, chroma, light, strong = classify(data, im.size, keep, salmon, strand)
    return recolour(data, im.size, hair_region(cls, chroma, strong, light, data, im.size), cls, light, strong)


def to_pink(im, begins, full):
    w, h = im.size
    src, twin = im.load(), Image.new("RGB", (w, h))
    dst = twin.load()
    for y in range(h):
        by_height = smooth(begins, full, y / h)
        for x in range(w):
            dst[x, y] = pink_ends(*src[x, y], by_height)
    return twin


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("picture", type=Path)
    ap.add_argument("twin", type=Path, help="the result: the _pink twin, or with --blue the blue base")
    ap.add_argument("--from", dest="begins", type=float, default=0.58, help="blue -> pink: where the ends begin (a fraction of the height)")
    ap.add_argument("--to", dest="full", type=float, default=0.80, help="blue -> pink: where they are fully pink")
    ap.add_argument("--blue", action="store_true", help="pink -> blue: the base of a frame drawn pink at once")
    ap.add_argument("--keep", type=float, nargs=4, action="append", default=[], metavar=("X0", "Y0", "X1", "Y1"),
                    help="pink -> blue: a box (fractions of the frame) that must not change, one per flag")
    ap.add_argument("--salmon", type=float, nargs=4, action="append", default=[], metavar=("X0", "Y0", "X1", "Y1"),
                    help="pink -> blue: a box (fractions of the frame) where a warm light made her tips salmon, one per flag")
    ap.add_argument("--strand", type=float, nargs=4, action="append", default=[], metavar=("X0", "Y0", "X1", "Y1"),
                    help="pink -> blue: a box (fractions of the frame) where something in front of the hair cuts off a pale piece "
                         "of a strand: there it is hair, one per flag")
    ap.add_argument("--lossless", action="store_true", help="write a .webp result without loss (the source is stored so)")
    ap.add_argument("--quality", type=int, default=88, help="the quality of a .webp result (that of tools/art/generate.py)")
    a = ap.parse_args()
    im = Image.open(a.picture).convert("RGB")
    out = to_blue(im, a.keep, a.salmon, a.strand) if a.blue else to_pink(im, a.begins, a.full)
    a.twin.parent.mkdir(parents=True, exist_ok=True)
    if a.twin.suffix.lower() == ".webp":
        out.save(a.twin, quality=a.quality, lossless=a.lossless)
    else:
        out.save(a.twin)
    print(f"{a.twin} {out.width}x{out.height}")


if __name__ == "__main__":
    main()
