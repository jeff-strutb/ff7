# Final Fantasy VII: the native port

The decompiled game as a native 64-bit program for macOS and iOS (Metal), Linux and Android (Vulkan) and
Windows (Direct3D 12, with Direct3D 11 behind it). Nothing is emulated: no processor, no operating system,
no graphics card. The game's code is compiled by the platform's own compiler, and a thin platform
layer answers what the game asks of a machine.

## Rules

1. **The original game first.** The core is the decompilation's own code. The platform layer
   answers it; it does not change what the game computes.
2. **`src/` and `include/` at the repository's root are never edited for the port.** The core in
   `native/src` and `native/include/game` is made from them by `native/tools/nativize`. A change the
   port needs in one function goes in `native/patch`, never by hand in the made files.
3. **The player's own copy, at build time.** Nothing derived from the game is committed.
   `native/gen` and `build/native` hold what the build takes from `orig/ff7.exe`, the PC game's data
   and the PlayStation discs.
4. **No Win32 in the core's way.** `lib/graphics/dx_*`, `lib/graphics/directx`, `lib/graphics/sw`,
   DirectSound, DirectInput, DirectShow and the registry are replaced at the game's own seams, not
   imitated call by call.
5. Plain C11 for the platform layer (Objective-C where Cocoa and Metal need it). Short comments that
   say what a thing does and why, in plain words.

## Memory model

A pointer in a record is a `ref<T>`: a native pointer's distance from the program's start, in 32 bits
(`include/ref.h` says how and why). So the memory of one run fits another run of the same build, and a quick save
is the game's memory as it is. The game's records, files and pointer arithmetic keep the original's layout, so every
offset the decompilation proved is still right. Locals and parameters are native pointers.

All that the game can point at lies in one 4 GB window: the program, its data, the game thread's
stack and the game's heap (`platform/os/mem.c`). Memory a platform module hands to the game comes
from `ff7_alloc`. Memory it keeps to itself is ordinary `malloc`.

`FF7_REF_CHECK=1` builds with every conversion to a ref checked.

## The parts

| Path | What | Interface |
|---|---|---|
| `tools/nativize/` | makes the core from the decompilation | |
| `tools/datalift.py` | makes `gen/data.*`: the game's data as native objects | `include/data.h` |
| `platform/os/` | heap, C library, files, settings, clock, input | `include/os.h` |
| `platform/gfx/` | the game's driver table over `rdr.h`, and the frame's pacing | `include/gfx.h` |
| `platform/render/{metal,vulkan,d3d,null}/` | the renderers | `render/rdr.h` |
| `platform/audio/` | the PlayStation's sound: its driver and sound chip written anew, music, effects, a film's track | `include/snd.h` |
| `platform/pause/` | the pause menu: `PAUSE.md` | `pause.h` |
| `platform/touch/` | playing by touch: `TOUCH.md` | `touch.h` |
| `platform/text/` | the two languages, and typing a name: `LANGUAGE.md` | `include/language.h`, `ja_field.h`, `typing.h` |
| `platform/movie/` | the PlayStation's films, decoded from the disc's own sectors; `sharp.c` draws every film anew at four times its size, and the renderers enlarge it along its edges with a film's grain (`render/film_shader.h`) | `include/mov.h` |
| `platform/host/` | window, controllers, audio out, files, threads | `host/host.h` |

## Input runahead

On the field and world map, a button change after the game reads input can
start the next update up to one tick early (16.7 ms). The renderer skips
the remaining pictures of the old step and holds the new pose until its
normal deadline. This can briefly make motion less even. Each game update
runs once. Films, the pause menu and scripted checks keep their usual pacing.
Set `FF7_RUNAHEAD=0` before launch to disable it.

## The picture

- Drawn at the drawable's own pixels, whatever the window's size and shape. There is no internal
  resolution.
- **3D fills the window at any shape.** The game's vertical angle is kept and a wide window sees more
  to the sides; a tall window keeps the horizontal angle and sees more above and below. No limit is
  put on the ratio. The game's own culling is widened to the same view.
- **Nothing is made up to fill a window**: no picture is mirrored, repeated or stretched. A wide window shows more of what
  is really there, or the original's own picture larger.
- 2D keeps its shape, 640 x 480 scaled to fit and centred. What the game draws over the whole
  screen (fades, clears, the battle swirl) covers the whole window. The skies of the snowboard and the motorcycle go on
  to its edges, too.
- **A battle's scene goes on under the menu** to the lower edge, in every window, and an effect that filled the original's
  screen fills the window (`gfx_larger`). The original's picture above its menu was 640 by 332, nearly twice as wide as
  high. 36 stages end just outside of it: there a wide window shows the scene through a longer lens
  (`platform/gfx/battle_lens.cpp`), so that what filled the original's width fills the window, and the menu lies over the
  lower part. The others have real ground and sky at the sides and are shown wider. The lens also gets longer where an
  attack takes the camera under the ground.
