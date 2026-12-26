/* The field program: the drawing areas, and the loop from field to field. */
#include "ff7.h"
#define SHARED volatile
#include "field_loop.h"

/* What the sound program is asked for. */
typedef struct {
    s16 command;
    s32 firstParam;         /* 0x04 */
    s32 secondParam;        /* 0x08 */
} SoundCommand;

#define FILE_PLACE ((void *)0x80114FE4)
#define PICTURE_PLACE ((void *)0x80128000)

/* The seven parts of the field file. The words at its start say where each lies. */
#define SECTION(n) ((void *)(0x80114FE4 + (n) * 4))

extern s16 preloadState;
extern s16 field_number;
extern FieldTriggers **trigger_section;
extern s16 **encounter_section;
extern ModelList **model_section;
extern FieldTriggers *field_lines;
extern s16 *encounter_tables;
extern ModelList *model_list;
extern ModelEntry *model_entries;
extern s16 kept_field;
extern s16 preloadField;
extern FieldState field_state;
extern volatile s16 movieInUse;
extern FieldBuffer field_buffers[];
extern DRAWENV draw_settings[];
extern DRAWENV scene_areas[];
extern DRAWENV layer3_areas[];
extern DRAWENV layer4_areas[];
extern DRAWENV after_layer3_areas[];
extern DRAWENV after_layer4_areas[];
extern DISPENV display_settings[];
extern volatile s16 last_game_mode;
extern volatile s16 blank_picture;
extern volatile s16 game_mode;
extern volatile s16 screen_buffer;
extern u8 loading_fade;
extern s16 screen_blank_passed;
extern void **script_section;
extern void *walkmeshSection;
extern void *tile_section;
extern void *fieldCameraSection;
extern u8 closeWindowsPending;
extern u8 randomBattlePending;
extern u8 encounterStepCount;
extern u16 encounter_danger;
extern s16 scriptScrolls;
extern s16 fieldScrollX;
extern s16 fieldScrollY;
extern FieldModelState field_models[];
extern u8 rainSetting;
extern u8 rain_level;
extern s8 own_drawing_state[];
extern u8 watch_lines[];
extern u8 battle_request_flags;
extern SoundCommand sound_command;

