/* Cloud's limit break Meteorain: he whirls up, and eight meteors fall on the targets from where he is. */
#include "meteorain.h"

#define METEORS 8
#define METEOR_FLIGHT_FRAMES 6
#define PUFFS 64
#define WIDEST_SPREAD 1900
#define NO_TARGET 255

/* One puff of smoke where a meteor has struck. */
typedef struct {
    s16 used;                   /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[0xA];              /* 0C */
    s16 size;                   /* 16 */
} SmokePuff;

/* The colour the stage goes to, and how far. */
typedef struct {
    u8 red;                     /* 00 */
    u8 green;                   /* 01 */
    u8 blue;                    /* 02 */
    u8 unk03;                   /* 03 */
    s16 amount;                 /* 04 */
} StageTint;

#define STAGE_TINT ((StageTint *)&stage_colour_red)

/* The fast RAM while a meteor is drawn. */
#define METEOR_MATRIX ((MATRIX *)0x1F800000)
#define METEOR_VIEW ((MATRIX *)0x1F800020)
#define METEOR_TURNED ((MATRIX *)0x1F800040)
#define METEOR_POINT ((SVECTOR *)0x1F800060)
#define METEOR_MOVED ((VECTOR *)0x1F800068)

extern s32 meteorain_outer_blast_model[];
extern s32 meteorain_inner_blast_model[];
extern s32 meteorain_blast_flash_model[];
extern s32 meteorain_flash_model[];
extern ModelDrawRequest meteorain_rock_request;
extern ModelDrawRequest meteorain_fire_request;
extern SVECTOR meteorain_rock_turn;
extern VECTOR meteorain_rock_scale;
extern MATRIX meteorain_shadow_matrix;
extern ModelDrawRequest meteorain_shadow_request;
extern SpriteFrameRequest meteorain_smoke_request;
extern SpriteRectRequest meteorain_light_request;
extern void *meteorain_packet_pointer;
extern s32 meteorain_attacker;
extern SVECTOR meteorain_origin;
extern SmokePuff meteorain_smoke_puffs[METEORS][PUFFS];

extern VECTOR *ApplyRotMatrix(SVECTOR *v, VECTOR *result);

/*
 * @routine m_mrain 801B08AC UpdateMeteorainSpark
 * WHAT IT DOES: Draws one spark behind a meteor and moves it on.
 * HOW: One point of the screen between red and yellow. It moves for three frames and ends after five.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void UpdateMeteorainSpark(void)
{
    s32 cue;
    s32 flag;
    MovingEffectTask *spark;
    TILE_1 *point;
    s32 depth;

    spark = &effect_tasks[current_effect_task];
    point = meteorain_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    depth = RotTransPers(&spark->place, (u32 *)&point->x0, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        SetTile1(point);
        point->r0 = 255;
        point->g0 = rand();
        point->b0 = 0;
        AddPrim(&battle_frame->depths[depth >> 2], point);
        meteorain_packet_pointer = point + 1;
    }
    if (!battle_paused) {
        if (spark->frame < 3) {
            spark->place.vx += spark->step.vx;
            spark->place.vy += spark->step.vy;
            spark->place.vz += spark->step.vz;
        }
        spark->frame++;
        if (spark->frame >= 5) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_mrain 801B0A08 UpdateMeteorainRock
 * WHAT IT DOES: Draws one meteor with its fire and its shadow, and moves it on.
 * HOW: The fire points the way it flies, the rock in it turns about all three axes, and the shadow lies below on the ground, in an order list of its
 *      own. Each frame leaves one spark behind it. It ends after 6 frames.
 * Entry: nothing; the running task holds place, step and, in target, the size. Exit: the packet pointer moves on.
 */
