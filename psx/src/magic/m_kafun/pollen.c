/* The attack Kafun: grains of pollen that fly in a whirl from the attacker to the target. */
#include "../m_jibaku2/attack_calls.h"

#define GRAINS 200
#define NEW_IN_A_FRAME 8
#define LONGEST_AGE 25

/* One grain, placed round the middle of the stream. */
typedef struct {
    s16 used;                   /* 00 */
    s16 distance;               /* 02 */
    s16 angle;                  /* 04 */
    s16 age;                    /* 06 */
} PollenGrain;

extern u8 kahun_textures[];
extern s16 kahun_attacker_part;
extern TintedSpriteRequest kahun_haze_request;
extern PollenGrain kahun_grains[];
extern void *kahun_packet_pointer;

extern void SetTile1(TILE_1 *packet);

/* The start of the task for the drawing memory, behind the matrix that lies before it. */
extern void KahunPacketBufferTask(void);
extern void DrawKahunPuff(void);
extern PollenGrain *TakeKahunGrain(void);
extern void DrawKahunCone(void);

/*
 * @routine m_kafun 801B0148 DrawKahunHaze
 * WHAT IT DOES: Draws the haze in front of the camera.
 * HOW: One large sprite whose place counts from the camera and moves a little each frame. It gets lighter in the first eight of its 45 frames and
 *      darker in the last ones.
 * Entry: nothing; the running task holds place, size (valueD), step (valueC) and light (stepC). Exit: the packet pointer moves on.
 */
void DrawKahunHaze(void)
{
    VECTOR scale;
    MATRIX matrix = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    kahun_haze_request.colour.r = kahun_haze_request.colour.g = kahun_haze_request.colour.b = task->stepC * 12;
    kahun_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kahun_haze_request, battle_frame->depths, 12, kahun_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->valueC;
        task->place.vy += task->valueC;
        if (task->frame < 8) {
            task->stepC++;
        }
        if (task->frame > 37) {
            task->stepC--;
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kafun 801B0388 DrawKahunGrains
 * WHAT IT DOES: Draws all grains of the stream, each as one yellow dot.
 * HOW: A grain gets farther from the middle as it gets older, and with the stream's own width. Its angle and distance give a place that is turned
 *      the way the stream goes; to it comes the stream's start and its step for each frame of the grain's age. After frame 16 it gets darker.
 * Entry: the stream's task. Exit: the packet pointer moves on.
 */
void DrawKahunGrains(MovingEffectTask *stream)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    s32 cue;
    TILE_1 *packet;
    s32 depth;
    s16 light;
    s16 i;

    turn.vx = turn.vz = 0;
    turn.vy = stream->valueC;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < GRAINS; i++) {
        if (kahun_grains[i].used) {
            place.vx = rcos(kahun_grains[i].angle) * kahun_grains[i].distance * kahun_grains[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vy = rsin(kahun_grains[i].angle) * kahun_grains[i].distance * kahun_grains[i].age / 20 * (stream->stepD + 0x100) >> 20;
            place.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&place, &place, &flag);
            place.vx += stream->place.vx + stream->step.vx * kahun_grains[i].age;
            place.vy += stream->place.vy + stream->step.vy * kahun_grains[i].age;
            place.vz += stream->place.vz + stream->step.vz * kahun_grains[i].age;
            SetRotMatrix(&battle_camera_matrix);
            SetTransMatrix(&battle_camera_matrix);
            packet = kahun_packet_pointer;
            SetTile1(packet);
            packet->code = 0x6A;
            depth = RotTransPers(&place, (u32 *)&packet->x0, &cue, &flag);
            light = kahun_grains[i].age < 17 ? 8 : LONGEST_AGE - kahun_grains[i].age;
            packet->r0 = light * 104 >> 3;
            packet->g0 = light * 104 >> 3;
            packet->b0 = 0;
            AddPrim(&battle_frame->depths[depth >> 2], packet);
            kahun_packet_pointer = packet + 1;
        }
    }
}

/*
 * @routine m_kafun 801B06E4 RunKahunGrains
 * WHAT IT DOES: Runs the grains of the stream: draws them, starts new ones and ends old ones.
 * HOW: Eight new ones in each of the frames 1 to 24, at random angles and distances. All turn round the middle by the same angle. When the last one
 *      has ended, so does the task.
 * Entry: nothing; the running task is the stream. Exit: the table of grains is brought up to date.
 */
