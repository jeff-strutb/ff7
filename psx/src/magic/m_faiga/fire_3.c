/* The spell Fire 3 on its targets: a flash, explosions all around, and three rings of flames that turn and grow while the stage goes dark. */
#include "fire_3.h"

extern u8 fire3_textures[];
extern s32 fire3_inner_flames_model[];
extern s32 fire3_outer_flames_model[];
extern SpriteFrameRequest fire3_flash_request;
extern SpriteFrameRequest fire3_explosion_request;
extern void *fire3_packet_pointer;
extern MovingEffectTask *fire3_packet_task;
extern s32 fire3_targets;

extern void Fire3PacketBufferTask(void);

/*
 * @routine m_faiga 801B00A4 DrawFire3InnerFlames
 * WHAT IT DOES: Draws the inner flames of Fire 3.
 * HOW: Place, angle and size make a matrix; the request for the model is made in the fast RAM. The flames get brighter over 13 frames, fade from
 *      frame 20 on and end after frame 29.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFire3InnerFlames(void)
{
    FlamesTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ModelDrawRequest *request;

    task = THIS_TASK(FlamesTask);
    turn.vx = 0;
    turn.vy = task->angle + task->firstAngle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = WORK_REQUEST;
    request->model = fire3_inner_flames_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = MIDDLE_BRIGHTNESS;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame < 13) {
        request->fade -= (13 - task->frame) * 9;
    } else if (task->frame >= 20) {
        request->fade -= (task->frame - 20) * 14;
    }
    DRAW_MODEL(request, fire3_packet_pointer);
    if (task->frame >= 29) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->angleStep;
        task->frame++;
    }
}

/*
 * @routine m_faiga 801B0284 DrawFire3OuterFlames
 * WHAT IT DOES: Draws the outer flames of Fire 3.
 * HOW: As the inner ones, with another model. They fade from frame 22 on and end after frame 35.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFire3OuterFlames(void)
{
    FlamesTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ModelDrawRequest *request;

    task = THIS_TASK(FlamesTask);
    turn.vx = 0;
    turn.vy = task->angle + task->firstAngle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = WORK_REQUEST;
    request->model = fire3_outer_flames_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = MIDDLE_BRIGHTNESS;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame < 13) {
        request->fade -= (13 - task->frame) * 9;
    } else if (task->frame >= 22) {
        request->fade -= (task->frame - 22) * 9;
    }
    DRAW_MODEL(request, fire3_packet_pointer);
    if (task->frame >= 35) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->angleStep;
        task->frame++;
    }
}

/*
 * @routine m_faiga 801B0458 DrawFire3SlowFlames
 * WHAT IT DOES: Draws the slow flames of Fire 3.
 * HOW: The model of the outer flames once more. They fade from frame 23 on and end after frame 36.
 * Entry: nothing; the running task has the place, the angle and the size, and how both change. Exit: the packet pointer moves on.
 */
void DrawFire3SlowFlames(void)
{
    FlamesTask *task;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ModelDrawRequest *request;

    task = THIS_TASK(FlamesTask);
    turn.vx = 0;
    turn.vy = task->angle + task->firstAngle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = WORK_REQUEST;
    request->model = fire3_outer_flames_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = MIDDLE_BRIGHTNESS;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame < 13) {
        request->fade -= (13 - task->frame) * 9;
    } else if (task->frame >= 23) {
        request->fade -= (task->frame - 23) * 9;
    }
    DRAW_MODEL(request, fire3_packet_pointer);
    if (task->frame >= 36) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->size += task->growth;
        if (task->size < 0) {
            task->size = LARGEST_SIZE;
        }
        task->angle += task->angleStep;
        task->frame++;
    }
}

/*
 * @routine m_faiga 801B062C RunFire3Flames
 * WHAT IT DOES: Runs the flames of Fire 3, the dark stage and the hit.
 * HOW: The three rings of flames start in frame 8, each at half its size for the target and growing by a thirty-second of it. The stage fades to a
 *      dark red over the first 8 frames and comes back from frame 38 on. The targets are hit in frame 29; frame 46 ends it.
 * Entry: nothing; the running task has the place and the size of the target. Exit: the stage's colour and fade are set.
 */
