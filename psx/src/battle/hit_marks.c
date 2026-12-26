/* The marks of blows: small bursts of moving pictures, put together by short scripts. */
#include "battle_actions.h"

#define SCRIPT_END -1
#define SCRIPT_SHARED -2                /* the list of another table stands here */
#define MARK_MIRRORED 0x100
#define PICTURE_TURNED 8                /* picture 5, turned by an eighth of a circle */
#define KEEP_PALETTE 0x8000

/* The head of an animated picture. */
typedef struct {
    s32 unk0;                           /* 0x0 */
    s32 frames;                         /* 0x4 */
} SpriteAnimation;

typedef struct {
    SpriteAnimation *animation;         /* 0x0 */
    u32 colour;                         /* 0x4 */
    u16 frame;                          /* 0x8  KEEP_PALETTE: the next value is added to the palettes */
    u16 palette;                        /* 0xA */
} SpriteFrameRequest;

/* A task that runs a mark's script. */
typedef struct {
    s16 state;                          /* 0x00  0 or MARK_MIRRORED; -1 ends the task */
    s16 frame;                          /* 0x02 */
    SVECTOR place;                      /* 0x04 */
    s8 *script;                         /* 0x0C */
    s16 unk10;                          /* 0x10 */
    s16 size;                           /* 0x12  0x1000 is 1 */
    s32 unk14;                          /* 0x14 */
    s16 nearer;                         /* 0x18 */
    s16 unk1A[3];                       /* 0x1A */
} HitMarkTask;                          /* 0x20 bytes */

/* A task that draws one picture of a mark. */
typedef struct {
    s16 state;                          /* 0x00  which picture, with MARK_MIRRORED; -1 ends the task */
    s16 frame;                          /* 0x02 */
    SVECTOR place;                      /* 0x04 */
    s16 unk0C[3];                       /* 0x0C */
    s16 size;                           /* 0x12 */
    s16 shiftX, shiftY;                 /* 0x14  how far beside the point, as seen on the screen */
    s16 nearer;                         /* 0x18 */
    s16 palette;                        /* 0x1A */
    s32 unk1C;                          /* 0x1C */
} HitMarkPart;                          /* 0x20 bytes */

extern u8 battle_paused;
extern SpriteAnimation *hit_mark_animations[];
extern s8 *hit_mark_shared_scripts[];
extern s8 *hit_mark_scripts[];
extern MATRIX hit_mark_matrix;

extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);

/*
 * @routine battle 800D4710 DrawHitMarkPart
 * WHAT IT DOES: A task that draws one picture of a mark until its last frame.
 * HOW: The picture faces the camera at the mark's point, moved beside it on the screen. Number 8 is number 5 turned.
 *      A mirrored mark changes the sign of the matrix's first row.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void DrawHitMarkPart(void)
{
    HitMarkPart *part;
    SpriteFrameRequest *request;
    MATRIX *m;

    part = (HitMarkPart *)&drawTasks[currentDrawTask];
    request = (SpriteFrameRequest *)0x1F800000;
    request->frame = part->frame | KEEP_PALETTE;
    request->palette = part->palette;
    hit_mark_matrix.m[0][0] = hit_mark_matrix.m[1][1] = hit_mark_matrix.m[2][2] = part->size;
    request->colour = 0x2C808080;
    if ((part->state & 0xFF) != PICTURE_TURNED) {
        request->animation = hit_mark_animations[part->state & 0xFF];
        m = &hit_mark_matrix;
    } else {
        request->animation = hit_mark_animations[5];
        m = (MATRIX *)0x1F80000C;
        *m = hit_mark_matrix;
        RotMatrixZ(512, m);
    }
    if (part->state & MARK_MIRRORED) {
        m->m[0][0] = -m->m[0][0];
        m->m[0][1] = -m->m[0][1];
        m->m[0][2] = -m->m[0][2];
    }
    PlaceBillboard(&part->place, part->nearer, m);
    m->t[0] += part->shiftX;
    m->t[1] += part->shiftY;
    SetRotMatrix(m);
    SetTransMatrix(m);
    battle_packet_pointer = DrawEffectSpriteFrame(request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        part->frame++;
        if (part->frame >= request->animation->frames) {
            part->state = -1;
        }
    }
}

/*
 * @routine battle 800D491C StartHitMarkPart
 * WHAT IT DOES: Starts one picture of a mark.
 * HOW: The script gives five bytes: the picture's number and 1, its place beside the point in x and y, its size and
 *      its palette. Places and size count by the size of the mark; a mirrored mark has x the other way.
 * Entry: the five bytes, the point, the mark. Exit: nothing.
 */
