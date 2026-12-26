/* The puffs of Odin's lance: the program's own list of them, the whirl before Odin comes, the vapour on his horse and the dust round it. */
#include "lance.h"

#define WHIRL_FRAMES 80
#define JETS 15                         /* of the whirl */
#define JETS_AT_ONCE 5

/* One of the jets the whirl is made of. */
typedef struct {
    SVECTOR turn;               /* 0 */
    s16 speed;                  /* 8 */
    s16 framesLeft;             /* A: until it takes another turn and speed */
} WhirlJet;

extern LancePuff *odin_lance_puff_list;
extern TintedSpriteRequest odin_lance_whirl_request;
extern MATRIX odin_lance_whirl_matrix;
extern PlaceWork *odin_lance_whirl_work;
extern SpriteFrameRequest odin_lance_vapour_request;
extern MATRIX odin_lance_vapour_matrix;
extern ScaledWork *odin_lance_vapour_work;
extern SpriteFrameRequest odin_lance_dust_request;
extern MATRIX odin_lance_dust_matrix;
extern ScaledWork *odin_lance_dust_work;
extern s32 odin_lance_whirl_angle;
extern WhirlJet odin_lance_whirl_jets[JETS];

/*
 * @routine m_odin1 801B27DC ClearOdinLancePuffs
 * WHAT IT DOES: Empties the list of puffs.
 * HOW: A place is free when it has no routine.
 * Entry: nothing. Exit: nothing.
 */
void ClearOdinLancePuffs(void)
{
    s32 i;

    for (i = 0; i < PUFFS; i++) {
        odin_lance_puff_routines[i] = 0;
    }
}

/*
 * @routine m_odin1 801B2800 TakeOdinLancePuff
 * WHAT IT DOES: Starts a puff with the routine that runs it.
 * HOW: Takes the first free place.
 * Entry: the routine. Exit: the puff, or 0 when all places are taken.
 */
LancePuff *TakeOdinLancePuff(LancePuffRoutine routine)
{
    s32 i;

    for (i = 0; i < PUFFS; i++) {
        if (!odin_lance_puff_routines[i]) {
            odin_lance_puff_routines[i] = routine;
            odin_lance_puff_list[i].state = 0;
            odin_lance_puff_list[i].frame = 0;
            return &odin_lance_puff_list[i];
        }
    }
    return 0;
}

/*
 * @routine m_odin1 801B2854 RunOdinLancePuffs
 * WHAT IT DOES: A task that runs all puffs, once in each frame.
 * HOW: A puff that has ended gives its place back.
 * Entry: nothing; the running task. Exit: the task ends when no puff is left and no other task runs.
 */
void RunOdinLancePuffs(void)
{
    MovingEffectTask *task;
    s32 count;
    s32 i;

    task = &effect_tasks[current_effect_task];
    count = 0;
    for (i = 0; i < PUFFS; i++) {
        if (odin_lance_puff_routines[i]) {
            odin_lance_puff_routines[i](&odin_lance_puff_list[i]);
            if (odin_lance_puff_list[i].state == -1) {
                odin_lance_puff_routines[i] = 0;
            } else {
                count++;
            }
        }
    }
    if (!count && effect_task_count <= 1) {
        task->state = -1;
    }
}

/*
 * @routine m_odin1 801B3070 DrawOdinLanceWhirlPuff
 * WHAT IT DOES: Draws and moves one puff of the whirl.
 * HOW: A sprite that always faces the camera. Its pictures run over 45 frames. In the last 15 frames of the whirl all puffs go dark together,
 *      by the frame of the whirl the puff began in (state). Its step gets smaller along x and y and larger along z.
 * Entry: the puff. Exit: the packet pointer moves on.
 */
