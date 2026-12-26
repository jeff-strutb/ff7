/* The limit break with the dragon: it flies from the attacker to the target and round it, orbs of light turn there, and what it takes comes back
 * to the attacker as light. */
#include "../m_mizu/effect_calls.h"

/* The dragon's body follows the places its head was at in the last frames. */
#define TRAIL_PLACES 16
#define BODY_PIECES 14
#define HEAD_MODELS 4
#define DRAGON_LIGHT 16

/* The puffs' pictures, by the number in stepC. */
#define PUFF_OF_DRAGON 2

#define HEAL_SPREAD 400

/* One of the places the dragon's head was at, and where an actor stands. */
#define TRAIL_PLACE(n) ((SVECTOR *)&dragon_limit_trail[n].vx)
#define ACTOR_PLACE(actor) ((SVECTOR *)&battleModels[actor].place.vx)

extern s16 dragon_limit_trail_head;
extern SpriteFrameRequest dragon_limit_puff_request;
extern LongAnimation *dragon_limit_puff_animations[];
extern ModelDrawRequest dragon_limit_dragon_request;
extern s32 *dragon_limit_body_models[];
extern s32 *dragon_limit_head_models[];
extern s32 *dragon_limit_moving_head_models[];
extern s16 dragon_limit_dragon_light;
extern s16 dragon_limit_body_scales[];
extern ModelDrawRequest dragon_limit_glow_request;
extern SVECTOR dragon_limit_glow_turn;
extern TintedSpriteRequest dragon_limit_orb_request;
extern SpriteAnimation *dragon_limit_orb_animations[];
extern SVECTOR dragon_limit_trail[TRAIL_PLACES];
extern void *dragon_limit_packet_pointer;

/*
 * @routine m_mod 801B0094 DrawDragonLimitPuffTask
 * WHAT IT DOES: Draws one puff of light and moves it on.
 * HOW: One of three animated sprites, three times as large as life, one picture for each frame. The puffs of the dragon rise by 100 in each frame. It
 *      ends with its last picture.
 * Entry: nothing; the running task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawDragonLimitPuffTask(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, 0x3000, 0);
    dragon_limit_puff_request.frame = puff->frame;
    dragon_limit_puff_request.animation = (SpriteAnimation *)dragon_limit_puff_animations[puff->stepC];
    DRAW_SPRITE(&dragon_limit_puff_request, dragon_limit_packet_pointer);
    if (!battle_paused) {
        if (puff->stepC == PUFF_OF_DRAGON) {
            puff->place.vy -= 100;
        }
        puff->frame++;
        if (puff->frame == dragon_limit_puff_animations[puff->stepC]->frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_mod 801B01A4 DrawDragonLimitDragonTask
 * WHAT IT DOES: Draws the dragon and moves it on.
 * HOW: The last 16 places of its head are kept in a ring. From frame 15 on, 14 pieces stand between them, each turned to the place behind it and with
 *      a size of its own; the first one is the head, four models and a fifth that changes with the frames. It flies on until the frame in stepD and
 *      then rises in circles, up to 800 wide; a little later it also starts one puff in each frame. It gets light in frames 24 to 39 and dark again
 *      from 50 frames after its arrival; with no light left it ends.
 * Entry: nothing; the running task holds place and step, the circle's width in valueD and the frame of arrival in stepD. Exit: the packet pointer
 *        moves on; the ring and the light change.
 */
