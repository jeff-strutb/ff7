/* The two picture buffers of the world map: their room for packets, the loading of the map's file, and the end of a frame. */
#include "world_map.h"

/* The sizes and places of the packets, and where the map's file is put. */
#define PACKETS_0 ((POLY_GT3 *)0x801BD800)
#define PACKETS_1 ((POLY_GT3 *)0x801DE000)
#define FAST_FILE_IMAGES ((u8 *)0x80117000)
#define FAST_FILE ((u8 *)0x80190000)
#define WHOLE_FILE ((u8 *)0x8013A7CC)
#define PARTS ((u32 *)0x8013A800)

#define DISC_TRIES 10000
#define PICTURE_WIDTH 320
#define PICTURE_HEIGHT 224

/* The words of the parts of the map's file. */
#define ANGLE_WORDS 0x200
#define ANIMATION_WORDS 0x3800
#define SCRIPT_WORDS 0x1C00

extern volatile u16 blank_picture;
extern u8 *world_packed_pictures;
extern s32 world_map_files[];
extern s32 world_map_fast_files[];
extern u32 world_ground_textures[];
extern u32 world_script_code[];
extern TextureAnimations world_ground_animations;
extern s32 world_path_triangle;

s32 DiscRead(s32, s32, u8 *, s32);
s32 DiscReadPacked(s32, s32, u8 *, s32);
s32 DiscStep(void);
void DiscStart(void);
void ResetWorldMusic(u32 *);
void ResetWorldModels(void);
void SetWorldModelSet(s16);
void ModelTexturesSend(u32 *);
void InitUnderwaterFog(void);
void MakeUnderwaterFog(s32);
void ResetWorldSky(void);
POLY_G4 *GetWorldSkyPolygon(void);
DR_MODE *SkyColourDrawMode(void);

/*
 * @routine world 800A0B40 ReportWorldError
 * WHAT IT DOES: Takes the number of an error of the world map. The finished game does nothing with it.
 * HOW: It is empty. Every place that calls it has a number of its own.
 * Entry: the number. Exit: nothing.
 */
void ReportWorldError(s32 number)
{
}

/*
 * @routine world 800A0B48 SwapWorldBuffers
 * WHAT IT DOES: Goes over to the other picture buffer.
 * HOW: Turns the buffer's number round and sets the ordering table, the drawing environment and the room for
 *      packets that go with it. The number is also kept for the drawing of models.
 * Entry: nothing. Exit: the globals of the buffer in use are set.
 */
void SwapWorldBuffers(void)
{
    world_buffer_index = !world_buffer_index;
    world_ordering_table = world_picture_buffers[world_buffer_index].ot;
    world_draw_env = &world_picture_buffers[world_buffer_index].draw;
    world_prims_next = world_prims_start = world_picture_buffers[world_buffer_index].packets;
    world_model_ordering.buffer = world_buffer_index;
}

/*
 * @routine world 800A0BD4 GetWorldBufferIndex
 * WHAT IT DOES: Gives which of the two picture buffers is in use.
 * HOW: Reads the number.
 * Entry: nothing. Exit: 0 or 1.
 */
s32 GetWorldBufferIndex(void)
{
    return world_buffer_index;
}

/*
 * @routine world 800A0BE4 AllocWorldPrims
 * WHAT IT DOES: Gives room for a number of triangles with texture and three colours.
 * HOW: Takes it from the packets of the buffer in use. When they are used up it reports error 1, and the
 *      result is then not set.
 * Entry: how many. Exit: the first one.
 */
POLY_GT3 *AllocWorldPrims(s32 count)
{
    POLY_GT3 *room;

    if (world_prims_next + count < world_prims_start + PACKET_COUNT) {
        room = world_prims_next;
        world_prims_next += count;
    } else {
        ReportWorldError(1);
    }
    return room;
}

/*
 * @routine world 800A0C54 ReadWorldFileSurely
 * WHAT IT DOES: Reads from the disc and does not give up.
 * HOW: Starts the read, then asks once a picture whether it is done. After 10000 pictures it resets the drive
 *      and starts again. The same happens when the read could not be started.
 * Entry: the sector, the number of bytes, where they go, and whether the data is unpacked on the way.
 * Exit: nothing.
 */
void ReadWorldFileSurely(s32 sector, s32 size, u8 *to, s32 unpacks)
{
    s32 failed;
    s32 tries;

    while (1) {
        failed = (unpacks ? DiscReadPacked : DiscRead)(sector, size, to, 0);
        tries = DISC_TRIES;
        if (!failed) {
            for (tries = 0; tries < DISC_TRIES; tries++) {
                if (DiscStep() == 0) {
                    break;
                }
                VSync(0);
            }
        }
        if (tries < DISC_TRIES) {
            break;
        }
        DiscStart();
    }
}

/*
 * @routine world 800A0D1C ClearUnreadWorldValue
 * WHAT IT DOES: Clears world_cleared_value. Nothing is known to call it.
 * HOW: Writes 0. No other routine of the map is known to read it.
 * Entry: nothing. Exit: nothing.
 */
