"""The final choice, round 3: four base + `choice` layer pairs on the author's hum (~/Downloads/finale.mid, a chiptune).

The hum: ~69 bpm, C major, an ostinato of one beat, low note (8th) - G (16th) - B (16th), the low note C under C and
F, E under Em; G-B stays on top. Its bars alternate, C Em C Em (the bass hummed later doubled them, C C Em Em: not the
idea, the author 2026-12-18). From 0:29 a second layer comes in: the bass and the sustained chords; its second half
moves to Fmaj7, F/C, Em7. The tune is Kuni's theme note for note (render.MEL_A/MEL_B/MEL_OUTRO, the author: the theme
either whole or not at all). 24 bars, 83.5 s:

    intro  C  Em C  Em                       the ostinato
    A      F  Em Am Em F  Em Am  Am/E        MEL_A; the ostinato alternates C E C E (the hum), the bass is the theme's
    B      F  C  F/C Esus|E7 F C F/C E7      MEL_B; E7 (G# in the ostinato) under the theme's G#
    outro  F  Em C  Em                       MEL_OUTRO, back into the intro

Every base is the small game: the hum's ostinato on a soft pulse with echo (and in 1-3 the tune on a chip lead).
The layer is what that game turns into when the buttons appear. It may come in at any point of the loop (0.6 s), so
it carries nothing that needs a start: it doubles and harmonizes what is already playing, plus the hum's bass and chords.

    1 orchestra   chip tune -> strings, double bass, violins on the tune, cello counter-line, horns, choir in B, glockenspiel
    2 piano       music-box tune over the chip ostinato -> felt piano (the ostinato low, chords, the tune), cello, strings
    3 band        chip tune -> drums, electric bass, clean guitar with echo, lead guitar on the tune, pad, crash
    4 8-bit       the chip ostinato alone (the hum's first 29 s) -> the whole chip band: the tune, a second pulse a
                  third/sixth under it, triangle bass, noise drums, arpeggio, with strings and choir behind

    ~/.local/bin/uv run --with numpy --with scipy tools/music/finale_hum.py [1 2 3 4]
writes out/review/final-choice-v3/<n>-<name>.{before,after,switch}.ogg (switch: the base, the layer comes in mid-way).
The author picked 1 (orchestra): `finale_hum.py game` (or `render.py finale`) renders it into data/music/finale{,.choice}.ogg.
"""
from __future__ import annotations

import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import finale as F  # noqa: E402
import render as R  # noqa: E402
from synth import *  # noqa: E402,F403

OUT = os.path.join(R.ROOT, "out", "review", "final-choice-v3")
BPM = 69
SPB = 60 / BPM
BARS = 24
SEC = BARS * 4 * SPB

# (pad voicing low->high, bass root, the ostinato's three notes: low, mid, high)
H = {
    "C": ([52, 55, 60, 62], 36, (48, 55, 59)),     # Cadd9
    "Em": ([52, 55, 59, 62], 40, (52, 55, 59)),    # Em7
    "F": ([53, 57, 60, 64], 41, (48, 55, 59)),     # Fmaj7; the ostinato's C-G-B over it: Fmaj9#11, as hummed
    "F/C": ([53, 57, 60, 65], 36, (48, 55, 59)),
    "E7": ([52, 56, 59, 62], 40, (52, 56, 59)),    # the theme's G# (MEL_B bars 4 and 8): G goes up to G#
    "Esus": ([52, 57, 59, 64], 40, (52, 57, 59)),  # its A before the G#
    "Am": ([52, 57, 60, 64], 45, (48, 55, 59)),    # Am9 with the ostinato's C-G-B
    "Am/E": ([52, 57, 60, 64], 40, (52, 55, 59)),
}
# The ostinato's low note alternates bar by bar, C E C E, as in the first 29 s of the hum (its bass doubled the bars,
# C C Em Em, which was not the idea). C-G-B sits on F, C and Am alike, so under the theme the layer's bass gives it
# Kuni's own harmony (PROG_A: Fmaj9 Em7 Am9 Dm9, the Dm9 turned into Em / Am/E to keep the E figure) and the base still
# sounds as the hum. Per bar: [(beat, chord)].
FORM = [[(0, c)] for c in ("C", "Em", "C", "Em")]                                       # intro: the ostinato
FORM += [[(0, c)] for c in ("F", "Em", "Am", "Em", "F", "Em", "Am", "Am/E")]            # MEL_A
FORM += [[(0, c)] for c in ("F", "C", "F/C")] + [[(0, "Esus"), (2, "E7")]]               # MEL_B
FORM += [[(0, c)] for c in ("F", "C", "F/C", "E7")]
FORM += [[(0, c)] for c in ("F", "Em", "C", "Em")]                                      # MEL_OUTRO
A_AT, B_AT, OUT_AT = 4, 12, 20
TUNE = [[]] * A_AT + R.MEL_A + R.MEL_B + R.MEL_OUTRO   # Kuni's theme, written in C like the hum


