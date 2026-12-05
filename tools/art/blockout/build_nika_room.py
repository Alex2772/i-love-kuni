"""Builds Nika's flat (ch7: her room, the hall, the kitchen) into art/blockout/nika_room.blend, once. From then on the .blend is the truth: move things
and cameras in Blender by hand and save; this script would overwrite that.

    flatpak run --filesystem=$PWD org.blender.Blender -b --python $PWD/tools/art/blockout/build_nika_room.py

The layout is the author's (his boxes of 2026-12-05) over the room's panels (data/img/05_beforeparty/05_one_shirt/nika_room_enter, _chair,
_flop, _guest_night, _guest_morning, e_nika_room_pull): the window in a white frame with a sill and a radiator under it
on the back wall, the light desk with the black arched lamp left of it, the chair with the green hoodie at the desk, a
grey curtain; the bed on a dark wooden frame along the right wall, headboard to the window wall, a picture over it; the
door in the right wall in front of the bed; the grey sofa in the near right corner; the wardrobe at the front wall.
The hall and the kitchen behind her door: see «the rest of the flat» below.
Props of one scene (laptop, mugs, kettle, socks, the plaid) are not here: they belong to the shot.

Units: metres. x to the right (left wall x=0), y away from the viewer (the back wall at y=DEPTH, the front one at
FRONT), z up. Every object
has a custom property `what`: the words for gemini (tools/art/blockout/render.py makes the legend of a shot from them).
"""
import math
from pathlib import Path

import bpy
from mathutils import Vector

ROOT = Path(__file__).resolve().parents[3]
TEXTURES = ROOT / "art/blockout/textures"
OUT = ROOT / "art/blockout/nika_room.blend"

WIDTH, DEPTH, HEIGHT = 3.4, 4.0, 2.7
D = DEPTH
FRONT = -0.68   # the front wall: the room is 4.68 m deep (the author's layout)

bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene


# ---- materials -------------------------------------------------------------------------------------------------------

def material(name, colour=(0.5, 0.5, 0.5), texture=None, tiles=1.0, emission=0.0, roughness=0.8):
    """`texture` is a file of art/blockout/textures, laid in world space (box projection), `tiles` per metre."""
    mat = bpy.data.materials.get(name)
    if mat:
        return mat
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    mat.diffuse_color = (*colour, 1)   # the colour of the solid viewport
    nodes, links = mat.node_tree.nodes, mat.node_tree.links
    bsdf = nodes["Principled BSDF"]
    bsdf.inputs["Roughness"].default_value = roughness
    bsdf.inputs["Base Color"].default_value = (*colour, 1)
    if texture:
        geometry = nodes.new("ShaderNodeNewGeometry")
        mapping = nodes.new("ShaderNodeMapping")
        mapping.inputs["Scale"].default_value = (tiles, tiles, tiles)
        image = nodes.new("ShaderNodeTexImage")
        image.image = bpy.data.images.load(str(TEXTURES / f"{texture}.webp"), check_existing=True)
        image.projection = "BOX"
        image.projection_blend = 0.2
        links.new(geometry.outputs["Position"], mapping.inputs["Vector"])
        links.new(mapping.outputs["Vector"], image.inputs["Vector"])
        links.new(image.outputs["Color"], bsdf.inputs["Base Color"])
    if emission:
        bsdf.inputs["Emission Color"].default_value = (*colour, 1)
        bsdf.inputs["Emission Strength"].default_value = emission
    return mat


WALL = material("wall", (0.36, 0.42, 0.5), "wall", 0.6)
FLOOR = material("floor", (0.45, 0.47, 0.5), "floor", 0.5)
CEILING = material("ceiling", (0.55, 0.58, 0.62))
WHITE = material("white_paint", (0.85, 0.86, 0.88), roughness=0.4)
WOOD_LIGHT = material("wood_light", (0.8, 0.68, 0.5), "wood_light", 1.2)
WOOD_DARK = material("wood_dark", (0.3, 0.2, 0.13), "wood_dark", 1.2)
FABRIC = material("fabric_grey", (0.42, 0.43, 0.46), "fabric", 1.5)
SOFA = material("sofa_grey", (0.55, 0.56, 0.58), "fabric", 1.5)
PILLOW = material("pillow", (0.75, 0.76, 0.8), roughness=0.9)
HOODIE = material("hoodie", (0.16, 0.3, 0.18), "hoodie", 2.0)
CURTAIN = material("curtain", (0.55, 0.56, 0.58), roughness=0.95)
METAL_BLACK = material("metal_black", (0.05, 0.05, 0.06), roughness=0.4)
METAL = material("metal", (0.7, 0.7, 0.72), roughness=0.3)
GLASS = material("night_glass", (0.05, 0.08, 0.2), emission=0.3)
BULB = material("bulb", (1.0, 0.8, 0.5), emission=8.0)
LINO = material("linoleum", (0.5, 0.45, 0.36), roughness=0.6)
HALL_WALL = material("hall_wall", (0.58, 0.56, 0.48))
KITCHEN_WALL = material("kitchen_wall", (0.5, 0.54, 0.58))
TILE = material("tile", (0.78, 0.82, 0.84), roughness=0.3)
WOOD_OLD = material("wood_old", (0.55, 0.42, 0.3), "wood_dark", 1.2)
METAL_DOOR = material("metal_door", (0.2, 0.21, 0.22), roughness=0.5)
APPLIANCE = material("appliance_white", (0.88, 0.89, 0.9), roughness=0.3)
COUNTER = material("counter", (0.62, 0.6, 0.56), roughness=0.5)
CABINET = material("cabinet", (0.42, 0.4, 0.38), roughness=0.6)
MIRROR = material("mirror", (0.6, 0.65, 0.7), roughness=0.05)
COAT = material("coat", (0.25, 0.22, 0.2), roughness=0.95)