- **Nothing of the 3D world pops in.** What the game works out for itself (racers, enemies, events, sounds, random rolls)
  goes by the original's distances as before; only what is drawn goes further:
  - **The world map** has all of its ground in memory and draws whatever rises over the horizon
    (`platform/gfx/world_land.cpp`). The original drew the 25 squares around the player, and coasts and mountains came in
    as whole squares. The world stays as round as it was, so land comes up from behind the horizon.
    The snake of the swamp swims on the ground at any distance. It lay in a heap under it until the player came near.
  - The submarine draws the whole floor of the sea, the chocobo race its whole course with all that stands on it and every
    racer. The submarine's enemies are still seen from where the sonar has them.
  - **The snowboard** draws the next 70 pieces of its slope, where the original drew 8 to 20, and the 50 after them ever
    fainter (`platform/gfx/snow_slope.cpp`): the rest would hang in the sky, with no mountain under it. A way that was
    not taken fades after the parting, and so does what lies 10 pieces behind.
  - **The motorcycle chase** draws its road to the end (`platform/gfx/far_road.cpp`), dark against the sky. The original
    laid 80 pieces and put the next one at the far end. The game still steers by its 80.
  - **The coaster** goes by lists of what is seen from each place of the ride. What they bring in the next 60 steps, or have
    taken away in the last 60, is drawn too (`src/coaster/coaster_01.cpp`); its darkness stays. Not all of the ride is
    drawn, as the lists also hide what should not be seen: towers without a foot, a cave whose light would add up to white.
- **The world map**'s horizon bends down at the sides as far as it did in the original's picture, and its clouds are drawn
  as much larger as the window is wider: the same sweep of them.
- **A field fills a wide window** (`platform/gfx/field_picture.cpp`). Its background is a picture of a fixed size: the
  view shows as much of its width as there is, up to its edges. One that is narrower than the window is shown larger,
  twice at most, with its models and effects; the message windows keep their size. The rows that are left follow the
  player, or go only as far as it takes to keep everybody in sight where a script leads the view, and never show more
  than the original did. They go up where they would cut off the player's head, or that of somebody large while a script
  has the player stand still. How high a head is comes from the model as it was drawn last (`SeeFieldModel`). Rooms that are painted on black stay on black, with all that was painted of them. A film that
  covers the field stays whole. Where the field turns into one, black closes in from the window's edges over the field
  while that still goes on; half a second later the film begins, scripts wait until then, and it fades in through the
  field's last picture. Where a film ends the same runs backwards at the same pace: its last picture fades into the
  field while the black opens. The black is solid wherever it is, only what lies between it fades, and both are seen
  from the same place. That goes on over a change of fields and over the moment for which scripts blank the field. A
  film is opened and drawn on its own thread, so that the field never stands still for it. The few films in memory are
  moving backdrops: such a one is shown larger as soon as a model stands before it. Layers that the original repeats
  while they scroll go on past the 640, and those laid over the screen (flames, driving snow) are drawn larger, in their
  shape, until they cover the window. In a window of the original's shape a field looks as it did.
- Fort Condor shows more of its map (`platform/gfx/fort_map.cpp`), and the chocobo race has no strips above and below. The backdrop of its betting and the picture behind the names of the opening are
  drawn larger until they cover the window; the names come in from the window's edges and arrive on the same frame.
- Menus, the title, the game over and films outside of a field are whole at 4:3, on black.

## Time

- The clock ticks **60 times a second**, and every mode steps on every tick: keys, movement, collision, camera,
  timers and menus. The original stepped fields, the world map, the races and the submarine 30 times a second and
  battles 15 times, and the PlayStation the motorcycle chase 30 times. Each of these steps is now two or four ticks that add up to the same, so nothing in the game runs faster or slower.
- In a battle the menu, targets, gauges, numbers, messages and the countdown step on every tick, and so does the scene
  under them: actors, their bones, the camera, the stage and every effect move a quarter of an old step in each tick.
  `include/scene_tick.h` has what an effect says for that (`SceneMoves(&task->x)`, `FrameBy(task->frame, 128)`),
  `platform/gfx/scene_tick.cpp` how it is run. A picture of an animation still changes when its authors meant it to.
- In the motorcycle chase the first of a step's two ticks does all of its work and shows everything half way there, the
  second shows it there: `include/chase_tick.h`. Cloud's keys count in both.
- What the game counts in its old steps stays on the first tick of each (the *beat*): scripts, random rolls,
  encounters, the enemies' decisions and key frames. Presses between two beats are kept for the scripts.
- State that the port itself keeps from one tick to the next is marked `KEPT` (`include/kept.h`) and goes into the
  quick save.
