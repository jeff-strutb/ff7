/* Life 2 and Angel Whisper: the battle goes dark but for the revived, beams and motes of light rise or fall, and a creature passes through. */
#include "revival.h"

/* How an actor looked before the darkness. */
typedef struct {
    s16 transparency;           /* 00 */
    s16 pulseTimer;             /* 02 */
    u8 red, green, blue;        /* 04 */
    u8 unk07;                   /* 07 */
} SavedLook;

/* The stage's own colour and how far it is faded to it. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 fade;                   /* 04: 0x1000 is all */
} StageLook;

#define STAGE ((StageLook *)&stage_colour_red)

#define BEAM_REQUEST ((ModelDrawRequest *)0x1F800000)

/* The whole effect lasts this long. */
#define LIFE_2_FRAMES 75

/* The size of the light over one target. A light of this size has a beam of size 1. */
#define LIGHT_SIZE 700

extern s32 life_2_beam_model[];
extern TintedSpriteRequest life_2_mote_request;
extern SavedLook life_2_saved_looks[];

/*
 * @routine m_raise 801B0CCC RunLife2Creature
 * WHAT IT DOES: Runs the creature of Life 2.
 * HOW: Frame 1 tells the battle to show it, frame 26 to take it away. It moves with half its speed until frame 16 and then with all of it. The task
 *      ends after frame 42.
 * Entry: nothing; the running task holds the place, the turn in step.vx and the creature's step in valueC. Exit: nothing.
 */
void RunLife2Creature(void)
{
    MovingEffectTask *task;
    EffectMessage *message;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 1) {
            message = NewEffectMessage(1);
            *(SVECTOR *)&message->x = task->place;
            message->angle = task->step.vx;
        } else if (task->frame == 26) {
            NewEffectMessage(2);
        }
        if (task->frame > 1 && task->frame < 16) {
            battleModels[CREATURE].place.vy += task->valueC >> 1;
        } else if (task->frame >= 16) {
            battleModels[CREATURE].place.vy += task->valueC;
        }
        if (task->frame >= 42) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_raise 801B0DF4 RunLife2Mote
 * WHAT IT DOES: Draws one mote of light and moves it on.
 * HOW: It gets darker with every frame, moves up or down more and more slowly and ends after 16 frames.
 * Entry: nothing; the running task holds the place, the size in stepY and the way in valueB. Exit: the packet pointer moves on.
 */
void RunLife2Mote(void)
{
    ShownEffectTask *mote;

    mote = RUNNING_TASK;
    PlaceScaledBillboard(&mote->place, mote->stepY, -(mote->stepY >> 3));
    life_2_mote_request.colour.r = life_2_mote_request.colour.g = life_2_mote_request.colour.b = 128 - mote->frame * 6;
    DRAW_SPRITE(&life_2_mote_request, revive_packets);
    if (mote->frame >= 16) {
        mote->state = -1;
    }
    if (!battle_paused) {
        mote->place.vy += mote->valueB;
        if (mote->stepY < 0) {
            mote->stepY = 0;
        }
        mote->valueB -= mote->valueB >> 4;
        mote->frame++;
    }
}

/*
 * @routine m_raise 801B0F08 RunLife2Beam
 * WHAT IT DOES: Draws one beam of light and makes it wider and shorter.
 * HOW: A half clear model whose light goes away from frame 2 on. The height sinks more and more slowly and stops at 0. It ends after 10 frames.
 * Entry: nothing; the running task holds the place, the turn in stepX, the width in stepY and its growth in stepZ, the height in valueB and what it
 *        loses in valueC. Exit: the packet pointer moves on.
 */
void RunLife2Beam(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *beam;
    ModelDrawRequest *request;

    beam = RUNNING_TASK;
    turn.vx = beam->stepX;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = beam->place.vx;
    matrix.t[1] = beam->place.vy;
    matrix.t[2] = beam->place.vz;
    scale.vx = scale.vz = beam->stepY;
    scale.vy = beam->valueB;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = BEAM_REQUEST;
    request->model = life_2_beam_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->texturePage = 32;
    request->palette = 0;
    if (beam->frame >= 2) {
        request->fade = 128 - (beam->frame - 2) * 16;
    } else {
        request->fade = 128;
    }
    DRAW_MODEL(request, revive_packets);
    if (beam->frame >= 10) {
        beam->state = -1;
    }
    if (!battle_paused) {
        beam->stepY += beam->stepZ;
        beam->valueB -= beam->valueC;
        if (beam->valueB < 0) {
            beam->valueB = 0;
        }
        beam->valueC -= beam->valueC >> 4;
        beam->frame++;
    }
}

