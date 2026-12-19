"""Fight music: one-shot tracks for the fights, the mansion's theme (Kuni's theme bent into A minor, TEN_MEL) as
fighting-game music. Not loops: each opens on a 1 s horror hit (a title card on black, T0), the fight lands at T0, and the
track ends on a final hit that rings out.

- fear_laziness / fear_social: 140 bpm techno-metal, A minor; the two differ only in the breakdown (0:35-0:42).
- fear_moscow: the hero's fear of moving to Moscow as a boss fight, 100 bpm drop-D half time -> double time, pipe organ +
  choir + guitars, D minor; a break in the middle quotes the chorus of «Моя Москва» (Dunayevsky, the city's anthem).

Shared instruments here: metal kit (kick_h, snare_h, crash_h, china), saw bass, supersaw lead, drawbar organ, choir,
the horror pieces (boom, cluster_guitar, growl, screech), and riff()/guitar_line() to write guitar parts.
"""
from __future__ import annotations

import functools

import numpy as np
from scipy import signal

import render as R
from synth import *  # noqa: F403

human = R.human
CARD_GAIN = 1.7  # the title card hits ~4.5 dB over the fight
CARD_LOWS = 0.35  # the card's lows (<220 Hz) at -9 dB: at full they hit ~10 dB over the fight's bass
T0 = 1.0  # the title card is 1 s: the fight starts here

# ============================================================== instruments

def kick_h(vel=0.9):
    """Metal kick: fast pitch drop, a beater click, a little saturation."""
    n = n_samples(0.3)
    t = t_axis(n)
    f = 50 + 140 * np.exp(-t / 0.018)
    body = np.tanh(1.8 * sine(f, n) * np.exp(-t / 0.11))
    click = sos_filter(noise(n, 7), "bandpass", (2500, 7000), 2) * np.exp(-t / 0.003)
    return (body + 0.35 * click) * (1 - np.exp(-t / 0.0008)) * vel


@functools.lru_cache(maxsize=None)
def _snare_h(vel, seed):
    n = n_samples(0.3)
    t = t_axis(n)
    body = np.sin(TAU * (180 + 40 * np.exp(-t / 0.01)) * t) * np.exp(-t / 0.05)
    nz = sos_filter(noise(n, seed), "bandpass", (1500, 9000), 2) * np.exp(-t / 0.11)
    crack = noise(n, seed + 1) * np.exp(-t / 0.003)
    return np.tanh(1.5 * (0.8 * body + 1.4 * nz + 0.5 * crack)) * vel


def snare_h(vel=0.8, seed=0):
    return _snare_h(round(vel, 2), seed % 4)


@functools.lru_cache(maxsize=None)
def crash_h(vel=0.6, seed=1, dur=2.8):
    n = n_samples(dur)
    t = t_axis(n)
    x = sos_filter(noise(n, seed), "bandpass", (3200, 11000), 2)
    x += 0.3 * sos_filter(noise(n, seed + 5), "bandpass", (400, 2500), 2) * np.exp(-t / 0.08)
    ring = sum(np.sin(TAU * f * t + k) for k, f in enumerate((3120, 4410, 5230, 6870))) * 0.05
    return (x + ring) * np.exp(-t / 0.9) * (1 - np.exp(-t / 0.0015)) * vel


@functools.lru_cache(maxsize=None)
def china(vel=0.5, seed=3):
    n = n_samples(1.2)
    t = t_axis(n)
    x = sos_filter(noise(n, seed), "bandpass", (2000, 9000), 2)
    x = x * (1 + 0.8 * np.sin(TAU * 470 * t))  # trashy ring-mod
    return x * np.exp(-t / 0.35) * (1 - np.exp(-t / 0.001)) * vel


def hat_c(vel=0.25, seed=0):
    return hat(vel, seed % 8)


def reverse_crash(dur=0.9, seed=11):
    """A crash played backwards: swells into the downbeat."""
    x = crash_h(1.0, seed, 2.8)[::-1]
    return x[-n_samples(dur):]


@functools.lru_cache(maxsize=None)
def _saw_bass(m, dur, vel):
    f = midi_hz(m)
    env = adsr(dur, 0.003, 0.15, 0.75, 0.04)
    n = len(env)
    x = sum(np.sin(TAU * k * f * t_axis(n)) / k for k in range(1, int(3000 / f)))
    x = sos_filter(x, "lowpass", 900, 2) + 0.6 * np.sin(TAU * f * t_axis(n))
    return np.tanh(1.6 * x) * env * vel


def saw_bass(m, dur, vel=0.8):
    return _saw_bass(float(m), round(dur, 3), round(vel, 2))


@functools.lru_cache(maxsize=None)
def _supersaw(m, dur, vel):
    """Fighting-game synth lead: 3 detuned saws, quick filter blip, slight vibrato. Stereo."""
    f = midi_hz(m)
    env = adsr(dur, 0.004, 0.25, 0.7, 0.12)
    n = len(env)
    t = t_axis(n)
    vib = 1 + 0.004 * np.clip((t - 0.2) / 0.3, 0, 1) * np.sin(TAU * 5.8 * t)
    vs = []
    for i, c in enumerate((-9, 0, 8)):
        ph = TAU * np.cumsum(np.full(n, f * 2 ** (c / 1200)) * vib) / SR + i
        vs.append(sum(np.sin(k * ph) / k for k in range(1, int(9000 / f))))
    x = np.stack([vs[0] + 0.7 * vs[1], vs[2] + 0.7 * vs[1]], axis=1)
    x = signal.sosfilt(signal.butter(2, min(9000, f * 9), "lowpass", fs=SR, output="sos"), x, axis=0)
    return x * env[:, None] * vel * 0.25


def supersaw(m, dur, vel):
    return _supersaw(float(m), round(dur, 3), round(vel, 2))


@functools.lru_cache(maxsize=None)
def _organ(m, dur, vel):
    """Pipe-ish organ: drawbar sines (16' 8' 4' 2 2/3' 2' 1') with a slow tremulant. Stereo."""
    f = midi_hz(m)
    env = adsr(dur, 0.03, 0.2, 0.9, 0.35)
    n = len(env)
    t = t_axis(n)
    x = np.zeros(n)
    for r, a in ((0.5, 0.7), (1, 1.0), (2, 0.6), (3, 0.35), (4, 0.3), (6, 0.15), (8, 0.12)):
        if f * r < 12000:
            x += a * np.sin(TAU * f * r * t + r)
    trem = 0.12 * np.sin(TAU * 5.2 * t)
    return np.stack([x * (1 + trem), x * (1 - trem)], axis=1) * env[:, None] * vel * 0.18


def organ(m, dur, vel):
    return _organ(float(m), round(dur, 3), round(vel, 2))


def choir(m, dur, vel=0.5, seed=0):
    """«Aah» choir: detuned pad through two vowel formants. Stereo."""
    p = pad(m, dur, vel, attack=0.5, rel=1.2, seed=seed)
    a = sos_filter(p[:, 0], "bandpass", (600, 1000), 2) + 0.6 * sos_filter(p[:, 0], "bandpass", (1050, 1400), 2)
    b = sos_filter(p[:, 1], "bandpass", (600, 1000), 2) + 0.6 * sos_filter(p[:, 1], "bandpass", (1050, 1400), 2)
    return np.stack([a, b], axis=1) * 2.2


def cluster_guitar(notes, dur, vel=0.9):
    """Several notes through one distorted amp at once: the intermodulation is the horror. Mono."""
    sr2 = 2 * SR
    n = int((dur + 0.4) * sr2)
    t = np.arange(n) / sr2
    x = np.zeros(n)
    for k, m in enumerate(notes):
        f = midi_hz(m)
        ph = TAU * f * t + k
        x += sum(np.sin(j * ph) / j for j in range(1, int(6000 / f)))
    x *= np.exp(-t / 1.6) * (1 - np.exp(-t / 0.002)) * np.clip((dur + 0.4 - t) / 0.3, 0, 1) * vel
    return R.amp_cab(x, 7.0, sr2, tone_hz=3600.0) / 1.5


