# The pause menu

Escape, Android's Back or a controller's menu button opens it at any moment, on the title, in the field, in a battle,
on the world map, in the menus, the small games and the films, and closes it. While it is open the last picture stands
still behind it; the game, its 60 Hz timer, the music, the sounds and a film stand still, too, and go on exactly where
they were. What is held as it closes counts for the game only after it has been let go. Only while a name is typed the
controller's menu button is Start (`LANGUAGE.md`, Typing a name).

## What it has

| Group | Line | |
|---|---|---|
| Game | Resume | |
| | Quick save | Writes at once where there is none yet, and asks before it writes over one. Not on the title; grey where the game is in the middle of something (see below). |
| | Quick load | Only while there is one. Shows its card and asks. One that another build made is shown and cannot be loaded. |
| Leave | Quit to title | Not on the title. |
| | Quit game | Not on systems where programs do not end themselves. |
| Settings | Full screen | Not on phones. |
| | Music volume, Sound volume | The same two as in the game's Config. |
| | Language | Restored, English or にほんご, at once: `LANGUAGE.md`. Japanese only where the program has its texts. |
| | Cinematics | Restored, drawn anew with more detail, or Original, as on the disc. Restored is the default. A change holds from the next film on and is kept. A machine whose graphics card cannot do it stays on Original: `PORT.md`, Cinematics. |
| | Backdrops | Restored, the fields' 2D backgrounds drawn anew, or Original, as on the disc. Restored is the default. A change shows as the menu closes and is kept. It is apart from Cinematics. Not there on a machine whose graphics card cannot do it: `PORT.md`, Backdrops. |
| | Controls | A page of its own. On a phone it is there while a controller is connected. |
| | Add files | Only in a release, while it has not all it could make of the player's discs: the next start asks for the rest (`setup/setup.h`), or for all of them if the data was made from images that did not match. Chosen again, it does not. |

Both ways to leave want to be chosen twice: "Sure?" stands at the right after the first time.

The card shows the party as the game's own menu does (portrait, name, level, HP, MP), the place, the time played, the
gil and the number of the quick save.

There is no choice of the picture's shape: the game is shown as it was made and the window's shape decides the rest.

## Going about in it

These are fixed and do not go through the bindings, so nothing bound can lock the player out.

- The arrows, the cross or the left stick move. A direction that is held goes on after 24 ticks, then every 6.
- Return or the lower button chooses. Backspace, the right button, Escape and the menu button go back.
- Left and right change a volume by 5.
- The mouse chooses what it is on. A tap is down and up on the same line. On a machine worked by touch a line is
  44 points high, and nothing lies under the edges that the system calls unsafe.

## Controls

Every button of the game by what it does, with the key or the button of the device used last. Choose one and press the
new one; a key or button that was taken already changes places with it. Escape, F11, F12, Caps Lock and the other
locks, the system's keys and the controller's menu button cannot be bound. Keys and buttons are bound apart. Defaults
puts back this table:

| | Key | Xbox | PlayStation | Nintendo |
|---|---|---|---|---|
| OK | Z | A | Cross | B |
| Cancel | X | B | Circle | A |
| Menu | S | Y | Triangle | X |
| Switch | A | X | Square | Y |
| Page up, Page down | Q, W | LB, RB | L1, R1 | L, R |
| Camera, Target | 1, 2 | LT, RT | L2, R2 | ZL, ZR |
| Assist | Left Shift | View | Create | Minus |
| Start | Space | RS | R3 | RS |
| Directions | arrows | the cross | the cross | the cross |

The original's keys on the number pad work as they did, and so do Return (OK), Backspace and Insert (Cancel), Delete
(Switch), Home, End and the page keys, each until the player gives it something else to do.

One stick walks, in the game's eight directions; "Walk with" says which. The other one turns the camera on the world
map, where the game has one to turn, and does nothing elsewhere.

Every controller that is connected plays; they are all the one player. When one is pulled out in play the menu opens.
What a controller holds as it is connected counts only after it has been let go.

### Where the truth is

`platform/pause/bindings.c` has the table, and `ff7.cfg` in the save folder keeps it. The game has a table of its own
(`inputBindings`, src/main/pad.cpp), and had a screen to change it (Config, Controller). The port has taken that line
out of Config: the buttons are changed here, and only here.

- The first two sets of the game's table, keys and buttons, are written from ours each time the game reads the
  keyboard. A saved game or a quick save has them, too, and what it says is written over.
- The original's `ff7input.cfg` is neither read nor written.

The game itself reads the third set, which it leaves empty. Each of its buttons has a key there that no keyboard has,
and `input.cpp` holds those down. All that presses a button of the game goes through one function, `pad_press`
(`platform/os/actions.h`): the keyboard, the controllers, and controls on the glass once there are any.

While a name is typed, the letters are only letters: `LANGUAGE.md`, Typing a name.

## How it is made

| | |
|---|---|
| `platform/include/pause.h` | what the rest of the platform sees |
| `platform/pause/pause.c` | when it opens, going about, the layout, the picture |
| `platform/pause/art.c` | windows, letters, numbers, the hand and the portraits |
| `platform/pause/bindings.c` | the keys and buttons |
| `platform/pause/game.cpp` | what it reads and sets in the game's records, and the way to the title |
| `platform/os/input.cpp` | keys, controllers, events; holds the timer, the sound and the film |
| `platform/gfx/frame.c` | `gfx_still`: the last picture once more, and the menu on it |

**When it opens.** At the top of the game's main loop (`ff7_PeekMessageA`) nothing of the game is half done, and a
quick save is whole only there. So a press is noted, and the menu opens as the loop comes round. A few loops of the
game's own do not come round to it: the fort's list of units, the question whether to quit. After 20 ticks without a
round it opens while a picture is shown, and Quick save is grey.

**The look** is the game's: the pictures are in the player's `menu_us.lgp`, the letters' widths in the game's data, and
the window has the four colours the player chose in Config. The game's drawing functions are not called, for they
change what the game remembers. The menu is laid out in the game's 640 x 480 space, as large as it fits into the safe
part of the window: two columns of lists, or one where the window is tall, and as many columns of controls as the
height asks for.

**To the title.** The main loop lets each part of the game end itself before the next one begins. `game_to_title` asks
it for the game's main mode, and beginning that frees what is left, as the end of the program does, and sets a new
game's values, as after a lost battle.

**In the background.** On a phone the game stands still when the app is left, and the menu is open when the player is
back, except on the title. On a computer the game plays on when another window is in front, as it did.

**What is kept** in `ff7.cfg`: `FullScreen`, `MusicVolume`, `SFXVolume`, `Buttons` (1: the player's own), `KeyOK` and
the others, `PadOK` and the others, `WalkStick` (1: the right one). Keys or buttons that make no sense (one missing,
two the same, one that cannot be bound) are left out and the defaults hold.

**Rumble** is not there. The host can do it (`host_pad_rumble`); the game never asks for any.

## Checks

A script (`platform/include/check.h`) can open the menu (`key pause`), use it with keys, connect a controller
(`padin 1`, `pad a`, `padout`), tap (`touch X Y`) and point (`point X Y`, `click X Y`). `FF7_CHECK_TOUCH` makes the
machine one that is worked by touch. The script's time goes on while the menu is open; the game's does not.
