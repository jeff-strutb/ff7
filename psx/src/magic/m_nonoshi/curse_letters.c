/* The curse that an enemy speaks: letters fly out of its mouth to the target one after another, circle there, and break into pieces. */
#include "../m_raise/spell_calls.h"

#define LETTER_PIECES 128
#define FLIGHT_FRAMES 20
#define LAST_LETTER 4

extern u8 curse_textures[];
extern s16 currentDrawTask;
extern u8 singleTargetActor;
extern LongAnimation curse_mouth_spark_animation;
extern s16 curse_letters_burst;
extern SpriteFrameRequest curse_mouth_spark_request;
extern ModelDrawRequest curse_ring_request;
extern SVECTOR curse_ring_turn;
extern ModelDrawRequest curse_burst_request;
extern VECTOR curse_burst_scale;
extern SVECTOR curse_burst_turn;
extern ModelDrawRequest curse_letter_request;
extern s32 *curse_letter_models[];
extern SVECTOR curse_piece_places[LETTER_PIECES];
extern SVECTOR curse_piece_steps[LETTER_PIECES];
extern void *curse_packet_pointer;

extern void *DrawCurseModelPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *places, MATRIX *view, MATRIX *own);
extern void RandomPointOnSphere(s32 distance, s16 spread, SVECTOR *point);
extern void CursePacketBufferTask(void);
extern void DrawCurseHitSpark(void);
extern void StartCurseLettersOnTarget(s32 target, s32 attacker);

/*
 * @routine m_nonoshi 801B16BC DrawCurseMouthSpark
 * WHAT IT DOES: Draws one spark at the mouth the letters come out of.
 * HOW: An animated picture that faces the camera and rises by 20 a frame. It ends with its animation.
 * Entry: nothing; the running drawing task holds the place. Exit: the packet pointer moves on.
 */
