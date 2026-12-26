/* The laser of the Emerald Weapon: a light gathers at the attacker, a beam shoots to the target, and explosions and bubbles follow there. The
 * attack has two colours. */
#include "../m_hado/attack_effects.h"

#define BEAM_MODEL_LENGTH 0x5F5         /* how long the beam's model is */
#define SPREAD 400                      /* how far an explosion lies from the target's middle, at most */
#define FADE_STEP 682

/* A light, a beam or an explosion. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 size;                   /* 0C: of a beam, how thick it is */
    s16 shrink;                 /* 0E: how much smaller a light gets in a frame */
    s16 unk10[2];               /* 10 */
    s16 wait;                   /* 14: frames until an explosion begins */
    s16 unk16[5];               /* 16 */
} LaserTask;

#define LASER_TASK(number) ((LaserTask *)&effect_tasks[number])

extern u8 emerald_laser_textures[];
extern s32 emerald_beam_model[];
extern s32 emerald_beam_model_second_colour[];
extern s32 emerald_light_model[];
extern s32 emerald_light_model_second_colour[];
extern VECTOR emerald_beam_flat_side;
extern VECTOR emerald_beam_axis;
extern TintedSpriteRequest emerald_bubble_request;
extern TintedSpriteRequest emerald_laser_explosion_request;
extern void *emerald_packet_pointer;
extern MovingEffectTask *emerald_packet_task;
extern s32 emerald_targets;
extern s32 emerald_target;
extern s32 emerald_attacker;
extern SVECTOR emerald_target_place;              /* the last number is a radius */
extern SVECTOR emerald_attacker_place;              /* so it is here */
extern VECTOR emerald_direction;
extern s32 emerald_second_colour;

extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *cross);

extern void EmeraldLaserPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

void StartEmeraldLaserTasks(s32 targets, s32 attacker);

/*
 * @routine m_beam 801B007C StartEmeraldLaserSecondColour
 * WHAT IT DOES: Starts the laser in its second colour.
 * HOW: The mark for the second colour stays set for the whole attack. The colour is kept until the next start.
 * Entry: the targets as bits, the attacker. Exit: the mark in the effect's global.
 */
void StartEmeraldLaserSecondColour(s32 targets, s32 attacker)
{
    emerald_second_colour = 1;
    StartEmeraldLaserTasks(targets, attacker);
}

/*
 * @routine m_beam 801B04C0 DrawEmeraldLaserBubble
 * WHAT IT DOES: Draws one bubble that flies away from the target and moves it on.
 * HOW: It flies slower to the sides and faster upwards in every frame, by an eighth. It gets darker from frame 10 on and ends after frame 16. While
 *      the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place, the step and, in valueC, the size. Exit: the packet pointer moves on.
 */
void DrawEmeraldLaserBubble(void)
{
    MovingEffectTask *bubble;
    u8 light;

    bubble = &effect_tasks[current_effect_task];
    if (bubble->frame >= 10) {
        light = 128 - (bubble->frame - 10) * 21;
    } else {
        light = 128;
    }
    emerald_bubble_request.colour.r = emerald_bubble_request.colour.g = emerald_bubble_request.colour.b = light;
    PlaceScaledBillboard(&bubble->place, bubble->valueC, -(bubble->valueC >> 3));
    emerald_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emerald_bubble_request, battle_frame->depths, 12, emerald_packet_pointer);
    if (bubble->frame >= 16) {
        bubble->state = -1;
    }
    if (!battle_paused) {
        bubble->place.vx += bubble->step.vx;
        bubble->place.vy += bubble->step.vy;
        bubble->place.vz += bubble->step.vz;
        bubble->step.vx -= bubble->step.vx >> 3;
        bubble->step.vy += bubble->step.vy >> 3;
        bubble->step.vz -= bubble->step.vz >> 3;
        bubble->frame++;
    }
}

/*
 * @routine m_beam 801B0634 DrawEmeraldLaserExplosion
 * WHAT IT DOES: Draws one explosion at the target.
 * HOW: It waits its own number of frames first. Then the sprite shows a new picture in every frame, in the colour of the attack, and ends after
 *      frame 15. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the explosion. Exit: the packet pointer moves on.
 */
