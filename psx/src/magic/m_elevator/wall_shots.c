/* The shots that hit the round glass wall of the lift: the shot sweeps along the wall, each hit breaks shards out of it on both sides, with a
 * puff and a bright star. */
#include "../m_dokufuki/battle_effect_calls.h"

#define SHARDS 600
#define SHARDS_A_HIT 20
#define SHARD_FRAMES 15
#define STAR_CORNERS 8
#define SHOT_FRAMES 45
#define WALL_SIDE (-3300)               /* where the shot ends when it does not go through the round wall */

/* One flying piece of glass. */
typedef struct {
    s16 time;                   /* 00: frames left, 0 is free */
    s16 unk02;
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    SVECTOR turn;               /* 14 */
    SVECTOR spin;               /* 1C */
} WallShard;

/* A shard's drawing command. */
typedef struct {
    u32 tag, colour;
    u32 point0, point1, point2;
} ShardPacket;

/* One point of the star with a colour for each corner. */
typedef struct {
    u32 tag, colour0;
    u32 point0, colour1;
    u32 point1, colour2;
    u32 point2;
} StarPacket;

/* What draws a shard, in the fast RAM. */
typedef struct {
    MATRIX matrix;              /* 00 */
    s32 depth;                  /* 20 */
    s32 flag;                   /* 24 */
} ShardWork;

#define SHARD_WORK ((ShardWork *)0x1F800000)

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of assembly is a statement of its
 * own. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_SetTurn(m) gte_Address12(m); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); GTE("ctc2 $14,$1"); \
    GTE("lw $13,8($12)"); GTE("lw $14,12($12)"); GTE("lw $15,16($12)"); \
    GTE("ctc2 $13,$2"); GTE("ctc2 $14,$3"); GTE("ctc2 $15,$4")
#define gte_SetPlace(m) gte_Address12(m); \
    GTE("lw $13,20($12)"); GTE("lw $14,24($12)"); GTE("ctc2 $13,$5"); GTE("lw $15,28($12)"); \
    GTE("ctc2 $14,$6"); GTE("ctc2 $15,$7")
#define gte_LoadColumn(a) gte_Address12(a); \
    GTE("lhu $13,0($12)"); GTE("lhu $14,6($12)"); GTE("lhu $15,12($12)"); \
    GTE("mtc2 $13,$9"); GTE("mtc2 $14,$10"); GTE("mtc2 $15,$11")
#define gte_TurnColumn() GTE("nop"); GTE("nop"); GTE("cop2 0x049E012")
#define gte_StoreColumn(a) gte_Address12(a); \
    GTE("mfc2 $13,$9"); GTE("mfc2 $14,$10"); GTE("mfc2 $15,$11"); \
    GTE("sh $13,0($12)"); GTE("sh $14,6($12)"); GTE("sh $15,12($12)")
#define gte_LoadPlace(a) gte_Address12(a); \
    GTE("lhu $14,4($12)"); GTE("lhu $13,0($12)"); GTE("sll $14,$14,16"); GTE("or $13,$13,$14"); \
    GTE("mtc2 $13,$0"); GTE("lwc2 $1,8($12)")
#define gte_MovePlace() GTE("nop"); GTE("nop"); GTE("cop2 0x0480012")
#define gte_StorePlace(a) gte_Address12(a); GTE("swc2 $9,0($12)"); GTE("swc2 $10,4($12)"); GTE("swc2 $11,8($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreCue(a) gte_Address12(a); GTE("swc2 $8,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")

/* Puts one matrix behind another. */
#define gte_JoinMatrices(first, second, result) \
    gte_SetTurn(first); \
    gte_LoadColumn(second); gte_TurnColumn(); gte_StoreColumn(result); \
    gte_LoadColumn((u8 *)(second) + 2); gte_TurnColumn(); gte_StoreColumn((u8 *)(result) + 2); \
    gte_LoadColumn((u8 *)(second) + 4); gte_TurnColumn(); gte_StoreColumn((u8 *)(result) + 4); \
    gte_SetPlace(first); \
    gte_LoadPlace((u8 *)(second) + 20); gte_MovePlace(); gte_StorePlace((u8 *)(result) + 20)

