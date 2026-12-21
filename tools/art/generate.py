#!/usr/bin/env python3
"""Generate story art from docs/art/*.md (format: docs/art/README.md).

An id is `<doc>/<name>`: `### key` in docs/art/03_memory/02_locked.md is `03_memory/02_locked/key` (KN_IMAGE(key) under
KN_IMAGE_DIR("03_memory/02_locked") in story/src/story/03_memory/02_locked/Images.h); `edit` and
`refs` may name an image of the same doc by its short name. Images used by the game (KN_IMAGE ids from
`i_love_kuni --dump-images`) go to data/img/<id>.webp, helper images (bases for edits) to art/base/<id>.webp. Every image gets a json with the spec it was made from, so an
image is regenerated only when its description changed: art/spec/<id>.json for game images (data/ ships with the game,
the prompts stay out of it), art/base/<id>.json for bases. The layout hints the engine reads (avoid boxes, censor boxes,
character head points, screens), and nothing else, are written into data/img/<id>.json on every run, without
regenerating anything.

    python3 -I tools/art/generate.py                  # everything missing or stale
    python3 -I tools/art/generate.py 00_prologue/room    # these ids (regenerated even if up to date)
    python3 -I tools/art/generate.py --list           # status only
    python3 -I tools/art/generate.py --adopt 00_prologue/city  # accept the existing file as matching its description
    python3 -I tools/art/generate.py --review 01_meeting/01_rain/sofa_sleep  # self-review sheet: the lines over the image + checklist
    # `- frozen: <why>` in a spec: a hand-made file, never regenerated (batch run skips it, by id refuses); `--adopt` it after a hand edit
    python3 -I tools/art/generate.py --lint           # text vs `- shows:` and banned prompt phrases (README `- ban:`)
    # IRL pictures (`- world: irl`) are drawn with {KAWAII7} appended when their prompt lacks it (prompt_to_send; README)
"""
import argparse
import datetime
import fcntl
import functools
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / "docs" / "art"
GAME_DIR = ROOT / "data" / "img"
BASE_DIR = ROOT / "art" / "base"
EXTRAS_DIR = ROOT / "extras" / "img"   # originals of the censored pictures (tools/art/split_extras.py)
SPEC_DIR = ROOT / "art" / "spec"   # specs (prompts) of the game images: kept out of data/, which ships
SKILL_DIRS = [Path.home() / ".zcode" / "skills", Path.home() / ".claude" / "skills"]   # ZCode, Claude Code


def skill(name):
    """`generate.py` of a user-level skill (sdxl, openrouter-image): from the first skills folder that has it."""
    found = [d / name / "generate.py" for d in SKILL_DIRS if (d / name / "generate.py").is_file()]
    return found[0] if found else SKILL_DIRS[-1] / name / "generate.py"


SDXL = skill("sdxl")
OPENROUTER = skill("openrouter-image")
ZIGZAG = ROOT / "tools" / "art" / "zigzag_split.py"   # `gen: split`: the zigzag tear between two pictures
MUSIC_PY = ROOT / "tools" / "music" / ".venv" / "bin" / "python"   # the venv with numpy (merge_frame.py, zigzag_split.py)
SDXL_NEGATIVE = "(text:2), (signature:2), raw photo"   # the default of the sdxl skill; `- negative:` adds to it
# `gen: closeup`: what gemini is told before the picture's own prompt (what is in the piece)
CLOSEUP = ("The first image is a small piece of a larger picture of the same anime manga, scaled up, so it is blurry and "
           "pixelated. Redraw it as a sharp, clean, detailed close-up at full resolution: exactly the same framing and "
           "composition, the same characters in the same poses with the same expressions, the same clothes, colours, "
           "lighting and art style (soft painterly anime, clean line work). Only add the fine detail a real close-up "
           "drawing has: crisp eyes, hair strands, fabric folds, clean edges. Do not add, remove or move anything; what "
           "the edge of the image cuts stays cut there. No text, no letters, no speech bubbles, no frames.")
CLOSEUP_REFS = (" The other images are references of the characters: their faces, hair colours and clothes must match "
                "them exactly (do not change the framing for them).")
LOCAL_ENV = dict(os.environ, no_proxy="localhost,127.0.0.1", NO_PROXY="localhost,127.0.0.1")


# ------------------------------------------------------------------------------------------------------ parsing

EDITABLE = ("gen", "refs", "prompt")   # what the in-game redraw window (`--entry`, `--try`, `--accept`) may change
# compiled once: the docs are some 28 thousand lines, and the in-game redraw window waits for them to be parsed
DEFINE_LINE = re.compile(r"^- define (\w+):\s*(.+)$")
IMAGE_HEAD = re.compile(r"^### `?(\w+)`?\s*$")
FIELD_LINE = re.compile(r"^- (\w+):\s*(.*)$")


