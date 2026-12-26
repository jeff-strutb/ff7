/* The ribbons of light that run round several targets of the spell Ice 3. */
#include "ice3.h"

#define RIBBONS 18
#define SHARDS_FRAME 20
#define SHADED_QUAD 0x3A000000          /* the code of a half clear shaded face with four corners */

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

/* A ribbon while it is drawn, in the fast RAM. A step takes three points on: the upper edge, the middle and the lower edge. */
typedef struct {
    SVECTOR turn;               /* 00 */
    SVECTOR stepTurn;           /* 08 */
    MATRIX world;               /* 10 */
    MATRIX step;                /* 30: turns the points of one step to the next */
    SVECTOR oldMiddle;          /* 50 */
    SVECTOR middle;             /* 58 */
    SVECTOR oldUpper;           /* 60 */
    SVECTOR upper;              /* 68 */
    SVECTOR oldLower;           /* 70 */
    SVECTOR lower;              /* 78 */
    CVECTOR middleEnd;              /* 80: the colours at the ends of the ribbon and half way */
    CVECTOR middleHalf;             /* 84 */
    CVECTOR edgeEnd;                /* 88 */
    CVECTOR edgeHalf;               /* 8C */
    CVECTOR middleColour;           /* 90: those of the step */
    CVECTOR edgeColour;             /* 94 */
    s32 unk98[2];               /* 98 */
    s32 depth;                  /* A0 */
    s32 unkA4;                  /* A4 */
    VECTOR turned;              /* A8 */
} RibbonWork;

#define WORD(colour) (*(u32 *)&(colour))

#define setColourWord0(p, w) (*(u32 *)&(p)->r0 = (w))
#define setColourWord1(p, w) (*(u32 *)&(p)->r1 = (w))
#define setColourWord2(p, w) (*(u32 *)&(p)->r2 = (w))
#define setColourWord3(p, w) (*(u32 *)&(p)->r3 = (w))

extern u32 ice3_ribbon_colours[];
extern RibbonStart ice3_ribbon_starts[RIBBONS];

/*
 * @routine m_brizag 801B254C RunIce3Ribbon
 * WHAT IT DOES: Draws one ribbon that runs round the targets.
 * HOW: Three points, middle and both edges, are turned from step to step, and each step is two shaded faces. The colours are taken towards those of
 *      the half way point and back. The whole ribbon comes in from black within six frames and goes back to it at the end. It gets longer
 *      with each frame; once it is as long as it may be, it moves on.
 * Entry: nothing; the running task holds all numbers of the ribbon. Exit: the packet pointer moves on.
 */
