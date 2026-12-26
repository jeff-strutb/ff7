/* The course of the spell Quake 2: the light on the ground and what starts when, for one target and for several. */
#include "../m_queig/quake.h"

extern s32 quake2_first_ring_model[];
extern s32 quake2_second_ring_model[];
extern s32 quake2_ground_model[];
extern void *quake2_packet;
extern s32 quake2_targets;

extern void PrepareQuake2Pieces(PieceSetup *setup);
extern void DrawQuake2BreakingGround(void);
extern void DrawQuake2RisingGround(void);

/*
 * @routine m_queir 801B2144 DrawQuake2GroundFlash
 * WHAT IT DOES: Lights up a square of the ground.
 * HOW: One half clear textured face that lies flat, 5120 wide. It has its full size for two frames, half of it in the next, and none in the last.
 * Entry: nothing; the running task holds the middle. Exit: the packet pointer moves on.
 */
void DrawQuake2GroundFlash(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR corners[4];
    s32 cue;
    s32 flag;
    GroundTask *task;
    POLY_FT4 *packet;
    s32 size;
    s32 depth;

    task = RUNNING(GroundTask);
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    size = ALL;
    if (task->frame >= 1) {
        size -= (task->frame - 1) * 0x800;
    }
    scale.vx = size;
    scale.vy = size;
    scale.vz = size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    packet = quake2_packet;
    setPoint(corners[0], -2560, 0, 2560);
    setPoint(corners[1], 2560, 0, 2560);
    setPoint(corners[2], -2560, 0, -2560);
    setPoint(corners[3], 2560, 0, -2560);
    depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2,
                        (u32 *)&packet->x3, &cue, &flag);
    setPolyFT4(packet);
    setColour0(packet, QUAD_COLOUR | QUAD_HALF_CLEAR);
    packet->tpage = 45;
    packet->clut = 0x7888;
    setUV0(packet, 0x8000);
    setUV1(packet, 0x8080);
    setUV2(packet, 0xFF00);
    setUV3(packet, 0xFF80);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    quake2_packet = packet + 1;
    if (task->frame >= 3) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_queir 801B237C DrawQuake2LightRing
 * WHAT IT DOES: Draws one ring of light that grows out of the ground and turns.
 * HOW: A half clear model whose height grows up to its full size. From fadeFrame on it gets darker, and eight frames later it ends. It turns by 32
 *      a frame.
 * Entry: nothing; the running task holds place, turns, radius, height, growth and fadeFrame. Exit: the packet pointer moves on.
 */
void DrawQuake2LightRing(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    LightTask *task;
    ModelDrawRequest *request;
    s32 size;

    task = RUNNING(LightTask);
    turn.vx = 0;
    turn.vy = task->turn + task->firstTurn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    size = (task->radius << 12) / LIGHT_RADIUS;
    scale.vx = size;
    scale.vy = task->height;
    scale.vz = size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = task->model ? quake2_second_ring_model : quake2_first_ring_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame > task->fadeFrame) {
        size = (task->frame - task->fadeFrame) * 16;
        if (size > 128) {
            size = 128;
        }
        request->fade -= size;
    }
    quake2_packet = DrawEffectModel(request, battle_frame->depths, 12, quake2_packet);
    if (task->frame >= task->fadeFrame + 8) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turn -= 32;
        task->height += task->growth;
        if (task->height > ALL) {
            task->height = ALL;
        }
        task->frame++;
    }
}

/*
 * @routine m_queir 801B2590 RunQuake2OnMany
 * WHAT IT DOES: Starts the parts of the spell on several targets, each at its frame.
 * HOW: Two wide rings of light and two narrower ones inside them, three flashes of the ground beside the middle, and then the ground that breaks.
 *      The task ends when that has started.
 * Entry: nothing; the running task holds the middle of the targets and the radius. Exit: nothing.
 */
