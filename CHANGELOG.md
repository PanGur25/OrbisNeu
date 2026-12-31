# Changelog

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), the numbers follow
[Semantic Versioning](https://semver.org/). The list covers both repositories, OrbisNeu_Union and OrbisNeu_Interface.

## [2.5.0] - 2026-12-31 - TIMELINE

### Added

- Two prepared sets of keys, with a button for each in the window of the keys: `Old control` and `Alternative control`. A button
  writes its keys over the present ones, and each of them can be changed afterwards. It touches only the keys which differ in
  the two sets, undo and redo stay as they are.
- `R` shows a ring around the object with the angle, and a line from the object to the cursor.
- A new selection of several objects, without a mode to be switched on. Pull a box with the left button: `Shift` adds, `Alt`
  takes out, `Ctrl` also takes what is covered by walls or other objects. `Shift` + click adds one object or takes it out.
  `G`, `R`, the gizmo, the keys, duplicating, copying, cutting and removing work with the whole group, and each is one step of
  `Ctrl` + `Z`.
- The menu `Group` and keys: select all of the same kind (`Shift` + `L`), select with the children (`Ctrl` + `L`), hide the
  selection (`H`), show everything (`Ctrl` + `H`), align the group along an axis.
- The window of properties works with the whole group: it shows what all the selected objects have, `<different>` stands where
  their values are not the same, and `Apply` writes what has been changed into all of them. The rest of each object stays its
  own. A new place moves the group as one. It is one step of `Ctrl` + `Z`.
- Settings of the vobs, section `Selection box`: which kinds of objects the box takes, and what has to be inside of it. The
  model itself counts, not the box around it.
- `Ctrl` + `S` saves the world into the open file, in its own format, without questions and windows.

### Changed

- The old control is the usual one again: `Delete` removes, `W`, `A`, `S`, `D`, `Q`, `E`, `Space` and `X` move and turn, `F`
  changes the size. The number pad moves and turns as well, `Shift` + `C` duplicates, `Ctrl` + `K` cuts. The keys of 2.4.0
  are the alternative control. A key which the user has chosen stays.
- `Z` looks up and `Y` lies along the ground, as in Blender: for the keys after `G`, `R` and `S`, typed numbers, labels, the
  gizmo, the compass and the lines on the selected object. `X` is red, `Y` green, `Z` blue, and a
  positive angle goes counterclockwise when one looks from above. The worlds and the coordinates in the properties are still
  those of the engine, where `Y` is the height.
- A click goes by what is really drawn. Through a wide gap between leaves or a hole of a grate it takes a thing which stands
  close behind. If the ground, the sky, a rock or a wall is there, or the leaves are close to the cursor, it takes the plant
  itself. A wall is not chosen from its invisible side. Trunks and leaves without collision
  and animated models with a skin, which a click went through, can be chosen now. `Ctrl` + click still takes by the box
  around an object.

### Fixed

- `Ctrl` + `Z` and `Ctrl` + `Y` worked only once while `Ctrl` was held.
- Turning with `R` or a ring of the gizmo felt broken after the cursor had gone through the edge of the scene. The cursor
  leads the object from its new place now, the direction and the speed stay as expected, and close to the object the turn
  does not jump.
- The coloured sides of the last selected zone, sound or trigger, the frames of a group and other helpers of the editor
  stayed visible in the game inside the editor. After the game the same object is selected again.
- Changed keys were written into `orbisneu.ini` only when the editor was closed, so a crash lost them.
- Saving an uncompiled copy of the world changed the name of the open file.
- The dark theme left light parts: the tabs and their frame, the arrows of lists and number fields, check boxes, sliders, the
  frames of text fields, some labels and the icon of the gizmo. Messages in the information window were black on black. The
  theme changes at once, without a restart, and leaves nothing dark when it is switched off.
- `G`, `R` and `S` did not follow the mouse while the object was behind the camera.
- A held key was forgotten after an object had been selected: `Shift`, `Ctrl`, `Alt` and the keys which move the camera or the
  object had to be pressed again.
- With the classic renderer an object whose place was typed in the properties jumped back when its parent was moved afterwards.
- Gothic Sequel was treated as Gothic 2 in several places:
  - The editor of effects ended with the error `Value is not TINT` as soon as an effect was chosen.
  - `No LOD` was missing in the window for compiling the world, though the Sequel has levels of detail like Gothic 1.
  - The catalog and the grass tool offered fields which only Gothic 2 has: `visualAniMode`, its strength and
    `vobFarClipZScale`. The grass tool hides them in Gothic 1 as well.
  - The check of texture coordinates skips both transparent textures of the Sequel.
- Hiding grass and bushes in Gothic 1 and the Sequel knew almost only the models of Gothic 2. Both have a list of their own
  plants now, and the grass tool starts with one of them. A saved name of the old Gothic 2 model is replaced.
- Saving a world erased the names of the presets its objects were made from (`presetName`): the engine reads
  them and forgets them at once. The editor keeps them now.
- The editor starts only with version 1.12f of Gothic Sequel and says so with any other.
- Several classes of the engine of Gothic Sequel (files, renderer, progress bar, network, movement) had a wrong size or
  order in the memory. They were compared with the program and corrected.

### Removed

- The old group mode: its button, its window with the filter and the numbers, and the selection of several lines in the tree of
  the objects. To give a group another parent, cut it with `Ctrl` + `K` and insert it with `Ctrl` + `V` on the new parent.

## [2.4.0] - 2026-12-30

### Added

- `Ctrl` + `Z` and `Ctrl` + `Y`: undo and redo for up to 200 steps. They cover creating, removing, moving, turning, sizes,
  boxes, properties, parents, the ways of the waynet, converting and the changes of a group. Materials, grass, presets of
  lights and the cameras of cutscenes are not covered.
- `Shift` + `D`: a copy of the object at the same place and under the same parent, which follows the mouse at once. `X`, `Y`
  and `Z` choose an axis as with `G`.
- `S`: a sound can have its own size along every axis, with `X`, `Y`, `Z` or with three numbers. The engine then uses its
  other form, an ellipsoid. One number for all sides makes a ball, as before.
- `R` turns zones and triggers, by right angles: the engine knows only their boxes, and these always lie along the axes of
  the world. It begins with the vertical axis, `X`, `Y` and `Z` choose another one.
- `Mod Profiles`: the carried line goes with the mouse, its old place is pale, and the new place is marked: a line between
  the others or a filled folder.

### Changed

- New keys, closer to Blender. A key which the user has chosen stays.
  - `S` changes the size instead of `F`, `X` removes instead of `Delete`, `Ctrl` + `K` cuts instead of
    `Ctrl` + `Z` (in a group instead of `Ctrl` + `X`).
  - The number pad moves and turns an object instead of `W`, `A`, `S`, `D`, `Q`, `E`. The keys over the arrows do the same.
  - `E` and `Q` move an object, and with the right button the camera, up and down instead of `Space` and `X`.
  - `Y` and `Z` are the keys with these letters, also on German and Czech keyboards.
- The axes of the world are a small compass at the top right. They are switched on in the settings, not on the toolbar.
- The turn of the mouse wheel with the right button held moves the camera half as far.
- `Shift` with the gizmo, `G`, `R` or `S` is twice as slow as before.
- The light around the camera is zero in every opened world. The engine began with 7000, so the scene was lighter than in the
  game. The keys which change it work as before.
- The box around a selected particle effect goes with it and changes its size smoothly. Particles which stayed at the old
  place do not stretch it any more.

### Removed

- `Mod Profiles`: the button `Refresh the world`. New files come to the scene by themselves, and the scripts are read when
  the world is opened again.

### Fixed

- Clicks and keys went through the settings window of the DX11 renderer (`F11`) into the scene.
- The tips of the toolbar were in the wrong place.
- The whole screen got slow, down to a few frames a second, while the settings window was dragged with a fast mouse. The
  windows of the editor now move once per frame of the screen.
- A new waypoint set the whole waynet to the ground again and moved waypoints which had been placed on purpose.
- After a test of a world with caves the light of the game stayed around the camera.
- Folders of a mod which were moved to their place as a whole while its world was open were not noticed. The same if there
  were no resources next to the world when it was opened.
- After resources had been changed and the scene had not been refreshed, a world opened again from the menu still had the
  old textures.

## [2.3.0] - 2026-12-30

### Added

- An archive of a mod which was packed anew while the editor works is noticed: its files come to the lists at once, and if
  the scene uses them, the editor asks whether to refresh it.
- The size of a zone, a trigger or a decal can be typed for every side: `F`, a number, `Tab`, the next number. A new zone or
  trigger without a box gets one of a metre.

### Changed

- The size is changed with `F` instead of `Alt` + `S`: `Alt` gave the focus to the menu. A key which the user has chosen
  stays.
- A click chooses a particle effect only where its particles or its middle are, not anywhere in its box. What stands in
  front of the particles goes before the effect.

### Fixed

- Light maps: a polygon smaller than the step of the light map stayed black among lit neighbours.
- Each saving of a world joined the corners of neighbouring polygons which were only similar and lost a part of their
  light and normals. Now only equal corners are joined. Such a world is a little bigger.
- The models of the helpers which belong to the editor were hidden by the old ones from the folder of the game.

## [2.2.1] - 2026-12-30

### Fixed

- The editor crashed at exit when a mod with a plugin which adds its own text variables to the scripts, for example
  zBassMusic, was on and the scripts had been read twice: for a world with a folder of resources next to it, or after
  `Mod Profiles`. The scripts freed the memory of the plugin.
- The list of the mods could be read while another thread was adding a compiled file to it.

### Changed

- `SpacerApp` keeps only the editor itself: windows, settings, the main loop and the selected vob. The rest are components
  of their own next to their code: opening and saving of worlds, compiling, picking with the mouse, creating and removing of
  vobs, their tree, lists, lights, particle effects, properties, the gizmo, the overlay, the DX11 view, the search, movers
  and triggers, waypoints, the area of a vob, respawn, macros and unsaved changes.

## [2.2.0] - 2026-12-30

### Added

- New files are seen while the editor works: a model which was just put into `_work\Data` is in the list and in the search
  at once.
- When models, textures, sounds or animations which the open scene uses have changed, the editor asks whether to refresh
  the scene. Only these files are read again: the world is not reloaded, and unsaved changes stay.
- `Mod Profiles` works on the open world: after a mod is switched on or off the missing models and textures come to the
  scene, and unsaved changes stay. The scripts of the mod work after the world is opened again or refreshed.
- Resources of a mod from its folder, without an archive: if a world lies in the folder of the game beside `_work\Data`, for
  example in `Gothic\MyMod\Worlds`, the folders next to it (`Meshes`, `Textures`, `Anims` and so on) are used too. They go
  before the files of the game and the archives. What the engine compiles out of them is written into the same folder.
- A mistake in the name of such a folder does not stop the editor: `Mehses` is read as `Meshes`, and the information window
  asks to rename it.
- `Mod Profiles`: folders for the archives, also inside each other. Archives and folders are moved with the mouse, and the
  check mark of a folder switches everything in it.
- `G` and `R`: the distance or the angle can be typed as a number, `Tab` goes to the next axis.
- `Alt` + `S` changes the size of objects which have their own size: decals, lights, sounds, zones and triggers. Models are
  left out: the engine does not keep their size in a world, and the body for collisions would not fit.

### Changed

- The check mark of a mod is switched only by a click on its square, not on the whole line.
- The editor no longer asks before saving a world with missing models, because their names are not lost any more.

### Fixed

- A world saved without the archive of its mod lost the names of all models which were not found. The names now stay in
  the vobs.

## [2.1.2] - 2026-12-26

### Fixed

- The camera sometimes turned by a random angle when the right mouse button was pressed: if the button had been released
  while another window had the focus, the next turn was counted from the old place of the cursor.

## [2.1.1] - 2026-12-26

### Fixed

- The camera sometimes jumped far away when the right mouse button was pressed: a turn of the wheel made before, for
  example in the list of objects, was kept and carried out at that moment.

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