/* Puts three points on the screen and gives the average of their depths. */
#define gte_RotateAverage3(a, b, c, sa, sb, sc, cue, flag, depth) \
    gte_LoadCorners(a, b, c); \
    gte_TransformThree(); \
    gte_StorePoints(sa, sb, sc); \
    gte_StoreCue(cue); \
    gte_StoreFlag(flag); \
    gte_AverageThree(); \
    gte_StoreAverageDepth(depth)

extern SVECTOR wall_shot_circle_middle;
extern SVECTOR wall_shot_shard_corner_1;
extern SVECTOR wall_shot_shard_corner_2;
extern SVECTOR wall_shot_shard_corner_3;
extern SpriteFrameRequest wall_shot_puff_request;
extern SVECTOR wall_shot_star_middle;
extern SVECTOR wall_shot_shard_turn;
extern VECTOR wall_shot_shard_speed;
extern s32 wall_shot_sound_given;
extern SVECTOR wall_shot_near_hit;
extern SVECTOR wall_shot_far_hit;
extern SVECTOR wall_shot_way;
extern s32 wall_shot_missed;
extern WallShard wall_shot_shards[];
extern void *wall_shot_packets;
extern SVECTOR wall_shot_shooter;
extern s32 wall_shot_equation_b;
extern s32 wall_shot_equation_c;
extern s32 wall_shot_shooter_x;
extern s32 wall_shot_shooter_z;

extern void StartMachineGun(s32 target, s32 actor, FigurePart *part, s32 gunLength, s32 startDelay, s32 frames);
extern void WallShotPacketBufferTask(void);

/*
 * @routine m_elevator 801B0020 DrawWallShotShard
 * WHAT IT DOES: Draws one shard of glass and moves it on.
 * HOW: A half clear triangle with one colour that gets darker with the time left. The matrices are joined by the geometry processor, in the
 *      fast RAM. A shard outside the screen is not drawn. Its sideways speed goes down by a quarter each frame, and it falls.
 * Entry: the shard. Exit: the shard has one frame less; the packet pointer moves on if it was drawn.
 */
void DrawWallShotShard(WallShard *shard)
{
    MATRIX *matrix;
    s32 *depth;
    s32 *flag;
    ShardPacket *packet;
    s32 colour;

    matrix = &SHARD_WORK->matrix;
    depth = &SHARD_WORK->depth;
    flag = depth + 1;
    RotMatrixYXZ(&shard->turn, matrix);
    matrix->t[0] = shard->place.vx;
    matrix->t[1] = shard->place.vy;
    matrix->t[2] = shard->place.vz;
    gte_JoinMatrices(&battle_camera_matrix, matrix, matrix);
    gte_SetTurn(matrix);
    gte_SetPlace(matrix);
    packet = wall_shot_packets;
    gte_LoadCorners(&wall_shot_shard_corner_1, &wall_shot_shard_corner_2, &wall_shot_shard_corner_3);
    gte_TransformThree();
    gte_StoreFlag(flag);
    if (!(*flag & TOO_FAR_OUT)) {
        colour = shard->time * 128 / SHARD_FRAMES;
        colour = colour << 16 | 0x22000000 | colour << 8 | colour;
        gte_AverageThree();
        gte_StoreAverageDepth(depth);
        gte_StorePoints(&packet->point0, &packet->point1, &packet->point2);
        packet->tag = 0x04000000;
        packet->colour = colour;
        AddPrim(&battle_frame->depths[*depth >> 2], packet);
        wall_shot_packets = packet + 1;
    }
    shard->place.vx += shard->step.vx;
    shard->place.vy += shard->step.vy;
    shard->place.vz += shard->step.vz;
    shard->step.vx = shard->step.vx * 0xC00 >> 12;
    shard->step.vy += 200;
    shard->step.vz = shard->step.vz * 0xC00 >> 12;
    shard->turn.vx += shard->spin.vx;
    shard->turn.vy += shard->spin.vy;
    shard->turn.vz += shard->spin.vz;
    shard->time--;
}

