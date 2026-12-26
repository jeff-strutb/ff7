/* The battle arena between two battles: the windows it shows, the reels that turn, and what a handicap
 * does. Behind them the window that asks whether to leave a party that is still fighting. */
#include "ff7.h"
#include "battle_records.h"

#define NO_MATERIA -1
#define RED 4                           /* what GetMateriaColour says of a materia */
#define GREEN 9
#define MOST_HP 9999
#define REEL_PICTURE 32                 /* its width and height */
#define REEL_ROWS 3

/* The lengths of the lines and their places. The Japanese release writes the title of the points in small signs. */
#ifdef JAPAN
#define HANDICAP_LENGTH 17
#define WORRY_LENGTH 20
#define POINTS_X 208
#define DrawPointsTitleLow DrawMenuSignsLow
#define FIRST_ANSWER_X 111
#define SECOND_ANSWER_X 163
#else
#define HANDICAP_LENGTH 32
#define WORRY_LENGTH 34
#define POINTS_X 176
#define DrawPointsTitleLow DrawMenuTextLow
#define FIRST_ANSWER_X 44
#define SECOND_ANSWER_X (GetWorryAnswerWidthLow() + 76)
#endif

/* What the reels brought. The lower four are the statuses the next battle starts with. */
#define HEALS_HALF 0x10
#define NO_ITEMS 0x20

/* The next free place in the memory for packets. */
typedef union {
    void *any;
    SPRT *sprite;
} PacketPointer;

/* Fields of packets are written part by part. */
#define SET_XY(p, left, up) (p)->x0 = (left), (p)->y0 = (up)
#define SET_UV(p, across, down) (p)->u0 = (across), (p)->v0 = (down)
#define SET_SIZE(p, wide, high) (p)->w = (wide), (p)->h = (high)

/* Puts a member's menu back to its first line. */
#define RESET_MENU_PLACE(member) \
    do { \
        memberListPlaces[member].column = 0; \
        memberListPlaces[member].row = 0; \
    } while (0)

/* A member's place in one of its lists. */
typedef struct {
    u8 column;                          /* 0x000 */
    u8 row;                             /* 0x001 */
    u8 unk002[0x23E];                   /* 0x002 */
} MenuPlace;

extern u8 arenaStep;
extern u8 arenaFightsWon;
extern s32 arenaReels[];
extern s16 arenaReelPositions[];
extern u8 arenaReelsStopped[];
extern u8 reelButtonDelay;
extern u8 arenaHandicaps;
extern u8 arenaReelPalettes[];
extern u8 arenaGoOnText[];
extern u8 arenaAnswersText[];
extern u8 arenaCurrentPointsText[];
extern u8 arenaSlotStartText[];
extern u8 arenaPraiseText[];
extern u8 arenaHandicapTexts[][HANDICAP_LENGTH];
extern u8 worryTexts[][WORRY_LENGTH];
extern s32 battleMenuFrame;
extern MenuPlace memberListPlaces[];
extern s32 displayedHp[];
extern s32 displayedMp[];
extern PacketPointer next_packet;
extern u32 *menu_draw_list;
extern u16 menu_pad_pressed;
extern u8 isBattlePaused;

extern void SetSprt(void *p);
extern void SetShadeTex(void *p, s32 on);
extern u16 GetClut(s32 x, s32 y);
extern void AddPrim(void *list, void *p);
extern void UpdateCharacterStats(u8 member);
extern void ComputeMemberStats(s32 member);
extern s32 GetHours(s32 seconds);
extern s32 GetMateriaColour(s32 materia);
extern void DrawModeAdd();            /* to the screen, dither, page, the window's address */
extern s32 GetTextWidthLow(u8 *text);
extern void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 color);
extern void DrawMenuSignsLow(s32 x, s32 y, u8 *signs, s32 color);
extern void DrawReelShadingLow(s32 x, s32 y, s32 width, s32 height);
extern void DrawNumberLow(s32 x, s32 y, s32 number, s32 digits, s32 color);
extern void PlayBattleSoundVoice4(s32 sound);
extern void LimitDrawingToBattleWindow(s32 window);
extern s32 GetArenaReelRow(s32 value);
extern s32 GetWorryAnswerWidthLow(void);

