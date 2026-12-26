/* The enemy attack Vacuum: a funnel of wind opens at the attacker, balls of air fly out of it on a cone that closes on the target, and streaks of
 * light follow them. */
#include "../m_hado/attack_effects.h"

#define STREAKS 200
#define STREAK_FRAMES 8
#define FLIGHT_FRAMES 10
#define FLIGHT_START 5000               /* how far from the attacker a ball sets out */
#define FLIGHT_STEP 300
#define CONE_RADIUS 3000

/* A strip of light between two places of a flight. */
typedef struct {
    s16 active;                 /* 00 */
    s16 age;                    /* 02 */
    SVECTOR start;              /* 04: before the step */
    SVECTOR end;                /* 0C: after it */
} VacuumStreak;

/* One flight along the cone. The place is worked out in the cone's own axes. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR root;               /* 04: the tip of the cone */
    SVECTOR way;                /* 0C: from the tip to the ball */
    SVECTOR turn;               /* 14: of the cone */
    s16 target;                 /* 1C */
    s16 unk1E;                  /* 1E */
} VacuumTask;

#define VACUUM_TASK(number) ((VacuumTask *)&effect_tasks[number])

extern u8 vacuum_textures[];
extern SpriteFrameRequest vacuum_ball_request;
extern s16 vacuum_funnel_brightness;
extern VECTOR vacuum_funnel_scale;
extern ModelDrawRequest vacuum_funnel_request;
extern SVECTOR vacuum_turn;
extern SVECTOR vacuum_funnel_place;
extern MATRIX vacuum_matrix;
extern s16 vacuum_start_angle;
extern VacuumStreak vacuum_streaks[STREAKS];
extern POLY_G4 *vacuum_packet_pointer;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);
extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);

extern void VacuumPacketBufferTask(void);
extern VacuumStreak *NewVacuumStreak(void);
extern void StartVacuumOnTarget(s32 target, s32 attacker);

/*
 * @routine m_bacume 801B008C DrawVacuumStreak
 * WHAT IT DOES: Draws one streak of light and makes it older.
 * HOW: An upright strip between the streak's two places. It grows higher and darker with its age; the older end is one step ahead in both. It gives
 *      its place back after 8 frames. While the battle is paused it is drawn but does not get older.
 * Entry: the streak. Exit: the packet pointer moves on.
 */