def boom(dur=2.5):
    """Sub drop: the «ЛЕНЬ» card slams onto the black."""
    n = n_samples(dur)
    t = t_axis(n)
    f = 28 + 120 * np.exp(-t / 0.06)
    x = np.tanh(3 * np.sin(TAU * np.cumsum(f) / SR) * np.exp(-t / 0.7))
    x += 0.7 * sos_filter(noise(n, 77), "lowpass", 1500, 2) * np.exp(-t / 0.05)
    return x


def growl(dur=1.0, f0=55.0, seed=5):
    """A demon breathing the word: a low buzzing voice through «э»→«н» formants, pitch sinking."""
    n = n_samples(dur)
    t = t_axis(n)
    f = f0 * (1.0 - 0.18 * t / dur) * (1 + 0.02 * smooth_random(n, 12, seed, circular=False))
    ph = TAU * np.cumsum(f) / SR
    src = sum(np.sin(k * ph) / k ** 0.7 for k in range(1, 60))
    src += 0.4 * noise(n, seed)  # grit
    v = sos_filter(src, "bandpass", (380, 620), 2) + 0.8 * sos_filter(src, "bandpass", (1600, 2100), 2)
    v += 0.6 * sos_filter(src, "lowpass", 250, 2)
    env = np.clip(t / 0.05, 0, 1) * np.clip((dur - t) / 0.3, 0, 1)
    return np.tanh(2.5 * v * env)


def screech(m=88, dur=1.0, seed=0):
    """Tremolo violins a semitone apart, very high: the scream behind the card. Stereo."""
    x = R.strings(m, dur, 0.6, attack=0.08, rel=0.3, voices=3, seed=seed)
    x = x + R.strings(m + 1, dur, 0.55, attack=0.1, rel=0.3, voices=3, seed=seed + 9)
    t = t_axis(len(x))
    return x * (0.6 + 0.4 * np.sin(TAU * 13 * t))[:, None]


# ============================================================== writing helpers

GTR = {"m": (0, True), "o": (0, False), "1": (1, False), "b": (1, True), "3": (3, False), "t": (6, False),
       "5": (7, False), "7": (10, False), "8": (12, False), "2": (2, False)}


def riff(tl, rng, beat0, spb, pattern, root, vel=0.8, bass=0.5, gain=0.5, step=0.25, bass_tl=None, t0=T0):
    """pattern: one char per `step` beats. m = palm-muted root, o = open power chord, digits = open chord that many
    semitones up (1 b2, 3 m3, t tritone, 5 fifth, 7 m7, 8 octave), b = muted b2, '.' rest, '-' hold the last.
    The bass doubles it an octave down, on `bass_tl` when given (a separate bus to duck under the kick). `t0`: where beat 0
    is (a loop starts on its beat 0, a fight 1 s in, after its card)."""
    ons = [(i, c) for i, c in enumerate(pattern) if c not in ".-"]
    for k, (i, c) in enumerate(ons):
        off, muted = GTR[c]
        j = i + 1
        while j < len(pattern) and pattern[j] == "-":
            j += 1
        ln = (j - i) * step
        if muted:
            ln = min(ln, step)
        dur = round(ln * spb * (0.9 if muted else 0.97), 3)
        at = beat0 * spb + i * step * spb + human(rng, 0.002)
        v = round(vel * (1.0 if not muted else 0.85), 2)
        g = R.power_chord(root + off, dur, muted, v)
        g = g if g.ndim == 2 else stereo(g)
        # double-tracked: second take a few ms late, panned apart
        tl.add(g[:, 0], t0 + at, gain, -0.75)
        tl.add(g[:, 0], t0 + at + 0.009 + rng.uniform(0, 0.004), gain * 0.95, 0.75)
        if bass:
            (bass_tl or tl).add(saw_bass(root + off - 12, dur, 0.8), t0 + at, bass, 0.0)


def mel_abs(bars, start_bar, transpose=0):
    """MEL bars -> [(abs beat, midi, beats)]."""
    return [((start_bar + bi) * 4 + b, m + transpose, ln) for bi, bar in enumerate(bars) for b, m, ln in bar]


def guitar_line(tl, notes, spb, gain=0.5, pan_pos=0.0, vel=0.8, seed=0, t0=T0):
    arted = [(b, m, ln, "b" if ln >= 1.5 and k % 3 == 0 else "") for k, (b, m, ln) in enumerate(notes)]
    phrases, starts = R.solo_phrases(arted, spb)
    for ph, st in zip(phrases, starts):
        x = R.lead_guitar(ph, vel=vel, seed=seed)
        if pan_pos:
            x = x * np.array([1 - max(0, pan_pos), 1 + min(0, pan_pos)])
        tl.add(x, t0 + st * spb, gain)


def inst_line(tl, rng, notes, spb, inst, gain=0.5, pan_pos=0.0, legato=0.95, t0=T0):
    for b, m, ln in notes:
        tl.add(inst(m, ln * spb * legato, 0.75 * rng.uniform(0.9, 1.0)), t0 + b * spb + human(rng, 0.004),
               gain, pan_pos)


def finish(tl, lufs=-15.0, hp=35, verb=1.6, wet=0.16, seed=31):
    x = tl.oneshot()
    x = sos_filter(x, "highpass", hp, 2) if x.ndim == 1 else np.stack(
        [sos_filter(x[:, c], "highpass", hp, 2) for c in range(2)], axis=1)
    x = reverb(x, reverb_ir(verb, damp_hz=5000, seed=seed), wet=wet, loop=False)
    x = np.tanh(x * 1.3) / 1.3
    x = np.stack([sos_filter(x[:, c], "lowpass", 13000, 2) for c in range(2)], axis=1)
    x = fade(x, 0.0005, 0.6)
    return master_loudness(x, lufs, ceiling_db=-1.0, loop=False)


# harmony of TEN_MEL (A minor) and MEL_B: per bar (chord root as a guitar note)
HARM_A = [45, 41, 46, 40, 45, 41, 50 - 12, 40]   # Am F Bb E Am F Dm E
HARM_B = [46, 45, 38, 40, 46, 45, 38, 40]        # Bb Am Dm E
MEL_B_MINOR = R.MEL_B  # already sits in A minor over Bb Am Dm E


# «Моя Москва» (И. Дунаевский, 1941), the chorus «До-ро-га-я мо-я сто-ли-ца, зо-ло-та-я мо-я Моск-ва»: the soprano of
# the choral score (E major there, ends on C#) a semitone up, so it ends on the fight's D. (beat from bar 11, midi,
# beats)
ANTHEM = [(3, 76, 0.75), (3.75, 74, 0.25),
          (4, 74, 1), (5, 74, 0.75), (5.75, 74, 0.25), (6, 72, 1.5), (7.5, 70, 0.5),
          (8, 74, 1), (9, 69, 2), (11, 68, 0.5), (11.5, 69, 0.5),
          (12, 72, 1), (13, 70, 0.75), (13.75, 69, 0.25), (14, 76, 1.5), (15.5, 77, 0.5),
          (16, 74, 4)]
# its harmony, Bb | Dm E7 | Gm A7 | Dm: (beat, root as a guitar note, chord tones over the root)
ANTHEM_HARM = [(4, 46, (0, 4, 7)), (8, 38, (0, 3, 7)), (11, 40, (0, 4, 7, 10)), (12, 43, (0, 3, 7)),
               (14, 45, (0, 4, 7, 10)), (16, 38, (0, 3, 7))]