void DrawEmeraldLaserExplosion(void)
{
    LaserTask *explosion;

    explosion = LASER_TASK(current_effect_task);
    if (explosion->wait > 0) {
        if (!battle_paused) {
            explosion->wait--;
        }
    } else {
        if (emerald_second_colour) {
            emerald_laser_explosion_request.colour.r = 128;
            emerald_laser_explosion_request.colour.g = 112;
            emerald_laser_explosion_request.colour.b = 32;
        } else {
            emerald_laser_explosion_request.colour.r = 128;
            emerald_laser_explosion_request.colour.g = 128;
            emerald_laser_explosion_request.colour.b = 128;
        }
        emerald_laser_explosion_request.frame = explosion->frame;
        PlaceScaledBillboard(&explosion->place, explosion->size, -(explosion->size >> 3));
        emerald_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&emerald_laser_explosion_request, battle_frame->depths, 12, emerald_packet_pointer);
        if (explosion->frame >= 15) {
            explosion->state = -1;
        }
        if (!battle_paused) {
            explosion->frame++;
        }
    }
}

/*
 * @routine m_beam 801B0774 DrawEmeraldLaserBeam
 * WHAT IT DOES: Draws the beam from the attacker to the target.
 * HOW: The model is turned from its own axis to the beam's way over the ground, and from there up or down to the target. Then it is turned about its
 *      length so that it shows its flat side to the camera: the way from the beam's nearest point to the camera gives that angle, and the cross
 *      product its sign. It is as long as the distance and grows to that in the first 3 frames. It goes to black from frame 4 on and ends after
 *      frame 10. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the beam. Exit: the packet pointer moves on.
 */
void DrawEmeraldLaserBeam(void)
{
    SVECTOR turn;
    SVECTOR nearest;
    MATRIX matrix;
    MATRIX levelTurn;
    VECTOR scale;
    VECTOR level;
    VECTOR way;
    VECTOR toCamera;
    VECTOR axis;
    LaserTask *beam;
    ModelDrawRequest *request;
    s32 distance;
    s32 amount;                 /* an angle, then how far along the beam a point is, then the length of the beam */

    beam = LASER_TASK(current_effect_task);
    level.vx = emerald_target_place.vx - emerald_attacker_place.vx;
    level.vy = 0;
    level.vz = emerald_target_place.vz - emerald_attacker_place.vz;
    VectorNormal(&level, &level);
    amount = AngleBetweenVectors(&emerald_beam_axis, &level, &way);
    BuildAxisAngleMatrix(amount, &levelTurn, &way);
    way.vx = emerald_target_place.vx - emerald_attacker_place.vx;
    way.vy = emerald_target_place.vy - emerald_attacker_place.vy;
    way.vz = emerald_target_place.vz - emerald_attacker_place.vz;
    distance = VectorNormal(&way, &way);
    amount = AngleBetweenVectors(&level, &way, &toCamera);
    BuildAxisAngleMatrix(amount, &matrix, &toCamera);
    MulMatrix2(&matrix, &levelTurn);
    axis.vx = emerald_target_place.vx - emerald_attacker_place.vx;
    axis.vy = emerald_target_place.vy - emerald_attacker_place.vy;
    axis.vz = emerald_target_place.vz - emerald_attacker_place.vz;
    toCamera.vx = camera_eye.vx - emerald_attacker_place.vx;
    toCamera.vy = camera_eye.vy - emerald_attacker_place.vy;
    toCamera.vz = camera_eye.vz - emerald_attacker_place.vz;
    amount = axis.vx * toCamera.vx + axis.vy * toCamera.vy + axis.vz * toCamera.vz >> 12;
    nearest = emerald_attacker_place;
    nearest.vx += amount * way.vx >> 12;
    nearest.vy += amount * way.vy >> 12;
    nearest.vz += amount * way.vz >> 12;
    toCamera.vx = camera_eye.vx - nearest.vx;
    toCamera.vy = camera_eye.vy - nearest.vy;
    toCamera.vz = camera_eye.vz - nearest.vz;
    VectorNormal(&toCamera, &toCamera);
    amount = AngleBetweenVectors(&emerald_beam_flat_side, &toCamera, &axis);
    OuterProduct12(&way, &toCamera, &axis);
    if (axis.vy > 0) {
        amount = -amount;
    }
    turn.vx = amount;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = emerald_attacker_place.vx;
    matrix.t[1] = emerald_attacker_place.vy;
    matrix.t[2] = emerald_attacker_place.vz;
    MulMatrix2(&levelTurn, &matrix);
    amount = (SquareRoot0(distance) << 12) / BEAM_MODEL_LENGTH;
    if (beam->frame < 3) {
        amount = amount / 3 * beam->frame;
    }
    scale.vx = amount;
    scale.vy = scale.vz = beam->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = emerald_second_colour ? emerald_beam_model_second_colour : emerald_beam_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (beam->frame >= 4) {
        request->fade = (beam->frame - 4) * FADE_STEP;
    }
    SetFarColor(0, 0, 0);
    emerald_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, emerald_packet_pointer);
    if (beam->frame >= 10) {
        beam->state = -1;
    }
    if (!battle_paused) {
        beam->frame++;
    }
}

