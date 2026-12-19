# tools/music

Audio for "I love Kuni" (prologue, dream chapters, interludes, epilogues), synthesized from scratch with numpy/scipy
(no samples, no external synths). Output goes straight into `data/`. The one exception is `rec/`: sounds the author
recorded himself (the spoon in his tea), cut and varied by `render.py` like any other.

- `synth.py`: the small synth/sequencer library. It has oscillators, ADSR, FM e-piano, bell,
  additive pad, bass, drums, noise (periodic/loopable), circular FFT filters,
  convolution reverb, echo, `Timeline` mix bus, `fold_loop`/`crossfade_loop`,
  loudness mastering (ffmpeg `ebur128`), ogg encoding, and the loop seam check.
- `render.py`: the track and SFX definitions plus the render driver.
- `fight.py`: the fight tracks (not loops: `render.py` `ONESHOT_MUSIC`): the metal kit, saw bass, supersaw, organ,
  choir, the 1 s horror title-card hit and the guitar-riff helpers.
- `finale.py`, `finale_hum.py`: the candidates for the last avatar choice; the game's `finale` is `finale_hum.py` 1.
- `aggro.py` + `hum/aggro.json`: the author's hummed `aggro.mid` (175 bpm shuffle, F# minor), quantized, and the
  helpers to re-orchestrate it under Kuni's theme (`Song`, `glide_line`).
- `unused/`: finished loops the game doesn't use yet (`render.py` `UNUSED`, rendered only by name), outside `data/` so
  they are not packed. Empty for now.

## Run (from repo root)

    ~/.local/bin/uv run --with numpy --with scipy tools/music/render.py           # everything
    ~/.local/bin/uv run --with numpy --with scipy tools/music/render.py rain page # selected

Alternatively you can use the local venv:

    ~/.local/bin/uv venv tools/music/.venv && VIRTUAL_ENV=tools/music/.venv ~/.local/bin/uv pip install numpy scipy
    tools/music/.venv/bin/python tools/music/render.py

Requires `ffmpeg` with libvorbis. A full render takes about 4–5 minutes (the bowed strings are slow) and is deterministic (fixed seeds).

## Outputs