def fear_moscow():
    """Boss fight (not a loop, ~81 s): drop-D half-time chugs, the mansion's pipe organ and a choir take the theme in
    D minor; bar 11 is cut to 3 beats and the breakdown (~29.2-39.4 s) starts on the pickup: the fight falls silent
    and the whole chorus of «Моя Москва» is played by the lead guitar alone over the choir: the city he is afraid of. Then theme B, and the last section doubles the tempo feel: he fights back.
    Mastered here (finish), at -15 LUFS."""
    bpm = 100
    spb = 60 / bpm
    rng = np.random.default_rng(3)
    TR = -7  # A minor -> D minor
    harm_a = [r + TR if r + TR >= 38 else r + TR + 12 for r in HARM_A]
    harm_b = [r + TR if r + TR >= 38 else r + TR + 12 for r in HARM_B]
    BRK = 12  # the anthem breakdown: its pickup on bar 11 beat 4, then bars 12-15
    THB = BRK + 4  # theme B after it
    DBL = THB + 8  # double time
    END = DBL + 8
    tl = Timeline(T0 + END * 4 * spb + 6, tail=6)
    at = lambda beat: T0 + beat * spb

    card = Timeline(4.0, tail=6)
    # --- the card: full organ tritone cluster, choir gasp, gong
    card.add(boom(3.0), 0.0, 1.0)
    for m in (26, 38, 44, 50, 51, 56, 62, 63):
        card.add(organ(m, 0.95, 0.9), 0.0, 0.55)
    for m in (62, 63, 68):
        card.add(choir(m, 0.9, 0.7, seed=m), 0.02, 0.5)
    card.add(cluster_guitar([38, 44, 45], 0.95), 0.0, 0.45)
    n = n_samples(4.0)
    t = t_axis(n)
    gong = sum(a * np.sin(TAU * f * t) * np.exp(-t / d) for f, a, d in
               ((82, 1, 2.5), (131, 0.7, 2.0), (199, 0.5, 1.6), (287, 0.35, 1.2), (413, 0.25, 0.9)))
    gong *= 1 - np.exp(-t / 0.004)
    card.add(gong, 0.0, 0.5, -0.2)
    rc = reverse_crash(0.7, 15)
    card.add(rc, T0 - len(rc) / SR, 0.6, 0.2)
    tl.add(card.oneshot(), 0.0, CARD_GAIN)

    def drums(bar, kind):
        b0 = bar * 4
        if kind == "half":  # half-time: snare on 3, kick locked to the chugs
            for b in (0, 0.75, 1.5, 2.75, 3.25, 3.5):
                tl.add(kick_h(0.95), at(b0 + b), 0.7)
            tl.add(snare_h(1.0, bar), at(b0 + 2), 0.7)
            for q in range(8):
                tl.add(china(0.35) if q % 2 == 0 else hat_c(0.3, q), at(b0 + q * 0.5), 0.3, 0.35)
        elif kind == "double":  # double time: snare on 2 & 4 at 200 feel = every beat... skank on 8ths
            for e in range(8):
                tl.add(kick_h(0.9), at(b0 + e * 0.5), 0.6)
                tl.add(snare_h(0.85, e), at(b0 + e * 0.5 + 0.25), 0.5)
                tl.add(hat_c(0.3, e), at(b0 + e * 0.5), 0.25, -0.3)
            tl.add(crash_h(0.5, 5), at(b0 + 2), 0.3, 0.3)
        if bar % 4 == 0:
            tl.add(crash_h(0.8, bar % 5 + 1), at(b0), 0.45, -0.3)

    DOOM = "o--m..mo--mm.m3-"
    DOOM2 = "o--m..mo--mm1-t-"
    # 0-3: riff, organ holds the chord
    for bar in range(4):
        drums(bar, "half")
        riff(tl, rng, bar * 4, spb, DOOM if bar % 2 == 0 else DOOM2, 38, vel=0.9, bass=0.55)
        for m in (50, 57, 62):
            tl.add(organ(m, 4 * spb, 0.6), at(bar * 4), 0.35)
    # 4-11: theme on the organ (ornamented, like the mansion's harpsichord), choir pad on the chord. Bar 11 is cut to 3
    # beats: its 4th beat is already the anthem's pickup, so the fight just ends there, no stops and no fill
    PU = BRK * 4 - 1  # the breakdown starts on the pickup «До-ро»
    th = [(b, m, min(ln, PU - b)) for b, m, ln in mel_abs(R.ornament(R.TEN_MEL, rng), 4, TR) if b < PU]
    inst_line(tl, rng, th, spb, organ, gain=0.8, legato=0.98)
    for bi in range(7):
        drums(4 + bi, "half")
        riff(tl, rng, (4 + bi) * 4, spb, "o--m..mo--mm.mm.", harm_a[bi], vel=0.8, gain=0.4, bass=0.5)
    b11 = (BRK - 1) * 4
    for b in (0, 0.75, 1.5):
        tl.add(kick_h(0.95), at(b11 + b), 0.7)
    tl.add(snare_h(1.0, 11), at(b11 + 2), 0.7)
    for q in range(6):
        tl.add(china(0.35) if q % 2 == 0 else hat_c(0.3, q), at(b11 + q * 0.5), 0.3, 0.35)
    riff(tl, rng, b11, spb, "o--m..mo--mm", harm_a[7], vel=0.8, gain=0.4, bass=0.5)
    for bi in range(8):
        r = harm_a[bi] + 12
        for m in (r, r + 7):
            tl.add(choir(m + 12, (4 if bi < 7 else 3) * spb, 0.5, seed=bi), at((4 + bi) * 4), 0.25)
    # the breakdown, PU..THB (bar 11 beat 4 - bar 15, ~29.2-39.4 s): the whole chorus «Дорогая моя столица», nothing of
    # the fight under it. The lead guitar plays it, the choir holds its chords (Dm | Bb | Dm E7 | Gm A7 | Dm), the
    # organ's 16' pedal and a timpani on the roots. The held «Москва» ends the bar before theme B
    b0 = (BRK - 1) * 4  # ANTHEM counts from bar 11
    # The fight's lead guitar alone, an octave down: he plays it to himself. Each note is picked on its own and stopped
    # before the next (~80% of its value, at least 50 ms of air): the repeated «до-ро-га-я» D's must not merge into one
    # The last «Моск-вааа» is not stopped: it holds the D, then for its last 1.5 beats sinks a tone to C (natural
    # minor, a sigh) and rings right into theme B's downbeat
    for b, m, ln in ANTHEM[:-1]:
        d = min(ln * spb * 0.8, ln * spb - 0.05)
        tl.add(R.lead_guitar([(0.0, m - 12, d, "")], vel=0.8, seed=12), at(b0 + b), 0.35)
    b, m, ln = ANTHEM[-1]
    FALL = 1.5  # beats
    held = (ln - FALL) * spb
    tl.add(R.lead_guitar([(0.0, m - 12, held, ""), (held, m - 14, FALL * spb, "B")], vel=0.8, seed=12), at(b0 + b), 0.35)
    harm = [(3, 38, (0, 3, 7))] + ANTHEM_HARM
    for (b, root, chord), e in zip(harm, [h[0] for h in harm[1:]] + [20]):
        for k, iv in enumerate(chord):
            tl.add(choir(root + 24 + iv, (e - b) * spb, 0.5, seed=k + b), at(b0 + b), 0.22)
        tl.add(organ(root, (e - b) * spb * 0.98, 0.6), at(b0 + b), 0.3)
        tl.add(timpani(root, 0.7), at(b0 + b), 0.4)
    # theme B on guitar, organ under it, choir
    guitar_line(tl, mel_abs(MEL_B_MINOR, THB, TR), spb, gain=0.6, seed=9)
    for bi in range(8):
        drums(THB + bi, "half")
        riff(tl, rng, (THB + bi) * 4, spb, "o--m..mo--mm.mm.", harm_b[bi], vel=0.8, gain=0.4, bass=0.5)
        r = harm_b[bi] + 12
        for m in (r, r + 7, r + 12):
            tl.add(organ(m, 4 * spb, 0.45), at((THB + bi) * 4), 0.3)
    # double time, theme on guitar + organ an octave up, choir: he is winning
    guitar_line(tl, mel_abs(R.TEN_MEL, DBL, TR + 12), spb, gain=0.55, seed=10)
    inst_line(tl, rng, mel_abs(R.TEN_MEL, DBL, TR), spb, organ, gain=0.5)
    for bi in range(8):
        drums(DBL + bi, "double")
        riff(tl, rng, (DBL + bi) * 4, spb, "omomomomomomomom" if bi < 7 else "o-m-1-m-3-m-t---", harm_a[bi],
             vel=0.8, gain=0.4, bass=0.5)
        r = harm_a[bi] + 24
        for m in (r, r + 3 if harm_a[bi] % 12 in (2, 9) else r + 4, r + 7):
            tl.add(choir(m, 4 * spb, 0.5, seed=bi + 20), at((DBL + bi) * 4), 0.2)
    # the final D: organ, choir, everything
    fin = END * 4
    riff(tl, rng, fin, spb, "o---------------", 38, vel=1.0, bass=0.6)
    for m in (26, 38, 50, 57, 62, 65, 69, 74):
        tl.add(organ(m, 4.0, 0.9), at(fin), 0.45)
    for m in (62, 65, 69):
        tl.add(choir(m, 3.5, 0.7, seed=m), at(fin), 0.3)
    tl.add(boom(3.0), at(fin), 0.8)
    tl.add(gong, at(fin), 0.5)
    tl.add(crash_h(1.0, 9, 3.5), at(fin), 0.6, -0.3)
    tl.add(timpani(38, 1.0, 3.0), at(fin), 0.6)
    return finish(tl, -15.0, verb=2.2, wet=0.2, seed=33)


