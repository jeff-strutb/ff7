/* The enemy skills Death Sentence and Roulette. Both end with a creature that comes for the target; before it Roulette lets a marker step from
 * fighter to fighter until it stops at the one. */
#include "../m_raise/spell_calls.h"

#define FAST_RAM 0x1F800000
#define PARTY_ACTORS 4                  /* the actors before this one stand on the party's side */
#define STEPS 48                        /* the marker takes at least so many */
#define MARKER_WIDTH 24
#define MARKER_HEIGHT 16
#define STOPPED_CREATURE 10
#define STOPPED_END 45

/* A point or a texture place of a drawing command, set as one word. */
#define AS_WORD(field) (*(u32 *)&(field))

/* What the marker is drawn with, in the fast RAM. */
typedef struct {
    s32 unk00;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 unk08;                  /* 08 */
    s32 flag;                   /* 0C */
    u8 unk10[0x20];             /* 10 */
    SVECTOR place;              /* 30 */
    u8 unk38[0x78];             /* 38 */
    DVECTOR corners[4];         /* B0 */
} MarkerWork;

extern void *battle_packet_pointer;
extern u16 targetable_actors[];
extern u16 dead_actors[];
extern s16 model_faces_read;
extern s16 model_faces_drawn;

extern u8 roulette_textures[];
extern s32 roulette_waits[STEPS];
extern s32 roulette_choosable;
extern s32 roulette_targets;
extern s32 roulette_target;
extern s32 roulette_with_marker;
extern s32 roulette_fighters[];
extern s32 roulette_position;
extern s32 roulette_fighter_count;
extern s32 roulette_steps;
extern s32 roulette_wait;
extern s32 roulette_stopped_frames;

extern s32 RotTransPers(SVECTOR *v, s32 *point, s32 *cue, s32 *flag);
extern void RunDeathSentence(void);

/*
 * @routine m_sennkoku 801B01C8 RunRouletteMarker
 * WHAT IT DOES: Moves the marker of Roulette from fighter to fighter and draws it.
 * HOW: Each step has its wait in a table, with a sound at the fighter's side. After 48 steps it goes on with the last wait until it is at the chosen
 *      target. It is a rectangle beside the fighter's middle: to the left of the party, with the picture the other way round, to
 *      the right of the others. Ten frames after it stopped the creature starts, and at 45 it ends. The battle's two counts of model faces
 *      are overwritten with the targets and the fighters that can be chosen; nothing is known to need that.
 * Entry: nothing; the running task holds the place and turn for the creature. Exit: the packet pointer moves on.
 */
