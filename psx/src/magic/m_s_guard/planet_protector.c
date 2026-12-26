/* Planet Protector: stars with trails circle round each target, then sparks fly out from it. */
#include "../m_gas/attack_calls.h"

/* Working memory in the fast RAM. Each routine lays its own things out there. */
#define FAST_RAM 0x1F800000

#define TRAIL_STARS 150
#define SPARKS 20

/* When the timetable does what. */
#define FIRST_STAR 25
#define NO_MORE_STARS 50
#define STARS_APART 5
#define LAST_FRAME 70

/* One picture a star leaves behind. */
typedef struct {
    s16 life;                   /* 00: free when it is not above 0 */
    s16 unk02;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 size;                   /* 0C */
    s16 angle;                  /* 0E */
} TrailStar;

/* A running task that moves a star or a spark. */
typedef struct {
    s16 state;                  /* 00: a star's direction, or for how long a spark keeps its colour; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: for a star the middle of its circle */
    SVECTOR step;               /* 0C: sparks only */
    s16 radius;                 /* 14: stars only, as the next two */
    s16 circleAngle;            /* 16 */
    s16 fallSpeed;              /* 18 */
    s16 size;                   /* 1A */
    s16 angle;                  /* 1C */
    s16 unk1E;                  /* 1E */
} LightTask;

extern u8 planet_protector_textures[];
extern TintedSpriteRequest planet_protector_trail_request;
extern TintedSpriteRequest planet_protector_spark_request;
extern TrailStar planet_protector_trails[];
extern void *planet_protector_packet_pointer;
extern s32 planet_protector_targets;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);

extern void StartPlanetProtectorOnTarget();
extern void PlanetProtectorPacketBufferTask(void);

/*
 * @routine m_s_guard 801B0028 DrawPlanetProtectorTrails
 * WHAT IT DOES: Draws the trails of all stars.
 * HOW: Each picture is a sprite turned about the line of sight. Its life sets its size and its light, and goes down by 2 each time. The task ends
 *      when nothing was drawn and no more than two tasks run.
 * Entry: nothing. Exit: the table of pictures is brought up to date and the packet pointer moves on.
 */
void DrawPlanetProtectorTrails(void)
{
    TrailStar *star;
    MATRIX *matrix;
    s32 i;
    SVECTOR *turn;
    MovingEffectTask *task;
    s32 *flag;
    VECTOR *scale;
    s32 drawn;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    flag = (s32 *)(FAST_RAM + 0x20);
    turn = (SVECTOR *)(FAST_RAM + 0x24);
    scale = (VECTOR *)(FAST_RAM + 0x2C);
    star = planet_protector_trails;
    drawn = 0;
    turn->vx = turn->vy = 0;
    for (i = 0; i < TRAIL_STARS; i++) {
        if (star->life > 0) {
            SetRotMatrix(&battle_camera_matrix);
            SetTransMatrix(&battle_camera_matrix);
            RotTrans(&star->place, (VECTOR *)matrix->t, flag);
            turn->vz = star->angle;
            RotMatrixYXZ(turn, matrix);
            scale->vx = scale->vy = scale->vz = star->size * (star->life * 0x1000 / 8) >> 12;
            ScaleMatrix(matrix, scale);
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            planet_protector_trail_request.red = planet_protector_trail_request.green = planet_protector_trail_request.blue = star->life * 128 / 8;
            DRAW_SPRITE(&planet_protector_trail_request, planet_protector_packet_pointer);
            star->life -= 2;
            drawn++;
        }
        star++;
    }
    if (!drawn && effect_task_count <= 2) {
        task->state = -1;
    }
}

/*
 * @routine m_s_guard 801B0200 ClearPlanetProtectorTrails
 * WHAT IT DOES: Frees all pictures of the trails.
 * HOW: Sets each life to 0.
 * Entry: nothing. Exit: the table is empty.
 */
void ClearPlanetProtectorTrails(void)
{
    s32 i;

    for (i = 0; i < TRAIL_STARS; i++) {
        planet_protector_trails[i].life = 0;
    }
}

/*
 * @routine m_s_guard 801B0228 TakePlanetProtectorTrailStar
 * WHAT IT DOES: Finds a free picture for a trail.
 * HOW: Goes through the table from the front. If none is free, the routine ends without setting its result.
 * Entry: nothing. Exit: the picture; it is not marked as used here.
 */
TrailStar *TakePlanetProtectorTrailStar(void)
{
    s32 i;

    for (i = 0; i < TRAIL_STARS; i++) {
        if (planet_protector_trails[i].life <= 0) {
            return &planet_protector_trails[i];
        }
    }
}

/*
 * @routine m_s_guard 801B0268 MovePlanetProtectorStar
 * WHAT IT DOES: Moves one star on its way down round the target and leaves its trail.
 * HOW: Two steps in each frame, and each leaves one picture. The circle gets narrower, and the narrower it is, the larger the step of the angle. The
 *      star falls slower and slower. It ends after 20 frames.
 * Entry: nothing; the running task is the star. Exit: two pictures are new in the table.
 */
