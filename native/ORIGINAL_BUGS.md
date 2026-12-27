# Original bugs

What is wrong in the original PC release, and what the port does about it. `src/` keeps every one of
them; the port's changes are in `native/patch`, the platform layer and `native/tools`.

**Listed: 129. Resolved: 123. Open: 6.** Open and harmless: 6.

What the PC release censored is not listed here: see `config/script/uncensored.txt`. What hung on the
speed of the machine is in `PORT.md` under Time.

## Lost between the releases

What the PlayStation shows and the PC release does not. The last one was lost already between Japan and the USA.

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Battles without darkening | The PC release leaves out all that takes light away: shadows, scorched ground, dark rings, black lightning, dimmed stages | It is taken away from the picture | `platform/gfx/darken.cpp`, `patch/src/lib/graphics/render`, `psxgraph`, `dx_sfx`, `patch/src/battle/b3ddata`, `battle3d/bdata`, `battle_draw`, `battle_status_effect` and the effects that ask for it | Resolved |
| Fades that only tint | A field that fades by taking colours away gets a see-through tint over it | The colours are taken away | `patch/src/field/fade.cpp.patch`, `opcode.cpp.patch` | Resolved |
| Fades that mix in black | Everything goes grey and dim at the same time. The PlayStation takes the light away, so the dark parts go first: menus, shops, the opening, the game over and disc pictures, the world map, the chase, the roller coaster, the races, the snowboard, the shade in Fort Condor | It is taken away. White fades add their light | `platform/gfx/darken.cpp`, `patch/src/credits/credits_font`, `patch/src/menu/menu`, `font`, `patch/src/main/disc_screen`, `disc_change`, `patch/src/wm/wm_sky`, `highway`, `coaster`, `condor`, `chocobo`, `snobo` | Resolved |
| The world map at half its light | Pictures and light are the PlayStation's, but 128 is full there and 255 here: the overworld and the snowfield are half as bright | As bright as there | `patch/src/wm/world.cpp.patch`, `platform/gfx/darken.cpp` | Resolved |
| The world map's light turns with the camera | A slope is lit or dark by where one looks from, and one that faces away goes nearly black. Seen from above the ground gets too much light: the snowfield is all white | The light stands still in the world, and no slope gets less than the even light | `platform/gfx/world_light.cpp`, `patch/src/wm/bg_mesh.cpp.patch` | Resolved |
| The world map under water | At half its light too, and with a fog of its own: the ground turns blue by a table that ends in black, and its light turns with the camera. The wreck, the reactor, the red submarine and Emerald Weapon have no light at all | The PlayStation's 16 steps of fog, from the two tables the PC game still holds, and its light from above, on the ground and on those models | `platform/gfx/world_light.cpp`, `patch/src/wm/bg_mesh.cpp.patch`, `world.cpp.patch`, `wm_model.cpp.patch` | Resolved |
| Dust, smoke and the snake on the world map | Half as bright too. Pictures that grow brighter are not seen while they do, and three that take light away are black | As on the PlayStation | `patch/src/wm/wm_model.cpp.patch`, `wm_sky.cpp.patch` | Resolved |
| Shadows on the world map | One dark grey is mixed in, whatever the height | They take light away, less of it the higher the thing is | `patch/src/wm/wm_model.cpp.patch`, `wmfile.cpp.patch` | Resolved |
| Flat slot reels | The shade at the upper and lower edge is mixed in | It takes the light away | `patch/src/menu/menu_draw`, `menu_graphics`, `btlmenu/btlmenu` | Resolved |
| The chase begins at once | The motorcycle chase does not fade in | It does | `patch/src/highway/highway_05.cpp.patch` | Resolved |
| The chase at the speed of the machine | The PlayStation makes 30 steps a second. The PC release measures the time and never looks at it: at 60 pictures a second the motorcycle chase takes 69 seconds, on a faster machine less | 138 seconds, as on the PlayStation, and everything still moves 60 times a second | `platform/gfx/chase_tick.cpp`, `patch/src/highway` | Resolved |
| Swirl without its light | The picture before a battle turns and fades | Each step is laid over the one before, turned and grown, and every fifth is brighter: it blooms, then goes dark | `patch/src/main/swirl.cpp.patch`, `platform/gfx/swirl_feed.cpp` | Resolved |
| No stars after the end | The program closes after the last film | Stars fly past, with their music, until a button is pressed | `patch/src/credits/credits.cpp.patch`, `platform/gfx/ending_stars.cpp` | Resolved |
| Light and water on the legs | Effect 11, colours by depth, does nothing: `crater_2`, `las2_2`, `las2_3` | It does | `patch/src/field/kawai`, `model_draw`, `platform/gfx/model_touch.cpp` | Resolved |
| Models cut off at a plane | Effect 12 does nothing: `jtmpin1`, `kuro_1`, `kuro_9` | It does | the same | Resolved |
| Mouths that stay shut | An open mouth is not drawn: Tifa in `hill`, Cid in `bwhlin` and `bwhlin2` | It is, with the disc's picture | `patch/src/field/blink`, `kawai_model`, `opcode`, `tools/psxpictures.py` | Resolved |
| Eyes open or shut, nothing else | Other looks are passed over: Aerith in `slfrst_1`, Barret in `mtcrl_3`, `tin_1` | All of them are there | the same | Resolved |
| Blinking with someone else's eyes | All but the main cast blink with Cloud's shut eyes, on the first two parts with a picture: for Jessie one of them is the mouth | Everyone has their own | the same | Resolved |
| 100 points on the snowboard | Japan has a red stamp for a perfect run of the third course. The USA and PC releases show COOL | The stamp, when the Japanese disc is there | `patch/src/snobo/snobo_draw`, `snobo_loop`, `tools/psxpictures.py` | Resolved |

