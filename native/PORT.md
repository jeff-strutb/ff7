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
3. **The player's own copy, at build time,** or at a release's first start (`setup/`). Nothing derived from the game is committed.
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
| `platform/text/` | the two English scripts and Japanese, and typing a name: `LANGUAGE.md` | `include/language.h`, `ja_field.h`, `typing.h` |
| `platform/movie/` | the PlayStation's films, decoded from the disc's own sectors; `sharp.c` draws every film anew at four times its size (Cinematics, below), `dots.c` gives rough things the disc's fine texture back, and the renderers show it in small sharp squares with a film's grain (`render/film_shader.h`) | `include/mov.h` |
| `setup/` | a release's first start: the data made of the player's own discs, with a window for it on each system | `setup/setup.h` |
| `platform/host/` | window, controllers, audio out, files, threads | `host/host.h` |

## From a button to the picture

Two things stood between a button and its answer: pictures that waited in the display's queue, and the game itself, which
in many places draws in one step what a button did in the step before.

**The buttons are read late** (`platform/gfx/late.c`). A round of the game first waits until the display takes another
picture (`rdr_wait`), then waits on, and only then looks at the player. How long is found out while the game runs: a
little later each time as long as every picture comes in time, earlier again after a miss. On Metal the display tells
when each picture was seen, and the look is set by that, so no picture waits in a queue. Direct3D and Vulkan do not tell
here, and go by the moment the display takes a picture. It takes some seconds to settle after the start. `FF7_LATE=0`
looks at once, to compare, and `FF7_LATE_STATS=1` tells what was found.

**Runahead** (`platform/os/ahead.cpp`, `include/ahead.h`). Everything the game knows is copied before each step (about
20 MB, of which only the changed pages are written: 1 ms, at a time when the game would wait anyway). When the next look
finds other buttons, the last step is taken back and done over with them, unseen, and the next one follows at once and is
shown. Menus, the title, battle commands: the answer is there one tick (16.7 ms) sooner. Where the game answered in the
same step, nothing changes.

- A step that did what cannot be taken back is not done over; the button then counts from the next step on. Whoever adds
  such a thing to the platform (a file, a texture, a setting, a song) calls `ahead_bar()`; when the picture of that step
  must be seen, too (a film, a wait, a grab of the screen), `ahead_must_show()`.
- State that the platform keeps from one step to the next, and that is neither the game's data, `KEPT` nor on its heap,
  must be named in a part function (the end of `ahead.h`), or it is not taken back.
- A sound that the step gave the first time is not given again.
- On a display above 60 Hz the player is looked at before every picture. A button seen between two steps ends the step
  early, up to a tick, and the next begins at once.
- Not while a film plays, the pause menu is open, a name is typed or the game is played by touch.

`FF7_RUNAHEAD=0` turns runahead off. A check has it off unless it asks with `FF7_RUNAHEAD=1`; `FF7_RUNAHEAD=2` does every
step over, and must show the very pictures of 1: that finds state that is not taken back.

To measure, without a window:

```bash
HOST=null RENDER=null native/build.sh
FF7_DATA=... FF7_DISPLAY="15 1 1" FF7_KEYS="3000 28 13" FF7_END=20000 build/native/null-null/ff7
```

`FF7_DISPLAY` is a display in numbers, in real time (`render/null/rdr_null.c`): a compositor that wants a picture 15 ms
before it is seen, 1 ms for the GPU, 1 ms to give the picture away. Each second it tells how old the buttons were when
their picture was seen, and how many refreshes had no new one. "15 1 1" gave the 65 ms of a window on a Mac with a 60 Hz
display when nothing waited. `FF7_RDR_STATS=1` tells the same of a real one (Metal), `FF7_AHEAD_STATS=1` what runahead
did and took, and `FF7_SHOWN=FILE` writes a number for every picture shown, to compare two runs.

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
  while the field continues: the scripts wait for the film, but animations, walks under way, fans and lights go on
  (`GoOnWithoutScripts`). The bars ease over 80 ticks in each direction and finish closing before the first film frame. At the end the last frame
  stays until the field is ready, then the picture cuts back and the black bars open. A
  film is opened and drawn on its own thread, so that the field never stands still for it. The few films in memory are
  moving backdrops: such a one is shown larger as soon as a model stands before it. Layers that the original repeats
  while they scroll go on past the 640, and those laid over the screen (flames, driving snow) are drawn larger, in their
  shape, until they cover the window. In a window of the original's shape a field looks as it did.
