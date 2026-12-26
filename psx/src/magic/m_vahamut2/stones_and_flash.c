/* What happens when the breath of the summon Neo Bahamut strikes: stones that are blown to its mouth, the flash, and stones that fall on the
 * ground. */
#include "neo_bahamut.h"

/* The turn and the size of the blown stones. All of them use the same one. */
typedef struct {
    SVECTOR turn;               /* 00 */
    s16 unk08[4];               /* 08 */
    s16 size;                   /* 10 */
    s16 unk12;                  /* 12 */
} StoneShape;

typedef struct {
    s16 kind;                   /* 00: which of the three models; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    SVECTOR push;               /* 14: added to the step in each frame */
    StoneShape *shape;          /* 1C */
} BlownStone;

extern ModelDrawRequest blown_stone_request;
extern ModelWork *blown_stone_work;
extern StoneShape *blown_stone_shape;
extern VECTOR *blown_stone_way;
extern ModelDrawRequest neo_bahamut_blast_flash_request;
extern SVECTOR blast_flash_place;
extern ModelDrawRequest falling_stone_request;
extern ModelWork *falling_stone_work;

/*
 * @routine m_vahamut2 801B606C RunNeoBahamutBlownStone
 * WHAT IT DOES: Draws one stone that is pulled to the summon's mouth and blown back.
 * HOW: It lives for 30 frames and fades out in the last ten. A push against its way is added to its step in each frame, and the step itself gets a
 *      32nd less. All stones have one turn and one size between them, which each of them turns further.
 * Entry: nothing; the running task holds place, step, push and shape. Exit: the packet pointer moves on.
 */
void RunNeoBahamutBlownStone(void)
{
    BlownStone *stone;
    s32 frame;
    s32 done;

    stone = (BlownStone *)&effect_tasks[current_effect_task];
    frame = stone->frame;
    if (frame < 20) {
        blown_stone_request.fade = 0;
    } else {
        frame -= 20;
        if (frame < 10) {
            done = (frame << 12) / 10;
            blown_stone_request.fade = done;
        } else {
            stone->kind = -1;
            return;
        }
    }
    RotMatrixYXZ(&stone->shape->turn, &blown_stone_work->matrix);
    blown_stone_work->matrix.t[0] = stone->place.vx;
    blown_stone_work->matrix.t[1] = stone->place.vy;
    blown_stone_work->matrix.t[2] = stone->place.vz;
    blown_stone_work->scale.vx = blown_stone_work->scale.vy = blown_stone_work->scale.vz = stone->shape->size;
    ScaleMatrix(&blown_stone_work->matrix, &blown_stone_work->scale);
    CompMatrix(&neo_bahamut_view, &blown_stone_work->matrix, &blown_stone_work->matrix);
    SetRotMatrix(&blown_stone_work->matrix);
    SetTransMatrix(&blown_stone_work->matrix);
    SetFarColor(0, 0, 0);
    blown_stone_request.model = stone_models[stone->kind];
    battle_packet_pointer = DrawEffectModel(&blown_stone_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        stone->place.vx += stone->step.vx;
        stone->place.vy += stone->step.vy;
        stone->place.vz += stone->step.vz;
        stone->step.vx = (stone->step.vx * 0xF80 >> 12) + stone->push.vx;
        stone->step.vy = stone->step.vy * 0xF80 >> 12;
        stone->step.vz = (stone->step.vz * 0xF80 >> 12) + stone->push.vz;
        done = (stone->frame << 12) / 30;
        done = EaseNeoBahamutValue(done, -736);
        stone->shape->turn.vx += done * 786 >> 12;
        stone->shape->turn.vy += 0;
        stone->shape->turn.vz += done * 37 >> 12;
        stone->frame++;
    }
}

/*
 * @routine m_vahamut2 801B6334 StartNeoBahamutBlownStones
 * WHAT IT DOES: Pulls stones up to the summon's mouth for 40 frames.
 * HOW: One in each frame, from a random place up to 3000 away on the ground. It starts straight at the mouth with a speed of 300 to 499, and the push
 *      against it is 70 to 99. The way is halved until it is short enough to be made one long.
 * Entry: nothing; the running task counts the frames. Exit: the stones' shape gets a new random size.
 */