/*
 * @routine m_beam 801B0C40 DrawEmeraldLaserLight
 * WHAT IT DOES: Draws the light that gathers at the attacker.
 * HOW: It faces the camera. In the first 6 frames it shrinks and comes out of black; from frame 10 on it goes back, and it ends after frame 16. While
 *      the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the light. Exit: the packet pointer moves on.
 */
void DrawEmeraldLaserLight(void)
{
    s32 spare[18];              /* never used; the original keeps room for it */
    LaserTask *light;
    ModelDrawRequest *request;

    light = LASER_TASK(current_effect_task);
    PlaceScaledBillboard(&emerald_attacker_place, light->size, -(light->size >> 3));
    request = (ModelDrawRequest *)0x1F800000;
    request->model = emerald_second_colour ? emerald_light_model_second_colour : emerald_light_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (light->frame < 6) {
        request->fade = 0x1000 - light->frame * FADE_STEP;
    } else if (light->frame >= 10) {
        request->fade = (light->frame - 10) * FADE_STEP;
    }
    SetFarColor(0, 0, 0);
    emerald_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, emerald_packet_pointer);
    if (light->frame >= 16) {
        light->state = -1;
    }
    if (!battle_paused) {
        if (light->frame < 6) {
            light->size -= light->shrink;
            light->shrink -= light->shrink / 9;
        }
        light->frame++;
    }
}

/*
 * @routine m_beam 801B0E1C RunEmeraldLaser
 * WHAT IT DOES: Runs the laser frame by frame.
 * HOW: The place of the attacker is taken again in every frame, also while the battle is paused. Frame 1 starts the light, frame 6 the beam, frame 16
 *      three explosions around the target, and frames 18 to 21 ten bubbles each that fly off in a circle. The sounds come in the frames 7 and 16.
 *      Frame 26 tells the battle of the hit, frame 40 ends the task.
 * Entry: nothing. Exit: the attacker's place and the direction of the beam in the effect's globals.
 */