/*
 * @routine battle 800E5978 DrawArenaWindowLow
 * WHAT IT DOES: Draws the arena's window for the step it is in, and turns the reels.
 * HOW: Step 0 asks whether to go on and shows the points. Step 1 draws one reel for each battle won, four
 *      pictures each, moves those that turn, and stops the last one at the button; one that is stopped
 *      turns on until a picture stands in its place. Steps 2, 3 and 5 show a text.
 * Entry: arenaStep is the step, arenaFightsWon the reels before the last. Exit: nothing.
 */
void DrawArenaWindowLow(void)
{
    s32 i;
    s32 j;
    s32 count;
    s32 left;
    s32 turned;
    s32 shift;
    s32 picture;
    s32 u;
    s32 v;
    s32 y;
    s32 points;
    RECT window;

    switch (arenaStep) {
    case 0:
        savedGame.arenaRound = arenaFightsWon + 1;
        DrawMenuTextLow(16, 8, arenaGoOnText, 7);
        DrawMenuTextLow(46, 28, arenaAnswersText, 7);
        points = savedGame.arenaPoints[0] + (savedGame.arenaPoints[1] << 8) + (savedGame.arenaPoints[2] << 16) +
                 (savedGame.arenaPoints[3] << 24);
        DrawPointsTitleLow(POINTS_X, 12, arenaCurrentPointsText, 5);
        DrawNumberLow(240, 28, points, 10, 7);
        break;
    case 1:
        count = arenaFightsWon + 1;
        left = 160 - count * 16;
        DrawReelShadingLow(left, 3, count * REEL_PICTURE, 50);
        for (i = 0; i < count; i++) {
            for (j = 0; j < 4; j++) {
                turned = arenaReelPositions[i] / 8 + 1;
                picture = arenaReels[i * REEL_ROWS + GetArenaReelRow((j - turned) % REEL_ROWS)] >> 24;
                y = j * REEL_PICTURE;
                u = picture % 5;
                v = picture / 5;
                u *= REEL_PICTURE;
                v *= REEL_PICTURE;
                shift = (arenaReelPositions[i] & 7) * 4 - 52;
                y += shift;
                SetSprt(next_packet.sprite);
                SetShadeTex(next_packet.sprite, 1);
                SET_XY(next_packet.sprite, left + i * REEL_PICTURE, y);
                SET_UV(next_packet.sprite, u, v);
                SET_SIZE(next_packet.sprite, REEL_PICTURE, REEL_PICTURE);
                next_packet.sprite->clut = GetClut(288, arenaReelPalettes[picture] + 480);
                AddPrim(menu_draw_list, next_packet.sprite++);
            }
        }
        window.x = 0;
        window.y = 0;
        window.w = 256;
        window.h = 256;
        DrawModeAdd(0, 1, 88, window); /* the window itself, where its address is asked for */
        LimitDrawingToBattleWindow(28);
        for (i = 0; i < count; i++) {
            if (!arenaReelsStopped[i]) {
                arenaReelPositions[i]++;
            } else if (arenaReelPositions[i] & 7) {
                arenaReelPositions[i]++;
            }
        }
        if (reelButtonDelay) {
            reelButtonDelay--;
        }
        if (menu_pad_pressed & 0x20 && !reelButtonDelay && !isBattlePaused) {
            arenaReelsStopped[arenaFightsWon] = 1;
            PlayBattleSoundVoice4(483);
        }
        break;
    case 2:
        DrawMenuTextLow(160 - GetTextWidthLow(arenaSlotStartText) / 2, 22, arenaSlotStartText, battleMenuFrame & 7);
        break;
    case 3:
        DrawMenuTextLow(137, 28, arenaHandicapTexts[0], 7);
        DrawMenuTextLow(85, 12, arenaHandicapTexts[(arenaReels[arenaFightsWon * REEL_ROWS + GetArenaReelRow((1 - arenaReelPositions[arenaFightsWon] / 8) % REEL_ROWS)] >> 24) + 1], battleMenuFrame & 7);
        break;
    case 5:
        DrawMenuTextLow(160 - GetTextWidthLow(arenaPraiseText) / 2, 12, arenaPraiseText, battleMenuFrame & 7);
        break;
    }
}

