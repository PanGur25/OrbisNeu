# Building OrbisNeu

You need:

- Visual Studio 2022 or its Build Tools with the C++ (x86) tools, and Python 3;
- Union SDK 1.0l with the DirectX 7 SDK. If it is not in `%ALLUSERSPROFILE%\Union\SDK`, create `scripts\local.cmd`
  with the line `set "SDK=<folder that contains Union\v1.0l and DirectX7>"`;
- the repository OrbisNeu_Interface in the same folder as this one, built with its `build.cmd`.
  Another place is set in `scripts\local.cmd`: `set "INTERFACE=<folder of OrbisNeu_Interface>"`.

```bat
build.cmd g1
build.cmd g1a
build.cmd g2a
```

`g1` is Gothic 1, `g1a` is Gothic Sequel, `g2a` is Gothic 2; `build.cmd all` builds all of them. The result is in
`..\Bin\<game>`, in the same folders as in the game, ready to be copied or packed. The models and textures for the game
are taken from `res` and put into the archive by the build itself.

## Folders

| Path | Contents |
| --- | --- |
| `code` | the sources and the Visual Studio project; `Sources.h` is the list of all files of the plugin |
| `code\ZenGin` | headers of the engine from the Union SDK. Changed only for Gothic Sequel (`Gothic_I_Addon`): fields are aligned to 4 bytes as in the program, and `zDisk.h`, `zNet*.h`, `zRndD3d.h` and `zViewProgressbar.h` have the sizes of the program |
| `code\src` | the editor itself, see below |
| `libs\winzigizmo` | [Winzigizmo](../libs/winzigizmo/LICENSE) 1.1.0: math and hit tests of the gizmo |
| `libs\vdfs` | `Vdfs.h` and `Vdfs32g.lib`. Not the ones of the SDK: they have the additional function `vdf_getvolumename` |
| `res` | everything that is not compiled: settings, engine patches, icon, splash screen |
| `res\g1`, `res\g2` | compiled models and textures of the helper objects: `g1` for Gothic 1 and Sequel, `g2` for Gothic 2 |
| `launcher` | `OrbisNeu.exe`: starts Gothic Sequel with the editor inside, because this game has no mod starter. Gothic 1 and 2 don't need it |
| `scripts` | parts of the build |

Inside `code\src`:

| Path | Contents |
| --- | --- |
| `app` | the editor as a program: `loop` main loop, `hooks` functions of the engine that are replaced, `settings` settings and keys (`KeySets` the two prepared sets, old and alternative), start, restart, blocked plugins |
| `core` | general helpers: math, colours, sorting; `axes` the axes as a person sees them, Z up; `utils` text, debug output, access to the engine |
| `files` | files of the disk and of the archives; `local` the folder of a mod next to its world, `live` files which change while the editor works |
| `interop` | exchange with the interface; `exports` has the functions for C#, one file per topic |
| `camera` | camera; `spline` camera flights |
| `vobs\create` | creating and removing |
| `vobs\selection` | `picking` a click, `box` the selection box and its filter, `group` several vobs together, `hiding` vobs which are not shown, `shape` what of a model is really drawn |
| `vobs\transform` | moving and rotating: `input` keys, `gizmo`, `grab` the modes of the keys G, R and S, `scale` the size |
| `vobs\search` | search; `actions` what is done with the found vobs |
| `vobs\hierarchy`, `vobs\items`, `vobs\lights`, `vobs\catalog` | what the names say |
| `history` | undo and redo: `History` the list of the steps, `EditWatch` finds the changes of a vob, `actions` what a step can do |
| `play` | the game inside the editor: start and end, and the state of the world that is put back after it |
| `mods` | the list of mods from the settings, their archives, scripts and plugins |
| `world` | `io` loading and saving, `compile`, `grass` (`PlantModels` the plants of each game), `import3ds` |
| `report` | error report; `vobs` checks of the vobs, one file per topic |
| `materials`, `particles`, `render`, `macros` | what the names say |

## Notes for developers

- The compiled models (`*.MRM`) of Gothic 1 and 2 have different formats, and an engine does not show a model in the
  format of the other one. The build checks it and stops if a file is in the wrong folder.
- `scripts\colours.py` makes a small texture `COLOR_<material>` for each material of the helper models that has only a
  colour: GD3D11 draws a material without a texture black. They are not in `res`, the build makes them from the models.
- `SPLASH.BMP` has to be 24 bit, 750 x 300.
- The hooks are in `code\src\app\hooks`, one file per topic. `HOOK ... AS` works for all engines, `CInvoke` with an address only for one, so such a hook has an address for each game, as in `PresetNameHooks.cpp`.
- `SpacerApp::PluginLoop()` is the main loop.
- The plugin and the interface pass arguments through a stack: `Stack_PushInt`, `Stack_PushString` and so on.
- The changes are listed in [CHANGELOG.md](../CHANGELOG.md).

## DirectX 11

GD3D11 has a special build for editors, and it chooses it only for an ini with the name `spacer_net.ini`. The editor
starts the game once more with a command line that the renderer understands; this happens before the first window.
See `code\src\app\Restart.cpp`. The first process stays without a window and waits for the second one, because the mod
starter watches it. So there are two processes of the game in the task manager.

The renderer can't give back the pixels of a texture, but the engine needs them to join and to save light maps.
`code\src\render\Dx11Lightmaps.cpp` keeps a copy of them.

## Videos

`ORBISNEU.PATCH` removes the logos at the start of the game. If the patch is not applied, `VideoHooks.cpp` still keeps
all videos away until the game mode of the editor is on.

## Progress window

Put `Progress progress("KEY_OF_THE_TITLE");` at the beginning of long work, the window is open until the end of the
block. `Progress::Percent()` moves the bar, `Progress::Step()` in a long loop keeps the editor from hanging. The code is in
`code\src\app\progress`: `LightProgress.cpp`, `CompileProgress.cpp`, `MeshProgress.cpp` and `SaveProgress.cpp` count the work of the engine. The
window itself is in `App\Progress` of OrbisNeu_Interface and has a thread of its own.

## Blocked plugins

`code\src\app\BlockedPlugins.h` has the list of plugins the editor can't work with. Union reads it from `orbisneu.ini`
before the editor is loaded. If the line is not there, it is written: by the launcher in Gothic Sequel, by the editor,
which then starts the game once more, in Gothic 1 and 2.