def parse_docs(overrides=None):
    """{id: spec}. spec: gen ('sdxl'|'edit'), cutout, width, height, seed, source, prompt, avoid, anchors, doc.
    `overrides`: {id: {key: raw value}} for EDITABLE keys, read instead of what the doc says (a redraw on trial)."""
    overrides = overrides or {}
    images = {}
    shared = shared_defines()
    for md in doc_files():
        defines, cur = dict(shared), None

        def close(cur, where):
            # an override of a key the entry does not have yet (`refs` of an `edit`)
            for key, val in overrides.get(cur["id"], {}).items() if cur else ():
                if key not in cur["raw"]:
                    field(cur, key, val, where)

        def field(cur, key, val, where):
            val = overrides.get(cur["id"], {}).get(key, val)
            if key in EDITABLE:
                cur["raw"][key] = val
            if key == "gen":
                parse_gen(cur, val, where)
                if cur.get("source"):
                    cur["source"] = qualify(cur["source"], md)
                if cur.get("source2"):
                    cur["source2"] = qualify(cur["source2"], md)
            elif key == "prompt":
                cur["prompt"] = val
            elif key == "negative":
                cur["negative"] = val
            elif key == "refs":
                cur["refs"] = [qualify(r, md) for r in val.split()]
            elif key == "frozen":
                # a hand-picked/hand-drawn file (a copy of a repo reference): never remade from the prompt, not in spec
                cur["frozen"] = val
            elif key in ("avoid", "censor"):
                # censor: nudity, painted black by the engine with «Цензурировать наготу»; layout, not spec
                for box in filter(None, (b.strip() for b in val.split(";"))):
                    nums = [float(x) for x in box.split()]
                    if len(nums) != 4:
                        sys.exit(f"{where}: {key} box needs x y w h, got {box!r}")
                    cur[key].append(nums)
            elif key == "shows":
                # what the panel text claims and the picture must show; checked by eye (`--review`), linted
                # against the story text (`--lint`); not part of the spec, so it never makes an image stale
                cur["shows"] = [x.strip().lower() for x in val.split(",") if x.strip()]
            elif key == "time":
                # time of day of the picture (morning|day|evening|night, none = no light cue), read by ArtContinuityTest; not in spec
                if val not in ("morning", "day", "evening", "night", "none"):
                    sys.exit(f"{where}: time is morning|day|evening|night|none")
                cur["time"] = val
            elif key == "world":
                # house (Kuni's world) | irl | both (a world tear, `gen: split`: the bridge between them), read by
                # ArtContinuityTest: one page never mixes house and irl; not in spec
                if val not in ("house", "irl", "both"):
                    sys.exit(f"{where}: world is house|irl|both")
                cur["world"] = val
            elif key == "style":
                # `style: own` = an IRL picture in a style of its own (a 3D render, a photo on a screen): no {KAWAII7}
                # appended (kawaii_style); not in spec
                if val != "own":
                    sys.exit(f"{where}: style is own")
                cur["style"] = val
            elif key == "outfit":
                # `outfit: hidden` = Kuni's clothes are not in the picture: no `_conf` twin (her own look) needed
                if val != "hidden":
                    sys.exit(f"{where}: outfit is hidden")
                cur["outfit"] = val
            elif key == "hair":
                # `hair: hidden` = Kuni's hair ends are not in the picture, so no PINK_HAIR twin is needed
                # (ArtContinuityTest.PinkHairTwins); not in spec
                # `hair: pink` = on a `_pink` twin: the original, drawn with the pink ends at once (its prompt may be
                # silent about them), so the scene exists only where the moment is set (6.6 «Ночь» needs
                # KUNI_KEPT_PINK_HAIR); its base `<id>` is the recolour of it (`gen: edit <id>_pink`, frozen:
                # tools/art/pink_tips.py --blue) (story/tests/art/PinkTwinVersionsTest.cpp); not in spec
                if val not in ("hidden", "pink"):
                    sys.exit(f"{where}: hair is hidden|pink")
                cur["hair"] = val
            elif key == "irina_look":
                # `irina_look: hidden` = Irina is in the picture, but not her hair or clothes (eyes in a mirror):
                # no {IRINA} needed (story/tests/art/IrinaLookTest.cpp); not in spec
                if val != "hidden":
                    sys.exit(f"{where}: irina_look is hidden")
                cur["irina_look"] = val
            elif key == "bell":
                # `bell: none` = Kuni's choker in the picture has no bell; a line that rings it may not be shown
                # over it (story/tests/story/EdgeNurseryTest.cpp TheBellRingsOnlyOverAPictureWithTheBell); not in spec
                if val != "none":
                    sys.exit(f"{where}: bell is none")
                cur["bell"] = val
            elif key == "phone":
                # `phone: other` = the phone in the picture is not Kuni's or Papik's; `phone: none` = the prompt names a
                # phone that is not in the picture. Else a prompt that names a phone needs {IPHONE}
                # (story/tests/art/PhoneModelTest.cpp); not in spec
                if val not in ("other", "none"):
                    sys.exit(f"{where}: phone is other|none")
                cur["phone"] = val
            elif key in ("has", "needs"):
                # continuity facts read by story/tests/art/ArtContinuity*Test.cpp, never part of the spec:
                # `has: cat` = a cat is drawn in it; `needs: deck` = shows what is introduced by ch?/deck
                cur[key] = val.split()
            elif key == "purpose":
                # why the reader needs this panel (docs/STORY_API.md «Панель с объектом внимания»); not in spec
                cur["purpose"] = val
            elif key == "screen":
                nums = [float(x) for x in val.split()]
                if len(nums) not in (4, 5):
                    sys.exit(f"{where}: screen needs x y w h [angle]")
                cur["screen"] = nums
            else:
                nums = val.split()
                if len(nums) != 2:
                    sys.exit(f"{where}: unknown key {key!r} (an anchor needs `x y`)")
                cur["anchors"][key] = [float(x) for x in nums]

        lines = md.read_text().splitlines()
        rel = md.relative_to(ROOT)   # once per doc: pathlib takes its time with every relative_to, and the docs have 28 thousand lines
        for n, line in enumerate(lines, 1):
            where = f"{rel}:{n}"
            if m := DEFINE_LINE.match(line):
                defines[m.group(1)] = m.group(2).strip()
            elif m := IMAGE_HEAD.match(line):
                close(cur, where)
                img_id = f"{doc_id(md)}/{m.group(1)}"
                if img_id in images:
                    sys.exit(f"{where}: duplicate image {img_id}")
                cur = images[img_id] = {"id": img_id, "doc": where, "md": md, "avoid": [], "censor": [], "anchors": {},
                                        "defines": defines, "raw": {}}
            elif line.startswith("#"):
                close(cur, where)
                cur = None
            elif cur is not None and (m := FIELD_LINE.match(line)):
                field(cur, m.group(1), m.group(2).strip(), where)
        close(cur, f"{rel}:{len(lines)}")
    for img in images.values():
        if "gen" not in img or "prompt" not in img:
            sys.exit(f"{img['doc']}: {img['id']} needs `gen` and `prompt`")
        defs = img.pop("defines")
        img["kawaii"] = f"{{{KAWAII}}}" in img["prompt"]   # spelled in the entry (or its define is): no second copy
        img["prompt"] = re.sub(r"\{(\w+)\}", lambda m: defs.get(m.group(1), m.group(0)), img["prompt"])
        if re.search(r"\{\w+\}", img["prompt"]):
            sys.exit(f"{img['doc']}: undefined placeholder in prompt of {img['id']}")
        if img["gen"] in ("edit", "closeup", "split") and img["source"] not in images:
            sys.exit(f"{img['doc']}: {img['id']} edits unknown image {img['source']}")
        if img["gen"] == "split" and img["source2"] not in images:
            sys.exit(f"{img['doc']}: {img['id']} splits with unknown image {img['source2']}")
        img.setdefault("refs", [])
        if img["gen"] in ("sdxl", "text", "split") and img["refs"]:
            sys.exit(f"{img['doc']}: {img['id']}: `refs` work with `edit` and `ref` only")
        if img["gen"] == "ref" and not img["refs"]:
            sys.exit(f"{img['doc']}: {img['id']}: `gen: ref` needs `- refs: <id> ...`")
        for ref in img["refs"]:
            if is_file_ref(ref):
                if not (ROOT / ref).is_file():
                    sys.exit(f"{img['doc']}: {img['id']} refers to missing file {ref}")
            elif ref not in images:
                sys.exit(f"{img['doc']}: {img['id']} refers to unknown image {ref}")
    inherit_twin_layout(images)
    return images


