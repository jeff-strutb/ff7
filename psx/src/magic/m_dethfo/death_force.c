/* The enemy skill Death Force: the stage gets dark behind a waving picture, and a turning light throws sparks around the target. */
#include "../m_hado/attack_effects.h"

/* The colour the stage fades to, as one record. */
#define STAGE_COLOUR (*(CVECTOR *)&stage_colour_red)

#define PICTURE_LINES 166
#define PICTURE_LEFT 77
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* The task of the light that turns about all three axes. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turnX, turnStepX;       /* 0C */
    s16 turnY, turnStepY;       /* 10 */
    s16 turnZ, turnStepZ;       /* 14 */
    s16 size;                   /* 18 */
    s16 radius;                 /* 1A: how far the sparks go out from it */
    s16 unk1C[2];               /* 1C */
} TurningLightTask;

extern s16 stage_fade_level;
extern u8 death_force_textures[];
extern s32 death_force_light_model[];
extern SpriteRectRequest death_force_spark_request;
extern void *death_force_packet_pointer;
extern MovingEffectTask *death_force_packet_task;
extern s32 death_force_target;

extern void SetDrawMode(DR_MODE *packet, s32 onScreen, s32 dither, s32 texturePage, RECT *window);
extern void DeathForcePacketBufferTask(void);
extern s32 DeathForceSine(s32 angle);

/*
 * @routine m_dethfo 801B0074 DrawDeathForceSpark
 * WHAT IT DOES: Draws one spark.
 * HOW: One of eight pictures of 32 texels that lie side by side, one for each frame; it is a little nearer than its place, by a sixteenth of its
 *      size.
 * Entry: nothing; the running task holds the place and, in valueD, the size. Exit: the packet pointer moves on.
 */
void DrawDeathForceSpark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    death_force_spark_request.u = spark->frame * 32;
    PlaceScaledBillboard(&spark->place, spark->valueD, -(spark->valueD >> 4));
    death_force_packet_pointer = DrawEffectSprite(&death_force_spark_request, battle_frame->depths, 12, death_force_packet_pointer);
    if (spark->frame > 6) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->frame++;
    }
}

/*
 * @routine m_dethfo 801B0144 DrawDeathForceLight
 * WHAT IT DOES: Draws the turning light and lets sparks go out from it.
 * HOW: The model comes out of the dark in 8 frames and goes back into it from frame 16 on. For 20 frames four sparks a frame start at random
 *      places as far as the radius away, with a random size from half to one and a half that grows with the radius. Ends after 24 frames.
 * Entry: nothing; the running task holds place, turn, size and radius. Exit: the packet pointer moves on.
 */
void DrawDeathForceLight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    TurningLightTask *light;
    MovingEffectTask *spark;
    ModelDrawRequest *request;
    s32 spread;
    s32 radius;
    s32 size;
    s32 i;

    light = (TurningLightTask *)&effect_tasks[current_effect_task];
    turn.vx = light->turnX;
    turn.vy = light->turnY;
    turn.vz = light->turnZ;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = light->place.vx;
    matrix.t[1] = light->place.vy;
    matrix.t[2] = light->place.vz;
    scale.vx = scale.vy = scale.vz = light->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = death_force_light_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (light->frame < 8) {
        request->fade = 0x1000 - light->frame * 512;
    } else if (light->frame >= 16) {
        request->fade = (light->frame - 16) * 512;
    }
    SetFarColor(0, 0, 0);
    death_force_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, death_force_packet_pointer);
    if (light->frame >= 24) {
        light->state = -1;
    }
    if (!battle_paused) {
        if (light->frame < 20) {
            size = (light->radius << 12) / 350;
            radius = light->radius;
            spread = radius * 2;
            for (i = 0; i < 4; i++) {
                spark = &effect_tasks[StartEffectTask(DrawDeathForceSpark)];
                spark->place = light->place;
                spark->place.vx += rand() % spread - radius;
                spark->place.vy += rand() % spread - radius;
                spark->place.vz += rand() % spread - radius;
                spark->valueD = rand() % 4096 + 0x800;
                spark->valueD = spark->valueD * size >> 12;
            }
        }
        light->turnX += light->turnStepX;
        light->turnY += light->turnStepY;
        light->turnZ += light->turnStepZ;
        light->frame++;
    }
}

/*
 * @routine m_dethfo 801B0570 DrawDeathForcePicture
 * WHAT IT DOES: Draws the picture behind the effect, with its lines moved sideways by a wave.
 * HOW: Each of the 166 lines is a sprite of its own that is two lines high and half clear. A command in front of them sets their texture page.
 * Entry: height of the wave, 0 for none; angle from one line to the next; angle of the first line; brightness. Exit: the packet pointer moves on.
 */