# ---- parts -----------------------------------------------------------------------------------------------------------

def box(name, lo, hi, mat, what, parent=None):
    lo, hi = Vector(lo), Vector(hi)
    bpy.ops.mesh.primitive_cube_add(size=1, location=(lo + hi) / 2)
    obj = bpy.context.object
    obj.name = name
    obj.scale = hi - lo
    bpy.ops.object.transform_apply(scale=True)
    obj.data.materials.append(mat)
    obj["what"] = what
    if parent:
        keep = obj.matrix_world.copy()
        obj.parent = parent
        obj.matrix_world = keep
    return obj


def cylinder(name, centre, radius, depth, mat, what, rotation=(0, 0, 0)):
    bpy.ops.mesh.primitive_cylinder_add(radius=radius, depth=depth, location=centre, rotation=rotation, vertices=24)
    obj = bpy.context.object
    obj.name = name
    obj.data.materials.append(mat)
    obj["what"] = what
    return obj


def bevel_all(width=0.01):
    """Soft edges: furniture reads as furniture, not as crates."""
    for obj in scene.objects:
        if obj.type != "MESH" or obj.name.startswith(("wall_", "floor", "ceiling", "glass")):
            continue
        mod = obj.modifiers.new("bevel", "BEVEL")
        mod.width = min(width, min(obj.dimensions) / 3)
        mod.segments = 2


def legs(name, x0, x1, y0, y1, height, size, mat, what):
    for i, (x, y) in enumerate(((x0, y0), (x1 - size, y0), (x0, y1 - size), (x1 - size, y1 - size))):
        box(f"{name}_leg{i}", (x, y, 0), (x + size, y + size, height), mat, what)


# ---- the shell -------------------------------------------------------------------------------------------------------

T = 0.1   # the walls are thick, so no light leaks past their edges
WIN = (0.6, 1.9, 0.9, 2.2)          # the window: x0, x1, z0, z1
DOOR = (1.18, 1.88, 2.05)           # the doorway in the RIGHT wall: y0, y1, top

box("floor", (-T, FRONT - T, -T), (WIDTH + T, D + T, 0), FLOOR, "the floor: grey laminate")
box("ceiling", (-T, FRONT - T, HEIGHT), (WIDTH + T, D + T, HEIGHT + T), CEILING, "the ceiling")
box("wall_left", (-T, FRONT, 0), (0, D, HEIGHT), WALL, "the wall, dusty blue-grey paint")
box("wall_front", (0, FRONT - T, 0), (WIDTH, FRONT, HEIGHT), WALL, "the wall, dusty blue-grey paint")
# the back wall around the window
box("wall_back_left", (0, D, 0), (WIN[0], D + T, HEIGHT), WALL, "the wall, dusty blue-grey paint")
box("wall_back_under", (WIN[0], D, 0), (WIN[1], D + T, WIN[2]), WALL, "the wall, dusty blue-grey paint")
box("wall_back_over", (WIN[0], D, WIN[3]), (WIN[1], D + T, HEIGHT), WALL, "the wall, dusty blue-grey paint")
box("wall_back_right", (WIN[1], D, 0), (WIDTH, D + T, HEIGHT), WALL, "the wall, dusty blue-grey paint")
# the right wall around the doorway
box("wall_right_front", (WIDTH, FRONT, 0), (WIDTH + T, DOOR[0], HEIGHT), WALL, "the wall, dusty blue-grey paint")
box("wall_right_over", (WIDTH, DOOR[0], DOOR[2]), (WIDTH + T, DOOR[1], HEIGHT), WALL, "the wall, dusty blue-grey paint")
box("wall_right_back", (WIDTH, DOOR[1], 0), (WIDTH + T, D, HEIGHT), WALL, "the wall, dusty blue-grey paint")
for name, lo, hi in (("left", (0, FRONT, 0), (0.015, D, 0.08)), ("back", (0, D - 0.015, 0), (WIDTH, D, 0.08)),
                     ("front", (0, FRONT, 0), (WIDTH, FRONT + 0.015, 0.08)),
                     ("right_front", (WIDTH - 0.015, FRONT, 0), (WIDTH, DOOR[0] - 0.06, 0.08)),
                     ("right_back", (WIDTH - 0.015, DOOR[1] + 0.06, 0), (WIDTH, D, 0.08))):
    box(f"skirting_{name}", lo, hi, WHITE, "the white skirting board")

# ---- the window, the radiator, the curtain ---------------------------------------------------------------------------

x0, x1, z0, z1 = WIN
f = 0.06
box("glass", (x0, D + 0.05, z0), (x1, D + 0.06, z1), GLASS, "the window glass: the night sky outside")
box("window_frame_bottom", (x0, D, z0), (x1, D + 0.05, z0 + f), WHITE, "the white window frame")
box("window_frame_top", (x0, D, z1 - f), (x1, D + 0.05, z1), WHITE, "the white window frame")
box("window_frame_left", (x0, D, z0), (x0 + f, D + 0.05, z1), WHITE, "the white window frame")
box("window_frame_right", (x1 - f, D, z0), (x1, D + 0.05, z1), WHITE, "the white window frame")
mid = (x0 + x1) / 2
box("window_mullion", (mid - 0.035, D - 0.01, z0), (mid + 0.035, D + 0.05, z1), WHITE, "the white window frame, two sashes")
box("window_handle_l", (mid - 0.08, D - 0.03, 1.5), (mid - 0.06, D - 0.01, 1.62), WHITE, "the window handle")
box("window_sill", (x0 - 0.08, D - 0.2, z0 - 0.04), (x1 + 0.08, D, z0), WHITE, "the white window sill")
box("radiator_pipe", (x0 + 0.15, D - 0.1, 0.12), (x1 - 0.15, D - 0.07, 0.15), WHITE, "the radiator under the window")
n = 14
for i in range(n):
    x = x0 + 0.2 + i * (x1 - x0 - 0.4) / (n - 1)
    box(f"radiator_rib{i}", (x - 0.025, D - 0.13, 0.15), (x + 0.025, D - 0.04, 0.72), WHITE, "the radiator under the window")
