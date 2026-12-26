/* The ball of blue energy: power gathers at the attacker in a swelling light, then a ball and its beam fly at the targets. */
#include "../m_raise/spell_calls.h"

/* How fast the ball flies, and how fast the explosions leave a target. */
#define BALL_SPEED 600
#define EXPLOSION_SPEED 80

extern u8 blue_energy_textures[];
extern SpriteFrameRequest blue_energy_light_request;
extern MATRIX blue_energy_ball_matrix;
extern s16 blue_energy_targets;
extern SVECTOR blue_energy_middle;
extern void *blue_energy_packets;

extern s32 VectorNormalSS(SVECTOR *v, SVECTOR *unit);

extern void GetTargetsAimCentre(s16 targets, SVECTOR *middle);
extern void BlueEnergyPacketBufferTask(void);
extern void RunBlueEnergyScreen(void);
extern void DrawBlueEnergyChargeRing(void);
extern void DrawBlueEnergyExplosion(void);
extern void DrawBlueEnergyShockWave(void);
extern void DrawBlueEnergyBall(void);

/*
 * @routine m_re_do 801B0DAC DrawBlueEnergyChargeLight
 * WHAT IT DOES: Draws the light where the power gathers.
 * HOW: Its size swells and sinks with half a sine wave; it flickers between two pictures and lies 500 nearer than its place. Ends after 40 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBlueEnergyChargeLight(void)
{
    MovingEffectTask *light;
    s16 swell;

    light = &effect_tasks[current_effect_task];
    swell = rsin(light->frame * 51) * 128 >> 12;
    PlaceScaledBillboard(&light->place, swell * 128 + 0x1000, -500);
    blue_energy_light_request.frame = light->frame % 2;
    DRAW_SPRITE(&blue_energy_light_request, blue_energy_packets);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 40) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_re_do 801B1590 RunBlueEnergyBallEffect
 * WHAT IT DOES: Runs the ball of blue energy frame by frame.
 * HOW: Frame 4 finds the way from the attacker to the targets and gathers power with a flash and a light. Frame 20 fires: beam, ball and a glow over
 *      the screen; after it the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction at every target.
 *      All targets are hit in frame 40. The stage gets light from frame 54 on; the task ends after 70.
 * Entry: nothing; the running task holds the attacker in otherActor. Exit: the matrix of the ball's way; place and step of the ball in the task.
 */
void RunBlueEnergyBallEffect(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX direction;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 4) {
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart8, &task->place);
            way.vx = blue_energy_middle.vx - task->place.vx;
            way.vy = blue_energy_middle.vy - task->place.vy;
            way.vz = blue_energy_middle.vz - task->place.vz;
            BuildDirectionMatrix(&way, &blue_energy_ball_matrix);
            VectorNormalSS(&way, &way);
            task->step.vx = way.vx * BALL_SPEED >> 12;
            task->step.vy = way.vy * BALL_SPEED >> 12;
            task->step.vz = way.vz * BALL_SPEED >> 12;
            started = &effect_tasks[StartEffectTask(DrawBlueEnergyChargeRing)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started = &effect_tasks[StartEffectTask(DrawBlueEnergyChargeLight)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            PlayBattleSoundAtActor(372, task->otherActor, 64);
        }
        if (task->frame == 20) {
            started = &effect_tasks[StartEffectTask(DrawBlueEnergyShockWave)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started = &effect_tasks[StartEffectTask(DrawBlueEnergyBall)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = task->step.vx;
            started->step.vy = task->step.vy;
            started->step.vz = task->step.vz;
            PlayBattleSoundAtActor(356, task->otherActor, 64);
        }
        if (task->frame == 20) {
            StartEffectTask(RunBlueEnergyScreen);
        }
        if (task->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (blue_energy_targets & 1 << i) {
                    started = &drawTasks[StartDrawTask(DrawBlueEnergyExplosion)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                    way.vy = EXPLOSION_SPEED;
                    way.vx = way.vz = 0;
                    turn.vx = rand() % 0x1000;
                    turn.vz = rand() % 0x1000;
                    turn.vy = 0;
                    RotMatrixYXZ(&turn, &direction);
                    direction.t[0] = direction.t[1] = direction.t[2] = 0;
                    SetRotMatrix(&direction);
                    SetTransMatrix(&direction);
                    RotTransSV(&way, &started->step, &flag);
                }
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (blue_energy_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame > 20) {
            camera_target.vy += 16 - task->frame % 2 * 32;
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_re_do 801B1A54 StartBlueEnergyBallTask
 * WHAT IT DOES: Starts the ball of blue energy.
 * HOW: Starts the task that changes the packet buffer and the one that runs the effect, finds the middle of the targets, loads the textures and makes
 *      the stage dark.
 * Entry: targets, attacker. Exit: the targets, their middle and the stage's colour.
 */
void StartBlueEnergyBallTask(s32 targets, s32 attacker)
{
    s32 spare[6];               /* never used; the original keeps room for it */

    StartEffectTask(BlueEnergyPacketBufferTask);
    blue_energy_targets = targets;
    effect_tasks[StartEffectTask(RunBlueEnergyBallEffect)].otherActor = attacker;
    GetTargetsAimCentre(targets, &blue_energy_middle);
    EffectTexturesLoad(blue_energy_textures, 0, 0, 0);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
}