/*
 * @routine m_elevator 801B0418 RunWallShotShards
 * WHAT IT DOES: Draws all shards that fly at the moment.
 * HOW: Goes through the 600 places. The task ends when no shard flies and at most two tasks are left.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void RunWallShotShards(void)
{
    MovingEffectTask *task;
    s32 flying;
    s32 i;

    task = &effect_tasks[current_effect_task];
    flying = 0;
    for (i = 0; i < SHARDS; i++) {
        if (wall_shot_shards[i].time) {
            DrawWallShotShard(&wall_shot_shards[i]);
            flying++;
        }
    }
    if (!flying && effect_task_count <= 2) {
        task->state = -1;
    }
}

/*
 * @routine m_elevator 801B04E0 TakeWallShotShard
 * WHAT IT DOES: Finds a free place for a shard and takes it.
 * HOW: The first one without time left. It gets 15 frames.
 * Entry: nothing. Exit: the shard. When none is free there is no answer, and the caller does not check for that.
 */
WallShard *TakeWallShotShard(void)
{
    s32 i;

    for (i = 0; i < SHARDS; i++) {
        if (!wall_shot_shards[i].time) {
            wall_shot_shards[i].time = SHARD_FRAMES;
            return &wall_shot_shards[i];
        }
    }
}

/*
 * @routine m_elevator 801B0528 DrawWallShotPuff
 * WHAT IT DOES: Draws the puff at a place where the shot hit.
 * HOW: The last four pictures of an animated sprite, with the palette of the request. It ends after 4 frames.
 * Entry: nothing; the running task holds the place and the size in valueC. Exit: the packet pointer moves on.
 */
void DrawWallShotPuff(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, puff->valueC, puff->valueC * -32 >> 12);
    wall_shot_puff_request.frame = puff->frame + 4 | 0x8000;
    DRAW_SPRITE(&wall_shot_puff_request, wall_shot_packets);
    puff->place.vy = puff->place.vy;
    puff->frame++;
    if (puff->frame >= 4) {
        puff->state = -1;
    }
}

/*
 * @routine m_elevator 801B05E4 DrawWallShotMark
 * WHAT IT DOES: Draws the bright star where the shot goes through the glass.
 * HOW: Eight triangles round the place, flat against the wall. The outer corners get a new distance each time and are black, the middle is grey.
 * Entry: the place. Exit: the packet pointer moves on.
 */
void DrawWallShotMark(SVECTOR *place)
{
    SVECTOR way;
    MATRIX matrix;
    SVECTOR ring[STAR_CORNERS];
    s32 cue;
    s32 flag;
    s32 depth;
    StarPacket *packet;
    s32 size;
    s32 i;

    way.vx = place->vx - wall_shot_circle_middle.vx;
    way.vy = 0;
    way.vz = place->vz - wall_shot_circle_middle.vz;
    BuildDirectionMatrix(&way, &matrix);
    matrix.t[0] = place->vx;
    matrix.t[1] = place->vy;
    matrix.t[2] = place->vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    for (i = 0; i < STAR_CORNERS; i++) {
        size = rand() % 500 + 1000;
        ring[i].vx = rsin(i * 0x1000 / STAR_CORNERS) * size >> 12;
        ring[i].vy = rcos(i * 0x1000 / STAR_CORNERS) * size >> 11;
        ring[i].vz = 0;
    }
    packet = wall_shot_packets;
    for (i = 0; i < STAR_CORNERS; i++) {
        packet->tag = 0x06000000;
        gte_RotateAverage3(&ring[i], &ring[i + 1 & 7], &wall_shot_star_middle, &packet->point0, &packet->point1, &packet->point2, &cue, &flag, &depth);
        packet->colour0 = 0x32000000;
        packet->colour1 = 0x30000000;
        packet->colour2 = 0x30808080;
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        packet++;
    }
    wall_shot_packets = packet;
}

