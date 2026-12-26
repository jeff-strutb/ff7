/* One field from its first picture to the last, and what every picture needs: the pictures' palettes and the buttons. */
#include "ff7.h"
#include "field_loop.h"

/* Only one word of it is read here. */
typedef struct {
    u8 unk00[8];
    u16 frameNumber;
} StateSource;

extern volatile s16 last_game_mode;
extern volatile s16 screen_buffer;
extern volatile s16 game_mode;
extern volatile s16 moviePlaying;
extern volatile s16 movieInUse;
extern s16 movieJustEnded;
extern s16 player_model;
extern s16 preloadState;
extern s32 movie_from_memory;
extern s32 movie_from_memory_too;
extern s32 screenCentreX;
extern s32 screenCentreY;
extern u8 playerSlideOff;
extern FieldState field_state;
extern FieldModelState field_models[];
extern FieldBuffer field_buffers[];
extern FieldTriggers *field_lines;
extern FieldCamera *model_view;
extern u16 **walkmeshSection;
extern SVECTOR *ground_corners;
extern s16 *ground_neighbours;
extern s16 fieldScrollX;
extern s16 fieldScrollY;
extern StateSource *movie_frame_head;
extern s32 buttons_held;
extern s32 drawing_wait_start;
extern s32 drawing_wait_end;
extern DISPENV display_settings[];
extern DRAWENV draw_settings[];
extern DRAWENV scene_areas[];
extern DISPENV *shown_display;
extern DRAWENV *shown_scene_area;
extern u32 fade_lists[];
extern u8 watch_lines[];

void NextFieldDrop(void);
void NextFieldRead(FieldModelState *model, Gateway *gateways);
s32 FieldButtonsRead(s16 *x, s16 *y);
void BackgroundTilesMake(SPRT_16 *tile, SPRT *big, TileState *state, DR_MODE *mode);
void BackgroundTilesList(FieldBuffer *buffer);
void UpdateFieldShake(FieldShake *shake);
void StartFieldScroll(void);
void UpdateFieldScroll(void);
void PlaceFieldLayers(FieldBuffer *buffer);
void PlacePlayerOnWalkmesh(void);
void UpdateFieldModels(s32 keys);
s32 CheckTalkToModel(void);
void UpdateFieldLines(FieldModelState *model, void *lines);
void FieldModelsLoad(void);
void FieldModelsDraw(u32 *ot);
void ModelViewSelect(void);
void NextFieldPreload(void);
void RainInit(FieldBuffer *buffer);
void RainDraw(u32 *ot, LINE_F2 *line, FieldCamera *camera, DR_MODE *mode);
void RainMove(void);
void ArrowsDraw(FieldBuffer *buffer, FieldCamera *camera, Gateway *gateways);
void RunFieldEvents(u32 *ot);
void UpdateFieldFade(void);
s32 PadReadBoth(void);
s32 PadReadInOwnOrder(void);
void MovieStop(void);
void ClearOTagR(u32 *ot, s32 count);
s32 ClearImage(RECT *area, s32 r, s32 g, s32 b);
void LoadImage(RECT *area, u32 *data);
u16 LoadTPage(u32 *data, s32 depth, s32 blend, s32 x, s32 y, s32 w, s32 h);
s32 DrawSync(s32 mode);
s32 VSync(s32 mode);
void ResetGraph(s32 mode);
void SetDispMask(s32 mask);
void PutDispEnv(DISPENV *env);
void PutDrawEnv(DRAWENV *env);
void DrawOTag(u32 *ot);

/*
 * @routine field 800A2314 UpdateField
 * WHAT IT DOES: Runs one field, picture after picture, until it asks for something else.
 * HOW: Sets up the ground, the tiles and the rain, then loops: read the buttons, let the scripts run, scroll and
 *      shake the view, move the models, draw, wait for the last picture and show it. While a movie plays the whole
 *      picture belongs to it, and only the bars above, between and below are cleared. Pictures of 24 bits are 480
 *      wide in video memory, the others 320. The four shoulder buttons with start and select leave the game. The
 *      screen is dark until the second picture is ready.
 * Entry: last_game_mode, what ran before. Exit: game_mode says which program is due: 2 battle, 5 the menu, 12, 13, 16;
 *      it stays as it was for another field or another game. It is declared to give a value and sets none.
 */
