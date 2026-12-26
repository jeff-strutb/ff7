/* The enemy skill Level 4 Suicide: a fuse burns along the ground from the attacker to every target, which then blows up. */
#include "suicide_fuse.h"

/* How often the fuse is brighter by one step until it has its colour. */
#define FUSE_COLOUR_STEP 0x60606
#define FUSE_COLOUR 0x303030

/* MovingEffectTask.valueC of a fuse */
#define FUSE_APPEARS 0
#define FUSE_WAITS 1
#define FUSE_BURNS 2
#define FUSE_BLOWS_UP 3
#define FUSE_AFTER_BLAST 4
#define FUSE_HITS 5
#define FUSE_ENDS 6

/* The working memory in the fast RAM while a fuse is laid. */
typedef struct {
    u8 unk00[0x10];             /* 00 */
    SVECTOR straight;           /* 10: a place on the straight way */
    SVECTOR end;                /* 18 */
    SVECTOR place;              /* 20: that place moved to the side */
    u8 unk28[0x38];             /* 28 */
    s32 stepLength;             /* 60 */
    s32 swing;                  /* 64: how far to the side the fuse goes */
    s32 angle;                  /* 68: of that swing */
    u8 unk6C[0xC];              /* 6C */
    s32 angleStep;              /* 78 */
    u8 unk7C[0x44];             /* 7C */
    VECTOR way;                 /* C0: from the last place to this one */
    VECTOR step;                /* D0 */
    VECTOR side;                /* E0 */
    VECTOR axis;                /* F0 */
} FuseLayWork;

extern u8 level4_suicide_textures[];
extern VECTOR level4_suicide_section_way;
extern SpriteFrameRequest level4_suicide_blast_request;
extern s32 *level4_suicide_packet_task;
extern SVECTOR level4_suicide_origin;
extern s32 level4_suicide_fuse_count;
extern Fuse level4_suicide_fuses[];

extern void Level4SuicidePacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);

/*
 * @routine m_lv4jibak 801B04A8 DrawLevel4SuicideBlast
 * WHAT IT DOES: Draws one blast at the end of the fuse.
 * HOW: One picture for each frame. It ends after frame 11. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawLevel4SuicideBlast(void)
{
    MovingEffectTask *blast;

    blast = &effect_tasks[current_effect_task];
    level4_suicide_blast_request.frame = blast->frame;
    PlaceScaledBillboard(&blast->place, blast->step.vx, -(blast->step.vx >> 3));
    DRAW_SPRITE(&level4_suicide_blast_request, level4_suicide_packet_pointer);
    if (blast->frame >= 11) {
        blast->state = -1;
    }
    if (!battle_paused) {
        blast->frame++;
    }
}

/*
 * @routine m_lv4jibak 801B0574 RunLevel4SuicideFuse
 * WHAT IT DOES: Runs one fuse, from its appearing to the blast.
 * HOW: It goes through states. The fuse gets brighter for 7 frames, waits to frame 11 and then burns by one section in every frame, with sparks. At
 *      the end the sound plays and two blasts start in every frame, at random places in the target and of random size. Then the target is hit, and 8
 *      frames later the task ends.
 * Entry: nothing; the running task holds the target's place, its size in step.vx, the blasts' size in step.vy, the fuse's number in step.vz, the
 *        target in stepC and in step.pad the frame up to which a state lasts. Exit: the packet pointer moves on.
 */