void RunEmeraldLaser(void)
{
    LaserTask *task;
    LaserTask *made;
    MovingEffectTask *bubble;
    s32 i;
    s32 size;
    s32 amount;                 /* the size against the others', and before that the angle where a bubble begins */
    s32 distance;
    s32 pan;

    GetActorBonePosition(emerald_attacker, battleModels[emerald_attacker].centerPart, &emerald_attacker_place);
    emerald_attacker_place.pad = battleModels[emerald_attacker].bodyRadius + 256;
    emerald_direction.vx = emerald_target_place.vx - emerald_attacker_place.vx;
    emerald_direction.vy = emerald_target_place.vy - emerald_attacker_place.vy;
    emerald_direction.vz = emerald_target_place.vz - emerald_attacker_place.vz;
    VectorNormal(&emerald_direction, &emerald_direction);
    if (!battle_paused) {
        task = LASER_TASK(current_effect_task);
        if (task->frame == 1) {
            made = LASER_TASK(StartEffectTask(DrawEmeraldLaserLight));
            made->size = 0x6000;
            made->shrink = made->size / 5;
        }
        if (task->frame == 6) {
            made = LASER_TASK(StartEffectTask(DrawEmeraldLaserBeam));
            made->size = 0x666;
        }
        if (task->frame == 16) {
            size = 0x2440;
            for (i = 0; i < 3; i++) {
                made = LASER_TASK(StartEffectTask(DrawEmeraldLaserExplosion));
                made->place = emerald_target_place;
                made->place.vx += SPREAD - rand() % (SPREAD * 2);
                made->place.vy += SPREAD - rand() % (SPREAD * 2);
                made->place.vz += SPREAD - rand() % (SPREAD * 2);
                amount = rand() % 0xA00 + 0xC00;
                made->size = size * amount >> 12;
                made->wait = rand() % 6;
            }
        }
        if (task->frame >= 18 && task->frame < 22) {
            size = 0x666;
            for (i = 0; i < 10; i++) {
                bubble = &effect_tasks[StartEffectTask(DrawEmeraldLaserBubble)];
                amount = rand() % 0x1000;
                distance = (emerald_target_place.pad >> 1) + rand() % 100;
                bubble->place.vx = emerald_target_place.vx + (rcos(amount) * distance >> 12);
                bubble->place.vy = emerald_target_place.vy + (rand() % 180 + 30);
                bubble->place.vz = emerald_target_place.vz + (rsin(amount) * distance >> 12);
                distance = rand() % 180 + 50;
                bubble->step.vx = rcos(amount) * distance >> 12;
                bubble->step.vy = -(rand() % 60 + 20);
                bubble->step.vz = rsin(amount) * distance >> 12;
                amount = rand() % 0xA00 + 0x800;
                bubble->valueC = size * amount >> 12;
            }
        }
        if (task->frame == 7) {
            PlayEffectSound(32, GetSoundPan(&emerald_attacker_place), 577);
        }
        if (task->frame == 16) {
            pan = GetSoundPan(&emerald_target_place);
            PlayEffectSound(33, pan, 466, 466);
        }
        if (task->frame == 26) {
            ShowTargetHit(emerald_target);
        }
        if (task->frame >= 40) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_beam 801B147C PrepareEmeraldLaser
 * WHAT IT DOES: Prepares the laser.
 * HOW: A task that lives for one frame. It starts the timetable and takes the middle of the target, with the size of its body behind it.
 * Entry: nothing. Exit: the target's place in the effect's globals.
 */
void PrepareEmeraldLaser(void)
{
    s32 spare[2];               /* never used; the original keeps room for it */

    effect_tasks[current_effect_task].state = -1;
    effect_tasks[StartEffectTask(RunEmeraldLaser)].valueC = 0;
    GetActorBonePosition(emerald_target, battleModels[emerald_target].centerPart, &emerald_target_place);
    emerald_target_place.pad = battleModels[emerald_target].bodyRadius + 256;
}

/*
 * @routine m_beam 801B1564 StartEmeraldLaserTasks
 * WHAT IT DOES: Starts the laser in either colour.
 * HOW: Starts the task for the drawing memory, loads the textures and starts the task that prepares the laser. The beam goes to the first of the
 *      targets.
 * Entry: the targets as bits, the attacker. Exit: the targets, the first target and the attacker in the effect's globals.
 */
void StartEmeraldLaserTasks(s32 targets, s32 attacker)
{
    s32 i;
    s32 found;

    emerald_packet_task = &effect_tasks[StartEffectTask(EmeraldLaserPacketBufferTask)];
    EffectTexturesLoad(emerald_laser_textures, 0, 0, 0);
    StartEffectTask(PrepareEmeraldLaser);
    emerald_targets = targets;
    i = 0;
    for (found = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            found++;
            if (found == 1) {
                emerald_target = i;
            }
        }
    }
    emerald_attacker = attacker;
}
