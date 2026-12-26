/* The leap before the last blow of Omnislash: the backdrop that turns, the streaks that rush through it, and the white flash at the end. */
#include "omnislash.h"

#define BACKDROP_FRAMES 85
#define NO_FREE_STREAK_SOUND 6

extern s16 omnislash_over;
extern ModelDrawRequest omnislash_rush_streak_request;
extern VECTOR omnislash_rush_streak_scale;
extern s16 omnislash_backdrop_light;
extern TintedSpriteRequest omnislash_backdrop_request;
extern s16 omnislash_flash_light;
extern MATRIX omnislash_backdrop_matrix;
extern MovingEffectTask omnislash_rush_streaks[];   /* the streaks: state 0 is free, 1 in use */
extern s16 omnislash_rush_streak_index;

extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);

extern s16 TakeOmnislashStreak(void);

/*
 * @routine m_bushin2 801B0094 SetOmnislashBackdropMatrix
 * WHAT IT DOES: Sets the matrix for the backdrop from a place, a turn and a size.
 * HOW: The place is in front of the camera, so the matrix of the camera is not used. All three axes get the same size.
 * Entry: the place, the turn, the size (0x1000 is 1). Exit: the address of the matrix; it is the present matrix as well.
 */
MATRIX *SetOmnislashBackdropMatrix(SVECTOR *place, SVECTOR *turn, s16 size)
{
    VECTOR scale;

    RotMatrixYXZ(turn, &omnislash_backdrop_matrix);
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&omnislash_backdrop_matrix, &scale);
    omnislash_backdrop_matrix.t[0] = place->vx;
    omnislash_backdrop_matrix.t[1] = place->vy;
    omnislash_backdrop_matrix.t[2] = place->vz;
    SetRotMatrix(&omnislash_backdrop_matrix);
    SetTransMatrix(&omnislash_backdrop_matrix);
    return &omnislash_backdrop_matrix;
}

/*
 * @routine m_bushin2 801B08B4 DrawOmnislashRushStreak
 * WHAT IT DOES: Draws one streak of the leap and moves it towards the camera.
 * HOW: The middle of the picture is set to 160, 90 for it and then put back. The model points along its flight and is turned to the streak's place
 *      on the circle. It is drawn behind everything. The streak ends after 12 frames.
 * Entry: nothing; the number of the streak is in a global. Exit: the packet pointer.
 */