void RunIce3Ribbon(void)
{
    RibbonTask *task;
    RibbonWork *work;
    POLY_G4 *packet;
    POLY_G4 *second;
    s32 part;
    s32 length;
    s32 half;
    s32 i;

    task = RUNNING(RibbonTask);
    work = (RibbonWork *)FAST_RAM;
    packet = ice3_next_packet;
    work->turn.vx = 0;
    work->turn.vy = task->turn;
    work->turn.vz = 0;
    RotMatrix(&work->turn, &work->world);
    work->world.t[0] = ice3_targets_middle.vx;
    work->world.t[1] = task->height;
    work->world.t[2] = ice3_targets_middle.vz;
    CompMatrix(&battle_camera_matrix, &work->world, &work->world);
    work->stepTurn.vx = 0;
    work->stepTurn.vy = task->stepAngle;
    work->stepTurn.vz = 0;
    RotMatrix(&work->stepTurn, &work->step);
    work->middle.vx = task->radius;
    work->middle.vy = 0;
    work->middle.vz = 0;
    work->upper.vx = task->radius - task->slant - task->slant;
    work->upper.vy = -task->halfWidth;
    work->upper.vz = 0;
    work->lower.vx = task->radius - task->slant;
    work->lower.vy = task->halfWidth;
    work->lower.vz = 0;
    WORD(work->middleEnd) = ice3_ribbon_colours[task->colour];
    WORD(work->middleHalf) = ice3_ribbon_colours[task->colour + 1];
    WORD(work->edgeEnd) = ice3_ribbon_colours[task->colour + 2];
    WORD(work->edgeHalf) = ice3_ribbon_colours[task->colour + 3];
    if (task->frame >= task->fadeFrame) {
        part = ALL / task->fadeFrames * (task->frame - task->fadeFrame);
        SetFarColor(0, 0, 0);
        DpqColor3(&work->middleEnd, &work->middleHalf, &work->edgeEnd, part, &work->middleEnd, &work->middleHalf, &work->edgeEnd);
        DpqColor(&work->edgeHalf, part, &work->edgeHalf);
    } else if (task->frame < 6) {
        part = ALL - task->frame * 682;
        SetFarColor(0, 0, 0);
        DpqColor3(&work->middleEnd, &work->middleHalf, &work->edgeEnd, part, &work->middleEnd, &work->middleHalf, &work->edgeEnd);
        DpqColor(&work->edgeHalf, part, &work->edgeHalf);
    }
    work->middleColour = work->middleEnd;
    work->edgeColour = work->edgeEnd;
    length = task->length;
    half = length / 2;
    gte_SetTransMatrix(&work->world);
    for (i = 0; i < length; i++) {
        work->oldMiddle = work->middle;
        gte_SetRotMatrix(&work->step);
        gte_ldv0(&work->oldMiddle);
        gte_rtv0();
        second = packet + 1;
        work->oldUpper = work->upper;
        gte_stlvnl(&work->turned);
        gte_ldv0(&work->oldUpper);
        gte_rtv0();
        work->middle.vx = work->turned.vx;
        work->middle.vy = work->turned.vy;
        work->middle.vz = work->turned.vz;
        work->oldLower = work->lower;
        gte_stlvnl(&work->turned);
        gte_ldv0(&work->oldLower);
        gte_rtv0();
        work->upper.vx = work->turned.vx;
        work->upper.vy = work->turned.vy;
        work->upper.vz = work->turned.vz;
        gte_stlvnl(&work->turned);
        work->lower.vx = work->turned.vx;
        work->lower.vy = work->turned.vy;
        work->lower.vz = work->turned.vz;
        gte_SetRotMatrix(&work->world);
        gte_ldv3(&work->oldMiddle, &work->middle, &work->lower);
        gte_rtpt();
        if (i < half) {
            part = (i + 1 << 12) / half;
        } else {
            part = (length - i << 12) / half;
        }
        gte_stsxy3(&second->x0, &second->x1, &second->x3);
        gte_ldv3(&work->oldUpper, &work->upper, &work->oldLower);
        gte_rtpt();
        *(s32 *)&packet->x2 = *(s32 *)&second->x0;
        *(s32 *)&packet->x3 = *(s32 *)&second->x1;
        setPolyG4(packet);
        setPolyG4(second);
        gte_stsxy3(&packet->x0, &packet->x1, &second->x2);
        gte_avsz3();
        gte_stotz(&work->depth);
        gte_SetFarColor(work->middleHalf.r, work->middleHalf.g, work->middleHalf.b);
        gte_ldrgb(&work->middleEnd);
        gte_lddp(part);
        gte_dpcs();
        setColourWord0(packet, WORD(work->middleColour) | SHADED_QUAD);
        setColourWord2(packet, WORD(work->edgeColour));
        setColourWord0(second, WORD(work->edgeColour) | SHADED_QUAD);
        setColourWord2(second, WORD(work->middleColour));
        gte_strgb(&work->middleColour);
        gte_SetFarColor(work->edgeHalf.r, work->edgeHalf.g, work->edgeHalf.b);
        gte_ldrgb(&work->edgeEnd);
        gte_dpcs();
        setColourWord1(packet, WORD(work->middleColour));
        setColourWord3(second, WORD(work->middleColour));
        gte_strgb(&work->edgeColour);
        setColourWord3(packet, WORD(work->edgeColour));
        setColourWord1(second, WORD(work->edgeColour));
        addPrim(&battle_frame->depths[work->depth >> 2], packet);
        addPrim(&battle_frame->depths[work->depth >> 2], second);
        packet += 2;
    }
    ice3_next_packet = packet;
    if (task->frame >= task->endFrame) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->length >= task->longest) {
            task->turn += task->turnStep;
        }
        task->length += task->growth;
        task->length = task->length < 2 ? 2 : task->length > task->longest ? task->longest : task->length;
        task->frame++;
    }
}

/*
 * @routine m_brizag 801B2DF0 RunIce3Ribbons
 * WHAT IT DOES: Runs the first half of the spell at several targets: ribbons round all of them, then the shards.
 * HOW: A table gives 18 ribbons, started within the first four frames. The volleys of shards start at frame 20 in the middle of the targets. The
 *      stage goes black in the first ten frames. Ends at 50.
 * Entry: nothing; the running task holds the middle of the targets and the size. Exit: the colour and the darkness of the stage.
 */
void RunIce3Ribbons(void)
{
    Ice3Task *task;
    Ice3Task *shards;
    RibbonTask *ribbon;
    s32 i;

    if (!battle_paused) {
        task = RUNNING(Ice3Task);
        if (task->frame < 4) {
            for (i = 0; i < RIBBONS; i++) {
                if (task->frame == ice3_ribbon_starts[i].startFrame) {
                    ribbon = START(RibbonTask, RunIce3Ribbon);
                    SHAPE(*ribbon)[0] = SHAPE(ice3_ribbon_starts[i])[0];
                    SHAPE(*ribbon)[1] = SHAPE(ice3_ribbon_starts[i])[1];
                    SHAPE(*ribbon)[2] = SHAPE(ice3_ribbon_starts[i])[2];
                    SHAPE(*ribbon)[3] = SHAPE(ice3_ribbon_starts[i])[3];
                    SHAPE(*ribbon)[4] = SHAPE(ice3_ribbon_starts[i])[4];
                    SHAPE(*ribbon)[5] = SHAPE(ice3_ribbon_starts[i])[5];
                    SHAPE(*ribbon)[6] = SHAPE(ice3_ribbon_starts[i])[6];
                }
            }
        }
        if (task->frame == SHARDS_FRAME) {
            shards = START(Ice3Task, RunIce3Shards);
            shards->place = task->place;
            shards->size = task->size;
            shards->value = 1;
            shards->volley = 0;
            PlayEffectSound(40, GetTargetsSoundPan(ice3_targets), 121);
        }
        if (task->frame < 10) {
            STAGE_COLOUR.r = STAGE_COLOUR.g = STAGE_COLOUR.b = 0;
            stage_fade_level = task->frame * 204;
        } else {
            stage_fade_level = 0x800;
        }
        if (task->frame >= 50) {
            task->state = -1;
        }
        task->frame++;
    }
}
