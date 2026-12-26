/* Aerith's limit break Pulse of Life: a glow comes up on the ground at each target, flakes of light sink into the target and sparks fly out of it. */
#include "../m_hado/attack_effects.h"

#define GLOW_FRAMES 15                  /* to come up, and again to go */
#define GLOW_SHOWN 25
#define FLAKE_FRAMES 5                  /* to come up, and again to go */
#define FLAKE_SHOWN 20
#define GLOW_START 56                   /* frames of the timetable */
#define SPARKS_START 97

/* The places in the fast RAM a flake and a spark work in. */
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    VECTOR scale;               /* 28 */
} FlakeWork;

typedef struct {
    SVECTOR way;                /* 00 */
    MATRIX matrix;              /* 08 */
} SparkWork;

extern u8 pulse_of_life_textures[];
extern SpriteAnimation pulse_of_life_spark_animation;
extern SpriteAnimation pulse_of_life_twinkle_animation;
extern SpriteAnimation pulse_of_life_second_twinkle_animation;
extern ModelDrawRequest pulse_of_life_glow_request;
extern TintedSpriteRequest pulse_of_life_flake_request;
extern FlakeWork *pulse_of_life_flake_work;
extern SpriteFrameRequest pulse_of_life_spark_request;
extern SpriteFrameRequest pulse_of_life_twinkle_request;
extern SparkWork *pulse_of_life_spark_work;
extern void *pulse_of_life_packet_pointer;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m);

extern void PulseOfLifePacketBufferTask(void);

/*
 * @routine m_beat 801B0028 DrawPulseOfLifeGlow
 * WHAT IT DOES: Draws the glow at a target.
 * HOW: It comes half out of black in 15 frames, stays for 25 and goes back in 15; the stage gets darker and lighter with it. While the battle is
 *      paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and, in stepC, how much nearer it is drawn. Exit: the packet pointer moves on.
 */
void DrawPulseOfLifeGlow(void)
{
    ShownEffectTask *glow;
    s32 frame;

    glow = RUNNING_TASK;
    frame = glow->frame;
    if (frame < GLOW_FRAMES) {
        if (frame == 0) {
            FadeStageBrightness(0x800, GLOW_FRAMES);
        }
        pulse_of_life_glow_request.fade = frame * -0x800 / GLOW_FRAMES + 0x1000;
    } else {
        frame -= GLOW_FRAMES;
        if (frame < GLOW_SHOWN) {
            pulse_of_life_glow_request.fade = 0x800;
        } else {
            frame -= GLOW_SHOWN;
            if (frame < GLOW_FRAMES) {
                if (frame == 0) {
                    FadeStageBrightness(0, GLOW_FRAMES);
                }
                pulse_of_life_glow_request.fade = frame * 0x800 / GLOW_FRAMES + 0x800;
            } else {
                glow->state = -1;
                return;
            }
        }
    }
    PlaceScaledBillboard(&glow->place, 0x800, glow->stepC);
    SetFarColor(0, 0, 0);
    pulse_of_life_packet_pointer = DrawEffectModel(&pulse_of_life_glow_request, battle_frame->depths, 12, pulse_of_life_packet_pointer);
    if (!battle_paused) {
        glow->frame++;
    }
}

/*
 * @routine m_beat 801B01BC DrawPulseOfLifeFlake
 * WHAT IT DOES: Draws one flake of light and lets it sink.
 * HOW: It comes out of black in 5 frames, stays for 20, and goes back in 5 while it shrinks to nothing. It sinks by 75 a frame and turns about the
 *      line of sight, but not in its last 5 frames. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place, the turn in stepZ, the size in valueC and in stepC how much nearer it is drawn. Exit: the packet
 *        pointer moves on.
 */
