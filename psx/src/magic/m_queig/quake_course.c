/* The course of the spell Quake 3: the light on the ground and what starts when, for one target and for several. */
#include "quake.h"

extern s32 quake3_rock_model[];
extern SVECTOR quake3_rock_first_shape[];
extern SVECTOR quake3_rock_second_shape[];
extern s32 *quake3_light_models[];
extern s16 quake3_light_frames_many[];
extern s16 quake3_light_turns_many[];
extern s16 quake3_light_sizes_many[];
extern s16 quake3_flash_frames[];
extern s16 quake3_flash_x[];
extern s16 quake3_flash_z[];
extern s16 quake3_light_frames_one[];
extern s16 quake3_light_turns_one[];
extern s16 quake3_light_sizes_one[];
extern void *quake3_packet;
extern s32 quake3_targets;
extern SVECTOR quake3_rock_shape_steps[];

extern void PrepareQuake3Pieces(PieceSetup *setup);
extern void DrawQuake3Dust(void);
extern void SetQuake3RockPoints(SVECTOR *points);
extern void MakeQuake3ShapeSteps(SVECTOR *from, SVECTOR *to, SVECTOR *ways);
extern void DrawQuake3LargeRock(void);
extern void DrawQuake3SmallRock(void);

/*
 * @routine m_queig 801B2818 DrawQuake3GroundFlash
 * WHAT IT DOES: Lights up a square of the ground for one frame.
 * HOW: One half clear textured face that lies flat, 5120 wide. The task ends at once.
 * Entry: nothing; the running task holds the middle. Exit: the packet pointer moves on.
 */
void DrawQuake3GroundFlash(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;               /* nothing uses it */
    SVECTOR corners[4];
    s32 cue;
    s32 flag;
    GroundTask *task;
    POLY_FT4 *packet;
    s32 depth;

    task = RUNNING(GroundTask);
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    packet = quake3_packet;
    setPoint(corners[0], -2560, 0, 2560);
    setPoint(corners[1], 2560, 0, 2560);
    setPoint(corners[2], -2560, 0, -2560);
    setPoint(corners[3], 2560, 0, -2560);
    depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2,
                        (u32 *)&packet->x3, &cue, &flag);
    setPolyFT4(packet);
    setColour0(packet, QUAD_COLOUR | QUAD_HALF_CLEAR);
    packet->tpage = 45;
    packet->clut = 0x7A88;
    setUV0(packet, 0x8000);
    setUV1(packet, 0x8080);
    setUV2(packet, 0xFF00);
    setUV3(packet, 0xFF80);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    packet++;
    quake3_packet = packet;
    task->state = -1;
}

/*
 * @routine m_queig 801B29E0 DrawQuake3Light
 * WHAT IT DOES: Draws one streak of light that turns on the ground.
 * HOW: One of four half clear models. In its first seven frames it opens from nothing to its full width, keeps it for two, and closes again.
 *      It turns by 64 a frame and ends at frame 16.
 * Entry: nothing; the running task holds place, turns, radius, model and growth. Exit: the packet pointer moves on.
 */
void DrawQuake3Light(void)
{
    SVECTOR turn;
    SVECTOR unused;
    MATRIX matrix;
    VECTOR scale;
    LightTask *task;
    ModelDrawRequest *request;
    s32 width;

    task = RUNNING(LightTask);
    turn.vx = 0;
    turn.vy = task->turn + task->firstTurn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    if (task->frame < 7) {
        width = task->radius - task->growth * (7 - task->frame);
    } else if (task->frame < 9) {
        width = task->radius;
    } else {
        width = task->radius - task->growth * (task->frame - 9);
    }
    scale.vx = width;
    scale.vy = ALL;
    scale.vz = task->radius;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = quake3_light_models[task->model];
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    quake3_packet = DrawEffectModel(request, battle_frame->depths, 12, quake3_packet);
    if (task->frame >= 16) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turn -= 64;
        task->frame++;
    }
}

/*
 * @routine m_queig 801B2BBC RunQuake3OnMany
 * WHAT IT DOES: Starts the parts of the spell on several targets, each at its frame.
 * HOW: Twelve streaks of light, whose frames, turns and sizes stand in tables, and seven flashes of the ground beside the middle. The large rock and
 *      its dust start at frame 12, before the last lights. The task ends when all the lights have started.
 * Entry: nothing; the running task holds the middle of the targets and the radius. Exit: nothing.
 */
