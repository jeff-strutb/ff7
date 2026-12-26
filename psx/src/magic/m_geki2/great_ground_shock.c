/* The enemy attack Great Ground Shock: rings and rubble spread over the ground from the middle of the battle, then the targets are hit from below. */
#include "../m_gas/attack_calls.h"

#define SHOCK_FRAMES 15
#define RINGS 7

extern u8 great_ground_shock_textures[];
extern s32 great_ground_shock_dust_frames;                 /* the number of pictures of the dust */
extern s32 great_ground_shock_explosion_frames;                 /* and of the explosion */
extern ModelDrawRequest great_ground_shock_dome_model;
extern s32 *great_ground_shock_dome_models[];
extern TintedSpriteRequest great_ground_shock_dust_sprite;
extern TintedSpriteRequest great_ground_shock_arc_sprite;
extern SVECTOR great_ground_shock_arc_arm;
extern TintedSpriteRequest great_ground_shock_explosion_sprite;
extern SVECTOR great_ground_shock_wall_turn;
extern ModelDrawRequest great_ground_shock_wall_model;
extern VECTOR great_ground_shock_ring_size;
extern SVECTOR great_ground_shock_ring_turn;
extern ModelDrawRequest great_ground_shock_ring_model;
extern VECTOR great_ground_shock_disc_size;
extern ModelDrawRequest great_ground_shock_disc_model;
extern s32 *great_ground_shock_disc_models[];
extern SVECTOR great_ground_shock_disc_turn;
extern TintedSpriteRequest great_ground_shock_rubble_sprite;
extern VECTOR great_ground_shock_pillar_size;
extern ModelDrawRequest great_ground_shock_pillar_model;
extern SVECTOR great_ground_shock_pillar_turn;
extern s16 great_ground_shock_ring_sizes[];
extern s16 great_ground_shock_ring_heights[];
extern VECTOR great_ground_shock_dome_size;
extern SVECTOR great_ground_shock_arc_place;
extern VECTOR great_ground_shock_wall_size;
extern void *great_ground_shock_packets;
extern s16 great_ground_shock_targets;

extern void GreatGroundShockPacketBufferTask(void);

/*
 * @routine m_geki2 801B04C8 DrawGreatGroundShockDome
 * WHAT IT DOES: Draws the dome of the shock.
 * HOW: It grows in each frame and gets darker along a cosine. Two of four models that follow each other are drawn, the next one weaker, so that they
 *      run into each other. It ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawGreatGroundShockDome(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *dome;

    dome = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = 0;
    RotMatrix(&turn, &matrix);
    great_ground_shock_dome_size.vx = great_ground_shock_dome_size.vy = great_ground_shock_dome_size.vz = dome->frame * 640;
    ScaleMatrix(&matrix, &great_ground_shock_dome_size);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    great_ground_shock_dome_model.model = great_ground_shock_dome_models[dome->frame % 4];
    great_ground_shock_dome_model.flags = 0x28;
    great_ground_shock_dome_model.fade = rcos(dome->frame * 68) * 128 >> 12;
    DRAW_MODEL(&great_ground_shock_dome_model, great_ground_shock_packets);
    great_ground_shock_dome_model.model = great_ground_shock_dome_models[(dome->frame + 1) % 4];
    great_ground_shock_dome_model.fade = rcos(dome->frame * 68) * 96 >> 12;
    DRAW_MODEL(&great_ground_shock_dome_model, great_ground_shock_packets);
    if (!battle_paused) {
        dome->frame++;
        if (dome->frame == SHOCK_FRAMES) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B06F8 GreatGroundShockDustRise
 * WHAT IT DOES: Draws one puff of dust that rises, and moves it on.
 * HOW: An animated sprite that faces the camera; it loses a quarter of its speed in each frame. It ends after its last picture.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void GreatGroundShockDustRise(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, 0x1800, 0);
    great_ground_shock_dust_sprite.frame = puff->frame;
    DRAW_SPRITE(&great_ground_shock_dust_sprite, great_ground_shock_packets);
    if (!battle_paused) {
        puff->step.vy -= puff->step.vy / 4;
        puff->place.vy += puff->step.vy;
        puff->frame++;
        if (puff->frame == great_ground_shock_dust_frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B07DC GreatGroundShockDustArc
 * WHAT IT DOES: Draws one puff of dust that is thrown over in an arc from a target, and moves it on.
 * HOW: The puff stands at the end of an arm that turns about a point; the turn loses a quarter of its speed in each frame. Every picture is shown for
 *      two frames. The point's place goes into the matrix only after the matrix was handed over, so the numbers that were
 *      left there are added instead.
 * Entry: nothing; the running task holds the point, the turn in step, the turn's speed in valueC and the arm's length in stepD. Exit: the packet
 *        pointer moves on.
 */