void DrawPulseOfLifeFlake(void)
{
    ShownEffectTask *flake;
    s32 frame;
    s32 size;

    flake = RUNNING_TASK;
    frame = flake->frame;
    if (frame < FLAKE_FRAMES) {
        pulse_of_life_flake_request.colour.r = pulse_of_life_flake_request.colour.g = pulse_of_life_flake_request.colour.b = frame * 128 / FLAKE_FRAMES;
        size = flake->valueC;
    } else {
        frame -= FLAKE_FRAMES;
        if (frame < FLAKE_SHOWN) {
            setSpriteColour(pulse_of_life_flake_request, 0x2E808080);
            size = flake->valueC;
        } else {
            frame -= FLAKE_SHOWN;
            if (frame < FLAKE_FRAMES) {
                pulse_of_life_flake_request.colour.r = pulse_of_life_flake_request.colour.g = pulse_of_life_flake_request.colour.b = frame * -128 / FLAKE_FRAMES + 128;
                size = flake->valueC + (0 - flake->valueC) * frame / FLAKE_FRAMES;
            } else {
                flake->state = -1;
                return;
            }
        }
    }
    pulse_of_life_flake_work->turn.vx = 0;
    pulse_of_life_flake_work->turn.vy = 0;
    pulse_of_life_flake_work->turn.vz = flake->stepZ;
    RotMatrixYXZ(&pulse_of_life_flake_work->turn, &pulse_of_life_flake_work->matrix);
    pulse_of_life_flake_work->scale.vx = pulse_of_life_flake_work->scale.vy = pulse_of_life_flake_work->scale.vz = size;
    ScaleMatrix(&pulse_of_life_flake_work->matrix, &pulse_of_life_flake_work->scale);
    PlaceBillboard(&flake->place, flake->stepC, &pulse_of_life_flake_work->matrix);
    SetRotMatrix(&pulse_of_life_flake_work->matrix);
    SetTransMatrix(&pulse_of_life_flake_work->matrix);
    pulse_of_life_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pulse_of_life_flake_request, battle_frame->depths, 12, pulse_of_life_packet_pointer);
    if (!battle_paused) {
        if (flake->frame < FLAKE_FRAMES + FLAKE_SHOWN) {
            flake->place.vy += 75;
            flake->stepZ += 128;
        }
        flake->frame++;
    }
}

/*
 * @routine m_beat 801B03F0 StartPulseOfLifeFlakes
 * WHAT IT DOES: Lets the flakes over one target begin.
 * HOW: One flake in each of 10 frames, near a random part of the target's body and about 1900 above it, with a random turn and size. Nothing happens
 *      while the battle is paused.
 * Entry: nothing; the running task has the target where others have their state. Exit: nothing.
 */
