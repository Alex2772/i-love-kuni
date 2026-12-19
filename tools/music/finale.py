"""The final choice (06_finale/03_morning/Final.cpp): a base loop and its `choice` layer, written together.

The layer comes up (0.6 s) the moment the buttons appear, wherever the base loop happens to be, so it never carries a
tune of its own: the base already sings, the layer only makes the same music big (strings on the same chords, a cello
counter-line, doublings of the base's tune, choir, timpani). Every note of both parts sits on the same harmony.

Four candidates, each a pair of stereo loops of the same length:
    1 piano     Kuni's theme on a lone felt piano -> strings, cello, violins an octave up, choir, timpani
    2 chip      the theme as a little game tune (pulse lead, chip arpeggio) -> the real band and orchestra under it, no cello
    3 morning   `morning` with its tunes taken out (harpsichord, strings, birds, e-piano) -> its tunes come back, bigger
    4 waltz     an original 3/4 waltz on Kuni's head motif, music box and harp -> strings, horns, glockenspiel, choir

    ~/.local/bin/uv run --with numpy --with scipy tools/music/finale.py [1 2 3 4]
writes out/review/final-choice-v2/<n>-<name>.{before,after,switch}.ogg (switch: the base, the layer comes in mid-way).
The author picked 2 (chip), then replaced it with finale_hum.py 1 (2026-12-18); `finale.py game` still renders this
one into data/music/finale{,.choice}.ogg, but `render.py finale` renders finale_hum.
"""
from __future__ import annotations

import functools
import json
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import render as R  # noqa: E402
from synth import *  # noqa: E402,F403

OUT = os.path.join(R.ROOT, "out", "review", "final-choice-v2")
TR = 2  # Kuni's theme is written in C; the morning plays it in D
FORM = R.PROG_A * 3 + R.PROG_B * 2 + R.PROG_A  # intro, theme A, theme B, outro: 24 bars, as `morning`

# A cello line under Kuni's theme (written in C, like the theme): mostly contrary motion, guide tones of each chord.
CELLO_A = [
    [(0, 57, 2), (2, 60, 2)], [(0, 59, 3), (3, 55, 1)], [(0, 60, 2), (2, 64, 2)], [(0, 62, 2), (2, 65, 2)],
    [(0, 64, 4)], [(0, 62, 2), (2, 59, 2)], [(0, 60, 3), (3, 59, 1)], [(0, 57, 2), (2, 60, 2)],
]
CELLO_B = [
    [(0, 62, 2), (2, 65, 2)], [(0, 64, 4)], [(0, 65, 2), (2, 64, 1), (3, 62, 1)], [(0, 64, 2), (2, 62, 2)],
    [(0, 62, 1), (1, 65, 1), (2, 69, 2)], [(0, 67, 2), (2, 64, 2)], [(0, 65, 2), (2, 60, 2)], [(0, 59, 2), (2, 56, 2)],
]
CELLO_OUT = [[(0, 57, 4)], [(0, 55, 4)], [(0, 57, 4)], [(0, 53, 2), (2, 55, 2)]]
CELLO = CELLO_OUT + CELLO_A + CELLO_B + CELLO_OUT
THEME = [[]] * 4 + R.MEL_A + R.MEL_B + R.MEL_OUTRO  # bar by bar over FORM


def harmony(prog, tr=TR, beats=4):
    """[(bar, beat, length in beats, voicing low->high, bass root)]."""
    out = []
    for bi, bar in enumerate(prog):
        for si, (beat, name) in enumerate(bar):
            end = bar[si + 1][0] if si + 1 < len(bar) else beats
            v, root = R.CH[name] if isinstance(name, str) else name
            out.append((bi, beat, end - beat, sorted(m + tr for m in v), root + tr))
    return out


def play(tl, rng, bars, spb, inst, gain, pan_pos=0.0, tr=0, vel=0.7, legato=1.0, jitter=0.003, beats=4, first=0):
    """Notes [(beat, midi, beats)] bar by bar; tight timing (the old layer drifted audibly)."""
    for bi, bar in enumerate(bars):
        for beat, m, ln in bar:
            v = vel * rng.uniform(0.92, 1.0) * (1.06 if beat == 0 else 1.0)
            tl.add(inst(m + tr, ln * spb * legato, v), ((first + bi) * beats + beat) * spb + R.human(rng, jitter),
                   gain, pan_pos)