void GreatGroundShockDustArc(void)
{
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    great_ground_shock_arc_arm.vy = puff->stepD;
    RotMatrixYXZ(&puff->step, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    matrix.t[0] = puff->place.vx;
    matrix.t[1] = puff->place.vy;
    matrix.t[2] = puff->place.vz;
    RotTransSV(&great_ground_shock_arc_arm, &great_ground_shock_arc_place, &flag);
    PlaceScaledBillboard(&great_ground_shock_arc_place, 0x1200, 0);
    great_ground_shock_arc_sprite.frame = puff->frame >> 1;
    DRAW_SPRITE(&great_ground_shock_arc_sprite, great_ground_shock_packets);
    if (!battle_paused) {
        puff->step.vx += puff->valueC;
        puff->valueC -= puff->valueC / 4;
        puff->frame++;
        if (puff->frame == great_ground_shock_dust_frames * 2) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B0930 GreatGroundShockExplosion
 * WHAT IT DOES: Draws one explosion at a target.
 * HOW: An animated sprite that faces the camera, one picture for each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void GreatGroundShockExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&explosion->place, 0x2800, 0);
    great_ground_shock_explosion_sprite.frame = explosion->frame;
    DRAW_SPRITE(&great_ground_shock_explosion_sprite, great_ground_shock_packets);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame == great_ground_shock_explosion_frames) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B09E8 GreatGroundShockWall
 * WHAT IT DOES: Draws one wall of light that runs outwards over the ground.
 * HOW: A model whose width grows along a sine while its height and its light fall along a cosine. It ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void GreatGroundShockWall(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *wall;

    wall = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&great_ground_shock_wall_turn, &matrix);
    great_ground_shock_wall_size.vx = great_ground_shock_wall_size.vz = rsin(wall->frame * 68) * 0x8000 >> 12;
    great_ground_shock_wall_size.vy = rcos(wall->frame * 68) * 0x800 >> 12;
    ScaleMatrix(&matrix, &great_ground_shock_wall_size);
    matrix.t[0] = wall->place.vx;
    matrix.t[1] = wall->place.vy;
    matrix.t[2] = wall->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    great_ground_shock_wall_model.fade = rcos(wall->frame * 68) * 128 >> 12;
    DRAW_MODEL(&great_ground_shock_wall_model, great_ground_shock_packets);
    if (!battle_paused) {
        wall->frame++;
        if (wall->frame == SHOCK_FRAMES) {
            wall->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B0B6C GreatGroundShockRing
 * WHAT IT DOES: Draws one of the rings that lie one above the other and grow.
 * HOW: Growth loses a sixteenth in each frame. The ring fades to black along a sine and ends after 20 frames.
 * Entry: nothing; the running task holds the place, the width in valueD and its growth in stepD. Exit: the packet pointer moves on.
 */
void GreatGroundShockRing(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&great_ground_shock_ring_turn, &matrix);
    great_ground_shock_ring_size.vx = great_ground_shock_ring_size.vz = ring->valueD;
    ScaleMatrix(&matrix, &great_ground_shock_ring_size);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    great_ground_shock_ring_model.fade = rsin(ring->frame * 51);
    DRAW_MODEL(&great_ground_shock_ring_model, great_ground_shock_packets);
    if (!battle_paused) {
        ring->stepD -= ring->stepD / 16;
        ring->valueD += ring->stepD;
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B0CDC GreatGroundShockDisc
 * WHAT IT DOES: Draws the disc on the ground under the dome.
 * HOW: It grows in each frame and gets darker; four models follow each other. It ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void GreatGroundShockDisc(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *disc;

    disc = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&great_ground_shock_disc_turn, &matrix);
    great_ground_shock_disc_size.vx = great_ground_shock_disc_size.vz = disc->frame * 0x200;
    ScaleMatrix(&matrix, &great_ground_shock_disc_size);
    matrix.t[0] = disc->place.vx;
    matrix.t[1] = disc->place.vy;
    matrix.t[2] = disc->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    great_ground_shock_disc_model.fade = 128 - disc->frame * 6;
    great_ground_shock_disc_model.model = great_ground_shock_disc_models[disc->frame % 4];
    DRAW_MODEL(&great_ground_shock_disc_model, great_ground_shock_packets);
    if (!battle_paused) {
        disc->frame++;
        if (disc->frame == SHOCK_FRAMES) {
            disc->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B0E48 GreatGroundShockRubble
 * WHAT IT DOES: Draws one piece of rubble that shoots up from the ground, and moves it on.
 * HOW: One picture of a sprite that faces the camera. It rises 300 a frame, gets darker along a cosine and ends after 16 frames.
 * Entry: nothing; the running drawing task holds the place and, in stepC, the picture. Exit: the packet pointer moves on.
 */
void GreatGroundShockRubble(void)
{
    MovingEffectTask *rubble;

    rubble = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&rubble->place, 0x2000, 0);
    great_ground_shock_rubble_sprite.frame = rubble->stepC;
    great_ground_shock_rubble_sprite.red = great_ground_shock_rubble_sprite.green = great_ground_shock_rubble_sprite.blue = rcos(rubble->frame * 64) >> 5;
    DRAW_SPRITE(&great_ground_shock_rubble_sprite, battle_packet_pointer);
    if (!battle_paused) {
        rubble->place.vy -= 300;
        rubble->frame++;
        if (rubble->frame == 16) {
            rubble->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B0F38 GreatGroundShockPillar
 * WHAT IT DOES: Draws one pillar of light that shoots up under a target.
 * HOW: It gets wider in each frame while its height and its light fall along a cosine. It ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void GreatGroundShockPillar(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *pillar;

    pillar = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&great_ground_shock_pillar_turn, &matrix);
    great_ground_shock_pillar_size.vx = great_ground_shock_pillar_size.vz = pillar->frame * 400 + 0x800;
    great_ground_shock_pillar_size.vy = (rcos(pillar->frame * 68) * 0x400 >> 12) + 0x400;
    ScaleMatrix(&matrix, &great_ground_shock_pillar_size);
    matrix.t[0] = pillar->place.vx;
    matrix.t[1] = pillar->place.vy;
    matrix.t[2] = pillar->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    great_ground_shock_pillar_model.fade = rcos(pillar->frame * 68) * 128 >> 12;
    DRAW_MODEL(&great_ground_shock_pillar_model, great_ground_shock_packets);
    if (!battle_paused) {
        pillar->frame++;
        if (pillar->frame == SHOCK_FRAMES) {
            pillar->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B10BC RunGreatGroundShock
 * WHAT IT DOES: Runs Great Ground Shock.
 * HOW: Frame 5 starts the dome, the disc and seven rings at their heights. Frames 5 to 19 send out a wall of light every third frame, and rubble and
 *      dust on a circle that grows. From frame 25 on pillars, explosions and dust appear at each target. The targets are hit in frame 26. The camera
 *      shakes up and down until frame 47, the stage gets its light back from frame 39 on, and the task ends after 55 frames. It stands still while
 *      the battle is paused.
 * Entry: nothing; the running task counts the frames, the targets are in a global. Exit: nothing.
 */
void RunGreatGroundShock(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 j;
    s16 distance;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 5) {
            started = &effect_tasks[StartEffectTask(DrawGreatGroundShockDome)];
            started->place.vx = 0;
            started->place.vy = 0;
            started->place.vz = 0;
            started = &effect_tasks[StartEffectTask(GreatGroundShockDisc)];
            started->place.vx = 0;
            started->place.vy = 0;
            started->place.vz = 0;
            for (i = 0; i < RINGS; i++) {
                started = &effect_tasks[StartEffectTask(GreatGroundShockRing)];
                started->place.vx = 0;
                started->place.vy = great_ground_shock_ring_heights[i];
                started->place.vz = 0;
                started->valueD = great_ground_shock_ring_sizes[i];
                started->stepD = great_ground_shock_ring_sizes[i] / 3;
            }
        }
        if (task->frame >= 5 && task->frame < 20 && !(task->frame % 3)) {
            started = &effect_tasks[StartEffectTask(GreatGroundShockWall)];
            started->place.vx = 0;
            started->place.vy = 0;
            started->place.vz = 0;
        }
        if (task->frame >= 5 && task->frame < 20) {
            distance = task->frame * 360;
            for (i = 0; i < 2; i++) {
                started = &drawTasks[StartDrawTask(GreatGroundShockRubble)];
                angle = rand() % 0x1000;
                started->place.vx = rcos(angle) * distance >> 12;
                started->place.vz = rsin(angle) * distance >> 12;
                started->place.vy = 0;
                started->stepC = rand() % 6;
            }
            for (i = 0; i < 8; i++) {
                started = &effect_tasks[StartEffectTask(GreatGroundShockDustRise)];
                angle = rand() % 0x1000;
                started->place.vx = rcos(angle) * distance >> 12;
                started->place.vz = rsin(angle) * distance >> 12;
                started->place.vy = 0;
                started->step.vx = 0;
                started->step.vy = -200;
                started->step.vz = 0;
            }
        }
        if (task->frame == 25) {
            PlayBattleSoundAtActor(250, ALL_ACTORS, SOUND_IN_THE_MIDDLE);
        }
        if (task->frame >= 25 && task->frame < 29 && !(task->frame % 2)) {
            for (i = 0; i < ACTORS; i++) {
                if (great_ground_shock_targets >> i & 1) {
                    started = &effect_tasks[StartEffectTask(GreatGroundShockPillar)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                    started->place.vy = 0;
                }
            }
        }
        if (task->frame >= 26 && task->frame < 30) {
            for (i = 0; i < ACTORS; i++) {
                for (j = 0; j < 2; j++) {
                    if (great_ground_shock_targets >> i & 1) {
                        started = &effect_tasks[StartEffectTask(GreatGroundShockExplosion)];
                        GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                        started->place.vx += rand() % 1200 - 600;
                        started->place.vy += rand() % 1200 - 600;
                        started->place.vz += rand() % 1200 - 600;
                    }
                }
            }
        }
        if (task->frame >= 26 && task->frame < 37) {
            for (i = 0; i < ACTORS; i++) {
                if (great_ground_shock_targets >> i & 1) {
                    for (j = 0; j < 2; j++) {
                        started = &effect_tasks[StartEffectTask(GreatGroundShockDustArc)];
                        GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                        started->stepD = rand() % 200 + 500;
                        started->place.vy = -started->stepD - 200;
                        started->valueC = 320;
                        started->step.vx = 0;
                        started->step.vy = rand();
                        started->step.vz = 0;
                    }
                }
            }
        }
        if (task->frame == 26) {
            for (i = 0; i < ACTORS; i++) {
                if (great_ground_shock_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame < 48) {
            camera_target.vy += 32 - task->frame % 2 * 64;
        }
        if (task->frame == 39) {
            FadeStageBrightness(0, 16);
        }
        task->frame++;
        if (task->frame == 55) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_geki2 801B18DC StartGreatGroundShock
 * WHAT IT DOES: Starts the attack Great Ground Shock.
 * HOW: Starts the task for the packet buffers and the one that runs the attack, sends the textures to video RAM, plays the sounds and darkens the
 *      stage over 16 frames.
 * Entry: targets as bits, attacker. Exit: the targets are kept in a global.
 */
void StartGreatGroundShock(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(GreatGroundShockPacketBufferTask);
    EffectTexturesLoad(great_ground_shock_textures, 0, 0, 0);
    great_ground_shock_targets = targets;
    task = &effect_tasks[StartEffectTask(RunGreatGroundShock)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetTargetsCentre(targets, &task->step);
    sound_command = 33;
    sound_first_value = SOUND_IN_THE_MIDDLE;
    sound_second_value = 371;
    sound_third_value = 124;
    RunSoundCommand();
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(STAGE_DARK, 16);
}