/*
 * @routine m_raise 801B10D0 RunLife2Darkness
 * WHAT IT DOES: Makes the battle dark and light again.
 * HOW: Frame 0 keeps how every actor looks. In frames 0 to 9 stage and actors fade away. The revived come back in frames 38 to 56, the others and the
 *      stage from frame 67 on. The last frame puts every look back.
 * Entry: nothing; the running task counts the frames. Exit: the looks of the actors and the stage's fade.
 */
void RunLife2Darkness(void)
{
    MovingEffectTask *task;
    s32 i;
    s32 level;
    s16 stage;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 0) {
            for (i = 0; i < ACTORS; i++) {
                life_2_saved_looks[i].transparency = battleModels[i].transparency;
                life_2_saved_looks[i].pulseTimer = battleModels[i].pulseTimer;
                life_2_saved_looks[i].red = battleModels[i].red;
                life_2_saved_looks[i].green = battleModels[i].green;
                life_2_saved_looks[i].blue = battleModels[i].blue;
                battleModels[i].displayFlags |= 1;
                battleModels[i].transparency = 0;
                battleModels[i].red = battleModels[i].green = battleModels[i].blue = 0;
            }
        }
        if (task->frame < 10) {
            level = task->frame * 409;
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].transparency = level;
            }
        } else if (task->frame >= 67) {
            level = 0x1000 - (task->frame - 67) * 512;
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & revive_targets) {
                    continue;
                }
                battleModels[i].transparency = level;
            }
        }
        if (task->frame >= 38 && task->frame <= 56) {
            level = 0x1000 - (task->frame - 38) * 227;
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & revive_targets) {
                    battleModels[i].transparency = level;
                }
            }
        }
        if (task->frame < 10) {
            STAGE->red = STAGE->green = STAGE->blue = 0;
            stage = task->frame * 409;
        } else if (task->frame >= 67) {
            stage = 0x1000 - (task->frame - 67) * 512;
        } else {
            stage = 0x1000;
        }
        STAGE->fade = stage;
        if (task->frame >= LIFE_2_FRAMES) {
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].displayFlags &= 0xFE;
                battleModels[i].transparency = life_2_saved_looks[i].transparency;
                battleModels[i].pulseTimer = life_2_saved_looks[i].pulseTimer;
                battleModels[i].red = life_2_saved_looks[i].red;
                battleModels[i].green = life_2_saved_looks[i].green;
                battleModels[i].blue = life_2_saved_looks[i].blue;
            }
            STAGE->fade = 0;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_raise 801B14BC RunLife2Light
 * WHAT IT DOES: Runs the light of Life 2, which rises from the ground.
 * HOW: A beam every third frame in frames 10 to 32, four or five rising motes a frame in frames 24 to 38, and the creature in frame 28. The targets
 *      are treated as hit in frame 60; the task ends after frame 75.
 * Entry: nothing; the running task holds the place, the turn in step.vx, the size in step.vy and in step.vz 1 for more targets than one. Exit:
 *      nothing.
 */
void RunLife2Light(void)
{
    MovingEffectTask *light;
    ShownEffectTask *started;
    s32 size;                   /* of a mote */
    s32 radius;
    s32 width;
    s32 count;
    s32 n;                      /* the size of a beam, then a count */
    s16 beat;

    if (!battle_paused) {
        light = &effect_tasks[current_effect_task];
        if (light->frame >= 10 && light->frame <= 32) {
            beat = light->frame % 3;
            if (!beat) {
                n = (light->step.vy << 12) / LIGHT_SIZE;
                started = START_TASK(RunLife2Beam);
                started->place = light->place;
                started->stepX = 0x800;
                started->stepY = n >> 1;
                started->stepZ = n / 8;
                started->valueB = n / 3 * 2;
                started->valueC = started->valueB / 8;
            }
        }
        if (light->frame >= 24 && light->frame <= 38) {
            radius = light->step.vy;
            width = radius * 2;
            count = light->step.vz + 4;
            for (n = 0; n < count; n++) {
                started = START_TASK(RunLife2Mote);
                started->place = light->place;
                started->place.vx += rand() % width - radius;
                started->place.vy += -(rand() % 233);
                started->place.vz += rand() % width - radius;
                started->stepY = 0x555;
                size = rand() % 0xC00 + 0x800;
                started->stepY = started->stepY * size >> 12;
                started->stepZ = started->stepY >> 4;
                started->valueB = -(rand() % 120 + 100);
            }
        }
        if (light->frame == 28) {
            started = START_TASK(RunLife2Creature);
            started->place = light->place;
            started->stepX = light->step.vx;
            started->valueC = -80;
        }
        if (light->frame == 60) {
            for (n = 0; n < ACTORS; n++) {
                if (1 << n & revive_targets) {
                    ShowTargetHit(n);
                }
            }
        }
        if (light->frame >= LIFE_2_FRAMES) {
            light->state = -1;
        }
        light->frame++;
    }
}