void DrawOdinLanceWhirlPuff(LancePuff *puff)
{
    s32 flag;
    s32 frame;
    s32 part;

    SetRotMatrix(&odin_lance_view_matrix);
    SetTransMatrix(&odin_lance_view_matrix);
    RotTrans(&puff->place, (VECTOR *)odin_lance_whirl_matrix.t, &flag);
    if (odin_lance_whirl_matrix.t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[odin_lance_whirl_matrix.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&odin_lance_whirl_matrix);
    SetTransMatrix(&odin_lance_whirl_matrix);
    frame = puff->frame + puff->state;
    if (frame >= 80) {
        frame -= 80;
        part = (frame << 12) / 15;
        odin_lance_whirl_request.colour.r = odin_lance_whirl_request.colour.g = odin_lance_whirl_request.colour.b = BETWEEN(32, 0, part);
    } else {
        setSpriteColour(odin_lance_whirl_request, 0x2E202020);
    }
    odin_lance_whirl_request.frame = puff->frame * odin_lance_puff_animation.frames / 45;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&odin_lance_whirl_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= 45) {
            puff->state = -1;
        } else if (puff->frame + puff->state >= 95) {
            puff->state = -1;
        } else {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
            puff->step.vx = puff->step.vx * 0xFF0 >> 12;
            puff->step.vy = puff->step.vy * 0xFF0 >> 12;
            puff->step.vz = puff->step.vz * 0x1040 >> 12;
        }
    }
}

/*
 * @routine m_odin1 801B32BC RunOdinLanceWhirl
 * WHAT IT DOES: A task that blows the whirl out of one point in the air, for 80 frames.
 * HOW: Fifteen jets, five of them in each frame. A jet turns on by a sixteenth of a circle each time and takes another direction and speed after
 *      a few times. The task also empties the list of puffs and starts the one that runs them.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunOdinLanceWhirl(void)
{
    MovingEffectTask *task;
    LancePuff *puff;
    s32 first;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            for (i = 0; i < JETS; i++) {
                odin_lance_whirl_jets[i].framesLeft = 0;
            }
            ClearOdinLancePuffs();
            StartEffectTask(RunOdinLancePuffs);
        }
        if (task->frame < WHIRL_FRAMES) {
            first = task->frame % (JETS / JETS_AT_ONCE) * JETS_AT_ONCE;
            for (i = first; i < first + JETS_AT_ONCE; i++) {
                puff = TakeOdinLancePuff(DrawOdinLanceWhirlPuff);
                puff->state = task->frame;
                puff->place.vx = rand() % 200 - 100;
                puff->place.vy = rand() % 200 - 2100;
                puff->place.vz = rand() % 200 - 3100;
                if (--odin_lance_whirl_jets[i].framesLeft == -1) {
                    odin_lance_whirl_jets[i].turn.vx = odin_lance_whirl_angle = odin_lance_whirl_angle + 0x400 + (rand() & 0x7FF);
                    odin_lance_whirl_jets[i].turn.vy = 0x400;
                    odin_lance_whirl_jets[i].turn.vz = rand() % 128 + 384;
                    odin_lance_whirl_jets[i].speed = rand() % 50 + 100;
                    odin_lance_whirl_jets[i].framesLeft = rand() % 2 + 3;
                }
                RotMatrixYXZ(&odin_lance_whirl_jets[i].turn, &odin_lance_whirl_work->matrix);
                odin_lance_whirl_work->point.vx = 0;
                odin_lance_whirl_work->point.vy = odin_lance_whirl_jets[i].speed;
                odin_lance_whirl_work->point.vz = 0;
                ApplyMatrixSV(&odin_lance_whirl_work->matrix, &odin_lance_whirl_work->point, &puff->step);
                odin_lance_whirl_jets[i].turn.vx += 0x100;
            }
        } else {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_odin1 801B3660 DrawOdinLanceVapour
 * WHAT IT DOES: Draws and moves one puff of the vapour that rises from Odin and his horse.
 * HOW: A sprite that always faces the camera, one picture in each frame. It goes up and back.
 * Entry: the puff. Exit: the packet pointer moves on.
 */
void DrawOdinLanceVapour(LancePuff *puff)
{
    s32 flag;

    SetRotMatrix(&odin_lance_view_matrix);
    SetTransMatrix(&odin_lance_view_matrix);
    RotTrans(&puff->place, (VECTOR *)odin_lance_vapour_matrix.t, &flag);
    if (odin_lance_vapour_matrix.t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[odin_lance_vapour_matrix.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&odin_lance_vapour_matrix);
    SetTransMatrix(&odin_lance_vapour_matrix);
    odin_lance_vapour_request.frame = puff->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&odin_lance_vapour_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= odin_lance_puff_animation.frames) {
            puff->state = -1;
        } else {
            puff->place.vx += 0;
            puff->place.vy += -20;
            puff->place.vz += -40;
        }
    }
}