void RunQuake3OnMany(void)
{
    CourseTask *task;
    QuakePart *part;
    GroundTask *dust;

    if (!battle_paused) {
        task = RUNNING(CourseTask);
        switch (task->step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (task->frame < quake3_light_frames_many[task->step]) {
                break;
            }
            part = START(QuakePart, DrawQuake3Light);
            part->light.fadeFrame = 0;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = quake3_light_turns_many[task->step];
            part->light.radius = (task->radius * quake3_light_sizes_many[task->step] >> 12 << 12) / LIGHT_RADIUS;
            part->light.model = task->step & 3;
            part->light.growth = part->light.radius / 7;
            task->step++;
            break;
        default:
            task->state = -1;
        }
        switch (task->flashes) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (task->frame >= quake3_flash_frames[task->flashes]) {
                part = START(QuakePart, DrawQuake3GroundFlash);
                part->ground.place.vx = task->place.vx + quake3_flash_x[task->flashes];
                part->ground.place.vy = 0;
                part->ground.place.vz = task->place.vz + quake3_flash_z[task->flashes];
                task->flashes++;
            }
        }
        if (task->frame == 12) {
            part = START(QuakePart, DrawQuake3LargeRock);
            part->ground.place = task->place;
            part->ground.radius = 0;
            part->ground.growth = task->radius / 12;
            part->ground.shape = 0;
            part->ground.shapeStep = 0x400;
            MakeQuake3ShapeSteps(quake3_rock_first_shape, quake3_rock_second_shape, quake3_rock_shape_steps);
            dust = START(GroundTask, DrawQuake3Dust);
            dust->place = task->place;
            dust->radius = part->ground.growth;
            dust->growth = part->ground.growth + (part->ground.growth >> 1);
        }
        task->frame++;
    }
}

/*
 * @routine m_queig 801B2F34 RunQuake3OnOne
 * WHAT IT DOES: Starts the parts of the spell on a single target, each at its frame.
 * HOW: Eight streaks of light from tables of their own, and the rock at frame 8. There are no flashes and no dust.
 * Entry: nothing; the running task holds the target's place and the radius. Exit: nothing.
 */
void RunQuake3OnOne(void)
{
    CourseTask *task;
    QuakePart *part;

    if (!battle_paused) {
        task = RUNNING(CourseTask);
        switch (task->step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (task->frame < quake3_light_frames_one[task->step]) {
                break;
            }
            part = START(QuakePart, DrawQuake3Light);
            part->light.fadeFrame = 0;
            part->light.place = task->place;
            part->light.turn = 0;
            part->light.firstTurn = quake3_light_turns_one[task->step];
            part->light.radius = (task->radius * quake3_light_sizes_one[task->step] >> 12 << 12) / LIGHT_RADIUS;
            part->light.model = task->step & 3;
            part->light.growth = part->light.radius / 7;
            task->step++;
            break;
        default:
            task->state = -1;
        }
        if (task->frame == 8) {
            part = START(QuakePart, DrawQuake3SmallRock);
            part->ground.place = task->place;
            part->ground.radius = 0;
            part->ground.growth = task->radius / 12;
            part->ground.shape = 0;
            part->ground.shapeStep = 0x400;
            MakeQuake3ShapeSteps(quake3_rock_first_shape, quake3_rock_second_shape, quake3_rock_shape_steps);
        }
        task->frame++;
    }
}

/*
 * @routine m_queig 801B318C SetUpQuake3
 * WHAT IT DOES: Sets the spell up for its targets.
 * HOW: Counts them. A single one gets the smaller rock at its feet, with a radius from the size of its body, at most 1900. Several get the large
 *      one in their middle. Then the pieces of the rock are made from its second shape, and the model gets its first shape. It runs once.
 * Entry: nothing; the targets are in the spell's global. Exit: nothing.
 */
void SetUpQuake3(void)
{
    CourseTask *task;
    s32 target;
    s32 count;
    PieceSetup *setup;
    s32 i;

    i = 0;
    for (count = 0; i < ACTORS; i++) {
        if (1 << i & quake3_targets) {
            count++;
            if (count == 1) {
                target = i;
            }
        }
    }
    task = RUNNING(CourseTask);
    task->state = -1;
    setup = (PieceSetup *)FAST_RAM;
    setup->model = quake3_rock_model;
    setup->shape = (u8 *)quake3_rock_second_shape;
    if (count == 1) {
        task = START(CourseTask, RunQuake3OnOne);
        task->step = 0;
        GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
        task->place.vy = 0;
        task->radius = BODY_RADIUS(target) + 0x200;
        if (task->radius > GROUND_RADIUS) {
            task->radius = GROUND_RADIUS;
        }
        setup->longestDelay = 11;
        setup->firstSpeed = 8;
        PlayEffectSound(32, GetTargetsSoundPan(quake3_targets), 88);
    } else {
        task = START(CourseTask, RunQuake3OnMany);
        task->flashes = 0;
        task->step = 0;
        GetTargetsCentre(quake3_targets, &task->place);
        task->radius = 0x800;
        setup->longestDelay = 11;
        setup->firstSpeed = 16;
        PlayEffectSound(33, GetTargetsSoundPan(quake3_targets), 88, 89);
    }
    PrepareQuake3Pieces(setup);
    SetQuake3RockPoints(quake3_rock_first_shape);
}