def shift(bars, k):
    return [[(b, m + k, ln) for b, m, ln in bar] for bar in bars]


def norm(x, ref, rel_db):
    return x * (rms(ref) / max(rms(x), 1e-12)) * db(rel_db)


# ---------------------------------------------------------------- instruments

@functools.lru_cache(maxsize=None)
def _felt(m, dur, vel):
    f = midi_hz(m)
    t60 = float(np.clip(9.0 * (261.6 / f) ** 0.5, 2.5, 12.0))
    x = pluck(m, dur, vel, pos=0.19, rolloff=1.25, hf_damp=0.32, max_hz=min(6500, 2500 + 4000 * vel),
              t60=t60, rel=0.35, chorus_cents=0.6, seed=int(m))
    body = epiano(m, dur, vel * 0.8, bright=0.35, rel=0.35)
    out = np.zeros(max(len(x), len(body)))
    out[:len(x)] += 0.9 * x
    out[:len(body)] += 0.22 * body
    return out


def felt(m, dur, vel):
    """Felt (soft-hammer) piano: round, no bark, long ring. Cached."""
    return _felt(int(m), round(dur, 2), round(vel * 20) / 20)


@functools.lru_cache(maxsize=None)
def _harp(m, dur, vel):
    return pluck(m, dur, vel, pos=0.32, rolloff=1.35, hf_damp=0.25, max_hz=6000,
                 t60=float(np.clip(5.0 * (261.6 / midi_hz(m)) ** 0.5, 1.5, 7.0)), rel=0.6, seed=int(m) + 7)


def harp(m, dur, vel):
    return _harp(int(m), round(dur, 2), round(vel * 20) / 20)


@functools.lru_cache(maxsize=None)
def _box(m, dur, vel):
    """Music box comb: a pure tine with a little inharmonic ring and a soft tick."""
    f = midi_hz(m)
    n = n_samples(min(dur, 2.5) + 1.5)
    t = t_axis(n)
    x = np.sin(TAU * f * t) * np.exp(-t / 1.4) + 0.25 * np.sin(TAU * 5.4 * f * t) * np.exp(-t / 0.12)
    x += 0.12 * np.sin(TAU * 2 * f * t) * np.exp(-t / 0.5)
    return fade(x * (1 - np.exp(-t / 0.0015)) * vel ** 1.2)


def box(m, dur, vel):
    return _box(int(m), round(dur, 2), round(vel * 20) / 20)


@functools.lru_cache(maxsize=None)
def _chip_arp(m, dur, vel):
    """Soft 50% square, short: the game's arpeggio."""
    f = midi_hz(m)
    env = adsr(dur, 0.003, 0.12, 0.45, 0.05)
    n = len(env)
    ph = TAU * f * t_axis(n)
    x = sum(np.sin(k * ph) / k for k in range(1, int(4500 / f) + 1, 2))
    return x * env * vel * 0.5


def chip_arp(m, dur, vel):
    return _chip_arp(int(m), round(dur, 3), round(vel * 20) / 20)


@functools.lru_cache(maxsize=None)
def _tri_bass(m, dur, vel):
    env = adsr(dur, 0.004, 0.2, 0.8, 0.05)
    return triangle(midi_hz(m), len(env)) * env * vel


def tri_bass(m, dur, vel):
    return _tri_bass(int(m), round(dur, 3), round(vel * 20) / 20)


def horn(m, dur, vel, seed=0):
    """French horn-ish: a dark brass pad (slow attack, soft top, a little vibrato). Stereo."""
    p = pad(m, dur, vel, attack=0.35, rel=0.6, seed=seed)
    return np.stack([sos_filter(p[:, c], "lowpass", 900 + 900 * vel, 2) for c in (0, 1)], axis=1) * 2.4