void ClearUnreadWorldValue(void)
{
    world_cleared_value = 0;
}

/*
 * @routine world 800A0D2C LoadWorldMapData
 * WHAT IT DOES: Sets the picture buffers up, loads the file of a map and sets the globals of the main loop.
 * HOW: The buffers lie one below the other in video memory. When the caller has the packed pictures in memory,
 *      they are unpacked while the short file is read, and the parts are copied to where the long file has
 *      them. Else the long file is read. It begins with the offsets of its parts: the table of angles with the
 *      pictures behind it, the pictures that change with time, and the scripts go to their places, and the
 *      rest is given to the routines for models and messages.
 * Entry: the number of the file. Exit: the map's data is in memory.
 */
void LoadWorldMapData(s16 file)
{
    RECT all;
    u32 *from;
    u32 *base;
    u32 *end;
    u32 *to;
    s32 i;

    world_picture_buffers[0].packets = PACKETS_0;
    world_picture_buffers[1].packets = PACKETS_1;
    SetDefDrawEnv(&world_picture_buffers[0].draw, 0, 8, PICTURE_WIDTH, PICTURE_HEIGHT);
    SetDefDrawEnv(&world_picture_buffers[1].draw, 0, 240, PICTURE_WIDTH, PICTURE_HEIGHT);
    world_picture_buffers[0].draw.isbg = world_picture_buffers[1].draw.isbg = 1;
    world_picture_buffers[0].draw.r0 = 0;
    world_picture_buffers[0].draw.g0 = 0;
    world_picture_buffers[0].draw.b0 = 0;
    world_picture_buffers[1].draw.r0 = 0;
    world_picture_buffers[1].draw.g0 = 0;
    world_picture_buffers[1].draw.b0 = 0;
    SetDefDispEnv(&world_picture_buffers[0].disp, 0, 240, PICTURE_WIDTH, PICTURE_HEIGHT);
    SetDefDispEnv(&world_picture_buffers[1].disp, 0, 8, PICTURE_WIDTH, PICTURE_HEIGHT);
    world_picture_buffers[0].disp.screen.y = world_picture_buffers[1].disp.screen.y = 8;
    world_picture_buffers[0].disp.screen.h = world_picture_buffers[1].disp.screen.h = PICTURE_HEIGHT;
    if (file >= 11) {
        world_packed_pictures = 0;
    }
    if (world_packed_pictures != 0) {
        UnpackWorldMesh(world_packed_pictures, FAST_FILE_IMAGES);
        ReadWorldFileSurely(world_map_fast_files[file * 2], world_map_fast_files[file * 2 + 1], FAST_FILE, 1);
        while (blank_picture != 0) {
        }
        from = (u32 *)FAST_FILE_IMAGES;
        while (*from != 0) {
            LoadImage((RECT *)(from + 1), from + 3);
            from += *from >> 2;
        }
        base = (u32 *)(FAST_FILE + 4);
        world_packed_pictures = 0;
        DrawSync(0);
        from = base + (base[0] >> 2);
        end = from + (base[1] >> 2);
        to = PARTS;
        while (from < end) {
            *to++ = *from++;
        }
    } else {
        ReadWorldFileSurely(world_map_files[file * 2], world_map_files[file * 2 + 1], WHOLE_FILE, 1);
        while (blank_picture != 0) {
        }
        base = (u32 *)(WHOLE_FILE + 4);
    }
    for (i = 0, from = base + (base[2] >> 2); from < base + (base[2] >> 2) + ANGLE_WORDS; i++) {
        world_ground_textures[i] = *from++;
    }
    from = base + ((base[2] >> 2) + ANGLE_WORDS);
    while (*from != 0) {
        LoadImage((RECT *)(from + 1), from + 3);
        from += *from >> 2;
    }
    from = base + (base[3] >> 2);
    for (i = 0; i < ANIMATION_WORDS; i++) {
        ((u32 *)&world_ground_animations)[i] = *from++;
    }
    if (world_map_kind >= 2) {
        world_ground_animations.count = 0;
    }
    from = base + (base[4] >> 2);
    for (i = 0; i < SCRIPT_WORDS; i++) {
        world_script_code[i] = *from++;
    }
    ResetWorldMusic(base);
    ResetWorldModels();
    SetWorldModelSet(file);
    ModelTexturesSend(base + (base[1] >> 2));
    all.x = 0;
    all.y = 0;
    all.w = 320;
    all.h = 480;
    ClearImage(&all, 0, 0, 0);
    if (world_map_kind == MAP_UNDERWATER) {
        InitUnderwaterFog();
        for (i = 1; i < 16; i++) {
            MakeUnderwaterFog(i);
            DrawSync(0);
        }
    }
    worldFrameStep = 2;
    world_player_can_move = 1;
    world_control_owner = 0;
    world_sky_is_on = 0;
    world_is_high = 0;
    world_position_text_is_on = 0;
    world_fixed_slope = 0;
    world_middle_y = world_middle_y_target = 160;
    world_lift_direction = 0;
    world_lift_step = 0;
    world_lift_done = 0;
    world_lean = 0;
    world_view_roll = 0;
    world_view_angle_target = world_view_angle = 0;
    worldViewHeight = 0;
    world_view_lift = 0;
    world_path_triangle = 0;
    world_view_slope = 1500;
    world_view_distance = 10000;
    world_turn_step = world_pitch_step = world_zoom_step = 0;
    world_walk_angle = 0;
    world_small_frames = 0;
    world_chocobo_colour = 0;
    world_curve_start = 5000;
    world_is_shaking = 0;
    world_buffer_index = 0;
    world_camera_mode = 0;
}

