/* Nightmare from its start to its end. */
#include "nightmare.h"

#define LARGEST_SPREAD 1266
#define LARGEST_TARGET 1900

/* What the stage's colour goes to, and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all */
} StageShade;

#define STAGE_SHADE (*(StageShade *)&stage_colour_red)

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

/*
 * @routine m_night 801B1B54 RunNightmare
 * WHAT IT DOES: Runs Nightmare frame by frame.
 * HOW: The stage goes dark in the first 6 frames and gets light again from 77 on. The screen goes white at 13 and comes back from 15 on. The whirl
 *      starts at 21, two sparks in each frame from 36 to 56, a streak in every other one from 50 to 64, and the four ghosts at 60. Sounds play at 50,
 *      60 and 85. The battle is told of the hit at 65, and the task ends at 85.
 * Entry: nothing; the running task holds the target's place and its size in valueD. Exit: the stage's colour and how far it goes there.
 */
void RunNightmare(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    s32 part;
    s32 size;
    s32 range;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame >= 13 && task->frame < 21) {
            if (task->frame == 13) {
                FadeScreenToWhite(1);
            }
            if (task->frame == 15) {
                FadeScreenFromWhite(2);
            }
        }
        if (task->frame == 21) {
            piece = START_TASK(UpdateNightmareWhirl);
            piece->place = task->place;
            piece->place.vy = 0;
            piece->stepX = 0;
            piece->stepY = 288;
            piece->stepZ = task->valueD * 0x1000 / 655;
            piece->valueB = (piece->stepZ >> 1) / 22;
            piece->valueC = 0;
            piece->stepC = piece->stepZ / 3 * 2 / 22;
        }
        if (task->frame >= 36 && task->frame <= 56) {
            size = task->valueD / 3 * 2;
            range = size;
            if (size > LARGEST_SPREAD) {
                size = LARGEST_SPREAD;
            }
            size = size * 0x1000 / 256;
            for (i = 0; i < 2; i++) {
                piece = START_TASK(UpdateNightmareSpark);
                piece->place = task->place;
                piece->place.vx += rand() % (range * 2) - range;
                piece->place.vy += rand() % (range * 2) - range;
                piece->place.vz += rand() % (range * 2) - range;
                part = rand() % 0x900 + 0x600;
                piece->valueD = size * part >> 12;
                piece->stepD = rand() % 3 * 64;
            }
        }
        if (task->frame >= 50 && task->frame <= 64 && task->frame & 1) {
            piece = START_TASK(UpdateNightmareStreak);
            piece->place = task->place;
            piece->stepX = rand() % 0x1000;
            piece->stepY = rand() % 170 + 128;
            if (piece->stepX & 1) {
                piece->stepY = -piece->stepY;
            }
            piece->stepZ = rand() % 0x400 - 0x200;
            piece->valueC = (task->frame * 700 & 0xFFF) + rand() % 500;
            size = task->valueD * 0x1000 / 1350;
            part = rand() % 0x600 + 0xB00;
            piece->valueD = size * part >> 12;
            piece->stepD = size >> 4;
            piece->valueE = rand() % 9 + 17;
        }
        if (task->frame == 60) {
            range = task->valueD + (task->valueD >> 1);
            for (i = 0; i < GHOSTS; i++) {
                piece = START_TASK(UpdateNightmareGhost);
                piece->place = task->place;
                piece->place.vy = -108;
                piece->place.pad = rand() % 8 + i;
                piece->stepX = rand() % 0x1000;
                piece->stepY = rand() % 120 + 70;
                if (piece->stepX & 1) {
                    piece->stepY = -piece->stepY;
                }
                piece->stepZ = range + rand() % 200;
                piece->valueD = 6225;
                piece->stepD = -(rand() % 50 + 28);
                piece->valueE = i;
                piece->valueF = 0;
                nightmare_ghost_trails[i].head = nightmare_ghost_trails[i].first = nightmare_ghost_trails[i].count = 0;
                nightmare_ghost_trails[i].capacity = 8;
                nightmare_ghost_trails[i].last = -1;
            }
        }
        if (task->frame == 50) {
            PlayEffectSound(40, GetSoundPan(&task->place), 362);
        } else if (task->frame == 60) {
            PlayEffectSound(41, GetSoundPan(&task->place), 379);
        } else if (task->frame == 85) {
            PlayEffectSound(41, GetSoundPan(&task->place), 0);
        }
        if (task->frame < 6) {
            STAGE_SHADE.r = STAGE_SHADE.g = STAGE_SHADE.b = 0;
            level = task->frame * 341;
        } else if (task->frame >= 77) {
            level = 0x800 - (task->frame - 77) * 256;
        } else {
            level = 0x800;
        }
        if (task->frame == 65) {
            ShowTargetHit(nightmare_target);
        }
        if (task->frame >= 85) {
            level = 0;
            task->state = -1;
        }
        STAGE_SHADE.level = level;
        task->frame++;
    }
}

/*
 * @routine m_night 801B2420 SetUpNightmare
 * WHAT IT DOES: Sets Nightmare up, one frame after its start.
 * HOW: Ends its own task and starts the one that runs the effect, at the middle of the target. The size follows the target's body, up to a limit.
 *      Then the texture is laid round the whirl.
 * Entry: nothing. Exit: one task more; the whirl's model has its texture places.
 */
void SetUpNightmare(void)
{
    ShownEffectTask *task;
    s32 size;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunNightmare);
    GetActorBonePosition(nightmare_target, battleModels[nightmare_target].centerPart, &task->place);
    size = battleModels[nightmare_target].bodyRadius + 432;
    if (size > LARGEST_TARGET) {
        size = LARGEST_TARGET;
    }
    task->valueD = size;
    NIGHT_WORK->model = nightmare_whirl_model;
    PrepareNightmareWind(NIGHT_WORK);
}
