/* The two rays of light that sweep over the ground, and the glowing line each leaves there. */
#include "alexander.h"

#define THIRD 0x555

typedef struct {
    s32 depth;                  /* 00 */
    s32 fade;                   /* 04 */
    s32 flag;                   /* 08 */
} RayWork;

typedef struct {
    SVECTOR corners[4];         /* 00 */
    s32 fade;                   /* 20 */
    s32 flag;                   /* 24 */
} LineWork;

typedef struct {
    SVECTOR here;               /* 00 */
    SVECTOR before;             /* 08 */
    MATRIX matrix;              /* 10 */
} SweepWork;

extern SVECTOR light_ray_sources[2];
extern RayWork *light_ray_work;
extern LineWork *light_line_work;
extern SweepWork *light_sweep_work;
extern POLY_G3 *light_ray_packet;
extern POLY_G4 *light_line_packet;

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of
 * assembly is a statement of its own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreFade(a) gte_Address12(a); GTE("swc2 $8,0($12)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")

/*
 * @routine m_alex 801B4614 GetAlexanderRayColour
 * WHAT IT DOES: Gives the colour of a ray for its age.
 * HOW: In three equal parts: from grey to blue, then darker, then to black. Past the end it is black.
 * Entry: the age, 0 to 0xFFF. Exit: the colour, red in the lowest byte.
 */
s32 GetAlexanderRayColour(s32 age)
{
    u8 red;
    u8 green;
    u8 blue;

    if (age < THIRD) {
        age *= 3;
        red = (age * -128 >> 12) + 128;
        green = (age * -64 >> 12) + 128;
        blue = 128;
    } else {
        age -= THIRD;
        if (age < THIRD) {
            age *= 3;
            red = age * 32 >> 12;
            green = (age * -64 >> 12) + 64;
            blue = (age * -64 >> 12) + 128;
        } else {
            age -= THIRD;
            if (age < THIRD) {
                age *= 3;
                red = (age * -32 >> 12) + 32;
                green = 0;
                blue = (age * -64 >> 12) + 64;
            } else {
                return 0;
            }
        }
    }
    return red | green << 8 | blue << 16;
}

/*
 * @routine m_alex 801B46E0 DrawAlexanderRayPiece
 * WHAT IT DOES: Draws one slice of a ray: a triangle from the ray's source to two neighbouring points on the ground.
 * HOW: The slice carries an age for each of the two points, and in its three frames both go on to the end. Each age gives a colour; the
 *      source takes that of the first point. The triangle is half clear.
 * Entry: nothing; the running task is the slice: its state is the ray. Exit: the packet pointer moves on.
 */
