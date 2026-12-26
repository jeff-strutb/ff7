/* A knight: its model with its bones, the sparkles round it while it is white, and the trail of its weapon. */
#include "knights.h"

#define TRAIL_STEPS 8

/* The drawing command of a line of three shaded points, with its points as words. */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u32 point0;
    u8 r1, g1, b1, unk0F;
    u32 point1;
    u8 r2, g2, b2, unk17;
    u32 point2, pad;
} PsxShadedLine;

typedef struct {
    u32 tag, colour0;
    u32 point0, colour1;
    u32 point1, colour2;
    u32 point2, colour3;
    u32 point3;
} PsxShadedQuad;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR turn;               /* 0C */
    u8 unk14[12];
} SparkleTask;

typedef struct {
    MATRIX matrix;              /* 00 */
    s32 depth;                  /* 20 */
    s32 fade;                   /* 24 */
    s32 flag;                   /* 28 */
} SparkleWork;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR last0;              /* 04: the trail's edges in the frame before */
    SVECTOR last1;              /* 0C */
    WeaponTrail *trail;         /* 14 */
    Knight *knight;             /* 18 */
    s16 frames;                 /* 1C */
    u8 unk1E[2];
} WeaponTrailTask;

typedef struct {
    s32 depth;                  /* 00 */
    s32 fade;                   /* 04 */
    s32 flag;                   /* 08 */
    SVECTOR new0;               /* 0C: the edges in this frame */
    SVECTOR new1;               /* 14 */
    SVECTOR here0;              /* 1C: the edges at this step */
    SVECTOR here1;              /* 24 */
    SVECTOR middle;             /* 2C */
    SVECTOR before0;            /* 34: the edges at the step before */
    SVECTOR before1;            /* 3C */
    VECTOR way;                 /* 44 */
    u8 unk54[16];
    MATRIX matrix;              /* 64 */
    CVECTOR colour;             /* 84 */
} WeaponTrailWork;

typedef struct {
    s16 parent;                 /* 00 */
    s16 length;                 /* 02 */
    s32 model;                  /* 04: where its model is in the file, or 0 */
} SkeletonBone;

/* A knight's file: the models lie behind this. */
typedef struct {
    s16 lastBone;               /* 00 */
    s16 unk02;                  /* 02 */
    SkeletonBone bones[1];      /* 04 */
} KnightSkeleton;

/* Where the camera of a knight's space stands and what it looks at. */
typedef struct {
    SVECTOR eye;
    SVECTOR aim;
} KnightView;

extern VECTOR cameraUpDirection;
extern s16 knight_weapon_bones[];
extern s32 knight_table_colours[];
extern KnightView knight_views[];
extern SVECTOR sparkle_line[3];
extern SparkleWork *sparkle_work;
extern MATRIX knights_camera_space;
extern WeaponTrailWork *trail_work;
extern ModelDrawRequest knight_request;
extern EffectWork *knight_work;
extern s32 knight_count;

extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern s32 ReadAnimationFrame(KnightBone *bones, s32 place, s32 count, s32 *motion);
extern void BuildCameraMatrix(MATRIX *matrix, SVECTOR *aim, SVECTOR *eye, VECTOR *up);

/*
 * @routine m_knights 801B4B70 GetKnightsRelativeMatrix
 * WHAT IT DOES: Works out one matrix as seen from another. Nothing in the summon calls it.
 * HOW: Takes the difference of the places, turns it back by the first matrix, and turns the second matrix back as well.
 * Entry: the matrix to look from, the matrix looked at, where the result goes. Exit: the result.
 */
void GetKnightsRelativeMatrix(MATRIX *from, MATRIX *to, MATRIX *result)
{
    result->t[0] = to->t[0] - from->t[0];
    result->t[1] = to->t[1] - from->t[1];
    result->t[2] = to->t[2] - from->t[2];
    TransposeMatrix(from, result);
    ApplyMatrixLV(result, (VECTOR *)result->t, (VECTOR *)result->t);
    MulMatrix2(to, result);
}