SHARED_DEFINES = "## Макросы для всех доков"


def shared_defines():
    """The macros of every doc: the `- define` lines of README's SHARED_DEFINES section ({QUICK_EDIT})."""
    defines, inside = {}, False
    for line in README.read_text().splitlines():
        if line.startswith("## "):
            inside = line.strip() == SHARED_DEFINES
        elif inside and (m := re.match(r"^- define (\w+):\s*(.+)$", line)):
            defines[m.group(1)] = m.group(2).strip()
    return defines


KAWAII = "KAWAII7"   # the style every IRL picture is drawn in (README «Макросы для всех доков»)


def world_of(img, images):
    """`world:` of the entry; an `edit`/`closeup` without one is of the world of its source."""
    while not img.get("world") and img["gen"] in ("edit", "closeup") and img["source"] in images:
        img = images[img["source"]]
    return img.get("world")


def needs_kawaii(img, images):
    """An IRL picture that is drawn with KAWAII appended: not a texture (`gen: text`), not `style: own`, not a quick
    edit (keeps everything as it is), and only when the prompt has no KAWAII yet."""
    if world_of(img, images) != "irl" or img["gen"] in ("text", "sdxl") or img.get("style") or img.get("kawaii"):
        return False
    shared = shared_defines()
    # "NOT a western comic": a style line of its own, written out in the prompt (an older copy of KAWAII)
    return not any(s in img["prompt"] for s in (shared[KAWAII], shared["QUICK_EDIT"], "NOT a western comic"))


def prompt_to_send(img, images):
    """The prompt as it goes to the model: the doc's, with KAWAII appended to an IRL picture that lacks it. Only here,
    at drawing time: the spec (spec_of) keeps the doc's prompt, so pictures drawn before this rule do not go stale."""
    prompt = img["prompt"]
    if needs_kawaii(img, images):
        prompt = f"{prompt.rstrip()} {shared_defines()[KAWAII]}"
    return prompt


def inherit_twin_layout(images):
    """A `_pink` twin (pink hair ends after the cabinet) is an edit of its source with the same geometry: the screen,
    the zones to keep free, the head anchors and the censor boxes of the source hold for it. A field the twin's entry
    does not set is taken from the source, so a twin written without `- screen:` still gets its screen
    (05_beforeparty/05_one_shirt/k_alone_send_pink lost the phone screen that way, author 2026-12-04)."""
    for img in images.values():
        base = images.get(img["id"][:-len("_pink")]) if img["id"].endswith("_pink") else None
        if not base or img.get("gen") != "edit" or img.get("source") != base["id"]:
            continue
        if "screen" not in img and "screen" in base:
            img["screen"] = base["screen"]
        for key in ("avoid", "anchors", "censor"):
            if not img[key] and base[key]:
                img[key] = base[key]


def is_file_ref(name):
    """A reference that is a file of the repo (character or location reference), not an image id:
    `docs/characters/kuni/kuni-maid.png`, `docs/locations/mansion/hall.webp`."""
    return Path(name).suffix.lower() in (".png", ".webp", ".jpg", ".jpeg")


def doc_files():
    """docs/art/<folder>.md, one per folder of the story tree (`03_memory/02_locked.md`), README.md aside."""
    return sorted(p for p in DOCS.rglob("*.md") if p != DOCS / "README.md")


@functools.lru_cache(maxsize=None)
def doc_id(md):
    """docs/art/03_memory/02_locked.md -> `03_memory/02_locked`: the folder of its pictures, the prefix of their ids."""
    return md.relative_to(DOCS).with_suffix("").as_posix()


def qualify(name, md):
    """`key` in 03_memory/02_locked.md -> `03_memory/02_locked/key`; a full id names an image of another doc;
    a path with an image extension (`docs/characters/kuni/kuni-maid.png`) is a file relative to the repo root."""
    return name if "/" in name or is_file_ref(name) else f"{doc_id(md)}/{name}"


def parse_gen(cur, val, where):
    if m := re.match(r"^sdxl( cutout)?,\s*(\d+)x(\d+),\s*seed\s+(\d+)$", val):
        cur.update(gen="sdxl", cutout=bool(m.group(1)), width=int(m.group(2)), height=int(m.group(3)),
                   seed=int(m.group(4)))
    elif m := re.match(r"^edit\s+([\w/]+)( cutout)?$", val):
        cur.update(gen="edit", source=m.group(1), cutout=bool(m.group(2)))
    elif m := re.match(r"^closeup\s+([\w/]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)( censored)?$", val):
        # a close-up of a piece of another picture (story/tests/art/ArtDensityTest.cpp): the piece x y w h (fractions of
        # the source) is cut out, scaled up to 1K and redrawn by gemini at full detail, instead of a panel zoomed into
        # the same pixels
        crop = [float(m.group(k)) for k in range(2, 6)]
        if crop[0] < 0 or crop[1] < 0 or crop[2] <= 0 or crop[3] <= 0 or crop[0] + crop[2] > 1.0001 or crop[1] + crop[3] > 1.0001:
            sys.exit(f"{where}: closeup piece {crop} is not inside the picture")
        # `censored`: cut from the black-boxed copy in data/, not the extras/ original (gemini refuses nudity); the prompt
        # says what to draw over the boxes (README «Bikini base, author retouches»)
        cur.update(gen="closeup", source=m.group(1), crop=crop, cutout=False, censored=bool(m.group(6)))
    elif m := re.match(r"^split\s+([\w/]+)\s+([\w/]+)(?:\s+([\d.]+)\s+([\d.]+))?$", val):
        # two pictures of one composition in one frame, ripped apart by hand (tools/art/zigzag_split.py): the engine has
        # no torn panel border; the left half from the first, the right half from the second; `x y` pins the tear to a
        # point (fractions of the picture), e.g. through the face
        cur.update(gen="split", source=m.group(1), source2=m.group(2), cutout=False)
        if m.group(3):
            cur["through"] = [float(m.group(3)), float(m.group(4))]
    elif m := re.match(r"^ref( cutout)?,\s*(\d+)x(\d+)$", val):
        cur.update(gen="ref", cutout=bool(m.group(1)), width=int(m.group(2)), height=int(m.group(3)))
    elif m := re.match(r"^text,\s*(\d+)x(\d+)$", val):
        # gemini from the prompt alone, no picture to follow: the textures of a minigame (docs/art/03_memory/03_race.md), not panels
        cur.update(gen="text", cutout=False, width=int(m.group(1)), height=int(m.group(2)))
    else:
        sys.exit(f"{where}: bad gen {val!r} (want `sdxl[ cutout], WxH, seed N`, `edit <id>[ cutout]` "
                 f"`closeup <id> x y w h`, `split <left id> <right id>[ x y]`, `ref[ cutout], WxH` or `text, WxH`)")