# ============================================================== fear_laziness / fear_social (140, techno-metal)
# Mortal-Kombat-style techno-metal: four-on-the-floor, saw bass, the mansion's theme on a supersaw then the guitar, a
# violin counter-line and a high choir on top. Two takes that differ only in the breakdown (bars 20-23, 0:35-0:42).

def kick_t(vel=0.9):
    """Tighter kick than kick_h: shorter body, more beater."""
    n = n_samples(0.22)
    t = t_axis(n)
    f = 58 + 150 * np.exp(-t / 0.014)
    body = np.tanh(1.8 * sine(f, n) * np.exp(-t / 0.075))
    click = sos_filter(noise(n, 7), "bandpass", (2500, 8000), 2) * np.exp(-t / 0.003)
    return (body + 0.5 * click) * (1 - np.exp(-t / 0.0008)) * vel


def ride_bell(vel=0.4):
    n = n_samples(1.2)
    t = t_axis(n)
    x = sum(a * np.sin(TAU * f * t) * np.exp(-t / d) for f, a, d in
            ((2490, 1.0, 0.5), (3720, 0.6, 0.35), (5610, 0.4, 0.25), (7950, 0.25, 0.15)))
    x += 0.3 * sos_filter(noise(n, 41), "highpass", 6000, 2) * np.exp(-t / 0.05)
    return x * (1 - np.exp(-t / 0.0007)) * vel * 0.5


def duck(x, kicks, depth=0.65, tau=0.09):
    """Sidechain: the bus dips under each kick (times in s) and comes back."""
    n = len(x)
    g = np.ones(n)
    a = n_samples(0.004)
    for k in kicks:
        s = n_samples(k)
        if s >= n:
            continue
        m = min(n, s + n_samples(5 * tau))
        dip = depth * np.exp(-t_axis(m - s) / tau)
        dip[:a] *= np.linspace(0, 1, a)[: m - s][:a]
        g[s:m] = np.minimum(g[s:m], 1 - dip)
    return x * g[:, None]


def finish_buses(buses, lufs=-15.0, seed=31):
    """Like finish(), but the reverb gets nothing under 300 Hz (a clean low end) and the top is opened to 15 kHz."""
    x = sum(buses)
    x = np.stack([sos_filter(x[:, c], "highpass", 35, 2) for c in range(2)], axis=1)
    send = np.stack([sos_filter(x[:, c], "highpass", 300, 2) for c in range(2)], axis=1)
    wet = reverb(send, reverb_ir(1.6, damp_hz=6500, seed=seed), wet=1.0, loop=False)
    x = x + 0.16 * wet[: len(x)] if len(wet) >= len(x) else x
    x = np.tanh(x * 1.3) / 1.3
    x = np.stack([sos_filter(x[:, c], "lowpass", 15000, 2) for c in range(2)], axis=1)
    x = fade(x, 0.0005, 0.6)
    return master_loudness(x, lufs, ceiling_db=-1.0, loop=False)