void DrawDeathForcePicture(s32 height, s32 angleStep, s32 angle, s32 brightness)
{
    SPRT *line;
    s32 i;
    s32 shift;
    s32 colour;
    s32 texture;
    s32 size;
    s16 left;
    s16 y;
    BattleFrame *last;

    line = death_force_packet_pointer;
    colour = (brightness << 16) + (brightness << 8) + brightness;
    left = PICTURE_LEFT;
    y = 0;
    texture = 0x3FF00000;
    size = 2 << 16 | 166;
    for (i = 0; i < PICTURE_LINES; i++) {
        BattleFrame *frame;

        if (height != 0) {
            shift = DeathForceSine(angle);
            angle += angleStep;
            shift = height * shift >> 12;
        } else {
            shift = 0;
        }
        setColour0(line, colour);
        line->x0 = left + shift;
        line->y0 = y;
        y++;
        *(u32 *)&line->u0 = texture;
        *(u32 *)&line->w = size;
        texture += 1 << 8;
        setlen(line, 4);
        setcode(line, 0x66);
        frame = battle_frame;
        addPrim(&frame->depths[4], line);
        line++;
    }
    SetDrawMode((DR_MODE *)line, 0, 1, 0xAC, NULL);
    last = battle_frame;
    addPrim(&last->depths[4], line);
    death_force_packet_pointer = (DR_MODE *)line + 1;
}

/*
 * @routine m_dethfo 801B073C RunDeathForce
 * WHAT IT DOES: Runs Death Force at the target.
 * HOW: The picture waves strongly at first, stands still from frame 21 to 49 and waves away at the end; it gets bright in 16 frames and dark again
 *      from frame 58 on. Frame 21 starts the turning light. The stage gets black in 12 frames and comes back from frame 62 on. The target is hit
 *      in frame 55 and the task ends at 70.
 * Entry: nothing; the running task holds the target's middle and, in valueD, how far the effect reaches. Exit: the packet pointer moves on.
 */
void RunDeathForce(void)
{
    MovingEffectTask *task;
    TurningLightTask *light;
    s32 brightness;
    s32 angle;
    s32 wave;
    s16 level;

    task = &effect_tasks[current_effect_task];
    angle = task->frame * 128;
    if (task->frame <= 20) {
        wave = rcos(task->frame * 51);
        wave = wave * 128 >> 12;
    } else if (task->frame >= 50) {
        wave = rsin((task->frame - 50) * 51);
        wave = wave * 256 >> 12;
    } else {
        wave = 0;
    }
    if (task->frame < 16) {
        brightness = task->frame * 8;
    } else if (task->frame >= 58) {
        brightness = 128 - (task->frame - 58) * 10;
    } else {
        brightness = 128;
    }
    if (task->frame == 21) {
        light = (TurningLightTask *)&effect_tasks[StartEffectTask(DrawDeathForceLight)];
        light->place = task->place;
        light->turnX = 0;
        light->turnStepX = 132;
        light->turnY = 0;
        light->turnStepY = 48;
        light->turnZ = 0;
        light->turnStepZ = -82;
        light->size = (task->valueD << 12) / 800;
        light->radius = task->valueD;
    }
    DrawDeathForcePicture(wave, 32, angle, brightness);
    if (task->frame < 12) {
        STAGE_COLOUR.r = STAGE_COLOUR.g = STAGE_COLOUR.b = 0;
        level = task->frame * 256;
    } else if (task->frame >= 62) {
        level = 0xC00 - (task->frame - 62) * 384;
    } else {
        level = 0xC00;
    }
    if (task->frame >= 70) {
        level = 0;
        task->state = -1;
    }
    stage_fade_level = level;
    if (!battle_paused) {
        if (task->frame == 55) {
            ShowTargetHit(death_force_target);
        }
        task->frame++;
    }
}

/*
 * @routine m_dethfo 801B09A0 SetUpDeathForce
 * WHAT IT DOES: Starts the effect at the target.
 * HOW: A task of one frame. The effect reaches 384 further than the target's body, but not over 1900.
 * Entry: nothing; the target is kept in a global. Exit: nothing.
 */
void SetUpDeathForce(void)
{
    MovingEffectTask *task;
    s32 radius;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    task = &effect_tasks[StartEffectTask(RunDeathForce)];
    GetActorBonePosition(death_force_target, battleModels[death_force_target].centerPart, &task->place);
    radius = battleModels[death_force_target].bodyRadius + 384;
    if (radius > 1900) {
        radius = 1900;
    }
    task->valueD = radius;
}

/*
 * @routine m_dethfo 801B0A90 BeginDeathForce
 * WHAT IT DOES: Starts the enemy skill Death Force.
 * HOW: Starts the task of the packet buffer, loads the textures, takes the first of the targets and plays the sound.
 * Entry: the targets as bits. Exit: the target and the packet buffer's task in globals.
 */
void BeginDeathForce(s32 targets)
{
    s32 count;
    s32 i;

    death_force_packet_task = &effect_tasks[StartEffectTask(DeathForcePacketBufferTask)];
    EffectTexturesLoad(death_force_textures, 0, 0, 0);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                death_force_target = i;
            }
        }
    }
    StartEffectTask(SetUpDeathForce);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 361);
}
