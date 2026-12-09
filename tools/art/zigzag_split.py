#!/usr/bin/env python3
"""Two pictures of one composition in one frame, ripped apart by hand down the middle (`gen: split` of
tools/art/generate.py, docs/art/README.md).

The engine's panels are quads (Panel::quad): it has no torn border, so the tear is baked into one picture. The left
half comes from `left`, the right half from `right` (scaled to the size of `left`). The tear is not a clean zigzag
(author, 2026-12-09: «очень стерильный… ожидал что-то более неаккуратное, небрежное»): teeth of different sizes, a
skew, a white torn gap that widens and narrows, ragged fibrous paper edges, a broken ink line and small torn flecks
flying off it, like a manga page ripped in two in one jerk.

    tools/music/.venv/bin/python tools/art/zigzag_split.py art/base/<left>.webp art/base/<right>.webp data/img/<out>.webp

`--teeth` is about how many big teeth run down the tear, `--amp` how far they swing (a fraction of the width), `--gap`
the mean white gap (a fraction of the width), `--skew` how far the bottom of the tear drifts right of the top,
`--through X Y` a point the tear must cross (his face); `--seed` makes the randomness repeat.
"""
import argparse
import subprocess

import numpy as np
from scipy import ndimage


def load(path, size=None):
    if size is None:
        size = tuple(map(int, subprocess.check_output(["magick", "identify", "-format", "%w %h", path]).split()))
    w, h = size
    raw = subprocess.check_output(["magick", path, "-background", "white", "-flatten", "-resize", f"{w}x{h}!",
                                   "-depth", "8", "rgb:-"])
    return np.frombuffer(raw, np.uint8).reshape(h, w, 3).astype(np.float32)


def save(path, img):
    h, w, _ = img.shape
    data = np.clip(img + 0.5, 0, 255).astype(np.uint8).tobytes()
    subprocess.run(["magick", "-size", f"{w}x{h}", "-depth", "8", "rgb:-", "-quality", "90", path], input=data, check=True)


def noise(rng, shape, cells):
    """Smooth value noise in -1..1: a random grid of `cells` (rows, cols) blown up to `shape` with cubic splines."""
    grid = rng.uniform(-1, 1, (max(2, int(cells[0])), max(2, int(cells[1]))))
    zoom = (shape[0] / grid.shape[0], shape[1] / grid.shape[1])
    out = ndimage.zoom(grid, zoom, order=3, mode="reflect")[: shape[0], : shape[1]]
    return np.clip(out, -1.5, 1.5)


def fractal(rng, shape, cells, octaves):
    """Noise of several octaves, each twice as fine and half as strong: a rough, torn-looking edge."""
    out = np.zeros(shape, np.float32)
    for k in range(octaves):
        out += noise(rng, shape, (cells[0] * 2 ** k, cells[1] * 2 ** k)) / 2 ** k
    return out


def tear_line(rng, w, h, teeth, amp, skew, through):
    """x of the tear's spine for every row: big uneven teeth (different heights and depths) on a skewed line, shifted
    to run through the point `through` (fractions) when given."""
    n = teeth * 2 + 1
    steps = rng.uniform(0.45, 1.6, n - 1)   # tooth heights differ a lot
    ys = np.concatenate([[0], np.cumsum(steps)]) / steps.sum() * (h - 1)
    sides = np.where(np.arange(n) % 2 == 0, -1.0, 1.0)
    xs = w * (0.5 - skew / 2 + skew * ys / (h - 1)) + sides * rng.uniform(0.35, 1.6, n) * amp * w
    rows = np.arange(h, dtype=np.float32)
    spine = np.interp(rows, ys, xs).astype(np.float32)
    if through is not None:
        spine += through[0] * w - spine[min(h - 1, int(through[1] * h))]
    return spine


def flecks(rng, w, h, spine, gap, count):
    """Small torn scraps around the tear: white paper chips with an ink rim (mask of the chip, mask of the rim). Each
    chip is an irregular polygon of 3-5 corners, long and thin, flying off the tear."""
    chip = np.zeros((h, w), np.float32)
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    for _ in range(count):
        y = rng.uniform(0.03, 0.97) * h
        x = spine[int(y)] + rng.normal(0, 1) * gap * w * 1.5 + rng.choice([-1, 1]) * gap * w * rng.uniform(1.0, 3.5)
        r = rng.uniform(0.35, 1.1) * gap * w
        corners = rng.integers(3, 6)
        angles = np.sort(rng.uniform(0, 2 * np.pi, corners))
        radii = r * rng.uniform(0.4, 1.3, corners) * np.where(np.arange(corners) % 2 == 0, 1.6, 0.6)
        px, py = x + radii * np.cos(angles), y + radii * np.sin(angles)
        x0, x1 = int(max(0, px.min() - 2)), int(min(w, px.max() + 3))
        y0, y1 = int(max(0, py.min() - 2)), int(min(h, py.max() + 3))
        if x0 >= x1 or y0 >= y1:
            continue
        sx, sy = xx[y0:y1, x0:x1], yy[y0:y1, x0:x1]
        inside = np.ones_like(sx, bool)
        area = np.sum(px * np.roll(py, -1) - np.roll(px, -1) * py)
        for k in range(corners):   # a convex-ish polygon: inside every edge (orientation from the signed area)
            ax, ay, bx, by = px[k], py[k], px[(k + 1) % corners], py[(k + 1) % corners]
            inside &= ((bx - ax) * (sy - ay) - (by - ay) * (sx - ax)) * np.sign(area) >= 0
        chip[y0:y1, x0:x1] = np.maximum(chip[y0:y1, x0:x1], inside)
    chip = ndimage.gaussian_filter(chip, 0.6)
    rim = np.clip(ndimage.grey_dilation(chip, size=(3, 3)) - chip, 0, 1)
    return chip, rim


