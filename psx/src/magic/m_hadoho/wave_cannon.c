/* The wave cannon, an attack of an enemy: a ball of energy with a beam behind it tears along the ground through all targets. */
#include "../m_hado/attack_effects.h"

#define EXPLOSION_SPEED 80

extern s32 cannon_ball_model_1[];
extern s32 cannon_ball_model_2[];
extern s32 cannon_ball_model_3[];
extern LongAnimation cannon_explosion_animation;
extern s16 cannon_screen_glow;
extern SVECTOR cannon_trail_ring_turn;
extern ModelDrawRequest cannon_trail_ring_request;
extern SpriteFrameRequest cannon_explosion_request;
extern SpriteFrameRequest cannon_charge_light_request;
extern s16 cannon_ball_brightness;
extern VECTOR cannon_ball_scale;
extern ModelDrawRequest cannon_ball_request;
extern TintedSpriteRequest cannon_ball_light_request;
extern SVECTOR cannon_ball_turn;
extern s16 cannon_fragment_angle;
extern MATRIX cannon_aim_matrix;
extern s16 cannon_targets;
extern void *cannon_packet_pointer;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void DrawWaveCannonFragment(void);
extern void DrawWaveCannonRock(void);
extern void DrawWaveCannonFlash(void);
extern void DrawWaveCannonBeam(void);

/*
 * @routine m_hadoho 801B04C8 RunWaveCannonScreenGlow
 * WHAT IT DOES: Lets the whole screen glow orange while the wave cannon fires.
 * HOW: Adds red and half as much green to the screen. The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from
 *      frame 35 on and ends at 50.
 * Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
 */