void UpdateMeteorainRock(void)
{
    SVECTOR way;
    s32 flag;
    MovingEffectTask *meteor;
    MovingEffectTask *spark;
    SVECTOR *point;
    VECTOR *moved;
    s32 angle;
    s32 i;

    point = METEOR_POINT;
    moved = METEOR_MOVED;
    meteor = &effect_tasks[current_effect_task];
    meteorain_rock_scale.vx = meteorain_rock_scale.vy = meteorain_rock_scale.vz = meteor->target;
    meteorain_shadow_matrix.m[0][0] = meteorain_shadow_matrix.m[1][1] = meteorain_shadow_matrix.m[2][2] = (meteor->target << 12) / 0xA00;
    way.vx = -meteor->step.vx;
    way.vy = -meteor->step.vy;
    way.vz = -meteor->step.vz;
    BuildDirectionMatrix(&way, METEOR_MATRIX);
    METEOR_MATRIX->t[0] = meteor->place.vx;
    METEOR_MATRIX->t[1] = meteor->place.vy;
    METEOR_MATRIX->t[2] = meteor->place.vz;
    ScaleMatrix(METEOR_MATRIX, &meteorain_rock_scale);
    CompMatrix(&battle_camera_matrix, METEOR_MATRIX, METEOR_VIEW);
    SetRotMatrix(METEOR_VIEW);
    SetTransMatrix(METEOR_VIEW);
    DRAW_MODEL(&meteorain_fire_request, meteorain_packet_pointer);
    RotMatrixYXZ(&meteorain_rock_turn, METEOR_TURNED);
    CompMatrix(METEOR_VIEW, METEOR_TURNED, METEOR_TURNED);
    SetRotMatrix(METEOR_TURNED);
    DRAW_MODEL(&meteorain_rock_request, meteorain_packet_pointer);
    meteorain_shadow_matrix.t[0] = meteor->place.vx;
    meteorain_shadow_matrix.t[2] = meteor->place.vz;
    CompMatrix(&battle_camera_matrix, &meteorain_shadow_matrix, METEOR_VIEW);
    SetRotMatrix(METEOR_VIEW);
    SetTransMatrix(METEOR_VIEW);
    meteorain_packet_pointer = DrawEffectModel(&meteorain_shadow_request, (u32 *)&battle_frame->layers[8], 1, meteorain_packet_pointer);
    if (!battle_paused) {
        SetRotMatrix(METEOR_MATRIX);
        SetTransMatrix(METEOR_MATRIX);
        for (i = 0; i < 1; i++) {
            angle = (i << 12) + rand() % 0x1000;
            point->vx = rsin(angle) * 1000 >> 12;
            point->vy = rcos(angle) * 1000 >> 12;
            point->vz = rand() % 1000;
            RotTrans(point, moved, &flag);
            spark = &effect_tasks[StartEffectTask(UpdateMeteorainSpark)];
            spark->place.vx = moved->vx;
            spark->place.vy = moved->vy;
            spark->place.vz = moved->vz;
            point->vz = 0;
            ApplyRotMatrix(point, moved);
            spark->step.vx = -moved->vx / 3;
            spark->step.vy = -moved->vy / 3;
            spark->step.vz = -moved->vz / 3;
        }
        meteorain_fire_request.textureScroll ^= 0x80;
        meteorain_rock_turn.vx += 0x80;
        meteorain_rock_turn.vy += 0x100;
        meteorain_rock_turn.vz += 0x180;
        meteor->frame++;
        if (meteor->frame >= METEOR_FLIGHT_FRAMES) {
            meteor->state = -1;
        }
        meteor->place.vx += meteor->step.vx;
        meteor->place.vy += meteor->step.vy;
        meteor->place.vz += meteor->step.vz;
    }
}

/*
 * @routine m_mrain 801B0F6C UpdateMeteorainSmoke
 * WHAT IT DOES: Draws the smoke where one meteor has struck and starts new puffs.
 * HOW: Each meteor has 64 places for puffs of its own. A puff shows eight pictures. In the first six frames two new ones start in each, at random
 *      places round the task's place. It ends after 17 frames.
 * Entry: nothing; the running task holds the place, the spread in valueD and the meteor's number in valueE. Exit: the packet pointer moves on.
 */
