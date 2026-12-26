/* A blue laser: ten rays that swing out from the attacker and come together at the target, each leaving a trail of pieces. */
/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define LASER_PIECES 500
#define PIECE_FRAMES 8
#define PIECE_HALF_HEIGHT 20
#define RAYS 10

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[9];
    u8 attachPart10;            /* 035: the part the rays are aimed at in height */
    u8 unk036[0xB66];
} LaserActor;

/* One short piece of a ray's trail. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 age;                    /* 02 */
    SVECTOR from;               /* 04 */
    SVECTOR to;                 /* 0C */
} LaserPiece;

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

extern LaserActor battleModels[];
extern u8 singleTargetActor;

extern u8 blue_laser_textures[];
extern LongAnimation blue_laser_light_animation;
extern s16 blue_laser_winding_side;
extern SpriteFrameRequest blue_laser_light_request;
extern LaserPiece blue_laser_pieces[];
extern void *blue_laser_next_packet;

extern s32 ratan2(s32 y, s32 x);
extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, s16 *sa, s16 *sb, s16 *sc, s16 *sd, s32 *cue, s32 *flag);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void ForEachTarget(s32 targets, s32 caster, s32 pause, void (*start)(s32 target, s32 caster));

extern void BlueLaserPacketBufferTask(void);
extern void DrawBlueLaserSpark(void);
extern void GetBlueLaserRayPlace(ShownEffectTask *task, SVECTOR *end);
extern void StartBlueLaserOnTarget(s32 target, s32 caster);

/*
 * @routine m_laser2 801B009C DrawBlueLaserLight
 * WHAT IT DOES: A task that draws the light where the rays leave the attacker.
 * HOW: A sprite one and a half times its size with the turn of the task, for eight frames. Its pictures begin again when there are fewer.
 * Entry: nothing; the running task has the place and the turn. Exit: nothing.
 */