void StartPulseOfLifeFlakes(void)
{
    ShownEffectTask *task;
    ShownEffectTask *flake;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        for (i = 0; i < 1; i++) {
            flake = START_TASK(DrawPulseOfLifeFlake);
            flake->state = 10 - task->frame;
            GetActorBonePosition(task->state, rand() % battleModels[task->state].partCount, &flake->place);
            flake->place.vx += rand() % 200 - 100;
            flake->place.vy += rand() % 200 - 1975;
            flake->place.vz += rand() % 200 - 100;
            flake->stepZ = rand() & 0xFFF;
            flake->valueC = rand() % 0x400 + 0x400;
            flake->stepC = task->stepC;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_beat 801B0624 DrawPulseOfLifeSpark
 * WHAT IT DOES: Draws one spark and moves it.
 * HOW: The sprite shows each picture for two frames and ends with the last one. The spark loses a quarter of its speed in each frame, an eighth of
 *      the one up and down, and falls faster by 30. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawPulseOfLifeSpark(void)
{
    ShownEffectTask *spark;

    spark = RUNNING_TASK;
    PlaceScaledBillboard(&spark->place, 0x1000, -256);
    pulse_of_life_spark_request.frame = spark->frame / 2;
    pulse_of_life_packet_pointer = DrawEffectSpriteFrame(&pulse_of_life_spark_request, battle_frame->depths, 12, pulse_of_life_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame / 2 >= pulse_of_life_spark_animation.frames) {
            spark->state = -1;
        } else {
            spark->place.vx += spark->stepX;
            spark->place.vy += spark->stepY;
            spark->place.vz += spark->stepZ;
            spark->stepX = spark->stepX * 3 >> 2;
            spark->stepY = (spark->stepY * 7 >> 3) + 30;
            spark->stepZ = spark->stepZ * 3 >> 2;
        }
    }
}

/*
 * @routine m_beat 801B0778 DrawPulseOfLifeTwinkle
 * WHAT IT DOES: Draws one twinkle that stays in its place. Only the spiral of twinkles starts it, and nothing is known to reach that one.
 * HOW: One of two sprites, a new picture in every frame, until the last one has been shown.
 * Entry: nothing; the running task holds the place, the size in valueC, in stepC how much nearer it is drawn, and which sprite it is where others
 *        have their state. Exit: the packet pointer moves on.
 */
void DrawPulseOfLifeTwinkle(void)
{
    ShownEffectTask *twinkle;

    twinkle = RUNNING_TASK;
    PlaceScaledBillboard(&twinkle->place, twinkle->valueC, twinkle->stepC);
    pulse_of_life_twinkle_request.animation = twinkle->state == 0 ? &pulse_of_life_twinkle_animation : &pulse_of_life_second_twinkle_animation;
    pulse_of_life_twinkle_request.frame = twinkle->frame;
    pulse_of_life_packet_pointer = DrawEffectSpriteFrame(&pulse_of_life_twinkle_request, battle_frame->depths, 12, pulse_of_life_packet_pointer);
    if (!battle_paused) {
        twinkle->frame++;
        if (twinkle->frame >= pulse_of_life_twinkle_request.animation->frames) {
            twinkle->state = -1;
        }
    }
}

/*
 * @routine m_beat 801B0858 RunPulseOfLifeSpiral
 * WHAT IT DOES: Leaves a spiral of twinkles that goes up round a place. Nothing is known to reach it.
 * HOW: One twinkle in each of 20 frames, by turns of either kind. The angle grows by 640, the height by 40; the size is random. Nothing happens while
 *      the battle is paused.
 * Entry: nothing; the running task holds the place, the angle in stepY and the radius in stepC. Exit: nothing.
 */
void RunPulseOfLifeSpiral(void)
{
    ShownEffectTask *task;
    ShownEffectTask *twinkle;

    task = RUNNING_TASK;
    if (!battle_paused) {
        twinkle = START_TASK(DrawPulseOfLifeTwinkle);
        twinkle->state = task->frame & 1;
        twinkle->place.vx = task->place.vx + (rsin(task->stepY) * task->stepC >> 12);
        twinkle->place.vy = task->place.vy + rand() % 100 - 50;
        twinkle->place.vz = task->place.vz + (rcos(task->stepY) * task->stepC >> 12);
        twinkle->valueC = rand() % 0x1000 + 0x1000;
        twinkle->stepC = -(twinkle->valueC * 16) >> 9;
        task->place.vy -= 40;
        task->stepY += 640;
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_beat 801B09E0 RunPulseOfLifeOnTarget
 * WHAT IT DOES: Runs Pulse of Life on one target frame by frame.
 * HOW: Frame 56 starts the glow on the ground and the flakes. Frame 97 lets 20 sparks fly out of the target, up and to all sides, tells the battle of
 *      the hit and ends the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target where others have their state, its middle, and in stepC how much nearer the glow is drawn.
 * Exit: nothing.
 */
void RunPulseOfLifeOnTarget(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == GLOW_START) {
            made = START_TASK(DrawPulseOfLifeGlow);
            made->place.vx = task->place.vx;
            made->place.vy = 0;
            made->place.vz = task->place.vz;
            made->stepC = task->stepC;
        }
        if (task->frame == GLOW_START) {
            made = START_TASK(StartPulseOfLifeFlakes);
            made->state = task->state;
            made->stepC = task->stepC;
        }
        if (task->frame == SPARKS_START) {
            for (i = 0; i < 20; i++) {
                made = START_TASK(DrawPulseOfLifeSpark);
                made->place = task->place;
                pulse_of_life_spark_work->way.vx = 0;
                pulse_of_life_spark_work->way.vy = rand() & 0xFFF;
                pulse_of_life_spark_work->way.vz = -(rand() % 256 + 512);
                RotMatrixYXZ(&pulse_of_life_spark_work->way, &pulse_of_life_spark_work->matrix);
                pulse_of_life_spark_work->way.vx = rand() % 200 + 300;
                pulse_of_life_spark_work->way.vy = 0;
                pulse_of_life_spark_work->way.vz = 0;
                ApplyMatrixSV(&pulse_of_life_spark_work->matrix, &pulse_of_life_spark_work->way, (SVECTOR *)&made->stepX);
            }
            ShowTargetHit(task->state);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_beat 801B0C00 StartPulseOfLifeOnTarget
 * WHAT IT DOES: Starts Pulse of Life on one target.
 * HOW: The task takes the target's middle. The glow is drawn nearer by the size of the body.
 * Entry: the target. Exit: nothing.
 */
void StartPulseOfLifeOnTarget(s32 target)
{
    ShownEffectTask *task;

    task = START_TASK(RunPulseOfLifeOnTarget);
    task->state = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->stepC = -battleModels[target].bodyRadius;
}

/*
 * @routine m_beat 801B0CA0 PlayPulseOfLifeSounds
 * WHAT IT DOES: Plays the sounds of Pulse of Life.
 * HOW: One in frame 5 and one in frame 56, both from where the attacker stands. Then the task ends. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void PlayPulseOfLifeSounds(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 5) {
            PlayEffectSound(32, GetSoundPan(&task->place), 21);
        } else if (task->frame == GLOW_START) {
            PlayEffectSound(32, GetSoundPan(&task->place), 286);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_beat 801B0DAC StartPulseOfLife
 * WHAT IT DOES: Starts Pulse of Life.
 * HOW: Loads the textures, starts the task for the drawing memory, starts all targets in the same frame, and starts the sounds where the attacker is.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartPulseOfLife(s32 targets, s32 attacker)
{
    s32 sounds;

    EffectTexturesLoad(pulse_of_life_textures, 0, 0, 0);
    StartEffectTask(PulseOfLifePacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartPulseOfLifeOnTarget);
    sounds = StartEffectTask(PlayPulseOfLifeSounds);
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &effect_tasks[sounds].place);
}
