"""Run in Blender with models/西区总览.blend open. See docs/west.md."""
from pathlib import Path

import bpy


def check():
    scene = bpy.context.scene
    folder = Path(bpy.data.filepath).resolve().parent / 'west'
    expected = set(folder.glob('*.blend'))
    linked = set()
    for lib in bpy.data.libraries:
        path = Path(bpy.path.abspath(lib.filepath)).resolve()
        if not lib.filepath.startswith('//') or not path.is_file():
            raise ValueError(f'Missing or non-relative library: {lib.filepath}')
        linked.add(path)
    if not expected or linked != expected:
        raise ValueError(f'Unexpected or unlinked files: {linked ^ expected}')
    active = {obj.library for obj in scene.objects if obj.library}
    for lib in bpy.data.libraries:
        if lib not in active:
            raise ValueError(f'No visible scene members from {lib.filepath}')
    for obj in scene.objects:
        if obj.is_missing or (obj.data and obj.data.is_missing):
            raise ValueError(f'Missing data for {obj.name}')
    for image in bpy.data.images:
        if image.filepath and not image.packed_file:
            raise ValueError(f'External image: {image.filepath}')
    markers = scene.timeline_markers
    if {m.frame for m in markers if m.camera and m.camera.name in scene.objects} != set(
            range(scene.frame_start, scene.frame_end + 1)):
        raise ValueError('Expected a camera on every overview frame')
    print(f'West OK: {len(linked)} sections, {len(scene.objects)} objects, '
          f'{len(markers)} camera markers')


if __name__ == '__main__':
    check()
