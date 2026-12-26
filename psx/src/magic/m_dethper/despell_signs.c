/* The spell DeSpell: the large sign, the light behind it and the small signs, and the timetable that starts them. */
#include "despell.h"

#define SIGN_SIZE(radius) ((500 << 12) / (radius))      /* the size that makes a model with this radius 500 large */

extern u8 despell_textures[];
extern s32 despell_small_model[];
extern s32 despell_light_model[];
extern VECTOR despell_model_direction;
extern VECTOR despell_light_direction;
extern VECTOR despell_small_model_direction;
extern s16 despell_small_start_frames[];
extern void *despell_packet_pointer;
extern MovingEffectTask *despell_packet_task;
extern s32 despell_piece_set;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern s32 GetSoundPan(SVECTOR *place);
extern void DeSpellPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_dethper 801B11FC RunDeSpellMain
 * WHAT IT DOES: Draws the large sign, breaks it and moves its pieces.
 * HOW: The sign stands between the target and the camera and always turns its face to it, besides its own turn about the height. It fades in over 8
 *      frames. From frame 33 on its pieces are drawn in its stead. The screen is made white in frame 31 and comes back from 32 on. The target is hit
 *      in frame 44; the task ends after 53.
 * Entry: nothing; the running task holds everything. Exit: the packet pointer moves on.
 */
void RunDeSpellMain(void)
{
    SVECTOR turn;
    SVECTOR front;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR way;
    VECTOR direction;
    VECTOR axis;
    DeSpellTask *task;
    ModelDrawRequest *request;
    PieceWork *work;

    task = (DeSpellTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    front.vx = 0;
    front.vy = 0;
    front.vz = -task->distance;
    way.vx = camera_eye.vx - task->place.vx;
    way.vy = 0;
    way.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&way, &direction);
    BuildAxisAngleMatrix(AngleBetweenVectors(&despell_model_direction, &direction, &axis), &facing, &axis);
    MulMatrix0(&facing, &matrix, &matrix);
    ApplyMatrix(&facing, &front, (VECTOR *)matrix.t);
    matrix.t[0] += task->place.vx;
    matrix.t[1] += task->place.vy;
    matrix.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (task->frame < BREAK_FRAME) {
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = despell_model;
        request->flags = DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = 128;
        request->texturePage = 0x20;
        request->palette = 0;
        if (task->frame < 8) {
            request->fade -= (8 - task->frame) * 16;
        }
        despell_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, despell_packet_pointer);
    } else {
        work = (PieceWork *)FAST_RAM;
        work->model = despell_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = despell_packet_pointer;
        work->pieceSet = task->pieceSet;
        despell_packet_pointer = DrawDeSpellPieces(work, task->frame - BREAK_FRAME);
    }
    if (task->frame >= 53) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 44) {
            ShowTargetHit(task->number);
        }
        if (task->frame == 31) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 32) {
            FadeScreenFromWhite(4);
        }
        task->turn += task->turnStep;
        task->frame++;
    }
}

/*
 * @routine m_dethper 801B151C DrawDeSpellLight
 * WHAT IT DOES: Draws the light at the large sign.
 * HOW: It stands between the target and the camera, comes out of the dark in 8 frames and goes back into it from frame 43 on. Ends after 51 frames.
 * Entry: nothing; the running task holds place, distance and size. Exit: the packet pointer moves on.
 */
void DrawDeSpellLight(void)
{
    SVECTOR turn;               /* never used */
    SVECTOR front;
    MATRIX facing;
    VECTOR scale;               /* never used */
    VECTOR way;
    VECTOR direction;
    VECTOR axis;
    DeSpellTask *task;
    ModelDrawRequest *request;

    task = (DeSpellTask *)&effect_tasks[current_effect_task];
    front.vx = 0;
    front.vy = 0;
    front.vz = -task->distance;
    way.vx = camera_eye.vx - task->place.vx;
    way.vy = 0;
    way.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&way, &direction);
    BuildAxisAngleMatrix(AngleBetweenVectors(&despell_light_direction, &direction, &axis), &facing, &axis);
    ApplyMatrixSV(&facing, &front, &front);
    front.vx += task->place.vx;
    front.vy += task->place.vy;
    front.vz += task->place.vz;
    PlaceScaledBillboard(&front, task->size, 0);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = despell_light_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = (8 - task->frame) * 512;
    } else if (task->frame >= 43) {
        request->fade = (task->frame - 43) * 512;
    }
    if (request->fade > 0x1000) {
        request->fade = 0x1000;
    }
    SetFarColor(0, 0, 0);
    despell_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, despell_packet_pointer);
    if (task->frame >= 51) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dethper 801B173C DrawDeSpellSmallModel
 * WHAT IT DOES: Draws one small sign.
 * HOW: It stands over the target's middle, turned round it by a quarter for each sign, and faces the camera. It fades in and out over 8 frames. In
 *      its last 17 frames it goes round and away from the middle.
 * Entry: nothing; the running task holds everything. Exit: the packet pointer moves on.
 */