def violin_sect(m, d, v, seed=21):
    return strings(m, d, v, attack=0.22, rel=0.7, voices=4, seed=seed)


def cello(m, d, v, seed=33):
    return strings(m, d, v, attack=0.25, rel=0.8, solo=True, seed=seed)


def string_bed(tl, harm, spb, gain, beats=4, top=True, seed=50):
    for bi, beat, ln, v, root in harm:
        at = (bi * beats + beat) * spb
        notes = v + ([v[-2] + 12] if top else [])
        for k, m in enumerate(notes):
            tl.add(strings(m, ln * spb, 0.5, attack=0.9, rel=1.3, voices=3, seed=seed + k), at, gain)


def timp_of(root):
    return 38 + (root - 38) % 12  # D2..C#3


def finish(tl, ir_seed, wet=0.28, t60=2.6, hp=40):
    x = circ_filter(tl.loop(), "highpass", hp, 2)
    x = reverb(x, reverb_ir(t60, damp_hz=5000, seed=ir_seed), wet=wet)
    return circ_filter(x, "lowpass", 13000, 2)


def orchestra_layer(spb, harm, seconds, rng, tune_a, tune_b, a_at, b_at, out_at, beats=4, seed=60,
                    choir_from=None, bars=24, b_shift=12, roll=True):
    """The shared bloom: strings on the chords, cello counter-line, basses, violins doubling the tune (unison in A,
    an octave up in B), a choir in B, timpani at the sections. Returns stems by name to balance."""
    bed, low, vln, cho, perc = (Timeline(seconds) for _ in range(5))
    string_bed(bed, harm, spb, 0.11, beats=beats, seed=seed)
    for bi, beat, ln, v, root in harm:
        at = (bi * beats + beat) * spb
        low.add(soft_bass(root, ln * spb * 0.97, 0.6), at, 0.42)
        low.add(strings(root, ln * spb, 0.5, attack=0.3, rel=0.9, voices=2, seed=seed + 9), at, 0.2)
        if choir_from is not None and choir_from[0] <= bi < choir_from[1]:
            for k, m in enumerate(v[-2:]):
                cho.add(R.choir_soft(m + 12 if m < 67 else m, ln * spb, 0.5, attack=0.8, rel=1.4, seed=seed + 20 + k),
                        at, 0.14)
    play(vln, rng, tune_a, spb, violin_sect, 0.45, -0.15, vel=0.62, legato=1.03, beats=beats, first=a_at)
    play(vln, rng, shift(tune_b, b_shift), spb, violin_sect, 0.42, -0.15, vel=0.66, legato=1.03, beats=beats, first=b_at)
    for bar in (0, a_at, b_at, out_at):
        r = next(h[4] for h in harm if h[0] == bar)
        perc.add(timpani(timp_of(r), 0.7, 3.0), bar * beats * spb, 0.5)
    if roll:  # a timpani roll into the B section (roll=False: its twelve felt thumps croaked)
        r = next(h[4] for h in harm if h[0] == b_at)
        for k in range(12):
            perc.add(timpani(timp_of(r), 0.15 + 0.045 * k, 0.6), ((b_at - 1) * beats + beats - 3 + k * 0.25) * spb, 0.5)
    return {"bed": bed, "low": low, "vln": vln, "choir": cho, "perc": perc}


def mix(parts, ref, levels, ir_seed, wet=0.3):
    """Sum the named Timelines at levels (dB to the reference RMS), with one shared hall."""
    out = 0
    for name, tl in parts.items():
        x = tl.loop() if isinstance(tl, Timeline) else tl
        if rms(x) > 1e-9:
            out = out + norm(x, ref, levels[name])
    out = circ_filter(out, "highpass", 38, 2)
    out = reverb(out, reverb_ir(2.8, damp_hz=5000, seed=ir_seed), wet=wet)
    return circ_filter(out, "lowpass", 13000, 2)


# ---------------------------------------------------------------- 1: lone piano -> orchestra