s32 UpdateField(void)
{
    RECT wide_top = { 0, 0, 480, 8 };
    RECT wide_middle = { 0, 232, 480, 8 };
    RECT wide_bottom = { 0, 464, 480, 8 };
    RECT top = { 0, 0, 320, 8 };
    RECT middle = { 0, 232, 320, 8 };
    RECT bottom = { 0, 464, 320, 8 };
    FieldBuffer *buffer;
    s16 dark;
    s32 wait;

    screenCentreX = 160;
    screenCentreY = 120;
    if (last_game_mode != 5 && last_game_mode != 13) {
        FieldModelsLoad();
    }
    ground_corners = (SVECTOR *)(*walkmeshSection + 2);
    ground_neighbours = (s16 *)(ground_corners + **walkmeshSection * 3);
    if (last_game_mode != 5 && last_game_mode != 2 && last_game_mode != 13) {
        PlacePlayerOnWalkmesh();
    }
    BackgroundTilesMake(field_buffers[0].tiles, field_buffers[0].bigTiles, field_buffers[0].tileStates, field_buffers[0].tileModes);
    BackgroundTilesMake(field_buffers[1].tiles, field_buffers[1].bigTiles, field_buffers[1].tileStates, field_buffers[1].tileModes);
    dark = 1;
    RainInit(&field_buffers[0]);
    RainInit(&field_buffers[1]);
    moviePlaying = 0;
    movieJustEnded = 0;
    movieInUse = 0;
    playerSlideOff = 0;
    preloadState = 0;
    while (1) {
        if (dark == 0) {
            screen_buffer++;
        }
        screen_buffer &= 1;
        field_state.buffer = screen_buffer;
        buffer = &field_buffers[screen_buffer];
        ClearOTagR(buffer->ot, 0x1000);
        ClearOTagR(&buffer->frontOt, 1);
        ModelViewSelect();
        buttons_held = FieldButtonsRead(&fieldScrollX, &fieldScrollY);
        field_state.movieFrame = movie_frame_head->frameNumber;
        RunFieldEvents(&buffer->frontOt);
        player_model = field_state.playerSlot;
        StartFieldScroll();
        UpdateFieldScroll();
        UpdateFieldShake(&field_state.shakeX);
        UpdateFieldShake(&field_state.shakeY);
        PlaceFieldLayers(buffer);
        NextFieldRead(&field_models[player_model], field_lines->gateways);
        if ((field_state.keysHeld & 0x90F) == 0x90F) {
            field_state.request = 10;
            MovieStop();
            NextFieldDrop();
            return;
        }
        if (field_state.request == 1) {
            return;
        }
        if (field_state.request == 12) {
            NextFieldDrop();
            return;
        }
        if (field_state.request == 13) {
            NextFieldDrop();
            game_mode = 12;
            return;
        }
        if (field_state.request == 25) {
            game_mode = 16;
            NextFieldDrop();
            return;
        }
        if (field_state.request == 15 || field_state.request == 16 || field_state.request == 17 || field_state.request == 21
            || field_state.request == 22 || field_state.request == 23 || field_state.request == 24) {
            game_mode = 13;
            NextFieldDrop();
            return;
        }
        if (field_state.request == 6 || field_state.request == 7 || field_state.request == 9 || field_state.request == 14
            || field_state.request == 8 || field_state.request == 18 || field_state.request == 19) {
            game_mode = 5;
            NextFieldDrop();
            return;
        }
        if ((buttons_held & 0x10) && field_state.menuOff == 0 && movieInUse == 0 && moviePlaying == 0) {
            game_mode = 5;
            field_state.request = 9;
            field_state.requestValue = 0;
            NextFieldDrop();
            return;
        }
        if (field_state.request == 5) {
            NextFieldDrop();
            return;
        }
        if (field_state.request == 26) {
            NextFieldDrop();
            return;
        }
        if (field_state.request == 2) {
            field_state.entryX = field_models[player_model].x / 0x1000;
            field_state.entryY = field_models[player_model].y / 0x1000;
            field_state.entryTriangle = field_models[player_model].triangle;
            game_mode = 2;
            NextFieldDrop();
            return;
        }
        UpdateFieldModels(buttons_held);
        UpdateFieldLines(&field_models[player_model], watch_lines);
        CheckTalkToModel();
        if (moviePlaying == 0 || movie_from_memory_too == 1) {
            BackgroundTilesList(buffer);
        }
        FieldModelsDraw(buffer->ot);
        RainMove();
        RainDraw(buffer->ot, buffer->rain, model_view, &buffer->rainMode);
        ArrowsDraw(buffer, model_view, field_lines->gateways);
        UpdateFieldFade();
        drawing_wait_start = VSync(1);
        while (DrawSync(1) != 0) {
        }
        drawing_wait_end = VSync(1);
        wait = 2;
        if (moviePlaying != 0 && movie_from_memory != 1) {
            wait = 3;
        }
        VSync(wait);
        if (dark != 0) {
            dark--;
            if (dark == 0) {
                SetDispMask(1);
            }
        }
        ResetGraph(1);
        if (moviePlaying == 0) {
            if (movieJustEnded == 0) {
                display_settings[screen_buffer].isrgb24 = 0;
            } else {
                movieJustEnded = 0;
            }
        }
        PutDispEnv(&display_settings[screen_buffer]);
        PutDrawEnv(&draw_settings[screen_buffer]);
        if (moviePlaying == 0) {
            ClearImage(&draw_settings[screen_buffer].clip, 0, 0, 0);
        } else if (display_settings[screen_buffer].isrgb24 == 0) {
            ClearImage(&top, 0, 0, 0);
            ClearImage(&middle, 0, 0, 0);
            ClearImage(&bottom, 0, 0, 0);
        } else {
            ClearImage(&wide_top, 0, 0, 0);
            ClearImage(&wide_middle, 0, 0, 0);
            ClearImage(&wide_bottom, 0, 0, 0);
        }
        shown_display = &display_settings[screen_buffer];
        shown_scene_area = &scene_areas[screen_buffer];
        NextFieldPreload();
        if (field_state.mapHidden == 0) {
            DrawOTag(&buffer->startOt);
            DrawOTag(&buffer->ot[0xFFF]);
            DrawOTag(&buffer->endOt);
            if (field_state.fadeMode != 0) {
                DrawOTag(&fade_lists[screen_buffer]);
            }
        }
        DrawOTag(&buffer->frontOt);
    }
}

