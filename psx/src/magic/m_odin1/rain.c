/* The rain of Odin's lance. */
#include "lance.h"

#define DROPS 360

/* Working memory for a drop, in the fast RAM. */
typedef struct {
    SVECTOR place;              /* 00 */
    u8 unk08[0x20];             /* 08 */
    s32 depth;                  /* 28 */
    s32 cue;                    /* 2C */
    s32 flag;                   /* 30 */
} DropWork;

extern DropWork *odin_lance_rain_work;
extern s32 odin_lance_next_drop;
extern LancePuff odin_lance_rain_drops[DROPS];

/*
 * @routine m_odin1 801B2A60 DrawOdinLanceRainDrop
 * WHAT IT DOES: Draws one drop of the rain and lets it fall on.
 * HOW: A line from where the drop is to where it will be next, black at its end and grey at its beginning. It ends at the ground.
 * Entry: the drop. Exit: the packet pointer moves on.
 */
void DrawOdinLanceRainDrop(LancePuff *drop)
{
    LINE_G2 *line;

    odin_lance_rain_work->place.vx = drop->place.vx + drop->step.vx;
    odin_lance_rain_work->place.vy = drop->place.vy + drop->step.vy;
    odin_lance_rain_work->place.vz = drop->place.vz + drop->step.vz;
    if (odin_lance_rain_work->place.vy > 0) {
        drop->state = -1;
    } else {
        SetRotMatrix(&odin_lance_view_matrix);
        SetTransMatrix(&odin_lance_view_matrix);
        line = battle_packet_pointer;
        odin_lance_rain_work->depth = RotTransPers3(&drop->place, &odin_lance_rain_work->place, &odin_lance_rain_work->place, (u32 *)&line->x0, (u32 *)&line->x1,
                                          (u32 *)&line->x1, &odin_lance_rain_work->cue, &odin_lance_rain_work->flag);
        if (!(odin_lance_rain_work->flag & TOO_FAR_OUT)) {
            line->tag = 0x04000000;
            setColour0(line, 0x52000000);
            setColour1(line, 0x808080);
            AddPrim(&battle_frame->depths[odin_lance_rain_work->depth >> 2], line);
            battle_packet_pointer = line + 1;
        }
        if (!battle_paused) {
            drop->place.vy = odin_lance_rain_work->place.vy;
            drop->place.vx = odin_lance_rain_work->place.vx;
            drop->place.vz = odin_lance_rain_work->place.vz;
        }
    }
}

/*
 * @routine m_odin1 801B2BE0 RunOdinLanceRain
 * WHAT IT DOES: A task that lets it rain for 245 frames.
 * HOW: How many drops begin in a frame is counted in parts of 256: half a drop for 110 frames, more and more over the next 15, then fifteen.
 *      The part that is not a whole drop is added up by the frame. A new drop takes the place of the oldest one.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunOdinLanceRain(void)
{
    MovingEffectTask *task;
    LancePuff *drop;
    s32 amount;
    s32 frame;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            for (i = 0; i < DROPS; i++) {
                odin_lance_rain_drops[i].state = -1;
            }
        }
        frame = task->frame;
        if (frame < 110) {
            amount = 0x80;
        } else {
            frame -= 110;
            if (frame < 15) {
                part = (frame << 12) / 15;
                amount = (part * 0xE80 >> 12) + 0x80;
            } else {
                frame -= 15;
                if (frame < 120) {
                    amount = 0xF00;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        amount = (amount * task->frame & 0xFF) + amount;
        while (amount >= 0x100) {
            drop = &odin_lance_rain_drops[odin_lance_next_drop];
            odin_lance_next_drop = (odin_lance_next_drop + 1) % DROPS;
            drop->state = 0;
            drop->frame = 0;
            drop->place.vx = rand() % 9000 - 4500;
            drop->place.vy = rand() % 500 - 5000;
            drop->place.vz = rand() % 5000;
            drop->step.vx = 0;
            drop->step.vy = 500;
            drop->step.vz = -50;
            amount -= 0x100;
        }
        task->frame++;
    }
    for (i = 0; i < DROPS; i++) {
        if (odin_lance_rain_drops[i].state != -1) {
            DrawOdinLanceRainDrop(&odin_lance_rain_drops[i]);
        }
    }
}