def v1_piano():
    bpm = 66
    spb = 60 / bpm
    sec = len(FORM) * 4 * spb
    harm = harmony(FORM)
    rng = np.random.default_rng(901)
    lh, rh = Timeline(sec), Timeline(sec)
    for bi, beat, ln, v, root in harm:
        at = (bi * 4 + beat) * spb
        bass = root + 12 if root < 40 else root
        fig = [bass, bass + 7, v[1], v[2], v[3], v[2], v[1], bass + 7]
        for e in range(int(ln * 2)):  # pedalled: every note rings to the chord change
            ring = (ln - e * 0.5) * spb + 0.2
            lh.add(felt(fig[e % 8], ring, (0.5 if e == 0 else 0.36) * rng.uniform(0.94, 1.0)),
                   at + e * 0.5 * spb + R.human(rng, 0.003), 1.0, -0.25 + 0.08 * (e % 4))
    play(rh, rng, shift(THEME, TR), spb, felt, 1.0, 0.1, vel=0.72, legato=1.15)
    play(rh, rng, shift(THEME[12:20], TR - 12), spb, felt, 0.45, 0.0, vel=0.6, legato=1.15, first=12)
    base = mix({"rh": rh, "lh": lh}, rh.loop(), {"rh": 0, "lh": -3.5}, 911, wet=0.32)

    parts = orchestra_layer(spb, harm, sec, rng, THEME[4:12], THEME[12:20], 4, 12, 20, choir_from=(12, 20))
    cel = Timeline(sec)
    play(cel, rng, shift(CELLO, TR - 12), spb, cello, 0.5, 0.2, vel=0.7, legato=1.02)
    parts["cello"] = cel
    layer = mix(parts, base, {"bed": -4, "low": -6, "vln": -3.5, "choir": -9, "perc": -9, "cello": -5}, 912)
    return base, layer


# ---------------------------------------------------------------- 2: game tune -> real band

def v2_chip(b_shift=0):
    """b_shift=12 was the first take: the violins an octave up in B (D7 on top) wailed over 0:40-1:07."""
    bpm = 72
    spb = 60 / bpm
    sec = len(FORM) * 4 * spb
    harm = harmony(FORM)
    rng = np.random.default_rng(902)
    arp, lead, bass = Timeline(sec), Timeline(sec), Timeline(sec)
    for bi, beat, ln, v, root in harm:
        at = (bi * 4 + beat) * spb
        up = [v[0] + 12, v[1] + 12, v[2] + 12, v[3] + 12]
        for s in range(int(ln * 4)):
            m = up[(0, 1, 2, 3, 2, 1, 2, 3)[s % 8]]
            arp.add(chip_arp(m, 0.2 * spb, 0.55 if s % 4 == 0 else 0.4), at + s * 0.25 * spb, 1.0,
                    0.3 * np.sin(s * 0.8))
        for q in range(int(ln)):
            bass.add(tri_bass(root if q % 2 == 0 else root + 7, 0.9 * spb, 0.8), at + q * spb, 1.0)
    play(lead, rng, shift(THEME, TR), spb, R.chip, 1.0, 0.05, vel=0.75, legato=0.95, jitter=0.0)
    box_tl = Timeline(sec)
    play(box_tl, rng, shift(THEME[12:24], TR + 12), spb, box, 1.0, 0.25, vel=0.7, jitter=0.0, first=12)
    lead_x = lead.loop()
    lead_x = lead_x + 0.28 * delay_echo(lead_x, spb * 0.75, feedback=0.3, taps=3, pingpong=True)
    base = mix({"lead": lead_x, "arp": arp, "bass": bass, "box": box_tl}, lead_x,
               {"lead": 0, "arp": -9, "bass": -8, "box": -9}, 921, wet=0.22)

    parts = orchestra_layer(spb, harm, sec, rng, THEME[4:12], THEME[12:20], 4, 12, 20, choir_from=(12, 20),
                            b_shift=b_shift, roll=False)
    keys, kit = Timeline(sec), Timeline(sec)
    for bi, beat, ln, v, root in harm:  # ballad piano: the chord on 1, again on the and of 2
        at = (bi * 4 + beat) * spb
        hits = [(0, min(ln, 2.5))] + ([(2.5, 1.5)] if ln >= 4 else [])
        for off, d in hits:
            for k, m in enumerate(v):
                keys.add(felt(m, d * spb, 0.5), at + off * spb + k * 0.012, 1.0, (k - 1.5) * 0.2)
    for b in range(4, 24):  # soft kit from the theme on
        t0 = b * 4 * spb
        kit.add(kick(0.65), t0, 1.0)
        kit.add(kick(0.45), t0 + 2.5 * spb, 1.0)
        for q in (1, 3):
            kit.add(brush(0.5, seed=b * 4 + q), t0 + q * spb, 0.9, 0.1)
        for e in range(8):
            kit.add(hat(0.18 if e % 2 else 0.26, seed=b * 8 + e), t0 + e * 0.5 * spb, 0.6, -0.2)
    parts.update(keys=keys, kit=kit)  # no cello here: the author wants the band without it
    layer = mix(parts, base, {"bed": -5, "low": -5, "vln": -4, "choir": -10, "perc": -16,
                              "keys": -5, "kit": -10}, 922, wet=0.26)
    return base, layer


