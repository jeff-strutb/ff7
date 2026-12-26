/* The water spout of an enemy: a stream of water shoots from the attacker to the target, and a fountain rises where it stands. */
#include "../m_mizu/effect_calls.h"

/* The splashes' pictures, by the number in stepD. */
#define SPLASH_OF_STREAM 0
#define SPLASH_IN_RING 1

#define STREAM_LUMPS 8

extern u8 mizufuki_textures[];
extern SpriteFrameRequest mizufuki_splash_request;
extern LongAnimation *mizufuki_splash_animations[];
extern SpriteFrameRequest mizufuki_swirl_request;
extern SpriteAnimation *mizufuki_swirl_animations[];
extern TintedSpriteRequest mizufuki_drop_request;
extern VECTOR mizufuki_fountain_scale;
extern ModelDrawRequest mizufuki_fountain_request;
extern s16 mizufuki_fountain_light;
extern SpriteFrameRequest mizufuki_water_request;
extern void *mizufuki_packet_pointer;
extern s16 mizufuki_arrival_frame;
extern s16 mizufuki_target;

extern void MizufukiPacketBufferTask(void);
extern void DrawMizufukiBurst(void);
extern void DrawMizufukiPuff(void);

/*
 * @routine m_mizufuki 801B008C DrawMizufukiSplash
 * WHAT IT DOES: Draws one splash at the target.
 * HOW: One of two animated sprites, three times as large as life, one picture for each frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
 */
void DrawMizufukiSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, 0x3000, 0);
    mizufuki_splash_request.frame = splash->frame;
    mizufuki_splash_request.animation = (SpriteAnimation *)mizufuki_splash_animations[splash->stepD];
    DRAW_SPRITE(&mizufuki_splash_request, mizufuki_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == mizufuki_splash_animations[splash->stepD]->frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B0234 DrawMizufukiSpray
 * WHAT IT DOES: Draws one drop of water that flies from the target and moves it on.
 * HOW: One grey point of the screen. Its step gets a quarter shorter in each frame; it ends after 10 frames.
 * Entry: nothing; the running drawing task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawMizufukiSpray(void)
{
    MovingEffectTask *drop;
    TILE_1 *point;
    s32 depth;
    s32 cue;
    s32 flag;

    drop = &drawTasks[currentDrawTask];
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    point = battle_packet_pointer;
    SetTile1(point);
    depth = RotTransPers(&drop->place, (u32 *)&point->x0, &cue, &flag);
    if (depth > 0) {
        point->r0 = point->g0 = point->b0 = 0x80;
        AddPrim(&battle_frame->depths[depth >> 2], point);
        battle_packet_pointer = point + 1;
    }
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->step.vx -= drop->step.vx / 4;
        drop->step.vy -= drop->step.vy / 4;
        drop->step.vz -= drop->step.vz / 4;
        drop->frame++;
        if (drop->frame == 10) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B0498 DrawMizufukiSwirl
 * WHAT IT DOES: Draws one swirl of water round the fountain and moves it on.
 * HOW: The sprite goes round the task's place, 200 higher and 100 farther out in each frame. It ends after 16 frames.
 * Entry: nothing; the running task holds the middle, the angle in valueC, the distance in stepC and which sprite in stepD. Exit: the packet
 *        pointer moves on.
 */
void DrawMizufukiSwirl(void)
{
    SVECTOR place;
    MovingEffectTask *swirl;

    swirl = &effect_tasks[current_effect_task];
    place.vx = swirl->place.vx + (rsin(swirl->valueC) * swirl->stepC >> 12);
    place.vz = swirl->place.vz + (rcos(swirl->valueC) * swirl->stepC >> 12);
    place.vy = swirl->place.vy;
    PlaceScaledBillboard(&place, 0x1000, 0);
    mizufuki_swirl_request.animation = mizufuki_swirl_animations[swirl->stepD];
    DRAW_SPRITE(&mizufuki_swirl_request, mizufuki_packet_pointer);
    if (!battle_paused) {
        swirl->place.vy -= 200;
        swirl->valueC += 0x100;
        swirl->stepC += 100;
        swirl->frame++;
        if (swirl->frame == 16) {
            swirl->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B05E0 DrawMizufukiDrop
 * WHAT IT DOES: Draws one drop that the fountain throws out and moves it on.
 * HOW: A sprite of half its size. It falls faster by 10 in each frame and gets darker from frame 12 on; it ends after 20 frames.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawMizufukiDrop(void)
{
    MovingEffectTask *drop;
    s16 light;

    drop = &effect_tasks[current_effect_task];
    light = drop->frame < 12 ? 8 : 20 - drop->frame;
    PlaceScaledBillboard(&drop->place, 0x800, 0);
    mizufuki_drop_request.colour.r = mizufuki_drop_request.colour.g = mizufuki_drop_request.colour.b = light << 4;
    DRAW_SPRITE(&mizufuki_drop_request, mizufuki_packet_pointer);
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->step.vy += 10;
        drop->frame++;
        if (drop->frame == 20) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B0708 DrawMizufukiFountain
 * WHAT IT DOES: Draws the fountain and starts what flies out of it.
 * HOW: A model that turns by 0x40 in each frame. It gets lighter in the first 16 frames and darker from frame 30 on. In the first 37 frames it
 *      starts two puffs on opposite sides that go round with the frames, one swirl and two drops, each frame. It ends after 45 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on, and the fountain's light changes.
 */
void DrawMizufukiFountain(void)
{
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *fountain;
    MovingEffectTask *piece;
    s16 angle;
    s16 i;

    fountain = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = fountain->frame << 6;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &mizufuki_fountain_scale);
    matrix.t[0] = fountain->place.vx;
    matrix.t[1] = fountain->place.vy + 400;
    matrix.t[2] = fountain->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    mizufuki_fountain_request.fade = mizufuki_fountain_light << 3;
    DRAW_MODEL(&mizufuki_fountain_request, mizufuki_packet_pointer);
    if (!battle_paused) {
        if (fountain->frame < 37) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMizufukiPuff)];
                piece->place.vx = fountain->place.vx;
                piece->place.vy = fountain->place.vy;
                piece->place.vz = fountain->place.vz;
                piece->step.vx = rsin(fountain->frame * 0xC0 + i * 0x800) * 70 >> 12;
                piece->step.vz = rcos(fountain->frame * 0xC0 + i * 0x800) * 70 >> 12;
                piece->step.vy = -180;
            }
            piece = &effect_tasks[StartEffectTask(DrawMizufukiSwirl)];
            piece->place.vx = fountain->place.vx;
            piece->place.vy = fountain->place.vy;
            piece->place.vz = fountain->place.vz;
            piece->valueC = rand() % 0x1000;
            piece->stepC = 0;
            piece->stepD = rand() % 2;
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMizufukiDrop)];
                piece->place.vx = fountain->place.vx;
                piece->place.vy = fountain->place.vy;
                piece->place.vz = fountain->place.vz;
                angle = rand() % 0x1000;
                piece->step.vx = rsin(angle) * 120 >> 12;
                piece->step.vz = rcos(angle) * 120 >> 12;
                piece->step.vy = -100 - rand() % 100;
            }
        }
        if (fountain->frame < 16) {
            mizufuki_fountain_light++;
        }
        if (fountain->frame > 29) {
            mizufuki_fountain_light--;
        }
        fountain->frame++;
        if (fountain->frame == 45) {
            fountain->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B0AE8 DrawMizufukiWater
 * WHAT IT DOES: Draws one lump of the stream of water and moves it on.
 * HOW: A sprite that is larger the earlier it was started. In the frame it reaches the target it ends; the first one of its group then starts a
 *      splash near the target's middle and ten drops that fly off in random directions. It ends after 20 frames at the latest.
 * Entry: nothing; the running task holds place and step, its number in the group in target, and its size in stepD. Exit: the packet pointer moves on.
 */
void DrawMizufukiWater(void)
{
    SVECTOR turn;
    SVECTOR out;
    MATRIX matrix;
    MovingEffectTask *lump;
    MovingEffectTask *piece;
    s16 i;

    lump = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&lump->place, lump->stepD * 200 + 0x1000, 0);
    DRAW_SPRITE(&mizufuki_water_request, mizufuki_packet_pointer);
    if (!battle_paused) {
        lump->place.vx += lump->step.vx;
        lump->place.vy += lump->step.vy;
        lump->place.vz += lump->step.vz;
        lump->valueC += 0x80;
        if (lump->frame == mizufuki_arrival_frame) {
            if (lump->target == 0) {
                piece = &effect_tasks[StartEffectTask(DrawMizufukiSplash)];
                GetActorBonePosition(mizufuki_target, battleModels[mizufuki_target].centerPart, &piece->place);
                piece->place.vx += rand() % 800 - 400;
                piece->place.vy += rand() % 800 - 400;
                piece->place.vz += rand() % 800 - 400;
                piece->stepD = SPLASH_OF_STREAM;
                for (i = 0; i < 10; i++) {
                    piece = &drawTasks[StartDrawTask(DrawMizufukiSpray)];
                    GetActorBonePosition(mizufuki_target, battleModels[mizufuki_target].centerPart, &piece->place);
                    out.vx = 0;
                    out.vy = 0;
                    out.vz = rand() % 100 + 250;
                    turn.vx = rand();
                    turn.vy = rand();
                    turn.vz = 0;
                    RotMatrix(&turn, &matrix);
                    ApplyMatrixSV(&matrix, &out, &piece->step);
                }
            }
            lump->state = -1;
        }
        lump->frame++;
        if (lump->frame == 20) {
            lump->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B0E40 RunMizufuki
 * WHAT IT DOES: Runs the attack at one target.
 * HOW: Frame 0 starts a burst at the attacker, frames 0 to 4 eight lumps of the stream each. Frames 10 to 18 start one splash each, once round
 *      the target. Frame 15 starts the fountain with its sound, frame 55 tells the battle of the hit. The task ends after 70 frames
 *      and the stage gets light again. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the attacker's place, the stream's step and the target's number. Exit: nothing.
 */
void RunMizufuki(void)
{
    SVECTOR spare[2];           /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawMizufukiBurst)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame < 5) {
            for (i = 0; i < STREAM_LUMPS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMizufukiWater)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                piece->place.vx += task->step.vx * (7 - i) / 8;
                piece->place.vy += task->step.vy * (7 - i) / 8;
                piece->place.vz += task->step.vz * (7 - i) / 8;
                piece->step.vx = task->step.vx;
                piece->step.vy = task->step.vy;
                piece->step.vz = task->step.vz;
                piece->stepD = (5 - task->frame) * 8 - i;
                piece->valueC = rand() % 0x1000;
                piece->valueD = rand() % 2;
                piece->stepC = piece->stepD * 20 + rand() % 200;
                piece->target = i;
            }
        }
        if (task->frame == 55) {
            ShowTargetHit(task->target);
        }
        if (task->frame >= 10 && task->frame < 19) {
            angle = (task->frame - 10) * 0x200 - 0x400;
            piece = &effect_tasks[StartEffectTask(DrawMizufukiSplash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rcos(angle) * 600 >> 12;
            piece->place.vy += rsin(angle) * 600 >> 12;
            piece->stepD = SPLASH_IN_RING;
        }
        if (task->frame == 15) {
            piece = &effect_tasks[StartEffectTask(DrawMizufukiFountain)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vy = 0;
            PlayBattleSoundAtActor(446, task->target, 0);
        }
        task->frame++;
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_mizufuki 801B124C StartMizufukiOnTarget
 * WHAT IT DOES: Starts the attack at one target.
 * HOW: The task gets the attacker's place and a step of 1000 towards the target. From the way in z it works out in which frame the stream
 *      reaches the target.
 * Entry: the target's number, the attacker's number. Exit: that frame and the target in the program's globals.
 */
void StartMizufukiOnTarget(s32 target, s32 attacker)
{
    VECTOR unit;
    VECTOR way;
    SVECTOR goal;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMizufuki)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &goal);
    way.vx = goal.vx - task->place.vx;
    way.vy = goal.vy - task->place.vy;
    way.vz = goal.vz - task->place.vz;
    VectorNormal(&way, &unit);
    task->step.vx = unit.vx * 1000 >> 12;
    task->step.vy = unit.vy * 1000 >> 12;
    task->step.vz = unit.vz * 1000 >> 12;
    mizufuki_arrival_frame = !task->step.vz ? 1 : way.vz / task->step.vz;
    task->target = mizufuki_target = target;
}

/*
 * @routine m_mizufuki 801B140C StartMizufukiTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and makes the stage
 *      darker over ten frames.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartMizufukiTargets(s32 targets, s32 attacker)
{
    StartEffectTask(MizufukiPacketBufferTask);
    EffectTexturesLoad(mizufuki_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartMizufukiOnTarget);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
}