def spec_of(img, images):
    s = {k: img.get(k) for k in ("gen", "cutout", "width", "height", "seed", "source", "prompt")}
    if img.get("crop"):
        s["crop"] = img["crop"]
    if img.get("censored"):
        s["censored"] = True
    if img.get("negative"):   # only when set: images without it keep their spec (not stale)
        s["negative"] = img["negative"]
    if img["gen"] in ("edit", "closeup", "split"):   # an edit is stale when its source changed
        s["source_spec"] = spec_of(images[img["source"]], images)
    if img["gen"] == "split":
        s["source2"] = img["source2"]
        s["source2_spec"] = spec_of(images[img["source2"]], images)
        if img.get("through"):
            s["through"] = img["through"]
    if img.get("refs"):
        # only the ids: a changed reference does not regenerate this image by itself (gemini can't repeat a picture
        # that was picked by hand), `--list` warns about it instead
        s["refs"] = img["refs"]
    return s


# ------------------------------------------------------------------------------------------------------ files

def game_ids(binary):
    out = subprocess.run([str(binary), "--dump-images"], capture_output=True, text=True, check=True).stdout
    # the engine logs to stdout too: the id list is the line that is a JSON array
    line = next(l for l in reversed(out.splitlines()) if l.startswith('["'))
    return set(json.loads(line))


def ids_of(path):
    """`--ids-file`: what `--dump-images` prints, as the redraw window of the running game wrote it to a file. The tool does
    not start the game for the ids then: in a Debug build that is half a second, at every opening of the window."""
    return set(json.loads(Path(path).read_text()))


def path_of(img_id, used):
    if is_file_ref(img_id):
        return ROOT / img_id
    return (GAME_DIR if img_id in used else BASE_DIR) / f"{img_id}.webp"


def original_of(img_id, used):
    """The picture as drawn: the extras/ original of a censored one (tools/art/split_extras.py), else path_of."""
    path = path_of(img_id, used)
    if path.is_relative_to(GAME_DIR) and (extra := EXTRAS_DIR / path.relative_to(GAME_DIR)).exists():
        return extra
    return path


def closeup_size(img, images, used):
    """1K on the long side (README «Максимум 1K»), the aspect of the piece."""
    w, h = image_size(original_of(img["source"], used))
    cw, ch = img["crop"][2] * w, img["crop"][3] * h
    k = 1216 / max(cw, ch)
    return max(8, round(cw * k / 8) * 8), max(8, round(ch * k / 8) * 8)


def spec_file(path):
    """Where the spec an image was made from is kept: art/spec/<id>.json for game images (data/ ships with the game,
    the prompts do not), next to the image for bases in art/base."""
    if path.is_relative_to(GAME_DIR):
        return SPEC_DIR / path.relative_to(GAME_DIR).with_suffix(".json")
    return path.with_suffix(".json")


def read_json(file):
    try:
        return json.loads(file.read_text())
    except (OSError, ValueError):
        return {}


def write_json(file, data):
    file.parent.mkdir(parents=True, exist_ok=True)
    # one line: AUI's AJson misreads a number followed by a newline (0.24\n] -> 2.4e10)
    file.write_text(json.dumps(data, ensure_ascii=False) + "\n")


def read_meta(path):
    return read_json(spec_file(path))


def write_meta(path, meta):
    write_json(spec_file(path), meta)


def status(img, images, used):
    path = path_of(img["id"], used)
    if not path.exists():
        return "missing"
    return "ok" if read_meta(path).get("spec") == spec_of(img, images) else "STALE"


def changed_refs(img, used):
    """References that were remade after this image."""
    path = path_of(img["id"], used)
    if not path.exists():
        return []
    return [r for r in img["refs"] if path_of(r, used).exists() and path_of(r, used).stat().st_mtime > path.stat().st_mtime]


def to_webp(src, dst, cutout, size=None):
    cmd = ["magick", str(src)]
    if size:   # edits come back in the model's own resolution: cover-fit to the source size
        cmd += ["-resize", f"{size[0]}x{size[1]}^", "-gravity", "center", "-extent", f"{size[0]}x{size[1]}"]
    if cutout:
        # white background -> alpha: flood fill from all four corners, soften the edge a bit
        cmd += ["-alpha", "set", "-fuzz", "12%", "-fill", "none"]
        for x, y in (("0", "0"), ("%[fx:w-1]", "0"), ("0", "%[fx:h-1]"), ("%[fx:w-1]", "%[fx:h-1]")):
            cmd += ["-draw", f"color {x},{y} floodfill"]
        cmd += ["-channel", "A", "-morphology", "Erode", "Disk:1", "-blur", "0x0.7", "+channel", "-trim", "+repage",
                "-define", "webp:alpha-quality=100", "-quality", "92"]
    else:
        cmd += ["-quality", "88"]
    subprocess.run(cmd + [str(dst)], check=True)


def image_size(path):
    out = subprocess.run(["magick", "identify", "-format", "%w %h", str(path)], capture_output=True, text=True,
                         check=True).stdout
    w, h = out.split()
    return int(w), int(h)


def aspect_for(w, h):
    # 21:9 and 4:1 too: a 2.4:1 close-up asked as 16:9 came back redrawn in the wrong proportions (04_crisis/01_crisis/irina_hall_close3)
    ratios = {"21:9": 21 / 9, "4:1": 4, "1:4": 0.25, "1:1": 1, "3:2": 1.5, "2:3": 2 / 3, "16:9": 16 / 9, "9:16": 9 / 16, "4:3": 4 / 3, "3:4": 0.75, "4:5": 0.8, "5:4": 1.25}
    return min(ratios, key=lambda k: abs(ratios[k] - w / h))