def segments():
    """[(bar, beat, beats, voicing, bass, ostinato notes)]."""
    out = []
    for bi, bar in enumerate(FORM):
        for k, (beat, name) in enumerate(bar):
            end = bar[k + 1][0] if k + 1 < len(bar) else 4
            v, root, ost = H[name]
            out.append((bi, beat, end - beat, v, root, ost))
    return out


def harm():
    """finale.py's harmony format: [(bar, beat, beats, voicing, bass)]."""
    return [(b, beat, ln, v, root) for b, beat, ln, v, root, _ in segments()]


def chord_at(bar, beat):
    return H[[name for b, name in FORM[bar] if b <= beat][-1]]


def pcs_at(bar, beat):
    v, root, ost = chord_at(bar, beat)
    return {x % 12 for x in v} | {x % 12 for x in ost} | {root % 12}


def second_voice():
    """Under every theme note the nearest chord tone 3 to 9 semitones below."""
    return [[(b, next((m - k for k in range(3, 10) if (m - k) % 12 in pcs_at(bi, b)), m - 3), ln) for b, m, ln in bar]
            for bi, bar in enumerate(TUNE)]


def counter_line():
    """A slow cello/horn line: per chord its 3rd or 7th in 52-64, moving as little as possible."""
    out, prev = [], 60
    for bi, bar in enumerate(FORM):
        notes = []
        for k, (beat, name) in enumerate(bar):
            v, root, _ = H[name]
            end = bar[k + 1][0] if k + 1 < len(bar) else 4
            tones = {x % 12 for x in v}
            guide = [m for m in range(52, 65) if m % 12 in tones and (m - root) % 12 in (3, 4, 5, 10, 11)]
            guide = guide or [m for m in range(52, 65) if m % 12 in tones]
            prev = min(guide, key=lambda m: (abs(m - prev) or 13, m))
            notes.append((beat, prev, end - beat))
        out.append(notes)
    return out


COUNTER = counter_line()


def ostinato(tl, inst, gain, octave=12, vel=0.5, pan_pos=0.0, swell=None):
    """The hum's figure on every beat: low (8th), G (16th), B (16th)."""
    for bi, beat, ln, v, root, (low, mid, high) in segments():
        for q in range(int(ln)):
            at = (bi * 4 + beat + q) * SPB
            g = gain * (swell(bi) if swell else 1.0)
            accent = 1.08 if beat + q == 0 else 1.0
            for off, m, d, vv in ((0, low, .5, vel * accent), (.5, mid, .25, vel * 0.8), (.75, high, .25, vel * 0.85)):
                tl.add(inst(m + octave, d * SPB, vv), at + off * SPB, g, pan_pos)


def echoed(x, delay=0.75, fb=0.3, taps=3, wet=0.3):
    return x + wet * delay_echo(x, SPB * delay, feedback=fb, taps=taps, pingpong=True)


def chip_ostinato_bus(gain=1.0):
    tl = Timeline(SEC)
    ostinato(tl, F.chip_arp, gain, octave=12, vel=0.55)
    return echoed(tl.loop(), 0.5, 0.28, 3, 0.35)


def chip_lead_bus():
    tl = Timeline(SEC)
    F.play(tl, np.random.default_rng(3), TUNE, SPB, R.chip, 1.0, 0.05, vel=0.75, legato=0.95, jitter=0.0)
    return echoed(tl.loop(), 0.75, 0.3, 3, 0.28)