void DrawDragonLimitDragonTask(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR from;
    SVECTOR to;
    SVECTOR way;
    VECTOR size;
    MovingEffectTask *dragon;
    MovingEffectTask *puff;
    s16 i;
    s16 j;
    s16 piece;

    dragon = &effect_tasks[current_effect_task];
    if (dragon->frame > 14) {
        for (i = 0; i < BODY_PIECES; i++) {
            from.vx = TRAIL_PLACE(dragon_limit_trail_head + i + 1 & TRAIL_PLACES - 1)->vx;
            from.vy = TRAIL_PLACE(dragon_limit_trail_head + i + 1 & TRAIL_PLACES - 1)->vy;
            from.vz = TRAIL_PLACE(dragon_limit_trail_head + i + 1 & TRAIL_PLACES - 1)->vz;
            to.vx = TRAIL_PLACE(dragon_limit_trail_head + i + 2 & TRAIL_PLACES - 1)->vx;
            to.vy = TRAIL_PLACE(dragon_limit_trail_head + i + 2 & TRAIL_PLACES - 1)->vy;
            to.vz = TRAIL_PLACE(dragon_limit_trail_head + i + 2 & TRAIL_PLACES - 1)->vz;
            way.vx = to.vx - from.vx;
            way.vy = to.vy - from.vy;
            way.vz = to.vz - from.vz;
            BuildDirectionMatrix(&way, &matrix);
            size.vx = size.vy = size.vz = dragon_limit_body_scales[i];
            ScaleMatrix(&matrix, &size);
            matrix.t[0] = from.vx;
            matrix.t[1] = from.vy;
            matrix.t[2] = from.vz;
            CompMatrix(&battle_camera_matrix, &matrix, &view);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            SetFarColor(0, 0, 0);
            dragon_limit_dragon_request.fade = 0x1000 - dragon_limit_dragon_light * 0x100;
            dragon_limit_dragon_request.flags = (dragon_limit_dragon_light != DRAGON_LIGHT ? DRAW_HALF_CLEAR : 0) | DRAW_OWN_SHADE;
            if (i == 0) {
                for (j = 0; j < HEAD_MODELS; j++) {
                    dragon_limit_dragon_request.model = dragon_limit_head_models[j];
                    DRAW_MODEL(&dragon_limit_dragon_request, dragon_limit_packet_pointer);
                }
                dragon_limit_dragon_request.model = dragon_limit_moving_head_models[dragon->frame % 3];
                DRAW_MODEL(&dragon_limit_dragon_request, dragon_limit_packet_pointer);
            } else {
                dragon_limit_dragon_request.model = dragon_limit_body_models[i];
                DRAW_MODEL(&dragon_limit_dragon_request, dragon_limit_packet_pointer);
            }
        }
    }
    if (!battle_paused) {
        if (dragon->frame < dragon->stepD) {
            dragon->place.vx += dragon->step.vx;
            dragon->place.vz += dragon->step.vz;
            dragon->place.vy += rsin(dragon->frame * 400) * 120 >> 12;
        } else {
            if (dragon->valueD != 800) {
                dragon->valueD += 80;
            }
            dragon->place.vy += (rsin(dragon->frame * 0x200) * 50 >> 12) - 100;
        }
        if (dragon->frame > dragon->stepD + 5) {
            piece = rand() % 14 + 1;
            puff = &effect_tasks[StartEffectTask(DrawDragonLimitPuffTask)];
            puff->place.vx = TRAIL_PLACE(dragon_limit_trail_head + piece & TRAIL_PLACES - 1)->vx;
            puff->place.vy = TRAIL_PLACE(dragon_limit_trail_head + piece & TRAIL_PLACES - 1)->vy;
            puff->place.vz = TRAIL_PLACE(dragon_limit_trail_head + piece & TRAIL_PLACES - 1)->vz;
            puff->place.vx += rand() % 1000 - 500;
            puff->place.vy += rand() % 1000 - 500;
            puff->place.vz += rand() % 1000 - 500;
            puff->stepC = PUFF_OF_DRAGON;
        }
        dragon_limit_trail[dragon_limit_trail_head].vx = dragon->place.vx + (rsin(dragon->frame * 0x100) * dragon->valueD >> 12);
        dragon_limit_trail[dragon_limit_trail_head].vz = dragon->place.vz + (rcos(dragon->frame * 0x100) * dragon->valueD >> 12);
        dragon_limit_trail[dragon_limit_trail_head].vy = dragon->place.vy;
        dragon_limit_trail_head = dragon_limit_trail_head - 1 & TRAIL_PLACES - 1;
        if (dragon->frame >= 24 && dragon->frame < 40) {
            dragon_limit_dragon_light++;
        }
        if (dragon->frame > dragon->stepD + 50) {
            dragon_limit_dragon_light--;
            if (dragon_limit_dragon_light == 0) {
                dragon->state = -1;
            }
        }
        dragon->frame++;
    }
}

