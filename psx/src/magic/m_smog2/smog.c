/* The enemy skill Smog: puffs of smoke fly from the attacker to the target, where they burst into a cloud. */
#include "../m_raise/spell_calls.h"

#define PUFFS 6
#define PUFF_FRAMES 8
#define HIT_FRAME 25
#define RIBBON_STEPS 8

/* The task of a puff, a burst or a ribbon of smoke, and of the whole effect. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C: for the whole effect the target's middle */
    s16 number;                 /* 14: of a puff */
    s16 kind;                   /* 16: of a burst; for a ribbon its angle on the wave */
    s16 target;                 /* 18 */
    u8 unk1A[6];                /* 1A */
} SmogTask;

#define SMOG_TASK(number) ((SmogTask *)&effect_tasks[number])

extern u8 smog_textures[];
extern SpriteFrameRequest smog_burst_request;
extern s16 smog_burst_sizes[];
extern LongAnimation *smog_burst_animations[];
extern TintedSpriteRequest smog_puff_request;
extern s16 smog_puff_sizes[];
extern void *smog_packet_pointer;

extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);

extern void SmogPacketBufferTask(void);

/*
 * @routine m_smog2 801B008C DrawSmogBurst
 * WHAT IT DOES: Draws one burst of smoke at the target.
 * HOW: There are seven kinds, each with its own pictures and size. It lasts as long as it has pictures.
 * Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
 */
