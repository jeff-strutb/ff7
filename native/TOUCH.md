# Playing by touch

How the game is played on a telephone or a tablet. There is no picture of a console's controller, not even as an
option.

1. **What the player sees, they touch**: an entry of a menu, an enemy, a person, an answer.
2. **A control is there only for what has no picture of its own, and only while it does something.** It is named by
   what it does here and now: Talk, Climb, Get on, Flee, Warm up, Torpedo.
3. **The controls are the game's own**: its windows in the player's window colours, its hand, faces, chocobo, icons
   and materia. What the game has no picture for is drawn in the same few colours and large dots
   (`platform/touch/signs.c`).
4. **The texts name what is on the screen.** "Push [SWITCH] to give up" reads "Push [Give up] to give up" while
   the game is played by touch (`platform/touch/words.cpp`).
5. A controller that is used puts the controls away, and the first touch brings them back. Buttons are listed and
   changed in the pause menu only while a controller is connected.

On a telephone and a tablet the game is played sideways only, either way round. The controls stay inside the safe part
of the window. Nothing is smaller than 44 points to the finger.

## Everywhere

| Touch | Does |
|---|---|
| The pause sign, upper left | The pause menu: `PAUSE.md` |
| Left part of the window, where there is walking | The stick: its middle is where the thumb lands. Further out runs, and the orb turns yellow |
| A message | Goes on. A finger that stays writes it faster |
| An answer | Chooses it |
| Several fingers | Work at the same time |

## Fields

| Touch | Does |
|---|---|
| The bubble over a person or a thing, or the person | Talk, Look, Read, Open, Climb, Jump |
| Menu, with the leader's face | The menu |
| Exits | The hand over the player and the arrows at the ways out |
| A place of the Gold Saucer's map, or its name | Goes there |
| The keys of a piano | Play, several at once |
| What the place itself asks for | Its own controls: Whistle, Warm up, Map, Release, Give up, Squat, Slap, Spin, the levers of the coal train ... They come from what the field's script listens to at that moment |

## World map

| Touch | Does |
|---|---|
| Get on, with the picture of what stands there | Chocobo, buggy, Tiny Bronco, submarine, Highwind |
| Get off, Land | Only where it can be done |
| Fly, Slide, Go inside | The Highwind |
| Forward, Dive, Surface | The submarine |
| Set marker | The snowfield |
| Map, View | The map's size, the camera's height |
| Drag over the picture | Turns the view |

## Battle

| Touch | Does |
|---|---|
| A command | Chooses it at once |
| Change, Defend | One tap: there is no stroke to the side to find |
| A spell, an item | Lists are dragged and tapped |
| An enemy, a friend, a row of the lower window | A finger that lands shows whom, lifted it is done |
| All, One | Everybody or one |
| Targets | A sign beside each enemy, for those that stand behind others |
| Next, or a row whose member is ready | Goes to that member |
| Flee | Runs as long as it is held |
| Status, held | The gauges |
| Help | The line of help on and off |
| The reels | Stop where they are tapped |
| Coins | A digit is dragged; ±1,000 and ±10,000 go on while held |
| Back | One step back |

## Menus

| Menu | Touch |
|---|---|
| Main | An entry, then the member. Order: two members change places, one twice changes its row |
| Item | The top row, the item, the member. Customize: two items change places |
| Magic | The kind, the spell, the member; All, One |
| Materia | A slot, then the materia. Check, Arrange, Take off, Exchange, Equip |
| Equip | The kind, then the piece. Take off, Materia |
| Status | A tap turns the page |
| Limit | Set, Check, the level |
| Config | The value itself; bars are dragged; the window's colour by its corner |
| PHS | Two change places, the same twice shows its details |
| Save, load | The file, the place, Yes or No |
| Shop | The goods, then +, +10, −, −10, which go on while held |
| Names | The letters; Keyboard, or a tap on the name, for the telephone's own |
| After a battle | A tap goes on; Take everything, or one item |

A stroke to the side, or a face at the side, changes the member.

## The small games

| Game | Touch |
|---|---|
| Motorcycle | The stick steers. The left or the right half of the picture strikes there, and so do Left and Right |
| Chocobo race | Betting: a pair is tapped; Previous, Next, Start race. Riding: the stick, Sprint, Faster, Slower, Recover, Take the reins, Let it run |
| Snowboard | The stick, Jump, Hard turn, Brake |
| Fort Condor | The ground or a soldier is tapped, the map is dragged. Hire, Halt, Faster, Slower, Start battle, Give orders, Carry on |
| Submarine | The stick, Rise, Dive, Faster, Slower, Torpedo, View, Chart |
| Shooting coaster | The sight goes to the finger and shoots |

## How it is made

| File | Has |
|---|---|
| `touch.h` | what the parts call: a control, the stick, the fingers on the picture, a list |
| `touch.cpp` | the fingers and the drawing. Each part of the game has a routine that is asked before every look the game takes at its buttons |
| `field.cpp`, `world.cpp`, `battle.cpp`, `menus.cpp`, `games.cpp` | what can be done now, from the game's own state |
| `signs.c` | the pictures on the controls |
| `words.cpp` | the texts |
| `words_ja.cpp` | the same for the Japanese texts |

A control presses the game's own button, or sets the game's own cursor and presses. No rule of the game is written a
second time.

## Checks

The null host plays touches from a script: `touch X Y TICKS`, `drag X Y X2 Y2 TICKS HOLD`, in the window's points.
`FF7_CHECK_TOUCH="SCALE LEFT TOP RIGHT BOTTOM"` makes it a telephone with those borders, and `FF7_WINDOW=2532x1170`
gives its size.