# ---------------------------------------------------------------- 3: `morning` with its tunes taken out

def v3_morning():
    """R.morning() note for note (same rng order), the melodies routed to the layer."""
    bpm = R.MORNING_BPM
    spb = 60 / bpm
    bars = len(R.MORNING_PROG)
    tr = 2
    rng = np.random.default_rng(106)
    sec = bars * 4 * spb
    tl, tunes = Timeline(sec), Timeline(sec)
    for bi, beat, seg, name in R.segments(R.MORNING_PROG):
        notes, root = R.CH[name]
        notes = sorted(m + tr for m in notes)
        root += tr
        t0 = bi * 4 * spb + beat * spb
        if bi < 20:
            for e in range(int(seg * 2)):
                m = notes[(0, 2, 1, 3, 2, 1, 3, 2)[e % 8]] + (12 if e % 4 == 3 else 0)
                tl.add(harpsichord(m, 1.2 * spb, 0.4 * rng.uniform(0.85, 1.0), bright=0.6),
                       t0 + e * 0.5 * spb + R.human(rng, 0.006), 0.3, 0.35 * np.sin(e * 0.7))
            for k, m in enumerate(notes):
                tl.add(strings(m, seg * spb, 0.45, attack=0.9, rel=1.2, voices=2, seed=40 + k), t0, 0.09)
            tl.add(pizz(root, 0.7), t0, 0.4)
            if seg >= 4:
                tl.add(pizz(root + 7, 0.55), t0 + 2 * spb, 0.35)
        if bi >= 12:
            for k, m in enumerate(notes):
                tl.add(epiano(m, seg * spb * 0.95, 0.32 * rng.uniform(0.9, 1.05), bright=0.7),
                       t0 + k * 0.016, 0.42 if bi >= 20 else 0.3, (k - 1.5) * 0.25)
            if bi >= 20:
                tl.add(soft_bass(root, seg * spb * 0.9, 0.55), t0, 0.22)
    violin = lambda m, d, v: strings(m, d, v, attack=0.15, rel=0.6, solo=True, seed=9)
    R.place(tunes, rng, R.MEL_A, 4, bpm, violin, gain=0.45, transpose=tr, vel=0.7)
    R.place(tunes, rng, R.MEL_B, 12, bpm, lambda m, d, v: flute(m, d, v, seed=6), gain=0.4, transpose=tr, pan_pos=0.2)
    R.place(tunes, rng, R.MEL_B, 12, bpm, violin, gain=0.3, transpose=tr - 12, vel=0.6)
    R.place(tunes, rng, R.MEL_OUTRO, 20, bpm, lambda m, d, v: epiano(m, d, v, bright=1.0), gain=0.6, transpose=tr)
    birds = Timeline(sec)
    t = 1.0
    while t < sec - 1:
        if t < 20 * 4 * spb or rng.uniform() < 0.3:
            birds.add(R.bird(rng), t, rng.uniform(0.04, 0.09), rng.uniform(-0.8, 0.8))
        t += rng.uniform(2.5, 7.0)
    birds_x = reverb(birds.loop(), reverb_ir(1.5, damp_hz=6000, seed=28), wet=0.4)
    ir = reverb_ir(2.4, damp_hz=4500, seed=27)
    base = reverb(circ_filter(tl.loop(), "highpass", 40, 2), ir, wet=0.3)
    base = circ_filter(base, "lowpass", 12000, 2)
    # the layer: morning's own tunes, plus a piano on the same tune for the attack, plus the orchestra
    rng2 = np.random.default_rng(903)
    tune_x = reverb(circ_filter(tunes.loop(), "highpass", 40, 2), ir, wet=0.3)
    pno = Timeline(sec)
    play(pno, rng2, shift(THEME[4:20], TR), spb, felt, 1.0, 0.1, vel=0.66, legato=1.1, first=4)
    harm = harmony(R.MORNING_PROG)
    parts = orchestra_layer(spb, harm, sec, rng2, THEME[4:12], THEME[12:20], 4, 12, 20, choir_from=(12, 20))
    cel = Timeline(sec)
    play(cel, rng2, shift(CELLO, TR - 12), spb, cello, 0.5, 0.2, vel=0.7, legato=1.02)
    parts.update(cello=cel, piano=pno)
    bloom = mix(parts, base, {"bed": -5, "low": -6, "vln": -5, "choir": -10, "perc": -10, "cello": -6,
                              "piano": -4}, 932)
    layer = norm(tune_x, base, 0) + bloom
    return base + birds_x, layer


