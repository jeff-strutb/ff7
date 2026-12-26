/* An attack of an enemy that shoots energy: a light at its muzzle, a ball with a beam behind it, and at the target a dome of light with a ring,
 * explosions and glowing fragments. */
#include "../m_dokufuki/battle_effect_calls.h"

#define FLIGHT_FRAMES 6
#define FRAGMENTS 20
#define EXPLOSIONS_A_FRAME 2
#define DUST_A_FRAME 6

extern u8 energy_shot_textures[];
extern s32 energy_shot_beam_model_1[];
extern s32 energy_shot_beam_model_2[];
extern s32 energy_shot_ball_model_1[];
extern s32 energy_shot_ball_model_2[];
extern s32 energy_shot_ball_model_3[];
extern s32 energy_shot_dome_model[];
extern s32 energy_shot_dome_shade_model[];
extern s32 energy_shot_explosion_picture_count;
extern TintedSpriteRequest energy_shot_fragment_request;
extern SVECTOR energy_shot_ring_turn;
extern ModelDrawRequest energy_shot_ring_request;
extern s16 energy_shot_dome_light;
extern ModelDrawRequest energy_shot_dome_request;
extern SpriteFrameRequest energy_shot_explosion_request;
extern TintedSpriteRequest energy_shot_muzzle_request;
extern s16 energy_shot_beam_light;
extern ModelDrawRequest energy_shot_beam_request;
extern SVECTOR energy_shot_beam_turn;
extern s16 energy_shot_ball_light;
extern VECTOR energy_shot_ball_scale;
extern ModelDrawRequest energy_shot_ball_request;
extern TintedSpriteRequest energy_shot_ball_light_request;
extern SVECTOR energy_shot_ball_turn;
extern SVECTOR energy_shot_ball_place;
extern MATRIX energy_shot_matrix;
extern void *energy_shot_packets;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void EnergyShotPacketBufferTask(void);
extern void DrawEnergyShotCloud(void);

/*
 * @routine m_energy 801B0584 DrawEnergyShotFragment
 * WHAT IT DOES: Draws one glowing fragment thrown up by the energy shot and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
 * Entry: nothing; the running task holds the place, the step, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawEnergyShotFragment(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 22 ? 8 : 30 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    energy_shot_fragment_request.frame = piece->stepC;
    energy_shot_fragment_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    energy_shot_fragment_request.colour.r = energy_shot_fragment_request.colour.g = energy_shot_fragment_request.colour.b = light << 4;
    DRAW_SPRITE(&energy_shot_fragment_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->valueC += 0x200;
        piece->frame++;
        if (piece->frame == 30) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B07A0 DrawEnergyShotRing
 * WHAT IT DOES: Draws the ring that spreads from the place that was hit.
 * HOW: The ring grows from nothing and fades out in 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawEnergyShotRing(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    RotMatrix(&energy_shot_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    energy_shot_ring_request.fade = ring->frame * 256;
    DRAW_MODEL(&energy_shot_ring_request, energy_shot_packets);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 15) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B08E8 DrawEnergyShotDome
 * WHAT IT DOES: Draws the dome of light that opens where the energy shot hits.
 * HOW: Two domes turn against each other and grow; the outer one is drawn a second time with its own shade. For 22 frames 6 clouds of dust start
 *      on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the dome ends at 30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawEnergyShotDome(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *dome;
    MovingEffectTask *cloud;
    s16 distance;
    s16 angle;
    s16 i;

    dome = &effect_tasks[current_effect_task];
    turn.vy = dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 300 + 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    energy_shot_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    energy_shot_dome_request.model = energy_shot_dome_model;
    energy_shot_dome_request.fade = energy_shot_dome_light << 3;
    DRAW_MODEL(&energy_shot_dome_request, energy_shot_packets);
    energy_shot_dome_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    energy_shot_dome_request.model = energy_shot_dome_shade_model;
    energy_shot_dome_request.fade = 0x1000 - energy_shot_dome_light * 512;
    DRAW_MODEL(&energy_shot_dome_request, energy_shot_packets);
    turn.vy = -dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 280 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    energy_shot_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    energy_shot_dome_request.model = energy_shot_dome_model;
    energy_shot_dome_request.fade = energy_shot_dome_light << 3;
    DRAW_MODEL(&energy_shot_dome_request, energy_shot_packets);
    if (!battle_paused) {
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (i = 0; i < DUST_A_FRAME; i++) {
                angle = rand() % 0x1000;
                cloud = &drawTasks[StartDrawTask(DrawEnergyShotCloud)];
                cloud->place.vx = dome->place.vx + (rcos(angle) * distance >> 12);
                cloud->place.vz = dome->place.vz + (rsin(angle) * distance >> 12);
                cloud->place.vy = -150;
                cloud->stepC = 2;
            }
        }
        camera_target.vy += dome->frame % 2 * 16 - 8;
        if (dome->frame > 14) {
            energy_shot_dome_light--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B0D04 DrawEnergyShotExplosion
 * WHAT IT DOES: Draws one explosion near the target.
 * HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawEnergyShotExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    energy_shot_explosion_request.frame = explosion->frame;
    DRAW_SPRITE(&energy_shot_explosion_request, energy_shot_packets);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame >= energy_shot_explosion_picture_count) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B0DC0 DrawEnergyShotMuzzleLight
 * WHAT IT DOES: Draws the light at the place the shot leaves from.
 * HOW: It gets smaller from the start and darker from frame 6 on, and changes between two pictures. It ends after 10 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawEnergyShotMuzzleLight(void)
{
    MovingEffectTask *muzzle;
    s16 light;

    muzzle = &effect_tasks[current_effect_task];
    light = muzzle->frame < 6 ? 4 : 10 - muzzle->frame;
    PlaceScaledBillboard(&muzzle->place, 0x3000 - muzzle->frame * 600, 0);
    energy_shot_muzzle_request.frame = muzzle->frame % 2;
    energy_shot_muzzle_request.colour.r = energy_shot_muzzle_request.colour.g = energy_shot_muzzle_request.colour.b = light << 5;
    DRAW_SPRITE(&energy_shot_muzzle_request, energy_shot_packets);
    if (!battle_paused) {
        muzzle->frame++;
        if (muzzle->frame == 10) {
            muzzle->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B0EF8 DrawEnergyShotBeam
 * WHAT IT DOES: Draws the beam between the attacker and the ball of energy.
 * HOW: Two models one after the other, turned the way the shot flies. They get longer up to the target and thinner, and fade out from frame 7 on.
 *      The beam ends after 10 frames.
 * Entry: nothing; the running task holds the place and the full length in valueD. Exit: the packet pointer moves on.
 */