| file | kind | notes |
|---|---|---|
| `data/music/night_code.ogg` | loop 82.3 s | 70 bpm lo-fi, Kuni's theme (24 bars), -16 LUFS |
| `data/music/menu.ogg` | loop 53.3 s | theme variation, +2 semitones, bell lead, -16 LUFS |
| `data/music/rain.ogg` | loop 40 s | rain + drips + one distant thunder, -18 LUFS |
| `data/music/fans.ogg` | loop 24 s | fan whoosh + beating hum at 140 Hz and 163 Hz, -21 LUFS |
| `data/music/daily.ogg` | loop 55.4 s | 104 bpm gavotte: theme on ornamented harpsichord, alberti, pizzicato, strings, flute; -16 LUFS |
| `data/music/tender.ogg` | loop 72.7 s | 66 bpm, lute-stop harpsichord arpeggios, theme on solo violin, flute outro; -16 LUFS |
| `data/music/tender_fire.ogg` | loop 72.7 s | `tender` with the fireplace bed baked in (-14 dB); -16 LUFS |
| `data/music/tension.ogg` | loop 54.5 s | 88 bpm A minor, 3+3+2 low-string ostinato, timpani, harpsichord stabs, theme bent to minor; -16 LUFS |
| `data/music/mystery.ogg` | loop 48 s | 60 bpm glass harmonica, celesta motif 0-3-4-7, reversed swells, clock tick; -17 LUFS |
| `data/music/tarot.ogg` | loop 58.2 s | 66 bpm, D dorian: bell arpeggio over glass pads and a low string drone, reversed swells, no drums; -17 LUFS |
| `data/music/night_kuni.ogg` | loop 64 s | 60 bpm music-box lullaby of the theme over e-piano + strings, -2 st; -17 LUFS |
| `data/music/night_kuni_rev.ogg` | loop 64 s | the same lullaby played backwards (the horror rounds of «На краю контекста»); -18 LUFS |
| `data/music/morning.ogg` | loop 75.8 s | 76 bpm, +2 st, violin then flute, harpsichord, birds; last 4 bars e-piano only; -16 LUFS |
| `data/music/finale.ogg` | loop 83.5 s | 69 bpm, C major, the author's hummed chiptune (`finale.mid`): his low-G-B ostinato on a soft pulse with echo (the low note C E C E bar by bar), Kuni's theme note for note on the chip lead (A over F Em Am Em, B over F C F/C E7); -16.4 LUFS; `finale_hum.py` |
| `data/music/finale.choice.ogg` | layer 83.5 s | the orchestra under the game tune: string chords, double bass on his bass, violins in unison with the theme (violas an octave down in B), cello on guide tones, horns and choir in B, glockenspiel on the ostinato two octaves up, timpani at the sections; silent until the last avatar choice, -13.8 LUFS together |
| `out/review/final-choice-v2/*.ogg` | four candidates | piano / chip / morning / waltz, each `before`, `after` and `switch`; `finale.py [1 2 3 4]` |
| `out/review/final-choice-v3/*.ogg` | four candidates 83.5 s | on the author's hummed chiptune (`finale.mid`: 69 bpm, C, the low-G-B ostinato, C Em / Fmaj7 F/C Em7): orchestra / piano / band / 8-bit, each `before`, `after` and `switch`; `finale_hum.py [1 2 3 4]` |
| `data/music/jump.ogg` | loop 49.7 s | 116 bpm, string ostinato, harpsichord 16ths, timpani, theme in octaves; -15 LUFS |
| `data/music/bad_end.ogg` | loop 53.3 s | 54 bpm, theme in C minor on a detuned music box, cold drone; -18 LUFS |
| `data/music/doubt.ogg` | loop 30.0 s | 64 bpm, Papik's doubt (ch4 «Сомнения»): PROG_A two octaves down in minor on low cellos, muffled lub-dub on 1 and 3, dull pizz roots, sub drone, no lead; -17 LUFS |
| `data/music/pause.ogg` | loop 246.2 s | pause-menu bed everywhere but «На краю», a quiet heaven with no lead: 0:00 high «aah» choir + glass at 48 bpm (F lydian, F <-> G/F), 1:20 52 bpm calm part with 1-2 inner voices stepping mid-chord, 2:15 the same with slow harp rolls, ending on PROG_A without the theme; rare glass sparkles; -35 LUFS |
| `data/music/pause_dark.ogg` | loop 83.5 s | 46 bpm pause-menu bed for «На краю контекста»: low cellos Dm-Bb-Gm-A, sub drone with a tritone, far timpani, four swelling organ howls, no lead; -35 LUFS (approved by the author at 15% volume, quiet by design) |
| `data/music/ending.ogg` | loop 76.4 s | credits song v2: 88 bpm ballad in C: the 03:47 motif alone on a bell (clock ticks), Kuni's theme on solo violin over piano arpeggios, theme B on flute with brushes, the full band (violin + flute, kick/snare, her collar bell on 2 and 4), the motif turns major and Fmaj9 -> Cmaj9 glass rings with no cadence; -17 LUFS |
| `data/music/ending_old.ogg` | loop 60.7 s | the previous credits song (`ending_old`): 166 bpm E-major piano-pop band, chorus in C with the theme at half speed; not used by the story; -16 LUFS |
| `data/music/game.ogg` | loop 121.4 s | 174 bpm, the only fast loop (the first tic-tac-toe loop, renamed): woodblock tic-tac intro, theme A on a pulse chip lead + piano and theme B on flute (note values doubled), then a 36-bar bridge on the author's hummed C#-minor riff and half-time groove (kawaii.mid) with a written overdriven lead (his F#-B lick, Kuni's theme +4, a climb to G#6) and his 4-bar drum break (A B E E7 into Fmaj9), then the theme on the lead guitar; bells only in the second half (glockenspiel chimes on the riff's stabs and the solo's long notes, arpeggios two octaves up in the reprise, Kuni's collar-bell jingle on 2 and 4 from bridge bar 17); -16 LUFS |
| `data/music/tictactoe.ogg` | loop 132 s | 80 bpm, the calm tic-tac-toe loop: e-piano, brushes, a quiet woodblock tic-tac; theme A on e-piano, theme B on flute, a bridge in turns (e-piano moves, flute answers, a woodblock knock puts the piece down; Bb C/Bb Am7 Dm9 Gm9 C9sus F, Bbm6 D7b9, thirds into E7b9), then the theme on the music box with glockenspiel (bells only there); -17 LUFS |
| `data/music/nika_meet.ogg` | loop 90 s | Nika's route climax (the Moscow arrival, her epilogue): 88 bpm 3/4 waltz in A major with a lydian D# (A C#m7 Dmaj7#11 E, F#m9 Dmaj9 Bm11 E), felt-piano waltz figures, her tune on celesta, a solo cello answers (him), then both, glass + soft wind, a shaker, no drums; the last 8 bars the tune alone on piano; -17 LUFS |
| `data/music/nika_unused.ogg` | loop 80 s | a kept Nika candidate, not in the story yet: 96 bpm bedroom-indie groove in E dorian, muted guitar chops, bouncy bass, rimshot kit, a cheeky chip lead with a blue note, half-time warm middle on e-piano + glass, a drum break at the end; -17 LUFS |
| `data/music/workshop.ogg` | loop 83.5 s | «Серый грунт», the airbrush workshop (Yara's place): 92 bpm garage indie in D mixolydian (D C G D, middle Bm G C A), palm-muted clean guitar eighths, finger bass, a dry kit (rimshots in the intro), the tune on a second clean guitar that stops dead and adds one dry note after the stop (her joke one beat too long), a pad under the middle, one airbrush pass at the start and before the seam, a small dry room; -17 LUFS |
| `data/music/yara.ogg` | loop 78.4 s | «Семь утра», Yara's theme (the gym, the paint-shop drive): 98 bpm slow funk in E dorian (Em9 A13, middle Cmaj7 D6 Bm7 Bsus), a rep-like clav + bass riff in unison, e-piano stabs, airbrush puffs as the shaker, a pad that breathes (2 bars in, 2 out), the tune on e-piano with the late note after each stop, a weight plate set down once per loop; -17 LUFS |
| `data/music/nika_call.ogg` | loop 87.3 s | Nika's calls (she is in Moscow, he is home), the lead-in to `nika_meet`: 88 bpm (nika_meet's quarter) half-time lo-fi on nika_meet's harmony in A (A C#m7 Dmaj7#11 E, F#m9 Dmaj9 Bm11 E); night_code's sound (e-piano strum, kit, dotted-eighth echo, vinyl) with tape wow, her tune on clean guitar, the B on e-piano + celesta; from the second A a quiet piano plays nika_meet's waltz figure (6-eighth groups) across the 4/4; -17 LUFS |
| `data/music/fireplace.ogg` | loop 30 s | fire roar, crackles, pops; -20 LUFS |
| `data/music/car.ogg` | loop 24 s | inside an old V8 car: burble, road roar, bumps; -20 LUFS |
| `data/music/swagger.ogg` | loop 120.7 s | 175 bpm half-time trap on the author's hum (aggro.mid, `aggro.py`): his sung section as the hook on chip + e-piano, 808 on his bass, her theme as the verse, his guitars in the drop (the stabs on his own bass and drums), breakdown with music-box answers, a quiet collar bell on beat 3; -15 LUFS |
| `data/music/assertive.ogg` | loop 131.7 s | 175 bpm, the author's hum as a band (aggro.mid, `aggro.py` `assertive()`): his B5/A5 stabs with her theme on chip as the lead-in, his breakdowns with her music-box answers, his gallop with his sung line on her harpsichord (octaves, triplet arpeggios, pizzicato, violin, timpani), her theme on the lead guitar over his low gallop, an 8-bar ending in the grid landing on the high F#; double-tracked guitars (random 3-14 ms per take, no lean), Kuni's bus binaurally circling the listener (ITD 0.7 ms, head shadow, `ASSERTIVE_PATH`); -15 LUFS |
| `data/music/fear_laziness.ogg` | once 76.1 s | not a loop (`fight.py` `fear`): the fight with «лень», 0-1 s a horror hit under the title card (sub boom, demon growl, distorted A-Bb-Eb cluster, screeching violins; its lows cut at 1.12 s), the fight lands at 1.0 s; 140 bpm techno-metal in A minor, the mansion's theme on a supersaw, then on the lead guitar with a violin counter-line, a half-time breakdown at 0:35-0:42 (E6/F6 supersaw stabs over E-Bb / F-B tritones on violins + organ), theme B on guitar, the last chorus in octaves with a high choir, a final A; the bass ducks under the kick, no reverb under 300 Hz; -15 LUFS |
| `data/music/fear_social.ogg` | once 76.1 s | `fear_laziness` with another breakdown (0:35-0:42): a supersaw line in halves and quarters (E G# A, G# F E, F A B, C B A) with organ triads on the quarters (E major, then F major, the pedal moves to F) under it, the tritones lower; -15 LUFS |
| `data/music/fear_moscow.ogg` | once 86.2 s | not a loop (`fight.py`): the hero's fear of moving to Moscow as a boss fight, 0-1 s a horror hit under a title card (organ tritone cluster, choir, gong, distorted cluster), the fight lands at 1.0 s; 100 bpm drop-D half time, the mansion's theme in D minor on pipe organ with a choir, its last bar cut to 3 beats, and ~29.2-39.4 s the breakdown starts right on the pickup: the fight silent, the whole chorus «Дорогая моя столица, золотая моя Москва» (Dunayevsky's «Моя Москва», the only quote of it) on the lead guitar alone, every note picked and stopped (the last «Москва» holds, sinks a tone to C over its last 1.5 beats and rings into theme B), over choir chords, organ pedal and timpani; then theme B on lead guitar, from ~58.6 s double time with the theme on guitar + organ, a final D on organ, choir, gong; -15 LUFS |
| `data/music/fear_moscow.json`, `fear_moscow.end.ogg` | grid + end hit 8.44 s | its beat grid (100 bpm, first beat 1.0 s, `end: true`) and the hit that ends it on a beat after the win (`fight.py` `fear_moscow_end`: final D on organ, choir, gong; peak -8.5 dBFS, as loud as the fight); the engine rings it out under what comes next |
| `data/music/fear_moscow_talk.{pulse,pad,theme}.ogg`, `.json` | layered loop 38.4 s | 16 bars at 100 bpm, beat 0 at 0 s (`fight.py` `fear_moscow_talk`, `TALK_STEMS`): the calm, sad lead-in to the last fight, no drums, no chugs; pulse (organ pedal, a slow timpani heart), pad (strings on the chords, low choir), the theme on piano (glass harmonica an octave up the second time); all three together -16 LUFS, one gain for all (`render.py` `LAYERED`), the seam of every stem checked; the engine mixes them (docs/AUDIO.md «Слои») |
| `data/music/fear_alone.ogg`, `fear_alone.epic.ogg`, `.json` | once 74.4 s, two stems | not a loop (`fight.py` `fear_alone`, `render.py` `LAYERED_ONCE`): the final boss in two stems played in step. `fear_alone.ogg` is the base (the stem ""), always heard: the card's drop, then calm (`alone_base`: strings on the chords, a slow timpani heart, the theme, the anthem an octave down and theme B on piano, a soft Eb minor at the end), ~-19.6 LUFS alone; `epic` (`muted` in the json) is the old track: double time, the theme on organ + supersaw + guitar, the anthem with the band, theme B in Eb, the snare roll, the final Eb hit. Mastered together (`finish_stems`: the same chain on each, one gain), -15 LUFS; grid 100 bpm, first beat 1.0 s; the engine brings `epic` up while the player is on pace (`ClickerArgs::paceStems`) |
| `data/sound/*.ogg` | one-shots | prologue: keys, backspace, enter, fans_to_rain, page, buzz, bell; dream: rain_to_fans, pop, remember, purr, bell_collar, door, door_close, clock_tick, clock_tick_1/clock_tick_2 (one tick, one tock of it: the clicker counts its last seconds with them in turn), clock_start, thunder, oracle_sat, oracle_unsat, doorbell, dishes, glitch, shimmer, ringback; «Край»: heartbeat, ink_vanish, name_crunch, whisper_breath, tinnitus; gestures on the panel (`gesture::*::sound`, each step of the hand): spoon_clink_1…5 (each half turn of the tea, one take at random: the author's recording rec/sugar_mix, a little higher or lower each time), spoon_done (the spoon knocked off on the rim after it, rec/sugar_mix_end), pendulum_nudge, glass_wipe_1…3 (each stroke on the mirror, a damp swish with no tone), night kitchen: kettle_click (switch on), kettle_boil (3.5 s heat-up to rolling boil, switch snaps off), tea_pour (hot water into the cup, pitch rises), sugar_pour_1…3 (a teaspoon of sugar, grainy patter), fur_rub (each stroke behind her ear), porcelain_lid (the sugar bowl found), pencil_strike, key_turn, airbrush, laptop_shut (the Oracle lever is oracle_unsat, her hand is heartbeat); achievement (the «получено достижение» card: E G A of the theme on bells over Fmaj9 glass); the clicker (`kn::clicker`): clicker_hit_1…3 (a punch: pitch-dropping thump + slap, one take at random), clicker_crit (heavier, with a metallic ring), clicker_down (the knock-out thud and a rising C-major sparkle), clicker_whoosh (the clock ran out: his bat goes up and comes down), clicker_smash (it lands on you: a boom, a crunch, a ringing; then `tinnitus` over the black). Peak -3 dBFS, except dense ones set lower in `SFX` (remember/purr/oracle_sat/doorbell/dishes/shimmer -5, bell_collar -7, glitch -9, ringback -14, heartbeat -6, ink_vanish/name_crunch -8, whisper_breath -10, tinnitus -16, glass_wipe -9, fur_rub/airbrush -9, pencil_strike -6, spoon_clink/spoon_done -4, achievement -6, clicker_hit/clicker_down -4, clicker_whoosh -5, clicker_smash -1.5) |

The full list with moods and where to use each id is in `docs/AUDIO.md`.

## Does the stack play real music

Yes. It was checked by ear on popular melodies: a two-hand piano arrangement transcribed from sheet music (numbered
notation, 45 bars) was sequenced on a `Timeline` with `epiano` and `reverb`, mastered with `master_loudness`, and
the author recognized the tune. So pitch, timing, chords, ties and triplets come out right; if a track sounds wrong,
look at its notes, not at the synth.

The test material was somebody else's song, so neither the script nor the render is in the repo, and none of it may
be added. Tracks in `render.py` are original.

## How the loops stay seamless

Loops are rendered circularly. Notes and reverb tails that run past the loop end are
folded back onto the start, noise is generated in the frequency domain (periodic
by construction), filters are applied via FFT, and every LFO or tone frequency has an
integer number of cycles per loop. `render.py` asserts that the decoded ogg has the
exact sample length and that the seam jump `|x[0]-x[-1]|` is below 1.5x the
99.9th percentile of normal sample steps.
