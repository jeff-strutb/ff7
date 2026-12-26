/* Freeze Ray: pieces of ice and mist fly from the attacker, the target freezes into a block, and the block falls apart from below. */
#include "../m_raise/spell_calls.h"

#define ICE_PIECES 80

/* The frame in which the block of ice begins to fall apart. */
#define ICE_BREAKS 30

/* One face of the block of ice. The corners are offsets into the list of corners. */
typedef struct {
    s16 corners[3];             /* 00 */
    s16 light;                  /* 06 */
    u8 unk08[8];                /* 08 */
} IceFace;

extern u8 freeze_ray_textures[];

/* The model of the block: the length of its corners, the corners, a word, and the faces. */
extern s32 freeze_ice_corners_length;
extern u8 freeze_ice_corners[];
extern s32 freeze_steam_frames;
extern SpriteFrameRequest freeze_steam_request;
extern s16 freeze_ice_loose_count;
extern SVECTOR freeze_ice_turn;
extern VECTOR freeze_ice_scale;
extern ModelDrawRequest freeze_ice_request;
extern s32 *freeze_ice_models[];
extern ModelDrawRequest freeze_mist_request;
extern void *freeze_ray_packets;
extern s16 freeze_ice_order[];
extern s16 freeze_ice_loose[];
extern SVECTOR freeze_ice_shifts[];
extern MATRIX freeze_ray_matrix;

extern void *DrawFreezeIcePieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *shifts, MATRIX *matrix, MATRIX *turn);
extern void FreezeRayPacketBufferTask(void);
extern void DrawFreezeMuzzleLight(void);
extern void DrawFreezeHitBurst(void);
extern void DrawFreezeSplinter(void);
extern void StartFreezeRayOnTarget(s32 target, s32 attacker);

/*
 * @routine m_reito 801B1158 SortFreezeIcePieces
 * WHAT IT DOES: Puts the pieces of the block of ice in the order in which they come loose.
 * HOW: Clears how far each piece has moved. Then it looks 80 times for the piece whose first corner lies lowest among those not yet taken.
 * Entry: nothing. Exit: the order of the pieces; no piece is loose or has moved.
 */
void SortFreezeIcePieces(void)
{
    s16 piece;
    s16 i;
    s16 lowest;
    s16 found;
    u8 *corners;
    IceFace *faces;
    SVECTOR *corner;

    for (i = 0; i < ICE_PIECES; i++) {
        freeze_ice_loose[i] = 0;
        freeze_ice_shifts[i].vx = freeze_ice_shifts[i].vy = freeze_ice_shifts[i].vz = 0;
    }
    corners = freeze_ice_corners;
    faces = (IceFace *)(corners + freeze_ice_corners_length);
    faces = (IceFace *)((u8 *)faces + 4);
    for (i = 0; i < ICE_PIECES; i++) {
        lowest = -0x8000;
        for (piece = 0; piece < ICE_PIECES; piece++) {
            if (!freeze_ice_loose[piece]) {
                corner = (SVECTOR *)(corners + faces[piece].corners[0]);
                if (corner->vy > lowest) {
                    lowest = corner->vy;
                    found = piece;
                }
            }
        }
        freeze_ice_order[i] = found;
        freeze_ice_loose[found] = 1;
    }
    for (i = 0; i < ICE_PIECES; i++) {
        freeze_ice_loose[i] = 0;
    }
}

/*
 * @routine m_reito 801B149C DrawFreezeSteam
 * WHAT IT DOES: Draws one cloud of steam and moves it on.
 * HOW: It circles round its place and rises by 50 a frame. One picture for each frame; it ends with its animation.
 * Entry: nothing; the running task holds the place, the angle in valueD and the circle's size in stepD. Exit: the packet pointer moves on.
 */
void DrawFreezeSteam(void)
{
    SVECTOR place;
    MovingEffectTask *steam;

    steam = &effect_tasks[current_effect_task];
    place.vx = steam->place.vx + (rcos(steam->valueD) * steam->stepD >> 12);
    place.vz = steam->place.vz + (rsin(steam->valueD) * steam->stepD >> 12);
    place.vy = steam->place.vy;
    PlaceScaledBillboard(&place, 0x2000, 0);
    freeze_steam_request.frame = steam->frame;
    DRAW_SPRITE(&freeze_steam_request, freeze_ray_packets);
    if (!battle_paused) {
        steam->place.vy -= 50;
        steam->valueD += 0x100;
        steam->frame++;
        if (steam->frame == freeze_steam_frames) {
            steam->state = -1;
        }
    }
}

