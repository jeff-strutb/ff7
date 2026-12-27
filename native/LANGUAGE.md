# English and Japanese

The pause menu's Settings have a line for the language, `English` or `にほんご`. It is there when the program was made
with a disc of Final Fantasy VII International (Japan) among the player's discs; without one the game is English and says
nothing of it. The choice is kept in the settings and turns the game **at once**: an open message, a menu, a battle's
commands, a picture with words. Nothing is loaded again and nothing starts over.

The game itself stays the PC's in both. Scripts, balance, enemies and places are the same; only what is read changes.

## What turns

| What | Where from |
|---|---|
| Messages of the fields and the world map, their windows and answers | the disc, found by the PC instruction that shows them |
| Menus, items, magic, materia, help lines, enemies and their attacks, what is said in battle | the disc's kernel, scenes and menus |
| The letters | the disc's fonts, as one picture |
| Pictures with words: Fort Condor, its help page, the signs and results of the snowboard | the disc |
| The names of the characters | the disc's first names; a name the player typed stays |
| The port's own words: the pause menu, the controls on the glass | `platform/text/say.cpp` |

Labels that are Latin letters on the Japanese disc, too (HP, LIMIT, TIME, SPEED), stay.

Where a Japanese message names a button of the PlayStation, it says what the port's own controls page calls that button:
【決定】, 【キャンセル】, 【メニュー】. Played by touch it says what the control on the glass is called.

## Names

Every name has two forms. The first names turn with the language, and so does a chocobo's. A name the player has typed is
the same in both, as far as the other font has its letters, and comes back as it was.

A saved game is written with the English forms, so the PC release and a port without Japanese read it. Both forms stand
behind the fifteen games of the file ("F7J1"), where nothing else looks. A quick save knows its language and is shown in
the one of now.

## Typing a name

The naming screen, for the party and for chocobos, is the only place in the game where the player writes. A real keyboard
types there on every machine, and a telephone has its own with the control Keyboard, or a tap on the name. The table of
letters stays, and both ways can be mixed.

- It is the character that counts and not the place of the key, so every layout types what is on its keys.
- Backspace takes a letter away. Return ends the name; after the arrows have moved the hand it takes the letter there.
- Start ends the name wherever the hand is, and on a controller the menu button is Start as long as the screen is open.
  The original's Start only moved the hand to Select.
- In Japanese the kana are typed as they sound: `kya`, `tte`, `nn`, and `xa` for a small one, in hiragana or katakana by
  the page that is shown. Tab turns the page. What is not a kana yet is shown behind the name. A keyboard that gives kana
  is taken at its word.
- What the font does not have does nothing.

The number pad goes on working the game, as in the original.

## How it is made

| | |
|---|---|
| `include/language.h`, `platform/text/language.cpp` | the state, the files, and the turning of everything but messages |
| `include/ja_field.h`, `platform/text/ja_field.cpp` | messages and windows of the fields and the world map, the lessons |
| `platform/text/say.cpp` | the port's own words |
| `include/typing.h`, `platform/text/typing.cpp` | typing a name |
| `platform/touch/words_ja.cpp` | messages that name buttons, for touch |
| `tools/japanese.py`, `japanese_pictures.py`, `ja_letters.py` | the disc's letters, words and pictures, to `build/native/data/ja` |
| `tools/japanese_fields.py` | the disc's messages. `--check` tells which lines are wider than their windows |
| `config/japanese/words.csv` | which word of the PC program is which on the disc: places, and a few words of our own |

**When it turns.** `language_want` notes the wish. `language_round` runs at the top of the main loop, where nothing of the
game is half done.

**The files lie in the program.** The game keeps pointers in 32 bits, so a text it is given has to be in reach (`PORT.md`,
Memory model). `language_file` reads each into one place there, always in the same order, since a quick save may point
into one.

**A check** turns the language with `language 1` and types with `type TEXT`. `FF7_JA=1` begins in Japanese.
