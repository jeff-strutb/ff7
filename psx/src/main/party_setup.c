/* @build old late G8 */
/* Makes the party ready: its values and portraits, the settings of a new game, and the Cat's Bell. */
#include "menu_records.h"

#define PROGRAM_LIMIT 7                 /* the menu program with the limit breaks */
#define CATS_BELL 315                   /* gives HP while its wearer walks */
#define USUAL_SPEED 128
#define USUAL_OPTIONS 65
#define PALETTE_X 384
#define PORTRAIT_X 960
#define PORTRAIT_Y 312
#define PORTRAIT_HEIGHT 48

/* The settings, a part of the saved game. */
typedef struct {
    /* 0x00 */ u8 battleSpeed;
    /* 0x01 */ u8 battleMessageSpeed;
    /* 0x02 */ u16 optionFlags;
    /* 0x04 */ u8 buttons[16];
    /* 0x14 */ u8 fieldMessageSpeed;
    /* 0x15 */ u8 unk15;
} Settings;                             /* 0x16 bytes */

extern Settings game_settings[];
extern s32 portrait_files[];                /* pairs of words: where a portrait lies on the disc, its length */
extern u8 materia_kind_colours[];                 /* the colours of the kinds of materia */
extern u8 materia_type_kinds[];                 /* the kind by the low half of the type */

extern s32 BreakDraw(void);
extern s32 IsIdleGPU(s32 mode);
extern void ItemMenuPictureRun(void);
extern void HealMemberHp(s32 member, s16 points);
extern void PictureFileLoad(void *file, s32 x, s32 y, s32 paletteX, s32 paletteY);
extern void LoadPartyLimits(void);

/*
 * @routine main 8002603C GetMateriaColour
 * WHAT IT DOES: Gives the colour in which a materia is drawn.
 * HOW: The low half of its type says the kind, and each kind has a colour.
 * Entry: the materia's number. Exit: the colour.
 */
s32 GetMateriaColour(materia)
u8 materia;
{
    return materia_kind_colours[materia_type_kinds[materia_records[materia].materiaType & 0xF]];
}

/*
 * @routine main 80026090 UpdatePartyLimits
 * WHAT IT DOES: Brings the limit breaks in memory in line with the party.
 * HOW: Loads the program of the limit menu and runs a part of it.
 * Entry: nothing. Exit: party_limits_stale is 0.
 */
void UpdatePartyLimits(void)
{
    while (DiscStep()) {
    }
    MenuProgramLoad(PROGRAM_LIMIT);
    while (DiscStep()) {
    }
    LoadPartyLimits();
    party_limits_stale = 0;
}

/*
 * @routine main 800260DC ComputePartyStats
 * WHAT IT DOES: Works out the values of the whole party and loads its portraits.
 * HOW: The palettes go where other pictures have theirs, so these are kept and given back. Waits until
 * the disc and the graphics chip are at rest.
 * Entry: nothing. Exit: nothing.
 */
void ComputePartyStats(void)
{
    RECT area;
    u8 kept[0x1200];
    u8 file[0x1000];
    s32 i;
    s32 character;

    while (DiscStep()) {
    }
    DrawSync(0);
    AllPalettesStore(kept);
    DrawSync(0);
    for (i = 0; i < PARTY_SIZE; i++) {
        character = party_members[i];
        if (character != NOBODY) {
            ComputeMemberStats(i);
            UpdateCharacterStats(i);
            UpdatePartyWideBonuses();
            DiscReadWait(portrait_files[character * 2], portrait_files[character * 2 + 1], file, 0);
            PictureFileLoad(file, PORTRAIT_X, i * PORTRAIT_HEIGHT + PORTRAIT_Y, PALETTE_X, i);
            DrawSync(0);
        }
    }
    SET_RECT(area, PALETTE_X, 0, 256, PARTY_SIZE);
    StoreImage(&area, party_palettes[0]);
    DrawSync(0);
    AllPalettesLoad(kept);
    DrawSync(0);
    VSync(6);
    while (BreakDraw() == -1) {
    }
    while (IsIdleGPU(1)) {
    }
}

/*
 * @routine main 80026258 ResetMenuSettings
 * WHAT IT DOES: Sets the party's values and the settings of a new game: speeds, options and buttons.
 * HOW: All speeds in the middle, and each button does what its own place says.
 * Entry: nothing. Exit: nothing.
 */
void ResetMenuSettings(void)
{
    s32 i;
    u8 *button;

    party_limits_stale = 0;
    PadStart();
    UpdatePartyLimits();
    ItemMenuPictureRun();
    ComputePartyStats();
    game_settings[0].battleSpeed = USUAL_SPEED;
    game_settings[0].battleMessageSpeed = USUAL_SPEED;
    game_settings[0].fieldMessageSpeed = USUAL_SPEED;
    game_settings[0].optionFlags = USUAL_OPTIONS;
    for (i = 15, button = &game_settings[0].buttons[15]; i >= 0; i--) {
        *button-- = i;
    }
}

/*
 * @routine main 800262D8 HealCatsBellWearers
 * WHAT IT DOES: Gives HP to each member who wears the Cat's Bell, as each few steps do.
 * HOW: Adds 3 and clears the lowest bit, unless the HP are full. The saved HP that are made even belong to
 * the record with the character's own number, not to the one its table names.
 * Entry: nothing. Exit: nothing.
 */
void HealCatsBellWearers(void)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (party_members[i] != NOBODY
            && character_records[characterRecordNumbers[party_members[i]]].accessory + FIRST_ACCESSORY == CATS_BELL) {
            HealMemberHp(i, 3);
            if (memberBattleRecords[i].hp != memberBattleRecords[i].maxHp) {
                memberBattleRecords[i].hp &= 0xFFFE;
                character_records[party_members[i]].hp &= 0xFFFE;
            }
        }
    }
}