box("curtain_rod", (x0 - 0.15, D - 0.12, 2.35), (2.3, D - 0.1, 2.37), METAL, "the curtain rod")
for i in range(6):   # folds
    x = 1.95 + i * 0.06
    box(f"curtain_fold{i}", (x, D - 0.14 + (i % 2) * 0.04, 0.35), (x + 0.07, D - 0.08 + (i % 2) * 0.04, 2.35), CURTAIN,
        "the grey curtain, pulled aside to the right of the window")

# ---- the desk, the lamp, the chair, the hoodie -----------------------------------------------------------------------

box("desk_top", (0.05, D - 0.6, 0.72), (1.25, D - 0.02, 0.75), WOOD_LIGHT, "the light wooden desk")
legs("desk", 0.07, 1.23, D - 0.58, D - 0.04, 0.72, 0.04, WOOD_LIGHT, "the light wooden desk")
box("desk_rail", (0.07, D - 0.08, 0.6), (1.23, D - 0.04, 0.72), WOOD_LIGHT, "the light wooden desk")

base = Vector((0.225, D - 0.275, 0.75))
cylinder("lamp_base", base + Vector((0, 0, 0.012)), 0.07, 0.025, METAL_BLACK, "the black desk lamp with an arched arm, lit")
elbow = base + Vector((0.05, -0.05, 0.38))
head = elbow + Vector((0.2, -0.12, -0.02))
for name, a, b in (("lamp_arm_low", base, elbow), ("lamp_arm_high", elbow, head)):
    v = b - a
    bpy.ops.mesh.primitive_cylinder_add(radius=0.012, depth=v.length, location=(a + b) / 2, vertices=12)
    arm = bpy.context.object
    arm.name = name
    arm.rotation_euler = v.to_track_quat("Z", "Y").to_euler()
    arm.data.materials.append(METAL_BLACK)
    arm["what"] = "the black desk lamp with an arched arm, lit"
bpy.ops.mesh.primitive_cone_add(radius1=0.08, radius2=0.03, depth=0.13, location=head - Vector((0, 0, 0.04)), vertices=24)
shade = bpy.context.object
shade.name = "lamp_shade"
shade.rotation_euler = (math.radians(20), math.radians(-25), 0)
shade.data.materials.append(METAL_BLACK)
shade["what"] = "the black desk lamp with an arched arm, lit"
bpy.ops.mesh.primitive_uv_sphere_add(radius=0.03, location=head - Vector((0, 0, 0.09)))
bulb = bpy.context.object
bulb.name = "lamp_bulb"
bulb.data.materials.append(BULB)
bulb["what"] = "the lamp's bulb"
bpy.ops.object.light_add(type="POINT", location=head - Vector((0, 0, 0.12)))
lamp_light = bpy.context.object
lamp_light.name = "lamp_light"
lamp_light.data.energy = 25
lamp_light.data.color = (1.0, 0.78, 0.5)
lamp_light.data.shadow_soft_size = 0.05

cx, cy = 0.525, D - 0.925   # the chair faces the desk: its back is to the room
box("chair_seat", (cx - 0.21, cy - 0.21, 0.43), (cx + 0.21, cy + 0.21, 0.46), WOOD_LIGHT, "the wooden chair at the desk")
legs("chair", cx - 0.2, cx + 0.2, cy - 0.2, cy + 0.2, 0.43, 0.035, WOOD_LIGHT, "the wooden chair at the desk")
for side in (-1, 1):
    box(f"chair_post{side}", (cx + side * 0.18 - 0.02, cy - 0.21, 0.46), (cx + side * 0.18 + 0.02, cy - 0.18, 0.92),
        WOOD_LIGHT, "the wooden chair at the desk")
box("chair_back", (cx - 0.2, cy - 0.215, 0.72), (cx + 0.2, cy - 0.185, 0.9), WOOD_LIGHT, "the wooden chair at the desk")
# the green hoodie hung over the chair back: a fold over the top and the body hanging down at the back
box("hoodie_top", (cx - 0.23, cy - 0.25, 0.9), (cx + 0.23, cy - 0.15, 0.96), HOODIE, "the green hoodie hung over the chair back")
box("hoodie_back", (cx - 0.24, cy - 0.27, 0.42), (cx + 0.24, cy - 0.22, 0.92), HOODIE, "the green hoodie hung over the chair back")
box("hoodie_hood", (cx - 0.12, cy - 0.17, 0.78), (cx + 0.12, cy - 0.13, 0.95), HOODIE, "the green hoodie hung over the chair back")
for side in (-1, 1):
    box(f"hoodie_sleeve{side}", (cx + side * 0.25 - 0.05, cy - 0.27, 0.3), (cx + side * 0.25 + 0.05, cy - 0.2, 0.9),
        HOODIE, "the green hoodie hung over the chair back")

