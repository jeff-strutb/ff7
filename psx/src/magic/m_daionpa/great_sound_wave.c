/* The enemy skill Great Sound Wave: two streams of rings fly from the enemy to the targets, a rainbow spins over the picture, and at each target a
 * light opens and sparks fly off. */
#include "../m_conf/effect_draws.h"

#define SPARK_KINDS 6
#define RING_KINDS 7
#define FLIGHT_FRAMES 15
#define FULL_BRIGHTNESS 8

/* The head of a request that draws one picture of an animation, with the animation's count as a word. */
typedef struct {
    LongAnimation *animation;   /* 00 */
    u8 red, green, blue, code;  /* 04 */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} LongAnimationRequest;

extern u8 great_sound_wave_textures[];
extern LongAnimationRequest great_sound_wave_spark_request;
extern LongAnimation *great_sound_wave_spark_animations[];
extern ModelDrawRequest great_sound_wave_light_request;
extern SVECTOR great_sound_wave_light_turn;
extern s16 great_sound_wave_rainbow_brightness;
extern VECTOR great_sound_wave_rainbow_scale;
extern ModelDrawRequest great_sound_wave_rainbow_request;
extern LongAnimationRequest great_sound_wave_ring_request;
extern LongAnimation *great_sound_wave_ring_animations[];
extern s32 great_sound_wave_kept_middle_x;
extern s32 great_sound_wave_kept_middle_y;
extern void *great_sound_wave_packet_pointer;
extern s32 great_sound_wave_targets;

extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

extern void GreatSoundWavePacketBufferTask(void);

/*
 * @routine m_daionpa 801B008C DrawGreatSoundWaveSpark
 * WHAT IT DOES: Draws one spark at a target and moves it on.
 * HOW: A sprite that faces the camera at one and a half times its size. The task holds which of six animations it is; it ends after that one's last
 *      picture.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void DrawGreatSoundWaveSpark(void)
{
    MovingEffectTask *spark;

    spark = RUNNING;
    PlaceScaledBillboard(&spark->place, 0x1800, 0);
    great_sound_wave_spark_request.frame = spark->frame;
    great_sound_wave_spark_request.animation = great_sound_wave_spark_animations[spark->valueC];
    DRAW_SPRITE(&great_sound_wave_spark_request, great_sound_wave_packet_pointer);
    if (!battle_paused) {
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->frame++;
        if (spark->frame == great_sound_wave_spark_animations[spark->valueC]->frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_daionpa 801B01AC DrawGreatSoundWaveLight
 * WHAT IT DOES: Draws the light that opens at a target.
 * HOW: A model that always faces the picture: its place is taken through the camera's matrix first, its turn is not. It gets larger with each frame
 *      while it fades to black. The task ends after 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawGreatSoundWaveLight(void)
{
    MATRIX size;
    MATRIX turned;
    s32 flag;
    s16 i;
    MovingEffectTask *light;

    light = RUNNING;
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&light->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = light->frame * 600 + 0x800;
    RotMatrixYXZ(&great_sound_wave_light_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    great_sound_wave_light_request.fade = light->frame * 256;
    DRAW_MODEL(&great_sound_wave_light_request, great_sound_wave_packet_pointer);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 15) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_daionpa 801B0324 DrawGreatSoundWaveRainbow
 * WHAT IT DOES: Draws the rainbow that lies over the whole picture.
 * HOW: A flat model far before the camera, turned by a quarter, that spins and gets taller. It gets bright in eight frames and dark from frame 23 on.
 *      The middle of the picture is moved to its real middle for it and put back.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawGreatSoundWaveRainbow(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    MovingEffectTask *rainbow;

    rainbow = RUNNING;
    ReadGeomOffset(&great_sound_wave_kept_middle_x, &great_sound_wave_kept_middle_y);
    SetGeomOffset(160, 100);
    great_sound_wave_rainbow_scale.vy = rainbow->frame * 300 + 0x2000;
    turn.vx = 0x400;
    turn.vy = rainbow->frame << 5;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &great_sound_wave_rainbow_scale);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 8000;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    great_sound_wave_rainbow_request.fade = 0x1000 - great_sound_wave_rainbow_brightness * 256;
    DRAW_MODEL(&great_sound_wave_rainbow_request, great_sound_wave_packet_pointer);
    SetGeomOffset(great_sound_wave_kept_middle_x, great_sound_wave_kept_middle_y);
    if (!battle_paused) {
        if (rainbow->frame < FULL_BRIGHTNESS) {
            great_sound_wave_rainbow_brightness++;
        }
        if (rainbow->frame > 22) {
            great_sound_wave_rainbow_brightness--;
        }
        rainbow->frame++;
        if (rainbow->frame == 30) {
            rainbow->state = -1;
        }
    }
}

/*
 * @routine m_daionpa 801B04FC DrawGreatSoundWaveRing
 * WHAT IT DOES: Draws one ring that flies to the targets and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It gets darker in its last 8 frames and
 *      ends after 20.
 * Entry: nothing; the running task holds the place, the step and which of seven animations it is. Exit: the packet pointer moves on.
 */