## Fields

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Dark tiles light up | The PC release cannot darken with a background tile. In `cosmo2`, `jtempl`, `kuro_7` and `trnad_1` it adds the tiles that should darken, so shadows shine | They are taken away from the picture, as on the PlayStation | `patch/src/field/ad_data_rest.cpp.patch`, `platform/gfx/driver.cpp` | Resolved |
| Grey haze at the end | In `lastmap` the darkness Cloud falls through is a half see-through white, and the light in it is hidden | Darkness, with the light in it, from the disc's own tiles | `tools/uncensor.py` | Resolved |
| Missing flash | In `md_e1` the same tiles were moved off the screen | They are back in place, and the script fades them | `tools/uncensor.py` | Resolved |
| Animation with too few bones | In field 95 a model of 23 bones plays an animation of 21: the last two take their angles from whatever lies behind it | They keep an angle of 0 | `patch/src/lib/polygon/anm.cpp.patch` | Resolved |
| Fields that hurt bring back the dead | In the Ancient Forest, the Gi cave and others the script takes all HP and then gives 1 back, to the dead too | Who was dead before the hurt stays dead; real healing works as before | `patch/src/field/opcode.cpp.patch` | Resolved |
| The view on the cargo ship | `ship_1` holds the view on a slanting line, and one factor of its length has the wrong sign: the view lags behind the player and stops 77 points before its end | The view follows him all the way | `patch/src/field/ad_bk.cpp.patch` | Resolved |
| Music that starts over at a door | A script can lock the music so that it plays on through the next fields. The PC release forgets the lock in every new field: after the opening the bombing mission's song begins again in the second one | The lock lasts until a script takes it off, as on the PlayStation, and ends with a new or loaded game | `patch/src/field/field_loop.cpp.patch`, `opcode.cpp.patch`, `patch/src/main/main.cpp.patch` | Resolved |
| Shake that goes wild | The place in the table of random numbers is a signed byte: after 127 swings of the screen it reads in front of the table | It goes round the 256 numbers | `patch/src/field/ad_bk.cpp.patch` | Resolved |
| A line looked at straight on | A line compares the player's place with itself, so one who stands on it but beside its nearest point counts as facing it | It compares him with the nearest point | `patch/src/field/ad_human.cpp.patch` | Resolved |
| Division by zero | A colour fade, scroll or movement of 0 steps divides by zero and ends the program | It is over at once | `patch/src/field/ad_bk.cpp.patch`, `patch/src/field/fade.cpp.patch` | Resolved |
| Subtraction with a floor | Command 0x79 gives -32768 for nearly every result. No field uses it | It is held at -32768 only below that | `patch/src/field/opcode.cpp.patch` | Resolved |
| Window numbers above 32767 | The lower half of a number spoils the upper half | Both halves are kept | `patch/src/field/opcode.cpp.patch` | Resolved |
| Fourth layer in direct colours | Its tiles take their column from a counter that is always 0 | From the count of the tiles placed | `patch/src/field/ad_data.cpp.patch` | Resolved |
| Light from below | The three lights of a field's models and of the world map's leader and chocobo point the other way and turn with the camera | They stand still and come from where the PlayStation has them, worked out once in the model's first pose | `patch/src/lib/graphics/light`, `graphics_03`, `patch/src/lib/polygon/anm`, `patch/src/field/ad_obj`, `kawai_model`, `patch/src/wm/wmfile`, `wm_01` | Resolved |
| Vincent moves as Cloud | Five fields (ancnt1, the water altar, ancnt4, sea, sininb32, sky) name Cloud's standing, walking and running for him, and his arms and cape twist | His own three moves, as in all other fields | `tools/uncensor.py` | Resolved |
| Yuffie warp | A lost battle leaves its field in memory. In a saved game loaded after it, the win against Yuffie on the world map leads into that field's file, scripts and places instead of hers | The game over, and the way back to the title, clear it away: each field begins with its own file | `patch/src/main/main.cpp.patch`, `platform/pause/game.cpp` | Resolved |
| Colours of shining models | The store of a model's colours holds 300 points and nothing checks that | No model of the game has more | `src/field/field_13.cpp` | Open: harmless |

