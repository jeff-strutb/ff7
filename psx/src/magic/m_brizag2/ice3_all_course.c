/* The course of the spell Ice 3 on all targets, and its start. */
#include "ice3_all.h"

#define RIBBONS 18
#define TARGETS 10

/* The frames of the course. */
#define GROUND_FRAME 18
#define SHARDS_FRAME 20
#define LIGHTS_FRAME 28
#define BLOCK_FRAME 52
#define SMOKE_FRAME 53
#define WAVE_FRAME 54
#define BRIGHTEN_FRAME 60
#define HIT_FRAME 62
#define END_FRAME 70

#define DARK 0x800                      /* how far the stage is faded for most of the spell */

/* When a ribbon starts and what its task gets from the height on. */
typedef struct {
    s16 startFrame;             /* 00 */
    s16 unk02;                  /* 02 */
    s16 height;                 /* 04 */
    s16 turn;                   /* 06 */
    s16 turnStep;               /* 08 */
    s16 length;                 /* 0A */
    s16 growth;                 /* 0C */
    s16 longest;                /* 0E */
    s16 stepAngle;              /* 10 */
    s16 endFrame;               /* 12 */
    s16 fadeFrame;              /* 14 */
    s16 fadeFrames;             /* 16 */
    s16 radius;                 /* 18 */
    s16 halfWidth;              /* 1A */
    s16 slant;                  /* 1C */
    s16 colour;                 /* 1E */
} RibbonStart;

/* The numbers from the height on as words, two in each. */
#define SHAPE(record) ((s32 *)&(record).height)

/* What the stage fades to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all the way */
} StageFade;

#define STAGE_FADE (*(StageFade *)&stage_colour_red)

#define ICE_WORK ((IceWork *)FAST_RAM)

extern u8 ice3_all_textures[];
extern RibbonStart ice3_all_ribbon_starts[RIBBONS];
extern MovingEffectTask *ice3_all_packet_task;
extern s32 ice3_all_cleared_at_start;

extern void SwitchIce3AllPacketBuffer(void);

/*
 * @routine m_brizag2 801B5258 RunIce3All
 * WHAT IT DOES: Runs the spell: ribbons round the targets, ice over the ground, shards, the line of lights, the block, its smoke and its wave.
 * HOW: A table gives 18 ribbons, started within the first four frames. The other parts start at their own frames in the middle of the targets. At 28
 *      the pieces of the block and of the ice on the ground are made ready: they fly away from a point below them. The stage goes black in the first
 *      ten frames and comes back from 60 on. The battle is told of every hit at 62. Ends at 70.
 * Entry: nothing; the running task holds the middle of the targets and the size. Exit: the colour and the darkness of the stage.
 */