def fear(social):
    """The fear fights (not loops, 76.1 s). social=False: «лень», the breakdown is E6/F6 supersaw stabs over tritone
    pads (E-Bb, then F-B) on violins and organ. social=True: the breakdown is a supersaw line in halves and quarters
    (E G# A | G# F E | F A B | C B A) with organ triads on the quarters as its major complement (E, then F: the
    pedal moves to F, the dominant of the Bb that follows), the tritones underneath, lower."""
    bpm = 140
    spb = 60 / bpm
    rng = np.random.default_rng(1)
    END = 41
    total = T0 + END * 4 * spb + 5
    mk = lambda: Timeline(total, tail=6)
    tl, gtr, bass, hi, card = mk(), mk(), mk(), mk(), mk()
    kicks = []
    at = lambda beat: T0 + beat * spb

    def K(t, vel=0.95, gain=0.75):
        tl.add(kick_t(vel), t, gain)
        kicks.append(t)

    # --- 0.0-1.0 s: the title card. slam + demon breath + tritone cluster + screech; its lows stop at the downbeat
    card.add(boom(), 0.0, 1.0, 0.0)
    card.add(cluster_guitar([45, 46, 51], 0.95), 0.0, 0.55, 0.0)
    card.add(growl(0.95, 49.0), 0.03, 0.55, 0.0)
    card.add(screech(88, 0.95), 0.05, 0.25)
    card.add(crash_h(0.9, 2), 0.0, 0.6, 0.3)
    c = card.buf[: n_samples(total)]
    lows = np.stack([sos_filter(c[:, k], "lowpass", 220, 2) for k in range(2)], axis=1)
    gate = np.clip((T0 + 0.12 - t_axis(len(c))) / 0.12, 0, 1)[:, None]  # lows out by 1.12 s
    card.buf[: len(c)] = c - lows * (1 - CARD_LOWS * gate)  # lows tamed on the card, out after it
    rc = reverse_crash(0.75)
    card.add(rc, T0 - len(rc) / SR, 0.7, -0.2)

    def drums(bar, kind, hot=False):
        b0 = bar * 4
        if kind == "four":
            for q in range(4):
                K(at(b0 + q))
                tl.add(R.open_hat(0.3, 2), at(b0 + q + 0.5), 0.3, 0.3)
            for q in (1, 3):
                tl.add(snare_h(0.85, bar + q), at(b0 + q), 0.55, 0.05)
            for s in range(16):
                tl.add(hat_c(0.25 if s % 2 else 0.35, s), at(b0 + s * 0.25), 0.35, -0.3)
            if bar % 4 == 3:
                K(at(b0 + 3.75), 0.7, 0.6)
        elif kind == "double":
            for s in range(16):
                K(at(b0 + s * 0.25), 0.8, 0.5)
            for q in (1, 3):
                tl.add(snare_h(0.9, bar + q), at(b0 + q), 0.6, 0.05)
            for q in range(4):
                tl.add(china(0.4) if q % 2 else crash_h(0.35, 4), at(b0 + q), 0.3, 0.4 if q % 2 else -0.4)
        elif kind == "half":
            K(at(b0), 1.0, 0.8)
            K(at(b0 + 1.5), 0.8, 0.7)
            K(at(b0 + 1.75), 0.8, 0.7)
            tl.add(snare_h(1.0, bar), at(b0 + 2), 0.75)
            for q in range(4):
                tl.add(china(0.45), at(b0 + q), 0.25, 0.4)
        if hot and kind != "half":
            for q in range(4):
                hi.add(ride_bell(0.5), at(b0 + q), 0.2, 0.35)
        if bar % 8 == 0 or kind == "double" and bar % 2 == 0:
            tl.add(crash_h(0.7, bar % 5 + 1), at(b0), 0.5, -0.3 if bar % 16 else 0.3)

    def griff(beat0, pattern, root, vel=0.8, gain=0.5, bass_gain=0.42):
        riff(gtr, rng, beat0, spb, pattern, root, vel=vel, gain=gain, bass=bass_gain, bass_tl=bass)

    INTRO = "m.mmm.mmo--.1-m."
    VERSE = "o-.mm.mmo-.mm.m."
    DRIVE = "mmmmmmmmo-mmo-mm"
    TEN = R.TEN_MEL
    violins = lambda attack, rel: lambda m, d, v: R.strings(m, d, v, attack=attack, rel=rel, voices=3, seed=int(m))

    # bars 0-3: groove in. bass only on the downbeats here: the first bars after the card stay clean
    for bar in range(4):
        drums(bar, "four")
        griff(bar * 4, INTRO if bar < 3 else "m.mmm.mm1-3-t-5-", 45, bass_gain=0.0)
        bass.add(saw_bass(33, 1.6 * spb, 0.8), at(bar * 4), 0.42)
        bass.add(saw_bass(33, 0.9 * spb, 0.8), at(bar * 4 + 2), 0.35)
    # bars 4-11: theme on supersaw
    inst_line(tl, rng, mel_abs(TEN, 4), spb, supersaw, gain=0.55)
    for bi in range(8):
        drums(4 + bi, "four")
        griff((4 + bi) * 4, VERSE, HARM_A[bi], vel=0.7, gain=0.4)
    # bars 12-19: theme on guitar, synth an octave down, violins an octave up on the long notes
    guitar_line(gtr, mel_abs(TEN, 12), spb, gain=0.6, seed=2)
    inst_line(tl, rng, mel_abs(TEN, 12, -12), spb, supersaw, gain=0.22)
    inst_line(hi, rng, [(b, m + 12, ln) for b, m, ln in mel_abs(TEN, 12) if ln >= 1], spb, violins(0.12, 0.4),
              gain=0.35, legato=1.0)
    for bi in range(8):
        drums(12 + bi, "four" if bi < 6 else "double", hot=True)
        griff((12 + bi) * 4, DRIVE, HARM_A[bi], vel=0.7, gain=0.4)
    # bars 20-23 (0:35-0:42): the breakdown
    if social:
        for bi in range(4):
            r = 40 if bi < 2 else 41
            drums(20 + bi, "half")
            griff((20 + bi) * 4, "o--.mm.b--.mm.1-" if bi < 3 else "o-.o-.o-.ommmmmm", r, vel=0.95, bass_gain=0.5)
            tl.add(timpani(r, 0.9), at((20 + bi) * 4), 0.6)
            tl.add(timpani(r - 5, 0.7), at((20 + bi) * 4 + 2.5), 0.45)
        for half, (lo, tr) in enumerate(((76, 82), (77, 83))):
            for m in (lo - 12, tr - 12, lo):
                hi.add(R.strings(m, 8 * spb, 0.6, attack=0.5, rel=0.8, voices=3, seed=m + half), at(80 + 8 * half), 0.17)
            for m in (lo - 24, lo - 12, tr - 12):
                tl.add(organ(m, 8 * spb, 0.7), at(80 + 8 * half), 0.18)
        line = mel_abs([
            [(0, 76, 2), (2, 80, 1), (3, 81, 1)],
            [(0, 80, 2), (2, 77, 1), (3, 76, 1)],
            [(0, 77, 2), (2, 81, 1), (3, 83, 1)],
            [(0, 84, 1), (1, 83, 1), (2, 81, 2)],
        ], 20)
        inst_line(hi, rng, line, spb, supersaw, gain=0.5, pan_pos=0.1, legato=1.0)
        inst_line(hi, rng, [(b, m + 12, ln) for b, m, ln in line], spb, supersaw, gain=0.5 * 0.45, pan_pos=-0.1,
                  legato=1.0)
        for bi, chord in enumerate(((64, 68, 71), (64, 68, 71), (65, 69, 72), (65, 69, 72))):  # E, E, F, F major
            for q in range(4):
                for m in chord:
                    tl.add(organ(m + 12, 0.8 * spb, 0.6), at((20 + bi) * 4 + q), 0.16, 0.3)
    else:
        for bi in range(4):
            drums(20 + bi, "half")
            griff((20 + bi) * 4, "o--.mm.b--.mm.1-" if bi < 3 else "o-.o-.o-.ommmmmm", 40, vel=0.95, bass_gain=0.5)
            tl.add(timpani(40, 0.9), at((20 + bi) * 4), 0.6)
            tl.add(timpani(41, 0.7), at((20 + bi) * 4 + 2.5), 0.45)
        for k in range(8):
            top = 88 if k < 4 else 89     # E6 over E, F6 over F
            hi.add(supersaw(top, 0.5 * spb, 0.8), at(80 + 2 * k), 0.55, 0.35)
            hi.add(supersaw(top - 12, 0.5 * spb, 0.7), at(80 + 2 * k), 0.42, -0.35)
            hi.add(supersaw(top + (1 if k % 2 else 0), 0.25 * spb, 0.6), at(80 + 2 * k + 0.5), 0.2, 0.1)
        for half, (lo, tr) in enumerate(((76, 82), (77, 83))):   # E-Bb, then F-B: the tritones under the stabs
            for m in (lo, tr, lo + 12, tr + 12):
                hi.add(R.strings(m, 8 * spb, 0.7, attack=0.35, rel=0.8, voices=3, seed=m + half), at(80 + 8 * half), 0.3)
            for m in (lo - 24, lo - 12, tr - 12, lo, tr, lo + 12):
                tl.add(organ(m, 8 * spb, 0.8), at(80 + 8 * half), 0.25)
    # bars 24-31: theme B on guitar, synth under
    guitar_line(gtr, mel_abs(MEL_B_MINOR, 24), spb, gain=0.6, seed=3)
    inst_line(tl, rng, mel_abs(MEL_B_MINOR, 24, -12), spb, supersaw, gain=0.22, pan_pos=-0.3)
    for bi in range(8):
        drums(24 + bi, "four" if bi % 4 < 3 else "double")
        griff((24 + bi) * 4, VERSE, HARM_B[bi], vel=0.75, gain=0.42)
    # bars 32-39: last chorus: theme in octaves (guitar, supersaw, violins), high choir on the chords
    guitar_line(gtr, mel_abs(TEN, 32), spb, gain=0.6, seed=4)
    inst_line(tl, rng, mel_abs(TEN, 32, 12), spb, supersaw, gain=0.3)
    inst_line(hi, rng, [(b, m + 12, ln) for b, m, ln in mel_abs(TEN, 32)], spb, violins(0.06, 0.3), gain=0.3,
              legato=1.0)
    for bi, r in enumerate(HARM_A):
        third = 4 if r % 12 in (4, 5, 10) else 3
        for m in (r + 36, r + 36 + third, r + 43):
            hi.add(choir(m, 4 * spb, 0.5, seed=bi + m), at((32 + bi) * 4), 0.22)
    for bi in range(8):
        drums(32 + bi, "double" if bi % 2 == 0 else "four", hot=True)
        griff((32 + bi) * 4, DRIVE, HARM_A[bi], vel=0.8, gain=0.42, bass_gain=0.45)
    # bar 40: stops; bar 41: the final A on everything
    for k, b in enumerate((0, 0.75, 1.5, 2.5, 3.0, 3.5)):
        griff(40 * 4 + b, "o", (45, 46, 45, 46, 51, 52)[k], vel=0.9, bass_gain=0.5)
        K(at(40 * 4 + b), 1.0, 0.8)
        tl.add(snare_h(1.0, k), at(40 * 4 + b), 0.5)
    fin = END * 4
    griff(fin, "o-------------------", 45, vel=1.0, bass_gain=0.55)
    tl.add(boom(3.0), at(fin), 0.8)
    tl.add(crash_h(1.0, 7, 3.5), at(fin), 0.6, -0.3)
    tl.add(china(0.8, 8), at(fin), 0.4, 0.3)
    tl.add(timpani(33, 1.0, 3.0), at(fin), 0.6)
    for m in (57, 64, 69, 72, 76):
        tl.add(organ(m, 3.5, 0.8), at(fin), 0.3)
    for m in (81, 88, 93):
        hi.add(R.strings(m, 3.0, 0.7, attack=0.05, rel=1.0, voices=3, seed=m), at(fin), 0.25)

    bass_bus = bass.oneshot()
    bass_bus = duck(np.vstack([bass_bus, np.zeros((max(0, len(tl.buf) - len(bass_bus)), 2))]), kicks)
    g = np.stack([sos_filter(gtr.buf[:, c], "highpass", 110, 2) for c in range(2)], axis=1)  # lows are the bass's
    buses = [tl.buf, g, bass_bus[: len(tl.buf)], hi.buf * 1.5, card.buf * CARD_GAIN]
    n = min(len(b) for b in buses)
    x = finish_buses([b[:n] for b in buses])
    nz = np.nonzero(np.max(np.abs(x), axis=1) > 1e-4)[0]
    return x[: nz[-1] + 1]