/*
 * @routine battle 800E5F30 FindArenaCharacter
 * WHAT IT DOES: Finds the character that fights in the arena.
 * HOW: The last filled place of the party.
 * Entry: nothing. Exit: the character; not set when the party is empty.
 */
s32 FindArenaCharacter(void)
{
    s32 i;
    s32 character;

    for (i = 0; i < PARTY; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            character = savedGame.partyMembers[i];
        }
    }
    return character;
}

/*
 * @routine battle 800E5F70 FindArenaMember
 * WHAT IT DOES: Finds the party place of the one that fights in the arena.
 * HOW: The last filled place.
 * Entry: nothing. Exit: the place; not set when the party is empty.
 */
s32 FindArenaMember(void)
{
    s32 i;
    s32 member;

    for (i = 0; i < PARTY; i++) {
        if (savedGame.partyMembers[i] != NOBODY) {
            member = i;
        }
    }
    return member;
}

/*
 * @routine battle 800E5FB4 DoesHandicapBreakMateria
 * WHAT IT DOES: Says whether a handicap breaks materia of a kind.
 * HOW: Handicaps 0 to 4 each break one kind, 5 breaks all.
 * Entry: the handicap, the kind as GetMateriaColour gives it. Exit: 1 when it breaks.
 */
s32 DoesHandicapBreakMateria(s32 handicap, s32 kind)
{
    s32 breaks;

    breaks = 0;
    switch (handicap) {
    case 0:
        if (kind == 4) {
            breaks = 1;
        }
        break;
    case 1:
        if (kind == 10) {
            breaks = 1;
        }
        break;
    case 2:
        if (kind == 5) {
            breaks = 1;
        }
        break;
    case 3:
        if (kind == 9) {
            breaks = 1;
        }
        break;
    case 4:
        if (kind == 8) {
            breaks = 1;
        }
        break;
    case 5:
        breaks = 1;
        break;
    }
    return breaks;
}

/*
 * @routine battle 800E6018 BreakArenaMateria
 * WHAT IT DOES: Takes away the materia of a character that a handicap breaks.
 * HOW: Looks at the eight of the weapon and the eight of the armour side by side.
 * Entry: the character, the handicap. Exit: nothing.
 */
void BreakArenaMateria(s32 character, s32 handicap)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (savedGame.characterRecords[character].weaponMateria[i] != NO_MATERIA) {
            if (DoesHandicapBreakMateria(handicap, GetMateriaColour(savedGame.characterRecords[character].weaponMateria[i]))) {
                savedGame.characterRecords[character].weaponMateria[i] = NO_MATERIA;
            }
        }
        if (savedGame.characterRecords[character].armorMateria[i] != NO_MATERIA) {
            if (DoesHandicapBreakMateria(handicap, GetMateriaColour(savedGame.characterRecords[character].armorMateria[i]))) {
                savedGame.characterRecords[character].armorMateria[i] = NO_MATERIA;
            }
        }
    }
}

/*
 * @routine battle 800E60F8 ApplyArenaHandicap
 * WHAT IT DOES: Gives the points for the reel that has stopped and does what its handicap says.
 * HOW: A picture's word holds the points in its lower 24 bits and the handicap above. Most handicaps change
 *      the saved character; level and HP that leave their range become 1. The member's values are then worked
 *      out again, and the handicaps that change those are applied again for every reel so far.
 * Entry: arenaFightsWon counts the reels. Exit: nothing; arenaHandicaps holds what the next battle has to do.
 */