void StartNeoBahamutBlownStones(void)
{
    MovingEffectTask *task;
    BlownStone *stone;
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 1; i++) {
            stone = (BlownStone *)&effect_tasks[StartEffectTask(RunNeoBahamutBlownStone)];
            stone->kind = rand() % 3;
            stone->place.vx = rand() % 6000 - 3000;
            stone->place.vy = 0;
            stone->place.vz = rand() % 6000 - 3000;
            blown_stone_way->vx = neo_bahamut_mouth.vx - stone->place.vx;
            blown_stone_way->vy = neo_bahamut_mouth.vy - stone->place.vy;
            blown_stone_way->vz = neo_bahamut_mouth.vz - stone->place.vz;
            while (blown_stone_way->vx < -0x4000 || blown_stone_way->vx > 0x4000 || blown_stone_way->vy < -0x4000 || blown_stone_way->vy > 0x4000
                || blown_stone_way->vz < -0x4000 || blown_stone_way->vz > 0x4000) {
                blown_stone_way->vx >>= 1;
                blown_stone_way->vy >>= 1;
                blown_stone_way->vz >>= 1;
            }
            VectorNormal(blown_stone_way, blown_stone_way);
            speed = rand() % 200 + 300;
            stone->step.vx = blown_stone_way->vx * speed >> 12;
            stone->step.vy = blown_stone_way->vy * speed >> 12;
            stone->step.vz = blown_stone_way->vz * speed >> 12;
            speed = rand() % 30 + 70;
            stone->push.vx = -blown_stone_way->vx * speed >> 12;
            stone->push.vy = 0;
            stone->push.vz = -blown_stone_way->vz * speed >> 12;
            blown_stone_shape->size = rand() % 256 + 32;
            stone->shape = blown_stone_shape;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B66C8 RunNeoBahamutFlash
 * WHAT IT DOES: Draws the flash high over the ground after the blast.
 * HOW: Turned to the camera and behind nearly everything. It grows for 30 frames, slower and slower, and fades out in the last 15.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutFlash(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 15) {
        neo_bahamut_blast_flash_request.fade = 0;
    } else {
        frame -= 15;
        if (frame < 15) {
            done = (frame << 12) / 15;
            neo_bahamut_blast_flash_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 30;
    done = EaseNeoBahamutValue(done, -528);
    size = (done * 0x4B00 >> 12) + 0x500;
    PlaceNeoBahamutBillboard(&blast_flash_place, size, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&neo_bahamut_blast_flash_request, &battle_frame->depths[FARTHEST_DEPTH - 3], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B6828 SlantNeoBahamutFall
 * WHAT IT DOES: Tells how far to the side something is that falls down from the sky.
 * HOW: Everything falls along one slant, which begins 5000 to the side and 20000 up.
 * Entry: the height, which is below zero over the ground. Exit: the place along x.
 */
s32 SlantNeoBahamutFall(s32 height)
{
    return height * -5000 / SKY_LEVEL;
}

/*
 * @routine m_vahamut2 801B6868 RunNeoBahamutFallingStone
 * WHAT IT DOES: Draws one stone that falls from the sky.
 * HOW: It tumbles down along the slant, faster and faster, until it reaches the ground.
 * Entry: nothing; the running task holds place, step, turn and size. Exit: the packet pointer moves on.
 */
void RunNeoBahamutFallingStone(void)
{
    TumblingStone *stone;

    stone = (TumblingStone *)&effect_tasks[current_effect_task];
    falling_stone_work->turn.vx = stone->turn.part.x * 16;
    falling_stone_work->turn.vy = stone->turn.part.y * 16;
    falling_stone_work->turn.vz = stone->turn.part.z * 16;
    RotMatrixYXZ(&falling_stone_work->turn, &falling_stone_work->matrix);
    falling_stone_work->matrix.t[0] = stone->place.vx + SlantNeoBahamutFall(stone->place.vy);
    falling_stone_work->matrix.t[1] = stone->place.vy;
    falling_stone_work->matrix.t[2] = stone->place.vz;
    falling_stone_work->scale.vx = falling_stone_work->scale.vy = falling_stone_work->scale.vz = stone->size;
    ScaleMatrix(&falling_stone_work->matrix, &falling_stone_work->scale);
    CompMatrix(&neo_bahamut_view, &falling_stone_work->matrix, &falling_stone_work->matrix);
    SetRotMatrix(&falling_stone_work->matrix);
    SetTransMatrix(&falling_stone_work->matrix);
    falling_stone_request.model = stone_models[stone->kind];
    battle_packet_pointer = DrawEffectModel(&falling_stone_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        stone->place.vy += stone->step.vy;
        if (stone->place.vy >= 0) {
            stone->kind = -1;
        } else {
            stone->step.vy = (stone->step.vy * 0xFC0 >> 12) + 60;
            stone->frame++;
            stone->turn.part.x += 1;
            stone->turn.part.y += 8;
            stone->turn.part.z += 16;
        }
    }
}

/*
 * @routine m_vahamut2 801B6A2C StartNeoBahamutFallingStones
 * WHAT IT DOES: Lets stones fall from the sky for ten frames.
 * HOW: Six in each frame, round the middle of the targets.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutFallingStones(void)
{
    MovingEffectTask *task;
    TumblingStone *stone;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 6; i++) {
            stone = (TumblingStone *)&effect_tasks[StartEffectTask(RunNeoBahamutFallingStone)];
            stone->kind = rand() % 3;
            stone->place.vx = rand() % 4000 - 2000;
            stone->place.vy = SKY_LEVEL;
            stone->place.vz = rand() % 4000 - 2000;
            stone->step.vy = rand() % 100;
            stone->size = rand() % 496 + 80;
            stone->turn.all = rand() & 0xFFFFFF;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}