void RunWaveCannonScreenGlow(void)
{
    MovingEffectTask *task;
    s16 glow;

    glow = cannon_screen_glow;
    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(glow, glow >> 1, 0);
    if (!battle_paused) {
        if (task->frame < 16) {
            cannon_screen_glow += 15;
        }
        if (task->frame > 34) {
            cannon_screen_glow -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hadoho 801B0B44 DrawWaveCannonTrailRing
 * WHAT IT DOES: Draws a ring that the ball of the wave cannon leaves behind.
 * HOW: Shows from frame 3 on, turned the way the cannon points. Shrinks by 400 a frame and fades. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveCannonTrailRing(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame > 2) {
        RotMatrixYXZ(&cannon_trail_ring_turn, &world);
        MulMatrix0(&cannon_aim_matrix, &world, &world);
        scale.vx = scale.vy = scale.vz = 0x4000 - task->frame * 400;
        ScaleMatrix(&world, &scale);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        CompMatrix(&battle_camera_matrix, &world, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        SetFarColor(0, 0, 0);
        cannon_trail_ring_request.fade = task->frame * 200;
        cannon_packet_pointer = DrawEffectModel(&cannon_trail_ring_request, battle_frame->depths, 12, cannon_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hadoho 801B0CC8 DrawWaveCannonExplosion
 * WHAT IT DOES: Moves and draws an explosion of the wave cannon at a target.
 * HOW: Runs as a draw task and ends after the last picture of the sprite.
 * Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawWaveCannonExplosion(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x4000, 0);
    cannon_explosion_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&cannon_explosion_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= cannon_explosion_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hadoho 801B0DB4 DrawWaveCannonChargeLight
 * WHAT IT DOES: Draws the light where the power gathers.
 * HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures. Ends at 40.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveCannonChargeLight(void)
{
    MovingEffectTask *task;
    s16 swell;

    task = &effect_tasks[current_effect_task];
    swell = rsin(task->frame * 51) * 128 >> 12;
    PlaceScaledBillboard(&task->place, swell * 128 + 0x1000, 0);
    cannon_charge_light_request.frame = task->frame % 2;
    cannon_packet_pointer = DrawEffectSpriteFrame(&cannon_charge_light_request, battle_frame->depths, 12, cannon_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hadoho 801B10A8 DrawWaveCannonBall
 * WHAT IT DOES: Moves and draws the ball of the wave cannon and tears up the ground on its way.
 * HOW: Three models and a light that flickers. It leaves a ring behind every other frame. As long as it is over the ground it throws up a
 *      fragment each frame and a rock every third. Fades from frame 13 on and ends at 20.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawWaveCannonBall(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&cannon_ball_turn, &world);
    MulMatrix0(&cannon_aim_matrix, &world, &world);
    ScaleMatrix(&world, &cannon_ball_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    cannon_ball_request.fade = cannon_ball_brightness << 4;
    cannon_ball_request.model = cannon_ball_model_1;
    cannon_packet_pointer = DrawEffectModel(&cannon_ball_request, battle_frame->depths, 12, cannon_packet_pointer);
    cannon_ball_request.model = cannon_ball_model_2;
    cannon_packet_pointer = DrawEffectModel(&cannon_ball_request, battle_frame->depths, 12, cannon_packet_pointer);
    cannon_ball_request.model = cannon_ball_model_3;
    cannon_packet_pointer = DrawEffectModel(&cannon_ball_request, battle_frame->depths, 12, cannon_packet_pointer);
    PlaceScaledBillboard(&task->place, 0x4000, 0);
    cannon_ball_light_request.colour.r = cannon_ball_light_request.colour.g = cannon_ball_light_request.colour.b = cannon_ball_brightness * 20;
    cannon_ball_light_request.frame = task->frame % 2;
    cannon_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&cannon_ball_light_request, battle_frame->depths, 12, cannon_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (!(task->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonTrailRing)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->place.vy < 0) {
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonFragment)];
            piece->place.vx = task->place.vx;
            piece->place.vz = task->place.vz;
            piece->place.vy = 0;
            cannon_fragment_angle = rand() % 0x1000;
            piece->step.vx = rcos(cannon_fragment_angle) * 120 >> 12;
            piece->step.vz = rsin(cannon_fragment_angle) * 120 >> 12;
            piece->step.vy = -rand() % 300 - 50;
            piece->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                piece = &effect_tasks[StartEffectTask(DrawWaveCannonRock)];
                piece->place.vx = task->place.vx + rand() % 4000 - 2000;
                piece->place.vz = task->place.vz + rand() % 4000 - 2000;
                piece->place.vy = 0;
                piece->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            cannon_ball_brightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hadoho 801B1598 RunWaveCannon
 * WHAT IT DOES: Runs the wave cannon frame by frame.
 * HOW: Frame 0 gathers power at the attacker with a flash and a light. Frame 20 fires: beam, ball and a glow over the screen; from then on
 *      the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction at every target. Frame 40
 *      tells the battle of the hits. The stage gets light from frame 54 on; the task ends at 75.
 * Entry: nothing; the running task holds place and step of the ball. Exit: nothing.
 */
void RunWaveCannon(void)
{
    SVECTOR speed;
    SVECTOR turn;
    MATRIX direction;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonFlash)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonChargeLight)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            PlayBattleSoundAtActor(372, task->otherActor, 64);
        }
        if (task->frame == 20) {
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonBeam)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece = &effect_tasks[StartEffectTask(DrawWaveCannonBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->step.vx = task->step.vx;
            piece->step.vy = task->step.vy;
            piece->step.vz = task->step.vz;
            PlayBattleSoundAtActor(374, task->otherActor, 64);
        }
        if (task->frame == 20) {
            StartEffectTask(RunWaveCannonScreenGlow);
        }
        if (task->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (cannon_targets & 1 << i) {
                    piece = &drawTasks[StartDrawTask(DrawWaveCannonExplosion)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    speed.vy = EXPLOSION_SPEED;
                    speed.vx = speed.vz = 0;
                    turn.vx = rand() % 0x1000;
                    turn.vz = rand() % 0x1000;
                    turn.vy = 0;
                    RotMatrixYXZ(&turn, &direction);
                    direction.t[0] = direction.t[1] = direction.t[2] = 0;
                    SetRotMatrix(&direction);
                    SetTransMatrix(&direction);
                    RotTransSV(&speed, &piece->step, &flag);
                }
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (cannon_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame > 20) {
            camera_target.vy += 16 - task->frame % 2 * 32;
        }
        task->frame++;
        if (task->frame == 75) {
            task->state = -1;
        }
    }
}
