/* The ribbons of light that run round the targets of the spell Ice 3 on all targets. */
#include "ice3_all.h"

/* Sets the far colour from three numbers. */
#define gte_SetFarColor(r, g, b) __asm__ volatile("sll $12,%0,4;sll $13,%1,4;sll $14,%2,4;ctc2 $12,$21;ctc2 $13,$22;ctc2 $14,$23" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")

#define SHADED_QUAD 0x3A000000          /* the code of a half clear shaded face with four corners */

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
    CVECTOR middleEnd;          /* 80: the colours at the ends of the ribbon and half way */
    CVECTOR middleHalf;         /* 84 */
    CVECTOR edgeEnd;            /* 88 */
    CVECTOR edgeHalf;           /* 8C */
    CVECTOR middleColour;       /* 90: those of the step */
    CVECTOR edgeColour;         /* 94 */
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

extern u32 ice3_all_ribbon_colours[];
extern u16 model_faces_read;
extern u16 model_faces_drawn;

/*
 * @routine m_brizag2 801B498C RunIce3AllRibbon
 * WHAT IT DOES: Draws one ribbon that runs round the targets.
 * HOW: Three points, middle and both edges, are turned from step to step, and each step is two shaded faces. The colours are taken towards those of
 *      the half way point and back. The whole ribbon comes in from black within six frames and goes back to it at the end. It gets longer
 *      with each frame; once it is as long as it may be, it moves on. Its faces count as faces of models read and drawn.
 * Entry: nothing; the running task holds all numbers of the ribbon. Exit: the packet pointer moves on.
 */
void RunIce3AllRibbon(void)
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
    packet = ice3_all_next_packet;
    work->turn.vx = 0;
    work->turn.vy = task->turn;
    work->turn.vz = 0;
    RotMatrix(&work->turn, &work->world);
    work->world.t[0] = ice3_all_targets_middle.vx;
    work->world.t[1] = task->height;
    work->world.t[2] = ice3_all_targets_middle.vz;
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
    WORD(work->middleEnd) = ice3_all_ribbon_colours[task->colour];
    WORD(work->middleHalf) = ice3_all_ribbon_colours[task->colour + 1];
    WORD(work->edgeEnd) = ice3_all_ribbon_colours[task->colour + 2];
    WORD(work->edgeHalf) = ice3_all_ribbon_colours[task->colour + 3];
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
        model_faces_read += 2;
        model_faces_drawn += 2;
        addPrim(&battle_frame->depths[work->depth >> 2], second);
        packet += 2;
    }
    ice3_all_next_packet = packet;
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