void DrawAlexanderRayPiece(void)
{
    MovingEffectTask *task;
    s32 done;
    s32 age0;
    s32 age1;
    s32 colour0;
    s32 colour1;

    task = &effect_tasks[current_effect_task];
    light_ray_packet = battle_packet_pointer;
    SetRotMatrix(&summon_view);
    SetTransMatrix(&summon_view);
    gte_LoadCorners(&light_ray_sources[task->state], &task->place, &task->step);
    gte_TransformThree();
    gte_StorePoints(&light_ray_packet->x0, &light_ray_packet->x1, &light_ray_packet->x2);
    gte_StoreFade(&light_ray_work->fade);
    gte_StoreFlag(&light_ray_work->flag);
    gte_AverageThree();
    gte_StoreAverageDepth(&light_ray_work->depth);
    if (!(light_ray_work->flag & TOO_FAR_OUT)) {
        done = (task->frame << 12) / 6;
        age0 = task->target + ((0x1000 - task->target) * done >> 12);
        done = (task->frame + 1 << 12) / 6;
        age1 = task->otherActor + ((0x1000 - task->otherActor) * done >> 12);
        colour0 = GetAlexanderRayColour(age0);
        colour1 = GetAlexanderRayColour(age1);
        setColour0(light_ray_packet, colour0 | 0x32000000);
        setColour1(light_ray_packet, colour0);
        setColour2(light_ray_packet, colour1);
        light_ray_packet->tag = 0x06000000;
        AddPrim(&battle_frame->depths[light_ray_work->depth >> 2], light_ray_packet);
        battle_packet_pointer = light_ray_packet + 1;
    }
    if (!battle_paused) {
        task->frame += 2;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B4970 DrawAlexanderBurningLine
 * WHAT IT DOES: Draws one piece of the glowing line a ray leaves on the ground.
 * HOW: Two quads side by side, bright where they meet and black at the outer edges. Until frame 15 the line is 100 wide to each side and
 *      grey; then it grows to 1000 and turns red. The frame it was made in counts too, so all pieces end together.
 * Entry: nothing; the running task is the piece: its state is the frame it was made in. Exit: the packet pointer moves on.
 */
void DrawAlexanderBurningLine(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 width;
    s32 colour;

    task = &effect_tasks[current_effect_task];
    light_line_packet = battle_packet_pointer;
    SetRotMatrix(&summon_view);
    SetTransMatrix(&summon_view);
    frame = task->frame + task->state;
    if (frame < 15) {
        width = 100;
        colour = 0x808080;
    } else {
        frame -= 15;
        if (frame < 15) {
            done = (frame << 12) / 15;
            width = (done * 900 >> 12) + 100;
            colour = 128 | (done * -128 >> 12) + 128 << 8 | (done * -128 >> 12) + 128 << 16;
        } else {
            width = 1000;
            colour = 128;
        }
    }
    light_line_work->corners[0].vx = light_line_work->corners[2].vx = task->place.vx;
    light_line_work->corners[0].vz = task->place.vz - width;
    light_line_work->corners[2].vz = task->place.vz;
    light_line_work->corners[0].vy = light_line_work->corners[2].vy = 0;
    light_line_work->corners[1].vx = light_line_work->corners[3].vx = task->step.vx;
    light_line_work->corners[1].vz = task->step.vz - width;
    light_line_work->corners[3].vz = task->step.vz;
    light_line_work->corners[1].vy = light_line_work->corners[3].vy = 0;
    RotTransPers4(&light_line_work->corners[0], &light_line_work->corners[1], &light_line_work->corners[2], &light_line_work->corners[3],
        (u32 *)&light_line_packet->x0, (u32 *)&light_line_packet->x1, (u32 *)&light_line_packet->x2, (u32 *)&light_line_packet->x3, &light_line_work->fade, &light_line_work->flag);
    if (!(light_line_work->flag & TOO_FAR_OUT)) {
        setColour0(light_line_packet, setColour1(light_line_packet, 0x3A000000));
        setColour2(light_line_packet, setColour3(light_line_packet, colour));
        light_line_packet->tag = 0x08000000;
        AddPrim(&battle_frame->depths[FARTHEST_DEPTH], light_line_packet);
        light_line_packet++;
    }
    light_line_work->corners[0].vz += width;
    light_line_work->corners[2].vz += width;
    light_line_work->corners[1].vz += width;
    light_line_work->corners[3].vz += width;
    RotTransPers4(&light_line_work->corners[0], &light_line_work->corners[1], &light_line_work->corners[2], &light_line_work->corners[3],
        (u32 *)&light_line_packet->x0, (u32 *)&light_line_packet->x1, (u32 *)&light_line_packet->x2, (u32 *)&light_line_packet->x3, &light_line_work->fade, &light_line_work->flag);
    if (!(light_line_work->flag & TOO_FAR_OUT)) {
        setColour0(light_line_packet, setColour1(light_line_packet, colour | 0x3A000000));
        setColour2(light_line_packet, setColour3(light_line_packet, 0x3A000000));
        light_line_packet->tag = 0x08000000;
        AddPrim(&battle_frame->depths[FARTHEST_DEPTH], light_line_packet);
        light_line_packet++;
    }
    battle_packet_pointer = light_line_packet;
    if (!battle_paused) {
        task->frame++;
        if (task->frame + task->state >= 35) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B4CD4 RunAlexanderRay
 * WHAT IT DOES: Sweeps one ray over the ground for 15 frames.
 * HOW: The point it hits runs along an oval with a second swing on top, turned as a whole and 5000 away. Each frame makes two steps, and
 *      each step a slice of the ray and a piece of the line between the old and the new point. From frame 10 on the slices are
 *      born older, so the ray dies away.
 * Entry: nothing; the running task holds the two angles, their speeds, the turn (place.vz) and the swing (valueD). Exit:
 *        nothing.
 */
void RunAlexanderRay(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    s32 step;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        light_sweep_work->here.vx = 0;
        light_sweep_work->here.vy = task->place.vz;
        light_sweep_work->here.vz = 0;
        RotMatrixYXZ(&light_sweep_work->here, &light_sweep_work->matrix);
        for (i = 0; i < 2; i++) {
            light_sweep_work->before.vx = rcos(task->place.vx) * 3000 >> 12;
            light_sweep_work->before.vy = 0;
            light_sweep_work->before.vz = (rsin(task->place.vx) * 1000 >> 12) + (task->valueD * rsin(task->place.vy) >> 12);
            ApplyMatrixSV(&light_sweep_work->matrix, &light_sweep_work->before, &light_sweep_work->before);
            light_sweep_work->before.vz += 5000;
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            light_sweep_work->here.vx = rcos(task->place.vx) * 3000 >> 12;
            light_sweep_work->here.vy = 0;
            light_sweep_work->here.vz = (rsin(task->place.vx) * 1000 >> 12) + (task->valueD * rsin(task->place.vy) >> 12);
            ApplyMatrixSV(&light_sweep_work->matrix, &light_sweep_work->here, &light_sweep_work->here);
            light_sweep_work->here.vz += 5000;
            made = &effect_tasks[StartEffectTask(DrawAlexanderRayPiece)];
            made->state = task->state;
            made->frame = 1 - i;
            if (task->frame < 10) {
                made->target = 0;
                made->otherActor = 0;
            } else {
                step = (task->frame - 10) * 2 + i;
                made->otherActor = (step << 12) / 10;
                step++;
                made->target = (step << 12) / 10;
            }
            made->place = light_sweep_work->here;
            made->step = light_sweep_work->before;
            made = &effect_tasks[StartEffectTask(DrawAlexanderBurningLine)];
            made->state = task->frame;
            made->place = light_sweep_work->here;
            made->step = light_sweep_work->before;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}
