/* Bio3 on all targets: a mass of slime spreads over the ground under them, fumes rise from it, and bubbles burst at every target. */
#include "../m_hado/attack_effects.h"

#define HALF_CLEAR_SPRITE 0x2E          /* the kind of the packet, behind the colour */
#define SHAPES 15                       /* of the mass, one for each frame */
#define SHAPE_POINTS 746
#define START_FRAMES 5                  /* the stage gets dark in them */
#define HIT_FRAME 20                    /* both from there on */
#define LAST_FRAME 30

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    s16 size;                   /* 10: 0x1000 is 1 */
    s16 rise;                   /* 12: how far a fume goes up in a frame */
    s16 unk14[6];               /* 14 */
} Bio3Task;

#define BIO3_TASK(number) ((Bio3Task *)&effect_tasks[number])

extern u8 actionEffectWaiting;
extern u8 bio3_all_textures[];
extern u8 bio3_all_more_textures[];
extern SVECTOR bio3_all_mass_points[SHAPE_POINTS];
extern SVECTOR *bio3_all_mass_shapes[SHAPES];
extern ModelDrawRequest bio3_all_mass_request;
extern MATRIX bio3_all_mass_matrix;
extern TintedSpriteRequest bio3_all_fume_request;
extern SVECTOR bio3_all_center;
extern s32 bio3_all_targets;
extern void *bio3_all_packet_pointer;

extern void RunBio3AllBubble(void);
extern void Bio3AllPacketBufferTask(void);

/*
 * @routine m_bioga2 801B0020 RunBio3AllMass
 * WHAT IT DOES: Draws the mass of slime on the ground.
 * HOW: Its points come from a list of 15 shapes, a new one in every frame. It spreads all the time, and its light goes up and down every 5 frames.
 *      From frame 20 on it gets dark, and it ends after frame 30. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void RunBio3AllMass(void)
{
    Bio3Task *mass;
    MATRIX *matrix;
    SVECTOR *from;
    SVECTOR *to;
    s32 frame;
    s32 i;

    mass = BIO3_TASK(current_effect_task);
    matrix = (MATRIX *)0x1F800000;
    bio3_all_mass_request.fade = ((rsin((mass->frame % 5 << 12) / 5) + 0x1000) * 159 >> 13) + 96;
    bio3_all_mass_matrix.m[0][0] = mass->frame * 0x2500 / 30 + 0xB00;
    bio3_all_mass_matrix.m[1][1] = mass->frame * 0x1A00 / 30 + 0xB00;
    bio3_all_mass_matrix.m[2][2] = mass->frame * 0x2500 / 30 + 0xB00;
    frame = mass->frame;
    if (frame >= 20) {
        frame -= 20;
        if (frame < 10) {
            bio3_all_mass_request.fade = bio3_all_mass_request.fade * (10 - frame) / 10;
        } else {
            mass->state = -1;
            return;
        }
    }
    for (to = bio3_all_mass_points, i = 0, from = bio3_all_mass_shapes[mass->frame % SHAPES]; i < SHAPE_POINTS; i++) {
        *to++ = *from++;
    }
    bio3_all_mass_matrix.t[0] = mass->place.vx;
    bio3_all_mass_matrix.t[2] = mass->place.vz;
    CompMatrix(&battle_camera_matrix, &bio3_all_mass_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    bio3_all_packet_pointer = DrawEffectModel(&bio3_all_mass_request, battle_frame->depths, 12, bio3_all_packet_pointer);
    if (!battle_paused) {
        mass->frame++;
    }
}

/*
 * @routine m_bioga2 801B0328 RunBio3AllFume
 * WHAT IT DOES: Draws one cloud of fumes and lets it rise.
 * HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 15 more and ends. While the battle is paused it is drawn
 *      but does not move.
 * Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
 */
void RunBio3AllFume(void)
{
    Bio3Task *fume;
    s32 frame;

    fume = BIO3_TASK(current_effect_task);
    frame = fume->frame;
    if (frame < 10) {
        setSpriteColour(bio3_all_fume_request, 0x2C808080);
    } else {
        frame -= 10;
        if (frame < 15) {
            bio3_all_fume_request.colour.cd = HALF_CLEAR_SPRITE;
            bio3_all_fume_request.colour.r = bio3_all_fume_request.colour.g = bio3_all_fume_request.colour.b = frame * -128 / 15 + 128;
        } else {
            fume->state = -1;
            return;
        }
    }
    bio3_all_fume_request.frame = fume->frame % 7;
    PlaceScaledBillboard(&fume->place, fume->size, 0);
    bio3_all_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio3_all_fume_request, battle_frame->depths, 12, bio3_all_packet_pointer);
    if (!battle_paused) {
        fume->frame++;
        fume->place.vy -= fume->rise;
    }
}