def noise_hit(kind, vel, seed):
    """Chip noise channel: a short burst (hat), a longer one with a pitch body (snare), a sine drop (kick)."""
    if kind == "kick":
        n = n_samples(0.18)
        t = t_axis(n)
        f = 55 + 90 * np.exp(-t / 0.03)
        return np.sin(TAU * np.cumsum(f) / SR) * np.exp(-t / 0.07) * vel
    n = n_samples(0.05 if kind == "hat" else 0.16)
    t = t_axis(n)
    x = noise(n, seed)
    x = sos_filter(x, "highpass", 6000 if kind == "hat" else 1500, 2)
    x = np.round(x * 6) / 6  # a little crunch, like the 4-bit channel
    return x * np.exp(-t / (0.015 if kind == "hat" else 0.05)) * vel


def string_bed(tl, gain, seed, from_bar=0):
    for bi, beat, ln, v, root in harm():
        if bi < from_bar:
            continue
        for k, m in enumerate(v + [v[-2] + 12]):
            tl.add(strings(m, ln * SPB, 0.5, attack=0.9, rel=1.3, voices=3, seed=seed + k), (bi * 4 + beat) * SPB, gain)


def bass_line(tl, inst, gain, pattern="whole"):
    """The hum's second layer: the root held through the bar (pattern 'whole'), or root on 1 and the fifth on the and
    of 3 ('ballad'), or eighths ('drive')."""
    for bi, beat, ln, v, root in harm():
        at = (bi * 4 + beat) * SPB
        if pattern == "whole" or ln < 4:
            tl.add(inst(root, ln * SPB * 0.97, 0.7), at, gain)
        elif pattern == "ballad":
            tl.add(inst(root, 2.4 * SPB, 0.72), at, gain)
            tl.add(inst(root + 7, 1.4 * SPB, 0.6), at + 2.5 * SPB, gain)
        else:
            for e in range(8):
                tl.add(inst(root + (12 if e == 6 else 0), 0.45 * SPB, 0.7 if e % 2 == 0 else 0.55), at + e * .5 * SPB,
                       gain)


def choir(tl, gain, bars, seed):
    for bi, beat, ln, v, root in harm():
        if bars[0] <= bi < bars[1]:
            for k, m in enumerate(v[-2:]):
                tl.add(R.choir_soft(m + 12, ln * SPB, 0.5, attack=0.8, rel=1.4, seed=seed + k), (bi * 4 + beat) * SPB,
                       gain)


def timpani_at(tl, bars, gain=0.5):
    for b in bars:
        root = next(h[4] for h in harm() if h[0] == b)
        tl.add(timpani(F.timp_of(root), 0.7, 3.0), b * 4 * SPB, gain)


# ---------------------------------------------------------------- 1: chip tune -> orchestra

def v1_orchestra():
    rng = np.random.default_rng(301)
    ost, lead = chip_ostinato_bus(), chip_lead_bus()
    base = F.mix({"lead": lead, "ost": ost}, lead, {"lead": 0, "ost": -5}, 311, wet=0.2)

    bed, low, vln, cel, hrn, cho, glk, perc = (Timeline(SEC) for _ in range(8))
    string_bed(bed, 0.11, 50)
    bass_line(low, lambda m, d, v: strings(m, d, v, attack=0.3, rel=0.9, voices=2, seed=59), 0.3)
    bass_line(low, lambda m, d, v: soft_bass(m, d, v), 0.4)
    F.play(vln, rng, TUNE[:B_AT], SPB, F.violin_sect, 0.4, -0.15, vel=0.6, legato=1.03)          # A: unison
    F.play(vln, rng, TUNE[B_AT:], SPB, F.violin_sect, 0.45, -0.15, vel=0.66, legato=1.03, first=B_AT)
    F.play(vln, rng, F.shift(TUNE[B_AT:OUT_AT], -12), SPB, F.violin_sect, 0.3, 0.2, vel=0.6, legato=1.03, first=B_AT)  # violas
    F.play(cel, rng, COUNTER, SPB, F.cello, 0.5, 0.25, vel=0.7, legato=1.02)
    for bi, bar in enumerate(COUNTER):
        if B_AT <= bi < OUT_AT:
            for b, m, ln in bar:
                hrn.add(F.horn(m, ln * SPB, 0.6, seed=bi), (bi * 4 + b) * SPB, 1.0, -0.2)
    choir(cho, 0.14, (B_AT, OUT_AT), 70)
    ostinato(glk, lambda m, d, v: bell(m, 0.25, v, rel=0.8), 1.0, octave=24, vel=0.45, pan_pos=0.3)
    timpani_at(perc, (A_AT, B_AT, OUT_AT))
    layer = F.mix({"bed": bed, "low": low, "vln": vln, "cello": cel, "horn": hrn, "choir": cho, "glk": glk,
                   "perc": perc}, base,
                  {"bed": -4, "low": -5, "vln": -3.5, "cello": -6, "horn": -9, "choir": -10, "glk": -15, "perc": -11},
                  312)
    return base, layer