def generate(img, images, used, dst=None):
    """Draws `img` into its place (data/img or art/base) and records the spec it was made from; a `dst` given (a trial
    of the redraw window, `--try`) gets the picture alone, nothing else changes."""
    trial = dst is not None
    if img.get("frozen"):
        sys.exit(f"{img['id']} is frozen ({img['frozen']}): it is a hand-made file, do not regenerate; "
                 f"edit it by hand or through a new `edit` image")
    dst = dst or path_of(img["id"], used)
    dst.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        if img["gen"] == "sdxl":
            cmd = [sys.executable, "-I", str(SDXL), img["prompt"], "--width", str(img["width"]), "--height",
                   str(img["height"]), "--seed", str(img["seed"]), "--out", tmp]
            if img.get("negative"):
                cmd += ["--negative", SDXL_NEGATIVE + ", " + img["negative"]]
            # one SDXL job at a time: several agents may run this script in parallel on one GPU
            with open("/tmp/kn-sdxl.lock", "w") as lock:
                fcntl.flock(lock, fcntl.LOCK_EX)
                res = subprocess.run(cmd, capture_output=True, text=True, env=LOCAL_ENV)
            m = re.search(r"^(\S+\.png) seed=", res.stdout, re.M)
            if res.returncode != 0 or not m:
                raise RuntimeError(f"sdxl failed for {img['id']}:\n{res.stderr or res.stdout}")
            to_webp(m.group(1), dst, img["cutout"])
        elif img["gen"] == "split":
            halves = []
            for half in (img["source"], img["source2"]):
                if not path_of(half, used).exists():
                    generate(images[half], images, used)
                halves.append(str(original_of(half, used)))
            through = ["--through", *map(str, img["through"])] if img.get("through") else []
            subprocess.run([str(MUSIC_PY), str(ZIGZAG), *halves, str(dst), *through], check=True)
        else:
            # gemini via OpenRouter: the image to edit (if any) goes first, then the references
            inputs = ([img["source"]] if img["gen"] in ("edit", "closeup") else []) + img["refs"]
            pngs = []
            for k, ref in enumerate(inputs):
                src = path_of(ref, used)
                # only a missing input is made; a stale one is used as is: remaking it silently replaces art that
                # is on other pages and cannot be got back (data/img is not in git). Regenerate it by id if needed
                if is_file_ref(ref):
                    pass   # a reference file from docs/characters or docs/locations, used as is
                elif not src.exists():
                    generate(images[ref], images, used)
                elif status(images[ref], images, used) != "ok":
                    print(f"    warning: {ref} is stale, used as is (regenerate it by id if it must change)",
                          file=sys.stderr, flush=True)
                png = Path(tmp) / f"in{k}.png"
                if k == 0 and img["gen"] == "closeup":
                    # the piece, scaled up to the size of the close-up: gemini redraws it sharp
                    x, y, cw, ch = img["crop"]
                    piece = path_of(ref, used) if img.get("censored") else original_of(ref, used)
                    sw, sh = image_size(piece)
                    cw_, ch_ = closeup_size(img, images, used)
                    subprocess.run(["magick", str(piece), "-background", "white", "-flatten", "-crop",
                                    f"{round(cw * sw)}x{round(ch * sh)}+{round(x * sw)}+{round(y * sh)}", "+repage",
                                    "-filter", "Lanczos", "-resize", f"{cw_}x{ch_}!", str(png)], check=True)
                    pngs.append(png)
                    continue
                subprocess.run(["magick", str(original_of(ref, used)), "-background", "white", "-flatten", str(png)], check=True)
                pngs.append(png)
            w, h = image_size(pngs[0]) if img["gen"] in ("edit", "closeup") else (img["width"], img["height"])
            out = Path(tmp) / "out.png"
            prompt = prompt_to_send(img, images)
            if img["gen"] == "closeup":
                prompt = CLOSEUP + (CLOSEUP_REFS if img["refs"] else "") + " In this piece: " + prompt
            cmd = [sys.executable, "-I", str(OPENROUTER), prompt, "--aspect", aspect_for(w, h), "--size", "1K",
                   "--out", str(out)]
            for png in pngs:
                cmd += ["--image", str(png)]
            res = subprocess.run(cmd, capture_output=True, text=True)
            if res.returncode != 0 or not out.exists():
                raise RuntimeError(f"openrouter failed for {img['id']}:\n{res.stderr or res.stdout}")
            to_webp(out, dst, img["cutout"], size=(w, h))
    if not trial:
        write_meta(dst, {"spec": spec_of(img, images)})
    print(f"    -> {dst.relative_to(ROOT)}", flush=True)


def layout_of(img):
    """Only what the engine reads: data/img/<id>.json ships with the game."""
    layout = {"avoid": img["avoid"], "anchors": img["anchors"]}
    if img["censor"]:
        layout["censor"] = img["censor"]
    if "screen" in img:
        layout["screen"] = img["screen"]
    return layout


def write_layout(img, used):
    """Layout hints for the engine, refreshed without regenerating the image."""
    path = path_of(img["id"], used)
    if img["id"] not in used or not path.exists():
        return
    write_json(path.with_suffix(".json"), layout_of(img))


# ------------------------------------------------------------------------------------------------------ review / lint

STORY = ROOT / "story" / "src"
README = DOCS / "README.md"
# Words in the panel text that are a claim about the picture: a state of the face or body, a held or named prop,
# clothes. A stem found in a line over an image must be covered by that image's `- shows:` (someone looked and
# checked). Stems, so «рот»/«ртом», «вилка»/«вилкой» match. Add a stem whenever the author catches a new kind of miss.
CLAIMS = {   # label: regex over the lowercased line (and over `- shows:` items, to tell what is covered)
    "рот": r"\bрот|\bрт[аеоу]|\bгуб", "глаза": r"\bглаз", "улыбка": r"улыб", "слёзы": r"сл[её]з|плач",
    "румянец": r"красне|румян", "поза": r"\bсидя\b|\bстоя\b|\bл[её]жа\b|\bсид[ия]т|\bлеж[ия]т",
    "сон": r"\bспит|\bспя|засыпа|уснул", "вилка/ложка/нож": r"\bвилк|\bложк|\bнож",
    "посуда": r"кружк|чашк|тарел|контейнер", "пакет": r"\bпакет", "ноутбук": r"ноутбук", "телефон": r"телефон",
    "плед": r"\bплед|одеял", "одежда": r"рукав|рубашк|форм[аеуы]\b|фартук|полотенц", "колокольчик": r"колокольч",
    "босиком": r"босик", "мокрый": r"\bмокр", "бумажка/карандаш": r"бумажк|карандаш",
    "часы": r"\bчас(ы|ах|ов)\b|маятник|циферблат", "кот": r"\bкот(\b|а\b|у\b|ом\b)",
    "время суток": r"\bутр|\bноч|\bвечер|рассвет|закат", "свет": r"свеч|камин|фонар",
}
TEXT_RE = re.compile(r'co_await\s+\w+(?:\.\w+)?\(\s*"((?:[^"\\]|\\.)*)"|\.text\s*=\s*"((?:[^"\\]|\\.)*)"')