/* One picture of the unpacked file: where its data lie and where they go in video memory. */
typedef struct {
    u32 *data;
    u32 size;               /* 0x04  with the 12 bytes of its own head */
    s16 x, y;               /* 0x08 */
    u16 w, h;               /* 0x0C */
} FieldPicture;

extern FieldPicture palette_block;
extern FieldPicture first_picture_block;
extern u16 first_picture_page;             /* the first picture's texture page */
extern FieldPicture second_picture_block;
extern u32 second_picture_size;             /* second_picture_block.size, which the original also reaches by its own address */
extern u16 second_picture_page;             /* the second picture's texture page */

/*
 * @routine field 800A2D5C FieldPicturesSend
 * WHAT IT DOES: Puts the palettes and the two pictures of a field's background into video memory.
 * HOW: Three blocks follow one another, each with a head: size, place, width and height. The palettes go to the fixed
 *      place 0, 480. Pictures have 8 bits a point, so their width in the file counts twice. The second may be missing.
 * Entry: a number that is not used, the unpacked file. Exit: the three heads in palette_block, first_picture_block and second_picture_block,
 *        and the two pictures' texture pages.
 */
void FieldPicturesSend(s32 unused, u32 *file)
{
    RECT areas[6];
    u32 *p = file;

    palette_block.size = *p++;
    palette_block.x = ((s16 *)p)[0];
    palette_block.y = ((s16 *)p)[1];
    p++;
    palette_block.w = ((u16 *)p)[0];
    palette_block.h = ((u16 *)p)[1];
    p++;
    palette_block.data = p;
    p += (palette_block.size >> 2) - 3;
    first_picture_block.size = *p++;
    first_picture_block.x = ((s16 *)p)[0];
    first_picture_block.y = ((s16 *)p)[1];
    p++;
    first_picture_block.w = ((u16 *)p)[0] * 2;
    first_picture_block.h = ((u16 *)p)[1];
    p++;
    first_picture_block.data = p;
    p += (first_picture_block.size >> 2) - 3;
    second_picture_block.size = *p++;
    second_picture_block.x = ((s16 *)p)[0];
    second_picture_block.y = ((s16 *)p)[1];
    p++;
    second_picture_block.w = ((u16 *)p)[0] * 2;
    second_picture_block.h = ((u16 *)p)[1];
    p++;
    second_picture_block.data = p;
    areas[0].x = 0;
    areas[0].y = 480;
    areas[0].w = 256;
    areas[0].h = 16;
    DrawSync(0);
    LoadImage(&areas[0], palette_block.data);
    DrawSync(0);
    first_picture_page = LoadTPage(first_picture_block.data, 1, 0, first_picture_block.x, first_picture_block.y, first_picture_block.w, first_picture_block.h);
    if (second_picture_size != 0) {
        DrawSync(0);
        second_picture_page = LoadTPage(second_picture_block.data, 1, 0, second_picture_block.x, second_picture_block.y, second_picture_block.w, second_picture_block.h);
    }
    DrawSync(0);
}

/*
 * @routine field 800A2F78 FieldButtonsRead
 * WHAT IT DOES: Reads the buttons for one picture.
 * HOW: Twice: as they are, and after the player's own settings. Each time it works out which ones were just pressed
 *      and which were just let go.
 * Entry: two places that are not used. Exit: the buttons that are down, after the player's settings, also in
 *      buttons_held; the state's eight words.
 */
s32 FieldButtonsRead(s16 *x, s16 *y)
{
    buttons_held = PadReadBoth();
    field_state.keysHeldBefore = field_state.keysHeld;
    field_state.keysHeld = buttons_held;
    field_state.keysPressed = (field_state.keysHeld ^ field_state.keysHeldBefore) & field_state.keysHeld;
    field_state.keysReleased = (field_state.keysHeld ^ field_state.keysHeldBefore) & ~field_state.keysHeld;
    buttons_held = PadReadInOwnOrder();
    field_state.mappedKeysHeldBefore = field_state.mappedKeysHeld;
    field_state.mappedKeysHeld = buttons_held;
    field_state.mappedKeysPressed = (field_state.mappedKeysHeld ^ field_state.mappedKeysHeldBefore) & field_state.mappedKeysHeld;
    field_state.mappedKeysReleased = (field_state.mappedKeysHeld ^ field_state.mappedKeysHeldBefore) & ~field_state.mappedKeysHeld;
    return buttons_held;
}