# ---------------------------------------------------------------- 2: music box -> felt piano

def v2_piano():
    rng = np.random.default_rng(302)
    ost = chip_ostinato_bus()
    tune = Timeline(SEC)
    F.play(tune, rng, TUNE, SPB, F.box, 1.0, 0.1, vel=0.72, jitter=0.0)
    F.play(tune, rng, F.shift(TUNE, 12), SPB, F.box, 0.3, 0.3, vel=0.6, jitter=0.0)
    tune_x = echoed(tune.loop(), 0.75, 0.25, 2, 0.2)
    base = F.mix({"tune": tune_x, "ost": ost}, tune_x, {"tune": 0, "ost": -4}, 321, wet=0.25)

    pno, pmel, cel, bed, low = (Timeline(SEC) for _ in range(5))
    ostinato(pno, F.felt, 1.0, octave=0, vel=0.45, pan_pos=-0.2)    # the hum's own register
    for bi, beat, ln, v, root in harm():                             # the hum's held chords
        at = (bi * 4 + beat) * SPB
        for k, m in enumerate(v):
            pno.add(F.felt(m + 12, ln * SPB, 0.32), at + 0.012 * k, 0.6, 0.15 + 0.1 * k)
        pno.add(F.felt(root, ln * SPB, 0.5), at, 0.8, -0.1)
    F.play(pmel, rng, TUNE, SPB, F.felt, 1.0, 0.1, vel=0.66, legato=1.2)
    F.play(pmel, rng, F.shift(TUNE[B_AT:OUT_AT], -12), SPB, F.felt, 0.5, 0.0, vel=0.55, legato=1.2, first=B_AT)
    F.play(cel, rng, COUNTER, SPB, F.cello, 0.5, 0.25, vel=0.7, legato=1.02)
    string_bed(bed, 0.1, 80)
    bass_line(low, lambda m, d, v: strings(m - 12, d, v, attack=0.4, rel=1.0, voices=2, seed=89), 0.3)
    layer = F.mix({"pno": pno, "pmel": pmel, "cello": cel, "bed": bed, "low": low}, base,
                  {"pno": -4, "pmel": -2, "cello": -5, "bed": -7, "low": -9}, 322, wet=0.3)
    return base, layer


# ---------------------------------------------------------------- 3: chip tune -> band

def guitar_tune(bars, first, gain):
    """The tune on an overdriven lead guitar, one phrase per two bars."""
    tl = Timeline(SEC)
    for p in range(0, len(bars), 2):
        notes = []
        for k in (0, 1):
            for b, m, ln in bars[p + k]:
                notes.append((((p + k) * 4 + b) * SPB, m - 12, ln * SPB * 0.98, "h" if b == 0 and k == 0 else ""))
        t0 = notes[0][0]
        rel = [(s - t0, m, d, a) for s, m, d, a in notes]
        tl.add(R.lead_guitar(rel, vel=0.75, seed=p), first * 4 * SPB + t0, gain)
    return tl