def story_lines():
    """{image id: [(where, text, ids of the other images on that page)]} by a static read of story/src: a line belongs
    to the last `panel(... .bg = img::doc::name ...)` above it, `page()` starts a new page. Heuristic (branches and
    helper scenes are not followed), good enough to put the text next to the picture."""
    out = {}
    folders = image_folders()
    for cpp in sorted(STORY.rglob("*.cpp")):
        if "debug" in cpp.parts:
            continue   # engine test scenes, not story
        bgs, page = [], []
        lines = cpp.read_text().splitlines()
        for n, line in enumerate(lines, 1):
            if re.search(r"\bpage\((\)|Transition::)", line) or re.match(r"^(Scene|KN_SANDBOX)", line):
                bgs, page = [], []
            if "panel(" in line:
                ids = [f"{folders.get(a, a)}/{b}" for a, b in re.findall(r"img::(\w+)::(\w+)", " ".join(lines[n - 1:n + 1]))]
                if ids:
                    bgs = ids
                    page += [i for i in ids if i not in page]
            for m in TEXT_RE.finditer(line):
                text = m.group(1) or m.group(2)
                for bg in bgs:
                    out.setdefault(bg, []).append((f"{cpp.relative_to(ROOT)}:{n}", text, page))
    return out


def image_folders():
    """{namespace slug: folder}: `KN_IMAGE_DIR("03_memory/02_locked")` in story/src/story/**/Images.h of
    `namespace story::img::locked`."""
    out = {}
    for h in STORY.rglob("Images.h"):
        t = h.read_text()
        if (ns := re.search(r"namespace story::img::(\w+)", t)) and (d := re.search(r'KN_IMAGE_DIR\("([^"]+)"\)', t)):
            out[ns.group(1)] = d.group(1)
    return out


def bans():
    """`- ban: <phrase> → <why / what to write instead>` lines of docs/art/README.md."""
    return [(m.group(1).strip().lower(), m.group(2).strip()) for m in
            re.finditer(r"^- ban: (.+?)\s+→\s+(.+)$", README.read_text(), re.M)]


def drawn(img_id):
    """A file of the picture exists (game, base or the extras/ original); no binary needed to tell game from base."""
    return any((d / f"{img_id}.webp").exists() for d in (GAME_DIR, BASE_DIR, EXTRAS_DIR))


def claims_of(text):
    return [label for label, rx in CLAIMS.items() if re.search(rx, text.lower())]


def lint(images, only=()):
    """`only`: ids or doc prefixes (`ch1`, `01_meeting/02_interlude1/trash`) to limit the report to."""
    pick = lambda i: not only or any(i == o or i.startswith(o.rstrip("/") + "/") for o in only)
    problems = 0
    for img in images.values():
        if not pick(img["id"]):
            continue
        for phrase, why in bans():
            if phrase in img["prompt"].lower():
                print(f"ban   {img['id']} ({img['doc']}): prompt has «{phrase}» — {why}")
                problems += 1
    for img in images.values():
        # an image drawn as an object of attention (focus lines) must say why the reader needs it
        if pick(img["id"]) and re.search(r"focus lines|speed lines", img["prompt"].lower()) and not img.get("purpose"):
            print(f"purpose {img['id']} ({img['doc']}): focus-line panel needs `- purpose:` (what it shows and why)")
            problems += 1
    for img in images.values():
        # every run rewrites data/img/<id>.json from docs: a hand edit of the json is lost on the next one (01_meeting/02_interlude1/diary_line:
        # the line moved off the notebook onto the desk). Tune `- screen:`/`- avoid:` in docs/art instead
        file = GAME_DIR / f"{img['id']}.json"
        if pick(img["id"]) and file.exists() and read_json(file) != layout_of(img):
            print(f"layout {img['id']}: {file.relative_to(ROOT)} differs from {img['doc']} — the next run overwrites it, "
                  f"move the change into the docs")
            problems += 1
    for img in images.values():
        # new art only (no file yet): what is drawn already was approved as it is and keeps its spec
        if not pick(img["id"]) or drawn(img["id"]) or img.get("frozen") or img["gen"] in ("text", "sdxl"):
            continue
        if not world_of(img, images):
            print(f"world {img['id']} ({img['doc']}): a new picture needs `- world: house|irl`")
            problems += 1
        elif needs_kawaii(img, images):
            print(f"kawaii {img['id']} ({img['doc']}): IRL prompt without {{{KAWAII}}} — it is appended when drawn; "
                  f"write it into the prompt (or `- style: own` for a picture in a style of its own)")
            problems += 1
    lines = story_lines()
    for img_id in sorted(lines):
        if img_id not in images or not pick(img_id):
            continue
        shows = images[img_id].get("shows", [])
        for where, text, _ in lines[img_id]:
            missing = [c for c in claims_of(text) if not any(re.search(CLAIMS[c], x) for x in shows)]
            if missing:
                print(f"shows {img_id}: {where} «{text}» names {', '.join(missing)} — look at the picture, "
                      f"then add it to `- shows:` of {images[img_id]['doc']}")
                problems += 1
    print(f"{problems} to check")


REVIEW = """Self-review (docs/art/README.md «Самопроверка»). Open the picture with Read and answer each point in writing:
 1. Each line above, literally: every action, state and prop it names is in the picture AND inside the panel crop
    (mouth open/closed, eyes, tears, blush, sitting/lying, what is held, what lies where).
 2. Props fit the situation: delivery food = disposable plastic fork, takeaway box, paper bag; a manor = old things;
    the same prop looks the same as on the earlier panels that show it.
 3. Wardrobe = character canon (docs/characters/<id>/README.md): sleeve length, cuffs, buttons, accessories, which wrist.
 4. Neighbours on the page (listed above): the same moment has the same light and time of day; two panels side by
    side are two different shots (distance, angle, subject), not one picture twice.
 5. Anatomy (5 fingers), object geometry, no stray text, no second copy of a unique object.
Any «no» = fix via `gen: edit` (OpenRouter) and review again."""