void ApplyArenaHandicap(void)
{
    s32 reel;
    s32 points;
    s32 handicap;
    s32 character;
    s32 member;
    s32 i;

    reel = arenaFightsWon - 1;
    points = savedGame.arenaPoints[0] + (savedGame.arenaPoints[1] << 8) + (savedGame.arenaPoints[2] << 16) +
             (savedGame.arenaPoints[3] << 24);
    points += arenaReels[reel * REEL_ROWS + GetArenaReelRow((1 - arenaReelPositions[reel] / 8) % REEL_ROWS)] & 0xFFFFFF;
    savedGame.arenaPoints[0] = points;
    savedGame.arenaPoints[1] = points >> 8;
    savedGame.arenaPoints[2] = points >> 16;
    savedGame.arenaPoints[3] = points >> 24;
    handicap = arenaReels[reel * REEL_ROWS + GetArenaReelRow((1 - arenaReelPositions[reel] / 8) % REEL_ROWS)] >> 24;
    character = FindArenaCharacter();
    member = FindArenaMember();
    arenaHandicaps = 0;
    switch (handicap) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        BreakArenaMateria(character, handicap);
        RESET_MENU_PLACE(member);
        break;
    case 6:
        savedGame.characterRecords[character].accessory = NOBODY;
        break;
    case 10:
        savedGame.characterRecords[character].dexterity = savedGame.characterRecords[character].dexterity / 2;
        break;
    case 15:
        savedGame.characterRecords[character].hp -= GetHours(savedGame.playSeconds) * 30;
        break;
    case 16:
        savedGame.characterRecords[character].level -= 5;
        break;
    case 17:
        savedGame.characterRecords[character].level -= 10;
        break;
    case 18:
        savedGame.characterRecords[character].baseHp = savedGame.characterRecords[character].baseHp / 2;
        break;
    case 19:
        savedGame.characterRecords[character].baseMp = savedGame.characterRecords[character].baseMp / 2;
        break;
    case 20:
        savedGame.characterRecords[character].baseHp = savedGame.characterRecords[character].baseHp / 2;
        savedGame.characterRecords[character].baseMp = savedGame.characterRecords[character].baseMp / 2;
        break;
    case 21:
        savedGame.characterRecords[character].mp = 0;
        break;
    case 23:
        arenaHandicaps |= HEALS_HALF;
        break;
    case 12:
        arenaHandicaps |= 2;
        break;
    case 13:
        arenaHandicaps |= 4;
        break;
    case 14:
        arenaHandicaps |= 8;
        break;
    }
    if (savedGame.characterRecords[character].level > 100 || !savedGame.characterRecords[character].level) {
        savedGame.characterRecords[character].level = 1;
    }
    if (savedGame.characterRecords[character].hp > MOST_HP || !savedGame.characterRecords[character].hp) {
        savedGame.characterRecords[character].hp = 1;
    }
    ComputeMemberStats(member);
    UpdateCharacterStats(member);
    for (i = 0; i < arenaFightsWon; i++) {
        handicap = arenaReels[i * REEL_ROWS + GetArenaReelRow((1 - arenaReelPositions[i] / 8) % REEL_ROWS)] >> 24;
        switch (handicap) {
        case 7:
            arenaHandicaps |= NO_ITEMS;
            break;
        case 8:
            memberBattleRecords[member].defense = memberBattleRecords[member].defense / 2;
            break;
        case 9:
            memberBattleRecords[member].attack = memberBattleRecords[member].attack / 2;
            break;
        case 11:
            memberBattleRecords[member].weapon.accuracy = memberBattleRecords[member].weapon.accuracy / 2;
            break;
        }
    }
    displayedHp[member] = memberBattleRecords[member].hp << 8;
    displayedMp[member] = memberBattleRecords[member].mp << 8;
    RESET_MENU_PLACE(member);
}

/*
 * @routine battle 800E6848 DrawWorryWindowLow
 * WHAT IT DOES: Draws the window that asks whether to look after the other party.
 * HOW: The question and its two answers side by side.
 * Entry: nothing. Exit: nothing.
 */
void DrawWorryWindowLow(void)
{
    DrawMenuTextLow(16, 8, worryTexts[0], 7);
    DrawMenuTextLow(FIRST_ANSWER_X, 28, worryTexts[1], 7);
    DrawMenuTextLow(SECOND_ANSWER_X, 28, worryTexts[2], 7);
}