void DrawGreatSoundWaveRing(void)
{
    MATRIX size;
    MATRIX turned;
    SVECTOR turn;
    s32 flag;
    s16 light;
    s16 i;
    MovingEffectTask *ring;

    ring = RUNNING;
    turn.vx = turn.vy = 0;
    turn.vz = ring->frame << 8;
    for (i = 0; i < 3; i++) {
        size.m[i][0] = size.m[i][1] = size.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&ring->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x1400;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    light = ring->frame < 12 ? 8 : 20 - ring->frame;
    great_sound_wave_ring_request.animation = great_sound_wave_ring_animations[ring->valueC];
    great_sound_wave_ring_request.red = great_sound_wave_ring_request.green = great_sound_wave_ring_request.blue = light << 4;
    DRAW_SPRITE(&great_sound_wave_ring_request, great_sound_wave_packet_pointer);
    if (!battle_paused) {
        ring->place.vx += ring->step.vx;
        ring->place.vy += ring->step.vy;
        ring->place.vz += ring->step.vz;
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_daionpa 801B06E4 RunGreatSoundWave
 * WHAT IT DOES: Runs Great Sound Wave.
 * HOW: For 20 frames two rings start in each frame, to reach the middle of the targets in 15, a little beside the straight way. The rainbow starts in
 *      frame 30 with a sound. In frame 54 a light opens at each target with a sound, in frames 57 to 63 two sparks in each frame fly off each, and
 *      all are hit in frame 60. The stage gets light again at the end.
 * Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
 */
void RunGreatSoundWave(void)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *part;
    s16 spark;
    s16 i;
    s16 angle;
    MovingEffectTask *task;
    s16 sparkAngle;

    task = RUNNING;
    if (!battle_paused) {
        if (task->frame < 20) {
            for (i = 0; i < 2; i++) {
                part = START(DrawGreatSoundWaveRing);
                part->place.vx = task->place.vx;
                part->place.vy = task->place.vy;
                part->place.vz = task->place.vz;
                part->step.vx = (task->step.vx - task->place.vx) / FLIGHT_FRAMES;
                part->step.vy = (task->step.vy - task->place.vy) / FLIGHT_FRAMES;
                part->step.vz = (task->step.vz - task->place.vz) / FLIGHT_FRAMES;
                angle = rand() % 0x1000;
                offset.vx = rcos(angle) * 100 >> 12;
                offset.vy = rsin(angle) * 100 >> 12;
                offset.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = part->stepC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = part->step.vx;
                matrix.t[1] = part->step.vy;
                matrix.t[2] = part->step.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &part->step, &flag);
                part->valueC = rand() % RING_KINDS;
            }
        }
        if (task->frame == 30) {
            StartEffectTask(DrawGreatSoundWaveRainbow);
            PlayBattleSoundAtActor(246, -1, 64);
        }
        if (task->frame == 54) {
            for (i = 0; i < ACTORS; i++) {
                if (great_sound_wave_targets & 1 << i) {
                    part = START(DrawGreatSoundWaveLight);
                    GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                }
            }
            PlayBattleSoundAtActor(393, -1, 64);
        }
        if (task->frame > 56 && task->frame < 64) {
            for (i = 0; i < ACTORS; i++) {
                if (great_sound_wave_targets & 1 << i) {
                    for (spark = 0; spark < 2; spark++) {
                        part = START(DrawGreatSoundWaveSpark);
                        GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                        part->place.vx += rand() % 1200 - 600;
                        part->place.vy += rand() % 1200 - 600;
                        part->place.vz += rand() % 1200 - 600;
                        part->valueC = rand() % SPARK_KINDS;
                        part->valueD = rand() % 3 * 0x800 + 0x1000;
                        sparkAngle = rand() % 0x1000;
                        offset.vx = rcos(sparkAngle) * 60 >> 12;
                        offset.vy = rsin(sparkAngle) * 60 >> 12;
                        offset.vz = 0;
                        turn.vx = turn.vz = 0;
                        turn.vy = rand() % 0x1000;
                        RotMatrixYXZ(&turn, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&offset, &part->step, &flag);
                    }
                }
            }
        }
        if (task->frame == 60) {
            for (i = 0; i < ACTORS; i++) {
                if (great_sound_wave_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_daionpa 801B0D98 StartGreatSoundWave
 * WHAT IT DOES: Starts Great Sound Wave: its packets, its textures, its first sound and the task that runs it, and lets the stage go dark and blue.
 * HOW: The rings go from a part of the attacker's body to the middle of all targets.
 * Entry: targets as bits, attacker. Exit: the targets in the effect's global.
 */
void StartGreatSoundWave(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(GreatSoundWavePacketBufferTask);
    great_sound_wave_targets = targets;
    EffectTexturesLoad(great_sound_wave_textures, 0, 0, 0);
    task = START(RunGreatSoundWave);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetTargetsCentre(targets, &task->step);
    PlayBattleSoundAtActor(280, attacker, 0);
    FadeStageBrightness(0xF00, 10);
    stage_colour_red = 0;
    stage_colour_green = 0;
    stage_colour_blue = 32;
}