void UpdateMeteorainSmoke(void)
{
    ShownEffectTask *task;
    SmokePuff *puffs;
    s32 spread;
    s32 width;
    s32 j;
    s32 i;

    task = RUNNING_TASK;
    puffs = meteorain_smoke_puffs[task->valueE];
    for (i = 0; i < PUFFS; i++) {
        if (puffs[i].used) {
            meteorain_smoke_request.frame = puffs[i].frame;
            PlaceScaledBillboard(&puffs[i].place, puffs[i].size, -(puffs[i].size >> 3));
            DRAW_SPRITE(&meteorain_smoke_request, meteorain_packet_pointer);
            if (!battle_paused) {
                if (puffs[i].frame >= 7) {
                    puffs[i].used = 0;
                }
                puffs[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 16) {
            task->state = -1;
        }
        if (task->frame < 6) {
            spread = task->valueD;
            width = spread * 2;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < PUFFS && puffs[j].used; j++) {
                }
                if (j >= PUFFS) {
                    break;
                }
                puffs[j].used = 1;
                puffs[j].frame = 0;
                puffs[j].place.vx = task->place.vx + (rand() % width - spread);
                puffs[j].place.vy = task->place.vy - rand() % spread;
                puffs[j].place.vz = task->place.vz + (rand() % width - spread);
                puffs[j].size = rand() % 0x800 + 0x2000;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_mrain 801B1238 UpdateMeteorainOuterBlast
 * WHAT IT DOES: Draws the outer ring of fire where a meteor strikes and moves it on.
 * HOW: The model turns and grows, both more and more slowly. It gets darker from frame 8 on and ends after 17 frames.
 * Entry: nothing; the running task holds the place, the turn and its speed in stepX and stepY, the size and its growth in valueD and stepD.
 * Exit: the packet pointer moves on.
 */
void UpdateMeteorainOuterBlast(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *blast;

    blast = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = blast->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = blast->place.vx;
    matrix.t[1] = blast->place.vy;
    matrix.t[2] = blast->place.vz;
    scale.vx = scale.vy = scale.vz = blast->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = meteorain_outer_blast_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    if (blast->frame >= 8) {
        FAST_REQUEST->fade = 128 - (blast->frame - 8) * 16;
    }
    DRAW_MODEL(FAST_REQUEST, meteorain_packet_pointer);
    if (blast->frame >= 16) {
        blast->state = -1;
    }
    if (!battle_paused) {
        blast->stepX += blast->stepY;
        blast->stepY -= blast->stepY / 5;
        blast->valueD += blast->stepD;
        blast->stepD -= blast->stepD >> 2;
        blast->frame++;
    }
}

/*
 * @routine m_mrain 801B1420 UpdateMeteorainInnerBlast
 * WHAT IT DOES: Draws the inner ring of fire where a meteor strikes and moves it on.
 * HOW: The same as the outer ring, with another model.
 * Entry: nothing; the running task holds the same as there. Exit: the packet pointer moves on.
 */
void UpdateMeteorainInnerBlast(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *blast;

    blast = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = blast->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = blast->place.vx;
    matrix.t[1] = blast->place.vy;
    matrix.t[2] = blast->place.vz;
    scale.vx = scale.vy = scale.vz = blast->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = meteorain_inner_blast_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    if (blast->frame >= 8) {
        FAST_REQUEST->fade = 128 - (blast->frame - 8) * 16;
    }
    DRAW_MODEL(FAST_REQUEST, meteorain_packet_pointer);
    if (blast->frame >= 16) {
        blast->state = -1;
    }
    if (!battle_paused) {
        blast->stepX += blast->stepY;
        blast->stepY -= blast->stepY / 5;
        blast->valueD += blast->stepD;
        blast->stepD -= blast->stepD >> 2;
        blast->frame++;
    }
}

/*
 * @routine m_mrain 801B1608 UpdateMeteorainBlastFlash
 * WHAT IT DOES: Draws the flash where a meteor strikes and lets it grow.
 * HOW: The model goes to black from frame 4 on and ends after 13 frames.
 * Entry: nothing; the running task holds the place, the size and its growth in valueD and stepD. Exit: the packet pointer moves on.
 */
void UpdateMeteorainBlastFlash(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *flash;

    flash = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = flash->place.vx;
    matrix.t[1] = flash->place.vy;
    matrix.t[2] = flash->place.vz;
    scale.vx = scale.vy = scale.vz = flash->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = meteorain_blast_flash_model;
    FAST_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    if (flash->frame >= 4) {
        FAST_REQUEST->fade = (flash->frame - 4) * 0x200;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(FAST_REQUEST, meteorain_packet_pointer);
    if (flash->frame >= 12) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->valueD += flash->stepD;
        flash->frame++;
    }
}

/*
 * @routine m_mrain 801B179C UpdateMeteorainFlash
 * WHAT IT DOES: Draws the flash round Cloud in which he vanishes.
 * HOW: A model that faces the camera. It comes out of black in six frames, gets smaller for eight, and goes back to black from frame 17 on. It ends
 *      after 28 frames.
 * Entry: nothing; the running task holds the place, the size in valueD and how fast it shrinks in stepD. Exit: the packet pointer moves on.
 */
void UpdateMeteorainFlash(void)
{
    SVECTOR spare;              /* never used; the original keeps room for it */
    MATRIX spareMatrix;         /* nor these two */
    VECTOR spareScale;
    ShownEffectTask *flash;
    ModelDrawRequest *request;

    flash = RUNNING_TASK;
    PlaceScaledBillboard(&flash->place, flash->valueD, -576);
    request = FAST_REQUEST;
    request->model = meteorain_flash_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (flash->frame < 6) {
        request->fade = 0x1000 - flash->frame * 682;
    } else if (flash->frame >= 17) {
        request->fade = (flash->frame - 17) * 409;
    } else {
        request->fade = 0;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, meteorain_packet_pointer);
    if (flash->frame >= 27) {
        flash->state = -1;
    }
    if (!battle_paused) {
        if (flash->frame < 8) {
            flash->valueD -= flash->stepD;
        }
        flash->frame++;
    }
}

/*
 * @routine m_mrain 801B1940 UpdateMeteorainWhirl
 * WHAT IT DOES: Draws the whirl of wind round Cloud and moves it on.
 * HOW: The model turns, a little slower with each frame. It gets wider all the time and higher for nine frames. It gets darker from frame 12 on and
 *      ends after 21 frames.
 * Entry: nothing; the running task holds the place, the turn and its speed in stepX and stepY, the width and its growth in stepZ and
 *        valueB, the height and its growth in valueC and stepC. Exit: the packet pointer moves on.
 */
void UpdateMeteorainWhirl(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *whirl;

    whirl = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = whirl->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = whirl->place.vx;
    matrix.t[1] = whirl->place.vy;
    matrix.t[2] = whirl->place.vz;
    scale.vx = scale.vz = whirl->stepZ;
    scale.vy = whirl->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = meteorain_wind_model;
    FAST_REQUEST->flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    if (whirl->frame >= 12) {
        FAST_REQUEST->fade -= (whirl->frame - 12) * 16;
    }
    DRAW_MODEL(FAST_REQUEST, meteorain_packet_pointer);
    if (whirl->frame >= 20) {
        whirl->state = -1;
    }
    if (!battle_paused) {
        whirl->stepX += whirl->stepY;
        whirl->stepY -= whirl->stepY >> 6;
        whirl->stepZ += whirl->valueB;
        if (whirl->frame < 9) {
            whirl->valueC += whirl->stepC;
        }
        whirl->frame++;
    }
}

/*
 * @routine m_mrain 801B1B24 UpdateMeteorainLight
 * WHAT IT DOES: Draws one light that falls from Cloud and moves it on.
 * HOW: A part of a texture that faces the camera, eight pictures side by side. It falls a little slower with each frame and ends with its last
 *      picture.
 * Entry: nothing; the running task holds the place, the size in valueD and the way down in stepD. Exit: the packet pointer moves on.
 */
void UpdateMeteorainLight(void)
{
    ShownEffectTask *light;

    light = RUNNING_TASK;
    meteorain_light_request.u = light->frame * 32;
    PlaceScaledBillboard(&light->place, light->valueD, -(light->valueD >> 3));
    DRAW_SPRITE_RECT(&meteorain_light_request, meteorain_packet_pointer);
    if (light->frame >= 7) {
        light->state = -1;
    }
    if (!battle_paused) {
        light->place.vy += light->stepD;
        light->stepD -= light->stepD >> 4;
        light->frame++;
    }
}

/*
 * @routine m_mrain 801B1C14 RunMeteorainMeteor
 * WHAT IT DOES: Runs one meteor from its start to its smoke.
 * HOW: Waits the number of frames in place.pad. Then frame 0 starts the meteor from where Cloud is, frame 5 the two rings and the flash with the
 *      sound, frame 7 the smoke. It ends after 21 frames and three more for each meteor before it.
 * Entry: nothing; the running task holds the place the meteor strikes, its number in stepX, its size in valueD and the frames waited in valueE.
 * Exit: nothing.
 */
void RunMeteorainMeteor(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    MovingEffectTask *meteor;
    s32 size;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->valueE < task->place.pad) {
            task->valueE++;
        } else {
            if (task->frame == 0) {
                meteor = &effect_tasks[StartEffectTask(UpdateMeteorainRock)];
                meteor->place = meteorain_origin;
                meteor->step.vx = (task->place.vx - meteor->place.vx) / METEOR_FLIGHT_FRAMES;
                meteor->step.vy = (task->place.vy - meteor->place.vy) / METEOR_FLIGHT_FRAMES;
                meteor->step.vz = (task->place.vz - meteor->place.vz) / METEOR_FLIGHT_FRAMES;
                meteor->target = task->valueD;
            }
            if (task->frame == 5) {
                size = task->valueD * 700 / 0xA00;
                size += size >> 1;
                piece = START_TASK(UpdateMeteorainOuterBlast);
                piece->place = task->place;
                piece->stepX = rand() % 0x1000;
                piece->stepY = rand() % 240 + 300;
                piece->valueD = 0;
                piece->stepD = (size << 12) / 1200;
                piece = START_TASK(UpdateMeteorainInnerBlast);
                piece->place = task->place;
                piece->stepX = rand() % 0x1000;
                piece->stepY = -(rand() % 240 + 300);
                piece->valueD = 0;
                piece->stepD = (size << 12) / 1200;
                piece = START_TASK(UpdateMeteorainBlastFlash);
                piece->place = task->place;
                piece->valueD = piece->stepD = (size << 12) / 2100;
                PlayEffectSound(32, GetSoundPan(&task->place), 250);
            }
            if (task->frame == 7) {
                piece = START_TASK(UpdateMeteorainSmoke);
                piece->place = task->place;
                piece->valueD = task->valueD / 2;
                piece->valueE = task->stepX;
            }
            if (task->frame >= task->stepX * 3 + 20) {
                task->state = -1;
            }
            task->frame++;
        }
    }
}

/*
 * @routine m_mrain 801B2048 RunMeteorain
 * WHAT IT DOES: Runs the limit break.
 * HOW: Frame 1 starts the whirl, as large as Cloud's body needs, with its sound. Frame 25 starts eight lights one below the other, frame 28 the
 *      flash. Frame 40 starts one meteor for each of the eight targets in the battle's list, at a random place round it. The stage gets orange over
 *      the first 16 frames and goes back from frame 67 on. From frame 50 on every third frame gives the battle a message about the next target. The
 *      task ends after 76 frames.
 * Entry: nothing; the attacker is in the global. The running task counts the messages in valueE. Exit: nothing.
 */
void RunMeteorain(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    s32 radius;
    s32 number;
    s32 i;
    EffectMessage *message;
    s16 fade;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 1) {
            i = meteorain_origin.pad + 288;
            piece = START_TASK(UpdateMeteorainWhirl);
            piece->place = meteorain_origin;
            piece->place.vy = 0;
            piece->stepX = 0;
            piece->stepY = -288;
            piece->stepZ = (i << 12) / 750;
            piece->valueB = piece->stepZ / 9;
            piece->valueC = 0;
            piece->stepC = piece->stepZ / 9 * 2;
            PlayEffectSound(32, GetSoundPan(&task->place), 539);
        }
        if (task->frame == 25) {
            GetActorBonePosition(meteorain_attacker, battleModels[meteorain_attacker].centerPart, &meteorain_origin);
            for (i = 0; i < 8; i++) {
                piece = START_TASK(UpdateMeteorainLight);
                piece->place = meteorain_origin;
                piece->place.vx += rand() % 400 - 200;
                piece->place.vz += rand() % 400 - 200;
                meteorain_origin.vy += rand() % 60 + 150 + i * 4;
                piece->valueD = 0x2000 - i * 0x200;
                piece->stepD = rand() % 30 + 80 + i;
            }
            PlayEffectSound(41, GetSoundPan(&task->place), 48);
        }
        if (task->frame == 28) {
            i = meteorain_origin.pad + 576;
            number = i * 8;
            piece = START_TASK(UpdateMeteorainFlash);
            GetActorBonePosition(meteorain_attacker, battleModels[meteorain_attacker].centerPart, &piece->place);
            piece->valueD = (number << 12) / 1000;
            piece->stepD = (number - i << 12) / 8000;
            PlayEffectSound(32, GetSoundPan(&task->place), 392);
        }
        if (task->frame == 40) {
            GetActorBonePosition(meteorain_attacker, battleModels[meteorain_attacker].centerPart, &meteorain_origin);
            for (i = 0; i < METEORS; i++) {
                number = effectTargetList[i];
                if (number == NO_TARGET) {
                    break;
                }
                piece = START_TASK(RunMeteorainMeteor);
                GetActorBonePosition(number, battleModels[number].centerPart, &piece->place);
                radius = battleModels[number].bodyRadius + 288;
                if (radius > WIDEST_SPREAD) {
                    radius = WIDEST_SPREAD;
                }
                piece->place.vx += rand() % (radius * 2) - radius;
                piece->place.vy = 0;
                piece->place.vz += rand() % (radius * 2) - radius;
                piece->place.pad = rand() % 9 + (i >> 1) + 1;
                piece->stepX = i;
                piece->stepY = number;
                piece->valueD = rand() % 0x300 + 0x500;
                piece->valueE = 0;
            }
        }
        if (task->frame < 16) {
            STAGE_TINT->red = 84;
            STAGE_TINT->green = 28;
            STAGE_TINT->blue = 4;
            fade = task->frame * 144;
        } else if (task->frame >= 67) {
            fade = 0x900 - (task->frame - 67) * 288;
        } else {
            fade = 0x900;
        }
        if (task->frame >= 50 && !(task->frame % 3)) {
            i = effectTargetList[task->valueE];
            if (i != NO_TARGET) {
                message = NewEffectMessage(10);
                message->target = i;
                message->angle = task->valueE;
                task->valueE++;
            }
        }
        if (task->frame >= 75) {
            fade = 0;
            task->state = -1;
        }
        STAGE_TINT->amount = fade;
        task->frame++;
    }
}

/*
 * @routine m_mrain 801B27A4 SetUpMeteorain
 * WHAT IT DOES: Gets the limit break ready and starts it.
 * HOW: Keeps the attacker's place and how far its body reaches, starts the task that runs the limit break, and lays the texture round the wind.
 * Entry: nothing; the attacker is in the global. Exit: nothing; the task ends at once.
 */
void SetUpMeteorain(void)
{
    SVECTOR spare;              /* never used; the original keeps room for it */

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(meteorain_attacker, battleModels[meteorain_attacker].centerPart, &meteorain_origin);
    meteorain_origin.pad = battleModels[meteorain_attacker].bodyRadius;
    effect_tasks[StartEffectTask(RunMeteorain)].target = 0;
    WIND_WORK->model = meteorain_wind_model;
    PrepareMeteorainWind(WIND_WORK);
}
