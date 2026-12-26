# Original bugs

What is wrong in the original PC release, found while the port was made, and what the port does
about it. `src/` keeps every one of them; the port's changes are in `native/patch`, the platform
layer and `native/tools`.

**Listed: 7. Resolved: 6. Open: 1.**

What the PC release censored is not listed here: see `config/script/uncensored.txt`.

## Fields

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Dark tiles light up | The PC release cannot darken with a background tile. In `cosmo2`, `jtempl`, `kuro_7` and `trnad_1` it adds the tiles that should darken, so shadows shine | They are taken away from the picture, as on the PlayStation | `patch/src/field/ad_data_rest.cpp.patch`, `platform/gfx/driver.cpp` | Resolved |
| Grey haze at the end | In `lastmap` the darkness Cloud falls through is a half see-through white, and the light in it is hidden | Darkness, with the light in it, from the disc's own tiles | `tools/uncensor.py` | Resolved |
| Missing flash | In `md_e1` the same tiles were moved off the screen | They are back in place, and the script fades them | `tools/uncensor.py` | Resolved |
| Animation with too few bones | In field 95 a model of 23 bones plays an animation of 21: the last two take their angles from whatever lies behind it | They keep an angle of 0 | `patch/src/lib/polygon/anm.cpp.patch` | Resolved |
| Colours of shining models | The store of a model's colours holds 300 points and nothing checks that | No model of the game has more | `src/field/field_13.cpp` | Open: harmless |

## Battles

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Animation files that end early | Some limit and enemy animation files have an entry of 4 bytes, and the game reads a whole record there, past the file's end | The memory behind a file is cleared, so the entry reads as empty | `patch/src/battle/battle3d/amptoanm.cpp.patch` | Resolved |

## Files and films

| Bug | Original | Now | Where | Status |
|---|---|---|---|---|
| Sprite shapes without colours | Some sprite files have no colours, and the game copies them from address 0 | Zeros are copied | `platform/os/crt.cpp` | Resolved |