def fear_laziness():
    return fear(social=False)


def fear_social():
    return fear(social=True)


# ============================================================== the move to Moscow, the boss after the boss (100, D minor)
# Layered music (docs/AUDIO.md «Слои»): `fear_moscow_talk` is the talk on the arena after «переезд» is down and before
# «одиночество» is fought, a loop of fear_moscow's own material without the anthem, cut into stems the engine turns on one
# by one as the talk grows (kn::ClickerSequel). `fear_moscow_end` is the hit that ends fear_moscow on a beat when the foe
# falls. `fear_alone` is the last fight, fear_moscow made bigger: double time from the start, the anthem on the organ
# with the whole band, theme B a semitone up.

MOSCOW_BPM = 100
MOSCOW_TR = -7  # A minor -> D minor
MOSCOW_HARM_A = [r + MOSCOW_TR if r + MOSCOW_TR >= 38 else r + MOSCOW_TR + 12 for r in HARM_A]   # Dm Bb Eb A Dm Bb Gm A
MOSCOW_HARM_B = [r + MOSCOW_TR if r + MOSCOW_TR >= 38 else r + MOSCOW_TR + 12 for r in HARM_B]


def moscow_drums(tl, at, bar, kind, gain=1.0):
    """fear_moscow's kit, one bar: «half» (snare on 3, kick with the chugs) or «double» (kick and snare on every 8th);
    a crash on every 4th bar. `at(beat)` is where a beat lands on the timeline."""
    b0 = bar * 4
    if kind == "half":
        for b in (0, 0.75, 1.5, 2.75, 3.25, 3.5):
            tl.add(kick_h(0.95), at(b0 + b), 0.7 * gain)
        tl.add(snare_h(1.0, bar), at(b0 + 2), 0.7 * gain)
        for q in range(8):
            tl.add(china(0.35) if q % 2 == 0 else hat_c(0.3, q), at(b0 + q * 0.5), 0.3 * gain, 0.35)
    elif kind == "double":
        for e in range(8):
            tl.add(kick_h(0.9), at(b0 + e * 0.5), 0.6 * gain)
            tl.add(snare_h(0.85, e), at(b0 + e * 0.5 + 0.25), 0.5 * gain)
            tl.add(hat_c(0.3, e), at(b0 + e * 0.5), 0.25 * gain, -0.3)
        tl.add(crash_h(0.5, 5), at(b0 + 2), 0.3 * gain, 0.3)
    if bar % 4 == 0:
        tl.add(crash_h(0.8, bar % 5 + 1), at(b0), 0.45 * gain, -0.3)


def gong_hit(dur=4.0):
    n = n_samples(dur)
    t = t_axis(n)
    g = sum(a * np.sin(TAU * f * t) * np.exp(-t / d) for f, a, d in
            ((82, 1, 2.5), (131, 0.7, 2.0), (199, 0.5, 1.6), (287, 0.35, 1.2), (413, 0.25, 0.9)))
    return g * (1 - np.exp(-t / 0.004))


TALK_STEMS = ("pulse", "pad", "theme")
# the chords of the fight's two themes, per bar: the third over the root (3 minor, 4 major)
MOSCOW_QUAL_A = [3, 4, 4, 4, 3, 4, 3, 4]   # Dm Bb Eb A Dm Bb Gm A
MOSCOW_QUAL_B = [4, 3, 3, 4] * 2           # theme B a semitone up: E Ebm Abm Bb (the Neapolitan, i, iv, V of Eb minor)


def heartbeat(tl, at, beat, root, gain):
    """A slow heart on the timpani, lub-dub, a beat between the two: what is left of the fight's drums when it is calm."""
    tl.add(timpani(root, 0.5, 1.6), at(beat), gain)
    tl.add(timpani(root, 0.3, 1.2), at(beat + 0.5), gain * 0.6)


def sad_chord(tl, at, beat, root, third, beats, gain, seed):
    """The strings on a chord over `root`, soft and slow: root, third and fifth an octave up, the root two octaves down."""
    spb = 60 / MOSCOW_BPM
    for k, m in enumerate((root, root + third, root + 7)):
        tl.add(strings(m + 12, beats * spb, 0.45, attack=0.9, rel=1.4, seed=seed + k), at(beat), gain)
    tl.add(strings(root - 12, beats * spb, 0.4, attack=0.9, rel=1.4, seed=seed + 9), at(beat), gain * 0.8)


