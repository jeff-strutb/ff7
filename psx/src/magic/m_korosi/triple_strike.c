/* The attack "korosi": three flashes at three corners of the target, then a glow in its middle. */
#include "../m_hado/attack_effects.h"

#define STRIKES 3
#define WIDEST 1266
#define ATTACK_FRAMES 40
#define GLOW_FRAMES 25

/* The course of the attack. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the target's middle */
    s16 radius;                 /* 0C: round the middle of the target */
    s16 width;                  /* 0E: twice the radius; not used here */
    s16 bottom;                 /* 10: half the height of the middle; not used here */
    s16 height;                 /* 12: twice that; not used here */
    s16 strikes;                /* 14: how many flashes were started */
    u8 unk16[0xA];              /* 16 */
} KorosiTask;

extern u8 korosi_textures[];
extern VECTOR korosi_front;
extern VECTOR korosi_flash_ways[STRIKES];
extern TintedSpriteRequest korosi_glow_request;
extern void *korosi_packet_pointer;
extern MovingEffectTask *korosi_packet_task;
extern s32 korosi_target;
extern MATRIX korosi_camera_turn;
extern s32 korosi_turn_wanted;

extern void SetDrawMode(DR_MODE *mode, s32 onScreen, s32 dither, s32 texturePage, RECT *window);

extern void KorosiPacketBufferTask(void);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern void DrawKorosiStrike(void);

/*
 * @routine m_korosi 801B048C DrawKorosiGlow
 * WHAT IT DOES: Draws the glow in the middle of the target.
 * HOW: A sprite that faces the camera and stands a quarter of its size nearer to it. Its light comes in 6 frames, stays, and goes from frame 17
 *      on. A command in front of it sets how it is mixed with the picture. When the glow lies behind the camera that command is left
 *      out, and the sprite is then written to an address that was never set.
 * Entry: nothing; the running task has the place and, in step.vx, the size. Exit: the effect's packet pointer moves on.
 */
void DrawKorosiGlow(void)
{
    MovingEffectTask *glow;
    MATRIX *matrix;
    DR_MODE *mode;
    s32 light;

    glow = &effect_tasks[current_effect_task];
    if (glow->frame < 6) {
        light = glow->frame * 16;
    } else if (glow->frame >= 17) {
        light = 96 - (glow->frame - 17) * 12;
    } else {
        light = 96;
    }
    korosi_glow_request.colour.r = korosi_glow_request.colour.g = korosi_glow_request.colour.b = light;
    matrix = PlaceScaledBillboard(&glow->place, glow->step.vx, -(glow->step.vx >> 2));
    if (matrix->t[2] > 0) {
        mode = korosi_packet_pointer;
        SetDrawMode(mode, 0, 1, 0x20, 0);
        addPrim(&battle_frame->depths[matrix->t[2] >> 4], mode);
        mode++;
    }
    korosi_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&korosi_glow_request, battle_frame->depths, 12, mode);
    if (glow->frame >= GLOW_FRAMES) {
        glow->state = -1;
    }
    if (!battle_paused) {
        glow->frame++;
    }
}

/*
 * @routine m_korosi 801B070C RunKorosi
 * WHAT IT DOES: Runs the attack.
 * HOW: The frames 2, 6 and 9 start a flash each, in one of three fixed directions from the target's middle and at any distance between half and
 *      all of its radius. The directions lie in a plane that the first of them turns to the camera. Frame 12 starts the glow, frame 35 shows
 *      the hit, and the attack ends at frame 40. The frames 2, 12 and 35 have a sound. It stands still while the battle is paused.
 * Entry: nothing; the running task has the target's place and measures. Exit: nothing.
 */