/*
 * @routine m_knights 801B4BF8 RunKnightSparkle
 * WHAT IT DOES: Runs a sparkle near a knight: a short line, bright in its middle.
 * HOW: The line grows and shrinks once in eight frames, and turns by a random angle in each of them.
 * Entry: nothing; the running task holds the sparkle. Exit: the packet pointer moves on.
 */
void RunKnightSparkle(void)
{
    SparkleTask *task;
    PsxShadedLine *line;
    s32 height;

    task = (SparkleTask *)&effect_tasks[current_effect_task];
    height = rsin((task->frame << 12) / 8) * 100 >> 12;
    line = battle_packet_pointer;
    sparkle_line[0].vy = -(sparkle_line[2].vy = height);
    RotMatrixYXZ(&task->turn, &sparkle_work->matrix);
    SetRotMatrix(&knights_view);
    SetTransMatrix(&knights_view);
    RotTrans(&task->place, (VECTOR *)sparkle_work->matrix.t, &sparkle_work->flag);
    SetRotMatrix(&sparkle_work->matrix);
    SetTransMatrix(&sparkle_work->matrix);
    sparkle_work->depth = RotTransPers3(&sparkle_line[0], &sparkle_line[1], &sparkle_line[2],
        &line->point0, &line->point1, &line->point2, &sparkle_work->fade, &sparkle_work->flag);
    if (!(sparkle_work->flag & TOO_FAR_OUT)) {
        setlen(line, 7);
        setcode(line, 0x58);
        line->pad = 0x55555555;
        setColour0(line, 0x5A000000);
        setColour1(line, 0x808080);
        setColour2(line, 0);
        addPrim(&battle_frame->depths[sparkle_work->depth >> 2], line);
        battle_packet_pointer = line + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        } else {
            task->turn.vz += rand() % 0x400 + 0x200;
        }
    }
}

/*
 * @routine m_knights 801B4E78 RunKnightTrail
 * WHAT IT DOES: Draws the trail a knight's weapon leaves behind.
 * HOW: The two ends of the trail's edge are moved with the bone that holds the weapon. Between the last frame's edge and this one eight steps are
 *      made. At each step the edge's middle is set by the lengths of the two parts, and both ends are put back to their
 *      right distance from it, so the trail stays wide while the weapon turns. The older a step, the darker it is.
 * Entry: nothing; the running task holds the trail. Exit: the packet pointer moves on.
 */
