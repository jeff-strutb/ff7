/* What the knights share at a hit: the flash, the sparks, the models that swell up, and the word to the battle that a blow fell. */
#include "knights.h"

#define SPARKS_FOR_EACH 3

/* A model that swells up and fades where a knight hits. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    HitModel *settings;         /* 0C */
    u8 unk10[16];
} HitModelTask;

extern u8 effectTargetList[];
extern SpriteAnimation hit_spark_animation;
extern s32 blow_target_place;
extern SpriteFrameRequest hit_spark_request;
extern ModelDrawRequest hit_model_request;
extern EffectWork *hit_model_work;

/*
 * @routine m_knights 801B5E4C ShowKnightDamage
 * WHAT IT DOES: Tells the battle that the next blow has fallen.
 * HOW: Reads the list of the blows' targets, which ends with 255, and sends a message for the next one. It goes on as long as the numbers
 *      grow, so all targets of one blow are told in the same frame.
 * Entry: nothing. Exit: the place in the list moves on.
 */
void ShowKnightDamage(void)
{
    s32 target;
    EffectMessage *message;

    if (!battle_paused) {
        do {
            target = effectTargetList[blow_target_place];
            if (target == 255) {
                return;
            }
            message = NewEffectMessage(10);
            message->value = target;
            message->number = blow_target_place;
            blow_target_place++;
        } while (effectTargetList[blow_target_place] > *(effectTargetList + (blow_target_place - 1)));
    }
}

/*
 * @routine m_knights 801B5F0C RunKnightSpark
 * WHAT IT DOES: Runs a spark of a hit.
 * HOW: Plays its pictures once while it flies on. Its step shrinks to 15 sixteenths in each frame.
 * Entry: nothing; the running task holds the spark. Exit: the packet pointer moves on.
 */
void RunKnightSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    SetKnightsSpriteMatrix(&task->place, 0x6000, 0);
    hit_spark_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&hit_spark_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= hit_spark_animation.frames) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 15 >> 4;
            task->step.vy = task->step.vy * 15 >> 4;
            task->step.vz = task->step.vz * 15 >> 4;
        }
    }
}

/*
 * @routine m_knights 801B603C StartSparksFromPoint
 * WHAT IT DOES: Sends three sparks out of every target of the summon.
 * HOW: A spark starts at the target's middle and flies away from the given place, turned by a random angle on each axis.
 * Entry: the place the hit comes from. Exit: nothing.
 */
void StartSparksFromPoint(SVECTOR *from)
{
    SVECTOR way;
    SVECTOR turn;
    VECTOR wide;
    MATRIX matrix;
    s32 i;
    s32 j;
    MovingEffectTask *spark;

    if (!battle_paused) {
        for (i = 0; i < TARGET_COUNT; i++) {
            if (knights_targets >> i & 1) {
                for (j = 0; j < SPARKS_FOR_EACH; j++) {
                    spark = &effect_tasks[StartEffectTask(RunKnightSpark)];
                    GetKnightsTargetPartPlace(i, battleModels[i].centerPart, &way);
                    spark->place = way;
                    wide.vx = way.vx - from->vx;
                    wide.vy = way.vy - from->vy;
                    wide.vz = way.vz - from->vz;
                    VectorNormalS(&wide, &way);
                    way.vx >>= 4;
                    way.vy >>= 4;
                    way.vz >>= 4;
                    turn.vx = rand() % 0x200 - 0x100;
                    turn.vy = rand() % 0x200 - 0x100;
                    turn.vz = rand() % 0x200 - 0x100;
                    RotMatrixYXZ(&turn, &matrix);
                    ApplyMatrixSV(&matrix, &way, &spark->step);
                }
            }
        }
    }
}