void RunQuake2OnMany(void)
{
    CourseTask *task;
    QuakePart *part;

    if (!battle_paused) {
        task = RUNNING(CourseTask);
        switch (task->step) {
        case 0:
            if (task->frame < 1) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 23;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x100;
            part->light.radius = task->radius * 2;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 186;
            part->light.severalTargets = 1;
            break;
        case 1:
            if (task->frame < 5) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 25;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x900;
            part->light.radius = task->radius * 2;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 195;
            part->light.severalTargets = 1;
            break;
        case 2:
            if (task->frame < 10) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 26;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x100;
            part->light.radius = task->radius;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 273;
            part->light.severalTargets = 1;
            break;
        case 3:
            if (task->frame < 14) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 27;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x900;
            part->light.radius = task->radius;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 315;
            part->light.severalTargets = 1;
            break;
        case 4:
            if (task->frame < 20) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2GroundFlash);
            part->ground.place.vx = task->place.vx + task->radius;
            part->ground.place.vy = 0;
            part->ground.place.vz = task->place.vz + task->radius - (task->radius >> 2);
            break;
        case 5:
            if (task->frame < 26) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2GroundFlash);
            part->ground.place.vx = task->place.vx - task->radius - (task->radius >> 2);
            part->ground.place.vy = 0;
            part->ground.place.vz = task->place.vz + task->radius - (task->radius >> 3);
            break;
        case 6:
            if (task->frame < 30) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2GroundFlash);
            part->ground.place.vx = task->place.vx + (task->radius >> 1);
            part->ground.place.vy = 0;
            part->ground.place.vz = task->place.vz - task->radius - (task->radius >> 3);
            break;
        case 7:
            task->step++;
            part = START(QuakePart, DrawQuake2BreakingGround);
            part->ground.place = task->place;
            part->ground.radius = 0;
            part->ground.growth = (task->radius + 896) / 24;
        default:
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_queir 801B2A04 RunQuake2OnOne
 * WHAT IT DOES: Starts the parts of the spell on a single target, each at its frame.
 * HOW: Two rings of light, then the ground that rises and sinks. There are no flashes.
 * Entry: nothing; the running task holds the target's place and the radius. Exit: nothing.
 */
void RunQuake2OnOne(void)
{
    CourseTask *task;
    QuakePart *part;

    if (!battle_paused) {
        task = RUNNING(CourseTask);
        switch (task->step) {
        case 0:
            if (task->frame < 1) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 23;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x100;
            part->light.radius = task->radius;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 186;
            part->light.severalTargets = 0;
            break;
        case 1:
            if (task->frame < 5) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2LightRing);
            part->light.fadeFrame = 26;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = 0x900;
            part->light.radius = task->radius;
            part->light.model = 0;
            part->light.height = 0;
            part->light.growth = 195;
            part->light.severalTargets = 0;
            break;
        case 2:
            if (task->frame < 18) {
                break;
            }
            task->step++;
            part = START(QuakePart, DrawQuake2RisingGround);
            part->ground.place = task->place;
            part->ground.radius = 0;
            part->ground.growth = task->radius / 6;
            break;
        default:
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_queir 801B2C08 SetUpQuake2
 * WHAT IT DOES: Sets the spell up for its targets.
 * HOW: Counts them. A single one gets the ground that only rises, at its feet, with a radius from the size of its body, at most 1900. Several get
 *      the ground that breaks, in their middle; its pieces are made here. It runs once.
 * Entry: nothing; the targets are in the spell's global. Exit: nothing.
 */
void SetUpQuake2(void)
{
    CourseTask *task;
    s32 target;
    s32 count;
    PieceSetup *setup;
    s32 i;

    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (1 << i & quake2_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    task = RUNNING(CourseTask);
    task->state = -1;
    if (count == 1) {
        task = START(CourseTask, RunQuake2OnOne);
        task->step = 0;
        GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
        task->place.vy = 0;
        task->radius = BODY_RADIUS(target) + 0xE0;
        if (task->radius > GROUND_RADIUS) {
            task->radius = GROUND_RADIUS;
        }
        PlayEffectSound(32, GetTargetsSoundPan(quake2_targets), 64);
    } else {
        task = START(CourseTask, RunQuake2OnMany);
        task->step = 0;
        GetTargetsCentre(quake2_targets, &task->place);
        task->radius = 0x460;
        setup = (PieceSetup *)FAST_RAM;
        setup->model = quake2_ground_model;
        PrepareQuake2Pieces(setup);
        PlayEffectSound(32, GetTargetsSoundPan(quake2_targets), 212);
    }
}