- Game speed never depends on the display.
- Frames are drawn at the display's refresh rate, with no other limit. Between two steps of a mode
  the picture is blended from the last two: `platform/gfx` keeps the draws of both steps, pairs them
  by object, and blends transformed positions. A cut, a new object or a changed count is not blended.
  A triangle that says which one it is (`GFX_NAMED`, `GFX_FACE` in `platform/gfx/dev.h`) is paired with itself: whatever
  draws more or fewer of them from step to step needs such names, or shapes flash between two steps at 75 or 144 Hz.

## What comes from which release

| Part | Release |
|---|---|
| Game, script, pictures, models | PC, with its corrections of the PlayStation's text |
| Music, sound effects, films | PlayStation (USA), as they are on the discs |
| Eyes, mouths, the swirl, darkening, the light of the world map and more that the PC release lost | PlayStation: `ORIGINAL_BUGS.md`, Lost between the releases |
| The stamp for 100 points on the snowboard | PlayStation (Japan) |
| Japanese text | PlayStation: Final Fantasy VII International (Japan) |
| What the PC release censored | put back: `config/script/uncensored.txt` lists every changed message and its source |

- `tools/psxsound.py` and `tools/psxmovies.py` copy sound and films off the discs byte for byte, to
  `build/native/data/psx`. Nothing is converted: the program plays the disc's data itself.
- `tools/uncensor.py` writes the PC's `flevel.lgp` and `world_us.lgp` with the messages put back, to
  `build/native/data`. It also gives two fields the darkening tiles back that the PC release lost,
  and five fields Vincent's own moves.
- `tools/psxpictures.py` takes the pictures of eyes and mouths off the disc and lists which model has which, and takes
  the stamp from a Japanese disc in the same folder. Without that disc the snowboard shows what the USA release shows.
- `tools/japanese_fields.py` takes the Japanese text of the fields, the world map and the lessons in the menu off a disc
  of Final Fantasy VII International, to `build/native/data/ja`. The scripts stay the PC's. Every text and window is
  listed by the place of the PC instruction that shows it, so the language can change while a message is open.
- `tools/japanese.py` takes the letters, words and pictures with words off that disc, to the same folder: `LANGUAGE.md`.
- **The files in that folder take the place of the ones in the game's data folder** (`FF7_MADE` names
  another folder). `package_app.sh` puts both in the program.

What was wrong in the original and is right here: `ORIGINAL_BUGS.md`.

## Building

```bash
native/build.sh
```

`HOST` is macos, ios, android, linux, windows or null; `RENDER` is metal, vulkan, d3d or null. The output goes to
`build/native/$HOST-$RENDER`. `package_app.sh`, `package_ios.sh` and `package_android.sh` make what is installed.
`ARCH` is arm64 or x86_64, for macOS, Linux and Android. The icon is `native/icon`.
`FF7_D3D=11` takes Direct3D 11 where 12 is there. `FF7_SILENT=1` runs without sound.

On Linux and Windows the program runs from its folder: the game's `data` folder beside it, or `FF7_DATA`, and
`build/native/data` as `FF7_MADE`. The Linux window is an X11 one; a Wayland desktop shows it through XWayland.

For those who only want to play there is [Final Fantasy VII Builder](../builder/README.md), an app that makes the game from
the player's own discs without a compiler. For it the game is compiled with none of its data in it (`BARE=1`, and `--bare` for
the three package scripts): the data of `ff7.exe` is then the file `data/program.bin`, read at the start
(`platform/os/data.cpp`). The Builder's converter writes in C what `tools/*.py` write here; whoever changes one of those
changes it too, and `builder/tools/compare.sh` compares the two.

## Checks

The null host plays a script without a window or sound and writes pictures:

```bash
HOST=null RENDER=metal native/build.sh
FF7_DATA=... FF7_CHECK=script.txt build/native/null-metal/ff7
```

`include/check.h` lists the script's commands: keys, pictures, a field, battle, menu or small game
asked for by number, an action in a battle, a wait, the language, the message windows as text.
`FF7_CHECK_WAV=FILE` writes the sound, `FF7_CHECK_TEX=DIR` the textures. `FF7_HEAP=1` puts a fence behind every block of the game's heap,
`FF7_HEAP=2` in front of it.

For the motorcycle chase: `FF7_CHASE=FILE` writes what every step has done, `FF7_CHASE_SHOWN=FILE` where the camera and the
bikes are seen in every tick.

For the battle scene: `FF7_TRACE=FILE` writes what every beat has decided and where everything is, so that two builds
can be compared (`FF7_TIME=1000000` gives both the same rolls); `FF7_TICKS=FILE` writes the actors' bones and the camera
in every tick; `FF7_SCENE=FILE` says how often each effect stood still between two beats. `FF7_EVEN=FILE` measures how evenly each
routine of an effect moves from tick to tick, `FF7_EVEN_SHOW=ROUTINE` writes the numbers of one of them.
