/* The limit break Dynamite: the attacker holds a stick with a burning fuse, throws it into the middle of the targets, and it bursts there. */
#include "../m_dokufuki/battle_effect_calls.h"

#define SPARKS 10
#define PIECES 20
#define FLIGHT_FRAMES 20

#define FRAME_STICK_SHOWN 17
#define FRAME_FUSE_LIT 42
#define FRAME_THROWN 70
#define FRAME_BURST 90
#define FRAME_HIT 110
#define FRAME_END 120

extern u8 dynamite_textures[];
extern SVECTOR dynamite_fuse_end;
extern SVECTOR dynamite_spark_reach;
extern VECTOR dynamite_thrown_scale;
extern ModelDrawRequest dynamite_thrown_request;
extern SVECTOR dynamite_thrown_turn;
extern VECTOR dynamite_held_scale;
extern ModelDrawRequest dynamite_held_request;
extern TintedSpriteRequest dynamite_piece_request;
extern ModelDrawRequest dynamite_blast_request;
extern void *dynamite_packets;
extern s16 dynamite_targets;

extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern void SetLineG2(LINE_G2 *line);
extern void SetTile1(TILE_1 *tile);
extern void SetSemiTrans(void *packet, s32 on);

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void DynamitePacketBufferTask(void);

/*
 * @routine m_dynamite 801B04D0 DrawDynamiteFuseSparks
 * WHAT IT DOES: Draws the sparks of the burning fuse of a stick of dynamite.
 * HOW: Finds the end of the fuse with the turn of the stick. Ten times it draws a line from there in a random direction, bright at the fuse and
 *      black at its end, and a bright point in another random direction. Each reaches 100 to 199 units.
 * Entry: the stick's place, its turn, the angle of the actor who holds it. Exit: the packet pointer moves on.
 */
void DrawDynamiteFuseSparks(SVECTOR *place, SVECTOR *stickTurn, s16 angle)
{
    SVECTOR turn;
    SVECTOR fuse;
    SVECTOR spark;
    MATRIX matrix;
    s32 flag;
    s32 cue;
    s32 depth;
    LINE_G2 *line;
    TILE_1 *point;
    s16 i;

    RotMatrix(stickTurn, &matrix);
    RotMatrixY(angle, &matrix);
    matrix.t[0] = place->vx;
    matrix.t[1] = place->vy;
    matrix.t[2] = place->vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&dynamite_fuse_end, &fuse, &flag);
    for (i = 0; i < SPARKS; i++) {
        turn.vx = rand() % 0x1000;
        turn.vy = rand() % 0x1000;
        turn.vz = 0;
        RotMatrixYXZ(&turn, &matrix);
        matrix.t[0] = fuse.vx;
        matrix.t[1] = fuse.vy;
        matrix.t[2] = fuse.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        dynamite_spark_reach.vz = rand() % 100 + 100;
        RotTransSV(&dynamite_spark_reach, &spark, &flag);
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        line = dynamite_packets;
        SetLineG2(line);
        SetSemiTrans(line, 1);
        depth = RotTransPers(&fuse, (u32 *)&line->x0, &cue, &flag);
        if (depth > 0) {
            line->r0 = line->g0 = line->b0 = line->b1 = 0;
            line->g1 = 64;
            line->r1 = 128;
            RotTransPers(&spark, (u32 *)&line->x1, &cue, &flag);
            AddPrim(&battle_frame->depths[depth >> 2], line);
            dynamite_packets = line + 1;
        }
        turn.vx = rand() % 0x1000;
        turn.vy = rand() % 0x1000;
        turn.vz = 0;
        RotMatrixYXZ(&turn, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        dynamite_spark_reach.vz = rand() % 100 + 100;
        RotTransSV(&dynamite_spark_reach, &spark, &flag);
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        point = dynamite_packets;
        SetTile1(point);
        SetSemiTrans(point, 1);
        depth = RotTransPers(&spark, (u32 *)&point->x0, &cue, &flag);
        if (depth > 0) {
            point->r0 = 128;
            point->g0 = 64;
            point->b0 = 0;
            AddPrim(&battle_frame->depths[depth >> 2], point);
            dynamite_packets = point + 1;
        }
    }
}