# ---- the bed ---------------------------------------------------------------------------------------------------------

bx0, bx1, by0, by1 = WIDTH - 0.92, WIDTH - 0.02, D - 2.0, D - 0.02   # along the right wall, headboard to the window wall
box("bed_headboard", (bx0, by1 - 0.05, 0), (bx1, by1, 1.0), WOOD_DARK, "the bed's dark wooden headboard")
box("bed_footboard", (bx0, by0, 0), (bx1, by0 + 0.05, 0.5), WOOD_DARK, "the bed's dark wooden frame")
for side, x in (("l", bx0), ("r", bx1 - 0.04)):
    box(f"bed_rail_{side}", (x, by0, 0.18), (x + 0.04, by1, 0.38), WOOD_DARK, "the bed's dark wooden frame")
legs("bed", bx0, bx1, by0, by1, 0.38, 0.06, WOOD_DARK, "the bed's dark wooden frame")
box("bed_mattress", (bx0 + 0.04, by0 + 0.05, 0.36), (bx1 - 0.04, by1 - 0.05, 0.56), PILLOW, "the mattress")
box("bed_blanket", (bx0 + 0.01, by0 + 0.05, 0.56), (bx1 - 0.01, by1 - 0.5, 0.6), FABRIC, "the single bed with a grey blanket")
for side, x in (("l", bx0 - 0.005), ("r", bx1 - 0.025)):
    box(f"bed_blanket_side_{side}", (x, by0 + 0.05, 0.4), (x + 0.03, by1 - 0.5, 0.6), FABRIC,
        "the single bed with a grey blanket")
box("bed_pillow", (bx0 + 0.12, by1 - 0.48, 0.56), (bx1 - 0.12, by1 - 0.1, 0.7), PILLOW, "the pillow")

# ---- the door to the hall ------------------------------------------------------------------------------------------

dy0, dy1, dtop = DOOR
X = WIDTH
box("door_jamb_front", (X - 0.03, dy0 - 0.06, 0), (X + T, dy0, dtop + 0.06), WHITE, "the door frame")
box("door_jamb_back", (X - 0.03, dy1, 0), (X + T, dy1 + 0.06, dtop + 0.06), WHITE, "the door frame")
box("door_head", (X - 0.03, dy0 - 0.06, dtop), (X + T, dy1 + 0.06, dtop + 0.06), WHITE, "the door frame")

# the leaf hangs on an empty at the hinge (the doorway's back edge, as on nika_room_enter): rotate `door_hinge`
# around Z to open the door into the room (positive = into the room, 0 = shut, as the author set it)
bpy.ops.object.empty_add(type="ARROWS", location=(X - 0.01, dy1 - 0.01, 0))
hinge = bpy.context.object
hinge.name = "door_hinge"
hinge["what"] = "turn around Z to open the door: 0 shut, 90° wide open into the room"
box("door_leaf", (X - 0.05, dy0 + 0.01, 0.01), (X - 0.01, dy1 - 0.01, dtop - 0.01), WOOD_LIGHT, "the wooden door", hinge)
box("door_handle", (X - 0.1, dy0 + 0.06, 1.0), (X - 0.05, dy0 + 0.12, 1.03), METAL, "the door handle", hinge)
box("door_handle_back", (X - 0.01, dy0 + 0.06, 1.0), (X + 0.04, dy0 + 0.12, 1.03), METAL, "the door handle", hinge)
box("switch", (X - 0.012, dy0 - 0.2, 1.0), (X, dy0 - 0.12, 1.08), WHITE, "the light switch")

# ---- the sofa --------------------------------------------------------------------------------------------------------

sx0, sx1, sy0, sy1 = 2.5, WIDTH - 0.02, FRONT + 0.03, 0.95   # along the right wall, facing the room (left)
box("sofa_base", (sx0, sy0, 0.08), (sx1, sy1, 0.3), SOFA, "the grey sofa")
legs("sofa", sx0 + 0.02, sx1 - 0.02, sy0 + 0.02, sy1 - 0.02, 0.08, 0.04, METAL_BLACK, "the grey sofa")
box("sofa_back", (sx1 - 0.22, sy0, 0.3), (sx1, sy1, 0.85), SOFA, "the grey sofa")
for side, (y0, y1) in (("near", (sy0, sy0 + 0.18)), ("far", (sy1 - 0.18, sy1))):
    box(f"sofa_arm_{side}", (sx0, y0, 0.3), (sx1 - 0.22, y1, 0.62), SOFA, "the grey sofa")
half = (sy1 - sy0 - 0.36) / 2
for i in range(2):
    y = sy0 + 0.18 + i * half
    box(f"sofa_cushion{i}", (sx0 + 0.02, y + 0.01, 0.3), (sx1 - 0.22, y + half - 0.01, 0.45), SOFA, "the grey sofa")
box("sofa_pillow", (sx1 - 0.4, sy1 - 0.6, 0.45), (sx1 - 0.24, sy1 - 0.2, 0.8), PILLOW, "a grey cushion on the sofa")

# ---- the wardrobe by the front wall, a picture -----------------------------------------------------------------------

W0 = FRONT + 0.02   # the wardrobe stands at the front wall
box("wardrobe", (0.1, W0, 0), (1.3, W0 + 0.58, 2.1), WOOD_LIGHT, "the light wooden wardrobe")
box("wardrobe_seam", (0.695, W0 + 0.58, 0.05), (0.705, W0 + 0.585, 2.05), WOOD_DARK, "the light wooden wardrobe")
for side in (-1, 1):
    box(f"wardrobe_handle{side}", (0.7 + side * 0.04 - 0.01, W0 + 0.58, 1.0), (0.7 + side * 0.04 + 0.01, W0 + 0.61, 1.2),
        METAL, "the light wooden wardrobe")