void RunLevel4SuicideFuse(void)
{
    MovingEffectTask *task;
    MovingEffectTask *blast;
    Fuse *fuse;
    FuseWork *work;
    s32 colour;
    s32 spread;
    s32 width;
    s32 part;
    s32 i;

    task = &effect_tasks[current_effect_task];
    fuse = &level4_suicide_fuses[task->step.vz];
    work = (FuseWork *)0x1F800000;
    switch (task->valueC) {
    case FUSE_APPEARS:
        fuse->burnt = 0;
        colour = task->frame * FUSE_COLOUR_STEP;
        if (task->frame >= 7) {
            task->valueC = FUSE_WAITS;
        }
        break;
    case FUSE_WAITS:
        fuse->burnt = 0;
        colour = FUSE_COLOUR;
        if (task->frame >= 11) {
            task->valueC = FUSE_BURNS;
        }
        break;
    case FUSE_BURNS:
        fuse->burnt = task->frame - 11;
        colour = FUSE_COLOUR;
        if (fuse->last == fuse->burnt) {
            task->valueC = FUSE_BLOWS_UP;
            task->step.pad = task->frame + 4;
            PlayEffectSound(32, GetSoundPan(&task->place), 250);
        }
        break;
    case FUSE_BLOWS_UP:
        if (!battle_paused) {
            spread = task->step.vx;
            width = spread * 2;
            for (i = 0; i < 2; i++) {
                blast = &effect_tasks[StartEffectTask(DrawLevel4SuicideBlast)];
                blast->place = task->place;
                blast->place.vx += rand() % width - spread;
                blast->place.vy += rand() % width - spread;
                blast->place.vz += rand() % width - spread;
                part = rand() % 0x1000 + 0x800;
                blast->step.vx = task->step.vy * part >> 12;
            }
        }
        if (task->frame >= task->step.pad) {
            task->valueC = FUSE_AFTER_BLAST;
            task->step.pad += 5;
        }
        break;
    case FUSE_AFTER_BLAST:
        if (task->frame >= task->step.pad) {
            task->valueC = FUSE_HITS;
        }
        break;
    case FUSE_HITS:
        if (!battle_paused) {
            ShowTargetHit(task->stepC);
            task->valueC = FUSE_ENDS;
            task->step.pad += 8;
        }
        break;
    case FUSE_ENDS:
        if (task->frame >= task->step.pad) {
            task->state = -1;
        }
    }
    if (fuse->last != fuse->burnt) {
        DrawLevel4SuicideFuse(work, fuse, colour);
        if (task->valueC == FUSE_BURNS) {
            DrawLevel4SuicideSparks(work, fuse);
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lv4jibak 801B128C LayLevel4SuicideFuse
 * WHAT IT DOES: Lays the fuse to one target and starts its task.
 * HOW: The first target sets the start under the attacker. The fuse goes to the target in steps of random length and winds to both sides of the
 *      straight way along a sine of random width; a random number decides to which side first. Every section is turned towards the way from the last
 *      place to this one. The first section takes the turn of the second. The target's size has a limit.
 * Entry: the target, the attacker. Exit: the fuse and the count of fuses.
 */
void LayLevel4SuicideFuse(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    Fuse *fuse;
    FuseLayWork *work;
    s32 radius;
    s32 number;
    s32 length;                 /* of the whole way, then how far to the side a place lies */
    s32 sections;
    s32 i;

    task = &effect_tasks[StartEffectTask(RunLevel4SuicideFuse)];
    work = (FuseLayWork *)0x1F800000;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    radius = battleModels[target].bodyRadius + 224;
    if (radius > 1266) {
        radius = 1266;
    }
    task->step.vx = radius;
    task->step.vy = (radius << 12) / 300;
    task->step.vz = level4_suicide_fuse_count;
    task->step.pad = 0;
    task->valueC = FUSE_APPEARS;
    task->stepC = target;
    fuse = &level4_suicide_fuses[level4_suicide_fuse_count];
    level4_suicide_fuse_count++;
    if (!level4_suicide_origin.pad) {
        GetActorBonePosition(attacker, battleModels[attacker].centerPart, &level4_suicide_origin);
        level4_suicide_origin.vy = 0;
        level4_suicide_origin.pad = 1;
    }
    number = rand();
    fuse->way.vx = task->place.vx - level4_suicide_origin.vx;
    fuse->way.vy = 0;
    fuse->way.vz = task->place.vz - level4_suicide_origin.vz;
    if (number & 1) {
        fuse->side.vx = -fuse->way.vz;
        fuse->side.vz = fuse->way.vx;
    } else {
        fuse->side.vx = fuse->way.vz;
        fuse->side.vz = -fuse->way.vx;
    }
    fuse->side.vy = 0;
    length = VectorNormal(&fuse->way, &fuse->way);
    VectorNormal(&fuse->side, &fuse->side);
    length = SquareRoot0(length);
    work->stepLength = number % 140 + 200;
    i = radius / 3;
    work->swing = i + number % i;
    work->angleStep = 0x1000 / (number % 12 + 16);
    work->angle = work->angleStep;
    work->straight = level4_suicide_origin;
    work->end = task->place;
    work->step.vx = fuse->way.vx * work->stepLength >> 12;
    work->step.vy = 0;
    work->step.vz = fuse->way.vz * work->stepLength >> 12;
    work->side = fuse->side;
    sections = length / work->stepLength + 1;
    if (sections > FUSE_SECTIONS_USED) {
        sections = FUSE_SECTIONS_USED;
    }
    fuse->last = sections;
    sections++;
    fuse->sections[0].place = work->straight;
    for (i = 1; i < sections; i++) {
        work->straight.vx += work->step.vx;
        work->straight.vz += work->step.vz;
        length = rsin(work->angle) * work->swing >> 12;
        work->place.vx = work->straight.vx + (length * work->side.vx >> 12);
        work->place.vy = 0;
        work->place.vz = work->straight.vz + (length * work->side.vz >> 12);
        fuse->sections[i].place = work->place;
        work->way.vx = work->place.vx - fuse->sections[i - 1].place.vx;
        work->way.vy = 0;
        work->way.vz = work->place.vz - fuse->sections[i - 1].place.vz;
        VectorNormal(&work->way, &work->way);
        fuse->sections[i].angle = AngleBetweenVectors(&level4_suicide_section_way, &work->way, &work->axis);
        fuse->sections[i].axis = work->axis;
        work->angle += work->angleStep;
    }
    fuse->sections[0].axis = fuse->sections[1].axis;
    fuse->sections[0].angle = fuse->sections[1].angle;
}

/*
 * @routine m_lv4jibak 801B1858 BeginLevel4Suicide
 * WHAT IT DOES: Begins the enemy skill Level 4 Suicide.
 * HOW: Starts the task that changes the packet buffer, loads the textures, has a fuse laid to every target, one frame apart, and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: the start of the fuses is not set yet, and there are none.
 */
void BeginLevel4Suicide(s32 targets, s32 attacker)
{
    level4_suicide_packet_task = (s32 *)&effect_tasks[StartEffectTask(Level4SuicidePacketBufferTask)];
    EffectTexturesLoad(level4_suicide_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, LayLevel4SuicideFuse);
    level4_suicide_origin.pad = 0;
    level4_suicide_fuse_count = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 278);
}