/*
 * @routine m_knights 801B6248 FlashKnightHit
 * WHAT IT DOES: Makes the screen flash at a hit.
 * HOW: Takes it to white within one frame and brings it back within seven.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void FlashKnightHit(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            FadeScreenToWhite(1);
        } else if (task->frame == 1) {
            FadeScreenFromWhite(7);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801B62D4 StartKnightSparks
 * WHAT IT DOES: Sends sparks out of the targets, away from a knight's weapon.
 * HOW: Takes the end of the bone that holds the weapon.
 * Entry: the knight. Exit: nothing.
 */
void StartKnightSparks(Knight *knight)
{
    SVECTOR place;

    GetKnightPartPlace(&knight->bones[knight->weaponBone].matrix, &place);
    StartSparksFromPoint(&place);
}

/*
 * @routine m_knights 801B631C DrawKnightsFadedModel
 * WHAT IT DOES: Draws a model that fades to a colour while the colour fades to black. Nothing in the summon calls it.
 * HOW: Mixes the colour with black, moves the model's own fade on by the same share, and draws it with the mixed colour as the far one.
 * Entry: what to draw, the order table, the shift, the place for the packets, the colour, how far the fade is. Exit: nothing of use; what the
 *        drawing routine gives back is lost.
 */
void DrawKnightsFadedModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, CVECTOR *colour, s32 fade)
{
    CVECTOR mixed;

    SetFarColor(0, 0, 0);
    DpqColor(colour, fade, &mixed);
    request->fade += (0x1000 - request->fade) * fade >> 12;
    SetFarColor(mixed.r, mixed.g, mixed.b);
    DrawEffectModel(request, order, shift, packet);
}

/*
 * @routine m_knights 801B63E4 RunKnightHitModel
 * WHAT IT DOES: Runs a model that swells up where a knight hits.
 * HOW: Its turn, its size and its fade each follow a curve of their own over the model's frames. It is tilted as well.
 * Entry: nothing; the running task holds the place and the settings. Exit: the packet pointer moves on.
 */
void RunKnightHitModel(void)
{
    HitModelTask *task;
    HitModel *settings;
    s32 part;
    s32 amount;

    task = (HitModelTask *)&effect_tasks[current_effect_task];
    settings = task->settings;
    part = (task->frame << 12) / settings->frames;
    amount = EaseKnightsShare(part, settings->turnCurve);
    hit_model_work->turn.vx = hit_model_work->turn.vz = 0;
    hit_model_work->turn.vy = settings->turn * amount >> 12;
    RotMatrixYXZ(&hit_model_work->turn, &hit_model_work->matrix);
    RotMatrixYXZ(&settings->tilt, &hit_model_work->second);
    MulMatrix2(&hit_model_work->second, &hit_model_work->matrix);
    hit_model_work->matrix.t[0] = task->place.vx;
    hit_model_work->matrix.t[1] = task->place.vy;
    hit_model_work->matrix.t[2] = task->place.vz;
    hit_model_work->scale.vx = hit_model_work->scale.vy = hit_model_work->scale.vz =
        settings->firstSize + ((settings->lastSize - settings->firstSize) * EaseKnightsShare(part, settings->sizeCurve) >> 12);
    ScaleMatrix(&hit_model_work->matrix, &hit_model_work->scale);
    hit_model_request.fade = EaseKnightsShare(part, settings->fadeCurve);
    CompMatrix(&knights_view, &hit_model_work->matrix, &hit_model_work->matrix);
    SetRotMatrix(&hit_model_work->matrix);
    SetTransMatrix(&hit_model_work->matrix);
    hit_model_request.model = settings->model;
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&hit_model_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= settings->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B6624 StartKnightHitModel
 * WHAT IT DOES: Starts a model that swells up at a hit.
 * HOW: Takes a free task and gives it the place and the settings.
 * Entry: the settings, the place. Exit: nothing.
 */
void StartKnightHitModel(HitModel *settings, SVECTOR *place)
{
    HitModelTask *task;

    task = (HitModelTask *)&effect_tasks[StartEffectTask(RunKnightHitModel)];
    task->place.vx = place->vx;
    task->place.vy = place->vy;
    task->place.vz = place->vz;
    task->settings = settings;
}
