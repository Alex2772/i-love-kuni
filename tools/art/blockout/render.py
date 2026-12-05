"""Renders a shot of a room blockout (art/blockout/<room>.blend) from one of its cameras, for gemini to draw over.

    flatpak run --filesystem=$PWD org.blender.Blender -b art/blockout/nika_room.blend \
        --python tools/art/blockout/render.py -- <camera|-> <out.png> [WxH]

`-` takes the scene's active camera. Next to out.png it writes out.txt: the legend, the `what` of every object the
camera sees (left to right), the words that tell gemini what the shapes are. The .blend is not saved: a shot changes
nothing in the room.
"""
import sys
from pathlib import Path

import bpy
from bpy_extras.object_utils import world_to_camera_view
from mathutils import Vector

args = sys.argv[sys.argv.index("--") + 1:]
camera_name, out = args[0], Path(args[1]).resolve()
scene = bpy.context.scene
if camera_name != "-":
    scene.camera = bpy.data.objects[camera_name]
if len(args) > 2:
    scene.render.resolution_x, scene.render.resolution_y = (int(v) for v in args[2].split("x"))
scene.render.resolution_percentage = 100
scene.render.filepath = str(out)
bpy.ops.render.render(write_still=True)


def seen(obj):
    """Where the camera sees the object: its x on the picture (0..1), or None. By the corners of its box (pulled a bit
    to its middle) that are in the frame and not hidden behind something else: a ray from the camera hits it first."""
    eye = scene.camera.matrix_world.translation
    depsgraph = bpy.context.evaluated_depsgraph_get()
    corners = [obj.matrix_world @ Vector(c) for c in obj.bound_box]
    middle = sum(corners, Vector()) / 8
    xs = []
    for point in [middle] + [c.lerp(middle, 0.15) for c in corners]:
        p = world_to_camera_view(scene, scene.camera, point)
        if not (p.z > 0 and -0.05 <= p.x <= 1.05 and -0.05 <= p.y <= 1.05):
            continue
        ray = point - eye
        hit, _, _, _, what, _ = scene.ray_cast(depsgraph, eye, ray.normalized(), distance=ray.length + 0.01)
        if hit and what.original != obj and (what.original.get("what") != obj.get("what")):
            continue
        xs.append(p.x)
    return sum(xs) / len(xs) if xs else None


legend = {}
for obj in scene.objects:
    what = obj.get("what")
    if obj.type != "MESH" or not what or obj.name.startswith(("wall_", "floor", "ceiling", "skirting")):
        continue
    if (x := seen(obj)) is not None:
        legend.setdefault(what, []).append(x)
lines = [f"{'left' if x < 0.33 else 'right' if x > 0.67 else 'middle'}: {what}"
         for what, x in sorted(((w, sum(v) / len(v)) for w, v in legend.items()), key=lambda i: i[1])]
out.with_suffix(".txt").write_text("\n".join(lines) + "\n")
print(f"rendered {out} ({scene.camera.name}), {len(lines)} things in the legend")
