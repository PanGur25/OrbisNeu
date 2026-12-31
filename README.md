<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/orbisneu-logo-dark.svg">
    <img src="docs/images/orbisneu-logo-light.svg" alt="OrbisNeu" width="720">
  </picture>
</p>

<p align="center"><b>A modernized world editor for Gothic.</b></p>

<p align="center"><b>English</b> · <a href="README.uk.md">Українська</a></p>

## About

**OrbisNeu** is an independent project dedicated to the modernization and further development of a world editor for the Gothic game series.

The project is based on the original **Spacer.NET** codebase and its underlying architecture. Spacer.NET was originally developed as an alternative to the classic Spacer editor, providing tools for working with `.ZEN` world files and a more convenient environment for level design and object placement (vobbing).

Spacer.NET serves as the technical foundation of OrbisNeu. At the same time, the project follows its own development direction, focusing on modernizing the editor, improving its architecture, and expanding its capabilities.

The goal is not simply to preserve existing functionality, but to take the editor into a new stage of development.

## Project Goals

The development of OrbisNeu focuses on several key areas:

- **Interface modernization** — creating a more flexible and contemporary workspace, improving window management and overall usability.
- **Improved level design tools** — providing more convenient object selection, positioning, manipulation, and transformation.
- **Gizmo-based editing** — introducing visual tools for precise object manipulation directly within the editor viewport.
- **Extended game compatibility** — expanding support for different versions of the Gothic engine, including Gothic Sequel.
- **Technical modernization** — improving the rendering pipeline, internal architecture, and communication between editor components.

## Features