/*
 * @routine m_reito 801B1684 DrawFreezeRayIceBlock
 * WHAT IT DOES: Draws the block of ice round the target.
 * HOW: It grows through eight models in 16 frames. From frame 30 on it is drawn piece by piece: four more pieces come loose in every frame, the
 *      lowest first; a loose piece falls by 20 a frame and gets darker. The task ends after 60 frames.
 * Entry: nothing; the running task holds the place. Exit: the pieces that are loose and how far they fell; the packet pointer moves on.
 */
void DrawFreezeRayIceBlock(void)
{
    MATRIX matrix;
    MATRIX turn;
    MovingEffectTask *ice;
    u8 *corners;
    IceFace *faces;
    s16 i;

    ice = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&freeze_ice_turn, &matrix);
    ScaleMatrix(&matrix, &freeze_ice_scale);
    matrix.t[0] = ice->place.vx;
    matrix.t[1] = ice->place.vy;
    matrix.t[2] = ice->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetFarColor(0, 0, 0);
    if (ice->frame < ICE_BREAKS) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        freeze_ice_request.model = freeze_ice_models[ice->frame < 16 ? ice->frame >> 1 : 7];
        DRAW_MODEL(&freeze_ice_request, freeze_ray_packets);
    } else {
        RotMatrixYXZ(&freeze_ice_turn, &turn);
        freeze_ray_packets = DrawFreezeIcePieces(&freeze_ice_request, battle_frame->depths, 12, freeze_ray_packets, freeze_ice_shifts, &matrix, &turn);
    }
    if (!battle_paused) {
        if (ice->frame >= ICE_BREAKS) {
            if (freeze_ice_loose_count != ICE_PIECES) {
                for (i = 0; i < 4; i++, freeze_ice_loose_count++) {
                    freeze_ice_loose[freeze_ice_order[freeze_ice_loose_count]] = 1;
                }
            }
            corners = freeze_ice_corners;
            faces = (IceFace *)(corners + freeze_ice_corners_length);
            faces = (IceFace *)((u8 *)faces + 4);
            for (i = 0; i < ICE_PIECES; i++) {
                if (freeze_ice_loose[i] == 1) {
                    freeze_ice_shifts[i].vy += 20;
                    if (faces[i].light) {
                        faces[i].light -= 16;
                    }
                }
            }
        }
        ice->frame++;
        if (ice->frame == 60) {
            ice->state = -1;
        }
    }
}

/*
 * @routine m_reito 801B1968 DrawFreezeMist
 * WHAT IT DOES: Draws the mist that comes down over the target and starts its steam.
 * HOW: One model drawn twice, turning against each other, with different widths that swell and sink with half a sine wave. It comes down by 190 a
 *      frame. Three clouds of steam start in every frame. The task ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFreezeMist(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    VECTOR scale;
    MovingEffectTask *mist;
    MovingEffectTask *steam;
    s16 i;

    mist = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = mist->frame << 8;
    RotMatrixYXZ(&turn, &matrix);
    scale.vy = 0x3000;
    scale.vx = scale.vz = ((rsin(mist->frame * 128) << 14) + 0x2000) >> 12;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = mist->place.vx;
    matrix.t[1] = mist->place.vy;
    matrix.t[2] = mist->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_MODEL(&freeze_mist_request, freeze_ray_packets);
    turn.vx = turn.vz = 0;
    turn.vy = -mist->frame << 8;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vz = (rsin(mist->frame * 128) * 0x3000 + 0x2000) >> 12;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = mist->place.vx;
    matrix.t[1] = mist->place.vy;
    matrix.t[2] = mist->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_MODEL(&freeze_mist_request, freeze_ray_packets);
    if (!battle_paused) {
        mist->place.vy += 190;
        for (i = 0; i < 3; i++) {
            steam = &effect_tasks[StartEffectTask(DrawFreezeSteam)];
            steam->place.vx = mist->place.vx;
            steam->place.vz = mist->place.vz;
            steam->place.vy = mist->place.vy;
            steam->valueD = rand() % 0x1000;
            steam->stepD = (rsin(mist->frame * 128) * 800 + 400) >> 12;
        }
        mist->frame++;
        if (mist->frame == 15) {
            mist->state = -1;
        }
    }
}

/*
 * @routine m_reito 801B1D74 RunFreezeRayEffect
 * WHAT IT DOES: Runs Freeze Ray at one target.
 * HOW: Frame 0 puts the start 200 in front of the attacker and makes the shine there. In frames 0 to 14 three pieces of ice a frame leave from a
 *      turning ring and reach the target in 8 frames; in frames 9 to 17 mist appears round the target. Frame 13 starts the block of ice, the mist
 *      above it and the sound. The target is hit in frame 65. After 70 frames the stage gets light and the task ends.
 * Entry: nothing; the running task holds the start, the target's place (step) and the target. Exit: nothing.
 */