void DrawCurseMouthSpark(void)
{
    MovingEffectTask *spark;

    spark = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&spark->place, 0x1800, 0);
    curse_mouth_spark_request.frame = spark->frame;
    DRAW_SPRITE(&curse_mouth_spark_request, battle_packet_pointer);
    if (!battle_paused) {
        spark->place.vy -= 20;
        spark->frame++;
        if (spark->frame >= curse_mouth_spark_animation.frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_nonoshi 801B1784 ResetCurseLetterPieces
 * WHAT IT DOES: Puts the pieces of the letters back together and gives each one a new way to fly.
 * HOW: All go to the middle. The ways are random points on a shell above it.
 * Entry: nothing. Exit: the places and the steps of the pieces.
 */
void ResetCurseLetterPieces(void)
{
    s16 i;

    for (i = 0; i < LETTER_PIECES; i++) {
        curse_piece_places[i].vx = curse_piece_places[i].vy = curse_piece_places[i].vz = 0;
        RandomPointOnSphere(-150, 50, &curse_piece_steps[i]);
    }
}

/*
 * @routine m_nonoshi 801B1818 MoveCurseLetterPieces
 * WHAT IT DOES: Moves the pieces of the letters on by one frame.
 * HOW: They fall, faster by 20 in each frame, and jump up again from the height they burst at.
 * Entry: nothing. Exit: the places and the steps of the pieces.
 */
void MoveCurseLetterPieces(void)
{
    s16 i;

    for (i = 0; i < LETTER_PIECES; i++) {
        curse_piece_places[i].vx += curse_piece_steps[i].vx;
        curse_piece_places[i].vy += curse_piece_steps[i].vy;
        curse_piece_places[i].vz += curse_piece_steps[i].vz;
        curse_piece_steps[i].vy += 20;
        if (curse_piece_places[i].vy > 0) {
            curse_piece_places[i].vy = 0;
            curse_piece_steps[i].vy = -curse_piece_steps[i].vy;
        }
    }
}

/*
 * @routine m_nonoshi 801B1954 DrawCurseRing
 * WHAT IT DOES: Draws the ring that spreads from the target when the letters burst.
 * HOW: It grows and gets darker for 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCurseRing(void)
{
    VECTOR scale;
    MATRIX matrix;
    MATRIX view;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&curse_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 1600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    curse_ring_request.fade = 128 - ring->frame * 6;
    DRAW_MODEL(&curse_ring_request, curse_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_nonoshi 801B1AA8 DrawCurseBurst
 * WHAT IT DOES: Draws the pieces the letters break into.
 * HOW: A model whose triangles all have a place of their own and turn about themselves. They get darker for 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer and the pieces move on.
 */
void DrawCurseBurst(void)
{
    MATRIX view;
    MATRIX matrix;
    MATRIX tumble;
    SVECTOR turn;
    MovingEffectTask *burst;

    burst = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&curse_burst_turn, &matrix);
    ScaleMatrix(&matrix, &curse_burst_scale);
    matrix.t[0] = burst->place.vx;
    matrix.t[1] = burst->place.vy;
    matrix.t[2] = burst->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetFarColor(0, 0, 0);
    turn.vx = burst->frame << 9;
    turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &tumble);
    curse_burst_request.fade = burst->frame * 200;
    curse_packet_pointer = DrawCurseModelPieces(&curse_burst_request, battle_frame->depths, 12, curse_packet_pointer, curse_piece_places, &view, &tumble);
    if (!battle_paused) {
        MoveCurseLetterPieces();
        burst->frame++;
        if (burst->frame == 20) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_nonoshi 801B1C0C DrawCurseLetter
 * WHAT IT DOES: Draws one letter and moves it on.
 * HOW: It flies to the target in 20 frames, on a circle round its way that gets wider, and grows and tumbles. Then the circle gets narrower until
 *      frame 40. There the last letter starts the burst, and that ends all letters.
 * Entry: nothing; the running task holds place and step, the angle on the circle in valueC, the letter in stepC, the circle's radius in valueD, the
 *        size in stepD and the tilt in target. Exit: the packet pointer moves on.
 */
void DrawCurseLetter(void)
{
    MATRIX view;
    VECTOR scale;
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    MATRIX unused;              /* never used; the original keeps room for it */
    ShownEffectTask *letter;
    MovingEffectTask *burst;

    letter = RUNNING_TASK;
    offset.vx = rsin(letter->valueC) * letter->valueD >> 12;
    offset.vz = rcos(letter->valueC) * letter->valueD >> 12;
    turn.vx = letter->valueE;
    turn.vy = letter->valueC;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = letter->stepD;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = letter->place.vx + offset.vx;
    matrix.t[1] = letter->place.vy;
    matrix.t[2] = letter->place.vz + offset.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetFarColor(0, 0, 0);
    curse_letter_request.model = curse_letter_models[letter->stepC];
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&curse_letter_request, curse_packet_pointer);
    if (!battle_paused) {
        if (letter->frame < FLIGHT_FRAMES) {
            letter->place.vx += letter->stepX;
            letter->place.vy += letter->stepY;
            letter->place.vz += letter->stepZ;
            letter->stepD += 192;
            letter->valueD = rsin(letter->frame * 60) * 1000 >> 12;
            letter->valueE += 190;
        }
        if (letter->frame >= FLIGHT_FRAMES && letter->frame <= 40) {
            letter->valueD -= 30;
        }
        if (letter->frame == 40 && letter->stepC == LAST_LETTER) {
            burst = &effect_tasks[StartEffectTask(DrawCurseBurst)];
            burst->place.vx = letter->place.vx;
            burst->place.vy = letter->place.vy;
            burst->place.vz = letter->place.vz;
            burst->place.vy += 200;
            curse_letters_burst = 1;
        }
        if (curse_letters_burst == 1) {
            letter->state = -1;
        }
        letter->valueC += 0x100;
        letter->frame++;
    }
}

/*
 * @routine m_nonoshi 801B1EE0 RunCurseLetters
 * WHAT IT DOES: Runs the curse on one target.
 * HOW: Five letters start, one in every third frame, each with a spark about the mouth. Two sparks a frame appear about the target from frame 41 to
 *      47. At 50 the ring starts and the battle is told of the hit. The task ends at 80.
 * Entry: nothing; the running task holds the mouth in place, the target's middle in step, and the target. Exit: the pieces have started.
 */
void RunCurseLetters(void)
{
    SVECTOR unused;             /* never used; the original keeps room for it */
    ShownEffectTask *curse;
    ShownEffectTask *piece;
    s16 i;

    curse = RUNNING_TASK;
    if (!battle_paused) {
        if (curse->frame < 15 && curse->frame % 3 == 0) {
            piece = START_TASK(DrawCurseLetter);
            piece->place.vx = curse->place.vx;
            piece->place.vy = curse->place.vy;
            piece->place.vz = curse->place.vz;
            piece->stepX = (curse->stepX - curse->place.vx) / FLIGHT_FRAMES;
            piece->stepY = (curse->stepY - curse->place.vy) / FLIGHT_FRAMES;
            piece->stepZ = (curse->stepZ - curse->place.vz) / FLIGHT_FRAMES;
            piece->valueC = 0;
            piece->valueD = 0;
            piece->stepD = 0x400;
            piece->valueE = 0;
            piece->stepC = curse->frame / 3;
            piece = (ShownEffectTask *)&drawTasks[StartDrawTask(DrawCurseMouthSpark)];
            piece->place.vx = curse->place.vx + rand() % 400 + -200;
            piece->place.vy = curse->place.vy + rand() % 400 + -200;
            piece->place.vz = curse->place.vz + rand() % 400 + -200;
        }
        if (curse->frame == 50) {
            piece = START_TASK(DrawCurseRing);
            piece->place.vx = curse->stepX;
            piece->place.vy = curse->stepY;
            piece->place.vz = curse->stepZ;
        }
        if (curse->frame == 50) {
            ShowTargetHit(curse->valueE);
        }
        if (curse->frame > 40 && curse->frame < 48) {
            for (i = 0; i < 2; i++) {
                piece = (ShownEffectTask *)&drawTasks[StartDrawTask(DrawCurseHitSpark)];
                GetActorBonePosition(curse->valueE, battleModels[singleTargetActor].centerPart, &piece->place);
                piece->place.vx += rand() % 1000 - 500;
                piece->place.vy += rand() % 1000 - 500;
                piece->place.vz += rand() % 1000 - 500;
            }
        }
        curse->frame++;
        if (curse->frame == 80) {
            curse->state = -1;
        }
    }
}

/*
 * @routine m_nonoshi 801B2340 StartCurseLettersOnTarget
 * WHAT IT DOES: Starts the letters at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartCurseLettersOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunCurseLetters)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_nonoshi 801B2400 StartCurseLettersOnTargets
 * WHAT IT DOES: Starts the curse on all targets.
 * HOW: Starts the task that changes the packet buffers, loads the textures and has the battle start the curse on one target after another, four
 *      frames apart. A sound plays.
 * Entry: targets, attacker. Exit: the pieces of the letters are ready.
 */
void StartCurseLettersOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(CursePacketBufferTask);
    EffectTexturesLoad(curse_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartCurseLettersOnTarget);
    PlayBattleSoundAtActor(289, attacker, 64);
    ResetCurseLetterPieces();
}