- Fort Condor shows more of its map (`platform/gfx/fort_map.cpp`), and the chocobo race has no strips above and below. The backdrop of its betting and the picture behind the names of the opening are
  drawn larger until they cover the window; the names come in from the window's edges and arrive on the same frame.
- **The names of the opening** are sheets of 256 pixels across in shades of grey. They are enlarged to the window's own pixels
  with smooth edges (`platform/gfx/letters.c`), names and shadows alike. The picture behind them is the same one 3.6 times as sharp,
  2304 x 1728 (`platform/gfx/opening.c`). It lies in the repository and in every build locked, 2.4 MB of noise
  (`native/pictures/opening.ff7p`), and the key is the game's own picture, its six parts in `cd/cr_us.lgp`: only the player's
  own copy opens it (`platform/gfx/sealed.c`), in the dark before it is shown. With any other, the six parts are drawn.
  `tools/seal_opening.py` locks a new one; the picture itself stays out of git.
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
| Game, script, pictures, models | PC, with its corrections of the PlayStation's text, and its own slips corrected: `config/script/corrected.txt` |
| Music, sound effects, films | PlayStation (USA), as they are on the discs |
| Eyes, mouths, the swirl, darkening, the light of the world map and more that the PC release lost | PlayStation: `ORIGINAL_BUGS.md`, Lost between the releases |
| The stamp for 100 points on the snowboard | PlayStation (Japan) |
| Japanese text | PlayStation: Final Fantasy VII International (Japan) |
| What the PC release censored | put back in the script `Restored`, the default; `English` in the pause menu leaves it as it was: `LANGUAGE.md`. `config/script/uncensored.txt` lists every such message and its source |

- `tools/psxsound.py` and `tools/psxmovies.py` copy sound and films off the discs byte for byte, to
  `build/native/data/psx`. Nothing is converted: the program plays the disc's data itself.
- `tools/uncensor.py` writes the PC's `flevel.lgp` and `world_us.lgp` with the messages corrected and put back, and
  `english.bin` with those that are only corrected, to `build/native/data`. It also gives two fields the darkening tiles back that the PC release lost,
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

The downloads for those who only want to play are made by [release/build.sh](../release/README.md). For them the game is
compiled with none of its data in it (`BARE=1`, and `--bare` for the three package scripts): the data of `ff7.exe` is then the
file `data/program.bin`, read at the start (`platform/os/data.cpp`). Such a build has `setup/` in it, which makes the data
folder of the player's own discs at the first start. Its converter writes in C what `tools/*.py` write here; whoever changes one of
those changes it too, and `setup/tools/compare.sh` compares the two.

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

## The size of a film

A film has 224 of the original screen's 240 rows, which left black above and below it. It is shown larger until it reaches
the window's upper and lower edge, or both its sides in a window narrower than 10:7. It is never stretched or cropped.

- In a field all that is drawn over the film is larger with it, so the characters stay where the film has their places
  (`film_view` in `platform/gfx/field_picture.cpp`). The black at the sides closes to the film's own edges.
- Before the title and in the ending only the film is larger (`DrawMovieFrame`).
- The ending's two films have a picture of 152 rows and black below it, where the first has its subtitles. The picture and
  the subtitles together fill a window of 16:9.

## Cinematics

Every film is decoded from the disc's own sectors and drawn anew while it plays. The files on the disc are never changed,
and nothing is prepared beforehand. **Pause > Settings > Cinematics** has two choices:

- **Restored**, the default: a network draws each picture at four times its size, with detail that the disc does not have.
- **Original**: the disc's own pictures.

Two networks are in every program with a renderer (`native/models/films.S`; the null host has them with `FILM_NETS=1`).
Restored means the full one, and the light one only on a machine that does not keep up with it:

| | File | |
|---|---|---|
| full | `native/models/full.ff7e` | Real-ESRGAN's `realesr-general-x4v3`, as it was published: 34 layers of 64 channels. Sees one picture, in full colour. |
| light | `native/models/light.ff7y` | Sees one picture. Seven layers of 96 channels. |

The full one draws each picture by itself, so its finest strokes differ from one to the next and would shimmer.
`platform/movie/window.c` steadies them: the picture drawn last is moved along with what moves in it, and the two are averaged,
up to four drawings, wherever they agree. In the opening's logo that takes away a quarter of the shimmer.