void RunFreezeRayEffect(void)
{
    SVECTOR spare;              /* never used; the original keeps room for it */
    SVECTOR ring;
    SVECTOR step;
    SVECTOR ahead;
    MATRIX spareToo;            /* never used; the original keeps room for it */
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            ahead.vx = 0;
            ahead.vy = 0;
            ahead.vz = 200;
            freeze_ray_matrix.t[0] = task->place.vx;
            freeze_ray_matrix.t[1] = task->place.vy;
            freeze_ray_matrix.t[2] = task->place.vz;
            SetRotMatrix(&freeze_ray_matrix);
            SetTransMatrix(&freeze_ray_matrix);
            RotTransSV(&ahead, &task->place, &flag);
            started = &effect_tasks[StartEffectTask(DrawFreezeMuzzleLight)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
        }
        if (task->frame < 15) {
            freeze_ray_matrix.t[0] = task->place.vx;
            freeze_ray_matrix.t[1] = task->place.vy;
            freeze_ray_matrix.t[2] = task->place.vz;
            SetRotMatrix(&freeze_ray_matrix);
            SetTransMatrix(&freeze_ray_matrix);
            step.vx = (task->step.vx - task->place.vx) / 8;
            step.vy = (task->step.vy - task->place.vy) / 8;
            step.vz = (task->step.vz - task->place.vz) / 8;
            for (i = 0; i < 3; i++) {
                started = &effect_tasks[StartEffectTask(DrawFreezeSplinter)];
                ring.vx = rcos(task->frame * 512 + i * 0x555) * 80 >> 12;
                ring.vy = rsin(task->frame * 512 + i * 0x555) * 80 >> 12;
                ring.vz = rand() % 100 - 50;
                RotTransSV(&ring, &started->place, &flag);
                started->step.vx = step.vx;
                started->step.vy = step.vy;
                started->step.vz = step.vz;
            }
        }
        if (task->frame > 8 && task->frame < 18) {
            started = &effect_tasks[StartEffectTask(DrawFreezeHitBurst)];
            started->place.vx = task->step.vx + rand() % 800 - 400;
            started->place.vy = task->step.vy + rand() % 800 - 400;
            started->place.vz = task->step.vz + rand() % 800 - 400;
        }
        if (task->frame == 13) {
            started = &effect_tasks[StartEffectTask(DrawFreezeRayIceBlock)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            started = &effect_tasks[StartEffectTask(DrawFreezeMist)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy - 1400;
            started->place.vz = task->step.vz;
            PlayBattleSoundAtActor(391, task->target, 0);
        }
        if (task->frame == 65) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_reito 801B2354 StartFreezeRayOnTargets
 * WHAT IT DOES: Starts Freeze Ray at all targets.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the ray at one target after the other, plays the sound, sorts the
 *      pieces of the ice and makes the stage a dark blue.
 * Entry: targets, attacker. Exit: the order of the pieces, the stage's colour.
 */
void StartFreezeRayOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(FreezeRayPacketBufferTask);
    EffectTexturesLoad(freeze_ray_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartFreezeRayOnTarget);
    PlayBattleSoundAtActor(101, attacker, 0);
    SortFreezeIcePieces();
    stage_colour_red = stage_colour_green = 0;
    stage_colour_blue = 64;
    FadeStageBrightness(0xB00, 10);
}
