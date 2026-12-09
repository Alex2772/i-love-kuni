#!/usr/bin/env python3
"""Two pictures of one composition in one frame, cut down the middle by a jagged zigzag tear (`gen: split` of
tools/art/generate.py, docs/art/README.md).

The engine's panels are quads (Panel::quad): it has no zigzag border, so the split is baked into one picture. The left
half comes from `left`, the right half from `right` (scaled to the size of `left`); between them a white torn gap with
an ink line on each edge, like a manga page ripped in two.

    tools/music/.venv/bin/python tools/art/zigzag_split.py art/base/<left>.webp data/img/<right>.webp data/img/<out>.webp

`--teeth` is how many zigzag points run down the tear, `--amp` how far they swing (a fraction of the width), `--gap` the
white gap (a fraction of the width); `--seed` makes the small jitter of the points repeat.
"""
import argparse
import subprocess

import numpy as np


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


def tear_line(w, h, teeth, amp, seed):
    """x of the tear for every row: a zigzag around the middle, the points jittered a little so it reads as torn."""
    rng = np.random.default_rng(seed)
    ys = np.linspace(0, h - 1, teeth * 2 + 1)
    xs = w * 0.5 + np.where(np.arange(len(ys)) % 2 == 0, -1.0, 1.0) * amp * w
    xs += rng.uniform(-0.35, 0.35, len(xs)) * amp * w
    ys[1:-1] += rng.uniform(-0.25, 0.25, len(ys) - 2) * (h / (teeth * 2))
    rows = np.arange(h, dtype=np.float32)
    return np.interp(rows, ys, xs), np.gradient(np.interp(rows, ys, xs))


def split(left, right, teeth, amp, gap, line, seed):
    h, w, _ = left.shape
    x_tear, slope = tear_line(w, h, teeth, amp, seed)
    # distance from the tear across it (not along the row): a slanted tooth keeps the same width as an upright one
    d = (np.arange(w, dtype=np.float32)[None, :] - x_tear[:, None]) / np.sqrt(1 + slope[:, None] ** 2)
    half = gap * w * 0.5
    lw = line * w

    def cover(edge):   # 0..1 antialiased coverage of `d < edge`
        return np.clip(edge - d + 0.5, 0, 1)[..., None]

    out = right.copy()
    out = out * (1 - cover(half)) + 255 * cover(half)            # the white gap and everything left of it
    out = out * (1 - cover(-half)) + left * cover(-half)          # the left picture up to the gap
    ink = np.clip(lw * 0.5 - np.abs(np.abs(d) - half) + 0.5, 0, 1)[..., None]   # the ink line on both edges
    return out * (1 - ink) + 20 * ink


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("left")
    p.add_argument("right")
    p.add_argument("out")
    p.add_argument("--teeth", type=int, default=5)
    p.add_argument("--amp", type=float, default=0.035)
    p.add_argument("--gap", type=float, default=0.014)
    p.add_argument("--line", type=float, default=0.0035)
    p.add_argument("--seed", type=int, default=9)   # 9: the tear runs through the middle of his face in sozdatel_split
    a = p.parse_args()
    left = load(a.left)
    right = load(a.right, (left.shape[1], left.shape[0]))
    save(a.out, split(left, right, a.teeth, a.amp, a.gap, a.line, a.seed))


if __name__ == "__main__":
    main()