def review(img_id, images):
    img = images[img_id]
    print(f"{img_id}  ({img['doc']}, data/img/{img_id}.webp)\nprompt: {img['prompt']}\n")
    print("shows: " + (", ".join(img.get("shows", [])) or "(none)"))
    seen = set()
    for where, text, page in story_lines().get(img_id, []):
        print(f"  {where}: «{text}»")
        seen.update(p for p in page if p != img_id)
    print("other images on the same page: " + (", ".join(sorted(seen)) or "(none)") + "\n")
    print(REVIEW)


# ------------------------------------------------------------------------------------------------------ main

# ------------------------------------------------------------------------------------------------------ redraw window
# `--edit` of the game (engine/src/kn/ui/RedrawDialog.cpp): Shift+click on a panel shows its entry (`--entry`),
# draws a trial with the prompt and refs typed there (`--try`, into art/try/, nothing else touched), and on «Заменить»
# writes them into the doc and puts the trial in place of the picture (`--accept`).

TRY_DIR = ROOT / "art" / "try"


def try_path(img_id):
    return TRY_DIR / f"{img_id}.webp"


def entry_json(img, images, used):
    raw = img["raw"]
    refs = {"edit": [img.get("source")], "closeup": [img.get("source")], "split": [img.get("source"), img.get("source2")]}.get(img["gen"], []) + img["refs"]
    return {
        "id": img["id"],
        "doc": img["doc"],
        "gen": raw.get("gen", ""),
        "prompt": raw.get("prompt", ""),
        "refs": raw.get("refs", ""),
        "expanded": prompt_to_send(img, images),
        "frozen": img.get("frozen", ""),
        "path": str(path_of(img["id"], used)),
        # `entry`: an image of docs/art, its redraw window opens (Ctrl+click on it); false is a file reference
        "inputs": [{"name": r, "path": str(original_of(r, used)), "entry": r in images} for r in refs],
    }


def set_fields(img, fields):
    """Writes `fields` ({key: raw value}, EDITABLE keys) into the entry of `img` in its doc; a key it lacks goes before
    its prompt. Single-line values: a doc field is one line."""
    md = img["md"]
    lines = md.read_text().split("\n")
    start = int(img["doc"].rsplit(":", 1)[1]) - 1
    end = next((k for k in range(start + 1, len(lines)) if lines[k].startswith("#")), len(lines))
    for key, val in fields.items():
        val = " ".join(val.split())
        at = next((k for k in range(start + 1, end) if re.match(rf"^- {key}:", lines[k])), None)
        if at is not None and val:
            lines[at] = f"- {key}: {val}"
            continue
        if at is not None:   # emptied: the key goes away
            del lines[at]
            end -= 1
            continue
        if not val:
            continue
        before = next(k for k in range(start + 1, end) if lines[k].startswith("- prompt:"))
        lines.insert(before, f"- {key}: {val}")
        end += 1
    md.write_text("\n".join(lines))


def overrides_of(a):
    fields = {k: getattr(a, k) for k in EDITABLE if getattr(a, k) is not None}
    return {a.ids[0]: {k: " ".join(v.split()) for k, v in fields.items()}} if fields else {}


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("ids", nargs="*", help="only these image ids")
    p.add_argument("--binary", default=str(ROOT / "build" / "bin" / "i_love_kuni"))
    p.add_argument("--ids-file", help="a file with the ids of every KN_IMAGE as JSON (what --binary --dump-images prints): the game is not started for them")
    p.add_argument("--list", action="store_true")
    p.add_argument("--adopt", action="store_true", help="mark existing files of `ids` as up to date")
    p.add_argument("--review", metavar="ID", help="print the self-review sheet of one image")
    p.add_argument("--lint", action="store_true", help="check story text against `- shows:` and README bans")
    p.add_argument("--entry", action="store_true", help="print the entry of one id as JSON (the redraw window)")
    p.add_argument("--try", dest="trial", action="store_true",
                   help="draw one id into art/try/<id>.webp, with --gen/--refs/--prompt instead of its doc's")
    p.add_argument("--accept", action="store_true",
                   help="write --gen/--refs/--prompt into the doc of one id and put art/try/<id>.webp in its place")
    p.add_argument("--quick", action="store_true",
                   help="with --try/--accept and --prompt: a quick edit of one picture, everything else kept")
    for key in EDITABLE:
        p.add_argument(f"--{key}", help=f"the entry's `- {key}:` (with --try / --accept)")
    a = p.parse_args()

    if a.entry or a.trial or a.accept:
        if len(a.ids) != 1:
            sys.exit("--entry, --try and --accept take one id")
        return quick(a) if a.quick and not a.entry else redraw(a)
    images = parse_docs()
    if a.review:
        if a.review not in images:
            sys.exit(f"unknown image id: {a.review}")
        return review(a.review, images)
    if a.lint:
        return lint(images, a.ids)
    used = game_ids(Path(a.binary))
    undocumented = sorted(i for i in used - images.keys() if not i.startswith("03_memory/04_edge/kuni_twin_"))   # made by tools/art/twin.py
    if undocumented:
        sys.exit("KN_IMAGE without a description in docs/art: " + ", ".join(undocumented))
    sources = {i["source"] for i in images.values() if i["gen"] in ("edit", "closeup", "split")}
    sources |= {i["source2"] for i in images.values() if i["gen"] == "split"}
    sources |= {r for i in images.values() for r in i["refs"]}
    for orphan in sorted(images.keys() - used - sources):
        print(f"warning: {orphan} is neither used by the game nor a source of an edit", file=sys.stderr)
    for unknown in set(a.ids) - images.keys():
        sys.exit(f"unknown image id: {unknown}")

    if a.list:
        for img_id in sorted(images):
            where = "game" if img_id in used else "base"
            refs = changed_refs(images[img_id], used)
            note = f"   (remade after it: {', '.join(refs)}; regenerate by id if it must match)" if refs else ""
            print(f"{status(images[img_id], images, used):7} {where} {img_id}{note}")
        return
    if a.adopt:
        for img_id in a.ids:
            path = path_of(img_id, used)
            if not path.exists():
                sys.exit(f"{path.relative_to(ROOT)} does not exist")
            write_meta(path, {**read_meta(path), "spec": spec_of(images[img_id], images)})
            print(f"adopted {path.relative_to(ROOT)}")
    else:
        todo = a.ids or [i for i in sorted(images) if status(images[i], images, used) != "ok" and not images[i].get("frozen")]
        for i in sorted(images):
            if not a.ids and images[i].get("frozen") and status(images[i], images, used) != "ok":
                print(f"warning: {i} is frozen but not up to date (`--adopt {i}` after checking the file)", file=sys.stderr)
        for n, img_id in enumerate(todo, 1):
            if not a.ids and status(images[img_id], images, used) == "ok":
                continue   # already made as the source of an earlier edit
            print(f"[{n}/{len(todo)}] {img_id} ({images[img_id]['gen']}) ...", flush=True)
            generate(images[img_id], images, used)
        if not todo:
            print("all images are up to date")
    for img in images.values():
        write_layout(img, used)


