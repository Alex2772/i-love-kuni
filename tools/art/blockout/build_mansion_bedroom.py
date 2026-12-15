"""Build a movable spatial blockout from the mansion bedroom references (metres)."""
import bpy, math
from mathutils import Vector
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
bpy.ops.wm.read_factory_settings(use_empty=True)
s = bpy.context.scene

def mat(name, color):
 m=bpy.data.materials.new(name); m.diffuse_color=(*color,1); m.use_nodes=True; m.node_tree.nodes['Principled BSDF'].inputs['Base Color'].default_value=(*color,1); m.node_tree.nodes['Principled BSDF'].inputs['Roughness'].default_value=.8; return m
wall=mat('Olive wallpaper',(.25,.25,.16)); white=mat('Ivory painted wood',(.75,.72,.65)); wood=mat('Dark walnut',(.14,.075,.047)); burg=mat('Burgundy fabric',(.23,.045,.065)); linen=mat('White linen',(.78,.76,.71)); glass=mat('Night windows',(.10,.19,.27)); gold=mat('Gilt frame',(.55,.35,.13)); floor=mat('Oak parquet',(.30,.20,.13)); leather=mat('Dark leather',(.12,.12,.11)); rug=mat('Rug',(.52,.40,.26))
def box(name, loc, size, material, bevel=0):
 bpy.ops.mesh.primitive_cube_add(size=1, location=loc); o=bpy.context.object; o.name=name; o.dimensions=size; bpy.ops.object.transform_apply(location=False,rotation=False,scale=True); o.data.materials.append(material)
 if bevel:
  mod=o.modifiers.new('Soft edges','BEVEL'); mod.width=bevel; mod.segments=3; o.modifiers.new('Normals','WEIGHTED_NORMAL')
 return o
def cyl(name,loc,r,depth,material):
 bpy.ops.mesh.primitive_cylinder_add(vertices=24,radius=r,depth=depth,location=loc); o=bpy.context.object; o.name=name; o.data.materials.append(material); return o
def camera(name, loc, target, lens):
 bpy.ops.object.camera_add(location=loc); o=bpy.context.object; o.name=name; o.rotation_euler=(Vector(target)-o.location).to_track_quat('-Z','Y').to_euler(); o.data.lens=lens; return o
# x: west to east, y: south to north. Room 6.4 x 5.5 x 3.4 m.
box('Floor',(3.2,2.75,-.08),(6.4,5.5,.16),floor)
box('Ceiling',(3.2,2.75,3.46),(6.4,5.5,.12),white)
box('West wall',(-.06,2.75,1.7),(.12,5.5,3.4),wall)
box('East wall',(6.46,2.75,1.7),(.12,5.5,3.4),wall)
# North wall split into real window openings.
for a,b in [(0,.75),(2.25,3.35),(4.85,6.4)]: box('North wall pier',((a+b)/2,5.56,1.7),(b-a,.12,3.4),wall)
box('North wall below windows',(2.8,5.56,.43),(4.1,.12,.86),wall); box('North wall above windows',(2.8,5.56,3.18),(4.1,.12,.44),wall)
# South wall doorway opening; door open towards east.
box('South wall west',(1.0,-.06,1.7),(2,.12,3.4),wall); box('South wall east',(4.8,-.06,1.7),(3.2,.12,3.4),wall); box('Above door',(2.7,-.06,2.9),(1.4,.12,1),wall)
for y in [0,5.48]: box('Cornice', (3.2,y,3.22),(6.4,.14,.16),white); box('Chair rail',(3.2,y,1.02),(6.4,.12,.09),white)
for x in [.03,6.37]:
 box('Cornice',(x,2.75,3.22),(.14,5.5,.16),white); box('Wainscot',(x,2.75,.48),(.055,5.5,.96),white); box('Chair rail',(x,2.75,1.02),(.12,5.5,.09),white)
for x in [1.5,4.1]:
 box('Window glass',(x,5.48,1.93),(1.43,.04,2.02),glass)
 for dx in [-.75,0,.75]: box('Window vertical frame',(x+dx,5.42,1.93),(.055,.1,2.12),white)
 for z in [.87,1.38,1.9,2.42,2.98]: box('Window horizontal frame',(x,5.42,z),(1.55,.1,.055),white)
 box('Window sill',(x,5.34,.86),(1.75,.3,.1),white)
 for dx in [-.92,.92]:
  box('Window curtain',(x+dx,5.22,1.95),(.36,.20,2.43),burg,.08)
  for n in range(3): box('Curtain fold',(x+dx-.11+n*.11,5.10,1.95),(.035,.06,2.35),burg,.015)
 box('Curtain rod',(x,5.18,3.2),(2.35,.08,.08),gold)
