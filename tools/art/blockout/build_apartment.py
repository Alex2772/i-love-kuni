"""Build Papik's room as an editable spatial blockout; dimensions are estimates in metres."""
import bpy, math, json, os
from pathlib import Path
from mathutils import Vector
ROOT = Path(__file__).resolve().parents[3]
bpy.ops.wm.read_factory_settings(use_empty=True)
s = bpy.context.scene

def mat(name, color, emission=0):
    m = bpy.data.materials.new(name); m.diffuse_color = (*color, 1); m.use_nodes = True
    p = m.node_tree.nodes.get('Principled BSDF'); p.inputs['Base Color'].default_value = (*color, 1)
    p.inputs['Roughness'].default_value = .8
    if emission:
        p.inputs['Emission Color'].default_value = (*color, 1); p.inputs['Emission Strength'].default_value = emission
    return m
wall=mat('Dark blue grey wall',(.115,.145,.19)); floor=mat('Dark laminate',(.14,.16,.19)); dark=mat('Black furniture',(.035,.045,.06)); white=mat('White window frame',(.6,.65,.7)); glass=mat('Night outside',(.025,.075,.13)); fabric=mat('Grey blue bedding',(.19,.24,.29)); chair=mat('Blue chair',(.09,.19,.3)); glow=mat('Monitor blue',(.32,.68,.95),2); fan=mat('Fan blue',(.03,.25,.8),3); metal=mat('Metal',(.23,.27,.3)); cat=mat('Cat placeholder',(.38,.25,.12))
def box(name, loc, size, material, bevel=0):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc); o=bpy.context.object; o.name=name; o.dimensions=size
    bpy.ops.object.transform_apply(location=False,rotation=False,scale=True); o.data.materials.append(material)
    if bevel:
        mod=o.modifiers.new('Soft edges','BEVEL'); mod.width=bevel; mod.segments=3; o.modifiers.new('Normals','WEIGHTED_NORMAL')
    return o
def cyl(name,loc,r,depth,material,rot=(0,0,0)):
    bpy.ops.mesh.primitive_cylinder_add(vertices=32,radius=r,depth=depth,location=loc,rotation=rot); o=bpy.context.object; o.name=name; o.data.materials.append(material); return o
def cam(name, loc, target, lens):
    bpy.ops.object.camera_add(location=loc); o=bpy.context.object; o.name=name; o.rotation_euler=(Vector(target)-o.location).to_track_quat('-Z','Y').to_euler(); o.data.lens=lens; return o
# x left to right, y from the door to the desk. Estimated room: 3.8 x 4.3 x 2.7 m.
box('Floor',(1.9,2.15,-.08),(3.8,4.3,.16),floor)
box('Ceiling',(1.9,2.15,2.76),(3.8,4.3,.12),wall)
box('Desk wall A',(1.9,4.36,1.35),(3.8,.12,2.7),wall)
box('Bed wall B',(3.86,2.15,1.35),(.12,4.3,2.7),wall)
# Window opening in wall G, left of the desk.
for a,b in [(0,.75),(2.65,4.3)]: box('Window wall pier',(-.06,(a+b)/2,1.35),(.12,b-a,2.7),wall)
box('Window wall below',(-.06,1.7,.45),(.12,1.9,.9),wall); box('Window wall above',(-.06,1.7,2.5),(.12,1.9,.4),wall)
box('Window glass',(-.03,1.7,1.6),(.04,1.9,1.4),glass)
for y in [.75,1.383,2.016,2.65]: box('Window frame vertical',(.02,y,1.6),(.1,.045,1.48),white)
for z in [.9,2.3]: box('Window frame horizontal',(.02,1.7,z),(.1,1.96,.06),white)
box('Window sill',(.08,1.7,.89),(.28,2.08,.09),white)
# Door wall with an actual opening.
for a,b in [(0,2.35),(3.25,3.8)]: box('Door wall pier',((a+b)/2,-.06,1.35),(b-a,.12,2.7),wall)
box('Door lintel',(2.8,-.06,2.4),(.9,.12,.6),wall); box('Door',(2.8,-.045,1.05),(.86,.06,2.1),dark)
# Bed, head toward the desk wall; independent objects for repositioning.
box('Bed frame',(3.17,2.67,.27),(1.2,2.05,.34),dark,.03)
box('Mattress',(3.17,2.67,.49),(1.16,2,.19),fabric,.06)
box('Headboard',(3.17,3.73,.72),(1.25,.1,.95),dark,.025)
box('Pillow',(3.17,3.39,.65),(.75,.42,.18),fabric,.09)
box('Rumpled duvet',(3.17,2.42,.63),(1.15,1.45,.14),fabric,.08)
# Desk against wall A. Monitors face the chair, computer is between them.
box('Desk top',(1.66,3.88,.75),(2.45,.76,.08),dark,.025)
for x in [.52,2.8]:
    for y in [3.58,4.16]: box('Desk leg',(x,y,.37),(.06,.06,.74),dark)
