"""Puts the built editor together for one game, called by build.cmd:

    package.py GAME INTERFACE_DLL OBJ OUT

Everything that is not compiled is taken from res/:
    g1/_WORK, g2/_WORK    compiled meshes and textures of the helper vobs, in the format of the engine:
                          g1 for Gothic 1 and Gothic Sequel, g2 for Gothic 2.
                          colours.py adds the textures with the colours of the materials
    ORBISNEU.PATCH        engine patches
    orbisneu.ini          description for the mod starter and settings
    SPLASH.BMP            splash screen, 24 bit
    OrbisNeu.ico          icon

Gothic 1 and 2 start the editor through the mod starter:
    Data/ModVDF/OrbisNeu.mod    meshes, textures, engine patches, splash screen and both DLLs
    System/orbisneu.ini
    System/OrbisNeu.ico
Gothic Sequel has its own launcher:
    Data/OrbisNeu.vdf           meshes and textures
    system/OrbisNeu.exe, both DLLs, ORBISNEU.PATCH
    system/OrbisNeu_Splash.bmp  the launcher names it in orbisneu.ini
    system/orbisneu.ini         only the settings: there is no mod starter to read the description
"""
import os
import re
import shutil
import sys

import colours
import vdfs

RES = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "res")
DLLS = ("OrbisNeu_Interface.dll", "OrbisNeu_Union.dll")
MODELS = {"g1": "g1", "g1a": "g1", "g2a": "g2"}
TITLES = {"g1": b"Gothic 1 (Steam + PlayerKit 1.08k_mod version)", "g1a": b"Gothic Sequel",
          "g2a": b"Gothic 2 Night of the Raven"}

# The version of a mesh is written after the head of its first chunk. An engine takes only its own one
# and shows nothing instead of a mesh with another version.
MESH_VERSION = {"g1": 0x0305, "g2": 0x0905}

# The time of the archive in the format of DOS. Of two archives with the same file the newer one wins,
# so it lies in the future, in 2033, as in SpacerNET.
STAMP = 0x6B85A6E5


def read(*path):
    with open(os.path.join(*path), "rb") as f:
        return f.read()


def write(data, *path):
    path = os.path.join(*path)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)
    print(path, len(data))


def version(interface_dll):
    """The number is kept in one place, in the sources of the interface next to the DLL."""
    folder = interface_dll
    while os.path.dirname(folder) != folder:
        folder = os.path.dirname(folder)
        source = os.path.join(folder, "App", "Utils.cs")
        if os.path.exists(source):
            return re.search(rb'SPACER_VERSION = "([^"]+)"', read(source))[1]
    sys.exit("The version was not found: App/Utils.cs of OrbisNeu_Interface")


def folder_tree(path, models):
    """A folder as a tree for vdfs.save. Only compiled files belong into the archive."""
    tree = {}
    for name in sorted(os.listdir(path)):
        full = os.path.join(path, name)
        if os.path.isdir(full):
            tree[name.upper()] = folder_tree(full, models)
            continue
        data = read(full)
        kind = os.path.splitext(name)[1].upper()
        if kind not in (".MRM", ".TEX"):
            sys.exit("Not a compiled file: " + full)
        if kind == ".MRM" and int.from_bytes(data[6:8], "little") != MESH_VERSION[models]:
            sys.exit("A mesh in the format of another game: " + full)
        tree[name.upper()] = data
    return tree


def add_colours(tree):
    data = tree["_WORK"]["DATA"]
    meshes = [mesh for name, mesh in data["MESHES"]["_COMPILED"].items() if name.endswith(".MRM")]
    data["TEXTURES"]["_COMPILED"].update(colours.textures(meshes))


def settings(game, interface_dll):
    ini = read(RES, "orbisneu.ini").replace(b"@VERSION@", version(interface_dll)).replace(b"@GAME@", TITLES[game])
    if game == "g1a":
        ini = re.sub(rb"\[FILES\].*?(?=\[)", b"", ini, flags=re.S)
        ini = re.sub(rb"(?m)^Icon=.*\n", b"", ini)
    if game != "g2a":
        ini = ini.replace(b"NW_NATURE_GRASSGROUP_01.3DS", b"OW_LOB_BUSH_V4.3DS")  # see PlantModels.h
        ini = re.sub(rb"(?m)^bSkipConvertToNPolys.*\n", b"", ini)  # only Gothic 2 has it
    return ini


def main():
    game, interface_dll, obj, out = sys.argv[1:]
    tree = folder_tree(os.path.join(RES, MODELS[game]), MODELS[game])
    add_colours(tree)
    patch = read(RES, "ORBISNEU.PATCH")
    dlls = {name: read(interface_dll if "Interface" in name else os.path.join(obj, name)) for name in DLLS}

    if os.path.isdir(out):
        shutil.rmtree(out)
    if game == "g1a":
        write(vdfs.save(STAMP, tree), out, "Data", "OrbisNeu.vdf")
        write(read(obj, "OrbisNeu.exe"), out, "system", "OrbisNeu.exe")
        write(patch, out, "system", "ORBISNEU.PATCH")
        write(read(RES, "SPLASH.BMP"), out, "system", "OrbisNeu_Splash.bmp")
        write(settings(game, interface_dll), out, "system", "orbisneu.ini")
        for name, data in dlls.items():
            write(data, out, "system", name)
        return

    tree["SYSTEM"] = {
        "AUTORUN": {name.upper(): data for name, data in dlls.items()},
        "ORBISNEU.PATCH": patch,
        "SPLASH.BMP": read(RES, "SPLASH.BMP"),
    }
    write(vdfs.save(STAMP, tree), out, "Data", "ModVDF", "OrbisNeu.mod")
    write(settings(game, interface_dll), out, "System", "orbisneu.ini")
    write(read(RES, "OrbisNeu.ico"), out, "System", "OrbisNeu.ico")


main()
