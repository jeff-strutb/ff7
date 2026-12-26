/* The spell Fire 3 on all targets: a flash, lights all around, and one large blast with a light on the ground while the stage goes dark. */
#include "fire_3_all.h"

#define BLAST_WORK ((BlastDrawWork *)0x1F800000)

extern u8 fire3_all_textures[];
extern s32 fire3_all_blast_model[];
extern s32 fire3_all_light_model[];
extern s32 fire3_all_ground_light_model[];
extern void *fire3_all_packet_pointer;
extern MovingEffectTask *fire3_all_packet_task;
extern s32 fire3_all_targets;

extern void Fire3AllPacketBufferTask(void);

/*
 * @routine m_faiga2 801B0BD0 DrawFire3AllBlast
 * WHAT IT DOES: Draws the blast.
 * HOW: It grows, by an eighth less in each frame. From frame 12 on its colours go to black; frame 24 ends it.
 * Entry: nothing; the running task has the place, the size and the growth. Exit: the packet pointer moves on.
 */
void DrawFire3AllBlast(void)
{
    FlamesTask *task;
    s32 fade;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    VECTOR unusedScale;

    task = THIS_TASK(FlamesTask);
    PlaceScaledBillboard(&task->place, task->size, 0);
    if (task->frame >= 12) {
        fade = (task->frame - 12) * 341;
    } else {
        fade = 0;
    }
    BLAST_WORK->model = fire3_all_blast_model;
    BLAST_WORK->order = battle_frame->depths;
    BLAST_WORK->depthShift = 12;
    BLAST_WORK->packet = fire3_all_packet_pointer;
    SetFarColor(0, 0, 0);
    fire3_all_packet_pointer = DrawFire3AllModel(BLAST_WORK, fade);
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        task->growth -= task->growth >> 3;
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B0D0C DrawFire3AllGroundLight
 * WHAT IT DOES: Draws the light of the blast on the ground.
 * HOW: A model laid flat that grows. It comes out of black over 6 frames and goes back to it from frame 12 on; frame 24 ends it.
 * Entry: nothing; the running task has the place, the size and the growth. Exit: the packet pointer moves on.
 */
void DrawFire3AllGroundLight(void)
{
    FlamesTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ModelDrawRequest *request;

    task = THIS_TASK(FlamesTask);
    turn.vx = -0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = WORK_REQUEST;
    request->model = fire3_all_ground_light_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 6) {
        request->fade = 0x1000 - task->frame * 597;
    } else if (task->frame >= 12) {
        request->fade = (task->frame - 12) * 298;
    } else {
        request->fade = 0x200;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, fire3_all_packet_pointer);
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B0EF4 RunFire3AllBlast
 * WHAT IT DOES: Runs the blast, the dark stage and the hit.
 * HOW: The blast and its light on the ground start in frame 32, from nothing. The stage fades to a dark red over the first 8 frames and comes back
 *      from frame 58 on. The targets are hit in frame 57; frame 66 ends it.
 * Entry: nothing; the running task has the place and the size. Exit: the stage's colour and fade are set.
 */
void RunFire3AllBlast(void)
{
    FireSourceTask *task;
    FlamesTask *blast;
    s32 reach;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = THIS_TASK(FireSourceTask);
        if (task->frame == 32) {
            reach = task->size << 12;
            blast = NEW_TASK(FlamesTask, DrawFire3AllBlast);
            blast->place = task->place;
            blast->size = 0;
            blast->growth = reach / 1300 / 2;
            blast = NEW_TASK(FlamesTask, DrawFire3AllGroundLight);
            blast->place = task->place;
            blast->size = 0;
            blast->growth = reach / 1450 / 2;
        }
        if (task->frame < 8) {
            STAGE_FADE->red = 32;
            STAGE_FADE->green = STAGE_FADE->blue = 0;
            level = task->frame * (DARK_STAGE / 8);
        } else if (task->frame >= 58) {
            level = DARK_STAGE - (task->frame - 58) * 597;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = DARK_STAGE;
        }
        if (task->frame == 57) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & fire3_all_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 66) {
            level = 0;
            STAGE_FADE->red = 0;
            task->state = -1;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B1128 DrawFire3AllFlash
 * WHAT IT DOES: Draws the flash the spell begins with, and makes the screen flash white twice with it.
 * HOW: A model that shrinks in each frame and has its first size again in frame 5. The screen goes white in frames 2 and 6 and comes back after each.
 * Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
 */
void DrawFire3AllFlash(void)
{
    FlashTask *task;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    VECTOR unusedScale;

    task = THIS_TASK(FlashTask);
    PlaceScaledBillboard(&task->place, task->size, -(task->size >> 3));
    WORK_REQUEST->model = fire3_all_light_model;
    WORK_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = 0;
    WORK_REQUEST->texturePage = 0;
    WORK_REQUEST->palette = 0;
    DRAW_MODEL(WORK_REQUEST, fire3_all_packet_pointer);
    if (task->frame >= 12) {
        task->state = -1;
    }
    if (!battle_paused) {
        switch (task->frame) {
        case 0:
        case 1:
            task->size -= task->shrink;
            break;
        case 2:
            FadeScreenToWhite(1);
            task->size -= task->shrink;
            break;
        case 3:
            FadeScreenFromWhite(2);
            task->size -= task->shrink;
            break;
        case 4:
            task->size = task->firstSize;
            break;
        case 5:
            task->size -= task->shrink;
            break;
        case 6:
            FadeScreenToWhite(1);
            task->size -= task->shrink;
            break;
        case 7:
            FadeScreenFromWhite(4);
        case 8:
        case 9:
        case 10:
        case 11:
            task->size -= task->shrink;
            break;
        }
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B128C DrawFire3AllLight
 * WHAT IT DOES: Draws one of the lights around the targets.
 * HOW: The model of the flash, smaller in each frame and going to black. It ends after frame 5.
 * Entry: nothing; the running task has the place, the size and how much it shrinks. Exit: the packet pointer moves on.
 */
void DrawFire3AllLight(void)
{
    FlashTask *task;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    VECTOR unusedScale;

    task = THIS_TASK(FlashTask);
    PlaceScaledBillboard(&task->place, task->size, -(task->size >> 3));
    WORK_REQUEST->model = fire3_all_light_model;
    WORK_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    WORK_REQUEST->textureScroll = 0;
    WORK_REQUEST->fade = 0;
    WORK_REQUEST->texturePage = 0;
    WORK_REQUEST->palette = 0;
    WORK_REQUEST->fade = task->frame * 682;
    SetFarColor(0, 0, 0);
    DRAW_MODEL(WORK_REQUEST, fire3_all_packet_pointer);
    if (task->frame >= 5) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size -= task->shrink;
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B13C4 RunFire3AllLights
 * WHAT IT DOES: Starts the lights around the targets.
 * HOW: Three in each of the frames 3 to 34, at random places up to one and a half times the size away. Each has a random size, larger from frame to
 *      frame, and loses a sixth of it in each frame.
 * Entry: nothing; the running task has the place and the size. Exit: nothing.
 */
void RunFire3AllLights(void)
{
    FireSourceTask *task;
    FlashTask *light;
    s32 scale;
    s32 size;
    s32 range;
    s32 half;
    s32 i;

    task = THIS_TASK(FireSourceTask);
    if (!battle_paused) {
        if (task->frame > 2 && task->frame < 35) {
            half = task->size;
            size = (half << 12) / 2000;
            half += half >> 1;
            range = half * 2;
            for (i = 0; i < 3; i++) {
                light = NEW_TASK(FlashTask, DrawFire3AllLight);
                light->place = task->place;
                light->place.vx += rand() % range - half;
                light->place.vy += rand() % range - half;
                light->place.vz += rand() % range - half;
                scale = task->extra + 0x800 + rand() % 0x1000;
                light->size = scale * size >> 12;
                light->shrink = light->size / 6;
            }
            task->extra += task->extraStep;
        }
        if (task->frame >= 46) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_faiga2 801B162C PlaceFire3All
 * WHAT IT DOES: Starts the flash, the blast and the lights, one frame after the spell itself.
 * HOW: The routine of the spell on one target, with the number of targets set to two after they are counted. So the place is always their middle,
 *      1792 above the ground, and the size is fixed.
 * Entry: nothing; the running task ends. Exit: nothing.
 */
void PlaceFire3All(void)
{
    FlashTask *task;
    FireSourceTask *source;
    s32 target;
    s32 count;
    s32 i;
    s32 size;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & fire3_all_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    task = THIS_TASK(FlashTask);
    task->state = -1;
    task = NEW_TASK(FlashTask, DrawFire3AllFlash);
    count = 2;
    if (count == 1) {
        GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
        size = battleModels[target].bodyRadius + 256;
        if (size > LARGEST_TARGET) {
            size = LARGEST_TARGET;
        }
    } else {
        GetTargetsCentre(fire3_all_targets, &task->place);
        task->place.vy = -1792;
        size = 0x600;
    }
    task->size = 0x2ABD;
    task->shrink = task->size / 8;
    task->firstSize = task->size;
    task->nearer = size >> 1;
    source = NEW_TASK(FireSourceTask, RunFire3AllBlast);
    source->place = task->place;
    source->size = size;
    source = NEW_TASK(FireSourceTask, RunFire3AllLights);
    source->place = task->place;
    source->size = size;
    source->extra = 0;
    source->extraStep = 128;
}

/*
 * @routine m_faiga2 801B1770 StartFire3AllOnTargets
 * WHAT IT DOES: Starts the spell Fire 3 on all targets.
 * HOW: Starts the task that changes the packet buffers, loads the textures, starts the task that sets everything up, and plays the sound from the
 *      targets' side.
 * Entry: a bit for each target. Exit: the targets are kept for the hit.
 */
void StartFire3AllOnTargets(s32 targets)
{
    fire3_all_packet_task = NEW_TASK(MovingEffectTask, Fire3AllPacketBufferTask);
    EffectTexturesLoad(fire3_all_textures, 0, 0, 0);
    StartEffectTask(PlaceFire3All);
    fire3_all_targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 169);
}