def split(left, right, teeth, amp, gap, skew, seed, through=None):
    rng = np.random.default_rng(seed)
    h, w, _ = left.shape
    spine = tear_line(rng, w, h, teeth, amp, skew, through)
    xx = np.arange(w, dtype=np.float32)[None, :]

    # the spine wobbles in 2D (overhangs, little bays), then each paper edge gets its own finer roughness
    wobble = fractal(rng, (h, w), (h / 90, w / 90), 3) * amp * w * 0.35
    field = xx - spine[:, None] + wobble
    half = gap * w * 0.5 * (1 + 0.8 * noise(rng, (h, 1), (h / 120, 1)))           # the gap widens and narrows
    edge_l = -half - np.abs(fractal(rng, (h, w), (h / 14, w / 30), 4)) * gap * w * 0.9
    edge_r = half + np.abs(fractal(rng, (h, w), (h / 14, w / 30), 4)) * gap * w * 0.9

    def below(edge, d):   # antialiased coverage of d < edge
        return np.clip(edge - d + 0.5, 0, 1)

    take_left = below(edge_l, field)
    take_right = below(field, edge_r)

    # torn paper shows its white fibrous core along each edge: a feathered white fringe of short streaks across the tear
    streaks = noise(rng, (h, w), (h / 2.2, w / 40)) * 0.6 + noise(rng, (h, w), (h / 5, w / 14)) * 0.4
    fringe = gap * w * (1.1 + 0.9 * noise(rng, (h, 1), (h / 40, 1)))
    fib_l = np.clip(1 - (edge_l - field) / fringe, 0, 1) * take_left
    fib_r = np.clip(1 - (field - edge_r) / fringe, 0, 1) * take_right
    fibers = np.clip((np.maximum(fib_l, fib_r) - 0.25) * 1.6 + streaks * 0.6, 0, 1) * np.maximum(fib_l, fib_r)

    out = np.full_like(left, 255.0)
    out = out * (1 - take_left[..., None]) + left * take_left[..., None]
    out = out * (1 - take_right[..., None]) + right * take_right[..., None]
    out = out * (1 - fibers[..., None] * 0.9) + 250 * fibers[..., None] * 0.9

    # a broken ink line on the very edge of each piece, thicker and thinner along the tear, with gaps
    line_w = w * 0.0032 * (1 + 0.7 * noise(rng, (h, 1), (h / 25, 1)))
    breaks = (noise(rng, (h, 1), (h / 18, 1)) > -0.55).astype(np.float32)
    ink_l = np.clip(line_w * 0.5 - np.abs(field - edge_l) + 0.5, 0, 1) * breaks
    ink_r = np.clip(line_w * 0.5 - np.abs(field - edge_r) + 0.5, 0, 1) * breaks
    ink = np.maximum(ink_l, ink_r)[..., None]
    out = out * (1 - ink) + 22 * ink

    # a faint shadow the lifted right piece throws into the gap
    shadow = np.clip(1 - (edge_r - field) / (gap * w * 0.8), 0, 1) * (field < edge_r) * (field > edge_l)
    out *= 1 - shadow[..., None] * 0.18

    chip, rim = flecks(rng, w, h, spine, gap, 11)
    out = out * (1 - chip[..., None]) + 252 * chip[..., None]
    out = out * (1 - rim[..., None]) + 22 * rim[..., None]
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("left")
    p.add_argument("right")
    p.add_argument("out")
    p.add_argument("--teeth", type=int, default=6)
    p.add_argument("--amp", type=float, default=0.045)
    p.add_argument("--gap", type=float, default=0.012)
    p.add_argument("--skew", type=float, default=0.06)
    p.add_argument("--seed", type=int, default=9)
    p.add_argument("--through", type=float, nargs=2, metavar=("X", "Y"), help="the tear runs through this point (fractions)")
    a = p.parse_args()
    left = load(a.left)
    right = load(a.right, (left.shape[1], left.shape[0]))
    save(a.out, split(left, right, a.teeth, a.amp, a.gap, a.skew, a.seed, a.through))


if __name__ == "__main__":
    main()