# Bed head west, foot east. Two metres wide and 2.45 long.
box('Bed frame',(1.50,2.55,.36),(2.75,2.25,.35),wood,.06)
box('Mattress',(1.5,2.55,.61),(2.65,2.15,.25),linen,.08)
box('Duvet',(1.82,2.55,.78),(1.95,2.14,.20),burg,.09)
for y in [2.05,3.05]: box('Pillow',(.48,y,.82),(.62,.85,.18),linen,.1)
box('Headboard',(.16,2.55,1.02),(.15,2.25,1.2),wood,.04)
for x in [.17,2.83]:
 for y in [1.39,3.71]:
  cyl('Canopy bed post',(x,y,1.55),.09,3.1,wood); cyl('Post capital',(x,y,3.06),.13,.14,wood)
for y in [1.39,3.71]: box('Canopy long rail',(1.5,y,3.04),(2.85,.13,.18),wood)
for x in [.17,2.83]: box('Canopy end rail',(x,2.55,3.04),(.13,2.45,.18),wood)
box('Canopy cloth',(1.5,2.55,2.99),(2.65,2.2,.08),burg)
box('Bed rug',(2.2,2.48,.018),(3.9,3.15,.035),rug)
# Desk below eastern window, armchair between windows.
box('Desk top',(4.18,4.72,.8),(1.4,.65,.1),wood,.025)
for x in [3.58,4.78]:
 for y in [4.48,4.96]: box('Desk leg',(x,y,.4),(.07,.07,.8),wood)
box('Desk chair seat',(4.2,4.0,.48),(.53,.53,.12),wood,.03); box('Desk chair back',(4.2,3.73,.91),(.53,.08,.9),wood,.03)
for x in [3.98,4.42]:
 for y in [3.8,4.2]: box('Chair leg',(x,y,.24),(.06,.06,.48),wood)
box('Armchair seat',(2.85,4.55,.49),(.85,.8,.25),leather,.12); box('Armchair back',(2.85,4.91,.92),(.9,.22,.95),leather,.1)
for x in [2.37,3.33]: box('Armchair arm',(x,4.52,.68),(.18,.8,.35),leather,.08)
# East wall picture and wardrobe; picture faces west.
box('Painting backing',(6.37,3.15,2.05),(.09,1.75,1.35),gold)
box('Painting image',(6.31,3.15,2.05),(.03,1.53,1.13),mat('Landscape placeholder',(.19,.25,.18)))
box('Wardrobe',(5.98,.65,1.26),(.78,1.15,2.52),wood,.04)
box('Open door',(3.42,-.50,1.17),(.08,1.08,2.34),white,.02)
for x in [1.97,3.43]: box('Door trim',(x,.02,1.23),(.12,.15,2.46),white)
box('Door lintel',(2.7,.02,2.48),(1.58,.15,.13),white)
# Three named camera positions, all editable in Blender.
main=camera('CAM 01 - bedroom_bed', (3.45,.32,1.65),(3.25,4.1,1.55),18)
camera('CAM 02 - bedroom_bed_pov',(.56,2.55,1.02),(6.35,2.55,1.55),25)
camera('CAM 03 - bedroom_bed_reverse',(3.2,3.0,1.05),(2.7,0,1.28),35)
s.camera=main
world=bpy.data.worlds.new('Soft ambient'); s.world=world; world.color=(.35,.35,.35)
bpy.ops.object.light_add(type='AREA', location=(3,2.5,3.15)); bpy.context.object.name='Soft room light'; bpy.context.object.data.energy=650; bpy.context.object.data.shape='DISK'; bpy.context.object.data.size=5
bpy.ops.object.light_add(type='AREA', location=(3,5.1,2.5)); bpy.context.object.name='Window fill'; bpy.context.object.data.energy=400; bpy.context.object.data.size=4
s.render.engine='CYCLES'; s.cycles.samples=24; s.render.resolution_x=1200; s.render.resolution_y=800; s.render.resolution_percentage=100
s.view_settings.view_transform='AgX'
# Reference images are packed into the blend for inspection.
for f in ['bedroom_bed.webp','bedroom_bed_pov.webp','bedroom_bed_reverse.webp']:
 img=bpy.data.images.load(str(ROOT/'docs/locations/mansion'/f)); img.pack()
bpy.ops.wm.save_as_mainfile(filepath=str(ROOT/'art/blockout/mansion_bedroom.blend'))
s.render.filepath=str(ROOT/'art/blockout/mansion_bedroom_preview.png'); bpy.ops.render.render(write_still=True)