void RunKnightTrail(void)
{
    WeaponTrailTask *task;
    Knight *knight;
    WeaponTrail *trail;
    PsxShadedQuad *quad;
    s32 near;
    s32 far;
    s32 nearShare;
    s32 farShare;
    s32 i;
    s32 part;
    s32 lastPart;

    task = (WeaponTrailTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    trail = task->trail;
    if (knight->flags & IN_CAMERA_SPACE) {
        SetRotMatrix(&knight->bones[knight->weaponBone].matrix);
        SetTransMatrix(&knight->bones[knight->weaponBone].matrix);
    } else {
        MakeMatrixRelative(&knights_view, &knight->bones[knight->weaponBone].matrix, &trail_work->matrix);
        SetRotMatrix(&trail_work->matrix);
        SetTransMatrix(&trail_work->matrix);
    }
    RotTrans(&trail->corner0, &trail_work->way, &trail_work->flag);
    trail_work->new0.vx = trail_work->way.vx;
    trail_work->new0.vy = trail_work->way.vy;
    trail_work->new0.vz = trail_work->way.vz;
    RotTrans(&trail->corner1, &trail_work->way, &trail_work->flag);
    trail_work->new1.vx = trail_work->way.vx;
    trail_work->new1.vy = trail_work->way.vy;
    trail_work->new1.vz = trail_work->way.vz;
    near = abs(trail->corner0.vz) * knight->size >> 12;
    far = abs(trail->corner1.vz) * knight->size >> 12;
    if (near + far) {
        nearShare = abs((near << 12) / (near + far));
        farShare = abs((far << 12) / (near + far));
    } else {
        nearShare = farShare = 0;
    }
    trail_work->before0 = task->last0;
    trail_work->before1 = task->last1;
    SetFarColor(0, 0, 0);
    lastPart = 0;
    if (task->frame >= 2) {
        if (knight->flags & IN_CAMERA_SPACE) {
            SetRotMatrix(&knights_camera_space);
            SetTransMatrix(&knights_camera_space);
        } else {
            SetRotMatrix(&knights_view);
            SetTransMatrix(&knights_view);
        }
        quad = battle_packet_pointer;
        for (i = 1; i <= TRAIL_STEPS; i++) {
            part = (i << 12) / TRAIL_STEPS;
            trail_work->here0.vx = task->last0.vx + ((trail_work->new0.vx - task->last0.vx) * part >> 12);
            trail_work->here0.vy = task->last0.vy + ((trail_work->new0.vy - task->last0.vy) * part >> 12);
            trail_work->here0.vz = task->last0.vz + ((trail_work->new0.vz - task->last0.vz) * part >> 12);
            trail_work->here1.vx = task->last1.vx + ((trail_work->new1.vx - task->last1.vx) * part >> 12);
            trail_work->here1.vy = task->last1.vy + ((trail_work->new1.vy - task->last1.vy) * part >> 12);
            trail_work->here1.vz = task->last1.vz + ((trail_work->new1.vz - task->last1.vz) * part >> 12);
            trail_work->middle.vx = (trail_work->here0.vx * farShare + trail_work->here1.vx * nearShare) >> 12;
            trail_work->middle.vy = (trail_work->here0.vy * farShare + trail_work->here1.vy * nearShare) >> 12;
            trail_work->middle.vz = (trail_work->here0.vz * farShare + trail_work->here1.vz * nearShare) >> 12;
            trail_work->way.vx = trail_work->here0.vx - trail_work->middle.vx;
            trail_work->way.vy = trail_work->here0.vy - trail_work->middle.vy;
            trail_work->way.vz = trail_work->here0.vz - trail_work->middle.vz;
            VectorNormal(&trail_work->way, &trail_work->way);
            trail_work->here0.vx = trail_work->middle.vx + (near * trail_work->way.vx >> 12);
            trail_work->here0.vy = trail_work->middle.vy + (near * trail_work->way.vy >> 12);
            trail_work->here0.vz = trail_work->middle.vz + (near * trail_work->way.vz >> 12);
            trail_work->way.vx = trail_work->here1.vx - trail_work->middle.vx;
            trail_work->way.vy = trail_work->here1.vy - trail_work->middle.vy;
            trail_work->way.vz = trail_work->here1.vz - trail_work->middle.vz;
            VectorNormal(&trail_work->way, &trail_work->way);
            trail_work->here1.vx = trail_work->middle.vx + (far * trail_work->way.vx >> 12);
            trail_work->here1.vy = trail_work->middle.vy + (far * trail_work->way.vy >> 12);
            trail_work->here1.vz = trail_work->middle.vz + (far * trail_work->way.vz >> 12);
            trail_work->depth = RotAverage4(&trail_work->before0, &trail_work->before1, &trail_work->here0, &trail_work->here1,
                &quad->point0, &quad->point1, &quad->point2, &quad->point3, &trail_work->fade, &trail_work->flag);
            if (!(trail_work->flag & TOO_FAR_OUT)) {
                quad->tag = 0x08000000;
                DpqColor(&trail->colour, 0x1000 - lastPart, &trail_work->colour);
                quad->colour0 = quad->colour1 = (*(u32 *)&trail_work->colour & 0xFFFFFF) | 0x3A000000;
                DpqColor(&trail->colour, 0x1000 - part, &trail_work->colour);
                quad->colour2 = quad->colour3 = *(u32 *)&trail_work->colour;
                AddPrim(&battle_frame->depths[trail_work->depth >> 2], quad);
                quad++;
            }
            lastPart = part;
            trail_work->before0 = trail_work->here0;
            trail_work->before1 = trail_work->here1;
        }
        battle_packet_pointer = quad;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= task->frames - 1) {
            task->state = -1;
        }
        task->last0 = trail_work->new0;
        task->last1 = trail_work->new1;
    }
}

/*
 * @routine m_knights 801B5670 StartKnightTrail
 * WHAT IT DOES: Starts the trail of a knight's weapon.
 * HOW: Takes a free task and gives it the knight, how long the trail lasts, and its edges and colour.
 * Entry: the knight, the frames, the trail. Exit: nothing.
 */