# ---------------------------------------------------------------- 4: the waltz

W = {  # D major: (voicing low->high, bass)
    "D": ([62, 66, 69, 76], 38), "D/F#": ([62, 66, 69, 74], 42), "Bm7": ([59, 62, 66, 69], 35),
    "G": ([55, 59, 62, 69], 43), "A": ([57, 61, 64, 69], 45), "Em7": ([55, 59, 62, 67], 40),
    "A7": ([55, 61, 64, 69], 45), "F#m7": ([57, 61, 64, 66], 42), "Gm6": ([55, 58, 62, 64], 43),
    "Asus": ([57, 62, 64, 69], 45),
}
W_HALF = ["D", "Bm7", "G", "A", "D/F#", "G", "Em7", "A7", "Bm7", "F#m7", "G", "D/F#", "Em7", "A7"]
W_PROG = ([[(0, W[c])] for c in W_HALF] + [[(0, W["G"]), (2, W["Gm6"])], [(0, W["D"])]]
          + [[(0, W[c])] for c in W_HALF] + [[(0, W["G"]), (2, W["Gm6"])], [(0, W["Asus"]), (2, W["A7"])]])
W_TUNE_A = [  # Kuni's head (E-G-A, here F#-A-B) turned into a waltz
    [(0, 78, 1.5), (1.5, 81, .5), (2, 83, 1)], [(0, 81, 2), (2, 78, 1)], [(0, 79, 1.5), (1.5, 78, .5), (2, 76, 1)],
    [(0, 76, 2), (2, 73, 1)], [(0, 74, 1.5), (1.5, 78, .5), (2, 81, 1)], [(0, 83, 2), (2, 86, 1)],
    [(0, 86, 1.5), (1.5, 83, .5), (2, 79, 1)], [(0, 81, 2), (2, 79, 1)], [(0, 78, 1.5), (1.5, 81, .5), (2, 83, 1)],
    [(0, 85, 2), (2, 81, 1)], [(0, 83, 1.5), (1.5, 81, .5), (2, 79, 1)], [(0, 78, 2), (2, 81, 1)],
    [(0, 83, 1), (1, 86, 1), (2, 83, 1)], [(0, 88, 2), (2, 85, 1)], [(0, 86, 1.5), (1.5, 83, .5), (2, 82, 1)],
    [(0, 81, 3)],
]
W_TUNE_B = W_TUNE_A[:8] + [
    [(0, 78, 1), (1, 81, 1), (2, 86, 1)], [(0, 85, 2), (2, 88, 1)], [(0, 86, 1.5), (1.5, 83, .5), (2, 79, 1)],
    [(0, 81, 2), (2, 78, 1)], [(0, 79, 1), (1, 83, 1), (2, 86, 1)], [(0, 85, 2), (2, 81, 1)],
    [(0, 83, 2), (2, 82, 1)], [(0, 81, 2), (2, 73, 1)],
]
W_CELLO_HALF = [
    [(0, 57, 3)], [(0, 62, 3)], [(0, 59, 3)], [(0, 61, 1.5), (1.5, 64, 1.5)], [(0, 57, 3)],
    [(0, 55, 1), (1, 59, 1), (2, 62, 1)], [(0, 62, 2), (2, 59, 1)], [(0, 61, 2), (2, 57, 1)], [(0, 62, 3)],
    [(0, 61, 3)], [(0, 59, 3)], [(0, 57, 3)], [(0, 55, 3)], [(0, 57, 1.5), (1.5, 61, 1.5)], [(0, 59, 2), (2, 58, 1)],
]
W_CELLO = W_CELLO_HALF + [[(0, 57, 3)]] + W_CELLO_HALF + [[(0, 57, 2), (2, 55, 1)]]


