/* The bolts of the spell Demi3: dark streaks that shoot from all sides into the ball. */
#include "demi.h"

#define BOLTS 20

/* A bolt lies flat before the camera, with the target's middle as its origin. */
typedef struct {
    s16 state;                  /* 00: -1 while the place is free */
    s16 frame;                  /* 02 */
    SVECTOR start;              /* 04: its outer end */
    SVECTOR end;                /* 0C: its inner end */
    SVECTOR sideA;              /* 14: from the inner end on the screen to one of the corners beside it */
    SVECTOR sideB;              /* 1C */
} DemiBolt;

extern DemiBolt demi_3_bolts[BOLTS];
extern POLY_G4 *demi_3_packet_pointer;

/*
 * @routine m_graviga1 801B07D8 DrawDemi3Bolt
 * WHAT IT DOES: Draws one bolt.
 * HOW: A four-sided face with one corner at the outer end, two beside the inner end and one at the inner end itself, the only one that is not
 *      black. In two frames the inner end shoots out of the outer one, in the next two the outer end follows it. Then the place is free again.
 * Entry: the bolt. Exit: the packet pointer moves on.
 */
void DrawDemi3Bolt(DemiBolt *bolt)
{
    SVECTOR *start;
    SVECTOR *end;
    SVECTOR *way;
    POLY_G4 *packet;
    s32 frame;
    s32 depth;
    s32 cue;
    s32 flag;

    start = (SVECTOR *)FAST_RAM;
    end = start + 1;
    way = end + 1;
    way->vx = (end->vx = bolt->end.vx) - (start->vx = bolt->start.vx);
    way->vy = (end->vy = bolt->end.vy) - (start->vy = bolt->start.vy);
    start->vz = 0;
    end->vz = 0;
    way->vz = 0;
    frame = bolt->frame;
    if (frame < 2) {
        end->vx = start->vx + way->vx * frame / 2;
        end->vy = start->vy + way->vy * frame / 2;
    } else {
        frame -= 2;
        if (frame < 2) {
            start->vx += way->vx * frame / 2;
            start->vy += way->vy * frame / 2;
        } else {
            bolt->state = -1;
            return;
        }
    }
    packet = demi_3_packet_pointer;
    depth = RotTransPers3(start, start + 1, start + 1, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x2, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        packet->tag = 0x08000000;
        setColour2(packet, 0x3A606060);
        setColour0(packet, setColour1(packet, setColour3(packet, 0x3A000000)));
        packet->x0 = packet->x2 + bolt->sideA.vx;
        packet->y0 = packet->y2 + bolt->sideA.vy;
        packet->x3 = packet->x2 + bolt->sideB.vx;
        packet->y3 = packet->y2 + bolt->sideB.vy;
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        demi_3_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        bolt->frame++;
    }
}

/*
 * @routine m_graviga1 801B0A34 DrawDemi3Bolts
 * WHAT IT DOES: Draws all bolts there are.
 * HOW: Goes through the 20 places.
 * Entry: nothing. Exit: how many there were.
 */
s32 DrawDemi3Bolts(void)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < BOLTS; i++) {
        if (demi_3_bolts[i].state != -1) {
            DrawDemi3Bolt(&demi_3_bolts[i]);
            count++;
        }
    }
    return count;
}

/*
 * @routine m_graviga1 801B0AC8 RunDemi3Bolts
 * WHAT IT DOES: Sends out the bolts and draws them.
 * HOW: In the first 40 frames five new bolts take free places. Each points at the middle from a chance side; its inner end is 500 to 1999 away and
 *      its outer end 1000 to 1999 further. The two corners beside the inner end lie at right angles to each other. The bolts are
 *      drawn in the plane that faces the camera, between two changes of the texture page: they take their light away from the picture, what
 *      comes after them adds again. A packet that is put in later is drawn earlier, so the change for the bolts stands last here. The task
 *      ends when no bolt is left.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void RunDemi3Bolts(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;
    VECTOR *across;
    SVECTOR *unit;
    s32 near;
    s32 length;
    s32 far;
    s32 angle;
    s32 sine;
    s32 cosine;
    s32 n;
    s32 i;

    task = RUNNING_DEMI_TASK;
    across = (VECTOR *)FAST_RAM;
    unit = (SVECTOR *)(across + 1);
    if (!battle_paused) {
        if (task->frame < 40) {
            for (n = 0; n < 5; n++) {
                for (i = 0; i < BOLTS; i++) {
                    if (demi_3_bolts[i].state == -1) {
                        demi_3_bolts[i].frame = 0;
                        demi_3_bolts[i].state = 0;
                        near = rand() % 1500 + 500;
                        length = rand() % 1000 + 1000;
                        far = near + length;
                        angle = rand() & 0xFFF;
                        sine = rsin(angle);
                        cosine = rcos(angle);
                        demi_3_bolts[i].start.vx = far * sine >> 12;
                        demi_3_bolts[i].start.vy = far * cosine >> 12;
                        demi_3_bolts[i].end.vx = near * sine >> 12;
                        demi_3_bolts[i].end.vy = near * cosine >> 12;
                        across->vx = demi_3_bolts[i].end.vy - demi_3_bolts[i].start.vy;
                        across->vy = demi_3_bolts[i].start.vx - demi_3_bolts[i].end.vx;
                        across->vz = 0;
                        VectorNormalS(across, unit);
                        demi_3_bolts[i].sideA.vx = unit->vx + unit->vy >> 12;
                        demi_3_bolts[i].sideA.vy = unit->vy - unit->vx >> 12;
                        demi_3_bolts[i].sideB.vx = -unit->vx + unit->vy >> 12;
                        demi_3_bolts[i].sideB.vy = -unit->vy - unit->vx >> 12;
                        break;
                    }
                }
            }
        }
        task->frame++;
    }
    matrix = PlaceScaledBillboard(&task->place, 0x1000, 0);
    ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
    if (!DrawDemi3Bolts()) {
        task->state = -1;
    }
    ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_TAKES_AWAY);
}