- Editing of worlds of **Gothic 1**, **Gothic Sequel** and **Gothic 2: Night of the Raven**.
- Gizmo: moving and rotating objects and waypoints with the mouse, see [Moving objects](#moving-objects).
- Moving with the key `G` and turning with `R`, as in Blender: along or around an axis, in a plane, with snapping to the surface.
- Undo and redo of the last 200 steps, duplicating with `Shift` + `C`, a small compass with the axes of the world (switched on in the settings).
- Playing in the world that is being edited, with people, dialogues, quests and the bag, see [Playing in the editor](#playing-in-the-editor).
- New and changed models and textures come to the open scene without a restart, see [Resources while you work](#resources-while-you-work).
- Worlds of mods with their own scripts, dialogues and plugins, see [Mods](#mods).
- Group selection: a box with the left button or `Shift` and clicks, then `G`, `R` or the gizmo for all of them, see [Selecting several objects](#selecting-several-objects).
- Saving with `Ctrl` + `S` into the open file. The names of the presets which objects were made from (`presetName`) stay in the world.
- Hiding of grass and bushes with one button. Every game has its own list of plants.
- Search with conversion of objects to another class, and a report on errors in the world.
- Works with the DirectX 11 renderer [GD3D11](https://github.com/kirides/GD3D11) without any changes in it.
- Interface in Ukrainian, English, German, Polish and Czech.

## Installation

A short guide to the editor and what is new in it: [GUIDE.md](docs/GUIDE.md).

The game needs Union 1.0l or newer. Copy the files into the folder of the game:

| Game | Files | Folder |
| --- | --- | --- |
| Gothic 1, Gothic 2 | `OrbisNeu.mod` | `Data\ModVDF` |
| | `orbisneu.ini`, `OrbisNeu.ico` | `System` |
| Gothic Sequel | `OrbisNeu.exe`, `OrbisNeu_Union.dll`, `OrbisNeu_Interface.dll`, `ORBISNEU.PATCH`, `OrbisNeu_Splash.bmp`, `orbisneu.ini` | `system` |
| | `OrbisNeu.vdf` | `Data` |

- **Gothic 1 and 2:** start `GothicStarter.exe` and choose OrbisNeu. There is no separate program for them.
- **Gothic Sequel:** start `OrbisNeu.exe`. Do not put the DLLs into `system\Autorun`, or the editor will also start in the normal game.
- **What `OrbisNeu.exe` is for:** Gothic Sequel has no mod starter, so this small program does its work: it starts the game
  with the editor inside. It is not the editor itself and does nothing without the game and the DLLs beside it. The old
  `SpaceNet.exe` was the same kind of program and is not needed any more.
- The gamepad plugin `ZGAMEPAD.DLL` crashes the editor, so it is switched off while the editor works. The game itself keeps it.
  The list of such plugins is the line `PLUGINS.IgnoreList` in `orbisneu.ini`.

<details>
<summary>Updating from SpaceNet 1.62</summary>

Remove its files: `Data\SpaceNet.vdf` and in `system` `SpaceNet.exe`, `SpaceNet_Union.dll`, `SpaceNet_Interface.dll`,
`SPACENET.PATCH`. The settings of Gothic 1 and 2 were in `spacer_net.ini`, now they are in `orbisneu.ini`: to keep the
old ones, copy the lines below `[OVERRIDES_SP]`.

</details>

The editor takes files from `_work` first and only the missing ones from the `*.vdf` archives.

## Moving objects

`X` and `Y` lie along the ground, `Z` looks up, as in Blender. The engine itself calls the height `Y`, and so do the files of the
worlds and the coordinates in the properties.

| Key | Action |
| --- | --- |
| `T` | show or hide the gizmo; the same as its button on the toolbar |
| `1`, `2` | the gizmo moves or rotates |
| `Shift` with the gizmo, `G`, `R` or the size | slower, for exact work: moving twenty times, turning ten times |
| `G` | the selected object follows the mouse |
| `G`, then `X`, `Y` or `Z` | only along this axis. The same key again: the axis of the object itself, once more: no axis |
| `G`, then `Shift` + `X`, `Y` or `Z` | along the two other axes |
| `R` | the selected object turns with the mouse around the view; a ring shows the angle, a line leads to the cursor |
| `R`, then `X`, `Y` or `Z` | only around this axis, the same key again works as with `G` |
| `R`, then `Shift` + `X`, `Y` or `Z` | around the two other axes |
| `R` with a zone or a trigger | by right angles, around the vertical axis at first: the engine cannot turn their boxes otherwise |
| `G`, then `Shift` + `S` | snapping: the object stands with its bottom on the surface and turns with it, also on walls. It resets the chosen axis; choosing an axis switches snapping off |
| `G` or `R`, an axis, then a number | the exact distance or angle, for example `R` `Z` `90`; `-` changes the sign, `Tab` goes to the next axis, `Backspace` deletes |
| `F` (alternative: `S`) | the size of decals, lights, sounds, zones and triggers; with the mouse or with numbers: one for all sides, or one for each, `Tab` goes to the next. `X`, `Y` or `Z`: only along this axis. A light has only one size |
| left button or `Enter` | keep the new place |
| right button or `Esc` | put the object back |
| `Ctrl` + `Z`, `Ctrl` + `Y` | takes the last change back, makes it again |
| `Ctrl` + `S` | saves the world into the open file at once, without questions |
| `Ctrl` + `C`, `Ctrl` + `V`, `Ctrl` + `K` | copy, insert, cut: the inserted object gets the selected one as its parent |

For the other keys there are two prepared sets. The buttons `Old control` and `Alternative control` in the window of the keys write a set
over the present keys. After that every key can be changed as usual, and the change is saved. A new installation begins with the old control:

| Action | Old control | Alternative control |
| --- | --- | --- |
| move forward, back, to the left, to the right | `W`, `S`, `A`, `D` or number pad `8`, `2`, `4`, `6` | number pad `8`, `2`, `4`, `6` or `Home`, `End`, `Delete`, `Page Down` |
| move up, down; with the right button held: the camera | `Space`, `X` | `E`, `Q` |
| turn around the vertical axis | `Q`, `E` or number pad `7`, `9` | number pad `7`, `9` or `Insert`, `Page Up` |
| after `2`: turn around `X`; `1` goes back to moving | `W`, `S` or number pad `4`, `6` | number pad `4`, `6` or `Delete`, `Page Down` |
| after `2`: turn around `Y` | `A`, `D` or number pad `8`, `2` | number pad `8`, `2` or `Home`, `End` |
| remove the object | `Delete` | `X` |
| a copy at the same place, under the same parent. It follows the mouse at once, as with `G`; `Esc` leaves it where the original is | `Shift` + `C` | `Shift` + `D` |
| the size | `F` | `S` |

`G` and `R` show the axes in use as lines, and the cursor goes through the edge of the scene to the other side. The keys for moving work together with the gizmo; an option in the settings of the vobs switches them off while the gizmo is on.
All these keys can be changed in the settings of the keys. `Y` and `Z` are the keys with these letters, also on a German keyboard.

`Ctrl` + `Z` takes back up to 200 steps: creating, removing, moving, turning, sizes, boxes, properties, parents, ways of the waynet and
the changes of a group. It does not cover materials, grass, presets of lights and the cameras of cutscenes. Opening another world
clears the list.

## Selecting several objects

| Input | Action |
| --- | --- |
| left button, held and pulled | a box: what is inside becomes the group. An empty box clears the selection |
| click | the object which is drawn under the cursor. Through a wide gap between leaves or a hole of a grate the click takes a thing which stands close behind; if there is the ground, the sky, a rock or a wall, it takes the plant or the grate itself |
| `Ctrl` + click | takes by the box around the object: for thin and small ones, and for those without a model |
| `Shift` + click | adds the object to the group, a second click takes it out |
| `Shift` + box, `Alt` + box | adds to the group, takes out of it |
| `Ctrl` + box | also takes what is hidden behind walls and other objects |
| right button or `Esc` while pulling | drops the box |
| `Shift` + `L` | selects all objects with the same model |
| `Ctrl` + `L` | selects the object together with its children |
| `H`, `Ctrl` + `H` | hides the selection, shows everything again. Only the view changes, nothing of it is saved into the world |

The group moves with `G`, `R`, the gizmo and the keys for moving, and it is copied, cut, inserted and removed like a single object.
One change of a group is one step of `Ctrl` + `Z`. The same actions are in the menu `Group`, and there the group can also be
aligned along one axis to the active object. Which kinds of objects the box takes, and whether the middle of an object, a part of
it or the whole object has to be inside, is chosen in the settings of the vobs, section `Selection box`. The model itself counts,
not the box around it, so an empty corner beside a model takes nothing.

The window of properties shows what all the objects of the group have. Where their values are not the same it says `<different>`.
`Apply` writes only what you have changed, into all of them. A new place moves the group as one.

If exactly one waypoint is selected, `Shift` + click on another one marks the second point of a way, as before.

## Playing in the editor

This mode is for trying the world out. The world stays as it was edited: after the game all objects are back in their places.

| Key | Action |
| --- | --- |
| `F5` | play from the camera |
| `F6` | play from the start point of the world |
| `Esc` | skip a line of a dialogue; close the bag, a book, the log; if nothing is open, back to the editor |
| `F5` or `F6` | back to the editor at once |

- Both commands are also in the menu `World`.
- People, monsters, dialogues, quests, statistics and the bag work as in the game. Saving, loading and going to another world do not.
- The waynet and the helper objects are hidden during the game and come back after it.
- People appear only if the scripts have a startup for the world. Without the file of the lines (`OU.BIN` or `OU.CSL` in
  `_work\data\scripts\content\CUTSCENE`) there are no subtitles and dialogue; the editor tells about it when a world is loaded.

## Resources while you work

- A new file in `_work\Data` is in the list of the models at once.
- If a file which the scene uses has changed, the editor asks whether to refresh the scene. Unsaved changes stay.
- A mod does not have to be packed. Put its folder into the folder of the game, for example `Gothic\MyMod` with `Worlds`,
  `Meshes`, `Textures`, `Anims` inside, and open the world from there. These files go first, then the ones of the game, then
  the archives.
- These folders can also be put there, or taken away, while the world is open.
- If the name of a folder has a mistake, the editor still finds it and asks to rename it.
- Models which are not found keep their names in the saved world.

## Mods

A world of a mod needs the scripts of this mod: without them there are no people and no dialogues in it.

1. Open the settings, section `Mod Profiles`, and press `Add...`. An archive from another folder is copied into `Data\ModVDF`.
2. Leave the check mark on the mods which have to work. A mod often has several archives: the world, the scripts, the plugins.
3. The missing models and textures come to the open world, and unsaved changes stay in it. If the scene has to change,
   the editor asks first.
4. The scripts of the mod work after another world is opened, or this one again. Save your changes before: the world is read
   from its file.

`New folder` puts archives together: move them into it with the mouse, and one check mark switches them all.

- If a file is in several archives, the newer archive wins, as in the game.
- Loaded mods may conflict with each other. Use them at your own risk.
- If the scripts do not fit the loaded world, the editor tells about it: connect the archive of the mod.
- Worlds are opened from the disk, so a `.zen` which lies only in the archive has to be unpacked into `_work\DATA\Worlds`.
- A plugin of a mod works in the editor as in the game, and what it changes in the world can be saved into the `.zen`.
  `zCheckpoints` of Shirtakkiha, for example, changes the group, the transparency and the animation of some materials. To
  keep the original materials, take the check mark off such a plugin before you edit and save a world.
- Compressed archives and mods with plugins are switched on or off completely only after a restart of the editor.
- The settings from the `.ini` file of the mod are not used. From compressed archives the editor does not take plugins and
  files which are also in the archives of the game.

## Technical Foundation

The original Spacer.NET architecture consists of two main components:

- **SpacerNET_Interface** — a C# front-end responsible for the editor interface and interaction with the game.
- **SpacerNET_Union** — a C++ back-end plugin built using the Union SDK. It integrates editor functionality into the game and provides communication between the game and the interface.

OrbisNeu builds upon these components while developing its own implementation and extending the capabilities of the original editor:

- **OrbisNeu_Union**, this repository — the editor itself (C++), its models and textures, and the launcher for Gothic Sequel.
- **[OrbisNeu_Interface](https://github.com/PanGur25/OrbisNeu_Interface)** — the windows of the editor (C#). It is temporary: OrbisNeu will move to a new interface of its own.

How to build the editor and what lies in which folder: [docs/BUILD.md](docs/BUILD.md). The list of changes: [CHANGELOG.md](CHANGELOG.md).

Original repositories:
- [SpacerNET_Interface](https://github.com/postm1/SpacerNET_Interface)
- [SpacerNET_Union](https://github.com/postm1/SpacerNET_Union)

## Acknowledgements

OrbisNeu builds upon the work of many people who contributed to the creation and development of the original Spacer.NET.

Special thanks to the original author and development team:

- **LikerGothic** — original project author.
- **Patrix**
- **Haart**
- **Saturas**
- **Gratt**
- **Jr13San**

I would also like to thank everyone who contributed to testing and development, including **Adept**.

I would also like to acknowledge the contributors to the open-source Spacer.NET repositories:

- [proxin (@postm1)](https://github.com/postm1)
- [Robert Kowalski (@Bezimienny111)](https://github.com/Bezimienny111)
- [Patrix (@Patrix9999)](https://github.com/Patrix9999)
- [bogu (@bogu9821)](https://github.com/bogu9821)
- [Till Rathmann (@tillrathmann)](https://github.com/tillrathmann)
- [Arkhan (@DamianQualshy)](https://github.com/DamianQualshy)
- [cpt_alex (@cptalex97)](https://github.com/cptalex97)

Their work, contributions, and experience helped establish the foundation upon which OrbisNeu is being developed today.

Original project resources:
- [Spacer.NET — GitHub: Union backend](https://github.com/postm1/SpacerNET_Union)
- [Spacer.NET — GitHub: Interface](https://github.com/postm1/SpacerNET_Interface)

## Project Origins and Authorship

I would also like to clarify one aspect concerning the origins of OrbisNeu and how authorship is represented within the project.

OrbisNeu is being developed as a new, independent project with its own name, structure, identity, and development direction. Its development involves creating a new build from a clean slate, without retaining Spacer.NET's previous presentation as a finished product.

For this reason, references to previous developers, legacy names, and other original editor identifiers may be absent from the compiled application. This is not an attempt to erase Spacer.NET's history or deny the contributions of those who worked on it.

I have absolutely no intention of claiming someone else's work as my own or presenting the achievements of previous developers as my own. Their contributions are acknowledged, and the origins of the project's technical foundation are openly documented above.

At the same time, I want to clearly distinguish the work that came before from my own contributions. My authorship applies to the changes, decisions, tools, new features, and modernization efforts that I develop as part of OrbisNeu.

**I do not claim authorship of what was created before me. I simply want to be able to call my own the work that I have done myself.**

OrbisNeu represents a new stage of development, one that I take responsibility for and intend to continue developing independently.

## License

OrbisNeu is distributed under the **MIT License**, like the original Spacer.NET codebase it incorporates. The original copyright notice is retained:

```text
Copyright (c) 2023 Liker
Copyright (c) 2026 PanGur
```

See [LICENSE.md](LICENSE.md) for the full license text.

### Third-party components

These parts are not covered by the MIT License of OrbisNeu and keep their own terms:

| Component | Used for | License |
| --- | --- | --- |
| [Winzigizmo](libs/winzigizmo) by PanGur, based on [tinygizmo](https://github.com/ddiakopoulos/tinygizmo) by Dimitri Diakopoulos | gizmo | [Unlicense or Boost Software License 1.0](libs/winzigizmo/LICENSE), at your choice |
| Gothic API and Union SDK by Gratt and the Union Team | `code/ZenGin`, `libs/vdfs` | terms of the Union Team |
| [DllExport](https://github.com/3F/DllExport) by Robert Giesecke and Denis Kuzmin | build of OrbisNeu_Interface | MIT |

GD3D11 is a separate project under its own license and is not included here. Gothic is a trademark of its respective owner;
OrbisNeu is an unofficial fan project, and the game itself is needed to use it.
