/* The enemy skill Magic Hammer: a hammer swings down on every target and throws up dust. */
#include "../m_hado/attack_effects.h"

#define LARGEST_HAMMER 1900
#define LARGEST_DUST 1266

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 swing;                  /* 0C: the angle the hammer is swung to */
    s16 swingStep;              /* 0E */
    s16 side;                   /* 10: the way the target looks */
    s16 size;                   /* 12 */
    s16 growth;                 /* 14 */
    s16 distance;               /* 16: to the side of the target */
    s16 height;                 /* 18 */
    s16 target;                 /* 1A */
    u8 unk1C[4];                /* 1C */
} HammerTask;

/* The task that starts the clouds of dust round a target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 radius;                 /* 0C: of the ring the clouds start on */
    s16 spread;                 /* 0E: how far a cloud may lie off the ring */
    u8 unk10[2];                /* 10 */
    s16 cloudSize;              /* 12 */
    s16 speed;                  /* 14 */
    u8 unk16[0xA];              /* 16 */
} DustRingTask;

/* One cloud of dust. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[6];                /* 0C */
    s16 size;                   /* 12 */
    u8 unk14[2];                /* 14 */
    s16 stepX;                  /* 16 */
    s16 stepZ;                  /* 18 */
    u8 unk1A[6];                /* 1A */
} DustTask;

extern s32 magic_hammer_model[];
extern SpriteRectRequest magic_hammer_dust_request;
extern void *magic_hammer_packet_pointer;
extern MovingEffectTask *magic_hammer_packet_task;

extern void MagicHammerPacketBufferTask(void);

/*
 * @routine m_hanmmer 801B0074 DrawMagicHammer
 * WHAT IT DOES: Draws the hammer above a target, swings it down and shows the hit.
 * HOW: The hammer stands at the side of the target, a quarter turn from the way the target looks. It grows for 8 frames, swings by a quarter
 *      turn in frames 10 to 13, shows the hit at 16 and ends at 26. The request for its model is made in the fast RAM.
 * Entry: nothing; the running task holds the hammer. Exit: the packet pointer moves on.
 */
void DrawMagicHammer(void)
{
    SVECTOR turn;
    SVECTOR sideTurn;
    SVECTOR offset;
    MATRIX hammer;
    MATRIX side;
    VECTOR scale;
    HammerTask *task;
    ModelDrawRequest *request;

    task = (HammerTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = task->swing;
    RotMatrix(&turn, &hammer);
    offset.vx = task->distance;
    offset.vy = 0;
    offset.vz = 0;
    sideTurn.vx = 0;
    sideTurn.vy = task->side + 0x400;
    sideTurn.vz = 0;
    RotMatrix(&sideTurn, &side);
    MulMatrix0(&side, &hammer, &hammer);
    ApplyMatrix(&side, &offset, (VECTOR *)hammer.t);
    hammer.t[0] += task->place.vx;
    hammer.t[1] += task->place.vy - task->height;
    hammer.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&hammer, &scale);
    CompMatrix(&battle_camera_matrix, &hammer, &hammer);
    SetRotMatrix(&hammer);
    SetTransMatrix(&hammer);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = magic_hammer_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    magic_hammer_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, magic_hammer_packet_pointer);
    if (task->frame >= 26) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 16) {
            ShowTargetHit(task->target);
        }
        if (task->frame >= 10 && task->frame < 14) {
            task->swing += task->swingStep;
        }
        if (task->frame < 8) {
            task->size += task->growth;
        }
        task->frame++;
    }
}

/*
 * @routine m_hanmmer 801B02B8 DrawMagicHammerDust
 * WHAT IT DOES: Draws one cloud of dust of Magic Hammer and moves it.
 * HOW: Goes through eight pictures that stand side by side in the texture, one a frame.
 * Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
 */
