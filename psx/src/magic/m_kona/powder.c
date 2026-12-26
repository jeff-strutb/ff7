/* The attack "kona", a powder: a stream of puffs goes round in circles from the attacker to the target and bursts there, while the screen takes
 * on a tint. */
#include "../m_hado/attack_effects.h"

#define PUFFS 150
#define TINT_FRAMES 100
#define BURST_FRAMES 30
#define STREAM_FRAMES 32

/* One puff of the stream. It is two sprites: one flies straight on, the other goes round it. */
typedef struct {
    s16 state;                  /* 00: 0 free, 1 at work, -1 done */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 angle;                  /* 14: where the second sprite is on its circle */
    s16 radius;                 /* 16: of that circle */
    s16 size;                   /* 18: of the second sprite */
    s16 picture;                /* 1A: the one the first sprite shows */
    u8 unk1C[4];                /* 1C */
} KonaPuff;

extern u8 kona_textures[];
extern s32 kona_puff_length;
extern s32 kona_puff_circle_length;
extern s16 kona_done;
extern s16 kona_tint;
extern SpriteFrameRequest kona_flake_request;
extern LongAnimation *kona_flake_animations[2];
extern ModelDrawRequest kona_burst_request;
extern SVECTOR kona_burst_turn;
extern SpriteFrameRequest kona_puff_request;
extern SpriteFrameRequest kona_puff_circle_request;
extern void *kona_packet_pointer;
extern KonaPuff kona_puffs[PUFFS];
extern s16 kona_puff_number;

extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);

extern void KonaPacketBufferTask(void);
extern void StartKonaOnTarget(s32 target, s32 attacker);
extern void ClearKonaPuffs(void);
extern s16 TakeKonaPuff(void);

/*
 * @routine m_kona 801B008C TintKonaScreen
 * WHAT IT DOES: Tints the whole screen while the powder is in the air.
 * HOW: Adds as much red as blue and no green. The tint grows by 3 in each of the first 16 frames and goes back from frame 85 on. At frame 100
 *      it tells the task of the puffs that all is over.
 * Entry: nothing. Exit: the battle's packet pointer moves on.
 */
void TintKonaScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(kona_tint, 0, kona_tint);
    if (!battle_paused) {
        if (task->frame < 16) {
            kona_tint += 3;
        }
        if (task->frame > 84) {
            kona_tint -= 3;
        }
        task->frame++;
        if (task->frame == TINT_FRAMES) {
            kona_done = 1;
            task->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B0178 DrawKonaFlake
 * WHAT IT DOES: Draws one flake of the burst and lets it sink.
 * HOW: A sprite that faces the camera, played once from its first picture to its last. The first kind is half as large again and sinks by 20 a
 *      frame; the burst starts no other kind.
 * Entry: nothing; the running task has the place and, in stepD, the kind. Exit: the effect's packet pointer moves on.
 */
void DrawKonaFlake(void)
{
    MovingEffectTask *flake;

    flake = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&flake->place, flake->stepD == 0 ? 0x3000 : 0x2000, 0);
    kona_flake_request.frame = flake->frame;
    kona_flake_request.animation = (SpriteAnimation *)kona_flake_animations[flake->stepD];
    kona_packet_pointer = DrawEffectSpriteFrame(&kona_flake_request, battle_frame->depths, 12, kona_packet_pointer);
    if (!battle_paused) {
        if (!flake->stepD) {
            flake->place.vy += 20;
        }
        flake->frame++;
        if (flake->frame == kona_flake_animations[flake->stepD]->frames) {
            flake->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B0298 DrawKonaBurst
 * WHAT IT DOES: Draws the burst at the target and scatters flakes from it.
 * HOW: The model always faces the camera: its place goes through the camera's matrix, and only its size and a fixed turn are left of the matrix
 *      it is drawn with. It grows and goes to black. In the first 20 frames two flakes start in each frame, on a circle of 600 round it and
 *      lower from frame to frame. It ends after 30 frames.
 * Entry: nothing; the running task has the place. Exit: the effect's packet pointer moves on.
 */
void DrawKonaBurst(void)
{
    MATRIX size;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *flake;
    s16 angle;
    s16 i;
    s32 spread;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = task->frame * 300 + 0x800;
    RotMatrixYXZ(&kona_burst_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    kona_burst_request.fade = task->frame * 128;
    kona_packet_pointer = DrawEffectModel(&kona_burst_request, battle_frame->depths, 12, kona_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 20) {
            for (i = 0; i < 2; i++) {
                angle = rand() % 0x1000;
                flake = &effect_tasks[StartEffectTask(DrawKonaFlake)];
                flake->place.vx = task->place.vx + (rsin(angle) * 600 >> 12);
                spread = rand();
                flake->place.vy = task->place.vy + task->frame * 50;
                flake->place.vy = spread % 800 + flake->place.vy - 1000;
                flake->place.vz = task->place.vz + (rcos(angle) * 600 >> 12);
                flake->stepD = 0;
            }
        }
        task->frame++;
        if (task->frame == BURST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B0554 DrawKonaPuff
 * WHAT IT DOES: Draws one puff of the stream and moves it on.
 * HOW: The first sprite stands at the puff's place and keeps its picture. The second goes round it, a sixteenth of a turn a frame, and is played
 *      over and over. The puff lasts twice as many frames as its first sprite has pictures.
 * Entry: nothing; a global says which puff. Exit: the effect's packet pointer moves on.
 */
void DrawKonaPuff(void)
{
    SVECTOR point;
    KonaPuff *puff;

    puff = &kona_puffs[kona_puff_number];
    PlaceScaledBillboard(&puff->place, 0x2000, 0);
    kona_puff_request.frame = puff->picture;
    kona_packet_pointer = DrawEffectSpriteFrame(&kona_puff_request, battle_frame->depths, 12, kona_packet_pointer);
    point.vx = puff->place.vx + (rcos(puff->angle) * puff->radius >> 12);
    point.vy = puff->place.vy + (rsin(puff->angle) * puff->radius >> 12);
    point.vz = puff->place.vz;
    PlaceScaledBillboard(&point, puff->size, 0);
    kona_puff_circle_request.frame = puff->frame % kona_puff_circle_length;
    kona_packet_pointer = DrawEffectSpriteFrame(&kona_puff_circle_request, battle_frame->depths, 12, kona_packet_pointer);
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->angle += 0x100;
        puff->frame++;
        if (puff->frame >> 1 == kona_puff_length) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B0728 RunKonaStream
 * WHAT IT DOES: Sends out the stream of puffs.
 * HOW: Starts one puff in every second frame for 32 frames. Circle and size grow up to frame 16 and shrink again; each puff shows a later picture.
 *      The way of a puff is tilted up or down by a turn that swings with the frame, then laid in the direction of the target.
 * Entry: nothing; the running task has the start, the direction in valueC and the way of one frame in valueD. Exit: nothing.
 */
void RunKonaStream(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    KonaPuff *puff;
    s16 radius;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame % 2 == 0) {
            radius = (rsin(task->frame * 64) * 320 >> 12) + 320;
            puff = &kona_puffs[TakeKonaPuff()];
            puff->place.vx = task->place.vx;
            puff->place.vy = task->place.vy;
            puff->place.vz = task->place.vz;
            puff->picture = task->frame >> 1;
            puff->size = radius * 10 + 0x1000;
            puff->radius = radius;
            puff->angle = rand() % 0x1000;
            way.vx = 0;
            way.vy = 0;
            way.vz = task->valueD;
            turn.vx = 0;
            turn.vy = -rsin(task->frame * 136) / 16;
            turn.vz = 0x200;
            RotMatrixZYX(&turn, &matrix);
            RotMatrixY(task->valueC, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&way, &puff->step, &flag);
        }
        task->frame++;
        if (task->frame == STREAM_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B08EC RunKona
 * WHAT IT DOES: Runs the powder against one target.
 * HOW: Frame 0 starts the stream, turned to the target and as fast as it takes to be there in 24 frames. Frame 48 starts the burst with its
 *      sound, frame 70 shows the hit, and frame 80 is the end.
 * Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
 */
void RunKona(void)
{
    SVECTOR unusedTurn;         /* never used; the original keeps room for it */
    SVECTOR way;
    MATRIX unusedMatrix;        /* the same */
    MovingEffectTask *task;
    MovingEffectTask *started;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            started = &effect_tasks[StartEffectTask(RunKonaStream)];
            started->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            way.vx = task->step.vx - started->place.vx;
            way.vz = task->step.vz - started->place.vz;
            started->valueD = SquareRoot0(way.vx * way.vx + way.vz * way.vz) / 24;
        }
        if (task->frame == 70) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 48) {
            started = &effect_tasks[StartEffectTask(DrawKonaBurst)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            PlayBattleSoundAtActor(411, task->target, 0);
        }
        task->frame++;
        if (task->frame == 80) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kona 801B0AB0 StartKonaOnTarget
 * WHAT IT DOES: Starts the powder at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKonaOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKona)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_kona 801B0B70 RunKonaPuffs
 * WHAT IT DOES: Draws and moves all puffs of the stream.
 * HOW: Goes through the 150 places and frees those that are done. It ends when the tint of the screen is over.
 * Entry: nothing. Exit: the global with the puff's number is 150.
 */
void RunKonaPuffs(void)
{
    MovingEffectTask *task;
    KonaPuff *puff;

    task = &effect_tasks[current_effect_task];
    puff = kona_puffs;
    for (kona_puff_number = 0; kona_puff_number < PUFFS; kona_puff_number++) {
        if (puff->state == 1) {
            DrawKonaPuff();
            if (puff->state == -1) {
                puff->state = puff->frame = 0;
            }
        }
        puff++;
    }
    if (kona_done == 1) {
        task->state = -1;
    }
}

/*
 * @routine m_kona 801B0C4C ClearKonaPuffs
 * WHAT IT DOES: Frees all places for puffs and starts the task that draws them.
 * HOW: Clears the state and the frame of each.
 * Entry: nothing. Exit: nothing.
 */
void ClearKonaPuffs(void)
{
    KonaPuff *puff;
    s16 i;

    puff = kona_puffs;
    for (i = 0; i < PUFFS; i++) {
        puff->state = puff->frame = 0;
        puff++;
    }
    StartEffectTask(RunKonaPuffs);
}

/*
 * @routine m_kona 801B0CA4 TakeKonaPuff
 * WHAT IT DOES: Takes a free place for a puff.
 * HOW: The first one that is free is marked as used. When there is none it plays a sound and gives back no number of its own: the caller gets
 *      whatever the sound routine left behind.
 * Entry: nothing. Exit: the puff's number.
 */
s16 TakeKonaPuff(void)
{
    KonaPuff *puff;
    s16 i;

    puff = kona_puffs;
    for (i = 0; i < PUFFS; i++) {
        if (!puff->state) {
            puff->state = 1;
            return i;
        }
        puff++;
    }
    PlayBattleSoundAtActor(6, -1, 64);
}

/*
 * @routine m_kona 801B0D14 StartKonaTargets
 * WHAT IT DOES: Starts the attack with the powder.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the powder for each target, 4 frames apart,
 *      then the sound, the puffs and the tint of the screen.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKonaTargets(s32 targets, s32 attacker)
{
    StartEffectTask(KonaPacketBufferTask);
    EffectTexturesLoad(kona_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKonaOnTarget);
    PlayBattleSoundAtActor(286, attacker, 0);
    ClearKonaPuffs();
    StartEffectTask(TintKonaScreen);
}