/*
 * @routine m_odin1 801B379C StartOdinLanceVapour
 * WHAT IT DOES: A task that lets vapour rise from Odin and his horse for 30 frames.
 * HOW: Three puffs in each frame, each near a part of the body taken by chance. The part's place is brought from the camera's space back into
 *      the summon's.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartOdinLanceVapour(void)
{
    MovingEffectTask *task;
    LancePuff *puff;
    s32 i;
    s32 part;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        TransposeMatrix(&odin_lance_view_matrix, &odin_lance_vapour_work->matrix);
        SetRotMatrix(&odin_lance_vapour_work->matrix);
        SetTransMatrix(&odin_lance_vapour_work->matrix);
        for (i = 0; i < 3; i++) {
            puff = TakeOdinLancePuff(DrawOdinLanceVapour);
            part = rand() % ACTORS[SUMMON_ACTOR].partCount;
            odin_lance_vapour_work->point.vx = battle_creature_parts[part].matrix.t[0] - odin_lance_view_matrix.t[0];
            odin_lance_vapour_work->point.vy = battle_creature_parts[part].matrix.t[1] - odin_lance_view_matrix.t[1];
            odin_lance_vapour_work->point.vz = battle_creature_parts[part].matrix.t[2] - odin_lance_view_matrix.t[2];
            ApplyRotMatrix(&odin_lance_vapour_work->point, &odin_lance_vapour_work->scale);
            puff->place.vx = odin_lance_vapour_work->scale.vx + rand() % 400 + -1200;
            puff->place.vy = odin_lance_vapour_work->scale.vy + (rand() % 400 - 200);
            puff->place.vz = odin_lance_vapour_work->scale.vz + rand() % 400 + 300;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_odin1 801B3A24 DrawOdinLanceDust
 * WHAT IT DOES: Draws and moves one puff of the dust round the horse.
 * HOW: A sprite that always faces the camera, one picture in each frame. It gets slower along the ground and rises a little faster.
 * Entry: the puff. Exit: the packet pointer moves on.
 */
void DrawOdinLanceDust(LancePuff *puff)
{
    s32 flag;

    SetRotMatrix(&odin_lance_view_matrix);
    SetTransMatrix(&odin_lance_view_matrix);
    RotTrans(&puff->place, (VECTOR *)odin_lance_dust_matrix.t, &flag);
    if (odin_lance_dust_matrix.t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[odin_lance_dust_matrix.t[2] >> 4], 0x20);
    }
    SetRotMatrix(&odin_lance_dust_matrix);
    SetTransMatrix(&odin_lance_dust_matrix);
    odin_lance_dust_request.frame = puff->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&odin_lance_dust_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= odin_lance_puff_animation.frames) {
            puff->state = -1;
        } else {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
            puff->step.vx = puff->step.vx * 0xF00 >> 12;
            puff->step.vy = puff->step.vy * 0x1080 >> 12;
            puff->step.vz = puff->step.vz * 0xF00 >> 12;
        }
    }
}

/*
 * @routine m_odin1 801B3BAC StartOdinLanceDust
 * WHAT IT DOES: A task that throws up dust round the middle of the summon's space for five frames.
 * HOW: Five puffs in each frame, from 300 to 500 away on the side the summon looks to, and each flies outward and up.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartOdinLanceDust(void)
{
    MovingEffectTask *task;
    LancePuff *puff;
    s32 i;
    s32 distance;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 5; i++) {
            puff = TakeOdinLancePuff(DrawOdinLanceDust);
            odin_lance_dust_work->point.vx = rand() % 256 + 256;
            odin_lance_dust_work->point.vy = rand() % 1024 - 512;
            odin_lance_dust_work->point.vz = 0;
            distance = rand() % 200 + 300;
            puff->place.vx = distance * rsin(odin_lance_dust_work->point.vy) >> 12;
            puff->place.vy = 0;
            puff->place.vz = distance * rcos(odin_lance_dust_work->point.vy) >> 12;
            RotMatrixYXZ(&odin_lance_dust_work->point, &odin_lance_dust_work->matrix);
            odin_lance_dust_work->point.vx = 0;
            odin_lance_dust_work->point.vy = 0;
            odin_lance_dust_work->point.vz = rand() % 100 + 200;
            ApplyMatrixSV(&odin_lance_dust_work->matrix, &odin_lance_dust_work->point, &puff->step);
        }
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}