void DrawMagicHammerDust(void)
{
    DustTask *task;

    task = (DustTask *)&effect_tasks[current_effect_task];
    magic_hammer_dust_request.u = task->frame * 32;
    PlaceScaledBillboard(&task->place, task->size, 0);
    magic_hammer_packet_pointer = DrawEffectSprite(&magic_hammer_dust_request, battle_frame->depths, 12, magic_hammer_packet_pointer);
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vz += task->stepZ;
        task->frame++;
    }
}

/*
 * @routine m_hanmmer 801B0398 StartMagicHammerDust
 * WHAT IT DOES: Throws up dust around a target when the hammer hits.
 * HOW: Frames 14 to 17 each start nine clouds in random level directions, on a ring around the target, that drift outwards. The task ends at
 *      frame 26.
 * Entry: nothing; the running task holds the ring, the size and the speed. Exit: nothing.
 */
void StartMagicHammerDust(void)
{
    VECTOR way;
    DustRingTask *task;
    DustTask *cloud;
    s32 distance;
    s32 speed;
    s32 i;

    task = (DustRingTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 14 && task->frame <= 17) {
            for (i = 0; i < 9; i++) {
                cloud = (DustTask *)&effect_tasks[StartEffectTask(DrawMagicHammerDust)];
                way.vx = rand() % 1200 - 600;
                way.vy = 0;
                way.vz = rand() % 1200 - 600;
                VectorNormal(&way, &way);
                distance = task->radius - task->spread + rand() % (task->spread * 2);
                cloud->place.vx = task->place.vx + (distance * way.vx >> 12);
                cloud->place.vy = task->place.vy;
                cloud->place.vz = task->place.vz + (distance * way.vz >> 12);
                cloud->size = task->cloudSize;
                speed = task->speed + rand() % 32;
                cloud->stepX = speed * way.vx >> 12;
                cloud->stepZ = speed * way.vz >> 12;
            }
        }
        if (task->frame >= 26) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hanmmer 801B05E0 StartMagicHammerOnTarget
 * WHAT IT DOES: Starts the hammer and the dust for one target of Magic Hammer and plays the sound.
 * HOW: The size, the distance to the side and the height come from the radius of the target, at most 1900 for the hammer and 1266 for the dust.
 * Entry: the target. Exit: nothing.
 */
void StartMagicHammerOnTarget(s32 target)
{
    HammerTask *hammer;
    DustRingTask *dust;
    s32 size;
    s32 scaled;

    hammer = (HammerTask *)&effect_tasks[StartEffectTask(DrawMagicHammer)];
    GetActorBonePosition(target, battleModels[target].attachPart10, &hammer->place);
    size = battleModels[target].bodyRadius + 288;
    if (size > LARGEST_HAMMER) {
        size = LARGEST_HAMMER;
    }
    hammer->swing = 0;
    hammer->swingStep = -256;
    hammer->side = battleModels[target].turnY;
    hammer->size = 0;
    hammer->growth = (size << 12) / 6000;
    scaled = size * 750;
    hammer->distance = scaled / 650;
    hammer->height = scaled / 900;
    hammer->target = target;
    dust = (DustRingTask *)&effect_tasks[StartEffectTask(StartMagicHammerDust)];
    if (size > LARGEST_DUST) {
        size = LARGEST_DUST;
    }
    dust->place = hammer->place;
    dust->radius = size / 2;
    dust->spread = dust->radius / 2;
    dust->cloudSize = (size << 12) / 350;
    dust->speed = size / 12;
    PlayEffectSound(32, GetSoundPan(&hammer->place), 164);
}

/*
 * @routine m_hanmmer 801B0810 BeginMagicHammer
 * WHAT IT DOES: Starts a hammer for each target of Magic Hammer.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other by five frames.
 * Entry: the mask of the targets, the attacker. Exit: the task of the packet buffer.
 */
void BeginMagicHammer(s32 targets, s32 attacker)
{
    magic_hammer_packet_task = &effect_tasks[StartEffectTask(MagicHammerPacketBufferTask)];
    ForEachTarget(targets, attacker, 5, StartMagicHammerOnTarget);
}