void StartHitMarkPart(s8 *script, SVECTOR *place, HitMarkTask *mark)
{
    HitMarkPart *part;
    s32 size;

    part = (HitMarkPart *)&drawTasks[StartDrawTask(DrawHitMarkPart)];
    part->place = *place;
    part->state = (*script++ - 1) | mark->state;
    if (mark->state & MARK_MIRRORED) {
        part->shiftX = -(*script++ << 3) * mark->size >> 12;
    } else {
        part->shiftX = (*script++ << 3) * mark->size >> 12;
    }
    part->shiftY = (*script++ << 3) * mark->size >> 12;
    part->nearer = mark->nearer;
    size = (*script++ << 8) * mark->size >> 12;
    if (size > 0x7FFF) {
        size = 0x7FFF;
    }
    part->size = size;
    part->palette = *script++ << 6;
}

/*
 * @routine battle 800D4A64 RunHitMark
 * WHAT IT DOES: A task that runs the script of a mark: starts each picture when its time has come.
 * HOW: An entry has its time and the five bytes of StartHitMarkPart. The mark -2 in place of them stands for a list that
 *      several scripts share; its times count from the entry's. The task ends when no entry lies ahead.
 * Entry: nothing. Exit: nothing. The list of draw tasks calls it.
 */
void RunHitMark(void)
{
    HitMarkTask *mark;
    s8 *script;
    s8 *shared;
    s8 time;
    s8 later;
    s32 more;

    mark = (HitMarkTask *)&drawTasks[currentDrawTask];
    if (battle_paused) {
        return;
    }
    more = 0;
    script = mark->script;
    while ((time = *script++) != SCRIPT_END) {
        if (*script != SCRIPT_SHARED) {
            if (time == mark->frame) {
                StartHitMarkPart(script, &mark->place, mark);
            } else if (time > mark->frame) {
                more = 1;
            }
            script += 5;
        } else {
            shared = hit_mark_shared_scripts[script[1]];
            script += 2;
            while ((later = *shared++) != SCRIPT_END) {
                if (time + later == mark->frame) {
                    StartHitMarkPart(shared, &mark->place, mark);
                } else if (time + later > mark->frame) {
                    more = 1;
                }
                shared += 5;
            }
        }
    }
    if (!more) {
        mark->state = -1;
    }
    mark->frame++;
}

/*
 * @routine battle 800D4C08 StartHitMarkScript
 * WHAT IT DOES: Starts the script of a mark at a point.
 * HOW: The low byte of the number chooses the script; the bit above it mirrors the mark.
 * Entry: the point, the number, the size, how far to move the pictures (less than 0 is nearer). Exit: nothing.
 */
void StartHitMarkScript(SVECTOR *place, s32 number, s32 size, s32 nearer)
{
    HitMarkTask *mark;

    mark = (HitMarkTask *)&drawTasks[StartDrawTask(RunHitMark)];
    mark->state = number & 0xFF00;
    mark->script = hit_mark_scripts[number & 0xFF];
    mark->place = *place;
    mark->size = size;
    mark->nearer = nearer;
}

/*
 * @routine battle 800D4CBC StartHitMarkScaled
 * WHAT IT DOES: Starts a mark of a given size on a unit.
 * HOW: It stands at the middle of the unit's body, nearer to the camera by the body's radius.
 * Entry: the unit, the number of the mark, the size. Exit: nothing.
 */
void StartHitMarkScaled(s32 unit, s32 number, s32 size)
{
    SVECTOR place;

    GetActorBonePosition(unit, battleModels[unit].bones[0], &place);
    StartHitMarkScript(&place, number, size, -battleModels[unit].bodyRadius);
}

/*
 * @routine battle 800D4D4C StartHitMark
 * WHAT IT DOES: Starts a mark on a unit.
 * HOW: In its full size.
 * Entry: the unit, the number of the mark. Exit: nothing.
 */
void StartHitMark(s32 unit, s32 number)
{
    StartHitMarkScaled(unit, number, 0x1000);
}

/*
 * @routine battle 800D4D6C StartHitMarkAt
 * WHAT IT DOES: Starts a mark at a point.
 * HOW: In its full size.
 * Entry: the point, the number of the mark, how far to move it. Exit: nothing.
 */
void StartHitMarkAt(SVECTOR *place, s32 number, s32 nearer)
{
    StartHitMarkScript(place, number, 0x1000, nearer);
}
