/* The hit of Sled Fang and Blood Fang: shards that fly off the target, and the smoke of Blood Fang. */
#include "fang_limits.h"

#define SHARD_SIZE 3549
#define SLED_FANG_SHARDS 8              /* in each of three frames */
#define BLOOD_FANG_SHARDS 11
#define DOTS 18

extern SpriteFrameRequest blood_fang_smoke_request;
extern SpriteFrameRequest fang_shard_request;

void DrawFangShardsTask(void);

/*
 * @routine m_sldfang 801B1720 DrawBloodFangSmokeTask
 * WHAT IT DOES: Draws one cloud of smoke of Blood Fang and moves it.
 * HOW: The picture lies flat, turned with the attacker, and is twice as long as wide. It gets slower by a sixteenth in each frame. Eight pictures.
 * Entry: nothing; the running task is the cloud. Exit: the packet pointer moves on.
 */
void DrawBloodFangSmokeTask(void)
{
    SVECTOR turn;
    MATRIX world;
    MATRIX facing;
    VECTOR scale;
    MATRIX spare;               /* not used */
    FangTask *smoke;

    smoke = FANG_TASK(current_effect_task);
    blood_fang_smoke_request.frame = smoke->frame;
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = smoke->place.vx;
    world.t[1] = smoke->place.vy;
    world.t[2] = smoke->place.vz;
    turn.vx = 0;
    turn.vy = battleModels[fang_attacker].turnY;
    turn.vz = 0;
    RotMatrix(&turn, &facing);
    MulMatrix2(&facing, &world);
    scale.vx = scale.vz = smoke->number;
    scale.vy = scale.vx * 2;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    fang_packet_pointer = DrawEffectSpriteFrame(&blood_fang_smoke_request, battle_frame->depths, 12, fang_packet_pointer);
    if (smoke->frame >= 7) {
        smoke->state = -1;
    }
    if (!battle_paused) {
        smoke->place.vx += smoke->step.vx;
        smoke->place.vz += smoke->step.vz;
        smoke->step.vx -= smoke->step.vx >> 4;
        smoke->step.vz -= smoke->step.vz >> 4;
        smoke->frame++;
    }
}

/*
 * @routine m_sldfang 801B18FC DrawFangShardsTask
 * WHAT IT DOES: Draws one group of shards and moves them.
 * HOW: The shards stand in a list that goes round. Each faces the camera and gets slower by a sixteenth in each frame. The picture changes every
 *      four frames. While the battle is paused the first shard of the group is drawn in place of all.
 * Entry: nothing; the running task has the first shard and how many they are. Exit: the packet pointer moves on.
 */
void DrawFangShardsTask(void)
{
    MATRIX spareMatrix;         /* these three are not used */
    SVECTOR spareTurn;
    VECTOR spareScale;
    FangTask *group;
    s32 number;
    s32 i;

    group = FANG_TASK(current_effect_task);
    fang_shard_request.frame = group->frame / 4;
    number = group->number;
    for (i = 0; i < group->step.vx; i++) {
        PlaceScaledBillboard(&fang_shards[number].place, fang_shards[number].size, -(fang_shards[number].size >> 3));
        fang_packet_pointer = DrawEffectSpriteFrame(&fang_shard_request, battle_frame->depths, 12, fang_packet_pointer);
        if (battle_paused) {
            continue;
        }
        fang_shards[number].place.vx += fang_shards[number].stepX;
        fang_shards[number].place.vy += fang_shards[number].stepY;
        fang_shards[number].place.vz += fang_shards[number].stepZ;
        fang_shards[number].stepX -= fang_shards[number].stepX >> 4;
        fang_shards[number].stepY -= fang_shards[number].stepY >> 4;
        fang_shards[number].stepZ -= fang_shards[number].stepZ >> 4;
        number++;
        if (number >= SHARDS) {
            number = 0;
        }
    }
    if (group->frame >= 11) {
        group->state = -1;
    }
    if (!battle_paused) {
        group->frame++;
    }
}