void RunIce3All(void)
{
    Ice3Task *task;
    Ice3Task *part;
    RibbonTask *ribbon;
    s32 i;
    s32 level;

    if (!battle_paused) {
        task = RUNNING(Ice3Task);
        if (task->frame < 4) {
            for (i = 0; i < RIBBONS; i++) {
                if (task->frame == ice3_all_ribbon_starts[i].startFrame) {
                    ribbon = START(RibbonTask, RunIce3AllRibbon);
                    SHAPE(*ribbon)[0] = SHAPE(ice3_all_ribbon_starts[i])[0];
                    SHAPE(*ribbon)[1] = SHAPE(ice3_all_ribbon_starts[i])[1];
                    SHAPE(*ribbon)[2] = SHAPE(ice3_all_ribbon_starts[i])[2];
                    SHAPE(*ribbon)[3] = SHAPE(ice3_all_ribbon_starts[i])[3];
                    SHAPE(*ribbon)[4] = SHAPE(ice3_all_ribbon_starts[i])[4];
                    SHAPE(*ribbon)[5] = SHAPE(ice3_all_ribbon_starts[i])[5];
                    SHAPE(*ribbon)[6] = SHAPE(ice3_all_ribbon_starts[i])[6];
                }
            }
        }
        if (task->frame == SHARDS_FRAME) {
            part = START(Ice3Task, RunIce3AllShards);
            part->place = task->place;
            part->size = task->size;
            part->volley = 0;
        }
        if (task->frame == GROUND_FRAME) {
            part = START(Ice3Task, RunIce3AllGroundIce);
            part->place = task->place;
            part->place.vy = 0;
            part->size = 0;
            part->growth = (task->size << 12) / (550 * 18);
            PlayEffectSound(40, GetTargetsSoundPan(ice3_all_targets), 479);
        }
        if (task->frame == LIGHTS_FRAME) {
            START(Ice3Task, RunIce3AllLightLine)->place = task->place;
            ICE_WORK->model = ice3_all_block_model;
            ICE_WORK->pieces = ice3_all_block_pieces;
            ICE_WORK->source.vx = 0;
            ICE_WORK->source.vy = 900;
            ICE_WORK->source.vz = 0;
            SetUpIce3AllPieces(ICE_WORK);
            ICE_WORK->model = ice3_all_ground_model;
            ICE_WORK->pieces = ice3_all_ground_pieces;
            ICE_WORK->source.vx = 0;
            ICE_WORK->source.vy = 300;
            ICE_WORK->source.vz = 0;
            SetUpIce3AllPieces(ICE_WORK);
        }
        if (task->frame == BLOCK_FRAME) {
            part = START(Ice3Task, RunIce3AllBlock);
            part->place = task->place;
            part->place.vy -= 350;
            part->size = (task->size << 12) / 1100;
            part->distance = -6000;
            part->speed = 3000;
        }
        if (task->frame == WAVE_FRAME) {
            part = START(Ice3Task, RunIce3AllWave);
            part->place = task->place;
            part->place.vy = 0;
            part->size = 0;
            part->growth = (task->size << 12) / (1200 * 3);
        }
        if (task->frame == SMOKE_FRAME) {
            part = START(Ice3Task, RunIce3AllSmoke);
            part->place = task->place;
            part->size = task->size;
        }
        if (task->frame < 10) {
            STAGE_FADE.red = STAGE_FADE.green = STAGE_FADE.blue = 0;
            level = task->frame * 204;
        } else if (task->frame >= BRIGHTEN_FRAME) {
            level = DARK - (task->frame - BRIGHTEN_FRAME) * 204;
        } else {
            level = DARK;
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < TARGETS; i++) {
                if (1 << i & ice3_all_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= END_FRAME) {
            level = 0;
            task->state = -1;
        }
        STAGE_FADE.level = level;
        task->frame++;
    }
}

/*
 * @routine m_brizag2 801B57EC SetUpIce3All
 * WHAT IT DOES: Finds the middle of the targets and starts the course.
 * HOW: It runs for one frame. The height and the size are always the same. The sound comes from the targets' side of the picture.
 * Entry: nothing. Exit: the middle of the targets in the effect's globals.
 */
void SetUpIce3All(void)
{
    Ice3Task *task;

    task = RUNNING(Ice3Task);
    task->state = -1;
    task = START(Ice3Task, RunIce3All);
    GetTargetsCentre(ice3_all_targets, &task->place);
    task->place.vy = -0x600;
    task->size = 0x900;
    ice3_all_targets_middle = task->place;
    PlayEffectSound(41, GetTargetsSoundPan(ice3_all_targets), 163);
}

/*
 * @routine m_brizag2 801B58B4 StartIce3AllTasks
 * WHAT IT DOES: Starts the spell.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that finds the middle of the targets.
 * Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
 */
void StartIce3AllTasks(s32 targets)
{
    ice3_all_packet_task = &effect_tasks[StartEffectTask(SwitchIce3AllPacketBuffer)];
    EffectTexturesLoad(ice3_all_textures, 0, 0, 0);
    StartEffectTask(SetUpIce3All);
    ice3_all_targets = targets;
    ice3_all_cleared_at_start = 0;
}