box("picture_frame", (WIDTH - 0.03, 2.3, 1.35), (WIDTH, 2.9, 1.85), METAL_BLACK, "a framed picture on the wall")
box("picture", (WIDTH - 0.035, 2.34, 1.39), (WIDTH - 0.03, 2.86, 1.81), CURTAIN, "a framed picture on the wall")

# ---- the rest of the flat: the hall behind her door, the kitchen off the hall ----------------------------------------
# data/img/05_beforeparty/05_one_shirt/nika_hall_shoes: from the front door end the narrow hall runs to her room's door straight ahead (a small
# mirror left of it); the metal front door and the coat hooks on the left wall, a wooden door near the end of the right
# wall (the kitchen) and the shoe shelf on the right at the front door; worn linoleum, one bare bulb.
# data/img/99_endings/jump_nika/nika_kitchen_moscow: from its door the kitchen window straight ahead over a small table with a radiator
# under it; the fridge, the counter with the microwave and the cupboards over it on the left, the stove, the hood and the
# tiles on the right. The kitchen window looks out of the same back wall as her room's.

HX0, HX1 = WIDTH + T, 7.0          # the hall: from her door (its far end) to the wall behind the front door
HY0, HY1 = 0.65, 2.05              # its walls, her door (DOOR) right of its middle as seen from the front door
KX1 = 6.1                          # the kitchen: x from her room's wall to KX1, y from the hall to the back wall
FRONT_DOOR = (5.7, 6.6, 2.05)      # in the hall's left (south) wall: x0, x1, top
KITCHEN_DOOR = (4.15, 4.85, 2.05)  # in the hall's right (north) wall
KWIN = (4.3, 5.6, 0.9, 2.2)        # the kitchen window in the back wall: x0, x1, z0, z1
HALL_PAINT = "the hall wall, worn beige paint with scuffs"
KITCHEN_PAINT = "the kitchen wall, pale grey-blue paint"


def wall(name, lo, hi, mat, what, holes=()):
    """A wall box along x (thin in y) or along y (thin in x), with openings `holes`: (a0, a1, top) along its length."""
    lo, hi = Vector(lo), Vector(hi)
    axis = 0 if hi.x - lo.x > hi.y - lo.y else 1
    start = lo[axis]
    for i, (a0, a1, top) in enumerate(sorted(holes)):
        piece_hi = hi.copy()
        piece_hi[axis] = a0
        if a0 > start:
            piece_lo = lo.copy()
            piece_lo[axis] = start
            box(f"{name}_{i}", piece_lo, piece_hi, mat, what)
        over_lo, over_hi = lo.copy(), hi.copy()
        over_lo[axis], over_hi[axis], over_lo.z = a0, a1, top
        box(f"{name}_{i}_over", over_lo, over_hi, mat, what)
        start = a1
    rest = lo.copy()
    rest[axis] = start
    box(f"{name}_end", rest, hi, mat, what)


box("floor_hall", (HX0, HY0 - T, -T), (HX1 + T, HY1 + T, 0), LINO, "the hall floor: worn beige linoleum")
box("floor_kitchen", (HX0, HY1 + T, -T), (KX1 + T, D + T, 0), LINO, "the kitchen floor: worn linoleum")
box("ceiling_flat", (HX0, HY0 - T, HEIGHT), (HX1 + T, D + T, HEIGHT + T), CEILING, "the ceiling")
wall("wall_hall_left", (HX0, HY0 - T, 0), (HX1, HY0, HEIGHT), HALL_WALL, HALL_PAINT, [FRONT_DOOR])
wall("wall_hall_right", (HX0, HY1, 0), (HX1, HY1 + T, HEIGHT), HALL_WALL, HALL_PAINT, [KITCHEN_DOOR])
box("wall_hall_back", (HX1, HY0 - T, 0), (HX1 + T, HY1 + T, HEIGHT), HALL_WALL, HALL_PAINT)
box("wall_kitchen_right", (KX1, HY1 + T, 0), (KX1 + T, D + T, HEIGHT), KITCHEN_WALL, KITCHEN_PAINT)
wall("wall_kitchen_back", (HX0, D, 0), (KX1, D + T, HEIGHT), KITCHEN_WALL, KITCHEN_PAINT, [(KWIN[0], KWIN[1], KWIN[3])])
box("wall_kitchen_under", (KWIN[0], D, 0), (KWIN[1], D + T, KWIN[2]), KITCHEN_WALL, KITCHEN_PAINT)
# the room's right wall is the kitchen's left one and the hall's far end: paint its other side
box("wall_room_kitchen_side", (WIDTH + T - 0.005, HY1 + T, 0), (WIDTH + T, D, HEIGHT), KITCHEN_WALL, KITCHEN_PAINT)
for name, lo, hi in (("hall_end_l", (WIDTH + T - 0.005, HY0, 0), (WIDTH + T, DOOR[0] - 0.06, HEIGHT)),
                     ("hall_end_r", (WIDTH + T - 0.005, DOOR[1] + 0.06, 0), (WIDTH + T, HY1, HEIGHT)),
                     ("hall_end_over", (WIDTH + T - 0.005, DOOR[0] - 0.06, DOOR[2] + 0.06), (WIDTH + T, DOOR[1] + 0.06, HEIGHT))):
    box(f"wall_{name}", lo, hi, HALL_WALL, HALL_PAINT)

