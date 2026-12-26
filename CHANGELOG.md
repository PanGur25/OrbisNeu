# Changelog

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), the numbers follow
[Semantic Versioning](https://semver.org/). The list covers both repositories, OrbisNeu_Union and OrbisNeu_Interface.

## [2.1.0] - 2026-12-26

### Added

- An option in the settings of the vobs: the keys do not move or rotate the vob while the gizmo is on. It is off at first;
  the gizmo itself and the modes `G` and `R` work as before.
- `Mod Profiles`: the button `Refresh the world` reads the mods, the scripts and the open world again from the files. The
  camera stays where it was; if there are unsaved changes, the editor asks first.

### Changed

- Mods are switched on and off without a restart of the editor: a changed list works when another world is opened or the
  current one is refreshed. Compressed archives and mods with plugins still need a restart, the editor tells about it.

### Fixed

- `Mod Profiles` in the list of the settings led to the section above it.
- The progress window came late, or not at all, when a world was opened while another one was loaded: it now opens before
  the old list of objects is emptied. The same for meshes, merging, compiling and macros which load a world.
- After several meshes were loaded at once, the time of the last one was shown as the time of all.

## [2.0.0] - 2026-12-26 - Bring Back My Soul

SpaceNet is now OrbisNeu.

### Added

- Updates of SpacerNET up to 2026-12-17:
  - a menu with all objects under the cursor when they overlap;
  - conversion of objects to another class in the search window;
  - a warning about objects that are nested too deep;
  - two filters of the group selection: only `zCVob`, and `zCVob` together with `oCMOB`;
  - faster removal of many objects.
- New logo, icon and splash screen.
- DirectX 11: the editor finds the renderer GD3D11 and makes it use its build for editors, although the ini has another name.
- The build takes the compiled models and textures from `res` and packs them for each game; it stops if a model has
  the format of another game.
- Gothic Sequel gets its own `orbisneu.ini` with the settings.
- Playing in the editor: `F5` from the camera, `F6` from the start point, both also in the menu `World`. The
  scripts of the world run, with people, dialogues, quests, statistics and the bag. `Esc` skips a line
  of a dialogue or closes an open window first; when there is nothing to close, it leads back to the editor, as `F5` does
  at any moment. The world is as it was edited. Saving, loading and going to another world are switched off in this mode.
- A message at the start of the game if the scripts have no startup for the world, and one while a world is loading if
  the file of the dialogue lines (`OU`) is missing.
- Mods: the section `Mod Profiles` in the settings has a list of `.mod` archives with check marks and the buttons to add
  and to remove. The editor connects the marked ones at its next start: worlds, scripts, dialogue lines, models, textures
  and the plugins of the mod. If a plugin is missing, its functions in the scripts do nothing instead of breaking the game off.
- **Gothic 1 and 2:** a warning when the scripts do not fit the loaded world, with the names which they do not know.
- Gothic Sequel shows the splash screen of the editor.
- The gamepad plugin `ZGAMEPAD.DLL`, which crashes the editor, is switched off in all games while the editor works, even
  if `orbisneu.ini` is an old one.
- Moving with the key `G`, as in Blender: `X`, `Y`, `Z` choose an axis, with `Shift` they exclude it, lines show the axes
  in use, `Shift+S` makes the object stand on the surface with its bottom, also on walls. Left button or `Enter` keeps the new place,
  right button or `Esc` returns the object.
- Turning with the key `R`: freely around the view, or with `X`, `Y`, `Z` around an axis, with `Shift` around the two others.
- In the modes `G` and `R` and with the gizmo the cursor goes through the edge of the scene to the other side, and the
  object keeps its place.
- The key `T` shows and hides the gizmo; its button has its own icon.
- `Shift` slows the gizmo and the modes `G` and `R` down for exact work. A full circle is possible with it too.

### Changed

- Loading, saving, merging and compiling a world, compiling the light, loading a mesh, converting textures and starting
  the game show a small window with a progress bar at the bottom right. The bar fills as the work goes on, and a click on
  the editor meanwhile no longer makes it hang.
- The new keys are in the window of the key settings, and `Special functions` is above `Camera` in the menu `World`.
- The keys for moving and rotating work while the gizmo is on.
- **Gothic 1 and 2:** the editor is a mod again and is started through `GothicStarter.exe`. The own launcher is only
  for Gothic Sequel.
- **Names of the files:** `OrbisNeu.mod` or `OrbisNeu.vdf`, `OrbisNeu_Union.dll`, `OrbisNeu_Interface.dll`,
  `ORBISNEU.PATCH`, and `orbisneu.ini` instead of `spacer_net.ini`. See "Updating from SpaceNet 1.62" in the README.
- The gizmo works on [Winzigizmo](libs/winzigizmo) 1.1.0.
- The archive has only compiled models, without `*.3DS`. Gothic 1 and Sequel got them in their own format, so the engine
  no longer compiles them into `_work` on the first start.
- The sources are in `code\src`, next to the headers of the engine in `code\ZenGin`, and are sorted into folders by
  topic. Large files are split. One `build.cmd` builds all games.

### Fixed

- The message that a world was loaded from an archive came up also when the file was taken from `_work`.
- **All games:** a compiled world lost some of its textures while loading, because the old `*.3DS` files of the level
  objects changed its materials, and the wrong textures and colors were saved into the ZEN. A ZEN that was saved this
  way keeps them: take the original file.
- **All games:** a compiled world got textures and other properties from the material library (`*.pml`) if both have a
  material with the same name. Now the world keeps its own ones and the library keeps its own. A world that is compiled
  again takes them from the library and from the `*.3DS` files.
- The editor did not answer for a long time, with an empty bar, while a compiled world was being saved ("Save ZEN").
- DirectX 11: the helper objects were black in Gothic 1 and Sequel, and some of them in Gothic 2.
- DirectX 11: the button of the helper objects did not hide them.
- The start point stayed visible in all games when the helper objects were hidden.
- Clicks in the scene could be lost after `Alt`, or after a menu was closed with `Esc`.
- The mod starter stays minimised and locked until the editor is closed, as with a mod.
- The camera did not turn far enough or at all when the resolution in the ini of the game was not the one of the monitor.
- The camera jumped to its old direction on the first turn after loading another world.
- Videos of the game are not played at the start even if the engine patch has not been applied.
- Crash on removing objects when the list of objects had moved the selection to the folder of a class.
- Crash on compiling the light several times, in all games and with every renderer. The engine never released the
  textures of old light maps, and its table of textures got full.
- DirectX 11: the light maps of a saved world were noise, because the renderer can't give back the pixels of a texture.
  The editor keeps them itself, and the result is the same as with DirectX 7.

### Removed

- The option `bBlockPlayerUseMobInter`: in the game mode the hero can use everything.

## [1.62] - 2026-12-17

The last version with the name SpaceNet.
