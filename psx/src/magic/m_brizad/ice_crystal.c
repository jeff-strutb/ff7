/* The crystal of the small ice spells: it grows round the target and is gone. */
#include "../m_hado/attack_effects.h"

#define LARGEST 0x7FFF

/* The task of the spell at one target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    u8 unk06[0x1A];             /* 06 */
} IceSpellTask;

/* The task of the crystal. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    u8 unk04[4];                /* 04 */
    SVECTOR turn;               /* 08 */
    SVECTOR place;              /* 10 */
    s16 radius;                 /* 18: of the target */
    u8 unk1A[6];                /* 1A */
} CrystalTask;

#define ICE_SPELL_TASKS ((IceSpellTask *)effect_tasks)
#define CRYSTAL_TASKS ((CrystalTask *)effect_tasks)

extern s16 actionTargets;
extern ModelDrawRequest ice_spell_crystal_request;
extern void *ice_spell_next_packet;

extern s32 GetActorScaledRadius(s32 actor);

extern void IceSpellPacketBufferTask(void);

/*
 * @routine m_brizad 801B0000 RunIceSpellCrystal
 * WHAT IT DOES: Draws the crystal.
 * HOW: It grows with each frame and with the size of the target, and fades at the same time. Ends at 15.
 * Entry: nothing; the running task holds place, turn and the target's radius. Exit: the packet pointer moves on.
 */
void RunIceSpellCrystal(void)
{
    MATRIX matrix;
    VECTOR scale;
    CrystalTask *task;
    s32 size;
    s32 fade;

    task = &CRYSTAL_TASKS[current_effect_task];
    size = task->frame * 877 * task->radius >> 12;
    if (size > LARGEST) {
        size = LARGEST;
    }
    scale.vx = scale.vy = scale.vz = size;
    if (task->frame < 0) {
        fade = 0;
    } else {
        fade = task->frame * 292;
    }
    RotMatrixYXZ(&task->turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    ice_spell_crystal_request.fade = fade;
    ice_spell_next_packet = DrawEffectModel(&ice_spell_crystal_request, battle_frame->depths, 12, ice_spell_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_brizad 801B018C RunIceSpell
 * WHAT IT DOES: Runs the spell at one target.
 * HOW: All of it happens in frame 0: the crystal starts in the middle of the target's body, and the battle is told of the hit.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunIceSpell(void)
{
    IceSpellTask *task;
    CrystalTask *crystal;

    task = &ICE_SPELL_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            crystal = &CRYSTAL_TASKS[StartEffectTask(RunIceSpellCrystal)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &crystal->place);
            crystal->turn.vx = crystal->turn.vy = crystal->turn.vz = 0;
            crystal->radius = GetActorScaledRadius(task->target);
            ShowTargetHit(task->target);
        }
        if (task->frame == 0) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizad 801B028C StartIceSpellOnTargetUnused
 * WHAT IT DOES: Starts the spell at one target.
 * HOW: The task gets the target's number. Nothing here is known to call it; the next routine does the same and is the one in use.
 * Entry: the target's number. Exit: nothing.
 */
void StartIceSpellOnTargetUnused(s32 target)
{
    ICE_SPELL_TASKS[StartEffectTask(RunIceSpell)].target = target;
}

/*
 * @routine m_brizad 801B02D4 StartIceSpellOnTarget
 * WHAT IT DOES: Starts the spell at one target, for the battle's round over the targets.
 * HOW: The task gets the target's number.
 * Entry: the target's number. Exit: nothing.
 */
void StartIceSpellOnTarget(s32 target)
{
    ICE_SPELL_TASKS[StartEffectTask(RunIceSpell)].target = target;
}

/*
 * @routine m_brizad 801B037C StartIceSpell
 * WHAT IT DOES: Starts the spell.
 * HOW: Starts the task that gives out the packet buffers, has the battle start the spell at every target in turn, four frames apart, and plays its
 *      sound from the targets' side of the picture. The battle calls it.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartIceSpell(s32 targets, s32 attacker)
{
    StartEffectTask(IceSpellPacketBufferTask);
    ForEachTarget(targets, attacker, 4, StartIceSpellOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 24);
}