def v4_waltz():
    bpm = 84
    spb = 60 / bpm
    beats = 3
    sec = len(W_PROG) * beats * spb
    harm = harmony(W_PROG, tr=0, beats=beats)
    rng = np.random.default_rng(904)
    acc, mel = Timeline(sec), Timeline(sec)
    for bi, beat, ln, v, root in harm:
        at = (bi * beats + beat) * spb
        if beat == 0:
            acc.add(harp(root + 12 if root < 40 else root, beats * spb, 0.62), at, 1.0, -0.1)
        for q in range(int(beat) if beat else 1, int(beat + ln)):
            for k, m in enumerate(v[1:]):
                acc.add(harp(m, 0.9 * spb, 0.4), at + (q - beat) * spb + k * 0.01, 0.55, -0.3 + 0.2 * k)
    play(mel, rng, W_TUNE_A, spb, box, 1.0, 0.15, vel=0.72, jitter=0.0, beats=beats)
    play(mel, rng, W_TUNE_B, spb, lambda m, d, v: flute(m, d, v, seed=8), 0.9, 0.15, vel=0.68, beats=beats, first=16)
    play(mel, rng, shift(W_TUNE_B, 12), spb, box, 0.45, 0.25, vel=0.6, jitter=0.0, beats=beats, first=16)
    base = mix({"mel": mel, "acc": acc}, mel.loop(), {"mel": 0, "acc": -4}, 941, wet=0.3)

    bed, low, hrn, vln, glk, cho, perc, cel = (Timeline(sec) for _ in range(8))
    string_bed(bed, harm, spb, 0.11, beats=beats, seed=70)
    for bi, beat, ln, v, root in harm:
        at = (bi * beats + beat) * spb
        low.add(soft_bass(root, ln * spb * 0.97, 0.6), at, 0.42)
        low.add(strings(root, ln * spb, 0.5, attack=0.3, rel=0.9, voices=2, seed=79), at, 0.2)
        if bi >= 16:
            for k, m in enumerate(v[-2:]):
                cho.add(R.choir_soft(m + 12 if m < 67 else m, ln * spb, 0.5, attack=0.8, rel=1.4, seed=80 + k), at, 0.14)
        if beat == 0 and bi % 4 == 0:
            perc.add(timpani(timp_of(root), 0.55 if bi % 16 else 0.75, 3.0), at, 0.5)
    for k in range(9):  # roll into the second half
        perc.add(timpani(38, 0.15 + 0.06 * k, 0.6), (15 * beats + k / 3) * spb, 0.5)
    # horns: the tune's long notes an octave down, a warm floor under the violins
    for bi, bar in enumerate(W_TUNE_A + W_TUNE_B):
        for b, m, ln in bar:
            if ln >= 2:
                hrn.add(horn(m - 12, ln * spb, 0.6, seed=bi), (bi * beats + b) * spb, 1.0, -0.2)
    play(vln, rng, W_TUNE_A, spb, violin_sect, 0.45, -0.15, vel=0.62, legato=1.03, beats=beats)
    play(vln, rng, shift(W_TUNE_B, 12), spb, violin_sect, 0.42, -0.15, vel=0.66, legato=1.03, beats=beats, first=16)
    play(glk, rng, shift(W_TUNE_A, 12), spb, lambda m, d, v: bell(m, 0.3, v, rel=1.2), 1.0, 0.3, vel=0.6,
         jitter=0.0, beats=beats)
    play(cel, rng, W_CELLO, spb, cello, 0.5, 0.2, vel=0.7, legato=1.02, beats=beats)
    layer = mix({"bed": bed, "low": low, "hrn": hrn, "vln": vln, "glk": glk, "choir": cho, "perc": perc,
                 "cello": cel}, base,
                {"bed": -4, "low": -6, "hrn": -8, "vln": -4, "glk": -14, "choir": -10, "perc": -10, "cello": -5}, 942)
    return base, layer


