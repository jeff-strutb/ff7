/* The spell Bolt 3 on all targets: strokes of lightning strike everywhere among them, each with a ring and stones, then sparks cover the whole
 * screen. */
#include "../m_thundg1/bolt_3.h"

#define STROKE_FADES 4
#define STONE_FADES 4
#define STONES 3
#define SPARKS_COME 4
#define SPARKS_STAY 15
#define SPARKS_GO 4

extern u8 actionEffectWaiting;
extern u8 singleTargetActor;

extern u8 bolt_3_all_textures[];
extern SpriteAnimation bolt_3_all_stroke_animation;
extern LongAnimation bolt_3_all_spark_animation;
extern SpriteAnimation bolt_3_all_screen_sparks_animation_1;
extern SpriteAnimation bolt_3_all_screen_sparks_animation_2;
extern MATRIX bolt_3_all_stroke_matrix;
extern ModelDrawRequest bolt_3_all_stone_request;
extern ModelDrawRequest bolt_3_all_stone_shadow_request;
extern MATRIX bolt_3_all_stone_shadow_matrix;
extern TintedSpriteRequest bolt_3_all_screen_sparks_request;
extern MATRIX bolt_3_all_screen_sparks_matrix;
extern SpriteFrameRequest bolt_3_all_spark_request;
extern ModelDrawRequest bolt_3_all_ring_request;
extern MATRIX bolt_3_all_ring_matrix;
extern s32 bolt_3_all_targets;
extern SVECTOR bolt_3_all_middle;
extern void *bolt_3_all_packet_pointer;

extern s32 ReadGeomScreen(void);

extern void Bolt3AllPacketBufferTask(void);

/*
 * @routine m_thundg2 801B002C DrawBolt3AllBolt
 * WHAT IT DOES: Draws one stroke of lightning and lets dust rise round it.
 * HOW: A sprite that faces the camera, 500 nearer than its place. It has its full width at once and fades in four frames. Each frame
 *      starts three puffs of dust up to 800 away.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3AllBolt(void)
{
    TintedSpriteRequest request = {&bolt_3_all_stroke_animation, {128, 128, 128, 0x2E}, 0, 0};
    SVECTOR point;
    Bolt3Task *stroke;
    s32 age;
    s32 i;

    stroke = BOLT3_TASK(current_effect_task);
    age = stroke->frame;
    if (age < 0) {
        bolt_3_all_stroke_matrix.m[0][0] = 0;
    } else if (age < 0) {       /* never true; the frames in which the stroke gets wider would come here */
        bolt_3_all_stroke_matrix.m[0][0] = 0;
    } else if (age < 1) {
        bolt_3_all_stroke_matrix.m[0][0] = 0x2500;
    } else {
        age--;
        if (age < STROKE_FADES) {
            bolt_3_all_stroke_matrix.m[0][0] = 0x2500;
            request.colour.r = request.colour.g = request.colour.b = 128 - age * 128 / STROKE_FADES;
        } else {
            stroke->state = -1;
            return;
        }
    }
    PlaceBillboard(&stroke->place, -500, &bolt_3_all_stroke_matrix);
    SetRotMatrix(&bolt_3_all_stroke_matrix);
    SetTransMatrix(&bolt_3_all_stroke_matrix);
    DRAW_SPRITE(&request, bolt_3_all_packet_pointer);
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            point.vx = stroke->place.vx + rand() % 1600 - 800;
            point.vy = 0;
            point.vz = stroke->place.vz + rand() % 1600 - 800;
            StartDustPuff(&point, 0x3000, 0x3000);
        }
        stroke->frame++;
    }
}

/*
 * @routine m_thundg2 801B0224 DrawBolt3AllStone
 * WHAT IT DOES: Draws one stone with its shadow and moves it on.
 * HOW: It falls, turning. When it touches the ground it jumps up again with a quarter of its speed, and the rest of its movement is halved. From then
 *      on it fades and ends after four frames.
 * Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
 */