## World map

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Land appears in the wrong order | The nearest block is to load first, but a row of blocks is taken for 4 and holds 9 | All of the ground is there from the start | `patch/src/wm/wm_block.cpp.patch` | Resolved |
| Land comes in as squares | Only the 25 squares of ground around the player are drawn. Coasts and mountains beyond them stand higher than the horizon and appear a whole square at a time | Everything that rises over the horizon is drawn | `platform/gfx/world_land.cpp`, `patch/src/wm/bg_mesh.cpp.patch` | Resolved |
| Far away things sink twice | What stands on the ground is placed on ground that has already sunk behind the horizon, and is then sunk once more | It stands on the ground | `platform/gfx/world_land.cpp`, `patch/src/wm/entity.cpp.patch` | Resolved |

## Menus

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Magic defence of armour | The equip screen shows it, and battles leave it out: it is always 0 | It counts | `patch/src/menu/menu.cpp.patch` | Resolved |
| Materia vanishes | With 200 pieces in the stock, armour or a weapon with fewer slots throws the least valuable piece away without a word | The change is refused with the error sound until there is room | `patch/src/menu/equipmenu.cpp.patch` | Resolved |
| Held direction jumps | A new press of any button makes a direction that is held count again, so Confirm can move the cursor one step | Only the button itself counts as new | `patch/src/main/pad.cpp.patch` | Resolved |
| Cat's Bell | With young Cloud or Sephiroth in the party it writes behind the nine records of the characters | The right record is changed | `patch/src/menu/menu.cpp.patch` | Resolved |
| Windows as tall as the screen | The height is held by changing the width | The height is held | `patch/src/menu/font.cpp.patch` | Resolved |
| Born materia | The list holds 48 pieces and nothing checks that | A party can carry no more than 48 | `src/menu/menu.cpp` | Open: harmless |