/*
 * @routine m_sldfang 801B1B60 DrawFangShardDotsTask
 * WHAT IT DOES: Draws 18 shards as single grey dots and moves them. Nothing is known to start it.
 * HOW: A shard that is out of the view gets its mark, and none of the shards behind it is reached then. The dots do not get slower. The task ends
 *      after its fifth frame.
 * Entry: nothing; the running task has the first shard. Exit: the packet pointer moves on.
 */
void DrawFangShardDotsTask(void)
{
    s32 cue;
    s32 flag;
    FangTask *group;
    TILE_1 *packet;
    s32 number;
    s32 depth;
    s32 i;

    group = FANG_TASK(current_effect_task);
    packet = fang_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    number = group->number;
    for (i = 0; i < DOTS; i++) {
        if (fang_shards[number].hidden) {
            continue;
        }
        depth = RotTransPers(&fang_shards[number].place, (u32 *)&packet->x0, &cue, &flag);
        if (flag & TOO_FAR_OUT) {
            fang_shards[number].hidden = 1;
            continue;
        }
        setColour0(packet, 0x686868);
        setlen(packet, 2);
        setcode(packet, 0x6A);
        addPrim(&battle_frame->depths[depth >> 2], packet);
        packet++;
        if (battle_paused) {
            continue;
        }
        fang_shards[number].place.vx += fang_shards[number].stepX;
        fang_shards[number].place.vy += fang_shards[number].stepY;
        fang_shards[number].place.vz += fang_shards[number].stepZ;
        number++;
        if (number >= SHARDS) {
            number = 0;
        }
    }
    fang_packet_pointer = packet;
    if (group->frame >= 5) {
        group->state = -1;
    }
    if (!battle_paused) {
        group->frame++;
    }
}

/*
 * @routine m_sldfang 801B1E04 StartSledFangShardsTask
 * WHAT IT DOES: Throws the shards of Sled Fang off the target.
 * HOW: Eight in each of the first three frames, in one group. They fly towards the side the attacker came from, spread to all others, and start up to
 *      260 away from the middle. Speed and size are random. The task ends after frame 6.
 * Entry: nothing; the running task has the target's place. Exit: new shards and the tasks that draw them.
 */