def v3_band():
    rng = np.random.default_rng(303)
    ost, lead = chip_ostinato_bus(), chip_lead_bus()
    base = F.mix({"lead": lead, "ost": ost}, lead, {"lead": 0, "ost": -5}, 331, wet=0.2)

    kit, bass, gtr, pad_tl, cym = (Timeline(SEC) for _ in range(5))
    for b in range(BARS):
        t0 = b * 4 * SPB
        full = b >= A_AT
        kit.add(kick(0.7), t0, 1.0)
        kit.add(kick(0.5), t0 + 2.5 * SPB, 1.0)
        kit.add(R.snare(0.55 if full else 0.35, seed=b), t0 + 2 * SPB, 0.8, 0.05)  # half time: snare on 3
        for e in range(8):
            kit.add(hat(0.2 if e % 2 else 0.28, seed=b * 8 + e), t0 + e * .5 * SPB, 0.55, -0.25)
        if b + 1 in (A_AT, B_AT, OUT_AT):  # a small fill into each section
            for k, s in enumerate((3, 3.25, 3.5, 3.75)):
                kit.add(R.snare(0.35 + 0.08 * k, seed=900 + b * 4 + k), t0 + s * SPB, 0.7, 0.1 - 0.1 * k)
    for b in (A_AT, B_AT, OUT_AT):
        cym.add(R.crash(0.5, seed=b), b * 4 * SPB, 0.6, 0.3)
    bass_line(bass, lambda m, d, v: pluck(m, d, v, pos=0.25, rolloff=1.3, hf_damp=0.4, max_hz=2500, t60=2.0,
                                          rel=0.05, seed=int(m)), 1.0, pattern="drive")
    bass_line(bass, soft_bass, 0.25)
    clean = Timeline(SEC)
    ostinato(clean, R.clean_guitar, 1.0, octave=12, vel=0.5, pan_pos=-0.35)
    clean_x = echoed(clean.loop(), 0.75, 0.4, 4, 0.45)
    gtr_x = guitar_tune(TUNE[A_AT:OUT_AT], A_AT, 1.0).loop()
    for bi, beat, ln, v, root in harm():
        for k, m in enumerate(v):
            pad_tl.add(pad(m + 12, ln * SPB, 0.5, attack=0.6, rel=1.2, seed=100 + k), (bi * 4 + beat) * SPB, 1.0)
    layer = F.mix({"kit": kit, "bass": bass, "clean": clean_x, "gtr": gtr_x, "pad": pad_tl, "cym": cym}, base,
                  {"kit": -5, "bass": -5, "clean": -6, "gtr": -4, "pad": -11, "cym": -16}, 332, wet=0.18)
    return base, layer


# ---------------------------------------------------------------- 4: the ostinato alone -> the whole chip band

def v4_chip():
    rng = np.random.default_rng(304)
    base_tl = Timeline(SEC)
    ostinato(base_tl, F.chip_arp, 1.0, octave=12, vel=0.55)
    base_x = echoed(base_tl.loop(), 0.5, 0.35, 4, 0.45)
    base = F.mix({"ost": base_x}, base_x, {"ost": 0}, 341, wet=0.3)

    lead_x = chip_lead_bus()
    sec_tl, tri, drums, arp, bed, cho = (Timeline(SEC) for _ in range(6))
    F.play(sec_tl, rng, second_voice(), SPB, F.chip_arp, 1.0, -0.3, vel=0.5, legato=0.9, jitter=0.0)
    for bi, beat, ln, v, root in harm():
        at = (bi * 4 + beat) * SPB
        for q in range(int(ln * 2)):  # triangle bass in eighths, octave jumps
            tri.add(F.tri_bass(root + (12 if q % 2 else 0), 0.45 * SPB, 0.85), at + q * .5 * SPB, 1.0)
        up = [m + 24 for m in v]
        for s in range(int(ln * 4)):  # fast arpeggio, quiet, high
            arp.add(F.chip_arp(up[(0, 1, 2, 3, 2, 1)[s % 6]], 0.18 * SPB, 0.35), at + s * .25 * SPB, 1.0,
                    0.4 * np.sin(s * 0.9))
    for b in range(BARS):
        t0 = b * 4 * SPB
        for s in range(16):
            if s in (0, 6, 10):
                drums.add(noise_hit("kick", 0.8, 0), t0 + s * .25 * SPB, 1.0)
            if s in (4, 12):
                drums.add(noise_hit("snare", 0.6, b * 16 + s), t0 + s * .25 * SPB, 0.8)
            if s % 2 == 0:
                drums.add(noise_hit("hat", 0.3 if s % 4 else 0.4, b * 16 + s), t0 + s * .25 * SPB, 0.6, 0.2)
    string_bed(bed, 0.1, 60, from_bar=A_AT)
    choir(cho, 0.14, (B_AT, OUT_AT), 75)
    layer = F.mix({"lead": lead_x, "second": sec_tl, "tri": tri, "drums": drums, "arp": arp, "bed": bed,
                   "choir": cho}, base,
                  {"lead": 1, "second": -8, "tri": -4, "drums": -7, "arp": -13, "bed": -8, "choir": -11}, 342,
                  wet=0.22)
    return base, layer