void StartKnightTrail(Knight *knight, s32 frames, WeaponTrail *trail)
{
    WeaponTrailTask *task;

    task = (WeaponTrailTask *)&effect_tasks[StartEffectTask(RunKnightTrail)];
    task->knight = knight;
    task->frames = frames;
    task->trail = trail;
}

/*
 * @routine m_knights 801B56D4 DrawKnight
 * WHAT IT DOES: Draws a knight, and lets it sparkle while it is not in its full colours.
 * HOW: Works out its matrix from its turn, its tilt, its place and its size, then every bone's from its parent's, and draws the bone's
 *      model. A fade goes to white. While there is one, two sparkles start at random places near the knight in each frame.
 * Entry: the knight. Exit: the bones' matrices; the packet pointer moves on.
 */
void DrawKnight(Knight *knight)
{
    s32 i;
    SparkleTask *sparkle;

    switch (knight->turnMode) {
    case LOOK_FROM_CENTER:
        knight_work->turn.vx = knight->place.vx - knight->turn.vx;
        knight_work->turn.vy = knight->place.vy - knight->turn.vy;
        knight_work->turn.vz = knight->place.vz - knight->turn.vz;
        BuildDirectionMatrix(&knight_work->turn, &knight_work->matrix);
        break;
    case LOOK_ALONG:
        knight_work->turn.vx = -knight->turn.vx;
        knight_work->turn.vy = -knight->turn.vy;
        knight_work->turn.vz = -knight->turn.vz;
        BuildDirectionMatrix(&knight_work->turn, &knight_work->matrix);
        break;
    default:
        RotMatrixYXZ(&knight->turn, &knight_work->matrix);
        break;
    }
    RotMatrixYXZ(&knight->tilt, &knight_work->second);
    MulMatrix(&knight_work->matrix, &knight_work->second);
    knight_work->matrix.t[0] = knight->place.vx;
    knight_work->matrix.t[1] = knight->place.vy;
    knight_work->matrix.t[2] = knight->place.vz;
    if (!(knight->flags & IN_CAMERA_SPACE)) {
        MakeMatrixRelative(&knight->space, &knight_work->matrix, &knight_work->second);
        knight->worldPlace.vx = knight_work->second.t[0];
        knight->worldPlace.vy = knight_work->second.t[1];
        knight->worldPlace.vz = knight_work->second.t[2];
        CompMatrix(&knights_view, &knight_work->second, &knight_work->matrix);
    }
    knight_work->scale.vx = knight_work->scale.vy = knight_work->scale.vz = knight->size;
    ScaleMatrix(&knight_work->matrix, &knight_work->scale);
    SetFarColor(255, 255, 255);
    knight_request.fade = knight->fade;
    for (i = 0; i < knight->boneCount; i++) {
        RotMatrixYXZ(&knight->bones[i].turn, &knight_work->second);
        knight_work->second.t[0] = knight->bones[i].place.vx;
        knight_work->second.t[1] = knight->bones[i].place.vy;
        knight_work->second.t[2] = knight->bones[i].place.vz;
        if (!i) {
            CompMatrix(&knight_work->matrix, &knight_work->second, &knight->bones[0].matrix);
        } else {
            CompMatrix(knight->bones[i].parent, &knight_work->second, &knight->bones[i].matrix);
        }
        knight_request.model = knight->models[i];
        if (knight_request.model) {
            SetRotMatrix(&knight->bones[i].matrix);
            SetTransMatrix(&knight->bones[i].matrix);
            battle_packet_pointer = DrawEffectModel(&knight_request, battle_frame->depths, 12, battle_packet_pointer);
        }
    }
    if (!battle_paused && knight->fade) {
        MakeMatrixRelative(&knights_view, &knight_work->matrix, &knight_work->matrix);
        for (i = 0; i < 2; i++) {
            sparkle = (SparkleTask *)&effect_tasks[StartEffectTask(RunKnightSparkle)];
            sparkle->place.vx = knight_work->matrix.t[0] + (rand() % 400 - 200);
            sparkle->place.vy = knight_work->matrix.t[1] + (rand() % 400 - 200);
            sparkle->place.vz = knight_work->matrix.t[2] + (rand() % 400 - 200);
            sparkle->turn.vx = sparkle->turn.vy = 0;
            sparkle->turn.vz = rand();
        }
    }
}