void DrawBolt3AllStone(void)
{
    MATRIX matrix;
    VECTOR scale;
    SVECTOR turn;
    StoneTask *stone;

    stone = STONE_TASK(current_effect_task);
    if (stone->state < 1) {
        bolt_3_all_stone_request.flags = DRAW_OWN_SHADE;
        bolt_3_all_stone_request.fade = 0;
    } else {
        bolt_3_all_stone_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        bolt_3_all_stone_request.fade = stone->frame * 0x1000 / STONE_FADES;
    }
    turn.vx = stone->turnX * 16;
    turn.vy = stone->turnY * 16;
    turn.vz = stone->turnZ * 16;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    scale.vx = scale.vy = scale.vz = stone->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&bolt_3_all_stone_request, bolt_3_all_packet_pointer);
    bolt_3_all_stone_shadow_matrix.t[0] = stone->place.vx;
    bolt_3_all_stone_shadow_matrix.t[1] = 0;
    bolt_3_all_stone_shadow_matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt_3_all_stone_shadow_matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    bolt_3_all_stone_shadow_request.fade = bolt_3_all_stone_request.fade;
    bolt_3_all_packet_pointer = DrawEffectModel(&bolt_3_all_stone_shadow_request, UNDER_GROUND, 1, bolt_3_all_packet_pointer);
    if (!battle_paused) {
        if (stone->state >= 1 && ++stone->frame >= STONE_FADES) {
            stone->state = -1;
        } else {
            stone->place.vx += stone->step.vx;
            stone->place.vy += stone->step.vy;
            stone->place.vz += stone->step.vz;
            stone->step.vy += 30;
            if (stone->place.vy > 0) {
                stone->place.vy = -stone->place.vy;
                stone->step.vy = -stone->step.vy / 4;
                stone->step.vx >>= 1;
                stone->step.vz >>= 1;
                stone->turnStepX >>= 1;
                stone->turnStepY >>= 1;
                stone->turnStepZ >>= 1;
                stone->state++;
            }
            stone->turnX += stone->turnStepX;
            stone->turnY += stone->turnStepY;
            stone->turnZ += stone->turnStepZ;
        }
    }
}