# ---- the hall --------------------------------------------------------------------------------------------------------

fx0, fx1, ftop = FRONT_DOOR
for name, lo, hi in (("l", (fx0 - 0.06, HY0 - T, 0), (fx0, HY0 + 0.02, ftop + 0.06)),
                     ("r", (fx1, HY0 - T, 0), (fx1 + 0.06, HY0 + 0.02, ftop + 0.06)),
                     ("top", (fx0 - 0.06, HY0 - T, ftop), (fx1 + 0.06, HY0 + 0.02, ftop + 0.06))):
    box(f"front_door_frame_{name}", lo, hi, METAL_DOOR, "the metal front door's frame")
box("front_door", (fx0, HY0 - 0.06, 0.01), (fx1, HY0 - 0.01, ftop), METAL_DOOR, "the dark grey metal front door, shut")
box("front_door_handle", (fx0 + 0.08, HY0 - 0.01, 1.0), (fx0 + 0.2, HY0 + 0.04, 1.04), METAL, "the front door's handle")
box("front_door_lock", (fx0 + 0.1, HY0 - 0.01, 1.15), (fx0 + 0.14, HY0 + 0.01, 1.3), METAL, "the front door's lock")
box("doormat", (fx0 + 0.05, HY0 + 0.05, 0), (fx1 - 0.05, HY0 + 0.6, 0.012), COAT, "the doormat")
box("coat_hooks", (4.55, HY0, 1.68), (5.25, HY0 + 0.03, 1.78), WOOD_OLD, "the wooden coat rack with hooks")
for i in range(5):
    box(f"coat_hook{i}", (4.62 + i * 0.14, HY0 + 0.03, 1.66), (4.64 + i * 0.14, HY0 + 0.1, 1.72), METAL, "the coat hooks")
box("coat", (4.6, HY0 + 0.03, 0.85), (4.95, HY0 + 0.2, 1.7), COAT, "a dark coat on a hook")
box("mirror_frame", (WIDTH + T, 0.74, 1.15), (WIDTH + T + 0.02, 1.06, 1.65), WOOD_OLD, "a small mirror on the wall")
box("mirror", (WIDTH + T + 0.02, 0.77, 1.18), (WIDTH + T + 0.025, 1.03, 1.62), MIRROR, "a small mirror on the wall")
box("shoe_shelf", (5.55, HY1 - 0.34, 0), (6.45, HY1, 0.5), WOOD_OLD, "the low wooden shoe shelf with sneakers and slippers")
box("shoe_shelf_mid", (5.57, HY1 - 0.33, 0.24), (6.43, HY1 - 0.01, 0.26), WOOD_OLD, "the low wooden shoe shelf")
for i, (x, z) in enumerate(((5.62, 0.5), (5.86, 0.5), (6.1, 0.5), (5.65, 0.26), (5.95, 0.26), (5.7, 0.02))):
    box(f"shoe{i}", (x, HY1 - 0.3, z), (x + 0.2, HY1 - 0.04, z + 0.09), APPLIANCE, "sneakers and slippers")
kx0, kx1, ktop = KITCHEN_DOOR
for name, lo, hi in (("l", (kx0 - 0.06, HY1 - 0.02, 0), (kx0, HY1 + T, ktop + 0.06)),
                     ("r", (kx1, HY1 - 0.02, 0), (kx1 + 0.06, HY1 + T, ktop + 0.06)),
                     ("top", (kx0 - 0.06, HY1 - 0.02, ktop), (kx1 + 0.06, HY1 + T, ktop + 0.06))):
    box(f"kitchen_door_frame_{name}", lo, hi, WOOD_OLD, "the kitchen door's frame")
bpy.ops.object.empty_add(type="ARROWS", location=(kx1 - 0.01, HY1 + 0.01, 0))
kitchen_hinge = bpy.context.object
kitchen_hinge.name = "kitchen_door_hinge"
kitchen_hinge["what"] = "turn around Z to open the kitchen door: 0 shut, negative into the hall"
box("kitchen_door", (kx0 + 0.01, HY1 + 0.01, 0.01), (kx1 - 0.01, HY1 + 0.05, ktop - 0.01), WOOD_OLD,
    "the old wooden kitchen door with peeling paint", kitchen_hinge)
box("kitchen_door_handle", (kx0 + 0.06, HY1 - 0.04, 1.0), (kx0 + 0.16, HY1 + 0.01, 1.03), METAL, "the door handle",
    kitchen_hinge)
box("bathroom_door", (HX1 - 0.02, HY0 + 0.3, 0.01), (HX1, HY0 + 1.0, 2.04), WOOD_OLD, "the bathroom door, shut")
box("hall_switch", (fx1 + 0.12, HY0, 1.0), (fx1 + 0.2, HY0 + 0.012, 1.08), WHITE, "the light switch")
cylinder("hall_cord", (5.0, (HY0 + HY1) / 2, HEIGHT - 0.12), 0.006, 0.24, METAL_BLACK, "the bare bulb on a cord")
bpy.ops.mesh.primitive_uv_sphere_add(radius=0.04, location=(5.0, (HY0 + HY1) / 2, HEIGHT - 0.27))
hall_bulb = bpy.context.object
hall_bulb.name = "hall_bulb"
hall_bulb.data.materials.append(BULB)
hall_bulb["what"] = "the bare bulb on the ceiling, lit"
bpy.ops.object.light_add(type="POINT", location=(5.0, (HY0 + HY1) / 2, HEIGHT - 0.35))
light = bpy.context.object
light.name = "hall_light"
light.data.energy = 60
light.data.color = (1.0, 0.85, 0.6)
light.data.shadow_soft_size = 0.05