/*
 * @routine world 800A12AC ResetWorldPrims
 * WHAT IT DOES: Makes the packets of both picture buffers ready.
 * HOW: Every one is a triangle with texture and three colours. Each buffer also gets a draw mode. Then the
 *      polygon of the sky's colour is made.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldPrims(void)
{
    s32 i;
    s32 j;
    POLY_GT3 *packet;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < PACKET_COUNT; j++) {
            packet = &world_picture_buffers[i].packets[j];
            setPolyGT3(packet);
        }
        SetDrawMode(&world_draw_modes[i], 0, 1, 0, NULL);
    }
    ResetWorldSky();
}

/*
 * @routine world 800A1370 SetWorldScreenOffset
 * WHAT IT DOES: Begins a frame of the world map.
 * HOW: Goes over to the other buffer and sets the middle of the picture and the screen's distance. While the
 *      picture shakes, two random numbers from 0 to 3 are added to the middle, less 2. The ordering table is
 *      cleared.
 * Entry: nothing. Exit: the buffer is ready for drawing.
 */
void SetWorldScreenOffset(void)
{
    s32 x;
    s32 y;

    SwapWorldBuffers();
    SetGeomScreen(world_screen_distance);
    if (world_is_shaking != 0) {
        x = (GetWorldRandom() >> 6) + 158;
        y = (GetWorldRandom() >> 6) - 2;
        SetGeomOffset(x, y + world_middle_y);
    } else {
        SetGeomOffset(160, world_middle_y);
    }
    world_model_ordering.bits = 12;
    world_model_ordering.ot = world_ordering_table;
    ClearOTagR(world_ordering_table, OT_LENGTH);
}

/*
 * @routine world 800A141C EndWorldPicture
 * WHAT IT DOES: Ends a frame of the world map: shows the last picture and has the new one drawn.
 * HOW: The draw modes and the polygon of the sky go behind all else. The pictures of the ground that change
 *      with time are sent to video memory, chosen by the time. Then it waits for the end of the picture's time
 *      and starts the drawing. Of the ordering table only the entries up to the sky's are drawn.
 * Entry: how many ticks a picture stays; with 1 it does not wait here. Exit: nothing.
 */
void EndWorldPicture(s16 ticks)
{
    TextureAnimation *entry;
    u32 *image;
    u32 *frame;
    u32 i;
    s32 depth;

    depth = SKY_DEPTH;
    if (depth > OT_LENGTH - 1) {
        depth = OT_LENGTH - 1;
    }
    addPrim(&world_ordering_table[depth], &world_draw_modes[GetWorldBufferIndex()]);
    if (world_sky_is_on != 0) {
        addPrim(&world_ordering_table[depth], GetWorldSkyPolygon());
        addPrim(&world_ordering_table[depth], SkyColourDrawMode());
    }
    VSync(1);
    entry = world_ground_animations.entries;
    for (i = 0; i < world_ground_animations.count; i++) {
        frame = (u32 *)&world_ground_animations + (entry->size >> 2) * (VSync(-1) / entry->ticks % entry->frames);
        image = (u32 *)((entry->images >> 2) * 4 + (s32)frame);
        LoadImage((RECT *)(image + 1), image + 3);
        entry++;
    }
    DrawSync(0);
    VSync(ticks - (ticks == 1));
    ResetGraph(1);
    PutDrawEnv(world_draw_env);
    PutDispEnv((DISPENV *)(world_draw_env + 1));
    DrawOTag(world_ordering_table + depth);
}

/*
 * @routine world 800A16D0 SetWorldShake
 * WHAT IT DOES: Has the picture shake or stand still.
 * HOW: Keeps the switch for the start of the next frame.
 * Entry: 0 for still. Exit: nothing.
 */
void SetWorldShake(s32 shakes)
{
    world_is_shaking = shakes;
}

/*
 * @routine world 800A16E0 GetWorldSkyOrderEntry
 * WHAT IT DOES: Gives the entry of the ordering table the sky goes into.
 * HOW: Tells by the switch whether a sky is drawn at all.
 * Entry: nothing. Exit: the entry, or NULL when no sky is drawn.
 */
u32 *GetWorldSkyOrderEntry(void)
{
    return world_sky_is_on != 0 ? &world_ordering_table[SKY_DEPTH] : NULL;
}