def fear_moscow_talk():
    """The talk on the arena (kn::ClickerSequel), a loop of 16 bars (38.4 s) in stems, beat 0 at 0 s. Calm and sad (the
    author, 2026-12-18): «одиночество» does not threaten, it talks him out of the move, so no drums and no chugs here;
    those are the fight's, and even there only when his hand is fast enough (fear_alone).
    - pulse: the boss music as he first hears it, low: the organ's pedal on the roots, a slow heart on the timpani;
    - pad: the strings on the chords and a low choir, as the one who came lands;
    - theme: the mansion's theme on the piano, the second time round a glass harmonica an octave over it.
    Returns {stem: stereo loop}, linear, unmastered: render.py masters the sum and puts the same gain on each stem, so
    all of them at full are the mix."""
    spb = 60 / MOSCOW_BPM
    bars = 16
    L = bars * 4 * spb
    at = lambda beat: beat * spb
    ir = reverb_ir(2.8, damp_hz=4500, seed=34)
    stems = {}

    tl = Timeline(L, tail=8)
    for bar in range(bars):
        r = MOSCOW_HARM_A[bar % 8]
        tl.add(organ(r - 12, 4 * spb, 0.45), at(bar * 4), 0.35)
        heartbeat(tl, at, bar * 4, r, 0.4)
    stems["pulse"] = tl

    tl = Timeline(L, tail=8)
    for bar in range(bars):
        sad_chord(tl, at, bar * 4, MOSCOW_HARM_A[bar % 8], MOSCOW_QUAL_A[bar % 8], 4, 0.5, seed=bar * 7)
        if bar % 2 == 0:
            r = MOSCOW_HARM_A[bar % 8]
            tl.add(choir(r + 12, 8 * spb, 0.35, seed=bar), at(bar * 4), 0.16)
    stems["pad"] = tl

    tl = Timeline(L, tail=8)
    rng = np.random.default_rng(42)
    melody = mel_abs(R.TEN_MEL, 0, MOSCOW_TR) + mel_abs(R.TEN_MEL, 8, MOSCOW_TR)
    for b, m, ln in melody:
        tl.add(R.piano(m, ln * spb * 1.3, 0.55 * rng.uniform(0.9, 1.0)), at(b) + human(rng, 0.006), 0.7)
    for b, m, ln in mel_abs(R.TEN_MEL, 8, MOSCOW_TR):
        tl.add(glass(m + 12, ln * spb, 0.35), at(b), 0.18)
    stems["theme"] = tl

    # the pulse plays alone first, the theme is the tune: both over the strings
    level = {"pulse": 2.0, "pad": 1.0, "theme": 1.5}
    return {name: level[name] * reverb(circ_filter(t.loop(), "highpass", 35, 2), ir, wet=0.28, loop=True) for name, t in stems.items()}


def sos_filter_st(x, hp):
    return np.stack([sos_filter(x[:, c], "highpass", hp, 2) for c in range(2)], axis=1)


def moscow_final_hit(tl, at_s, root=38, gain=1.0):
    """The last D of fear_moscow: the whole band and the organ on one chord, choir, boom, gong, crash, timpani."""
    rng = np.random.default_rng(43)
    riff(tl, rng, 0, 60 / MOSCOW_BPM, "o---------------", root, vel=1.0, bass=0.6, gain=0.5 * gain, t0=at_s)
    for m in (root - 12, root, root + 12, root + 19, root + 24, root + 27, root + 31, root + 36):
        tl.add(organ(m, 4.0, 0.9), at_s, 0.45 * gain)
    for m in (root + 24, root + 27, root + 31):
        tl.add(choir(m, 3.5, 0.7, seed=m), at_s, 0.3 * gain)
    tl.add(boom(3.0), at_s, 0.8 * gain)
    tl.add(gong_hit(), at_s, 0.5 * gain)
    tl.add(crash_h(1.0, 9, 3.5), at_s, 0.6 * gain, -0.3)
    tl.add(timpani(root, 1.0, 3.0), at_s, 0.6 * gain)


def fear_moscow_end():
    """The hit that ends fear_moscow on the beat «переезд» falls (Audio: the piece's `end`): the track's own last D,
    rung out. Mastered by render.py to fear_moscow's peak."""
    tl = Timeline(6.0, tail=4)
    moscow_final_hit(tl, 0.0)
    x = tl.oneshot()
    x = sos_filter_st(x, 35)
    x = reverb(x, reverb_ir(2.2, damp_hz=5000, seed=33), wet=0.2, loop=False)
    x = np.tanh(x * 1.3) / 1.3
    return fade(x, 0.0005, 1.5)


CALM_GAIN = 3.6   # the base after the card about -18 LUFS alone, near the talk before it (-16): the drop stays the peak
FIGHT_STEMS = ("", "epic")   # the base is fear_alone.ogg itself, the epic is fear_alone.epic.ogg, muted at the start


def fear_alone():
    """The last fight, «одиночество» (not a loop, ~70 s), in two stems the engine mixes in step (ClickerArgs::paceStems):
    - "" (fear_alone.ogg): the base, always heard. The title card's drop, as every boss of the game has (the organ's
      cluster, choir, screech, growl, two booms), then calm and sad (the author, 2026-12-18): the strings on the chords,
      a slow heart on the timpani, the theme, «Моя Москва» and theme B on the piano. The first try is almost always lost
      by hand, and it is lost to this, not to the epic music;
    - "epic": fear_moscow made bigger, double time from the first bar: the chugs, the organ and the choir; the theme on
      the organ and a supersaw lead with the guitar an octave up; the anthem on the organ and the lead guitar over the
      whole band in half time; theme B a semitone up (Eb minor), a snare roll, the final Eb. Up only while his pace beats
      the foe in time (the autoclicker's return).
    Both on the same grid and harmony, so the epic comes in anywhere. Mastered together here (finish_stems), -15 LUFS."""
    spb = 60 / MOSCOW_BPM
    rng = np.random.default_rng(44)
    harm_a = MOSCOW_HARM_A
    harm_b = [r + 1 for r in MOSCOW_HARM_B]   # a semitone up
    BRK = 12
    THB = BRK + 4
    BUILD = THB + 8
    END = BUILD + 2
    length = T0 + END * 4 * spb + 7
    tl = Timeline(length, tail=7)
    base = Timeline(length, tail=7)
    at = lambda beat: T0 + beat * spb

    card = Timeline(4.0, tail=6)
    card.add(boom(3.0), 0.0, 1.0)
    card.add(boom(2.0), 0.02, 0.6)
    for m in (26, 38, 44, 50, 51, 56, 62, 63, 68):
        card.add(organ(m, 0.95, 0.95), 0.0, 0.55)
    for m in (62, 63, 68, 69):
        card.add(choir(m, 0.9, 0.8, seed=m), 0.02, 0.5)
    card.add(screech(90, 0.95, seed=4), 0.05, 0.25)
    card.add(growl(0.95, 49.0, seed=7), 0.0, 0.35)
    card.add(cluster_guitar([38, 44, 45, 51], 0.95), 0.0, 0.45)
    card.add(gong_hit(), 0.0, 0.55, -0.2)
    rc = reverse_crash(0.7, 15)
    card.add(rc, T0 - len(rc) / SR, 0.6, 0.2)
    base.add(card.oneshot(), 0.0, CARD_GAIN)

    # 0-3: double time at once, the organ on the chords, the choir
    for bar in range(4):
        moscow_drums(tl, at, bar, "double")
        riff(tl, rng, bar * 4, spb, "omomomomomomo-3-" if bar % 2 else "omomomomomomomom", 38, vel=0.9, bass=0.55)
        for m in (50, 57, 62):
            tl.add(organ(m, 4 * spb, 0.65), at(bar * 4), 0.35)
        for m in (62, 69):
            tl.add(choir(m, 4 * spb, 0.5, seed=bar), at(bar * 4), 0.2)
    # 4-11: the theme on the organ and a supersaw, the guitar an octave up; bar 11 cut to 3 beats for the anthem's pickup
    PU = BRK * 4 - 1
    th = [(b, m, min(ln, PU - b)) for b, m, ln in mel_abs(R.ornament(R.TEN_MEL, rng), 4, MOSCOW_TR) if b < PU]
    inst_line(tl, rng, th, spb, organ, gain=0.7, legato=0.98)
    inst_line(tl, rng, th, spb, supersaw, gain=0.35, legato=0.92)
    guitar_line(tl, [(b, m + 12, ln) for b, m, ln in th], spb, gain=0.35, seed=13)
    for bi in range(8):
        bar = 4 + bi
        moscow_drums(tl, at, bar, "double")
        riff(tl, rng, bar * 4, spb, "omomomomomomomom" if bi < 7 else "omomomomomom", harm_a[bi], vel=0.85, gain=0.4, bass=0.5)
        r = harm_a[bi] + 24
        for m in (r, r + 3 if harm_a[bi] % 12 in (2, 7) else r + 4, r + 7):
            tl.add(choir(m, (4 if bi < 7 else 3) * spb, 0.5, seed=bi + 60), at(bar * 4), 0.2)
    # the anthem with the band: organ and lead guitar on the tune, power chords and the choir on its harmony, half time
    b0 = (BRK - 1) * 4
    for b, m, ln in ANTHEM:
        tl.add(organ(m, ln * spb * 0.92, 0.85), at(b0 + b), 0.6)
        d = min(ln * spb * 0.8, ln * spb - 0.05)
        tl.add(R.lead_guitar([(0.0, m - 12, d, "")], vel=0.85, seed=14), at(b0 + b), 0.4)
    harm = [(3, 38, (0, 3, 7))] + ANTHEM_HARM
    for (b, root, chord), e in zip(harm, [h[0] for h in harm[1:]] + [20]):
        for k, iv in enumerate(chord):
            tl.add(choir(root + 24 + iv, (e - b) * spb, 0.6, seed=k + b + 70), at(b0 + b), 0.25)
        tl.add(organ(root - 12, (e - b) * spb * 0.98, 0.7), at(b0 + b), 0.35)
        tl.add(timpani(root, 0.9), at(b0 + b), 0.5)
        pattern = "o" + "-" * (int((e - b) * 4) - 1)
        riff(tl, rng, b0 + b, spb, pattern, root, vel=0.9, gain=0.38, bass=0.5)
    for bar in range(BRK, THB):
        moscow_drums(tl, at, bar, "half", 1.1)
    # theme B a semitone up, double time, the supersaw and the guitar
    guitar_line(tl, mel_abs(MEL_B_MINOR, THB, MOSCOW_TR + 1), spb, gain=0.55, seed=15)
    inst_line(tl, rng, mel_abs(MEL_B_MINOR, THB, MOSCOW_TR + 1), spb, supersaw, gain=0.3, legato=0.92)
    for bi in range(8):
        bar = THB + bi
        moscow_drums(tl, at, bar, "double")
        riff(tl, rng, bar * 4, spb, "omomomomomomomom", harm_b[bi], vel=0.85, gain=0.4, bass=0.5)
        r = harm_b[bi] + 12
        for m in (r, r + 7, r + 12):
            tl.add(organ(m, 4 * spb, 0.5), at(bar * 4), 0.3)
    # two bars of build: a snare roll in 16ths growing, the chugs on the dominant (Bb)
    for bi in range(2):
        bar = BUILD + bi
        for s in range(16):
            v = 0.45 + 0.5 * (bi * 16 + s) / 32
            tl.add(snare_h(v, s), at(bar * 4 + s * 0.25), 0.55)
            if s % 2 == 0:
                tl.add(kick_h(0.9), at(bar * 4 + s * 0.25), 0.55)
        riff(tl, rng, bar * 4, spb, "mmmmmmmmmmmmo---" if bi else "mmmmmmmmmmmmmmmm", 46, vel=0.85, gain=0.4, bass=0.5)
        for m in (58, 65, 70):
            tl.add(organ(m, 4 * spb, 0.6), at(bar * 4), 0.3)
    tl.add(reverse_crash(0.9, 17), at(END * 4) - 0.9, 0.7, 0.2)
    moscow_final_hit(tl, at(END * 4), root=39)
    calm = Timeline(length, tail=7)
    alone_base(calm, at, spb, harm_a, harm_b, BRK, THB, BUILD, END, th)
    base.add(calm.oneshot(), 0.0, CALM_GAIN)
    return finish_stems({"": base, "epic": tl}, -15.0, verb=2.2, wet=0.2, seed=35)