void DrawSmogBurst(void)
{
    SmogTask *burst;

    burst = SMOG_TASK(current_effect_task);
    PlaceScaledBillboard(&burst->place, smog_burst_sizes[burst->kind], 0);
    smog_burst_request.frame = burst->frame;
    smog_burst_request.animation = (SpriteAnimation *)smog_burst_animations[burst->kind];
    DRAW_SPRITE(&smog_burst_request, smog_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame == smog_burst_animations[burst->kind]->frames) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_smog2 801B0190 DrawSmogRibbon
 * WHAT IT DOES: Draws a ribbon of smoke that is bent like a wave.
 * HOW: Eight quads one below the other, each 128 wide and 16 high before all is taken eight times as large. A sine moves the upper and the lower
 *      edge of each to the side. They are half clear, and the matrix that is set already turns them to the camera.
 * Entry: how far the wave goes to the side, its angle at the upper end, the angle from one quad to the next, the brightness. Exit: the packet
 *        pointer moves on.
 */
void DrawSmogRibbon(s16 width, s16 phase, s16 phaseStep, s16 brightness)
{
    SVECTOR upperLeft;
    SVECTOR upperRight;
    SVECTOR lowerLeft;
    SVECTOR lowerRight;
    s32 cue;
    s32 flag;
    u16 palette;
    u16 texturePage;
    u32 colour;
    POLY_FT4 *packet;
    s32 upper;
    s32 lower;
    s32 depth;
    s16 i;

    colour = brightness << 16 | 0x2E000000 | brightness << 8 | brightness;
    texturePage = GetTPage(0, 1, 960, 0);
    palette = GetClut(128, 483);
    packet = smog_packet_pointer;
    for (i = 0; i < RIBBON_STEPS; i++) {
        upper = rsin(phase + i * phaseStep) * width >> 12;
        lower = rsin(phase + (i + 1) * phaseStep) * width >> 12;
        upperLeft.vx = upper - 64;
        upperRight.vx = upper + 64;
        lowerLeft.vx = lower - 64;
        lowerRight.vx = lower + 64;
        upperLeft.vy = upperRight.vy = i * 16 - 64;
        lowerLeft.vy = lowerRight.vy = (i + 1) * 16 - 64;
        upperLeft.vx <<= 3;
        upperRight.vx <<= 3;
        lowerLeft.vx <<= 3;
        lowerRight.vx <<= 3;
        upperLeft.vy <<= 3;
        upperRight.vy <<= 3;
        lowerLeft.vy <<= 3;
        lowerRight.vy <<= 3;
        upperLeft.vz = upperRight.vz = lowerLeft.vz = lowerRight.vz = 0;
        depth = RotTransPers4(&upperLeft, &upperRight, &lowerLeft, &lowerRight, (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2,
                              (u32 *)&packet->x3, &cue, &flag);
        if (depth > 0) {
            packet->tag = 0x9000000;
            setColour0(packet, colour);
            packet->u0 = packet->u2 = 0;
            packet->u1 = packet->u3 = 128;
            packet->v0 = packet->v1 = i * 16;
            packet->v2 = packet->v3 = (i + 1) * 16;
            packet->tpage = texturePage;
            packet->clut = palette;
            addPrim(&battle_frame->depths[depth >> 2], packet);
            packet++;
        }
    }
    smog_packet_pointer = packet;
}

/*
 * @routine m_smog2 801B0458 DrawSmogCloud
 * WHAT IT DOES: Draws one ribbon of the cloud at the target and moves it.
 * HOW: The wave runs through the ribbon by 256 in each frame, also while the battle is paused. It flies away from the middle, slower by an eighth
 *      in every frame, gets darker and is gone after 20 frames.
 * Entry: nothing; the running task is the ribbon. Exit: the packet pointer moves on.
 */
void DrawSmogCloud(void)
{
    SmogTask *ribbon;

    ribbon = SMOG_TASK(current_effect_task);
    PlaceScaledBillboard(&ribbon->place, 0x1800, 0);
    DrawSmogRibbon(8, ribbon->kind, 800, 120 - ribbon->frame * 6);
    ribbon->kind += 256;
    if (!battle_paused) {
        ribbon->place.vx += ribbon->step.vx;
        ribbon->place.vy += ribbon->step.vy;
        ribbon->place.vz += ribbon->step.vz;
        ribbon->step.vx -= ribbon->step.vx / 8;
        ribbon->step.vy -= ribbon->step.vy / 8;
        ribbon->step.vz -= ribbon->step.vz / 8;
        ribbon->frame++;
        if (ribbon->frame == 20) {
            ribbon->state = -1;
        }
    }
}

/*
 * @routine m_smog2 801B0590 DrawSmogPuff
 * WHAT IT DOES: Draws one of the puffs that fly from the attacker to the target.
 * HOW: The six have sizes of their own, taken from a table and half as large again. A puff gets darker in each of its eight frames.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void DrawSmogPuff(void)
{
    SmogTask *puff;

    puff = SMOG_TASK(current_effect_task);
    PlaceScaledBillboard(&puff->place, smog_puff_sizes[puff->number] * 6 >> 2, 0);
    smog_puff_request.colour.r = smog_puff_request.colour.g = smog_puff_request.colour.b = 128 - puff->frame * 4;
    DRAW_SPRITE(&smog_puff_request, smog_packet_pointer);
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->frame++;
        if (puff->frame == PUFF_FRAMES) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_smog2 801B06B4 RunSmogEffect
 * WHAT IT DOES: Runs Smog on one target: starts everything that is seen of it, each in its frame.
 * HOW: At once six puffs, one behind the other, 300 apart; each frame they do a fourteenth of the way. In frame 8 five bursts at the target and
 *      twelve ribbons that fly away to all sides. In frames 9 to 27 two more bursts each. The hit comes in frame 25, the end after frame 30.
 * Entry: nothing; the running task has where the smoke comes from and goes to. Exit: new tasks.
 */
void RunSmogEffect(void)
{
    MATRIX turn;
    SVECTOR way;
    SVECTOR arm;
    SmogTask *task;
    SmogTask *made;
    s16 i;

    task = SMOG_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            way.vx = task->step.vx - task->place.vx;
            way.vy = task->step.vy - task->place.vy;
            way.vz = task->step.vz - task->place.vz;
            BuildDirectionMatrix(&way, &turn);
            arm.vx = 0;
            arm.vy = 0;
            arm.vz = 300;
            ApplyMatrixSV(&turn, &arm, &arm);
            for (i = 0; i < PUFFS; i++) {
                made = SMOG_TASK(StartEffectTask(DrawSmogPuff));
                made->step.vx = way.vx / 14;
                made->step.vy = way.vy / 14;
                made->step.vz = way.vz / 14;
                made->place.vx = task->place.vx + arm.vx * (PUFFS - i);
                made->place.vy = task->place.vy + arm.vy * (PUFFS - i);
                made->place.vz = task->place.vz + arm.vz * (PUFFS - i);
                made->number = i;
            }
        }
        if (task->frame == 8) {
            made = SMOG_TASK(StartEffectTask(DrawSmogBurst));
            made->place.vx = task->step.vx + rand() % 600 - 300;
            made->place.vy = task->step.vy + rand() % 600 - 300;
            made->place.vz = task->step.vz + rand() % 600 - 300;
            made->kind = 1;
            for (i = 0; i < 4; i++) {
                made = SMOG_TASK(StartEffectTask(DrawSmogBurst));
                made->place.vx = task->step.vx + rand() % 1200 - 600;
                made->place.vy = task->step.vy + rand() % 1200 - 600;
                made->place.vz = task->step.vz + rand() % 1200 - 600;
                made->kind = 0;
            }
            for (i = 0; i < 12; i++) {
                made = SMOG_TASK(StartEffectTask(DrawSmogCloud));
                made->place.vx = task->step.vx;
                made->place.vy = task->step.vy;
                made->place.vz = task->step.vz;
                arm.vx = 0;
                arm.vy = 0;
                arm.vz = 200;
                way.vx = rand() % 0x1000;
                way.vy = rand() % 0x1000;
                way.vz = 0;
                RotMatrixYXZ(&way, &turn);
                ApplyMatrixSV(&turn, &arm, &made->step);
                made->kind = 0;
            }
        }
        if (task->frame > 8 && task->frame < 28) {
            made = SMOG_TASK(StartEffectTask(DrawSmogBurst));
            made->place.vx = task->step.vx + rand() % 1000 - 500;
            made->place.vy = task->step.vy + rand() % 1000 - 500;
            made->place.vz = task->step.vz + rand() % 1000 - 500;
            made->kind = 6;
            made = SMOG_TASK(StartEffectTask(DrawSmogBurst));
            made->place.vx = task->step.vx + rand() % 1000 - 500;
            made->place.vy = task->step.vy + rand() % 1000 - 500;
            made->place.vz = task->step.vz + rand() % 1000 - 500;
            made->kind = rand() % 4 + 2;
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_smog2 801B0DC4 StartSmogOnTarget
 * WHAT IT DOES: Starts Smog on one target.
 * HOW: Gives the task the part of the attacker the smoke comes from and the middle of the target.
 * Entry: the target, the attacker. Exit: a new task.
 */
void StartSmogOnTarget(s32 target, s32 attacker)
{
    SmogTask *task;

    task = SMOG_TASK(StartEffectTask(RunSmogEffect));
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_smog2 801B0E84 StartSmogOnTargets
 * WHAT IT DOES: Starts Smog on all its targets.
 * HOW: Starts the task of the packet buffers, loads the textures and has the battle start the smoke on one target after the other, 4 frames apart.
 *      The sound comes from the attacker.
 * Entry: the targets as bits, the attacker. Exit: the tasks run.
 */
void StartSmogOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(SmogPacketBufferTask);
    EffectTexturesLoad(smog_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartSmogOnTarget);
    PlayBattleSoundAtActor(138, attacker, 64);
}