/*
 * @routine m_elevator 801B0854 StartWallShotShards
 * WHAT IT DOES: Breaks 20 shards out of the glass where the shot goes through.
 * HOW: Each flies the shot's way, turned by a random angle about two axes, and tumbles at random. A puff starts at the place.
 * Entry: the place, the shot's way. Exit: 20 shards and one task more.
 */
void StartWallShotShards(SVECTOR *place, SVECTOR *way)
{
    SVECTOR unused;             /* never used; the original keeps room for it */
    MATRIX matrix;
    WallShard *shard;
    MovingEffectTask *puff;
    s32 i;

    for (i = 0; i < SHARDS_A_HIT; i++) {
        shard = TakeWallShotShard();
        shard->place.vx = place->vx;
        shard->place.vy = place->vy;
        shard->place.vz = place->vz;
        wall_shot_shard_turn.vy = rand() % 0x700 - 0x380;
        wall_shot_shard_turn.vx = rand() % 0x700 - 0x380;
        RotMatrixYXZ(&wall_shot_shard_turn, &matrix);
        ScaleMatrix(&matrix, &wall_shot_shard_speed);
        ApplyMatrixSV(&matrix, way, &shard->step);
        shard->turn.vx = shard->turn.vy = shard->turn.vz = 0;
        shard->spin.vx = (rand() & 0x3FF) - 0x200;
        shard->spin.vy = (rand() & 0x3FF) - 0x200;
        shard->spin.vz = (rand() & 0x3FF) - 0x200;
    }
    puff = &effect_tasks[StartEffectTask(DrawWallShotPuff)];
    puff->place = *place;
    puff->valueC = 0x1000;
}

/*
 * @routine m_elevator 801B0A10 CutShotWithRoundWall
 * WHAT IT DOES: Finds the two places where a shot goes through the round wall.
 * HOW: Solves the square equation of a line and a circle seen from above. The height follows from the same distance along the shot.
 * Entry: the shot's way, where the near and the far place go. Exit: 0, or -1 when the shot misses the circle; then nothing is written.
 */
s32 CutShotWithRoundWall(SVECTOR *way, SVECTOR *near, SVECTOR *far)
{
    s32 root;
    s32 distance;

    wall_shot_equation_b = (way->vx * wall_shot_shooter_x + way->vz * wall_shot_shooter_z) * 2 >> 12;
    root = wall_shot_equation_b * wall_shot_equation_b - (wall_shot_equation_c << 14);
    if (root < 0) {
        return -1;
    }
    root = SquareRoot0(root);
    distance = (-wall_shot_equation_b - root) / 2;
    near->vx = wall_shot_shooter.vx + (way->vx * distance >> 12);
    near->vy = wall_shot_shooter.vy + (way->vy * distance >> 12);
    near->vz = wall_shot_shooter.vz + (way->vz * distance >> 12);
    distance = (-wall_shot_equation_b + root) / 2;
    far->vx = wall_shot_shooter.vx + (way->vx * distance >> 12);
    far->vy = wall_shot_shooter.vy + (way->vy * distance >> 12);
    far->vz = wall_shot_shooter.vz + (way->vz * distance >> 12);
    return 0;
}

/*
 * @routine m_elevator 801B0BC0 RunWallShots
 * WHAT IT DOES: Lets the shots sweep along the wall, one each frame.
 * HOW: The angle grows for 45 frames and the height is random. Where the shot goes through the round wall, shards fly from both places, every
 *      other frame with a star, and the first hit gives a sound. A shot that misses the round wall makes a large puff on the flat side.
 * Entry: nothing; the running task holds the frame. Exit: shards, puffs and stars; the shot's way and hits in the globals.
 */