/*
 * @routine m_raise 801B18D8 RunAngelWhisperLight
 * WHAT IT DOES: Runs the light of Angel Whisper, which falls from above.
 * HOW: As the light of Life 2, but the beams are not turned over, the motes start lower and fall, and the creature starts lower and comes down.
 * Entry: nothing; the running task holds the place, the turn in step.vx, the size in step.vy and in step.vz 1 for more targets than one. Exit:
 *      nothing.
 */
void RunAngelWhisperLight(void)
{
    MovingEffectTask *light;
    ShownEffectTask *started;
    s32 size;                   /* of a mote */
    s32 radius;
    s32 width;
    s32 count;
    s32 n;                      /* the size of a beam, then a count */
    s16 beat;

    if (!battle_paused) {
        light = &effect_tasks[current_effect_task];
        if (light->frame >= 10 && light->frame <= 32) {
            beat = light->frame % 3;
            if (!beat) {
                n = (light->step.vy << 12) / LIGHT_SIZE;
                started = START_TASK(RunLife2Beam);
                started->place = light->place;
                started->stepX = 0;
                started->stepY = n >> 1;
                started->stepZ = n / 8;
                started->valueB = n / 3 * 2;
                started->valueC = started->valueB / 8;
            }
        }
        if (light->frame >= 24 && light->frame <= 38) {
            radius = light->step.vy;
            width = radius * 2;
            count = light->step.vz + 4;
            for (n = 0; n < count; n++) {
                started = START_TASK(RunLife2Mote);
                started->place = light->place;
                started->place.vx += rand() % width - radius;
                started->place.vy += rand() % 233 + 100;
                started->place.vz += rand() % width - radius;
                started->stepY = 0x555;
                size = rand() % 0xC00 + 0x800;
                started->stepY = started->stepY * size >> 12;
                started->stepZ = started->stepY >> 4;
                started->valueB = rand() % 100 + 90;
            }
        }
        if (light->frame == 28) {
            started = START_TASK(RunLife2Creature);
            started->place = light->place;
            started->place.vy += 512;
            started->stepX = light->step.vx;
            started->valueC = 60;
        }
        if (light->frame == 60) {
            for (n = 0; n < ACTORS; n++) {
                if (1 << n & revive_targets) {
                    ShowTargetHit(n);
                }
            }
        }
        if (light->frame >= LIFE_2_FRAMES) {
            light->state = -1;
        }
        light->frame++;
    }
}

/*
 * @routine m_raise 801B1D04 SetUpLife2Scene
 * WHAT IT DOES: Sets up the scene of Life 2 and Angel Whisper.
 * HOW: Counts the targets. One target gets the light at its feet, or for Angel Whisper 2560 above it. More targets share one light of twice the size
 *      at their middle, at the caster's height. Then the darkness starts and this task ends.
 * Entry: nothing; targets, caster and form are in globals. Exit: the only target in a global.
 */
void SetUpLife2Scene(void)
{
    MovingEffectTask *light;
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & revive_targets) {
            count++;
            if (count == 1) {
                life_2_only_target = i;
            }
        }
    }
    light = &effect_tasks[current_effect_task];
    light->state = -1;
    if (count == 1) {
        if (revive_second_form) {
            light = &effect_tasks[StartEffectTask(RunAngelWhisperLight)];
            GetActorBonePosition(life_2_only_target, battleModels[life_2_only_target].centerPart, &light->place);
            light->place.vy = battleModels[life_2_only_target].place.vy - 2560;
            PlayEffectSound(32, GetTargetsSoundPan(revive_targets), 423);
        } else {
            light = &effect_tasks[StartEffectTask(RunLife2Light)];
            GetActorBonePosition(life_2_only_target, battleModels[life_2_only_target].centerPart, &light->place);
            light->place.vy = battleModels[life_2_only_target].place.vy;
            PlayEffectSound(32, GetTargetsSoundPan(revive_targets), 423);
        }
        light->step.vx = battleModels[life_2_only_target].turn.vy;
        light->step.vy = LIGHT_SIZE;
        light->step.vz = 0;
    } else {
        light = &effect_tasks[StartEffectTask(RunLife2Light)];
        GetTargetsCentre(revive_targets, &light->place);
        light->place.vy = battleModels[revive_caster].place.vy;
        light->step.vx = battleModels[revive_caster].turn.vy;
        light->step.vy = LIGHT_SIZE * 2;
        light->step.vz = 1;
        PlayEffectSound(32, GetTargetsSoundPan(revive_targets), 423);
    }
    StartEffectTask(RunLife2Darkness);
}