void StartSledFangShardsTask(void)
{
    SVECTOR turn;
    MATRIX facing;
    VECTOR way;
    VECTOR spare;               /* not used */
    FangTask *task;
    FangTask *made;
    s32 number;
    s32 size;
    s32 value;
    s32 i;

    if (!battle_paused) {
        task = FANG_TASK(current_effect_task);
        if (task->frame >= 0 && task->frame <= 2) {
            size = SHARD_SIZE;
            number = fang_next_shard;
            made = FANG_TASK(StartEffectTask(DrawFangShardsTask));
            made->step.vx = SLED_FANG_SHARDS;
            made->number = number;
            turn.vx = 0;
            turn.vy = battleModels[fang_attacker].turnY;
            turn.vz = 0;
            RotMatrix(&turn, &facing);
            for (i = 0; i < SLED_FANG_SHARDS; i++) {
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = rand() % 0x1000 - 0x800;
                way.vz = -(rand() % 0x800 + 0x800);
                VectorNormal(&way, &way);
                ApplyMatrixLV(&facing, &way, &way);
                fang_shards[number].hidden = 0;
                value = rand() % 260;
                fang_shards[number].place.vx = task->place.vx + (value * way.vx >> 12);
                fang_shards[number].place.vy = task->place.vy + (value * way.vy >> 12);
                fang_shards[number].place.vz = task->place.vz + (value * way.vz >> 12);
                value = rand() % 120 + 290;
                fang_shards[number].stepX = value * way.vx >> 12;
                fang_shards[number].stepY = value * way.vy >> 12;
                fang_shards[number].stepZ = value * way.vz >> 12;
                value = rand() % 0xC00 + 0xC00;
                fang_shards[number].size = size * value >> 12;
                number++;
                if (number >= SHARDS) {
                    number = 0;
                }
            }
            fang_next_shard = number;
        }
        if (task->frame >= 6) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_sldfang 801B21B8 StartBloodFangBurstTask
 * WHAT IT DOES: Throws the smoke and the shards of Blood Fang.
 * HOW: In frames 1 to 4 four clouds each, near the ground on one side of the target, which drift off where the attacker looks. In the first three
 *      frames eleven shards each, made as those of Sled Fang. The task ends after frame 14.
 * Entry: nothing; the running task has the target's place. Exit: new shards and tasks.
 */
void StartBloodFangBurstTask(void)
{
    SVECTOR turn;
    MATRIX facing;
    VECTOR way;
    VECTOR side;
    FangTask *task;
    FangTask *smoke;
    FangTask *group;
    s32 number;
    s32 size;
    s32 spread;
    s32 value;
    s32 i;

    if (!battle_paused) {
        task = FANG_TASK(current_effect_task);
        if (task->frame >= 1 && task->frame <= 4) {
            size = 9011;
            turn.vx = 0;
            turn.vy = battleModels[fang_attacker].turnY;
            turn.vz = 0;
            RotMatrix(&turn, &facing);
            ApplyMatrixLV(&facing, &fang_look_axis, &way);
            spread = 0x600;
            for (i = 0; i < 4; i++) {
                smoke = FANG_TASK(StartEffectTask(DrawBloodFangSmokeTask));
                side.vx = rand() % 0x1000 - 0x800;
                side.vy = 0;
                side.vz = rand() % 0x800;
                VectorNormal(&side, &side);
                ApplyMatrixLV(&facing, &side, &side);
                value = (spread >> 1) + rand() % spread;
                smoke->place.vx = task->place.vx + (value * side.vx >> 12);
                smoke->place.vy = -80;
                smoke->place.vz = task->place.vz + (value * side.vz >> 12);
                value = rand() % 160 + 100;
                smoke->step.vx = value * way.vx >> 12;
                smoke->step.vy = 0;
                smoke->step.vz = value * way.vz >> 12;
                value = rand() % 0xC00 + 0xA00;
                smoke->number = size * value >> 12;
            }
        }
        if (task->frame >= 0 && task->frame <= 2) {
            size = SHARD_SIZE;
            number = fang_next_shard;
            group = FANG_TASK(StartEffectTask(DrawFangShardsTask));
            group->step.vx = BLOOD_FANG_SHARDS;
            group->number = number;
            turn.vx = 0;
            turn.vy = battleModels[fang_attacker].turnY;
            turn.vz = 0;
            RotMatrix(&turn, &facing);
            for (i = 0; i < BLOOD_FANG_SHARDS; i++) {
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = rand() % 0x1000 - 0x800;
                way.vz = -(rand() % 0x800 + 0x800);
                VectorNormal(&way, &way);
                ApplyMatrixLV(&facing, &way, &way);
                fang_shards[number].hidden = 0;
                value = rand() % 260;
                fang_shards[number].place.vx = task->place.vx + (value * way.vx >> 12);
                fang_shards[number].place.vy = task->place.vy + (value * way.vy >> 12);
                fang_shards[number].place.vz = task->place.vz + (value * way.vz >> 12);
                value = rand() % 120 + 290;
                fang_shards[number].stepX = value * way.vx >> 12;
                fang_shards[number].stepY = value * way.vy >> 12;
                fang_shards[number].stepZ = value * way.vz >> 12;
                value = rand() % 0xC00 + 0xC00;
                fang_shards[number].size = size * value >> 12;
                number++;
                if (number >= SHARDS) {
                    number = 0;
                }
            }
            fang_next_shard = number;
        }
        if (task->frame >= 14) {
            task->state = -1;
        }
        task->frame++;
    }
}