void RunRouletteMarker(void)
{
    ShownEffectTask *task;
    ShownEffectTask *creature;
    MarkerWork *work;
    s32 actor;
    POLY_FT4 *packet;

    task = RUNNING_TASK;
    work = (MarkerWork *)FAST_RAM;
    if (roulette_stopped_frames == 0 && !battle_paused) {
        roulette_wait--;
        if (roulette_wait <= 0) {
            roulette_position++;
            if (roulette_position >= roulette_fighter_count) {
                roulette_position = 0;
            }
            roulette_steps++;
            if (roulette_steps >= STEPS) {
                if (roulette_target == roulette_fighters[roulette_position]) {
                    roulette_stopped_frames++;
                }
                roulette_wait = roulette_waits[STEPS - 1];
            } else {
                roulette_wait = roulette_waits[roulette_steps];
            }
            actor = roulette_fighters[roulette_position];
            GetActorBonePosition(actor, battleModels[actor].centerPart, &work->place);
            PlayEffectSound(32, GetSoundPan(&work->place), 483);
        }
    }
    model_faces_read = roulette_targets;
    model_faces_drawn = roulette_choosable;
    actor = roulette_fighters[roulette_position];
    GetActorBonePosition(actor, battleModels[actor].centerPart, &work->place);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(&work->place, (s32 *)&work->corners[0], &work->cue, &work->flag);
    work->corners[3] = work->corners[0];
    work->corners[2] = work->corners[3];
    work->corners[1] = work->corners[2];
    packet = battle_packet_pointer;
    if (actor < PARTY_ACTORS) {
        work->corners[0].vx -= MARKER_WIDTH;
        work->corners[2].vx -= MARKER_WIDTH;
        AS_WORD(packet->u0) = 0x78480018;
        AS_WORD(packet->u1) = 0x4D0000;
        AS_WORD(packet->u2) = 0x1018;
        AS_WORD(packet->u3) = 0x1000;
    } else {
        work->corners[1].vx += MARKER_WIDTH;
        work->corners[3].vx += MARKER_WIDTH;
        AS_WORD(packet->u0) = 0x78480000;
        AS_WORD(packet->u1) = 0x4D0018;
        AS_WORD(packet->u2) = 0x1000;
        AS_WORD(packet->u3) = 0x1018;
    }
    work->corners[2].vy += MARKER_HEIGHT;
    work->corners[3].vy += MARKER_HEIGHT;
    AS_WORD(packet->x0) = AS_WORD(work->corners[0]);
    AS_WORD(packet->x1) = AS_WORD(work->corners[1]);
    AS_WORD(packet->x2) = AS_WORD(work->corners[2]);
    AS_WORD(packet->x3) = AS_WORD(work->corners[3]);
    setlen(packet, 9);
    setColour0(packet, 0x808080);
    setcode(packet, 0x2E);
    addPrim(&battle_frame->depths[3], packet);
    packet++;
    battle_packet_pointer = packet;
    if (roulette_stopped_frames != 0) {
        if (roulette_stopped_frames == STOPPED_CREATURE) {
            creature = START_TASK(RunDeathSentence);
            creature->place = task->place;
            creature->stepX = task->stepX;
        }
        if (roulette_stopped_frames >= STOPPED_END) {
            task->state = -1;
        }
        roulette_stopped_frames++;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_sennkoku 801B0650 SetUpRoulette
 * WHAT IT DOES: Sets the skill up.
 * HOW: Ends the task it runs in. For Roulette it lists the fighters that can be chosen and are alive, and starts the marker at a random one. For
 *      Death Sentence the creature starts at once. Either task gets the place and the turn of the target.
 * Entry: nothing; the target and which of the skills it is are in globals. Exit: nothing.
 */
void SetUpRoulette(void)
{
    ShownEffectTask *task;
    u32 choosable;
    s32 count;
    s32 i;

    task = RUNNING_TASK;
    task->state = -1;
    if (roulette_with_marker) {
        task = START_TASK(RunRouletteMarker);
        GetActorBonePosition(roulette_target, battleModels[roulette_target].attachPart10, &task->place);
        task->stepX = battleModels[roulette_target].turn.vy;
        choosable = targetable_actors[0] & ~dead_actors[0];
        roulette_choosable = choosable;
        for (i = 0, count = 0; i < ACTORS; i++) {
            if (choosable & 1 << i) {
                roulette_fighters[count] = i;
                count++;
            }
        }
        roulette_fighter_count = count;
        roulette_position = rand() % count;
        roulette_steps = 0;
        roulette_wait = roulette_waits[roulette_steps];
        roulette_stopped_frames = 0;
    } else {
        task = START_TASK(RunDeathSentence);
        GetActorBonePosition(roulette_target, battleModels[roulette_target].attachPart10, &task->place);
        task->stepX = battleModels[roulette_target].turn.vy;
    }
}

/*
 * @routine m_sennkoku 801B089C BeginRoulette
 * WHAT IT DOES: Starts the skill.
 * HOW: Sends the textures, takes the first of the targets and starts the scene.
 * Entry: the targets as bits. Exit: the targets and the first of them in globals.
 */
void BeginRoulette(s32 targets)
{
    s32 count;
    s32 i;

    EffectTexturesLoad(roulette_textures, 0, 0, 0);
    roulette_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            count++;
            if (count == 1) {
                roulette_target = i;
            }
        }
    }
    StartEffectTask(SetUpRoulette);
}
