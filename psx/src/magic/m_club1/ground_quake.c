/* The attack of the card of clubs: a block that comes out of the ground under the target. */
#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000

#define LARGEST_BLOCK 1900
#define GROW_FRAMES 8
#define SINK_FRAME 14
#define CARD_LANDS_FRAME 90

extern u8 club_quake_textures[];
extern s32 club_quake_block_model[];
extern void *club_quake_packet_pointer;
extern MovingEffectTask *club_quake_packet_task;
extern s32 club_quake_targets;
extern s32 club_quake_target;
extern s32 club_quake_attacker;

extern void ClubQuakePacketBufferTask(void);
extern void RunClubQuakeCard(void);
extern void NoteClubQuakePlaces(void);

/*
 * @routine m_club1 801B0F9C DrawClubQuakeBlock
 * WHAT IT DOES: Draws the block at the target.
 * HOW: It grows for eight frames, stays for six and shrinks for eight. The hit comes in the frame in which it begins to shrink.
 * Entry: nothing; the running task has the place, the radius in stepX, its step in stepY and the target in stepZ. Exit: the packet pointer moves
 *        on.
 */
void DrawClubQuakeBlock(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 size;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    size = (task->step.vx << 12) / 600;
    scale.vx = scale.vy = scale.vz = size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_quake_block_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0;
    request->palette = 0;
    club_quake_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_quake_packet_pointer);
    if (task->frame >= 22) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == SINK_FRAME) {
            ShowTargetHit(task->step.vz);
        }
        if (task->frame < GROW_FRAMES) {
            task->step.vx += task->step.vy;
        } else if (task->frame >= SINK_FRAME) {
            task->step.vx -= task->step.vy;
        }
        task->frame++;
    }
}

/*
 * @routine m_club1 801B1174 StartClubQuakeBlock
 * WHAT IT DOES: Puts the block on the ground under the target.
 * HOW: It gets 224 wider than the target's body, but at most 1900, in eight equal steps.
 * Entry: the target's number. Exit: nothing.
 */
void StartClubQuakeBlock(s32 target)
{
    MovingEffectTask *made;

    made = &effect_tasks[StartEffectTask(DrawClubQuakeBlock)];
    GetActorBonePosition(target, battleModels[target].centerPart, &made->place);
    made->place.vy = 0;
    made->step.vx = 0;
    made->step.vy = battleModels[target].bodyRadius + 224;
    if (made->step.vy > LARGEST_BLOCK) {
        made->step.vy = LARGEST_BLOCK;
    }
    made->step.vy = made->step.vy / GROW_FRAMES;
    made->step.vz = target;
}

/*
 * @routine m_club1 801B1258 PlayClubQuakeBlock
 * WHAT IT DOES: Starts the block and its sound.
 * HOW: The sound comes from the side where the targets stand.
 * Entry: the target's number and the attacker's, which is not used. Exit: nothing.
 */
void PlayClubQuakeBlock(s32 target, s32 attacker)
{
    StartClubQuakeBlock(target);
    PlayEffectSound(32, GetTargetsSoundPan(club_quake_targets), 71);
}

/*
 * @routine m_club1 801B1298 AwaitClubQuakeCard
 * WHAT IT DOES: A task that starts the attack when the card has reached the target.
 * HOW: Waits until frame 90.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void AwaitClubQuakeCard(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == CARD_LANDS_FRAME) {
            PlayClubQuakeBlock(club_quake_target, club_quake_attacker);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_club1 801B131C BeginClubQuake
 * WHAT IT DOES: Starts the card and the attack that follows it.
 * HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
 * Entry: nothing. Exit: this task ends.
 */
void BeginClubQuake(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(club_quake_target, battleModels[club_quake_target].centerPart, &place);
    task = &effect_tasks[StartEffectTask(RunClubQuakeCard)];
    task->place = place;
    NoteClubQuakePlaces();
    task = &effect_tasks[StartEffectTask(AwaitClubQuakeCard)];
    task->place = place;
}

/*
 * @routine m_club1 801B1418 StartClubQuake
 * WHAT IT DOES: Gets the attack with a card ready.
 * HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
 * Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
 */
void StartClubQuake(s32 targets, s32 attacker)
{
    s32 i;
    s32 count;

    club_quake_packet_task = &effect_tasks[StartEffectTask(ClubQuakePacketBufferTask)];
    EffectTexturesLoad(club_quake_textures, 0, 0, 0);
    club_quake_targets = targets;
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                club_quake_target = i;
            }
        }
    }
    club_quake_attacker = attacker;
    StartEffectTask(BeginClubQuake);
}