void RunKorosi(void)
{
    VECTOR way;
    VECTOR unit;
    VECTOR axis;
    SVECTOR offset;
    KorosiTask *task;
    MovingEffectTask *started;
    s32 amount;
    s32 scale;

    if (!battle_paused) {
        task = (KorosiTask *)&effect_tasks[current_effect_task];
        if (task->frame == 2 || task->frame == 6 || task->frame == 9) {
            if (korosi_turn_wanted) {
                way.vx = camera_eye.vx - task->place.vx;
                way.vy = 0;
                way.vz = camera_eye.vz - task->place.vz;
                VectorNormal(&way, &unit);
                BuildAxisAngleMatrix(AngleBetweenVectors(&korosi_front, &unit, &axis), &korosi_camera_turn, &axis);
                korosi_turn_wanted = 0;
            }
            started = &effect_tasks[StartEffectTask(DrawKorosiStrike)];
            started->place = task->place;
            amount = rand() % (task->radius >> 1) + (task->radius >> 1);
            offset.vx = amount * korosi_flash_ways[task->strikes].vx >> 12;
            offset.vy = amount * korosi_flash_ways[task->strikes].vy >> 12;
            offset.vz = 0;
            ApplyMatrixSV(&korosi_camera_turn, &offset, &offset);
            started->place.vx += offset.vx;
            started->place.vy += offset.vy;
            started->place.vz += offset.vz;
            amount = rand() % 0x800 + 0xA00;
            scale = (task->radius << 12) / 350;
            started->step.vx = scale * amount >> 12;
            task->strikes++;
        }
        if (task->frame == 2) {
            PlayEffectSound(32, GetSoundPan(&task->place), 421);
        }
        if (task->frame == 12) {
            started = &effect_tasks[StartEffectTask(DrawKorosiGlow)];
            started->place = task->place;
            started->step.vx = (task->radius << 12) / 800;
            PlayEffectSound(32, GetSoundPan(&task->place), 420);
        }
        if (task->frame == 35) {
            ShowTargetHit(korosi_target);
            PlayEffectSound(32, GetSoundPan(&task->place), 424);
        }
        if (task->frame >= ATTACK_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_korosi 801B0AB0 PlaceKorosi
 * WHAT IT DOES: Sets the attack up and ends its own task.
 * HOW: Starts the task that runs the attack and works out its measures from the size of the target's body, which is limited to 1266. Brings the
 *      three directions of the flashes to the length 1.
 * Entry: nothing; the target's number is in a global. Exit: nothing.
 */
void PlaceKorosi(void)
{
    KorosiTask *task;
    s32 radius;
    s32 i;

    task = (KorosiTask *)&effect_tasks[current_effect_task];
    task->state = -1;
    task = (KorosiTask *)&effect_tasks[StartEffectTask(RunKorosi)];
    GetActorBonePosition(korosi_target, battleModels[korosi_target].centerPart, &task->place);
    radius = battleModels[korosi_target].bodyRadius + 224;
    if (radius > WIDEST) {
        radius = WIDEST;
    }
    task->radius = radius;
    task->width = radius * 2;
    task->bottom = -(task->place.vy >> 1);
    task->height = task->bottom * 2;
    task->strikes = 0;
    for (i = 0; i < STRIKES; i++) {
        VectorNormal(&korosi_flash_ways[i], &korosi_flash_ways[i]);
    }
}

/*
 * @routine m_korosi 801B0BFC StartKorosiTasks
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, takes the first of the targets and starts the task that
 *      sets the attack up.
 * Entry: the targets as bits. Exit: the target's number is in a global, and another says that the flashes are not turned to the camera yet.
 */
void StartKorosiTasks(s32 targets)
{
    s32 count;
    s32 i;

    korosi_packet_task = &effect_tasks[StartEffectTask(KorosiPacketBufferTask)];
    EffectTexturesLoad(korosi_textures, 0, 0, 0);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets >> i & 1) {
            count++;
            if (count == 1) {
                korosi_target = i;
            }
        }
    }
    StartEffectTask(PlaceKorosi);
    korosi_turn_wanted = 1;
}