# ---- the kitchen -----------------------------------------------------------------------------------------------------

KL = WIDTH + T     # the kitchen's left wall (the room's right one)
ky0 = HY1 + T      # its front wall (the hall's right one)
x0, x1, z0, z1 = KWIN
box("kitchen_glass", (x0, D + 0.05, z0), (x1, D + 0.06, z1), GLASS, "the kitchen window: city lights at night")
for name, lo, hi in (("bottom", (x0, D, z0), (x1, D + 0.05, z0 + f)), ("top", (x0, D, z1 - f), (x1, D + 0.05, z1)),
                     ("left", (x0, D, z0), (x0 + f, D + 0.05, z1)), ("right", (x1 - f, D, z0), (x1, D + 0.05, z1))):
    box(f"kitchen_window_frame_{name}", lo, hi, WHITE, "the white kitchen window frame")
kmid = (x0 + x1) / 2
box("kitchen_window_mullion", (kmid - 0.035, D - 0.01, z0), (kmid + 0.035, D + 0.05, z1), WHITE,
    "the white kitchen window frame, two sashes")
box("kitchen_window_sill", (x0 - 0.06, D - 0.15, z0 - 0.04), (x1 + 0.06, D, z0), WHITE, "the white window sill")
for i in range(10):
    x = x0 + 0.15 + i * (x1 - x0 - 0.3) / 9
    box(f"kitchen_radiator_rib{i}", (x - 0.025, D - 0.12, 0.15), (x + 0.025, D - 0.04, 0.7), WHITE,
        "the radiator under the kitchen window")
# the small table at the window, two stools at its ends
tx0, tx1, ty0, ty1 = 4.5, 5.4, D - 0.65, D - 0.17
box("kitchen_table_top", (tx0, ty0, 0.72), (tx1, ty1, 0.75), WOOD_LIGHT, "the small kitchen table at the window")
legs("kitchen_table", tx0 + 0.02, tx1 - 0.02, ty0 + 0.02, ty1 - 0.02, 0.72, 0.04, METAL, "the small kitchen table")
for side, x in (("l", tx0 - 0.25), ("r", tx1 + 0.25)):
    cylinder(f"stool_{side}_seat", (x, (ty0 + ty1) / 2, 0.45), 0.17, 0.04, WOOD_LIGHT, "a wooden stool")
    legs(f"stool_{side}", x - 0.12, x + 0.12, (ty0 + ty1) / 2 - 0.12, (ty0 + ty1) / 2 + 0.12, 0.43, 0.025, METAL,
         "a wooden stool")
# the left side: the fridge in the window corner, the counter with the microwave, the cupboards over it
box("fridge", (KL + 0.02, D - 0.65, 0), (KL + 0.62, D - 0.02, 1.75), APPLIANCE, "the old white fridge")
box("fridge_seam", (KL + 0.62, D - 0.64, 1.15), (KL + 0.625, D - 0.03, 1.16), METAL, "the old white fridge")
box("fridge_handle", (KL + 0.62, D - 0.62, 0.95), (KL + 0.65, D - 0.59, 1.4), METAL, "the old white fridge")
box("counter_left", (KL, ky0 + 0.35, 0), (KL + 0.6, D - 0.67, 0.86), CABINET, "the kitchen counter with cabinets")
box("counter_left_top", (KL, ky0 + 0.33, 0.86), (KL + 0.62, D - 0.67, 0.9), COUNTER, "the kitchen counter")
box("microwave", (KL + 0.05, D - 1.35, 0.9), (KL + 0.4, D - 0.85, 1.18), APPLIANCE, "the white microwave")
box("microwave_door", (KL + 0.4, D - 1.3, 0.94), (KL + 0.405, D - 1.0, 1.14), METAL_BLACK, "the white microwave")
box("cupboards_left", (KL, ky0 + 0.35, 1.5), (KL + 0.33, D - 0.67, 2.2), CABINET, "the wall cupboards")
box("jars", (KL + 0.05, D - 0.82, 0.9), (KL + 0.15, D - 0.7, 1.08), MIRROR, "glass jars on the counter")
# the right side: the counter with the sink, the stove in the window corner, the hood, the tiles, a pipe
box("counter_right", (KX1 - 0.6, ky0 + 0.35, 0), (KX1, D - 0.62, 0.86), CABINET, "the kitchen counter with cabinets")
box("counter_right_top", (KX1 - 0.62, ky0 + 0.33, 0.86), (KX1, D - 0.62, 0.9), COUNTER, "the kitchen counter")
box("sink", (KX1 - 0.5, ky0 + 0.6, 0.86), (KX1 - 0.12, ky0 + 1.0, 0.905), METAL, "the steel sink")
box("tap", (KX1 - 0.1, ky0 + 0.78, 0.9), (KX1 - 0.06, ky0 + 0.82, 1.15), METAL, "the tap")
box("stove", (KX1 - 0.58, D - 0.6, 0), (KX1 - 0.02, D - 0.02, 0.88), APPLIANCE, "the old white gas stove")
box("stove_door", (KX1 - 0.585, D - 0.55, 0.15), (KX1 - 0.58, D - 0.07, 0.7), METAL_BLACK, "the old white gas stove")
for i, (dy, dx) in enumerate(((0.15, 0.15), (0.15, 0.4), (0.42, 0.15), (0.42, 0.4))):
    cylinder(f"burner{i}", (KX1 - 0.02 - dx, D - 0.02 - dy, 0.885), 0.06, 0.01, METAL_BLACK, "the stove's burners")