/*
 * @routine m_dynamite 801B0898 DrawThrownDynamiteTask
 * WHAT IT DOES: Draws the thrown stick of dynamite and moves it on.
 * HOW: The stick turns over as it flies and leaves sparks. It falls and ends after 20 frames, at its target.
 * Entry: nothing; the running task holds the place, the step and the way it was thrown in valueC. Exit: the packet pointer moves on.
 */
void DrawThrownDynamiteTask(void)
{
    MATRIX unused;              /* never used; the original keeps room for it */
    MATRIX matrix;
    MATRIX view;
    MovingEffectTask *stick;

    stick = &effect_tasks[current_effect_task];
    dynamite_thrown_turn.vz = -stick->frame * 512;
    dynamite_thrown_turn.vy = stick->valueC + 0x400;
    RotMatrix(&dynamite_thrown_turn, &matrix);
    ScaleMatrix(&matrix, &dynamite_thrown_scale);
    matrix.t[0] = stick->place.vx;
    matrix.t[1] = stick->place.vy;
    matrix.t[2] = stick->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&dynamite_thrown_request, dynamite_packets);
    DrawDynamiteFuseSparks(&stick->place, &dynamite_thrown_turn, 0);
    if (!battle_paused) {
        stick->place.vx += stick->step.vx;
        stick->place.vy += stick->step.vy;
        stick->place.vz += stick->step.vz;
        stick->step.vy += 20;
        stick->frame++;
        if (stick->frame == FLIGHT_FRAMES) {
            stick->state = -1;
        }
    }
}

/*
 * @routine m_dynamite 801B0A30 DrawHeldDynamiteTask
 * WHAT IT DOES: Draws the stick of dynamite in the attacker's hand.
 * HOW: The stick gets the place and the turn of the body part that holds it, set a little off the hand. The fuse gives sparks from frame 25 on.
 *      It ends at 53, when the stick is thrown.
 * Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
 */
void DrawHeldDynamiteTask(void)
{
    MATRIX unused;              /* never used; the original keeps room for it */
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR place;
    SVECTOR offset;
    s32 flag;
    MovingEffectTask *stick;
    s16 angle;

    stick = &effect_tasks[current_effect_task];
    GetActorBonePosition(stick->otherActor, battleModels[stick->otherActor].attachPart6, &place);
    turn.vx = battleModels[stick->otherActor].parts[battleModels[stick->otherActor].attachPart6].turn.vx;
    turn.vy = battleModels[stick->otherActor].parts[battleModels[stick->otherActor].attachPart6].turn.vy;
    turn.vz = battleModels[stick->otherActor].parts[battleModels[stick->otherActor].attachPart6].turn.vz;
    angle = battleModels[stick->otherActor].turn.vy;
    RotMatrix(&turn, &matrix);
    RotMatrixY(angle, &matrix);
    offset.vx = 20;
    offset.vy = -50;
    offset.vz = -30;
    matrix.t[0] = place.vx;
    matrix.t[1] = place.vy;
    matrix.t[2] = place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&offset, &place, &flag);
    turn.vx -= 600;
    turn.vz -= 400;
    RotMatrix(&turn, &matrix);
    RotMatrixY(angle, &matrix);
    ScaleMatrix(&matrix, &dynamite_held_scale);
    matrix.t[0] = place.vx;
    matrix.t[1] = place.vy;
    matrix.t[2] = place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&dynamite_held_request, dynamite_packets);
    if (stick->frame >= 25) {
        VECTOR unusedScale;     /* never used; the original keeps room for it, after the flag */

        DrawDynamiteFuseSparks(&place, &turn, angle);
    }
    if (!battle_paused) {
        stick->frame++;
        if (stick->frame == 53) {
            stick->state = -1;
        }
    }
}

/*
 * @routine m_dynamite 801B0DB4 DrawDynamitePieceTask
 * WHAT IT DOES: Draws one glowing piece of the burst stick and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight. It falls, bounces off the ground and
 *      gets darker in its last 8 frames. It ends after 30 frames.
 * Entry: nothing; the running task holds the place, the step, the turn in stepC and the picture in stepD. Exit: the packet pointer moves on.
 */