void DrawEnergyShotBeam(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *beam;

    beam = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&energy_shot_beam_turn, &matrix);
    MulMatrix0(&energy_shot_matrix, &matrix, &matrix);
    scale.vx = scale.vz = 0x2000 - beam->frame * 512;
    scale.vy = beam->valueD * beam->frame / FLIGHT_FRAMES;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = beam->place.vx;
    matrix.t[1] = beam->place.vy;
    matrix.t[2] = beam->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    energy_shot_beam_request.fade = 0x1000 - energy_shot_beam_light * 256;
    energy_shot_beam_request.model = energy_shot_beam_model_1;
    DRAW_MODEL(&energy_shot_beam_request, energy_shot_packets);
    energy_shot_beam_request.model = energy_shot_beam_model_2;
    DRAW_MODEL(&energy_shot_beam_request, energy_shot_packets);
    if (!battle_paused) {
        if (beam->frame > 6) {
            energy_shot_beam_light -= 2;
        }
        beam->frame++;
        if (beam->frame == 10) {
            beam->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B10F0 DrawEnergyShotBall
 * WHAT IT DOES: Draws the ball of energy on its flight.
 * HOW: Its place is on the line to the target, one sixth further each frame. Three models lie in each other and a sprite over them. They lose
 *      their light from frame 3 on; the ball ends after 10 frames.
 * Entry: nothing; the running task holds the place it left from and the distance in valueD. Exit: the packet pointer moves on.
 */
void DrawEnergyShotBall(void)
{
    MATRIX matrix;
    MATRIX view;
    s32 flag;
    MovingEffectTask *ball;

    ball = &effect_tasks[current_effect_task];
    energy_shot_ball_place.vx = 0;
    energy_shot_ball_place.vy = 0;
    energy_shot_ball_place.vz = ball->valueD * ball->frame / FLIGHT_FRAMES;
    energy_shot_matrix.t[0] = ball->place.vx;
    energy_shot_matrix.t[1] = ball->place.vy;
    energy_shot_matrix.t[2] = ball->place.vz;
    SetRotMatrix(&energy_shot_matrix);
    SetTransMatrix(&energy_shot_matrix);
    RotTransSV(&energy_shot_ball_place, &energy_shot_ball_place, &flag);
    RotMatrixYXZ(&energy_shot_ball_turn, &matrix);
    MulMatrix0(&energy_shot_matrix, &matrix, &matrix);
    ScaleMatrix(&matrix, &energy_shot_ball_scale);
    matrix.t[0] = energy_shot_ball_place.vx;
    matrix.t[1] = energy_shot_ball_place.vy;
    matrix.t[2] = energy_shot_ball_place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    energy_shot_ball_request.fade = energy_shot_ball_light << 4;
    energy_shot_ball_request.model = energy_shot_ball_model_1;
    DRAW_MODEL(&energy_shot_ball_request, energy_shot_packets);
    energy_shot_ball_request.model = energy_shot_ball_model_2;
    DRAW_MODEL(&energy_shot_ball_request, energy_shot_packets);
    energy_shot_ball_request.model = energy_shot_ball_model_3;
    DRAW_MODEL(&energy_shot_ball_request, energy_shot_packets);
    PlaceScaledBillboard(&energy_shot_ball_place, 0x3000, 0);
    energy_shot_ball_light_request.colour.r = energy_shot_ball_light_request.colour.g = energy_shot_ball_light_request.colour.b = energy_shot_ball_light * 20;
    energy_shot_ball_light_request.frame = ball->frame % 2;
    DRAW_SPRITE(&energy_shot_ball_light_request, energy_shot_packets);
    if (!battle_paused) {
        if (ball->frame > 2) {
            energy_shot_ball_light--;
        }
        ball->frame++;
        if (ball->frame == 10) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_energy 801B13F4 RunEnergyShot
 * WHAT IT DOES: Runs the energy shot on one target frame by frame.
 * HOW: Frame 0 starts the light at the attacker, the beam and the ball. Explosions show at random places around the target in
 *      frames 7 to 13, two a frame. Frame 10 opens the dome with a ring and throws up 20 fragments with a sound. Frame 35 tells
 *      the battle of the hit. The task ends at 45 and the stage gets light again.
 * Entry: nothing; the running task has the place the shot leaves from, and the target's middle where others have their step.
 * Exit: nothing.
 */
void RunEnergyShot(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    SVECTOR way;
    VECTOR unused;              /* never used; the original keeps room for it */
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawEnergyShotMuzzleLight)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawEnergyShotBeam)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->step.vx - piece->place.vx;
            way.vy = task->step.vy - piece->place.vy;
            way.vz = task->step.vz - piece->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            piece->valueD = distance * 0x1200 / 3000;
            piece->stepD = 0;
            piece = &effect_tasks[StartEffectTask(DrawEnergyShotBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueD = distance;
            piece->stepD = 0;
        }
        if (task->frame > 6 && task->frame < 14) {
            for (i = 0; i < EXPLOSIONS_A_FRAME; i++) {
                piece = &effect_tasks[StartEffectTask(DrawEnergyShotExplosion)];
                piece->place.vx = task->step.vx + rand() % 1200 - 600;
                piece->place.vy = task->step.vy + rand() % 1200 - 600;
                piece->place.vz = task->step.vz + rand() % 1200 - 600;
            }
        }
        if (task->frame == 10) {
            piece = &effect_tasks[StartEffectTask(DrawEnergyShotDome)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            piece->stepC = 0;
            piece = &effect_tasks[StartEffectTask(DrawEnergyShotRing)];
            piece->place.vx = task->step.vx;
            piece->place.vy = -300;
            piece->place.vz = task->step.vz;
            for (i = 0; i < FRAGMENTS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawEnergyShotFragment)];
                piece->place.vx = task->step.vx;
                piece->place.vz = task->step.vz;
                piece->place.vy = 0;
                RandomPointOnSphere(-250, 100, &piece->step);
                piece->stepC = rand() % 7;
            }
            PlayBattleSoundAtActor(356, task->target, 64);
        }
        if (task->frame == 35) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_energy 801B1850 StartEnergyShotOnTarget
 * WHAT IT DOES: Starts the energy shot on one target.
 * HOW: Keeps the place the shot leaves from and the target's middle, and makes the matrix that points from one to the other. The stage goes dark
 *      and the attacker gives a sound.
 * Entry: target, attacker. Exit: one task more.
 */
void StartEnergyShotOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    SVECTOR way;

    task = &effect_tasks[StartEffectTask(RunEnergyShot)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart6, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    way.vx = task->step.vx - task->place.vx;
    way.vy = task->step.vy - task->place.vy;
    way.vz = task->step.vz - task->place.vz;
    BuildDirectionMatrix(&way, &energy_shot_matrix);
    task->target = target;
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
    PlayBattleSoundAtActor(250, attacker, 64);
}

/*
 * @routine m_energy 801B1990 StartEnergyShot
 * WHAT IT DOES: Starts the energy shot.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets the shots at the targets follow each other, 4 frames apart.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartEnergyShot(s32 targets, s32 attacker)
{
    StartEffectTask(EnergyShotPacketBufferTask);
    EffectTexturesLoad(energy_shot_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartEnergyShotOnTarget);
}