Over both lies a light film grain (`platform/movie/grain.c`), so that what the networks make smooth does not look so: soft clumps of
many sizes, a little different in red, green and blue, strongest in the middle tones and new 24 times a second. Its strength is
`grain_strength` in `movie_seam.cpp`, or `FF7_FILM_GRAIN` for a trial, 0 for none. Original has none.

The networks take fine texture for noise and wipe it away. So `dots.c` puts back what the disc's picture has of it, but only on rough
things such as plaster and rust: in light alone, with the steps between the packing's blocks levelled, and nothing beside outlines or
in smoke and the dark. There, what the disc has more than the network's picture is the packing's own faults, and they make a film
look cheap. (Taking the blocks out before the network sees the picture was tried as well: it drew everything softer.)

The renderers then show the picture in squares half as large as the disc's points (`render/film_shader.h`). That is the very last
step, on the window's own pixels, so nothing softens a square's edge. Where a square is under four pixels wide its edge shares a
pixel with the next one, and in windows too small for squares there are none.

Many films end on the very place the field after them shows, and a backdrop has squares, too: as large as the disc's points, or half
as large where it is drawn anew (Backdrops, below). So in its last second a film in a field settles into squares as large as the backdrop's, and its grain goes (`settle` in `movie_seam.cpp`).
Original does not.

They run on the graphics card on every system:

| System | How | File |
|---|---|---|
| macOS, iOS | Metal Performance Shaders Graph, the full network in half precision | `platform/host/apple/film_gpu.m` |
| Windows | a Direct3D 11 compute device of its own, under either renderer | `platform/render/d3d/film_d3d.c` |
| Linux, Android | Vulkan compute on the renderer's device, on a queue of its own where there is one | `platform/render/vulkan/film_vk.inc` |

Windows, Linux and Android share one shader, `platform/movie/shaders/film.hlsl`, and what `platform/movie/film_compute.h`
prepares for it. A layer's 3 x 3 kernels are multiplied by Winograd's F(4 x 4, 3 x 3) in full precision, in three passes. After a
change of the shader run `shaders/build.py` (needs glslang and SPIRV-Tools), then `shaders/dxbc.c` on Windows for
`film_dxbc.h`. Until that is done the game compiles the changed shader itself at each start, which takes half a second.

### Which network a machine gets

The first launch measures the real decoder and network on 12 pictures of the opening, which may take 50 ms each. The disc's
films show 15 pictures a second, so a quarter of the time stays free. The full one is tried first, then the light one, which
must also keep up with the wide ending; if neither does, films are shown as on the disc. Before that a small piece of work tells
whether a network would be hopeless, so that a weak device is not held up for seconds. A near miss is measured twice.

The ending's two wide films have 1.7 times as many points, and the few short films that the game keeps in memory show 30
pictures a second. Where the full network would be too slow for them, by what it took for the opening, they get the light one.

`ff7.cfg` keeps what was found, apart from the player's choice:

- `Cinematics`: 1 Restored, 0 Original. Only there once the player has chosen.
- `CinematicsNet`: 2 the full network, 1 the light one, 0 none.
- `CinematicsLooks`: how many launches have measured. Anything below the best is measured again at the next launches and can
  only go up; after the third it stands.
- `CinematicsPace`: how long the full one takes for a picture, in ms.

Nothing changes while a film plays; a choice in the menu holds from the next film on. If films still come late, as on a phone
that has got hot, the next film gets the light network. To measure anew, delete the last three lines.

### When it cannot run