/*
 * @routine m_bioga2 801B0564 RunBio3AllBubbleSource
 * WHAT IT DOES: Lets the bubbles burst at one target.
 * HOW: Every second one of 25 frames starts a bubble, up to 500 from where the target's middle is in that frame. Nothing happens while the battle is
 *      paused.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunBio3AllBubbleSource(void)
{
    Bio3Task *task;
    Bio3Task *bubble;
    s32 frame;

    task = BIO3_TASK(current_effect_task);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 25) {
            if (frame % 2 == 0) {
                bubble = BIO3_TASK(StartEffectTask(RunBio3AllBubble));
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &bubble->place);
                bubble->place.vx += rand() % 1000 - 500;
                bubble->place.vy += rand() % 1000 - 500;
                bubble->place.vz += rand() % 1000 - 500;
                bubble->size = rand() % 0x1000 + 0x1000;
            }
        } else {
            task->state = -1;
            return;
        }
        task->frame++;
    }
}

/*
 * @routine m_bioga2 801B0734 RunBio3AllEffect
 * WHAT IT DOES: Runs Bio3 on all targets frame by frame.
 * HOW: The stage goes to a dark green in 5 frames. Then the sound, the mass and the bubbles at each target begin, and every second one of 15 frames
 *      starts a cloud of fumes. 20 frames later the battle is told of the hits; 10 more and the stage gets its light back and the task ends. Nothing
 *      happens while the battle is paused.
 * Entry: nothing; the targets and their middle are set. Exit: nothing.
 */
void RunBio3AllEffect(void)
{
    Bio3Task *task;
    Bio3Task *made;
    s32 frame;
    s32 i;

    task = BIO3_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            FadeStageBrightness(0x800, START_FRAMES);
            stage_colour_red = 0;
            stage_colour_green = 80;
            stage_colour_blue = 0;
        }
        frame = task->frame - START_FRAMES;
        if (frame == 0) {
            PlayEffectSound(32, GetTargetsSoundPan(bio3_all_targets), 82);
        }
        i = 0;                  /* not needed; with it the original's second test of the same frame stays */
        if (frame == 0) {
            made = BIO3_TASK(StartEffectTask(RunBio3AllMass));
            made->place = bio3_all_center;
        }
        if (frame >= 0 && frame < 15 && frame % 2 == 0) {
            made = BIO3_TASK(StartEffectTask(RunBio3AllFume));
            made->place.vx = bio3_all_center.vx + (rand() % 4000 - 2000);
            made->place.vy = 0;
            made->place.vz = bio3_all_center.vz + (rand() % 4000 - 2000);
            made->size = rand() % 0x1B00 + 0x1500;
            made->rise = rand() % 50 + 50;
        }
        if (frame == 0) {
            for (i = 0; i < ACTORS; i++) {
                if (bio3_all_targets >> i & 1) {
                    made = BIO3_TASK(StartEffectTask(RunBio3AllBubbleSource));
                    made->target = i;
                }
            }
        }
        if (frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (bio3_all_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (frame == LAST_FRAME) {
            FadeStageBrightness(0, 5);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_bioga2 801B0AB8 StartBio3AllEffect
 * WHAT IT DOES: Starts Bio3 on all targets.
 * HOW: When the effect does not wait for its data any more, it loads the two sets of textures. Then it starts the task for the drawing memory, takes
 *      the middle of the targets and starts the timetable.
 * Entry: the targets as bits. Exit: the targets and their middle in the effect's globals.
 */
void StartBio3AllEffect(s32 targets)
{
    if (!actionEffectWaiting) {
        EffectTexturesLoad(bio3_all_textures, 0, 0, 0);
        EffectTexturesLoad(bio3_all_more_textures, 0, 0, 0);
    }
    StartEffectTask(Bio3AllPacketBufferTask);
    bio3_all_targets = targets;
    GetTargetsCentre(targets, &bio3_all_center);
    StartEffectTask(RunBio3AllEffect);
}
