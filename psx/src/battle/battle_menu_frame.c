/* The battle menu, picture by picture: the change between the two pictures, the drawing of the menu while the battle
 * is worked out, and the pause. */
#include "menu_drawing.h"

#define SOUND_PAUSE_ENDS 152
#define SOUND_PAUSE 153
#define BATTLE_RUNS 4                   /* the state of the battle in which it can be paused */
#define OTHER_PICTURE (battle_frame_side == 0 ? 1 : 0)

/* What the battle begins with, as the drawing sees it. */
typedef struct {
    u8 unk000[0x14E];                   /* 0x000 */
    s16 readyMembers;                   /* 0x14E  the members that wait for a command, one bit each */
} BattleView;

/* Joins the end of one short list to the beginning of the next, in the picture that is complete. */
#define JOIN_LISTS(end, next) \
    battle_frames[OTHER_PICTURE].end = (u32)(battle_frame_side == 0 ? &battle_frames[1].next : &battle_frames[0].next) & 0xFFFFFF

extern u8 battle_paused;
extern volatile u8 isBattlePaused;
extern u16 menu_pad_pressed;
extern s32 battle_picture_changed;
extern u16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern u32 battle_menu_lists[][64];
extern u32 target_hand_lists[][4];
extern DR_ENV menu_area_packet;
extern TILE menu_ground_tiles[];
extern s32 shown_frame_side;
extern s32 menu_buffer_side;
extern volatile s32 battleMenuFrame;
extern s32 battle_menu_list_count;
extern s16 readyMembersShown;
extern u8 battle_picture_refreshes;
extern s32 battle_menu_list[];
extern BattleFrame *battle_frame;
extern u8 hitsShownStart;
extern BattleView battleSetup;
extern u8 battleShowState;

/* Sony's library. */
extern s32 VSync(s32 mode);
extern s32 DrawSync(s32 mode);
extern void InitGeom(void);
extern void SetGeomOffset(s32 x, s32 y);
extern void SetGeomScreen(s32 distance);
extern void ClearImage(RECT *area, u8 r, u8 g, u8 b);
extern void ClearOTag(u32 *list, s32 length);
extern void DrawOTag(u32 *list);
extern s32 BreakDraw(void);
extern void ContinueDraw(u32 *list, s32 broken);
extern s32 IsIdleGPU(s32 tries);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);

/* The kernel's and the rest of the battle. */
extern void PadUpdateBattle(void);
extern s32 PadUpdateMenus(void);
extern void RunSoundCommand(void);
extern void UpdateAtbGauges(void);
extern void HideBattlePointer(void);
extern void DrawBattleTargetPointerLow(u32 *list);
extern void BattleMenuPrepareDraw(void);
extern void DrawBattleWindowsLow(u32 *list);
extern void UpdateBattleMenu(void);

/*
 * @routine battle 800D8A2C ClearBattleMenuValueList
 * WHAT IT DOES: Empties a list of numbers. Nothing is known to call it.
 * HOW: Sets their count to 0.
 * Entry: nothing. Exit: battle_menu_list_count.
 */
void ClearBattleMenuValueList(void)
{
    battle_menu_list_count = 0;
}

/*
 * @routine battle 800D8A3C AddBattleMenuValue
 * WHAT IT DOES: Puts a number at the end of that list. Nothing is known to call it.
 * HOW: Writes it behind the last one and counts it.
 * Entry: the number. Exit: battle_menu_list and battle_menu_list_count.
 */
void AddBattleMenuValue(s32 value)
{
    battle_menu_list[battle_menu_list_count++] = value;
}

/*
 * @routine battle 800D8A70 BattleMenuEmptyCallC
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void BattleMenuEmptyCallC(void)
{
}

/*
 * @routine battle 800D8A78 SetBattleMenuRate
 * WHAT IT DOES: Sets how many screen refreshes one picture of the battle lasts.
 * HOW: Keeps the number for the wait at the change of pictures.
 * Entry: the number. Exit: battle_picture_refreshes.
 */
void SetBattleMenuRate(s32 refreshes)
{
    battle_picture_refreshes = refreshes;
}