- No fitting device, a software renderer (Windows' Basic Render Driver, a CPU Vulkan device), an iPhone or iPad older than
  the A11, or too little memory: Original, and the menu stays on it.
- The graphics device fails during a film: the rest of that film is shown as on the disc. The sound goes on.
- Another program takes the graphics card for some seconds (a renderer, a browser): up to ten seconds of pictures are drawn
  ahead, in a 64th of the machine's memory; on phones and tablets eight pictures. When those are used up, pictures that are
  late are passed over. The sound is read further ahead than the pictures and does not wait for them (`platform/movie/mov.c`).
- An app that leaves the screen: `host_gpu_take` (`platform/host/phone/phone.c`) holds the films' thread until it is back,
  as iOS refuses such work in the background.

`FF7_PLAIN_FILMS=1` shows the films as on the disc. `FF7_FILM_AUTO=DIR` takes the networks from `DIR/full.ff7e` and
`DIR/light.ff7y`.

### Where the full one comes from

`tools/films/pack.py MODEL.pth` writes the published model as the game's file; its numbers are not changed. It took the place of a
network taught for these films, which drew swirls where a picture had much fine detail. UltraSharp V2 Lite was tried
as well: it has more texture, but takes 156 ms for a picture where 50 may be taken. The other programs in `tools/films`
taught the earlier network, and the game no longer uses what they make.

### Checks

From the repository's root, with the films in `build/native/data/psx/movies`:

- `platform/movie/tests/cross.sh windows|linux|android` builds two programs with the game's own flags. `compute OUT` writes
  every number both networks make, and `compare.py A B` compares two machines.
- `movie shutter OPENING ENDING` measures as a first launch does, then plays the opening's shutter. `movie library DIR NET`
  opens all 104 films. `movie whole FILE VOLUME SECONDS` plays in real time. `movie bench FILE NET FIRST COUNT` says
  what each stage takes, and with `FILM_DUMP=FILE` keeps the pictures, as RGBA. `FILM_NET=1` chooses the light network, 2 the full one, and `FILM_FAIL_AT=60` has the device fail at the 60th
  piece of work.
- `platform/movie/tests/tiers.sh`, from `native/`, is the same for Metal with made-up delays; `vulkan.sh` for Vulkan on a Mac.
- `platform/movie/tests/away.c` has an app leave the screen 200 times.

Measured 2027-01-01, the full network. Each picture of the discs' films is shown for 67 ms:

| | Opening | Wide ending | |
|---|---|---|---|
| Mac, M4 Pro, Metal | 24 ms | 40 ms | whole picture |
| the same, Vulkan | 50 ms | 84 ms | whole picture; the wide ending gets the light network there |
| Windows, Radeon RX 6950 XT, Direct3D 11 | 10.5 ms | 17 ms | the network alone |
| Linux, the same card, Vulkan | 17 ms | 27 ms | the network alone |

On the Mac all 104 films open with it through Metal and through Vulkan. Vulkan on the Mac, Linux and Windows make the same numbers
to within 0.000004, and Metal in half precision the same picture within 0.6 levels of 255. Against the published model in PyTorch
the light is 0.16 levels off on the average. Android and iOS have been built but not run with it.

## Backdrops

The fields' 2D backgrounds are drawn anew by the films' full network, in the player's machine and as each field is read: nothing is
prepared beforehand, and no field has a rule of its own. **Pause > Settings > Backdrops** has Restored, the default, and
Original. It is kept as `Backdrops` in `ff7.cfg` and has nothing to do with Cinematics.

| File | |
|---|---|
| `platform/gfx/backdrop_draw.c` | Draws one field's backdrop: from the field's file to new pages, each tile where it lay and twice as large. |
| `platform/gfx/backdrop.c` | When that is done (a thread, mostly before the field is entered) and what is kept of it. |
| `platform/gfx/dev.c` | Takes a new page in place of the game's (`new_page`). |
| `platform/gfx/tests/backdrop.sh` | Draws every field's and holds it against the original. |

What a backdrop needs that a film does not:

- **Whole pictures.** A tile is 16 or 32 points wide, and the network draws an edge wrong where it does not see what lies beyond.
  So the tiles are put together as the field shows them, drawn, and cut up again.
- **What moves.** Fans, lamps and doors are tiles that scripts switch on and off. Each of their pictures is drawn with what stands
  around it, and only where it differs from the others, so what stands still is the same in all of them.
- **Light.** Tiles that are added to the picture or taken away from it are drawn by themselves, each picture of light apart from
  the others it lies on. Lights keep the original's edge, and where one begins no colour is mixed over the line (`keep_side`): what
  is dark there may be dark only because the light comes on top.
- **Palettes.** Scripts change a palette's colours for a pulse or an alarm. A point whose colour has changed since the field was read
  has its new drawing changed in the same way (`followed`).
- **Outlines** of the tiles that stand before others are smoothed in half points. A square that an outline leaves must not show what
  is not there: artists filled hidden places with any colour, pure green too, and scripts switch what is behind on and off. `mend`
  and `fill_holes` see to that, and the test counts what gets past them (`odd`).

Colours are held to the original's, and the disc's texture is put back on rough things, as in the films. There is no grain.

A Mac with an M4 Pro takes 0.2 to 0.3 s for a field, and the game must not stand still for it. So once a field is there, those one can go
to from it are drawn ahead, six at most, two on a phone: what its doors lead to and where its scripts jump (`backdrop_ways`). That
rests twice as long as it works, and waits while a film, a battle or a menu is shown. Where a field is entered that is not ready all
the same, its first picture waits a tenth of a second, and the backdrop then fades in over 40 ticks; only the first field after the
start may wait a second. The fields seen last are kept (96 pages, 24 on a phone). While a film plays the thread leaves it half of
the time.
Where one run of the network takes longer than 0.4 s and the player has made no choice, they stay Original until the next start.
`FF7_PLAIN_BACKDROPS=1` leaves them as they were, and a run that plays itself (`FF7_CHECK`) always waits and draws nothing ahead.

## Film experiments

How the networks came about, and trials the game does not use.

### Experimental film stabilization

Set `FF7_STEADY_FILMS=1` before launch to try the two-frame filter after the 4× network.
Unset it for the original network. Any value enables it. It uses about 4.7 MiB per
320×224 film and skips filtering if allocation fails or picture numbers jump.
It can soften subtle motion. It needs no extra lookahead and changes no disc files.

The build and run commands in `platform/movie/tests/steady.c` compare both paths
with the variable unset. The test samples four green values per source pixel
where the middle green exceeds 16 and differs by at most two from both neighbors.
It reports RMS deviation from their temporal mean and mean absolute horizontal
difference as a rough check on detail. Neither measures fidelity to a master.
Timing includes MDEC and the network, plus the filter for the second result.
It excludes sector reads, the test copy, display, audio and game work.

### Temporal training experiment

From the local `build/film-net/all` training workspace, run
`python ../../../native/tools/film_temporal.py ../temporal/detail 80`
with MLX and NumPy. Use a separate output directory and weight 0 for the
unconstrained run. This needs the local training assets including the
`look` decoder tool, net7.py, export.py and original checkpoints.
The script writes candidate headers alongside a baseline export that must
match sharp_tables.h. To test, compile a copy of sharp.c beside a candidate
header named sharp_tables.h, adding `-Iplatform/movie` to the benchmark build
and using that copy in place of platform/movie/sharp.c. Compare the first
output row on OPENINGE.MOV with arguments 988 40. These pictures were excluded
from fine-tuning, though the original network may have seen them.

### Wide network and video teacher experiment

Run from `build/film-net/all` with the local assets listed above, teach.py,
net.bin, Clang, MLX, NumPy and PyTorch 2.8. Use the OpenMMLab RealBasicVSR
[checkpoint](https://download.openmmlab.com/mmediting/restorers/real_basicvsr/realbasicvsr_c64b20_1x30x8_lr5e-5_150k_reds_20211104-52f77c2c.pth).
The first two commands produce the previous comparison and its input files.
Use fresh output directories for a new run.

```sh
tools=../../../native/tools
python "$tools/film_wide.py" ../wide
python "$tools/film_wide_test.py" ../wide
python "$tools/film_vsr.py" /path/to/real.pth ../wide
python "$tools/film_wide.py" ../wide-vsr ../wide
python "$tools/film_wide_test.py" ../wide-vsr ../wide
python "$tools/film_wide_test.py" ../wide-vsr
```

The offline teacher uses the EMA generator, one cleaning pass and bidirectional
propagation with up to three context frames on each side of ten-frame chunks.
The final two commands compare the same native students against RealBasicVSR
and Real-ESRGAN respectively. Teacher error is a proxy for imitation, not a
measurement against an original high-resolution master. The generated native
builds contain only the shutter table and are for benchmarking that scene only.

### Two preceding pictures as network inputs

After generating the video targets above, run these commands from
`build/film-net/all` with the same Python environment.

```sh
tools=../../../native/tools
python "$tools/film_wide.py" ../history-vsr ../wide --history --contrast .35
python "$tools/film_wide_test.py" ../history-vsr ../wide
python "$tools/film_wide.py" ../control-vsr ../wide --contrast .35
python "$tools/film_wide_test.py" ../control-vsr ../wide
```

The eight-input build adds raw and cleaned luma differences from the
preceding two pictures. It rotates four source-resolution float planes
(1,146,880 bytes at 320×224) and never waits for a future frame. Missing
history is zeroed at startup and after a frame number discontinuity.
Consecutive scene cuts are not detected in this single-scene experiment.
The benchmark also clears the history inputs with FF7_TEST_NO_PRIOR for a
second pass at identical weights. Read the first row of the steady test
for the network alone. No history model is selected by the default build.

From native/ the following checks the experimental build's history reset.

```sh
dir=../build/film-net/history-vsr
clang -O1 -fsanitize=address,undefined -std=gnu11 -Iplatform/include -Iplatform/host -Iplatform/movie \
    "$dir/wide.c" platform/movie/tests/history.c platform/host/posix/host_posix.c -o "$dir/reset"
"$dir/reset"
```

### RTSR experiment on macOS

From build/film-net/all after generating the wide network inputs and video
targets, with MLX, NumPy, SciPy, Clang and Accelerate installed, run

```sh
python ../../../native/tools/film_rtsr.py
python ../../../native/tools/film_rtsr.py --detail
python ../../../native/tools/film_rtsr_test.py
```

The [RTSR paper](https://arxiv.org/abs/2411.13362) supplies the architecture
in Figure 3. This experiment uses a source luma skip, three residual blocks
of width 24, two pixel shuffles and bicubic chroma. Pretraining uses
procedural patterns with approximate 8×8 DCT rounding drawn from the disc's
quantization scales. It uses Laplacian losses with Real-ESRGAN and
RealBasicVSR references in place of the paper's paired AV1 training data and
teachers. The optional last pass encourages local contrast.

Outputs go to build/film-net/rtsr. The C test supports only the 320×224
opening, FP32 and a single weight file. It is separate from the game build.
The benchmark checks first-frame luma against MLX and measures errors
against the two teachers over pictures 988 to 1027. The timings include MDEC,
the network and chroma reconstruction, excluding display and benchmark I/O.
The comparison uses the unfiltered output. The original checkpoint may have
seen the reserved frames. The teachers are estimates of the desired result.

### Controlled channel-width comparison

From build/film-net with the original net.py, shot.py, net.bin,
shutB.safetensors, all/look and local movies, use MLX, NumPy and safetensors.
Run the benchmark after training finishes to avoid concurrent load.

```sh
python ../../native/tools/film_width.py
python ../../native/tools/film_width_test.py shipping c16-3000 c24-3000 c32-3000
python ../../native/tools/film_width_test.py c16-3000_16bit c24-3000_16bit c32-3000_16bit
```

The original seven-layer network is widened by duplicating feature maps
and distributing outgoing weights 60/40. Its skip connection uses the
same duplication pattern. Each model starts with the shutter checkpoint
and gets the same 3,000 extra updates, peak learning rate 0.00012, and
half of crops sampled around slats. Training uses the original loss and
Real-ESRGAN teacher. Frame numbers equal to 3 modulo 4 are held back from
this fine-tuning as in shot.py. Earlier training may have included them.

The width/ directory contains isolated opening-only builds, weights,
per-frame luma and gradient mean absolute errors and RGBA samples.
Frames 946 to 1070 avoid the two table transitions. Timing and shimmer use
all 125 pictures. Teacher errors use only the 31 reserved frames with a
36-output-pixel border excluded. The optional _16bit runs use signed
coefficients scaled to 32767 in place of 2047 with the same float math.

### Wider opening models on macOS Metal

The macOS host can run the seven-layer film network with Metal Performance
Shaders Graph. Set `FF7_FILM_GPU` to an absolute path to an exported opening.bin
to enable it. Leave it unset for normal CPU inference. The model is trained
only for the shutter sequence in OPENINGE.MOV. It is used on frames 946 to 1070
at 320×224. Other frames, including the original table transitions, keep their
CPU tables. An unavailable device, invalid header or failed graph setup falls
back to the CPU. The player's existing deadline fallback still applies.

After the 32-channel training above, from build/film-net run

```sh
python ../../native/tools/film_width.py 3000 48 64 96
python ../../native/tools/film_gpu_test.py
```

Widening distributes outgoing weights in a linear progression normalized per
source channel so each set of copies sums to the original weight. The GPU
model file contains FF7Y, a little-endian uint32 width, then seven pairs of
FP32 HWIO kernels and biases. The benchmark uses the same native decoder,
input cleanup, band workers and color correction as playback. It times the
synchronous GPU work including shared-buffer reads and writes, excluding
graph setup, file reads, display and audio. It aborts on GPU fallback.
The graph is prepared and warmed at movie setup.

Example from the repository root with the local game data configured

```sh
GEN=0 TAG=gpu sh native/build.sh
FF7_FILM_GPU="$PWD/build/film-net/width-gpu/c96/opening.bin" build/native/macos-metal-gpu/ff7
```

For the wider 96, 128, 160 and 192-channel comparison, start from the same
96-channel checkpoint and keep the four runs separate from earlier results.
Run from build/film-net after training the 96-channel model above.

```sh
python ../../native/tools/film_gpu_test.py --probe 128 160 192
python ../../native/tools/film_width.py --from96 1000 192 160 128 96
python ../../native/tools/film_gpu_test.py --from96 --steps 1000 96 128 160 192
```

The probe pads the existing network with zeros for timing only. The actual
fine-tunes divide outgoing weights among duplicated channels, use the same
crops and training loss, and peak at a learning rate of 0.00004. The matched
96-channel run controls for the extra training. Exported models are in
`width-gpu/from96/c128/opening.bin` and the corresponding c96, c160 and c192 folders.
Keep FF7_STEADY_FILMS and FF7_PLAIN_FILMS unset when comparing them.

To test the transition into and out of the enhanced sequence on macOS, run
from native/ with the model to check. This uses simulated audio timing and
the normal MDEC playback queue. There is no window or display shader.

```sh
dir=../build/film-net/width-gpu
clang -O3 -std=gnu11 -DFF7_FILM_COMPUTE -DFILM_TEST_REQUIRE_GPU -fobjc-arc \
    -Iplatform/include -Iplatform/host platform/movie/{str,mdec,xa,mov,sharp}.c \
    platform/movie/tests/movie_test.c platform/host/posix/host_posix.c \
    platform/host/apple/film_gpu.m -framework Foundation -framework Metal \
    -framework MetalPerformanceShadersGraph -framework MetalPerformanceShaders -o "$dir/play"
FF7_FILM_GPU="$dir/from96/c192/opening.bin" "$dir/play" shutter ../build/native/data/psx/movies/OPENINGE.MOV
```

### Full-library training

From build/film-net, run `python ../../native/tools/film_library.py` in the MLX
environment with the existing net.py, net.bin and all/ workspace. It samples
three positions per scene where possible, using the native decoder. It reserves
one frame per film for validation and trains on four crops per remaining frame.
The starting network is all/shared.safetensors. The 96-channel run starts from
that network, and the 160-channel run starts from the best 96-channel epoch.
The lower validation loss of two epochs determines the export at each width.
These models share weights across scenes. The original scene-specific CPU
tables remain for builds without the large networks.

### Temporal fine-tuning of both full-library models

Run these from build/film-net in the local MLX environment after training the
library checkpoints above. The second command can use the first command's
checkpoint if it improves all three validation measurements.

```sh
python -u ../../native/tools/film_refine.py 96
python -u ../../native/tools/film_refine.py --extended
```

The extended run takes 7,208 triples from the same shots, keeping both
three-frame evaluation splits separate from training. Each split covers
104 films. Another 97 clips have eight consecutive frames that were absent
from the previous wide-model training lists. The original 16-channel
starting point may have seen these films. The three-frame input is only
for the loss. At runtime each network still receives one decoded frame.

The teacher sees 80×80 source patches. The student sees the middle 40×40,
and only the central 26×26 source area contributes to the loss. This avoids
artificial edges from student convolutions. Three sets of crops alternate,
with random horizontal reflections and extra sampling of detailed areas.
Validation measures luminance, chroma and gradient error together, flicker
in quiet areas, and error in temporal changes relative to the teacher.
Model selection uses relative errors weighted 60%, 20% and 20%, respectively,
with each error required to match or improve on the library baseline.
The extended run checks for a plateau after at least six epochs, with a
limit of twelve. The final test sets play no part in checkpoint selection.

Use a fresh output directory for a new experiment. The exported model paths
are extended/c96/library.bin and extended/c160/library.bin. To compare the
final reconstructed frames, run from native/

```sh
sh platform/movie/tests/compare_library.sh ../build/film-net/library ../build/film-net/extended
sh platform/movie/tests/tiers.sh ../build/film-net/extended
```

Use the lines labelled base for the direct player outputs. The steady
lines measure a separate experimental post-filter. The extended pair shipped
first; native/models/light.ff7y is a copy of its c96.