s32 DiscRead(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscStep(void);
void FileUnpack(void *from, void *to);
void DiscStop(void);
void FadeInit(void);
void ScreenCopyToOther(void);
void RunSoundCommand(void);
void FieldModelsNothing(void);
void InitFieldEvents(FieldState *state, FieldModelState *models, void *script);
void RemoveUnusedModels(void);
void ClearFieldLineFacing(void *lines);
void ResetBackgroundTriggers(void *lines);
void ArrowSpritesInit(void *sprites, DR_MODE *mode);
void FieldPicturesSend(s32 unused, u32 *file);
void FieldFilesRead(void);
void NextFieldDrop(void);
s32 UpdateField(void);
void ClearOTagR(u32 *ot, s32 count);
void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void PutDispEnv(DISPENV *env);
void PutDrawEnv(DRAWENV *env);
s32 ClearImage(RECT *area, s32 r, s32 g, s32 b);
s32 DrawSync(s32 mode);
s32 VSync(s32 mode);

/* One area for each picture; they lie one below the other in video memory. */
#define PLACE_AREAS(envs) \
    SetDefDrawEnv(&envs[0], 0, 8, 320, 224); \
    SetDefDrawEnv(&envs[1], 0, 240, 320, 224)

/*
 * @routine field 800A16CC EnterField
 * WHAT IT DOES: The field program: makes the drawing areas, then runs field after field until another program is due.
 * HOW: Six areas for each of the two pictures: the scene, layers 3 and 4, and the scene again after each. last_game_mode
 *      says what ran before. After the menu, number 5, and after 13 the field's data still lie in memory and are not
 *      read again. A field that begins anew gets a fresh state and its scripts start. When the loop of one field
 *      ends, the request in its state says what comes. Request 1 is another field, where numbers 1 to 64 stand for
 *      the world map; request 12 is another game, which the state of the first group of tiles names.
 * Entry: last_game_mode. Exit: game_mode names the program that is due: 3 the world map, 5 the menu, 6 to 11 and 14 the
 *      other games, 13 and 16 as UpdateField left it.
 */
void EnterField(void)
{
    RECT all = { 0, 0, 480, 472 };
    s32 none;
    s8 *slot;
    s32 i;

    ClearOTagR(&field_buffers[0].endOt, 1);
    ClearOTagR(&field_buffers[1].endOt, 1);
    SetDrawEnv(&field_buffers[0].endEnv, &draw_settings[0]);
    SetDrawEnv(&field_buffers[1].endEnv, &draw_settings[1]);
    addPrim(&field_buffers[0].endOt, &field_buffers[0].endEnv);
    addPrim(&field_buffers[1].endOt, &field_buffers[1].endEnv);
    PLACE_AREAS(scene_areas);
    PLACE_AREAS(after_layer3_areas);
    PLACE_AREAS(after_layer4_areas);
    scene_areas[0].dtd = 1;
    scene_areas[1].dtd = 1;
    after_layer3_areas[0].dtd = 1;
    after_layer3_areas[1].dtd = 1;
    after_layer4_areas[0].dtd = 1;
    after_layer4_areas[1].dtd = 1;
    scene_areas[0].isbg = 0;
    scene_areas[1].isbg = 0;
    after_layer3_areas[0].isbg = 0;
    after_layer3_areas[1].isbg = 0;
    after_layer4_areas[0].isbg = 0;
    after_layer4_areas[1].isbg = 0;
    ClearOTagR(&field_buffers[0].startOt, 1);
    ClearOTagR(&field_buffers[1].startOt, 1);
    SetDrawEnv(&field_buffers[0].startEnv, &scene_areas[0]);
    SetDrawEnv(&field_buffers[1].startEnv, &scene_areas[1]);
    addPrim(&field_buffers[0].startOt, &field_buffers[0].startEnv);
    addPrim(&field_buffers[1].startOt, &field_buffers[1].startEnv);
    PLACE_AREAS(layer3_areas);
    layer3_areas[0].isbg = 0;
    layer3_areas[1].isbg = 0;
    layer3_areas[0].dtd = 1;
    layer3_areas[1].dtd = 1;
    PLACE_AREAS(layer4_areas);
    layer4_areas[0].isbg = 0;
    layer4_areas[1].isbg = 0;
    layer4_areas[0].dtd = 1;
    layer4_areas[1].dtd = 1;
    FadeInit();
    field_state.fadeMode = 0;
    if (last_game_mode != 1 && last_game_mode != 2 && last_game_mode != 3 && last_game_mode != 5 && last_game_mode != 13) {
        ClearImage(&all, 0, 0, 0);
    }
    do {
        FieldModelsNothing();
        kept_field = 0;
        preloadField = 0;
        if ((last_game_mode == 1 || last_game_mode == 3) && field_state.fadeMode == 0) {
            ScreenCopyToOther();
            field_state.fadeMode = 3;
            loading_fade = 3;
            field_state.fadeAmount = 0;
            screen_blank_passed = 0;
            blank_picture = 1;
        }
        if (last_game_mode != 5 && last_game_mode != 13) {
            script_section = SECTION(0);
            walkmeshSection = SECTION(1);
            tile_section = SECTION(2);
            fieldCameraSection = SECTION(3);
            trigger_section = SECTION(4);
            encounter_section = SECTION(5);
            model_section = SECTION(6);
            FieldFilesRead();
        }
        if (last_game_mode == 2) {
            closeWindowsPending = 1;
            if (randomBattlePending == 1) {
                randomBattlePending = 0;
                encounterStepCount = 0;
                encounter_danger = 0;
                field_state.request = 0;
            }
        }
        while (blank_picture != 0) {
        }
        while (DrawSync(1) != 0) {
        }
        if (last_game_mode != 13) {
            field_state.fadeMode = 1;
            field_state.fadeSpeed = 16;
            field_state.fadeAmount = 256;
            field_state.fadeRed = 0;
            field_state.fadeGreen = 0;
            field_state.fadeBlue = 0;
        }
        if (last_game_mode == 0 || last_game_mode == 1 || last_game_mode == 3 || last_game_mode == 6 || last_game_mode == 8
            || last_game_mode == 7 || last_game_mode == 9 || last_game_mode == 11 || last_game_mode == 10) {
            field_state.layer3ScrollSpeedX = 0;
            field_state.layer3ScrollSpeedY = 0;
            field_state.layer4ScrollSpeedX = 0;
            field_state.layer4ScrollSpeedY = 0;
            field_state.layer4Depth = 1;
            field_state.layer3Depth = 4095;
            scriptScrolls = 0;
            fieldScrollX = 0;
            fieldScrollY = 0;
            field_state.focusHeight = field_lines->focusHeight;
            InitFieldEvents(&field_state, field_models, *script_section);
            field_models[field_state.playerSlot].direction = field_state.entryDirection;
            if ((rainSetting & 0x80) == 0) {
                rain_level = 0;
            } else {
                rain_level = 255;
            }
            none = -1;
            for (i = 15, slot = &own_drawing_state[15]; i >= 0; i--, slot--) {
                *slot = none;
            }
            ResetBackgroundTriggers(field_lines->layerLines);
        } else {
            field_state.requestState = 2;
        }
        RemoveUnusedModels();
        ClearFieldLineFacing(watch_lines);
        battle_request_flags = 0;
        ArrowSpritesInit(field_buffers[0].arrows, &field_buffers[0].arrowMode);
        ArrowSpritesInit(field_buffers[1].arrows, &field_buffers[1].arrowMode);
        if (last_game_mode != 5 && last_game_mode != 13) {
            FieldPicturesSend(0, PICTURE_PLACE);
        }
        if (last_game_mode == 2) {
            sound_command.command = 0xF5;
            RunSoundCommand();
            sound_command.command = 24;
            sound_command.firstParam = field_state.fieldMusic;
            sound_command.secondParam = 4;
            RunSoundCommand();
        }
        UpdateField();
        while (DrawSync(1) != 0) {
        }
        VSync(1);
        display_settings[0].isrgb24 = 0;
        display_settings[1].isrgb24 = 0;
        PutDispEnv(&display_settings[screen_buffer]);
        PutDrawEnv(&draw_settings[screen_buffer]);
        last_game_mode = 1;
        if (field_state.request == 10 || field_state.request == 26 || field_state.request == 5) {
            break;
        }
        if (field_state.request == 1) {
            field_state.previousField = field_number;
            field_number = field_state.requestValue;
            if (field_number != kept_field) {
                NextFieldDrop();
            }
            if (field_number > 0 && field_number < 65) {
                game_mode = 3;
                ScreenCopyToOther();
                field_state.fadeMode = 3;
                loading_fade = 3;
                field_state.fadeAmount = 0;
                screen_blank_passed = 0;
                blank_picture = 1;
                break;
            }
        }
        if (field_state.request == 12) {
            field_state.previousField = field_number;
            field_number = field_state.requestValue;
            switch (field_state.tileGroupStates[0]) {
            case 0:
                game_mode = 6;
                break;
            case 1:
                game_mode = 7;
                break;
            case 2:
                game_mode = 8;
                break;
            case 3:
                game_mode = 9;
                break;
            case 4:
                game_mode = 10;
                break;
            case 5:
                game_mode = 11;
                break;
            case 6:
                game_mode = 14;
                break;
            }
            break;
        }
        if (field_state.request == 2 || field_state.request == 13) {
            break;
        }
        if (game_mode == 5) {
            ScreenCopyToOther();
            field_state.fadeMode = 13;
            loading_fade = 13;
            field_state.fadeAmount = 0;
            screen_blank_passed = 0;
            blank_picture = 1;
            break;
        }
    } while (game_mode != 13 && game_mode != 16);
    VSync(0);
}