## Battles: rules

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Sneak Attack with Phoenix or Revive | Who is revived at the start of a battle never gets a turn | Gets turns like everyone | `patch/src/battle/battle_12.cpp.patch` | Resolved |
| Pre-Emptive and back attacks | A mastered Pre-Emptive keeps back attacks away only when the last member of the party wears it | Whoever wears it | `patch/src/battle/party.cpp.patch` | Resolved |
| Elixir and Cover | An Elixir or Megalixir counts as a blow, and a member with Cover can jump in front of it | It reaches the member it was used on | `patch/src/battle/battle_47.cpp.patch` | Resolved |
| Five kinds of won items | The list holds four, and the fifth is written over the state of the attack | The list stops at four | `patch/src/battle/battle_01.cpp.patch` | Resolved |
| Orders for a manipulated enemy | The cursor for its own side starts on a member of the party | On the enemy | `patch/src/menu/btlmenu/target.cpp.patch` | Resolved |
| Item given back in battle | In a long list it can lie below the last row that can be reached | The last row is counted right | `patch/src/battle/battle_05.cpp.patch` | Resolved |
| Cait Sith's Transform | The new speed is worked out and never reaches the time gauge | It does | `patch/src/battle/battle_55.cpp.patch` | Resolved |
| Alive with 0 HP | Two drains in a row can leave an actor standing at 0 HP | Who is brought to 0 is dead | `patch/src/battle/battle_07.cpp.patch` | Resolved |
| Two halting statuses at once | Only one of them gets its timer | Both do | `patch/src/battle/enemy_killed.cpp.patch` | Resolved |
| Two W-Item on one member | Writes one place before the list of commands | Checked | `patch/src/battle/party.cpp.patch` | Resolved |
| More than sixteen commands | The list of a member's commands has no limit | It has | `patch/src/battle/party.cpp.patch` | Resolved |
| Value of Enemy Away | Never set. No screen shows it | Set | `patch/src/battle/party.cpp.patch` | Resolved |
| Full lists of animations and results | The entry behind the list is written | Held to the last one | `patch/src/battle/battle_09.cpp.patch` | Resolved |
| W-Item makes items | With W-Item the first item leaves the list when it is chosen. Each Cancel at the second one's target gives it back once more, and leaving the list, a change of member, sleep, death or the end of the battle loses it | It goes back once, when the list closes before the second is chosen | `patch/src/menu/btlmenu/btlmenu.cpp.patch` | Resolved |
| Damage overflow | Very strong attacks go past 32 bits and turn negative: the target dies at once, whatever its HP | The rule is worked out in full and ends at 9999 | `patch/src/battle/battle_52.cpp.patch` | Resolved |
| Transform costs the others their share | Whoever is joined to Cait Sith gets no AP and half the experience, and is missing on the results | They get all that a member who fought to the end gets | `patch/src/battle/battle_01.cpp.patch` | Resolved |
| Absorbing from a healing spell | HP Absorb and MP Absorb take points from the caster when the spell heals, or when the target absorbs its element | Healing absorbs nothing | `patch/src/battle/battle_47.cpp.patch` | Resolved |
| Mimic of a limit that is no longer set | A record can stay unset. No way to reach it was found | As it was | `src/battle/battle_25.cpp` | Open: harmless |
| A hundred effects at once | The next one is written before the list. No battle comes near | As it was | `src/battle/effect_common.cpp` | Open: harmless |