/*
 * @routine m_thundg2 801B0540 DrawBolt3AllScreenSparks
 * WHAT IT DOES: Draws the sparks that cover the whole screen.
 * HOW: A sprite that stands still on the screen, in a layer behind all that has a depth, at eight times the distance of the screen from the eye. Two
 *      animations of two pictures follow each other; every four frames the picture is mirrored. The sparks come in four frames, stay for 15 and go in
 *      four.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawBolt3AllScreenSparks(void)
{
    Bolt3Task *sparks;
    s32 step;
    s32 age;

    sparks = BOLT3_TASK(current_effect_task);
    step = sparks->frame & 7;
    if (step < 4) {
        bolt_3_all_screen_sparks_matrix.m[0][0] = 0x1800;
    } else {
        step -= 4;
        bolt_3_all_screen_sparks_matrix.m[0][0] = -0x1800;
    }
    if (step < 2) {
        bolt_3_all_screen_sparks_request.animation = &bolt_3_all_screen_sparks_animation_1;
    } else {
        bolt_3_all_screen_sparks_request.animation = &bolt_3_all_screen_sparks_animation_2;
    }
    bolt_3_all_screen_sparks_request.frame = step & 1;
    age = sparks->frame;
    if (age < SPARKS_COME) {
        bolt_3_all_screen_sparks_request.colour.r = bolt_3_all_screen_sparks_request.colour.g = bolt_3_all_screen_sparks_request.colour.b = age * 128 / SPARKS_COME;
    } else {
        age -= SPARKS_COME;
        if (age < SPARKS_STAY) {
            bolt_3_all_screen_sparks_request.colour.r = bolt_3_all_screen_sparks_request.colour.g = bolt_3_all_screen_sparks_request.colour.b = 128;
        } else {
            age -= SPARKS_STAY;
            if (age < SPARKS_GO) {
                bolt_3_all_screen_sparks_request.colour.r = bolt_3_all_screen_sparks_request.colour.g = bolt_3_all_screen_sparks_request.colour.b = age * -128 / SPARKS_GO + 128;
            } else {
                sparks->state = -1;
                return;
            }
        }
    }
    bolt_3_all_screen_sparks_matrix.t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(&bolt_3_all_screen_sparks_matrix);
    SetTransMatrix(&bolt_3_all_screen_sparks_matrix);
    bolt_3_all_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bolt_3_all_screen_sparks_request, &battle_frame->behind, 3, bolt_3_all_packet_pointer);
    if (!battle_paused) {
        sparks->frame++;
    }
}

/*
 * @routine m_thundg2 801B06D0 DrawBolt3AllSpark
 * WHAT IT DOES: Draws one spark until its animation ends.
 * HOW: Its frame counts in steps of 1/256; a whole picture is added in each frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3AllSpark(void)
{
    Bolt3Task *spark;
    s32 frames;

    spark = BOLT3_TASK(current_effect_task);
    bolt_3_all_spark_request.frame = spark->frame >> 8;
    PlaceScaledBillboard(&spark->place, 0x3000, 0);
    DRAW_SPRITE(&bolt_3_all_spark_request, bolt_3_all_packet_pointer);
    if (!battle_paused) {
        frames = bolt_3_all_spark_animation.frames;
        spark->frame += 0x100;
        if (spark->frame >> 8 >= frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_thundg2 801B079C DrawBolt3AllRing
 * WHAT IT DOES: Draws the ring of light on the ground under one stroke.
 * HOW: A model that lies flat and grows from nothing to almost 4.5 times its size. It stays for eight frames and fades in eight more.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBolt3AllRing(void)
{
    MATRIX view;
    Bolt3Task *ring;
    s32 age;
    s32 size;

    ring = BOLT3_TASK(current_effect_task);
    age = ring->frame;
    if (age < RING_STAYS) {
        bolt_3_all_ring_request.fade = 128;
    } else {
        age -= RING_STAYS;
        if (age < RING_FADES) {
            bolt_3_all_ring_request.fade = age * -128 / RING_FADES + 128;
        } else {
            ring->state = -1;
            return;
        }
    }
    size = ring->frame * 0x4800 / (RING_STAYS + RING_FADES);
    bolt_3_all_ring_matrix.m[0][0] = bolt_3_all_ring_matrix.m[2][1] = size;
    bolt_3_all_ring_matrix.m[1][2] = -size;
    bolt_3_all_ring_matrix.t[0] = ring->place.vx;
    bolt_3_all_ring_matrix.t[1] = ring->place.vy;
    bolt_3_all_ring_matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt_3_all_ring_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&bolt_3_all_ring_request, bolt_3_all_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
    }
}

/*
 * @routine m_thundg2 801B0908 RunBolt3All
 * WHAT IT DOES: Runs Bolt 3 on all targets frame by frame.
 * HOW: Frame 0 makes the stage dark. Every fourth frame from 6 to 22 starts a stroke somewhere round the middle of the targets, with three stones and
 *      a ring at its foot. Frames 24 to 27 start a spark at each target, up to 1200 from its middle, frame 36 the sparks over the whole screen. Frame
 *      40 tells the battle of the hits. Frame 68 gives the stage its light back and ends the task.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunBolt3All(void)
{
    SVECTOR unusedPoint;        /* none of the three is used; the original keeps room for them */
    MATRIX unusedMatrix;
    SVECTOR unusedTurn;
    Bolt3Task *task;
    Bolt3Task *part;
    Bolt3Task *ring;
    StoneTask *stone;
    s32 i;
    s32 target;

    task = BOLT3_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            stage_colour_red = 0;
            stage_colour_green = 0;
            stage_colour_blue = 0;
            FadeStageBrightness(0x800, 4);
        }
        if (task->frame >= 6 && task->frame < 26 && (task->frame - 6) % 4 == 0) {
            part = BOLT3_TASK(StartEffectTask(DrawBolt3AllBolt));
            part->place.vx = bolt_3_all_middle.vx + rand() % 3000 * 2 - 3000;
            part->place.vy = 0;
            part->place.vz = bolt_3_all_middle.vz + rand() % 1500 * 2 - 1500;
            for (i = 0; i < STONES; i++) {
                stone = STONE_TASK(StartEffectTask(DrawBolt3AllStone));
                stone->place = part->place;
                stone->step.vx = rand() % 200 - 100;
                stone->step.vy = -(rand() % 200 + 200);
                stone->step.vz = rand() % 200 - 100;
                stone->turnStepX = rand() % 10 - 5;
                stone->turnStepY = rand() % 20 - 10;
                stone->turnStepZ = rand() % 40 - 20;
                stone->size = rand() % 0x2400 + 0x400;
                stone->state = 0;
            }
            ring = BOLT3_TASK(StartEffectTask(DrawBolt3AllRing));
            ring->place = part->place;
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (bolt_3_all_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 24 && task->frame < 28) {
            for (i = 0; i < 1; i++) {
                for (target = 0; target < ACTORS; target++) {
                    if (bolt_3_all_targets & 1 << target) {
                        part = BOLT3_TASK(StartEffectTask(DrawBolt3AllSpark));
                        GetActorBonePosition(target, battleModels[target].centerPart, &part->place);
                        part->place.vx += rand() % 2400 - 1200;
                        part->place.vy += rand() % 2400 - 1200;
                        part->place.vz += rand() % 2400 - 1200;
                    }
                }
            }
        }
        if (task->frame == 36) {
            StartEffectTask(DrawBolt3AllScreenSparks);
        }
        if (task->frame == 68) {
            FadeStageBrightness(0, 4);
        }
        if (task->frame == 68) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_thundg2 801B0F1C StartBolt3AllTasks
 * WHAT IT DOES: Starts the spell Bolt 3 on all targets.
 * HOW: Loads the textures, but not while the effect of an action waits to be started. Starts the task that changes the packet buffers, keeps the
 *      targets and their middle, starts the one that runs the show, and plays the sound in the middle.
 * Entry: the targets as bits, the number of the action. Exit: the tasks run.
 */
void StartBolt3AllTasks(s32 targets, s32 action)
{
    Bolt3Task *task;

    if (!actionEffectWaiting) {
        EffectTexturesLoad(bolt_3_all_textures, 0, 0, 0);
    }
    StartEffectTask(Bolt3AllPacketBufferTask);
    bolt_3_all_targets = targets;
    GetTargetsCentre(targets, &bolt_3_all_middle);
    task = BOLT3_TASK(StartEffectTask(RunBolt3All));
    task->target = singleTargetActor;
    task->action = action;
    PlayEffectSound(32, 64, 86);
}