void DrawVacuumStreak(VacuumStreak *streak)
{
    SVECTOR top0;
    SVECTOR top1;
    SVECTOR bottom0;
    SVECTOR bottom1;
    s32 cue;
    s32 flag;
    s32 depth;
    POLY_G4 *packet;
    u32 colour;
    s16 height0;
    s16 height1;

    colour = 0x3A000000;
    height0 = (streak->age + 1) * 30 + 30;
    height1 = streak->age * 30 + 30;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    top0.vx = streak->start.vx;
    top0.vy = streak->start.vy - height0;
    top0.vz = streak->start.vz;
    top1.vx = streak->end.vx;
    top1.vy = streak->end.vy - height1;
    top1.vz = streak->end.vz;
    bottom0.vx = streak->start.vx;
    bottom0.vy = streak->start.vy + height0;
    bottom0.vz = streak->start.vz;
    bottom1.vx = streak->end.vx;
    bottom1.vy = streak->end.vy + height1;
    bottom1.vz = streak->end.vz;
    packet = vacuum_packet_pointer;
    depth = RotAverage4(&top0, &top1, &bottom0, &bottom1, (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &cue, &flag);
    if (depth > 0) {
        colour += (STREAK_FRAMES - streak->age) * 0x101010;
        packet->tag = 0x08000000;
        setColour0(packet, setColour2(packet, colour - 0x101010));
        setColour1(packet, setColour3(packet, colour));
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        vacuum_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        streak->age++;
        if (streak->age == STREAK_FRAMES) {
            streak->active = 0;
        }
    }
}

/*
 * @routine m_bacume 801B0294 DrawVacuumStreaks
 * WHAT IT DOES: Draws all streaks of light there are.
 * HOW: Goes through the table, passes over the free places and counts the rest.
 * Entry: nothing. Exit: how many streaks were drawn.
 */
s32 DrawVacuumStreaks(void)
{
    s32 drawn;
    s32 i;

    drawn = 0;
    for (i = 0; i < STREAKS; i++) {
        if (vacuum_streaks[i].active) {
            DrawVacuumStreak(&vacuum_streaks[i]);
            drawn++;
        }
    }
    return drawn;
}

/*
 * @routine m_bacume 801B0368 DrawVacuumBall
 * WHAT IT DOES: Draws one ball of air and moves it to the tip of the cone.
 * HOW: The ball's way from the tip is turned with the cone. The way across gets a quarter shorter in every frame, the way along by 300. The sprite
 *      has two pictures that change in every frame. It ends after 10 frames.
 * Entry: nothing; the running task holds the flight. Exit: the packet pointer moves on.
 */
void DrawVacuumBall(void)
{
    SVECTOR place;
    MATRIX matrix;
    s32 flag;
    VacuumTask *ball;

    ball = VACUUM_TASK(current_effect_task);
    place.vx = ball->way.vx;
    place.vy = ball->way.vy;
    place.vz = ball->way.vz;
    RotMatrixYXZ(&ball->turn, &matrix);
    matrix.t[0] = ball->root.vx;
    matrix.t[1] = ball->root.vy;
    matrix.t[2] = ball->root.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&place, &place, &flag);
    PlaceScaledBillboard(&place, 0x2000, 0);
    vacuum_ball_request.frame = ball->frame % 2;
    vacuum_packet_pointer = DrawEffectSpriteFrame(&vacuum_ball_request, battle_frame->depths, 12, vacuum_packet_pointer);
    if (!battle_paused) {
        ball->way.vx += (0 - ball->way.vx) / 4;
        ball->way.vy += (0 - ball->way.vy) / 4;
        ball->way.vz -= FLIGHT_STEP;
        ball->frame++;
        if (ball->frame == FLIGHT_FRAMES) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_bacume 801B04F8 RunVacuumStreak
 * WHAT IT DOES: Flies along the cone like a ball and leaves a streak of light behind it in every frame.
 * HOW: The place before the step and the one after it are turned with the cone; they are the two ends of the new streak. Nothing is left when all
 *      200 streaks are in use. It ends after 10 frames. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the flight. Exit: a new streak.
 */
void RunVacuumStreak(void)
{
    s32 spare[2];               /* never used; the original keeps room for it */
    SVECTOR before;
    SVECTOR after;
    MATRIX matrix;
    s32 flag;
    VacuumTask *flight;
    VacuumStreak *streak;

    flight = VACUUM_TASK(current_effect_task);
    if (!battle_paused) {
        before.vx = flight->way.vx;
        before.vy = flight->way.vy;
        before.vz = flight->way.vz;
        after.vx = flight->way.vx += (0 - flight->way.vx) / 4;
        after.vy = flight->way.vy += (0 - flight->way.vy) / 4;
        after.vz = flight->way.vz -= FLIGHT_STEP;
        RotMatrixYXZ(&flight->turn, &matrix);
        matrix.t[0] = flight->root.vx;
        matrix.t[1] = flight->root.vy;
        matrix.t[2] = flight->root.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&before, &before, &flag);
        RotTransSV(&after, &after, &flag);
        streak = NewVacuumStreak();
        if (streak) {
            streak->start.vx = before.vx;
            streak->start.vy = before.vy;
            streak->start.vz = before.vz;
            streak->end.vx = after.vx;
            streak->end.vy = after.vy;
            streak->end.vz = after.vz;
            streak->age = 0;
        }
        flight->frame++;
        if (flight->frame == FLIGHT_FRAMES) {
            flight->state = -1;
        }
    }
}

/*
 * @routine m_bacume 801B06AC DrawVacuumFunnel
 * WHAT IT DOES: Draws the funnel of wind and shakes the camera.
 * HOW: The model has five textures that follow each other. It comes out of black in the first 6 frames and goes back in the last 5. The point the
 *      camera looks at goes up and down by 32 in turn. It ends after 36 frames.
 * Entry: nothing; the running task holds the place and the turn. Exit: the packet pointer moves on.
 */
void DrawVacuumFunnel(void)
{
    MATRIX matrix;
    MATRIX view;
    VacuumTask *funnel;

    funnel = VACUUM_TASK(current_effect_task);
    RotMatrixYXZ(&funnel->turn, &matrix);
    ScaleMatrix(&matrix, &vacuum_funnel_scale);
    matrix.t[0] = funnel->root.vx;
    matrix.t[1] = funnel->root.vy;
    matrix.t[2] = funnel->root.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    vacuum_funnel_request.palette = funnel->frame % 5 * 3 * 64;
    vacuum_funnel_request.fade = vacuum_funnel_brightness * 112 / 6;
    vacuum_packet_pointer = DrawEffectModel(&vacuum_funnel_request, battle_frame->depths, 12, vacuum_packet_pointer);
    if (!battle_paused) {
        if (funnel->frame < 6) {
            vacuum_funnel_brightness++;
        }
        if (funnel->frame > 30) {
            vacuum_funnel_brightness--;
        }
        camera_target.vy += funnel->frame % 2 * 64 - 32;
        funnel->frame++;
        if (funnel->frame == 36) {
            funnel->state = -1;
        }
    }
}

/*
 * @routine m_bacume 801B08C4 RunVacuum
 * WHAT IT DOES: Runs Vacuum on one target frame by frame.
 * HOW: Draws the streaks. Frame 0 works out the turn of the cone from the attacker to the target and opens the funnel a little way in front. In
 *      frames 1 to 23 one flight that leaves streaks and two balls set out, each at a random angle of the cone. Frame 20 shows the mark of the hit.
 *      It ends from frame 30 on, when no streak is left, and gives the stage its light back.
 * Entry: nothing; the running task holds the tip of the cone, the target's place as its way, and the target. Exit: nothing.
 */
void RunVacuum(void)
{
    s32 flag;
    VacuumTask *task;
    VacuumTask *made;
    s16 streaks;
    s16 i;

    task = VACUUM_TASK(current_effect_task);
    streaks = DrawVacuumStreaks();
    if (!battle_paused) {
        if (task->frame == 0) {
            vacuum_turn.vy = ratan2(task->way.vx - task->root.vx, task->way.vz - task->root.vz);
            vacuum_turn.vx = vacuum_turn.vz = 0;
            RotMatrixYXZ(&vacuum_turn, &vacuum_matrix);
            vacuum_matrix.t[0] = vacuum_matrix.t[1] = vacuum_matrix.t[2] = 0;
            SetRotMatrix(&vacuum_matrix);
            SetTransMatrix(&vacuum_matrix);
            vacuum_funnel_place.vx = 0;
            vacuum_funnel_place.vy = 0;
            vacuum_funnel_place.vz = 2400;
            RotTransSV(&vacuum_funnel_place, &vacuum_funnel_place, &flag);
            made = VACUUM_TASK(StartEffectTask(DrawVacuumFunnel));
            made->root.vx = task->root.vx + vacuum_funnel_place.vx;
            made->root.vy = task->root.vy + vacuum_funnel_place.vy;
            made->root.vz = task->root.vz + vacuum_funnel_place.vz;
            made->turn.vy = vacuum_turn.vy + 0x800;
            made->turn.vx = made->turn.vz = 0;
        }
        if (task->frame > 0 && task->frame < 24) {
            made = VACUUM_TASK(StartEffectTask(RunVacuumStreak));
            vacuum_start_angle = rand() % 0x1000;
            made->way.vx = rcos(vacuum_start_angle) * CONE_RADIUS >> 12;
            made->way.vy = rsin(vacuum_start_angle) * CONE_RADIUS >> 12;
            made->way.vz = FLIGHT_START;
            made->root.vx = task->root.vx;
            made->root.vy = task->root.vy;
            made->root.vz = task->root.vz;
            made->turn.vy = vacuum_turn.vy;
            made->turn.vx = made->turn.vz = 0;
            for (i = 0; i < 2; i++) {
                made = VACUUM_TASK(StartEffectTask(DrawVacuumBall));
                vacuum_start_angle = rand() % 0x1000;
                made->way.vx = rcos(vacuum_start_angle) * CONE_RADIUS >> 12;
                made->way.vy = rsin(vacuum_start_angle) * CONE_RADIUS >> 12;
                made->way.vz = FLIGHT_START;
                made->root.vx = task->root.vx;
                made->root.vy = task->root.vy;
                made->root.vz = task->root.vz;
                made->turn.vy = vacuum_turn.vy;
                made->turn.vx = made->turn.vz = 0;
            }
        }
        if (task->frame == 20) {
            StartHitMarkScaled(task->target, 49, 0x4000);
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame >= 30 && !streaks) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_bacume 801B0C9C StartVacuumOnTarget
 * WHAT IT DOES: Starts Vacuum at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartVacuumOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunVacuum)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_bacume 801B0D5C StartVacuum
 * WHAT IT DOES: Starts Vacuum.
 * HOW: Starts the task for the drawing memory, loads the textures, starts the attack on each target four frames apart, empties the table of streaks,
 *      plays the sound at the attacker and lets the stage go to black by three quarters.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartVacuum(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(VacuumPacketBufferTask);
    EffectTexturesLoad(vacuum_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartVacuumOnTarget);
    for (i = 0; i < STREAKS; i++) {
        vacuum_streaks[i].active = 0;
    }
    PlayBattleSoundAtActor(97, attacker, 64);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 8);
}