/*
 * @routine m_mod 801B081C DrawDragonLimitGlowTask
 * WHAT IT DOES: Draws the glow round the target.
 * HOW: A model that grows for 16 frames and gets smaller again from frame 45 on. It ends after 60 frames.
 * Entry: nothing; the running task holds the place and the size in valueD. Exit: the packet pointer moves on.
 */
void DrawDragonLimitGlowTask(void)
{
    VECTOR size;
    MATRIX matrix;
    MATRIX unused;              /* never used; the original keeps room for it */
    MATRIX view;
    MovingEffectTask *glow;

    glow = &effect_tasks[current_effect_task];
    RotMatrix(&dragon_limit_glow_turn, &matrix);
    size.vx = size.vy = size.vz = glow->valueD * 80;
    ScaleMatrix(&matrix, &size);
    matrix.t[0] = glow->place.vx;
    matrix.t[1] = glow->place.vy;
    matrix.t[2] = glow->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&dragon_limit_glow_request, dragon_limit_packet_pointer);
    if (!battle_paused) {
        glow->stepD++;
        if (glow->frame < 16) {
            glow->valueD += 8;
        }
        if (glow->frame > 44) {
            glow->valueD -= 8;
        }
        glow->frame++;
        if (glow->frame == 60) {
            glow->state = -1;
        }
    }
}

/*
 * @routine m_mod 801B0994 DrawDragonLimitOrbTask
 * WHAT IT DOES: Draws one of the orbs round the target.
 * HOW: A sprite on the ground, on a circle that gets wider for 16 frames and narrower from frame 45 on; the orb is the lighter the wider the
 *      circle is. Four pictures follow each other. It ends after 60 frames.
 * Entry: nothing; the running task holds the middle, the angle in valueC, which sprite in stepC, the circle in valueD and the picture in stepD.
 * Exit: the packet pointer moves on.
 */
void DrawDragonLimitOrbTask(void)
{
    SVECTOR place;
    MovingEffectTask *orb;

    orb = &effect_tasks[current_effect_task];
    place.vx = orb->place.vx + (rsin(orb->valueC) * orb->valueD * 8 >> 12);
    place.vz = orb->place.vz + (rcos(orb->valueC) * orb->valueD * 8 >> 12);
    place.vy = 0;
    PlaceScaledBillboard(&place, 0x3000, 0);
    dragon_limit_orb_request.frame = orb->stepD % 4;
    dragon_limit_orb_request.animation = dragon_limit_orb_animations[orb->stepC];
    dragon_limit_orb_request.colour.r = dragon_limit_orb_request.colour.g = dragon_limit_orb_request.colour.b = orb->valueD;
    DRAW_SPRITE(&dragon_limit_orb_request, dragon_limit_packet_pointer);
    if (!battle_paused) {
        orb->stepD++;
        if (orb->frame < 16) {
            orb->valueD += 8;
        }
        if (orb->frame > 44) {
            orb->valueD -= 8;
        }
        orb->frame++;
        if (orb->frame == 60) {
            orb->state = -1;
        }
    }
}

/*
 * @routine m_mod 801B0B4C StartDragonLimitHealTask
 * WHAT IT DOES: Starts the light that comes down round the attacker.
 * HOW: Two puffs in each of 30 frames, at random places on a circle, 30 lower with each frame.
 * Entry: nothing; the running task holds the place and, in stepC, which puffs. Exit: nothing.
 */
void StartDragonLimitHealTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s16 angle;
    s16 i;
    s32 spread;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            puff = &effect_tasks[StartEffectTask(DrawDragonLimitPuffTask)];
            puff->place.vx = task->place.vx + (rsin(angle) * HEAL_SPREAD >> 12);
            spread = rand();
            puff->place.vy = task->place.vy + task->frame * 30;
            puff->place.vy = spread % 600 + puff->place.vy - 800;
            puff->place.vz = task->place.vz + (rcos(angle) * HEAL_SPREAD >> 12);
            puff->stepC = task->stepC;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_mod 801B0CE8 DirectDragonLimitTask
 * WHAT IT DOES: Runs the limit break at one target.
 * HOW: Frame 10 starts the dragon 4800 behind the attacker's place, 1200 high, with a step of 200 towards the target. Frame 34 plays its sound. When
 *      it arrives, the glow and 32 orbs start and the stage gets dark. 20 frames later the target is hit; 40 and 60 frames later the
 *      two lights come down round the attacker, each with a sound. At 90 frames the task ends and the stage gets light again.
 * Entry: nothing; the running task holds the attacker's place, the target's place (step) and both numbers. Exit: nothing.
 */
void DirectDragonLimitTask(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 10) {
            angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece = &effect_tasks[StartEffectTask(DrawDragonLimitDragonTask)];
            piece->place.vx = task->place.vx - (rsin(angle) * 4800 >> 12);
            piece->place.vz = task->place.vz - (rcos(angle) * 4800 >> 12);
            piece->place.vy = -1200;
            for (i = 0; i < TRAIL_PLACES; i++) {
                TRAIL_PLACE(i)->vx = piece->place.vx;
                TRAIL_PLACE(i)->vy = piece->place.vy;
                TRAIL_PLACE(i)->vz = piece->place.vz;
            }
            way.vx = task->step.vx - piece->place.vx;
            way.vz = task->step.vz - piece->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            piece->stepD = distance / 200;
            piece->valueD = 0;
            piece->step.vx = rsin(angle) * 200 >> 12;
            piece->step.vz = rcos(angle) * 200 >> 12;
            piece->step.vy = 1000 / distance;
            task->stepD = piece->stepD + 10;
        }
        if (task->frame == 34) {
            SOUND_COMMAND(40, GetSoundPan(&task->place), 105);
        }
        if (task->frame == task->stepD) {
            piece = &effect_tasks[StartEffectTask(DrawDragonLimitGlowTask)];
            piece->place.vx = task->step.vx;
            piece->place.vy = task->step.vy;
            piece->place.vz = task->step.vz;
            piece->valueD = 0;
            for (i = 0; i < 32; i++) {
                piece = &effect_tasks[StartEffectTask(DrawDragonLimitOrbTask)];
                piece->place.vx = task->step.vx;
                piece->place.vy = task->step.vy;
                piece->place.vz = task->step.vz;
                piece->stepC = rand() % 2;
                piece->stepD = rand() % 4;
                piece->valueD = 0;
                piece->valueC = i * 0x80;
            }
            stage_colour_red = stage_colour_green = stage_colour_blue = 16;
            FadeStageBrightness(STAGE_DARK, 10);
            SOUND_COMMAND(41, GetSoundPan(&task->step), 577);
        }
        if (task->frame == task->stepD + 20) {
            ShowTargetHit(task->target);
        }
        if (task->frame == task->stepD + 40) {
            piece = &effect_tasks[StartEffectTask(StartDragonLimitHealTask)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].centerPart, &piece->place);
            piece->stepC = 0;
            SOUND_COMMAND(40, GetSoundPan(&task->place), 31);
        }
        if (task->frame == task->stepD + 60) {
            piece = &effect_tasks[StartEffectTask(StartDragonLimitHealTask)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].centerPart, &piece->place);
            piece->stepC = 1;
            SOUND_COMMAND(40, GetSoundPan(&task->place), 8);
        }
        task->frame++;
        if (task->frame == task->stepD + 90) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_mod 801B126C StartDragonLimitOnTarget
 * WHAT IT DOES: Starts the limit break at one target.
 * HOW: The task gets both actors' places and numbers. The frame of arrival stands at 300 until the dragon is started.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartDragonLimitOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(DirectDragonLimitTask)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    task->step.vx = ACTOR_PLACE(target)->vx;
    task->step.vy = ACTOR_PLACE(target)->vy;
    task->step.vz = ACTOR_PLACE(target)->vz;
    task->otherActor = attacker;
    task->target = target;
    task->stepD = 300;
}