void DrawDeSpellSmallModel(void)
{
    SVECTOR turn;
    SVECTOR front;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR way;
    VECTOR direction;
    VECTOR axis;
    DeSpellTask *task;
    ModelDrawRequest *request;

    task = (DeSpellTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = task->turn;
    RotMatrix(&turn, &matrix);
    front.vx = 0;
    front.vy = -task->height;
    front.vz = -task->distance;
    ApplyMatrixSV(&matrix, &front, &front);
    way.vx = camera_eye.vx - task->place.vx;
    way.vy = 0;
    way.vz = camera_eye.vz - task->place.vz;
    VectorNormal(&way, &direction);
    BuildAxisAngleMatrix(AngleBetweenVectors(&despell_small_model_direction, &direction, &axis), &facing, &axis);
    MulMatrix0(&facing, &matrix, &matrix);
    ApplyMatrix(&facing, &front, (VECTOR *)matrix.t);
    matrix.t[0] += task->place.vx;
    matrix.t[1] += task->place.vy;
    matrix.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = despell_small_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade -= (8 - task->frame) * 16;
    } else if (task->frame >= task->lastFrame - 8) {
        request->fade -= (task->frame - (task->lastFrame - 8)) * 16;
    }
    despell_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, despell_packet_pointer);
    if (task->frame >= task->lastFrame) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame >= task->lastFrame - 17) {
            task->turn += task->turnStep;
            task->height += task->heightStep;
        }
        task->frame++;
    }
}

/*
 * @routine m_dethper 801B1A00 RunDeSpellSmallModels
 * WHAT IT DOES: Starts the four small signs one after the other.
 * HOW: A table holds the frame each starts in. All end in the same frame, so the later ones live shorter. Each stands a quarter further round.
 * Entry: nothing; the running task holds place, distance, height and size. Exit: nothing.
 */
void RunDeSpellSmallModels(void)
{
    DeSpellTask *task;
    DeSpellTask *sign;

    if (!battle_paused) {
        task = (DeSpellTask *)&effect_tasks[current_effect_task];
        if (task->frame == despell_small_start_frames[task->number] && task->number < SMALL_SIGNS) {
            sign = (DeSpellTask *)&effect_tasks[StartEffectTask(DrawDeSpellSmallModel)];
            sign->place = task->place;
            sign->turn = task->number << 10;
            sign->turnStep = 128;
            sign->distance = task->distance;
            sign->height = (task->height >> 1) + (task->height >> 2);
            sign->size = task->size;
            sign->heightStep = task->height >> 3;
            sign->lastFrame = 24 - despell_small_start_frames[task->number] + 26;
            sign->number = task->number;
            task->number++;
        }
        if (task->number >= SMALL_SIGNS) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_dethper 801B1B80 StartDeSpellOnTarget
 * WHAT IT DOES: Starts DeSpell on one target.
 * HOW: Starts the large sign, the light and the task of the small signs at the target's middle, 224 further out than its body but not over 1266. The
 *      pieces the sign will break into are made at once, in a set of their own for each target. The sound comes from the target's side.
 * Entry: the target. Exit: the number of the next set of pieces.
 */
void StartDeSpellOnTarget(s32 target)
{
    DeSpellTask *task;
    DeSpellTask *started;
    PieceWork *work;
    s32 distance;

    task = (DeSpellTask *)&effect_tasks[StartEffectTask(RunDeSpellMain)];
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    distance = battleModels[target].bodyRadius + 224;
    if (distance > 1266) {
        distance = 1266;
    }
    task->turn = 0;
    task->turnStep = 48;
    task->distance = distance;
    task->size = SIGN_SIZE(2000);
    task->number = target;
    task->pieceSet = despell_piece_set;
    despell_piece_set++;
    started = (DeSpellTask *)&effect_tasks[StartEffectTask(DrawDeSpellLight)];
    started->place = task->place;
    started->distance = task->distance;
    started->size = SIGN_SIZE(675);
    started = (DeSpellTask *)&effect_tasks[StartEffectTask(RunDeSpellSmallModels)];
    started->place = task->place;
    started->distance = task->distance;
    started->height = 500;
    started->size = SIGN_SIZE(1900);
    started->number = 0;
    work = (PieceWork *)FAST_RAM;
    work->model = despell_model;
    work->pieceSet = task->pieceSet;
    BreakDeSpellModel(work);
    PlayEffectSound(32, GetSoundPan(&task->place), 134);
}

/*
 * @routine m_dethper 801B1D58 StartDeSpellOnTargets
 * WHAT IT DOES: Starts the spell DeSpell.
 * HOW: Starts the task of the packet buffer, loads the textures and has the spell started on each target, six frames apart.
 * Entry: the targets as bits, the action. Exit: the packet buffer's task; the sets of pieces are counted from 0.
 */
void StartDeSpellOnTargets(s32 targets, s32 action)
{
    despell_packet_task = &effect_tasks[StartEffectTask(DeSpellPacketBufferTask)];
    EffectTexturesLoad(despell_textures, 0, 0, 0);
    ForEachTarget(targets, action, 6, StartDeSpellOnTarget);
    despell_piece_set = 0;
}
