/* The enemy attack whose program is called heatbu: puffs stream from the attacker's mouth down to the targets for half a second, and
 * the stage goes red. */
#include "special_effects.h"

#define PUFF_FRAMES 19
#define ATTACK_SOUND 357

/* The colour the stage goes to and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0 the stage as it is, 0x1000 only the colour */
} StageColour;

#define STAGE ((StageColour *)&stage_colour_red)

extern u8 heatbu_textures[];
extern TintedSpriteRequest heatbu_puff_request;
extern void *heatbu_packet_pointer;
extern MovingEffectTask *heatbu_packet_task;
extern s32 heatbu_targets;
extern s32 heatbu_attacker;
extern SVECTOR heatbu_mouth;

extern void HeatbuPacketBufferTask(void);
void DrawHeatbuPuff(void);
void RunHeatbu(void);
void PlaceHeatbuStream(void);

/*
 * @routine m_heatbu 801B0074 DrawHeatbuPuff
 * WHAT IT DOES: Moves and draws one puff of the stream.
 * HOW: The puff drifts sideways for 17 frames. It falls from frame 7 on, and from frame 16 on half as fast with each frame. It grows
 *      for 11 frames and gets darker from frame 10 on.
 * Entry: nothing; the running task has the place, the step, the size in valueC and its growth in stepC. Exit: nothing.
 */
void DrawHeatbuPuff(void)
{
    ShownEffectTask *task;
    u8 shade;

    task = RUNNING_TASK;
    if (task->frame >= 10) {
        shade = 128 - (task->frame - 10) * 16;
    } else {
        shade = 128;
    }
    heatbu_puff_request.colour.r = heatbu_puff_request.colour.g = heatbu_puff_request.colour.b = shade;
    PlaceScaledBillboard(&task->place, task->valueC, -(task->valueC >> 2));
    heatbu_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&heatbu_puff_request, battle_frame->depths, 12, heatbu_packet_pointer);
    if (task->frame >= PUFF_FRAMES - 1) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 17) {
            task->place.vx += task->stepX;
            task->place.vz += task->stepZ;
        }
        if (task->frame >= 7) {
            task->place.vy += task->stepY;
            if (task->frame >= 16) {
                task->stepY >>= 1;
            }
        }
        if (task->frame < 11) {
            task->valueC += task->stepC;
        }
        task->frame++;
    }
}

/*
 * @routine m_heatbu 801B0214 RunHeatbu
 * WHAT IT DOES: Runs the attack frame by frame.
 * HOW: Frames 2 to 32 send off one puff each, from the attacker's mouth to a random place in a box around the targets. The stage turns
 *      red over 8 frames and back from frame 47 on. Frame 45 tells the battle of the hits, frame 55 ends the task and the sound.
 * Entry: nothing; the running task has the middle of the box in its place, half its width in stepX, its width in stepY, how far it
 *        lies above that middle in stepZ, its height in valueB, and the puffs' last size in valueC. Exit: nothing.
 */
void RunHeatbu(void)
{
    ShownEffectTask *task;
    ShownEffectTask *puff;
    s32 i;
    s32 x, y, z;
    s32 swell;
    s16 fade;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame > 1 && task->frame < 33) {
            for (i = 0; i < 1; i++) {
                puff = START_TASK(DrawHeatbuPuff);
                puff->place = heatbu_mouth;
                x = task->place.vx + rand() % task->stepY - task->stepX;
                y = task->place.vy - rand() % task->valueB + task->stepZ;
                z = task->place.vz + rand() % task->stepY - task->stepX;
                puff->stepX = (x - heatbu_mouth.vx) / 17;
                puff->stepY = (y - heatbu_mouth.vy) / 9;
                puff->stepZ = (z - heatbu_mouth.vz) / 17;
                if (puff->stepY > 0) {
                    puff->stepY = -puff->stepY;
                }
                puff->valueC = 0;
                swell = rand() % 0x1000 + 0x800;
                puff->stepC = (task->valueC * swell >> 12) / 11;
            }
        }
        if (task->frame < 8) {
            STAGE->r = 32;
            STAGE->g = STAGE->b = 0;
            fade = task->frame * 320;
        } else if (task->frame >= 47) {
            fade = 0xA00 - (task->frame - 47) * 320;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0xA00;
        }
        if (task->frame == 45) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & heatbu_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 55) {
            PlayEffectSound(32, GetTargetsSoundPan(heatbu_targets), 0);
            fade = 0;
            STAGE->r = 0;
            task->state = -1;
        }
        STAGE->level = fade;
        task->frame++;
    }
}

/*
 * @routine m_heatbu 801B05CC PlaceHeatbuStream
 * WHAT IT DOES: Finds where the stream comes from and goes to, and starts it.
 * HOW: The stream leaves from the attacker's body part 8. The box it goes to is 0x1000 wide and lies over the middle of the targets.
 * Entry: nothing; the targets and the attacker are in the globals. Exit: nothing; the task ends at once.
 */
void PlaceHeatbuStream(void)
{
    ShownEffectTask *tasks;
    ShownEffectTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(heatbu_attacker, battleModels[heatbu_attacker].attachPart8, &heatbu_mouth);
    number = StartEffectTask(RunHeatbu);
    tasks = (ShownEffectTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(heatbu_targets, &task->place);
    task->place.vy = -0x600;
    task->stepX = 0x800;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->place.vy >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->stepZ += task->stepZ;
    task->valueC = 0xA3D;
}

/*
 * @routine m_heatbu 801B06CC StartHeatbuTasks
 * WHAT IT DOES: Loads the texture and starts the attack with its sound.
 * HOW: The task that changes the packet buffer comes first, then the one that places the stream.
 * Entry: targets: the mask of the actors that are hit. attacker: the actor who attacks. Exit: nothing.
 */
void StartHeatbuTasks(s32 targets, s32 attacker)
{
    heatbu_packet_task = &effect_tasks[StartEffectTask(HeatbuPacketBufferTask)];
    EffectTexturesLoad(heatbu_textures, 0, 0, 0);
    StartEffectTask(PlaceHeatbuStream);
    heatbu_targets = targets;
    heatbu_attacker = attacker;
    PlayEffectSound(32, GetTargetsSoundPan(targets), ATTACK_SOUND);
}