# ---------------------------------------------------------------- render

VARIANTS = {"1": ("orchestra", v1_orchestra), "2": ("piano", v2_piano), "3": ("band", v3_band),
            "4": ("8bit", v4_chip)}
ENTER_BAR = 7  # the switch preview: the layer comes in mid-phrase, in the middle of A


def render(key):
    name, fn = VARIANTS[key]
    base, layer = F.master_pair(*fn(), together=-14.0)
    stem = os.path.join(OUT, f"{key}-{name}")
    for suffix, x in (("before", base), ("after", base + layer)):
        encode_ogg(x, f"{stem}.{suffix}.ogg")
        y = decode(f"{stem}.{suffix}.ogg")
        assert seam_ratio(x) < 1.5, (name, suffix, seam_ratio(x))
        print(f"{key}-{name}.{suffix:6s} {len(y) / SR:6.2f}s {measure_lufs(y, True):6.1f} LUFS "
              f"peak {20 * np.log10(np.max(np.abs(y))):5.1f} dBFS seam {seam_ratio(y):.2f}", flush=True)
    n = len(base)
    at = n_samples((ENTER_BAR * 4 + 1.3) * SPB)
    length = at + n
    ramp = np.clip((np.arange(length) - at) / n_samples(0.6), 0, 1)
    idx = np.arange(length) % n
    sw = base[idx] + layer[idx] * ramp[:, None]
    encode_ogg(fade(sw, 0.002, 3.0), f"{stem}.switch.ogg")
    print(f"{key}-{name}.switch: the layer comes in at {at / SR:.1f} s", flush=True)


def render_game():
    """The chosen candidate (1, orchestra, the author 2026-12-18) as the game's `finale`: finale.ogg, its `choice` stem
    (muted until the buttons, ChoiceStyle::musicLayers) and finale.json."""
    import json
    base, layer = F.master_pair(*v1_orchestra(), together=-14.0)
    for path, x in ((os.path.join(R.MUSIC, "finale.ogg"), base), (os.path.join(R.MUSIC, "finale.choice.ogg"), layer)):
        encode_ogg(x, path)
        y = decode(path)
        assert len(y) == len(x) and seam_ratio(x) < 1.5 and seam_ratio(y) < 1.5, path
        print(f"{os.path.basename(path):18s} loop {len(y) / SR:6.2f}s {measure_lufs(y, True):6.1f} LUFS "
              f"peak {20 * np.log10(np.max(np.abs(y))):5.1f} dBFS seam {seam_ratio(y):.2f}", flush=True)
    mixed = decode(os.path.join(R.MUSIC, "finale.ogg")) + decode(os.path.join(R.MUSIC, "finale.choice.ogg"))
    peak = 20 * np.log10(np.max(np.abs(mixed)))
    assert peak < -1 and seam_ratio(mixed) < 1.5, peak
    print(f"finale + choice    loop {len(mixed) / SR:6.2f}s {measure_lufs(mixed, True):6.1f} LUFS peak {peak:5.1f} dBFS")
    with open(os.path.join(R.MUSIC, "finale.json"), "w") as f:
        json.dump({"bpm": BPM, "stems": ["", "choice"], "muted": ["choice"], "loop": True, "quantized": False}, f)
        f.write("\n")


if __name__ == "__main__":
    if sys.argv[1:] == ["game"]:
        render_game()
        sys.exit()
    os.makedirs(OUT, exist_ok=True)
    for key in sys.argv[1:] or VARIANTS:
        render(key)