def redraw(a):
    img_id = a.ids[0]
    overrides = overrides_of(a)
    images = parse_docs(overrides)
    if img_id not in images:
        sys.exit(f"unknown image id: {img_id}")
    img = images[img_id]
    used = ids_of(a.ids_file) if a.ids_file else game_ids(Path(a.binary))
    if a.entry:
        print(json.dumps(entry_json(img, images, used), ensure_ascii=False))
        return
    if a.trial:
        try_path(img_id).unlink(missing_ok=True)
        generate(img, images, used, dst=try_path(img_id))
        return
    trial = try_path(img_id)
    if not trial.exists():
        sys.exit(f"{trial.relative_to(ROOT)} does not exist: --try first")
    set_fields(img, overrides.get(img_id, {}))
    images = parse_docs()   # the doc as written: what the spec of the picture is
    dst = path_of(img_id, used)
    dst.parent.mkdir(parents=True, exist_ok=True)
    trial.replace(dst)
    write_meta(dst, {**read_meta(dst), "spec": spec_of(images[img_id], images)})
    write_layout(images[img_id], used)
    print(f"accepted {dst.relative_to(ROOT)}")


# ------------------------------------------------------------------------------------------------------ quick edit
# «Быстрая правка» of the redraw window: the picture as it is, changed only where asked (the colour of the socks). The
# trial is an edit of the current file; accepted, the current picture becomes the base `<id>_eN` (art/base) and the
# entry of `<id>` turns into `gen: edit <id>_eN` with the prompt `{QUICK_EDIT} <what>`: every later run makes it the same
# way, and the pictures drawn from `<id>` (its pink twin) see it as changed.

QUICK_KEEP = ("gen", "refs", "prompt", "frozen")   # the keys of the entry the quick edit does not carry over


def quick_try_path(img_id):
    """Apart from the trial of a full redraw: the two tabs of the window keep their own trials."""
    return TRY_DIR / f"{img_id}.quick.webp"


def quick_prompt(text):
    return f"{{QUICK_EDIT}} {' '.join(text.split())}"


def quick_image(img, text):
    """The quick edit of `img` as an image spec: an edit of its own file."""
    prompt = re.sub(r"\{(\w+)\}", lambda m: shared_defines().get(m.group(1), m.group(0)), quick_prompt(text))
    return {"id": img["id"], "gen": "edit", "source": img["id"], "cutout": img.get("cutout", False), "refs": [],
            "prompt": prompt}


def free_base_id(img_id, images):
    n = 1
    while f"{img_id}_e{n}" in images:
        n += 1
    return f"{img_id}_e{n}"


def rebase_entry(img, base_id, text):
    """In the doc: the entry of `img` is renamed to `base_id`, and a new entry of `img` follows it: the same keys but
    gen/refs/prompt, drawn as an edit of the base."""
    md = img["md"]
    lines = md.read_text().split("\n")
    start = int(img["doc"].rsplit(":", 1)[1]) - 1
    end = next((k for k in range(start + 1, len(lines)) if lines[k].startswith("#")), len(lines))
    while end > start + 1 and not lines[end - 1].strip():
        end -= 1
    # the short names: ids are <act>/<chapter>/<name> now, the first slash left «07_gym/rack_bar» in the heading
    short, base_short = img["id"].rsplit("/", 1)[1], base_id.rsplit("/", 1)[1]
    entry = lines[start + 1:end]
    lines[start] = f"### {base_short}"
    carried = [l for l in entry if not any(l.startswith(f"- {k}:") for k in QUICK_KEEP)]
    note = f"Быстрая правка ({datetime.date.today().isoformat()}): {' '.join(text.split())}"
    new = ["", f"### {short}", note, *[l for l in carried if l.startswith("- ")],
           f"- gen: edit {base_short}{' cutout' if img.get('cutout') else ''}", f"- prompt: {quick_prompt(text)}"]
    lines[end:end] = new
    md.write_text("\n".join(lines))


def quick(a):
    img_id = a.ids[0]
    images = parse_docs()
    if img_id not in images:
        sys.exit(f"unknown image id: {img_id}")
    img = images[img_id]
    used = game_ids(Path(a.binary))
    if img_id not in used:
        sys.exit(f"{img_id} is not a picture of the game: a quick edit changes what the game shows")
    path = path_of(img_id, used)
    if not path.exists():
        sys.exit(f"{path.relative_to(ROOT)} does not exist: draw it first")
    if original_of(img_id, used) != path:
        sys.exit(f"{img_id} is censored (its original is in extras/): gemini refuses it, retouch it by hand")
    if not (a.prompt or "").strip():
        sys.exit("--quick needs --prompt: what to change")
    trial = quick_try_path(img_id)
    if a.trial:
        trial.unlink(missing_ok=True)
        generate(quick_image(img, a.prompt), images, used, dst=trial)
        return
    if not trial.exists():
        sys.exit(f"{trial.relative_to(ROOT)} does not exist: --quick --try first")
    base_id = free_base_id(img_id, images)
    base = BASE_DIR / f"{base_id}.webp"
    base.parent.mkdir(parents=True, exist_ok=True)
    # the picture as it was and its spec become the base's: its entry is the same, so it is up to date as it is
    path.replace(base)
    if (spec := spec_file(path)).exists():
        spec.replace(spec_file(base))
    rebase_entry(img, base_id, a.prompt)
    images = parse_docs()
    trial.replace(path)
    write_meta(path, {"spec": spec_of(images[img_id], images)})
    write_layout(images[img_id], used)
    print(f"accepted {path.relative_to(ROOT)} (the picture before it: {base.relative_to(ROOT)})")


if __name__ == "__main__":
    main()
# Kuni was here 😸