/*
 * @routine battle 800D8A88 SwapBattleDrawBuffers
 * WHAT IT DOES: Makes the other of the two pictures the one that is worked on.
 * HOW: Waits until the drawing is done and the picture has been shown long enough.
 * Entry: nothing. Exit: what the wait gives back; battle_frame and battle_frame_side.
 */
s32 SwapBattleDrawBuffers(void)
{
    s32 time;

    DrawSync(0);
    time = VSync(battle_picture_refreshes);
    battle_frame = battle_frame == battle_frames ? &battle_frames[1] : battle_frames;
    battle_frame_side ^= 1;
    return time;
}

/*
 * @routine battle 800D8AF0 PlayBattlePauseSound
 * WHAT IT DOES: Plays a sound of the pause.
 * HOW: Writes the number three times, as the command, the sound of the left side and that of the right side.
 * Entry: the number. Exit: nothing.
 */
void PlayBattlePauseSound(sound)
    u16 sound;
{
    sound_command = sound;
    sound_first_value = sound;
    sound_second_value = sound;
    RunSoundCommand();
}

/*
 * @routine battle 800D8B2C CancelBattlePause
 * WHAT IT DOES: Ends the pause of the battle.
 * HOW: Plays its sound only when the battle was paused.
 * Entry: nothing. Exit: isBattlePaused.
 */
void CancelBattlePause(void)
{
    if (isBattlePaused) {
        PlayBattlePauseSound(SOUND_PAUSE_ENDS);
    }
    isBattlePaused = 0;
}

/*
 * @routine battle 800D8B60 JoinBattleDrawingLists
 * WHAT IT DOES: Joins the lists of the complete picture into one.
 * HOW: The end of each list gets the address of the next one's beginning. The things by depth stand between the short
 *      lists.
 * Entry: battle_frame_side says which picture is worked on; the other is complete. Exit: the lists.
 */
void JoinBattleDrawingLists(void)
{
    JOIN_LISTS(layers[13], layers[0]);
    JOIN_LISTS(layers[1], layers[2]);
    JOIN_LISTS(layers[3], depths[0xFFF]);
    JOIN_LISTS(depths[0], layers[12]);
    JOIN_LISTS(layers[4], layers[29]);
    JOIN_LISTS(layers[30], layers[31]);
}

/*
 * @routine battle 800D8D78 RunBattleMenu
 * WHAT IT DOES: Draws the battle menu, reads the buttons and works the menu for one step.
 * HOW: It runs beside the battle, also while the battle's own picture is still being drawn. When the battle has
 *      finished a picture, that is shown and its drawing begins. The menu's lists are then pushed in between: the
 *      drawing is broken off, the menu's list is drawn and the rest goes on behind it. First the hand at the target, then
 *      the black ground and the windows. The start button pauses the battle, which also stops the gauges.
 * Entry: nothing. Exit: how many steps there were; battleMenuFrame.
 */