void RunWallShots(void)
{
    MovingEffectTask *task;
    MovingEffectTask *puff;
    s32 angle;
    s32 distance;

    task = &effect_tasks[current_effect_task];
    if (task->frame < SHOT_FRAMES) {
        angle = task->frame * 0x500 / SHOT_FRAMES;
        wall_shot_way.vx = rsin(angle - 0x300);
        wall_shot_way.vy = rand() % 512 - 256;
        wall_shot_way.vz = rcos(angle - 0x300);
        wall_shot_missed = CutShotWithRoundWall(&wall_shot_way, &wall_shot_near_hit, &wall_shot_far_hit);
        if (!wall_shot_missed) {
            StartWallShotShards(&wall_shot_near_hit, &wall_shot_way);
            StartWallShotShards(&wall_shot_far_hit, &wall_shot_way);
            if (!(task->frame & 1)) {
                DrawWallShotMark(&wall_shot_near_hit);
                DrawWallShotMark(&wall_shot_far_hit);
            }
            if (!wall_shot_sound_given) {
                PlayEffectSound(41, GetSoundPan(&wall_shot_near_hit), 551);
                wall_shot_sound_given = 1;
            }
        } else {
            distance = (WALL_SIDE - wall_shot_shooter.vx << 12) / wall_shot_way.vx;
            wall_shot_near_hit.vz = wall_shot_shooter.vz + (wall_shot_way.vz * distance >> 12);
            if (wall_shot_near_hit.vz > -0xDAC && wall_shot_near_hit.vz < 700) {
                wall_shot_near_hit.vx = WALL_SIDE;
                wall_shot_near_hit.vy = wall_shot_shooter.vy + (wall_shot_way.vy * distance >> 12);
                puff = &effect_tasks[StartEffectTask(DrawWallShotPuff)];
                puff->place = wall_shot_near_hit;
                puff->valueC = 0x4000;
            }
            if (!wall_shot_sound_given) {
                PlayEffectSound(40, GetSoundPan(&wall_shot_near_hit), 487);
            }
        }
    }
    task->frame++;
    if (task->frame >= SHOT_FRAMES) {
        task->state = -1;
    }
}

/*
 * @routine m_elevator 801B0EF0 StartWallShots
 * WHAT IT DOES: Starts the shots on the wall of the lift.
 * HOW: Puts the shooter at its place and works out the numbers of the circle that stay the same. It frees all shards, starts the tasks, and
 *      lets the two guns of actor 4 fire for 45 frames.
 * Entry: nothing. Exit: the tasks run.
 */
void StartWallShots(void)
{
    s32 i;

    wall_shot_shooter.vx = 0;
    wall_shot_shooter.vy = -1000;
    wall_shot_shooter.vz = -4500;
    wall_shot_shooter_x = wall_shot_shooter.vx - wall_shot_circle_middle.vx;
    wall_shot_shooter_z = wall_shot_shooter.vz - wall_shot_circle_middle.vz;
    wall_shot_equation_c = wall_shot_shooter_x * wall_shot_shooter_x + wall_shot_shooter_z * wall_shot_shooter_z - 0x895440 >> 12;
    for (i = 0; i < SHARDS; i++) {
        wall_shot_shards[i].time = 0;
    }
    StartEffectTask(WallShotPacketBufferTask);
    StartEffectTask(RunWallShots);
    StartEffectTask(RunWallShotShards);
    StartMachineGun(0, 0, &battleModels[4].parts[19], 1500, 0, SHOT_FRAMES);
    StartMachineGun(0, 0, &battleModels[4].parts[35], 1500, 0, SHOT_FRAMES);
}