void RunKahunGrains(void)
{
    MovingEffectTask *task;
    PollenGrain *grain;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawKahunGrains(task);
    if (!battle_paused) {
        task->stepD += 8;
        if (task->frame > 0 && task->frame < 25) {
            for (i = 0; i < NEW_IN_A_FRAME; i++) {
                grain = TakeKahunGrain();
                if (grain) {
                    grain->distance = rand() % 512;
                    grain->angle = rand() & 0xFFF;
                }
            }
        }
        i = 0;
        for (alive = 0; i < GRAINS; i++) {
            if (kahun_grains[i].used) {
                alive++;
                kahun_grains[i].angle -= 0x80;
                if (++kahun_grains[i].age == LONGEST_AGE) {
                    kahun_grains[i].used = 0;
                }
            }
        }
        task->frame++;
        if (task->frame > 25 && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kafun 801B0A64 RunKahun
 * WHAT IT DOES: Runs the pollen against one target.
 * HOW: The first frame starts the stream and its swirl, turned to the target and as long as the way there, and the haze. The frames 33 to 43 start
 *      two sprites each at random places round the target. The hit comes in frame 40, and frame 50 is the end.
 * Entry: nothing; the running task holds the start in place and the target's middle in step. Exit: nothing.
 */
void RunKahun(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 length;
    s16 turn;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            turn = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            started = &effect_tasks[StartEffectTask(RunKahunGrains)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 20;
            started->step.vy = 0;
            started->step.vz = (task->step.vz - task->place.vz) / 20;
            started->valueC = turn;
            started->stepD = 0;
            started = &effect_tasks[StartEffectTask(DrawKahunCone)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vz = 0x400;
            started->step.vy = turn - 0x400;
            way.vx = task->step.vx - task->place.vx;
            way.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vz * way.vz);
            started->valueD = length * 0x1500 / 0xAF0;
            started->stepD = 0;
        }
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawKahunHaze)];
            started->place.vx = 0;
            started->place.vy = -100;
            started->place.vz = 2000;
            started->valueD = 0xF00;
            started->valueC = 6;
            started->stepC = 0;
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 32 && task->frame < 44) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawKahunPuff)];
                started->place.vx = task->step.vx + rand() % 1400 - 700;
                started->place.vy = task->step.vy + rand() % 1400 - 700;
                started->place.vz = task->step.vz + rand() % 1400 - 700;
            }
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kafun 801B0E14 StartKahunOnTarget
 * WHAT IT DOES: Starts the pollen against one target.
 * HOW: It comes from one of the attacker's parts, chosen by the entry that started the attack. All grains are freed.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKahunOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[StartEffectTask(RunKahun)];
    GetActorBonePosition(attacker, actor_part_numbers[attacker].parts[kahun_attacker_part], &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    for (i = 0; i < GRAINS; i++) {
        kahun_grains[i].used = 0;
    }
}

/*
 * @routine m_kafun 801B0F18 StartKahunTargets
 * WHAT IT DOES: Starts the pollen from the part of the attacker that is set at first.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound. Nothing is known to call it directly.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKahunTargets(s32 targets, s32 attacker)
{
    StartEffectTask(KahunPacketBufferTask);
    EffectTexturesLoad(kahun_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKahunOnTarget);
    PlayBattleSoundAtActor(105, attacker, 64);
}

/*
 * @routine m_kafun 801B0F94 StartKahunTargetsPart9
 * WHAT IT DOES: Starts the pollen from the tenth part in the attacker's list.
 * HOW: As StartKahunTargets, but sets the part's number at the end. Nothing is known to call it directly.
 * Entry: the targets as bits, the attacker's number. Exit: the part the pollen comes from is set.
 */
void StartKahunTargetsPart9(s32 targets, s32 attacker)
{
    StartEffectTask(KahunPacketBufferTask);
    EffectTexturesLoad(kahun_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKahunOnTarget);
    PlayBattleSoundAtActor(105, attacker, 64);
    kahun_attacker_part = 9;
}