/*
 * @routine m_knights 801B5B24 AdvanceKnight
 * WHAT IT DOES: Moves a knight's bones on by one frame of its motion.
 * HOW: The battle's routine sets the bones' turns and gives how far the motion is. When that is 0 the motion is over and is not read again.
 * Entry: the knight. Exit: the bones' turns.
 */
void AdvanceKnight(Knight *knight)
{
    if (knight->motionPlace != -1) {
        knight->motionPlace = ReadAnimationFrame(knight->bones, knight->motionPlace, knight->boneCount, knight->motion);
        if (!knight->motionPlace) {
            knight->motionPlace = -1;
        }
    }
}

/*
 * @routine m_knights 801B5B7C SetupKnightBones
 * WHAT IT DOES: Gives a knight its bones.
 * HOW: Every bone begins at the end of its parent, which lies the parent's length along z. The file names a bone's model by its distance
 *      from the file's start; the highest bit does not count.
 * Entry: the bones' part of the knight's file, the knight. Exit: the knight's bones, lengths and models.
 */
void SetupKnightBones(KnightSkeleton *skeleton, Knight *knight)
{
    s32 i;
    s32 count;
    SkeletonBone *bone;

    count = knight->boneCount = skeleton->lastBone + 1;
    bone = skeleton->bones;
    for (i = 0; i < count; i++) {
        knight->bones[i].parent = &knight->bones[bone->parent].matrix;
        knight->bones[i].place.vx = knight->bones[i].place.vy = 0;
        knight->bones[i].place.vz = knight->lengths[bone->parent];
        knight->lengths[i] = bone->length;
        if (bone->model & 0x7FFFFFFF) {
            knight->models[i] = (s32 *)((u8 *)skeleton + (bone->model & 0x7FFFFFFF));
        } else {
            knight->models[i] = 0;
        }
        bone++;
    }
}

/*
 * @routine m_knights 801B5C5C StartKnight
 * WHAT IT DOES: Brings the next knight in.
 * HOW: Starts the task that moves it, waits for its file to be in memory, and sets the knight up from it. The space
 *      it moves in is that of a camera of its own, whose eye and aim are taken from a list and turned with the summon.
 * Entry: the knight's file, which of the two records it gets, the routine that moves it. Exit: the count of knights goes up.
 */
void StartKnight(s32 *file, Knight *knight, void (*run)(void))
{
    KnightTask *task;
    SVECTOR eye;
    SVECTOR aim;
    MATRIX view;

    task = (KnightTask *)&effect_tasks[StartEffectTask(run)];
    WaitForEffectLoad();
    SetupKnightBones((KnightSkeleton *)(file + file[1]), knight);
    knight->motion = file + file[2];
    knight->motionPlace = 0;
    knight->turn.vx = knight->turn.vy = knight->turn.vz = 0;
    knight->turnMode = TURN_AS_GIVEN;
    knight->tilt.vx = knight->tilt.vy = knight->tilt.vz = 0;
    knight->size = 0x1000;
    knight->weaponBone = knight_weapon_bones[knight_count];
    knight->fade = 0;
    knight->tableColour = knight_table_colours[knight_count];
    knight->flags = 0;
    task->knight = knight;
    ApplyMatrixSV(&knights_space, &knight_views[knight_count].eye, &eye);
    eye.vx += knights_space.t[0];
    eye.vy += knights_space.t[1];
    eye.vz += knights_space.t[2];
    ApplyMatrixSV(&knights_space, &knight_views[knight_count].aim, &aim);
    aim.vx += knights_space.t[0];
    aim.vy += knights_space.t[1];
    aim.vz += knights_space.t[2];
    BuildCameraMatrix(&view, &aim, &eye, &cameraUpDirection);
    CompMatrix(&view, &knights_space, &knight->space);
    knight_count++;
}
