"""Colour textures of the helper models for the DirectX 11 renderer.

The helper models have no textures: the colour is a property of the material. DirectX 7 draws it, the DirectX 11
renderer draws such a surface black. So for every material without a texture the build makes a small texture of the
same colour, COLOR_<name of the material>, and the editor puts it on the material when that renderer works
(code/src/app/hooks/RenderHooks.cpp).
"""
import struct

DXT1 = 10
SIZE = 4


def materials(mesh):
    """Name, colour (blue, green, red, alpha) and texture of every material in a compiled mesh"""
    mark = b"zCMaterial\0"
    at = mesh.find(mark)
    while at >= 0:
        name_end = mesh.index(b"\0", at + len(mark))
        colour = name_end + 2                   # after the zero and the material group
        texture = colour + 4 + 4                # after the colour and the smooth angle
        yield (mesh[at + len(mark):name_end].decode("ascii"), mesh[colour:colour + 4],
               mesh[texture:mesh.index(b"\0", texture)].decode("ascii"))
        at = mesh.find(mark, texture)


def texture(colour):
    """A compiled texture of one colour"""
    blue, green, red, _ = colour
    pixel = round(red * 31 / 255) << 11 | round(green * 63 / 255) << 5 | round(blue * 31 / 255)
    head = struct.pack("<4s8I", b"ZTEX", 0, DXT1, SIZE, SIZE, 1, SIZE, SIZE, struct.unpack("<I", colour)[0])
    return head + struct.pack("<HHI", pixel, pixel, 0)


def textures(meshes):
    """File name and data for every material without a texture. The engine keeps one material for a name."""
    colours = {}
    for mesh in meshes:
        for name, colour, own_texture in materials(mesh):
            if not own_texture and colours.setdefault(name, colour) != colour:
                raise ValueError("Two colours of one material: " + name)
    return {"COLOR_%s-C.TEX" % name: texture(colour) for name, colour in sorted(colours.items())}
