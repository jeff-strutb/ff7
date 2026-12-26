/* A plain screen to put any character into the party. Nothing in the game is known to open it: it looks
 * like a tool of the makers. */
#include "../menu.h"

#define CHARACTERS 9
#define PORTRAITS 11                    /* numbers that can be chosen, besides the empty place */
#define IN_COLUMN 5                     /* portraits below each other in video memory */
#define PORTRAIT_SIZE 48
#define LINE 56                         /* height of a member's window */
#define LEFT 80
#define BACK_ROW 24                     /* the portrait stands further right in the back row */

#define SET_RECT(r, left, top, width, height) \
    (r).x = (left), (r).y = (top), (r).w = (width), (r).h = (height)

extern s32 party_limits_stale;                  /* the limit breaks in memory are not those of the party */
extern u8 party_palettes[][0x200];          /* the palettes of the party's portraits */
extern s32 party_edit_row;                  /* the line of the cursor */
extern u8 party_edit_kept_palettes[];                 /* what was in video memory: palettes */
extern u8 party_edit_kept_pictures[];                 /* and pictures */

extern s32 DrawSync(s32 mode);
extern void DrawCharacterPortraitLow(s32 x, s32 y, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, s32 character, s32 seeThrough);
extern void MenuPictureAreaStore(u8 *to);
extern void MenuPictureAreaLoad(u8 *from);
extern void AllPalettesStore(u8 *to);
extern void AllPalettesLoad(u8 *from);
extern void PartyPalettesLoad(u8 *from);
extern void PortraitsLoadAll(void);
extern void ComputePartyStats(void);

/*
 * @routine patymenu 801D0198 PartyEditOpen
 * WHAT IT DOES: Opens the screen.
 * HOW: Keeps the parts of video memory that the portraits of all characters take, then loads those.
 * Entry: nothing. Exit: nothing.
 */
void PartyEditOpen(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */

    MenuPictureAreaStore(party_edit_kept_pictures);
    DrawSync(0);
    AllPalettesStore(party_edit_kept_palettes);
    DrawSync(0);
    PortraitsLoadAll();
    DrawSync(0);
}

/*
 * @routine patymenu 801D01F0 PartyEditRestoreVideo
 * WHAT IT DOES: Puts video memory back as the other menus need it.
 * HOW: The palettes of the new party, then the parts that were kept.
 * Entry: nothing. Exit: nothing.
 */
void PartyEditRestoreVideo(void)
{
    PartyPalettesLoad(party_palettes[0]);
    DrawSync(0);
    MenuPictureAreaLoad(party_edit_kept_pictures);
    DrawSync(0);
    AllPalettesLoad(party_edit_kept_palettes);
    DrawSync(0);
}

/*
 * @routine patymenu 801D0250 PartyEditUpdate
 * WHAT IT DOES: One picture of the screen: draws the three places of the party and does what the buttons
 *      ask.
 * HOW: Up and down choose the place, left and right the character, Circle changes between front and back
 *      row. After 10 comes the empty place, 255. Cross leaves and works out the values of the new party.
 * Entry: nothing. Exit: nothing.
 */
void PartyEditUpdate(void)
{
    RECT area;
    RECT window;
    s32 i;

    DrawMenuTitleLow(menu_picture);
    DrawWindowHand(16, party_edit_row * LINE + 52);
    for (i = 0; i < PARTY_SIZE; i++) {
        if ((s8)savedGame.partyMembers[i] != -1 && savedGame.partyMembers[i] < CHARACTERS) {
            DrawMenuTextLow(160, i * LINE + 56, savedGame.characterRecords[savedGame.partyMembers[i]].name,
                          COLOUR_WHITE);
        } else {
            DrawNumberLow(160, i * LINE + 56, savedGame.partyMembers[i], 5, COLOUR_WHITE);
        }
        if ((s8)savedGame.partyMembers[i] != -1 && savedGame.partyMembers[i] < CHARACTERS) {
            DrawCharacterPortraitLow(((savedGame.characterRecords[savedGame.partyMembers[i]].row ^ 1) & 1) * BACK_ROW + LEFT,
                          i * LINE + 36, PORTRAIT_SIZE, PORTRAIT_SIZE,
                          savedGame.partyMembers[i] >= IN_COLUMN ? PORTRAIT_SIZE : 0,
                          savedGame.partyMembers[i] % IN_COLUMN * PORTRAIT_SIZE, PORTRAIT_SIZE, PORTRAIT_SIZE,
                          savedGame.partyMembers[i], 0);
        }
        SET_RECT(window, 0, 0, 256, 256);
        DrawModeAdd(0, 1, 127, &window);
        SetMenuRect(&area, 0, i * LINE + 32, 364, LINE);
        DrawMenuWindowLow(&area);
    }
    if (menu_pad_repeated & BUTTON_DOWN) {
        party_edit_row = (party_edit_row + 1) % PARTY_SIZE;
    }
    if (menu_pad_repeated & BUTTON_UP) {
        party_edit_row--;
        if (party_edit_row < 0) {
            party_edit_row = PARTY_SIZE - 1;
        }
    }
    if (menu_pad_repeated & BUTTON_RIGHT) {
        savedGame.partyMembers[party_edit_row]++;
        if (savedGame.partyMembers[party_edit_row] == PORTRAITS) {
            savedGame.partyMembers[party_edit_row] = NOBODY;
        }
    }
    if (menu_pad_repeated & BUTTON_LEFT) {
        savedGame.partyMembers[party_edit_row]--;
        if ((s8)savedGame.partyMembers[party_edit_row] == -2) {
            savedGame.partyMembers[party_edit_row] = PORTRAITS - 1;
        }
    }
    if (menu_pad_repeated & BUTTON_CIRCLE) {
        savedGame.characterRecords[savedGame.partyMembers[party_edit_row]].row ^= 1;
    }
    if (menu_pad_repeated & BUTTON_CROSS) {
        StartMenuTransition(5, 0);
        SetMenuScreen(0);
        ComputePartyStats();
        party_limits_stale = 1;
        PartyEditRestoreVideo();
    }
}