void MovePlanetProtectorStar(void)
{
    TrailStar *star;
    s32 i;
    s32 angle;
    LightTask *task;

    task = (LightTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            angle = task->state ? task->circleAngle : -task->circleAngle;
            star = TakePlanetProtectorTrailStar();
            star->life = i + 7;
            star->place.vx = task->place.vx + (task->radius * rsin(angle) >> 12);
            star->place.vy = task->place.vy;
            star->place.vz = task->place.vz + (task->radius * rcos(angle) >> 12);
            star->size = task->size;
            star->angle = task->angle;
            if (task->radius > 500) {
                task->radius = task->radius * 0xD00 >> 12;
            }
            task->circleAngle += 0x21555 / task->radius;
            task->place.vy += task->fallSpeed;
            if (task->fallSpeed > 30) {
                task->fallSpeed = task->fallSpeed * 0xE00 >> 12;
            }
            task->angle += 0x100;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_s_guard 801B0444 DrawPlanetProtectorSpark
 * WHAT IT DOES: Draws one spark that flies away from the target and moves it on.
 * HOW: A half clear sprite that faces the camera and turns all the time, also while the battle is paused. It keeps its light for its own number
 *      of frames, gets darker for 5 and ends. Each frame takes an eighth of its speed away.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void DrawPlanetProtectorSpark(void)
{
    MATRIX *matrix;
    SVECTOR *turn;
    LightTask *task;
    VECTOR *scale;
    s32 age;

    task = (LightTask *)&effect_tasks[current_effect_task];
    turn = (SVECTOR *)FAST_RAM;
    matrix = (MATRIX *)(FAST_RAM + 0x08);
    scale = (VECTOR *)(FAST_RAM + 0x28);
    age = task->frame;
    if (age < task->state) {
        *(u32 *)&planet_protector_spark_request.red = 0x2E808080;
    } else {
        age -= task->state;
        if (age < 5) {
            planet_protector_spark_request.red = planet_protector_spark_request.green = planet_protector_spark_request.blue = age * -128 / 5 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceBillboard(&task->place, 0, matrix);
    turn->vx = turn->vy = 0;
    turn->vz = task->angle;
    RotMatrixYXZ(turn, matrix);
    scale->vx = scale->vy = scale->vz = task->size;
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    DRAW_SPRITE(&planet_protector_spark_request, planet_protector_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vx = task->step.vx * 0xE00 >> 12;
        task->step.vy = task->step.vy * 0xE00 >> 12;
        task->step.vz = task->step.vz * 0xE00 >> 12;
    }
    task->angle += 0x100;
}

/*
 * @routine m_s_guard 801B064C RunPlanetProtector
 * WHAT IT DOES: Runs Planet Protector at one target.
 * HOW: Frame 0 lets the stage go to a yellow light. Frames 25, 30, 35, 40 and 45 start a star each, high above the target and a fifth of a turn
 *      further each time. Frame 70 starts 20 sparks that fly up from the target, shows the effect on it, gives the stage its own
 *      light back and ends the task.
 * Entry: nothing; the running task holds the target's middle and, in state, the target's number. Exit: nothing.
 */
void RunPlanetProtector(void)
{
    LightTask *started;
    MATRIX *matrix;
    SVECTOR *turn;
    s32 i;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        turn = (SVECTOR *)FAST_RAM;
        matrix = (MATRIX *)(FAST_RAM + 0x08);
        if (task->frame == 0) {
            stage_colour_red = 128;
            stage_colour_green = 96;
            stage_colour_blue = 0;
            FadeStageBrightness(0x800, 10);
        }
        if (task->frame >= FIRST_STAR && task->frame < NO_MORE_STARS && (task->frame - FIRST_STAR) % STARS_APART == 0) {
            started = (LightTask *)&effect_tasks[StartEffectTask(MovePlanetProtectorStar)];
            started->place.vx = task->place.vx;
            started->place.vy = -(rand() % 1000 + 4500);
            started->place.vz = task->place.vz;
            started->radius = 5000;
            started->circleAngle = ((task->frame - FIRST_STAR) / STARS_APART << 12) / 5;
            started->fallSpeed = 550;
            started->size = rand() % 0x1000 + 0x800;
            started->state = rand() & 1;
            started->angle = rand() & 0xFFF;
        }
        if (task->frame == LAST_FRAME) {
            for (i = 0; i < SPARKS; i++) {
                started = (LightTask *)&effect_tasks[StartEffectTask(DrawPlanetProtectorSpark)];
                started->state = rand() % 5 + 5;
                started->size = rand() % 0x1000 + 0x800;
                turn->vx = rand() % 0x800 - 0x400;
                turn->vy = rand() & 0xFFF;
                turn->vz = 0;
                RotMatrixYXZ(turn, matrix);
                turn->vx = 0;
                turn->vy = -(rand() % 200 + 300);
                turn->vz = 0;
                ApplyMatrixSV(matrix, turn, &started->step);
                started->place = task->place;
                started->angle = rand() & 0xFFF;
            }
        }
        if (task->frame == LAST_FRAME) {
            ShowTargetHit(task->state);
        }
        if (task->frame == LAST_FRAME) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_s_guard 801B09F0 PlayPlanetProtectorSound
 * WHAT IT DOES: Plays the sound of Planet Protector.
 * HOW: Waits until frame 32, plays it from the targets' side and ends.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void PlayPlanetProtectorSound(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 32) {
            PlayEffectSound(32, GetTargetsSoundPan(planet_protector_targets), 125);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_s_guard 801B0B5C StartPlanetProtector
 * WHAT IT DOES: Starts Aerith's limit break Planet Protector.
 * HOW: Sends the pictures to the texture memory, empties the table of trails, starts the tasks for the packet buffers, the trails and the
 *      sound, and lets the effect begin at all targets at once.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartPlanetProtector(s32 targets, s32 attacker)
{
    EffectTexturesLoad(planet_protector_textures, 0, 0, 0);
    StartEffectTask(PlanetProtectorPacketBufferTask);
    ClearPlanetProtectorTrails();
    StartEffectTask(DrawPlanetProtectorTrails);
    planet_protector_targets = targets;
    ForEachTarget(targets, attacker, 0, StartPlanetProtectorOnTarget);
    StartEffectTask(PlayPlanetProtectorSound);
}