def alone_base(tl, at, spb, harm_a, harm_b, BRK, THB, BUILD, END, theme):
    """fear_alone's base after the card: the same bars as the epic, calm. The strings on each bar's chord, a slow heart,
    the tunes on the piano (`theme`: the very notes of the epic's organ, the anthem an octave down and slow to the ear: its
    long notes ring), the last Eb minor soft."""
    rng = np.random.default_rng(45)
    piano_line = lambda notes, gain: [tl.add(R.piano(m, ln * spb * 1.3, 0.55 * rng.uniform(0.9, 1.0)), at(b) + human(rng, 0.006), gain)
                                      for b, m, ln in notes]
    # 0-11: theme A's chords (the intro on Dm), the heart on 1
    for bar in range(BRK):
        bi = bar - 4 if bar >= 4 else 0
        r, q = (harm_a[bi], MOSCOW_QUAL_A[bi]) if bar >= 4 else (38, 3)
        sad_chord(tl, at, bar * 4, r, q, 4 if bar < BRK - 1 else 3, 0.45, seed=bar * 5)
        heartbeat(tl, at, bar * 4, r, 0.35)
        tl.add(organ(r - 12, 4 * spb, 0.4), at(bar * 4), 0.22)
    piano_line(theme, 0.6)
    # the anthem: on the piano an octave down, the strings on its harmony
    b0 = (BRK - 1) * 4
    piano_line([(b0 + b, m - 12, ln) for b, m, ln in ANTHEM], 0.7)
    harm = [(3, 38, (0, 3, 7))] + ANTHEM_HARM
    for (b, root, chord), e in zip(harm, [h[0] for h in harm[1:]] + [20]):
        sad_chord(tl, at, b0 + b, root, chord[1], e - b, 0.45, seed=b + 70)
        tl.add(timpani(root, 0.45, 1.6), at(b0 + b), 0.3)
    # theme B a semitone up
    piano_line(mel_abs(MEL_B_MINOR, THB, MOSCOW_TR + 1), 0.6)
    for bi in range(8):
        bar = THB + bi
        sad_chord(tl, at, bar * 4, harm_b[bi], MOSCOW_QUAL_B[bi], 4, 0.45, seed=bar * 5)
        heartbeat(tl, at, bar * 4, harm_b[bi], 0.35)
    # the build: the strings swell on the dominant (Bb), the heart faster
    for bi in range(2):
        bar = BUILD + bi
        sad_chord(tl, at, bar * 4, 46, 4, 4, 0.4 + 0.15 * bi, seed=bar * 5)
        for b in (0, 2):
            heartbeat(tl, at, bar * 4 + b, 46, 0.35 + 0.1 * bi)
    # the last Eb minor, soft, rung out
    sad_chord(tl, at, END * 4, 39, 3, 12, 0.5, seed=99)
    tl.add(R.piano(39 + 12, 5.0, 0.6), at(END * 4), 0.6)
    tl.add(timpani(39, 0.5, 3.0), at(END * 4), 0.4)


def finish_stems(stems, lufs=-15.0, hp=35, verb=1.6, wet=0.16, seed=31):
    """finish() for stems played together: the same chain on each (the filters and the reverb are linear, so the stems
    still add up to the mix; the soft clip is each stem's own), then one gain for all, from the loudness of their sum.
    Returns {stem: stereo}."""
    ir = reverb_ir(verb, damp_hz=5000, seed=seed)
    out = {}
    for name, tl in stems.items():
        x = tl.oneshot()
        x = np.stack([sos_filter(x[:, c], "highpass", hp, 2) for c in range(2)], axis=1)
        x = reverb(x, ir, wet=wet, loop=False)
        x = np.tanh(x * 1.3) / 1.3
        x = np.stack([sos_filter(x[:, c], "lowpass", 13000, 2) for c in range(2)], axis=1)
        out[name] = x
    n = max(len(x) for x in out.values())   # one length: oneshot() cuts each at its own last sound
    out = {name: fade(np.pad(x, ((0, n - len(x)), (0, 0))), 0.0005, 0.6) for name, x in out.items()}
    total = sum(out.values())
    gain = db(lufs - measure_lufs(total, False))
    peak = np.max(np.abs(total)) * gain
    if peak > db(-1.0):
        gain *= db(-1.0) / peak   # the sum is mixed as it is, no limiter after: its peak sets the ceiling
    return {name: x * gain for name, x in out.items()}