# ---------------------------------------------------------------- render

VARIANTS = {"1": ("piano", v1_piano, 9), "2": ("chip", v2_chip, 9), "3": ("morning", v3_morning, 9),
            "4": ("waltz", v4_waltz, 7)}  # name, fn, the bar the layer comes in on in the switch preview
BPM = {"1": (66, 4), "2": (72, 4), "3": (R.MORNING_BPM, 4), "4": (84, 3)}


def master_pair(base, layer, together=-13.8):
    """As the game plays them: the base is a finished loop at the music level, the layer is summed onto it and kept
    under the ceiling against it (render.fit_layer)."""
    base, layer = stereo(base), stereo(layer)
    assert len(base) == len(layer)
    mastered = master_loudness(base, -16.5, ceiling_db=-2.0, loop=True)
    layer = layer * (rms(mastered) / rms(base))
    for _ in range(4):
        layer = layer * db(together - measure_lufs(mastered + layer, True))
    return mastered, R.fit_layer(mastered, layer)


def render(key):
    name, fn, enter_bar = VARIANTS[key]
    base, layer = master_pair(*fn())
    stem = os.path.join(OUT, f"{key}-{name}")
    for suffix, x in (("before", base), ("after", base + layer)):
        encode_ogg(x, f"{stem}.{suffix}.ogg")
        y = decode(f"{stem}.{suffix}.ogg")
        assert seam_ratio(x) < 1.5, (name, suffix, seam_ratio(x))
        print(f"{key}-{name}.{suffix:6s} {len(y) / SR:6.2f}s {measure_lufs(y, True):6.1f} LUFS "
              f"peak {20 * np.log10(np.max(np.abs(y))):5.1f} dBFS seam {seam_ratio(y):.2f}", flush=True)
    bpm, beats = BPM[key]
    n = len(base)
    at = n_samples(enter_bar * beats * 60 / bpm)
    length = at + n
    ramp = np.clip((np.arange(length) - at) / n_samples(0.6), 0, 1)
    idx = np.arange(length) % n
    sw = base[idx] + layer[idx] * ramp[:, None]
    encode_ogg(fade(sw, 0.002, 3.0), f"{stem}.switch.ogg")
    print(f"{key}-{name}.switch: the layer comes in at {at / SR:.1f} s", flush=True)


def render_game():
    """The chosen candidate (2, chip, author 2026-12-18) as the game's `finale`: finale.ogg, its `choice` stem
    (muted until the buttons, ChoiceStyle::musicLayers) and finale.json."""
    # -14.2 together: the last level at which the ceiling never has to squeeze the layer (at -13.8 it did on the downbeat
    # of B, 40 s, which grated in the layer alone)
    base, layer = master_pair(*v2_chip(), together=-14.2)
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
    grid = {"bpm": 72, "stems": ["", "choice"], "muted": ["choice"], "loop": True, "quantized": False}
    with open(os.path.join(R.MUSIC, "finale.json"), "w") as f:
        json.dump(grid, f)
        f.write("\n")


if __name__ == "__main__":
    if sys.argv[1:] == ["game"]:
        render_game()
        sys.exit()
    os.makedirs(OUT, exist_ok=True)
    for key in sys.argv[1:] or VARIANTS:
        render(key)