void DrawBlueLaserLight(void)
{
    MATRIX matrix;
    VECTOR scale = {0x1800, 0x1800, 0x1800, 0};
    ShownEffectTask *task;

    task = RUNNING_TASK;
    RotMatrixYXZ((SVECTOR *)&task->stepX, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    blue_laser_light_request.frame = task->frame % blue_laser_light_animation.frames;
    blue_laser_next_packet = DrawEffectSpriteFrame(&blue_laser_light_request, battle_frame->depths, 12, blue_laser_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser2 801B02B4 TakeBlueLaserPiece
 * WHAT IT DOES: Takes a free piece for a ray's trail.
 * HOW: Goes through the list from its start.
 * Entry: nothing. Exit: the piece, with its age at 0, or 0 when all are in use.
 */
LaserPiece *TakeBlueLaserPiece(void)
{
    s16 i;

    for (i = 0; i < LASER_PIECES; i++) {
        if (!blue_laser_pieces[i].inUse) {
            blue_laser_pieces[i].inUse = 1;
            blue_laser_pieces[i].age = 0;
            return &blue_laser_pieces[i];
        }
    }
    return 0;
}

/*
 * @routine m_laser2 801B0340 DrawBlueLaserPieces
 * WHAT IT DOES: Draws all pieces of the trails.
 * HOW: Each is a half clear upright band, 40 high, between its two ends. Blue goes down with the age and green is half of it.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawBlueLaserPieces(void)
{
    SVECTOR corners[4];
    s32 cue;
    s32 flag;
    s16 i;
    s16 shade;
    LaserPiece *piece;
    POLY_G4 *band;
    s32 depth;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    for (i = 0; i < LASER_PIECES; i++) {
        if (blue_laser_pieces[i].inUse) {
            piece = &blue_laser_pieces[i];
            band = blue_laser_next_packet;
            corners[0].vx = piece->from.vx;
            corners[0].vy = piece->from.vy + PIECE_HALF_HEIGHT;
            corners[0].vz = piece->from.vz;
            corners[2].vx = piece->from.vx;
            corners[2].vy = piece->from.vy - PIECE_HALF_HEIGHT;
            corners[2].vz = piece->from.vz;
            corners[1].vx = piece->to.vx;
            corners[1].vy = piece->to.vy + PIECE_HALF_HEIGHT;
            corners[1].vz = piece->to.vz;
            corners[3].vx = piece->to.vx;
            corners[3].vy = piece->to.vy - PIECE_HALF_HEIGHT;
            corners[3].vz = piece->to.vz;
            depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], &band->x0, &band->x1, &band->x2, &band->x3, &cue, &flag);
            if (depth > 0) {
                band->code = 0x3A;
                band->tag = 0x08000000;
                shade = 128 - blue_laser_pieces[i].age * 16;
                band->r0 = band->r1 = band->r2 = band->r3 = 0;
                band->g0 = band->g1 = band->g2 = band->g3 = shade >> 1;
                band->b0 = band->b1 = band->b2 = band->b3 = shade;
                AddPrim(battle_frame->depths + (depth >> 2), band);
                blue_laser_next_packet = band + 1;
            }
        }
    }
}

/*
 * @routine m_laser2 801B0558 RunBlueLaserPieces
 * WHAT IT DOES: Draws the trails for 30 frames and lets their pieces get old.
 * HOW: A piece lasts 8 frames.
 * Entry: nothing; the running task counts the frames. Exit: pieces are free again.
 */
void RunBlueLaserPieces(void)
{
    ShownEffectTask *task;
    s16 i;

    task = RUNNING_TASK;
    DrawBlueLaserPieces();
    if (!battle_paused) {
        for (i = 0; i < LASER_PIECES; i++) {
            if (blue_laser_pieces[i].inUse) {
                if (++blue_laser_pieces[i].age == PIECE_FRAMES) {
                    blue_laser_pieces[i].inUse = 0;
                }
            }
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser2 801B06EC MoveBlueLaserRay
 * WHAT IT DOES: Moves one ray and leaves a piece of its trail behind.
 * HOW: For 10 frames it flies to the target and swings out from its way by a sine. Then it goes round the target in a circle that gets narrower.
 *      The piece goes from the ray's place before the move to the one after it.
 * Entry: nothing; the running task is the ray. Exit: one more piece is in use, if one was free.
 */
void MoveBlueLaserRay(void)
{
    VECTOR unused;              /* the original leaves room for it */
    ShownEffectTask *task;
    LaserPiece *piece;

    task = RUNNING_TASK;
    if (!battle_paused) {
        piece = TakeBlueLaserPiece();
        if (piece) {
            GetBlueLaserRayPlace(task, &piece->from);
        }
        if (task->frame < 10) {
            task->place.vx += task->stepX;
            task->place.vy += task->stepY;
            task->place.vz += task->stepZ;
            task->valueD = rsin(task->frame * 200) * task->stepD >> 12;
        } else {
            task->valueC += task->stepC;
            task->valueD -= task->valueD / 16;
        }
        if (piece) {
            GetBlueLaserRayPlace(task, &piece->to);
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser2 801B082C RunBlueLaserEffect
 * WHAT IT DOES: Runs the effect on one target.
 * HOW: The first frame starts the light, 400 before the attacker, and ten rays that reach the target after 10 frames, one above the other. Every
 *      second one goes round the other way. In frame 10 the target is hit, and in the four after that sparks fly around it.
 * Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
 */
void RunBlueLaserEffect(void)
{
    SVECTOR way;
    SVECTOR held;
    MATRIX matrix;
    s32 flag;
    ShownEffectTask *part;
    s16 i;
    s16 height;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            part = START_TASK(DrawBlueLaserLight);
            part->stepX = part->stepZ = 0;
            part->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
            way.vx = way.vy = 0;
            way.vz = 400;
            RotMatrixYXZ((SVECTOR *)&part->stepX, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&way, &way, &flag);
            part->place.vx = task->place.vx + way.vx;
            part->place.vy = task->place.vy + way.vy;
            part->place.vz = task->place.vz + way.vz;
            part->stepY -= 0x400;
            GetActorBonePosition(task->valueE, battleModels[task->valueE].attachPart10, &held);
            height = held.vy - 200;
            for (i = 0; i < RAYS; i++) {
                part = START_TASK(MoveBlueLaserRay);
                part->place.vx = task->place.vx + way.vx;
                part->place.vy = task->place.vy + way.vy;
                part->place.vz = task->place.vz + way.vz;
                part->stepX = (task->stepX - part->place.vx) / 10;
                part->stepY = (height / RAYS * i - part->place.vy) / 10;
                part->stepZ = (task->stepZ - part->place.vz) / 10;
                if (!(i % 2)) {
                    part->valueC = rand() % 512 - 256;
                    part->stepC = blue_laser_winding_side * 384;
                } else {
                    part->valueC = rand() % 512 + 0x700;
                    part->stepC = blue_laser_winding_side * -384;
                }
                part->valueD = 0;
                part->stepD = (rsin(i * 204) * 900 >> 12) + 300;
            }
        }
        if (task->frame == 10) {
            ShowTargetHit(task->valueE);
        }
        if (task->frame > 10 && task->frame < 15) {
            part = START_TASK(DrawBlueLaserSpark);
            GetActorBonePosition(task->valueE, battleModels[singleTargetActor].centerPart, &part->place);
            part->place.vx += rand() % 1000 - 500;
            part->place.vy += rand() % 1000 - 500;
            part->place.vz += rand() % 1000 - 500;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser2 801B0E20 StartBlueLaserOnTargets
 * WHAT IT DOES: Starts the effect: its packets, its textures, its sound, and one task for each target, four frames apart.
 * HOW: All pieces are free at first.
 * Entry: the targets, one bit for each actor; the attacker. Exit: the running tasks.
 */
void StartBlueLaserOnTargets(s32 targets, s32 caster)
{
    s16 i;

    StartEffectTask(BlueLaserPacketBufferTask);
    EffectTexturesLoad(blue_laser_textures, 0, 0, 0);
    ForEachTarget(targets, caster, 4, StartBlueLaserOnTarget);
    PlayBattleSoundAtActor(108, caster, 64);
    for (i = 0; i < LASER_PIECES; i++) {
        blue_laser_pieces[i].inUse = 0;
    }
}