## Battles: pictures

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| The swirl before a battle | It is made for 30 steps a second and never waits for them, so it runs as fast as the machine | It takes 2.6 seconds, as on the PlayStation | `patch/src/main/swirl.cpp.patch` | Resolved |
| Animation files that end early | Some limit and enemy animation files have an entry of 4 bytes, and the game reads a whole record there, past the file's end | The memory behind a file is cleared, so the entry reads as empty | `patch/src/battle/battle3d/amptoanm.cpp.patch` | Resolved |
| Hyper Jump | The pieces of the breaking dome are drawn with a picture an earlier effect left behind, which may be gone: they are missing, or the game crashes | They have the picture of their own set | `patch/src/battle/limit3/h_jump.cpp.patch` | Resolved |
| Confu Missile | Its smoke and jet are mixed up, and the trail is missing | The trail is there | `patch/src/battle/special/yami.cpp.patch` | Resolved |
| Comet and Comet2 | The shadow under the stones is asked for and has no shape | It is there | `patch/src/battle/magic/comet.cpp.patch`, `patch/src/battle/magic/cometeo.cpp.patch` | Resolved |
| Faces of random brightness | Fourteen effects draw some three-cornered faces with a brightness that was never set, among them Ifrit, Kjata, Neo Bahamut, Odin, Alexander, Typhoon and Bio2. One face of Alexander takes a corner's colour from its neighbour | The brightness of the effect, as for its other faces | `patch/src/battle`: `limit2/meteo_r`, `limit2/night`, `magic/bio2`, `magic/bio3`, `magic/queig`, `summon/alexand`, `summon/ifu`, `summon/kjata`, `summon/lamu`, `summon/odin2`, `summon/tupon`, `summon/vahamut2`, `yasui/deadsef`, `yasui/sting` | Resolved |
| Goblin Punch | Its shards take length and speed along each other's axes | Each its own | `patch/src/battle/blue/goblinp.cpp.patch` | Resolved |
| Song | The notes sway by a number that was never set | By their distance | `patch/src/battle/special/utagoe.cpp.patch` | Resolved |
| Passing landscape | The ninth part of a moving stage never gets its place | It stands behind the eighth | `patch/src/battle/battle_draw.cpp.patch` | Resolved |
| Frog on an enemy, two fades, Tifa's trail | Unset values handed on, a task looked up in the wrong list, lists without a limit | Set, looked up and limited | `patch/src/battle/battle_status_effect.cpp.patch`, `patch/src/battle/effect_aura.cpp.patch`, `patch/src/battle/limit2/tifa1.cpp.patch` | Resolved |
| Demi3 | A pointer for four-cornered faces is never set. The shape has none | As it was | `src/battle/magic/grav5.cpp` | Open: harmless |
| Phoenix off-centre | For fifteen frames the camera hangs on a part of the bird whose place was never fetched | The place is fetched first | `patch/src/battle/summon/fenic.cpp.patch` | Resolved |
| Dying Sephiroth without eyes and mouth | They lie in one plane with the skin, and the skin wins by depth | They are drawn a little nearer | `patch/src/battle/yasui/deadsef.cpp.patch` | Resolved |
| Sword trails that come and go | Climhazzard and Odin never set one byte of the colour of the sword's trail. It is drawn when what lies in memory happens to fit | Always drawn | `patch/src/battle/limit/hazard.cpp.patch`, `patch/src/battle/summon/odin2.cpp.patch` | Resolved |
| Lights brighter than full | The PlayStation takes a light above its full brightness for full. Here the number goes round and the light is almost gone, as with the ball of attack 38 | Full brightness | `patch/src/battle/b3ddata.cpp.patch` | Resolved |
| Energy Shot | Dome, beam and ball stay at full light and end at once | They fade | `patch/src/battle/special/energy.cpp.patch` | Resolved |
| Triangle Attack closing | The pyramid turns inside out when its size goes below 0 | It stops at 0 | `patch/src/battle/special/triangle.cpp.patch` | Resolved |
| Time Damage | The bent picture of the screen is given back 10 frames before its end, so the last ripples are missing | It stays to the end | `patch/src/battle/special/timedmg.cpp.patch` | Resolved |
| Livewire | The axis of the streaks is never set and they are never drawn | They are there | `patch/src/battle/limit2/spark.cpp.patch` | Resolved |
| Fire3 on all | The light jumps from one brightness to another | It goes evenly | `patch/src/battle/magic/faiga3.cpp.patch` | Resolved |
| Fire2 on several | All flames share one count through their models, so with several targets some are passed over | Each has its own count | `patch/src/battle/magic/faira.cpp.patch` | Resolved |
| First drop of lava | Starts with an angle and a distance that were never set | Both are set | `patch/src/battle/special/magma2.cpp.patch` | Resolved |
| Pink rings | The way of the widest rings overflows late in the attack, and they leap away | They go on evenly | `patch/src/battle/special/pink.cpp.patch` | Resolved |
| Smoke of Hades | Clears the wrong list before it starts | The right one | `patch/src/battle/summon/hardeath.cpp.patch` | Resolved |
| One light for all targets | Snow Breath, frog rays and Wave Shot count one brightness for all targets together, so with several it runs too fast | Each target has its own | `patch/src/battle/special/cold1.cpp.patch`, `patch/src/battle/special/frog.cpp.patch`, `patch/src/battle/special/hado.cpp.patch` | Resolved |
| Tifa's rings and trails | The ring of Waterkick changes its size in a jump, and lines of the Beat Rush trail go astray | Even, and in their place | `patch/src/battle/limit2/tifa1.cpp.patch` | Resolved |
| Nightmare | The wind is drawn twice | Once | `patch/src/battle/limit2/night.cpp.patch` | Resolved |
| Clear Tranquil | Writes through a pointer that is 0 when its picture is missing | Checked | `patch/src/battle/limit2/meikyo.cpp.patch` | Resolved |
| Thrown greens | A leaf takes its fade from the one drawn before it | Each its own | `patch/src/battle/item/veget.cpp.patch` | Resolved |
| Frog Song | A note takes its light from the one drawn before it | Each its own | `patch/src/battle/blue/kaeru.cpp.patch` | Resolved |
| Shadow Flare | The ring is placed with the matrix of the effect before it | With its own | `patch/src/battle/blue/sflea.cpp.patch` | Resolved |
| Domes of napalm and rockets | A whole-number division leaves them in their first shape | They rise into a mushroom cloud, as on the PlayStation | `patch/src/battle/special/naparm.cpp.patch`, `patch/src/battle/special/roket.cpp.patch` | Resolved |
| Kueisa | Ring and ball share one brightness | Each its own | `patch/src/battle/special/kueisa.cpp.patch` | Resolved |
| Kiengiri | The flash is placed with a matrix that was not set | It is set | `patch/src/battle/special/kiengiri.cpp.patch` | Resolved |
| Haste | The clocks jump as they turn | They turn evenly | `patch/src/battle/magic/heist.cpp.patch` | Resolved |
| Quake2 and Quake3 | A piece or stone takes the darkness of the one drawn before it | Its own | `patch/src/battle/magic/queir.cpp.patch`, `patch/src/battle/magic/queig.cpp.patch` | Resolved |
| Super Nova | The ice turns in jumps, the clouds do not fade, and faces are drawn in the wrong order | Put right | `patch/src/battle/myoshiok/lasboss3.cpp.patch` | Resolved |
| Neo Bahamut's stones | The stones that break loose turn a sixteenth of their way and snap back again and again | They turn round, as those that fall later do | `patch/src/battle/summon/vahamut2.cpp.patch` | Resolved |
| Aire Tam Storm | The pillars of light stand at the first actors of the battle, not at the targets | At the targets | `patch/src/battle/weapon/weapon4.cpp.patch` | Resolved |
| Wall Shot | When all places for shards are taken, the next one is written at a wrong address | It takes the first place | `patch/src/battle/magic/hitmark.cpp.patch` | Resolved |