void RunFire3Flames(void)
{
    FireSourceTask *task;
    FlamesTask *flames;
    s32 reach;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = THIS_TASK(FireSourceTask);
        if (task->frame == 8) {
            reach = task->size << 12;
            flames = NEW_TASK(FlamesTask, DrawFire3InnerFlames);
            flames->angle = 0;
            flames->firstAngle = 0;
            flames->angleStep = -20;
            flames->place = task->place;
            flames->size = reach / 750 >> 1;
            flames->growth = reach / 750 / 32;
            flames = NEW_TASK(FlamesTask, DrawFire3OuterFlames);
            flames->angle = 0;
            flames->firstAngle = -0x400;
            flames->angleStep = -34;
            flames->place = task->place;
            flames->size = reach / 620 >> 1;
            flames->growth = reach / 620 / 32;
            flames = NEW_TASK(FlamesTask, DrawFire3SlowFlames);
            flames->angle = 0;
            flames->firstAngle = -0x400;
            flames->angleStep = -26;
            flames->place = task->place;
            flames->size = reach / 600 >> 1;
            flames->growth = reach / 600 / 32;
        }
        if (task->frame < 8) {
            STAGE_FADE->red = 32;
            STAGE_FADE->green = STAGE_FADE->blue = 0;
            level = task->frame * (DARK_STAGE / 8);
        } else if (task->frame >= 38) {
            level = DARK_STAGE - (task->frame - 38) * 597;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = DARK_STAGE;
        }
        if (task->frame == 29) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & fire3_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 46) {
            level = 0;
            STAGE_FADE->red = 0;
            task->state = -1;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_faiga 801B0914 DrawFire3Flash
 * WHAT IT DOES: Draws the flash Fire 3 begins with, and makes the screen flash white twice with it.
 * HOW: A sprite that shrinks in each frame and has its first size again in frame 5. The screen goes white in frames 2 and 6 and comes back after
 *      each.
 * Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
 */
void DrawFire3Flash(void)
{
    FlashTask *task;

    task = THIS_TASK(FlashTask);
    PlaceScaledBillboard(&task->place, task->size, -task->nearer);
    DRAW_SPRITE(&fire3_flash_request, fire3_packet_pointer);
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
 * @routine m_faiga 801B0A38 DrawFire3Explosion
 * WHAT IT DOES: Draws one explosion of Fire 3.
 * HOW: An animated sprite, one picture in each frame, drawn nearer to the camera by a quarter of its size. It ends after frame 7.
 * Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
 */
void DrawFire3Explosion(void)
{
    FlamesTask *task;

    task = THIS_TASK(FlamesTask);
    fire3_explosion_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, task->size, -(task->size >> 2));
    DRAW_SPRITE(&fire3_explosion_request, fire3_packet_pointer);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_faiga 801B0B04 RunFire3Explosions
 * WHAT IT DOES: Starts the explosions of Fire 3 around the target.
 * HOW: Three in each of the frames 3 to 36, at random places up to one and a half times the target's size away. Their size is half to one and a half
 *      times that of the target, and gets larger from frame to frame.
 * Entry: nothing; the running task has the place and the size of the target. Exit: nothing.
 */
void RunFire3Explosions(void)
{
    FireSourceTask *task;
    FlamesTask *explosion;
    s32 scale;
    s32 size;
    s32 range;
    s32 half;
    s32 i;

    task = THIS_TASK(FireSourceTask);
    if (!battle_paused) {
        if (task->frame > 2 && task->frame < 37) {
            half = task->size;
            size = (half << 12) / 650;
            half += half >> 1;
            range = half * 2;
            for (i = 0; i < 3; i++) {
                explosion = NEW_TASK(FlamesTask, DrawFire3Explosion);
                explosion->place = task->place;
                explosion->place.vx += rand() % range - half;
                explosion->place.vy += rand() % range - half;
                explosion->place.vz += rand() % range - half;
                scale = task->extra + 0x800 + rand() % 0x1000;
                explosion->size = scale * size >> 12;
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
 * @routine m_faiga 801B0D48 PlaceFire3
 * WHAT IT DOES: Starts the flash, the flames and the explosions of Fire 3, one frame after the spell itself.
 * HOW: A single target gives the place of its middle part and its radius and 256, at most 1900. Several give their middle, 1280 above the ground, and
 *      a fixed size.
 * Entry: nothing; the running task ends. Exit: nothing.
 */
void PlaceFire3(void)
{
    FlashTask *task;
    FireSourceTask *source;
    s32 target;
    s32 count;
    s32 i;
    s32 size;

    for (i = 0, count = 0; i < ACTORS; i++) {
        if (1 << i & fire3_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    task = THIS_TASK(FlashTask);
    task->state = -1;
    task = NEW_TASK(FlashTask, DrawFire3Flash);
    if (count == 1) {
        GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
        size = battleModels[target].bodyRadius + 256;
        if (size > LARGEST_TARGET) {
            size = LARGEST_TARGET;
        }
    } else {
        GetTargetsCentre(fire3_targets, &task->place);
        task->place.vy = -1280;
        size = 0x600;
    }
    task->size = 0x5555;
    task->shrink = task->size / 8;
    task->firstSize = task->size;
    task->nearer = size >> 1;
    source = NEW_TASK(FireSourceTask, RunFire3Flames);
    source->place = task->place;
    source->size = size;
    source = NEW_TASK(FireSourceTask, RunFire3Explosions);
    source->place = task->place;
    source->size = size;
    source->extra = 0;
    source->extraStep = 128;
}

/*
 * @routine m_faiga 801B0F28 StartFire3OnTargets
 * WHAT IT DOES: Starts the spell Fire 3.
 * HOW: Starts the task that changes the packet buffers, loads the textures, starts the task that sets everything up, and plays the sound from the
 *      targets' side.
 * Entry: a bit for each target. Exit: the targets are kept for the hit.
 */
void StartFire3OnTargets(s32 targets)
{
    fire3_packet_task = NEW_TASK(MovingEffectTask, Fire3PacketBufferTask);
    EffectTexturesLoad(fire3_textures, 0, 0, 0);
    StartEffectTask(PlaceFire3);
    fire3_targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 142);
}