s32 RunBattleMenu(void)
{
    s32 broken;

    battle_picture_changed = 0;
    if (shown_frame_side != battle_frame_side) {
        battle_picture_changed = 1;
        PutDispEnv(&battle_frame->display);
        PutDrawEnv(&battle_frame->drawing);
        if (!hitsShownStart) {
            ClearImage(&battle_frame->drawing.clip, battle_frame->drawing.r0, battle_frame->drawing.g0,
                       battle_frame->drawing.b0);
        }
        JoinBattleDrawingLists();
        DrawOTag(battle_frame_side == 0 ? &battle_frames[1].layers[28] : &battle_frames[0].layers[28]);
        readyMembersShown = battleSetup.readyMembers;
        HideBattlePointer();
        battle_menu_list_count = 0;
    }
    menu_buffer_side ^= 1;
    BattleMenuPrepareDraw();
    ClearOTag(target_hand_lists[menu_buffer_side], 2);
    ClearOTag(battle_menu_lists[menu_buffer_side], 64);
    broken = BreakDraw();
    if (broken != -1) {
        DrawBattleTargetPointerLow(target_hand_lists[menu_buffer_side]);
        while (IsIdleGPU(1)) {
        }
        ContinueDraw(target_hand_lists[menu_buffer_side], broken);
    }
    setTile(&menu_ground_tiles[menu_buffer_side]);
    SET_XY(&menu_ground_tiles[menu_buffer_side], 0, 0);
    SET_SIZE(&menu_ground_tiles[menu_buffer_side], SCREEN_WIDTH, MENU_HEIGHT);
    SET_RGB(&menu_ground_tiles[menu_buffer_side], 0, 0, 0);
    AddPrim(battle_menu_lists[menu_buffer_side], &menu_ground_tiles[menu_buffer_side]);
    SetDefDrawEnv(&menu_drawing_environment, 0, battle_frame_side == 0 ? MENU_TOP_LOWER : MENU_TOP, SCREEN_WIDTH, MENU_HEIGHT);
    menu_drawing_environment.isbg = 0;
    menu_drawing_environment.dfe = 1;
    SetDrawEnv(&menu_area_packet, &menu_drawing_environment);
    AddPrim(battle_menu_lists[menu_buffer_side], &menu_area_packet);
    DrawBattleWindowsLow(&battle_menu_lists[menu_buffer_side][1]);
    broken = BreakDraw();
    if (broken != -1) {
        while (IsIdleGPU(1)) {
        }
        ContinueDraw(battle_menu_lists[menu_buffer_side], broken);
    }
    PadUpdateMenus();
    if (shown_frame_side != battle_frame_side) {
        shown_frame_side = battle_frame_side;
        PadUpdateBattle();
        battle_paused = isBattlePaused;
    }
    if (!isBattlePaused) {
        UpdateBattleMenu();
    }
    if (menu_pad_pressed & BUTTON_START && battleShowState == BATTLE_RUNS) {
        isBattlePaused ^= 1;
        PlayBattlePauseSound(isBattlePaused ? SOUND_PAUSE : SOUND_PAUSE_ENDS);
    }
    if (!isBattlePaused) {
        UpdateAtbGauges();
    }
    battleMenuFrame += 1;
    return battleMenuFrame;
}

/*
 * @routine battle 800D91DC SetBattleMenuScreen
 * WHAT IT DOES: Sets the screen up for a battle.
 * HOW: The middle of the picture is where the middle of the view is drawn. Both pictures lie one above the other, 240
 *      lines apart, each drawn while the other is shown. Everything is made black once. The stage leaves out the lowest 74
 *      lines, which the menu has, and the upper and lower 8 of the rest.
 * Entry: width and height of the screen, how far away it is, the colour behind the stage. Exit: battle_frames.
 */
void SetBattleMenuScreen(s32 width, s32 height, s32 distance, s32 red, u8 green, u8 blue)
{
    PadUpdateMenus();
    PadUpdateBattle();
    InitGeom();
    SetGeomOffset(width / 2, height / 2);
    SetGeomScreen(distance);
    SetDefDrawEnv(&battle_frames[0].drawing, 0, 0, SCREEN_WIDTH, 472);
    battle_frames[0].drawing.isbg = 1;
    battle_frames[0].drawing.dfe = 1;
    PutDrawEnv(&battle_frames[0].drawing);
    VSync(0);
    SetDefDrawEnv(&battle_frames[0].drawing, 0, 0, width, height - MENU_HEIGHT);
    SetDefDrawEnv(&battle_frames[1].drawing, 0, PICTURE_HEIGHT, width, height - MENU_HEIGHT);
    SetDefDispEnv(&battle_frames[0].display, 0, PICTURE_HEIGHT, width, height);
    SetDefDispEnv(&battle_frames[1].display, 0, 0, width, height);
    battle_frames[0].drawing.clip.y += 8;
    battle_frames[0].drawing.clip.h -= 8;
    battle_frames[0].drawing.isbg = battle_frames[1].drawing.isbg = 0;
    battle_frames[0].drawing.dfe = battle_frames[1].drawing.dfe = 0;
    battle_frames[0].drawing.dtd = battle_frames[1].drawing.dtd = 1;
    battle_frames[1].drawing.r0 = battle_frames[0].drawing.r0 = red;
    battle_frames[0].drawing.g0 = green;
    battle_frames[0].drawing.b0 = blue;
    battle_frames[1].drawing.g0 = green;
    battle_frames[1].drawing.b0 = blue;
    battle_frames[1].drawing.clip.y += 8;
    battle_frames[1].drawing.clip.h -= 8;
}

/*
 * @routine battle 800D93DC BattleMenuFrameNothing
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void BattleMenuFrameNothing(void)
{
}