## Battles: attacks that go wrong from the second use on

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Big Brawl | Cid no longer jumps to the enemies, and no hit is heard or seen | Every use is like the first | `patch/src/battle/limit3/ranntou.cpp.patch` | Resolved |
| All Creation | No white flash, and the red of the beam is gone | Every use is like the first | `patch/src/battle/limit3/sinra.cpp.patch` | Resolved |
| Beta | The embers circle a point that moves further away each time | Every use is like the first | `patch/src/battle/blue/beata.cpp.patch` | Resolved |
| Toy Soldier | The guns do not flash | Every use is like the first | `patch/src/battle/battle_45.cpp.patch` | Resolved |
| Atomic Ray | Ball and ground start faded out | Every use is like the first | `patch/src/battle/special/atmic.cpp.patch` | Resolved |
| Blaster | The charge gets brighter, beam and shot darker each time | Every use is like the first | `patch/src/battle/special/b_2.cpp.patch` | Resolved |
| Ultima Beam | Bluer, and wave and ball darker each time | Every use is like the first | `patch/src/battle/special/tyokyu.cpp.patch` | Resolved |
| Oil | The jet has no width | Every use is like the first | `patch/src/battle/special/oil.cpp.patch` | Resolved |
| Triangle Attack | The pyramid is too bright | Every use is like the first | `patch/src/battle/special/triangle.cpp.patch` | Resolved |
| Electric Blast | The ball is nearly black | Every use is like the first | `patch/src/battle/special/s_bless.cpp.patch` | Resolved |
| Arm Shot | No flash | Every use is like the first | `patch/src/battle/special/shield.cpp.patch` | Resolved |
| Materia-jammer, Big Sound, Search Beam, Scorpion laser | Brighter each time | Every use is like the first | `patch/src/battle/special/jammer2.cpp.patch`, `patch/src/battle/special/daionpa.cpp.patch`, `patch/src/battle/special/sarchi.cpp.patch`, `patch/src/battle/special/scorp.cpp.patch` | Resolved |
| Four ground and lava attacks, Hot Spring | Brighter each time | Every use is like the first | `patch/src/battle/special/jibasiri.cpp.patch`, `patch/src/battle/special/kinzan.cpp.patch`, `patch/src/battle/special/magma.cpp.patch`, `patch/src/battle/special/magma2.cpp.patch`, `patch/src/battle/special/onsen.cpp.patch` | Resolved |
| Ball of the flying attack in `kueisa` | Starts with the next picture | Every use is like the first | `patch/src/battle/special/kueisa.cpp.patch` | Resolved |