void DrawOmnislashRushStreak(void)
{
    MATRIX matrix;
    MATRIX flight;
    SVECTOR turn;
    s32 middleX;
    s32 middleY;
    MovingEffectTask *streak;

    streak = &omnislash_rush_streaks[omnislash_rush_streak_index];
    ReadGeomOffset(&middleX, &middleY);
    SetGeomOffset(160, 90);
    BuildDirectionMatrix(&streak->step, &flight);
    turn.vx = -0x400;
    turn.vy = streak->valueC + 0x400;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    MulMatrix0(&flight, &matrix, &matrix);
    omnislash_rush_streak_scale.vy = streak->valueD;
    ScaleMatrix(&matrix, &omnislash_rush_streak_scale);
    matrix.t[0] = streak->place.vx;
    matrix.t[1] = streak->place.vy;
    matrix.t[2] = streak->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    omnislash_packet_pointer = DrawEffectModel(&omnislash_rush_streak_request, (u32 *)battle_frame->layers, 1, omnislash_packet_pointer);
    SetGeomOffset(middleX, middleY);
    if (!battle_paused) {
        streak->place.vz += streak->step.vz;
        streak->frame++;
        if (streak->frame == 12) {
            streak->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B0A30 DrawOmnislashBackdrop
 * WHAT IT DOES: Draws the turning backdrop of the leap before the last blow and starts the streaks that rush through it.
 * HOW: One sprite is drawn twice behind everything, at sizes 4 and 3, turning opposite ways. It gets brighter for 16 frames. Each frame starts up
 *      to 8 streaks of the list; the number grows with a sine wave. They stand on a circle of 500 to 999 units round the middle and get longer as
 *      the frames go by. The task ends after 85 frames.
 * Entry: nothing; the running task has the place. Exit: the packet pointer.
 */
void DrawOmnislashBackdrop(void)
{
    MATRIX unused;
    SVECTOR turn = {0, 0, 0};
    MovingEffectTask *backdrop;
    MovingEffectTask *streak;
    s32 i;
    s32 angle;
    s32 radius;
    s16 newStreaks;

    backdrop = RUNNING_PART;
    turn.vz = -backdrop->frame * 32;
    SetOmnislashBackdropMatrix(&backdrop->place, &turn, 0x4000);
    omnislash_backdrop_request.colour.r = omnislash_backdrop_request.colour.g = omnislash_backdrop_request.colour.b = omnislash_backdrop_light * 8;
    omnislash_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislash_backdrop_request, (u32 *)battle_frame->layers, 1, omnislash_packet_pointer);
    turn.vz = backdrop->frame * 32;
    SetOmnislashBackdropMatrix(&backdrop->place, &turn, 0x3000);
    omnislash_backdrop_request.colour.r = omnislash_backdrop_request.colour.g = omnislash_backdrop_request.colour.b = omnislash_backdrop_light * 8;
    omnislash_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&omnislash_backdrop_request, (u32 *)battle_frame->layers, 1, omnislash_packet_pointer);
    if (!battle_paused) {
        newStreaks = 8 - (rsin(backdrop->frame * 14 + 0x400) * 8 >> 12);
        for (i = 0; i < newStreaks; i++) {
            streak = &omnislash_rush_streaks[TakeOmnislashStreak()];
            streak->place.vx = 0;
            streak->place.vy = 0;
            streak->place.vz = 14000;
            streak->step.vz = -1200;
            streak->valueD = backdrop->frame * 120 + 0x800;
            angle = rand() % 0x1000;
            streak->valueC = angle;
            radius = rand() % 500 + 500;
            streak->place.vx += rcos(angle) * radius >> 12;
            streak->place.vy += rsin(angle) * radius >> 12;
        }
        if (backdrop->frame < 16) {
            omnislash_backdrop_light++;
        }
        backdrop->frame++;
        if (backdrop->frame == BACKDROP_FRAMES) {
            backdrop->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B1FC8 FlashOmnislashScreen
 * WHAT IT DOES: Makes the whole picture flash white when the last blow is over.
 * HOW: The brightness follows half a sine wave over 20 frames. It would go beyond 255 in the middle and is held there.
 * Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer.
 */
void FlashOmnislashScreen(void)
{
    MovingEffectTask *flash;

    flash = RUNNING_PART;
    battle_packet_pointer = AddScreenColour(omnislash_flash_light, omnislash_flash_light, omnislash_flash_light);
    if (!battle_paused) {
        omnislash_flash_light = rsin(flash->frame * 102) * 384 >> 12;
        omnislash_flash_light = omnislash_flash_light > 255 ? 255 : omnislash_flash_light;
        flash->frame++;
        if (flash->frame == 20) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B3388 RunOmnislashStreaks
 * WHAT IT DOES: Draws all streaks of the leap, frame by frame, until Omnislash is over.
 * HOW: Goes through the 200 places of the list. A streak that has ended gives its place free.
 * Entry: nothing. Exit: the list.
 */
void RunOmnislashStreaks(void)
{
    MovingEffectTask *task;
    MovingEffectTask *streak;

    task = RUNNING_PART;
    streak = omnislash_rush_streaks;
    for (omnislash_rush_streak_index = 0; omnislash_rush_streak_index < RUSH_STREAKS; omnislash_rush_streak_index++) {
        if (streak->state == 1) {
            DrawOmnislashRushStreak();
            if (streak->state == -1) {
                streak->state = streak->frame = 0;
            }
        }
        streak++;
    }
    if (omnislash_over == 1) {
        task->state = -1;
    }
}

/*
 * @routine m_bushin2 801B3464 StartOmnislashStreaks
 * WHAT IT DOES: Empties the list of the streaks and starts the task that draws them.
 * HOW: Sets the state and the frame of all 200 to 0.
 * Entry: nothing. Exit: the list.
 */
void StartOmnislashStreaks(void)
{
    MovingEffectTask *streak;
    s16 i;

    streak = omnislash_rush_streaks;
    for (i = 0; i < RUSH_STREAKS; i++) {
        streak->state = streak->frame = 0;
        streak++;
    }
    StartEffectTask(RunOmnislashStreaks);
}

/*
 * @routine m_bushin2 801B34BC TakeOmnislashStreak
 * WHAT IT DOES: Finds a free place for a streak of the leap and marks it as used.
 * HOW: Takes the first one with state 0. When all 200 are used it plays a sound and gives back nothing that was set.
 * Entry: nothing. Exit: the number of the place.
 */
s16 TakeOmnislashStreak(void)
{
    MovingEffectTask *streak;
    s16 i;

    streak = omnislash_rush_streaks;
    for (i = 0; i < RUSH_STREAKS; i++) {
        if (streak->state == 0) {
            streak->state = 1;
            return i;
        }
        streak++;
    }
    PlayBattleSoundAtActor(NO_FREE_STREAK_SOUND, -1, 64);
}
