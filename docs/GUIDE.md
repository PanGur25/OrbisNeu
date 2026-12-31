<p align="center"><b>English</b> · <a href="GUIDE.uk.md">Українська</a></p>

# OrbisNeu guide

A short guide to the editor and what is new in it. All features are described in the [README](../README.md).

## Installation

Union 1.0l or newer is needed. Unpack the archive into the folder of the game and replace the old files. To keep your settings, do not replace `orbisneu.ini`.

| Game | Archive | Start |
| --- | --- | --- |
| Gothic 1 (1.08k_mod) | `OrbisNeu_G1.zip` | `GothicStarter.exe`, choose OrbisNeu |
| Gothic Sequel (1.12f) | `OrbisNeu_Sequel.zip` | `OrbisNeu.exe` |
| Gothic 2: Night of the Raven (2.6) | `OrbisNeu_G2NR.zip` | `GothicStarter.exe`, choose OrbisNeu |

## Three words you will meet everywhere

- **ZEN** is the file of a world. Worlds lie in `_work\Data\Worlds`.
- **Vob** is any object in the world: a tree, a chest, a light, a sound, a trigger.
- **Waynet** is the net of points and ways which people and monsters walk along.

## 1. Open a world

The menu `File` → `Open ZEN...`. Make a copy of the file before your first changes.

## 2. Fly around

The camera moves only while the **right mouse button** is held, so the same keys can also move objects.

| With the right button | Action |
| --- | --- |
| mouse | look around |
| `W` `A` `S` `D` | fly |
| `Space`, `X` | up, down |
| `Shift`, `Ctrl` | faster, slower |
| wheel | a jump forward or back |

## 3. Select an object

Click it with the left button. `4` clears the selection.

To take several objects, there is the Select Box: hold the left button and drag.

| Action | What it does |
| --- | --- |
| drag with the left button | select a new group |
| `Shift` + drag | add to the selection |
| `Alt` + drag | take out of the selection |
| `Ctrl` + drag | also take what is covered by walls |
| `Shift` + click | add one object or take it out |
| `Shift` + `L` | select all of the same kind |
| `H`, `Ctrl` + `H` | hide the selection, show what is hidden |

Everything below that is done with one object works with a group too. More is in the menu `Group`.

## 4. Move it

The control is like in Blender:

| Key | Action |
| --- | --- |
| `G` | move with the mouse |
| `R` | turn |
| `F` | change the size of a light, sound, zone, trigger or decal |
| then `X`, `Y` or `Z` | along one axis only; `Z` is the height, as in Blender |
| then a number | an exact distance, angle or size, for example `R` `Z` `90` |
| left button or `Enter` | keep it |
| right button or `Esc` | put it back |

If the mouse suits you better, `T` switches on the gizmo: arrows and rings right on the object.

## 5. Add a new one

`Objects window` → `All classes`: choose a class (`zCVob` for a usual model), find the model with `Visual search` and press `Create Vob`. It appears in front of the camera. If something is selected at that moment, the new vob becomes its child and moves with it, so clear the selection first. `Shift` + `C` makes a duplicate which follows the mouse at once, `Delete` removes it.

## 6. Change the properties

The name, the collision and the rest are in the window of properties. Changes work after the button `Apply`. For a group the window shows the common fields; `<different>` stands where the values are not the same.

## 7. Made a mistake?

`Ctrl` + `Z` undoes, `Ctrl` + `Y` brings back, up to 200 steps. Materials, grass, presets of lights and the cameras of cutscenes are not covered.

## 8. Save

`Ctrl` + `S` writes into the open file at once. For another name or format use `File` → `Save ZEN...`.

## 9. Try it out

`F5` starts the game from the camera, `F6` from the start point. `F5` or `F6` again goes back to the editor. After the game the world is as you have edited it.

## Models, textures and mods

- Put a new model or texture into `_work\Data`, and the editor takes it without a restart. If something in the scene has changed, it offers to refresh the scene.
- The world of a mod can be opened right from its folder, for example `Gothic\MyMod\Worlds`. The folders beside it (`Meshes`, `Textures`, `Anims`) are used too, nothing has to be packed.
- Ready archives of mods are switched on in the settings, section `Mod Profiles`. Gothic Sequel does not have it.

## Keys and language

All keys can be changed in `Settings` → `Keys bindings`. There are two prepared sets: `Old control` (the usual one, described here) and `Alternative control`, closer to Blender. The language is in the menu `Language`.