box("hood", (KX1 - 0.5, D - 0.55, 1.65), (KX1, D - 0.07, 1.8), APPLIANCE, "the cooker hood")
box("hood_duct", (KX1 - 0.3, D - 0.4, 1.8), (KX1 - 0.1, D - 0.2, HEIGHT), APPLIANCE, "the cooker hood")
box("tiles_right", (KX1 - 0.005, ky0 + 0.3, 0.9), (KX1, D, 1.65), TILE, "white wall tiles over the counter and the stove")
cylinder("pipe", (KX1 - 0.05, D - 0.05, HEIGHT / 2), 0.02, HEIGHT, WHITE, "a vertical pipe in the corner")
cylinder("kitchen_lamp_cord", (kmid, D - 0.45, HEIGHT - 0.2), 0.006, 0.4, METAL_BLACK, "the lamp over the table")
bpy.ops.mesh.primitive_cone_add(radius1=0.22, radius2=0.05, depth=0.16, location=(kmid, D - 0.45, HEIGHT - 0.47), vertices=32)
kitchen_shade = bpy.context.object
kitchen_shade.name = "kitchen_lamp_shade"
kitchen_shade.data.materials.append(APPLIANCE)
kitchen_shade["what"] = "the round metal lamp shade over the table, lit"
bpy.ops.object.light_add(type="POINT", location=(kmid, D - 0.45, HEIGHT - 0.6))
light = bpy.context.object
light.name = "kitchen_light"
light.data.energy = 70
light.data.color = (1.0, 0.85, 0.65)
light.data.shadow_soft_size = 0.1
bpy.ops.object.light_add(type="AREA", location=(kmid, D - 0.3, 1.55), rotation=(math.radians(-90), 0, 0))
light = bpy.context.object
light.name = "kitchen_window_light"
light.data.energy = 10
light.data.size = 1.2
light.data.color = (0.6, 0.7, 1.0)

bevel_all()

# ---- light, world, render --------------------------------------------------------------------------------------------

bpy.ops.object.light_add(type="AREA", location=(mid, D - 0.3, 1.55), rotation=(math.radians(-90), 0, 0))   # shines into the room
moon = bpy.context.object
moon.name = "window_light"
moon.data.energy = 6
moon.data.size, moon.data.size_y = 1.2, 1.2
moon.data.shape = "RECTANGLE"
moon.data.color = (0.6, 0.7, 1.0)
bpy.ops.object.light_add(type="AREA", location=(WIDTH / 2, D / 2, HEIGHT - 0.05))
fill = bpy.context.object
fill.name = "fill_light"   # so a shot reads: the panels are dim, not black
fill.data.energy = 30
fill.data.size = 2.5
fill.data.color = (0.75, 0.8, 1.0)

world = bpy.data.worlds.new("night")
world.use_nodes = True
world.node_tree.nodes["Background"].inputs["Color"].default_value = (0.02, 0.03, 0.06, 1)
scene.world = world

# ---- cameras: x right, y to the back wall, z up; the point it looks at; lens mm --------------------------------------

CAMERAS = {
    "cam_enter": ((1.5, FRONT + 0.4, 1.55), (1.7, D, 1.1), 22),
    "cam_from_window": ((0.9, D - 0.5, 1.5), (3.0, 0.4, 0.8), 20),
    "cam_hall_shoes": ((6.85, 1.3, 1.5), (WIDTH, 1.42, 1.15), 18),   # nika_hall_shoes: down the hall to her door
    "cam_kitchen": ((kmid, ky0 + 0.05, 1.25), (kmid, D, 1.1), 15),    # nika_kitchen_moscow: from the door to the window
}
for name, (position, target, lens) in CAMERAS.items():
    bpy.ops.object.camera_add(location=position)
    cam = bpy.context.object
    cam.name = name
    cam.data.name = name
    cam.rotation_euler = (Vector(target) - Vector(position)).to_track_quat("-Z", "Y").to_euler()
    cam.data.lens = lens
    cam.data.clip_start = 0.02
# the author's camera: lying on the bed, the door on the left (out/blockout/nika_room.blend of 2026-12-05)
bpy.ops.object.camera_add(location=(2.655, 3.199, 0.7), rotation=(1.763, 0.0, -2.767))   # z: 10 cm over the blanket, as his
cam = bpy.context.object
cam.name = cam.data.name = "cam_bed_door"
cam.data.lens = 22
cam.data.clip_start = 0.02
scene.camera = cam

scene.render.resolution_x, scene.render.resolution_y = 1216, 832
scene.render.engine = "BLENDER_EEVEE" if "BLENDER_EEVEE" in {e.identifier for e in
    bpy.types.RenderSettings.bl_rna.properties["engine"].enum_items} else "BLENDER_EEVEE_NEXT"
scene.view_settings.view_transform = "Standard"
scene.render.use_freestyle = True   # ink lines: gemini reads the shapes like a sketch
scene.render.line_thickness = 1.2
freestyle = scene.view_layers[0].freestyle_settings
lineset = freestyle.linesets.new("ink") if not freestyle.linesets else freestyle.linesets[0]
lineset.select_by_visibility = True
lineset.select_silhouette = lineset.select_border = lineset.select_crease = True
lineset.linestyle = lineset.linestyle or bpy.data.linestyles.new("ink")
lineset.linestyle.color = (0.05, 0.05, 0.08)

OUT.parent.mkdir(parents=True, exist_ok=True)
bpy.ops.wm.save_as_mainfile(filepath=str(OUT), relative_remap=True, compress=True)
print(f"built {OUT}")