## Fort Condor

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Twenty units | A twenty-first can be hired, and there is no place for it: the game writes through a pointer that was never set | Refused with the error sound | `patch/src/condor/condor_08.cpp.patch` | Resolved |
| Damage of 100 and more | Shows its last two digits | All of them | `patch/src/condor/condor_11.cpp.patch` | Resolved |
| The mouse at the edge | The view goes the wrong way at the lower and the right edge | It follows the pointer | `patch/src/condor/condor_06.cpp.patch` | Resolved |
| Opening | From the second battle on it fades in faster | Like the first | `patch/src/condor/condor_02.cpp.patch` | Resolved |
| Hire wheel, map picture | An angle is compared with a number of places, and a picture is freed at the wrong address | Put right | `patch/src/condor/condor_08.cpp.patch`, `patch/src/condor/cd_tim.cpp.patch` | Resolved |

## Submarine, snowboard and chase

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Torpedo warning | Sound and marker can point to the wrong side | To where the torpedo is | `patch/src/submarine/submarine_05.cpp.patch` | Resolved |
| Lowest alert | White, as a line is missing after the green | Green | `patch/src/submarine/submarine_01.cpp.patch` | Resolved |
| Torpedo bursts | The colours made for them are never used | They are | `patch/src/submarine/submarine.cpp.patch` | Resolved |
| Torpedo trails | Bands stray through the picture when a trail passes the camera | They do not | `patch/src/submarine/submarine_05.cpp.patch` | Resolved |
| Broken dome on the slope | The second piece never gets its rise, the first gets it twice | Each its own | `patch/src/snobo/snobo_07.cpp.patch`, `patch/src/snobo/snobo_08.cpp.patch` | Resolved |
| Bikes pushed the wrong way | When two touch in the chase, the turn of the road is looked up with a place 256 times too large. It is that of another piece of road, or of what lies in front of the first piece. The PlayStation does the same | The turn of the road where they are | `patch/src/highway/highway_03.cpp.patch` | Resolved |

## Files and films

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Sprite shapes without colours | Some sprite files have no colours, and the game copies them from address 0 | Zeros are copied | `platform/os/crt.cpp` | Resolved |
| Length of a film | Always looks on disc 1. Nothing asks for it | As it was | `src/movie/sm_movie.cpp` | Open: harmless |
