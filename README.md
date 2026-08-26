# startingExperiments

A Geometry Dash practice-mode toolkit built with [Geode](https://geode-sdk.org/).
It adds an options panel to the practice pause menu that lets you jump to any point
in a level with the player state you want, and stops attempt counts from carrying
over out of practice.

<img src="logo.png" width="150" alt="the mod's logo" />

## What it does

### Teleport to any point in a level

Practising a section at 85% normally means playing the first 84% to get there.
This mod lets you skip straight to it.

Pause anywhere in practice mode and press **Options** to open the panel:

| Control | What it does |
|---|---|
| **Percent** | How far through the level to land, `0`–`100%` |
| **Height** | Vertical position to drop in at |
| **Mode** | Cube, Ship, Ball, UFO, Wave, Robot, Spider, Swing |
| **Speed** | `0.5x`, `1x`, `2x`, `3x`, `4x` |
| **Size** | Normal or Mini |

Tap the gamemode icon to open a grid and pick from all eight modes at once.

Mode, Speed, and Size each have a **Default** setting, which leaves that property
alone rather than forcing a value. So you can drop into 85% as a mini ship without
having to also specify a speed.

Press **Teleport** to jump. The panel closes and the camera follows you to the new
position.

### Attempt counter resets leaving practice

Vanilla Geometry Dash carries your attempt count through a practice session, so
switching back to a normal run resumes from whatever number you were on. This mod
zeroes the session counter when you leave practice mode, so a fresh run starts at
attempt 1.

Your lifetime attempt total on the level is untouched — only the in-run counter is
affected.

## Requirements

- Geometry Dash **2.2074**
- [Geode](https://geode-sdk.org/install/) **4.8.0**
- [`geode.node-ids`](https://geode-sdk.org/mods/geode.node-ids) `>= v1.20.0`
  (resolved automatically at build time)

## Installing

Grab the `.geode` file from a release and install it:

```sh
geode package install startingExperiments.geode
```

Or drop it straight into `<Geometry Dash>/geode/mods/`.

## Building from source

You'll need the [Geode CLI](https://github.com/geode-sdk/cli), the Geode SDK, and
a C++20 toolchain (MSVC on Windows).

```sh
git clone https://github.com/RChang06/GeometryDashPracticeMod.git
cd GeometryDashPracticeMod
geode build
```

Then launch the game:

```sh
geode run
```

### Troubleshooting

**Every Geometry Dash symbol fails to link.** The SDK ships without the GD import
library. Fetch it:

```sh
geode sdk install-binaries
```

**Codegen fails on `CCSpriteBatchNode::manualSortAllChildren` being protected.**
Geode SDK 4.8.0 pulls bindings from `main` unpinned, and `main` has moved past
what 4.8.0's cocos headers expose. Point the build at a bindings checkout from
before the break:

```sh
git clone https://github.com/geode-sdk/bindings.git
cd bindings && git checkout f0cc84a3 && cd ..

geode build -- -DGEODE_BINDINGS_REPO_PATH=/absolute/path/to/bindings
```

Setting `GEODE_BINDINGS_REPO_PATH` as an environment variable makes it stick
across fresh configures.

**CMake can't create the "Visual Studio 17 2022" generator.** You're likely on a
MSYS2 or MinGW build of CMake that can't drive the MSVC generator. Use the one
bundled with Visual Studio, under
`Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin`.

## Project structure

```
src/
  main.cpp                      Mod entry point
  core/
    PlayerState.cpp/.hpp        Gamemode, speed and size overrides
    Teleport.cpp/.hpp           Position jump and camera reset
  hooks/
    PauseLayerHook.cpp          Injects the Options button in practice mode
    PlayLayerHook.cpp           Attempt counter reset
  ui/
    PracticeOptionsLayer.cpp    The options panel
    ModeGrid.cpp/.hpp           Gamemode picker grid
  util/
    PracticeUtils.cpp/.hpp      Pause menu helpers
```

## Notes and limitations

Teleporting sets your position directly rather than simulating the level up to
that point. Triggers between the start and your landing spot never fire, so
background and ground colours stay at their starting values, moving platforms sit
where they began, and portals you skipped past don't apply. The Mode, Speed, and
Size controls exist to compensate for that last one by hand.

Windows only in practice. `mod.json` declares the other platforms, but the mod
hasn't been built or tested against them.

## Resources

* [Geode SDK Documentation](https://docs.geode-sdk.org/)
* [Geode SDK Source Code](https://github.com/geode-sdk/geode/)
* [Geode CLI](https://github.com/geode-sdk/cli)
* [Bindings](https://github.com/geode-sdk/bindings/)
* [Dev Tools](https://github.com/geode-sdk/DevTools)