box('Main monitor',(1.28,4.02,1.17),(.82,.07,.48),dark,.02); box('Main screen',(1.28,3.977,1.17),(.75,.012,.41),glow)
box('Main monitor stand',(1.28,4,.9),(.055,.055,.18),metal)
box('Computer tower',(1.94,4.01,1.04),(.36,.48,.56),dark,.02)
for z in [.88,1.04,1.2]: cyl('Blue PC fan',(1.94,3.76,z),.065,.015,fan,(math.pi/2,0,0))
box('Right monitor',(2.44,4.02,1.23),(.62,.07,.63),dark,.02); box('Right screen',(2.44,3.977,1.23),(.56,.012,.56),glow)
box('Right monitor stand',(2.44,4,.91),(.055,.055,.18),metal)
box('Keyboard',(1.32,3.61,.81),(.55,.18,.035),dark,.01); box('Mouse',(1.77,3.59,.81),(.08,.13,.04),dark,.02)
cyl('Plate',(.72,3.65,.81),.14,.015,white)
for x in [.61,.82]: cyl('Can',(x,3.89,.87),.035,.13,metal)
box('Alarm clock',(2.55,3.65,.84),(.16,.08,.08),dark,.01)
box('Phone',(2.1,3.62,.81),(.075,.15,.015),dark,.01)
# Simplified chair facing the desk.
box('Chair seat',(1.18,2.78,.53),(.62,.62,.18),chair,.09); box('Chair back',(1.18,2.48,1.05),(.62,.18,1.03),chair,.1)
box('Chair headrest',(1.18,2.49,1.65),(.43,.16,.25),chair,.07)
cyl('Chair stem',(1.18,2.78,.27),.045,.46,metal)
for angle in range(0,360,72):
    a=math.radians(angle); o=box('Chair base spoke',(1.18+.23*math.cos(a),2.78+.23*math.sin(a),.08),(.52,.05,.05),dark,.02); o.rotation_euler.z=a
# Proxy for the sleeping cat, to establish placement only.
bpy.ops.mesh.primitive_uv_sphere_add(segments=24,ring_count=12,location=(1.94,4.01,1.37)); o=bpy.context.object; o.name='Sleeping cat proxy'; o.scale=(.18,.21,.08); o.data.materials.append(cat)
main=cam('CAM 01 - apartment overview',(3.45,.22,1.65),(1.5,3.55,1.15),19)
cam('CAM 02 - bed from side',(1.55,2.55,1.2),(3.2,2.7,.65),28)
cam('CAM 03 - desk from chair',(1.2,2.55,1.3),(1.65,4,1.05),25)
cam('CAM 04 - from bed',(3.1,2.4,1.05),(.3,1.9,1.4),24)
s.camera=main
world=bpy.data.worlds.new('Night ambience'); s.world=world; world.color=(.16,.19,.24)
bpy.ops.object.light_add(type='AREA', location=(1.6,3.55,1.6)); o=bpy.context.object; o.name='Monitor light'; o.data.energy=120; o.data.color=(.35,.6,1); o.data.size=2; o.rotation_euler=(Vector((1.6,1.8,.6))-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.light_add(type='AREA', location=(1.9,2.1,2.5)); o=bpy.context.object; o.name='Soft fill for blockout'; o.data.energy=180; o.data.color=(.5,.65,1); o.data.size=4
s.render.engine='CYCLES'; s.cycles.samples=24; s.render.resolution_x=1200; s.render.resolution_y=800; s.render.resolution_percentage=100
for f in ['apartment.webp','bed.webp']:
    img=bpy.data.images.load(str(ROOT/'docs/locations/apartment'/f)); img.pack()
s['description']='Room layout based on apartment.webp and bed.webp; dimensions are estimates. Other rooms are unspecified.'
# Apply the author's edits captured from apartment.blend. Keep the mesh coordinates,
# including edit-mode changes, as well as added objects and their transforms.
green_wall = mat('Light green wall', (.7124781, .80000746, .63079005))
green_wall.diffuse_color = (.8, .8, .8, 1)
green_wall.node_tree.nodes['Principled BSDF'].inputs['Roughness'].default_value = .5
edits = json.loads((ROOT / 'tools/art/blockout/apartment_edits.json').read_text())
for name, data in edits.items():
    obj = bpy.data.objects.get(name)
    if obj is None:
        if data['type'] == 'LIGHT':
            light = bpy.data.lights.new(name, data['light']['type'])
            obj = bpy.data.objects.new(name, light)
        else:
            # Duplicated objects inherit modifiers from the original.
            original = bpy.data.objects.get(name.rsplit('.', 1)[0])
            obj = original.copy() if original else bpy.data.objects.new(name, None)
            obj.name = name
            mesh = bpy.data.meshes.new(name)
            mesh.from_pydata(data['vertices'], [], data['faces'])
            mesh.update()
            obj.data = mesh
            for material in data['materials']:
                mesh.materials.append(bpy.data.materials.get(material))
        bpy.context.collection.objects.link(obj)
    elif 'vertices' in data:
        for vertex, position in zip(obj.data.vertices, data['vertices'], strict=True):
            vertex.co = position
        obj.data.update()
    for key in ('location', 'scale', 'hide_render', 'hide_viewport'):
        if key in data:
            setattr(obj, key, data[key])
    if 'rotation' in data:
        obj.rotation_euler = data['rotation']
    if 'light' in data:
        for key, value in data['light'].items():
            setattr(obj.data, key, value)

# An alternate output directory allows verification without overwriting the edited file.
out = Path(os.environ.get('KN_APARTMENT_OUTPUT', str(ROOT / 'art/blockout')))
out.mkdir(parents=True, exist_ok=True)
bpy.ops.wm.save_as_mainfile(filepath=str(out / 'apartment.blend'))
s.render.filepath=str(out / 'apartment_preview.png'); bpy.ops.render.render(write_still=True)