void DrawDynamitePieceTask(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 22 ? 8 : 30 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->stepC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x800;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    dynamite_piece_request.frame = piece->stepD;
    dynamite_piece_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    dynamite_piece_request.colour.r = dynamite_piece_request.colour.g = dynamite_piece_request.colour.b = light << 4;
    DRAW_SPRITE(&dynamite_piece_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->stepC += 0x200;
        piece->frame++;
        if (piece->frame == 30) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_dynamite 801B0FD0 DrawDynamiteBlastTask
 * WHAT IT DOES: Draws the blast of the dynamite.
 * HOW: A model that turns, grows and fades out in 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDynamiteBlastTask(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *blast;

    blast = &effect_tasks[current_effect_task];
    turn.vy = blast->frame * 32;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = blast->frame * 200 + 0x400;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = blast->place.vx;
    matrix.t[1] = blast->place.vy;
    matrix.t[2] = blast->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    dynamite_blast_request.fade = blast->frame * 120;
    DRAW_MODEL(&dynamite_blast_request, dynamite_packets);
    if (!battle_paused) {
        blast->frame++;
        if (blast->frame == 30) {
            blast->state = -1;
        }
    }
}

/*
 * @routine m_dynamite 801B111C DirectDynamiteTask
 * WHAT IT DOES: Runs the limit break Dynamite frame by frame.
 * HOW: Frame 17 shows the stick in the attacker's hand, 42 plays the fuse's sound, 70 throws the stick at the middle of the targets, 90 bursts it
 *      into a blast and 20 pieces with a sound, 110 tells the battle of the hit on every target. It ends at 120.
 * Entry: nothing; the running task holds the targets' middle where others have their step, and the attacker. Exit: nothing.
 */
void DirectDynamiteTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == FRAME_STICK_SHOWN) {
            started = &effect_tasks[StartEffectTask(DrawHeldDynamiteTask)];
            started->otherActor = task->otherActor;
        }
        if (task->frame == FRAME_FUSE_LIT) {
            PlayBattleSoundAtActor(278, task->otherActor, 64);
        }
        if (task->frame == FRAME_THROWN) {
            started = &effect_tasks[StartEffectTask(DrawThrownDynamiteTask)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart9, &started->place);
            started->valueC = ratan2(task->step.vx - started->place.vx, task->step.vz - started->place.vz);
            started->step.vx = (task->step.vx - started->place.vx) / FLIGHT_FRAMES;
            started->step.vy = -200;
            started->step.vz = (task->step.vz - started->place.vz) / FLIGHT_FRAMES;
        }
        if (task->frame == FRAME_HIT) {
            for (i = 0; i < ACTORS; i++) {
                if (dynamite_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == FRAME_BURST) {
            started = &effect_tasks[StartEffectTask(DrawDynamiteBlastTask)];
            started->place.vx = task->step.vx;
            started->place.vy = 0;
            started->place.vz = task->step.vz;
            for (i = 0; i < PIECES; i++) {
                started = &effect_tasks[StartEffectTask(DrawDynamitePieceTask)];
                started->place.vx = task->step.vx;
                started->place.vz = task->step.vz;
                started->place.vy = 0;
                RandomPointOnSphere(-300, 50, &started->step);
                started->stepD = rand() % 3;
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_dynamite 801B13F8 StartDynamite
 * WHAT IT DOES: Starts the limit break Dynamite.
 * HOW: Starts the task that changes the packet buffers, keeps the targets, loads the textures and starts the timetable with the middle of the
 *      targets.
 * Entry: targets, a bit for each actor; attacker. Exit: the tasks run.
 */
void StartDynamite(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(DynamitePacketBufferTask);
    dynamite_targets = targets;
    EffectTexturesLoad(dynamite_textures, 0, 0, 0);
    task = &effect_tasks[StartEffectTask(DirectDynamiteTask)];
    GetTargetsCentre(targets, &task->step);
    task->otherActor = attacker;
}
