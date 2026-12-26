/* The harrier shots, an attack of an enemy: a gun fires a long burst at the target. */
#include "../m_hado/attack_effects.h"

/* What a hit looks like. */
#define FLYING_EXPLOSION 0
#define SPARK 1
#define SMALL_SPARK 2

extern s32 harrier_bullet_model_1[];
extern s32 harrier_bullet_model_2[];
extern u8 harrier_textures[];
extern LongAnimation harrier_flame_animation;
extern SpriteFrameRequest harrier_flame_request;
extern SVECTOR harrier_flame_turn;
extern VECTOR harrier_flame_scale;
extern SpriteFrameRequest harrier_hit_request;
extern LongAnimation *harrier_hit_animations[];
extern s16 harrier_hit_sizes[];
extern VECTOR harrier_bullet_scale;
extern ModelDrawRequest harrier_bullet_request;
extern SVECTOR harrier_bullet_turn;
extern s16 harrier_explosion_angle;
extern void *harrier_packet_pointer;
extern MATRIX harrier_aim_matrix;

extern void HarrierShotPacketBufferTask(void);

/*
 * @routine m_harrier 801B008C DrawHarrierShotFlame
 * WHAT IT DOES: Draws the flame at the muzzle of the gun.
 * HOW: The sprite is laid along the line of fire and plays over and over. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawHarrierShotFlame(void)
{
    MATRIX flame;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&harrier_flame_turn, &flame);
    MulMatrix0(&harrier_aim_matrix, &flame, &flame);
    ScaleMatrix(&flame, &harrier_flame_scale);
    flame.t[0] = task->place.vx;
    flame.t[1] = task->place.vy;
    flame.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &flame, &flame);
    SetRotMatrix(&flame);
    SetTransMatrix(&flame);
    harrier_flame_request.frame = task->frame % harrier_flame_animation.frames;
    harrier_packet_pointer = DrawEffectSpriteFrame(&harrier_flame_request, battle_frame->depths, 12, harrier_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_harrier 801B01D8 DrawHarrierShotHit
 * WHAT IT DOES: Draws a hit or an explosion of the harrier shots at the target.
 * HOW: Picture 0 is an explosion that flies, 1 a spark, 2 a smaller one. Ends after the last frame of the sprite.
 * Entry: nothing; in the running task stepD is the picture. Exit: the packet pointer moves on.
 */
void DrawHarrierShotHit(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, harrier_hit_sizes[task->stepD], 0);
    harrier_hit_request.animation = (SpriteAnimation *)harrier_hit_animations[task->stepD];
    harrier_hit_request.frame = task->frame;
    harrier_packet_pointer = DrawEffectSpriteFrame(&harrier_hit_request, battle_frame->depths, 12, harrier_packet_pointer);
    if (!battle_paused) {
        if (task->stepD == FLYING_EXPLOSION) {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
        }
        task->frame++;
        if (task->frame >= harrier_hit_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_harrier 801B0324 DrawHarrierShotBullet
 * WHAT IT DOES: Moves and draws one bullet on its way to the target.
 * HOW: Two models, laid along the line of fire. Ends after 8 frames.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawHarrierShotBullet(void)
{
    MATRIX bullet;
    MATRIX unused;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&harrier_bullet_turn, &bullet);
    MulMatrix0(&harrier_aim_matrix, &bullet, &bullet);
    ScaleMatrix(&bullet, &harrier_bullet_scale);
    bullet.t[0] = task->place.vx;
    bullet.t[1] = task->place.vy;
    bullet.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &bullet, &bullet);
    SetRotMatrix(&bullet);
    SetTransMatrix(&bullet);
    SetFarColor(0, 0, 0);
    harrier_bullet_request.model = harrier_bullet_model_1;
    harrier_packet_pointer = DrawEffectModel(&harrier_bullet_request, battle_frame->depths, 12, harrier_packet_pointer);
    harrier_bullet_request.model = harrier_bullet_model_2;
    harrier_packet_pointer = DrawEffectModel(&harrier_bullet_request, battle_frame->depths, 12, harrier_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_harrier 801B04B4 RunHarrierShot
 * WHAT IT DOES: Runs the harrier shots on one target frame by frame.
 * HOW: Frame 0 moves the muzzle 200 along the line of fire and starts its flame. In each of the first 15 frames three bullets start on a small
 *      circle that turns, 8 frames away from the target. Hits show in frames 5 to 14, two a frame; the body part of the first one is read from the
 *      one target of the action, not from this one. Frame 15 tells the battle of the hit. Explosions fly apart in frames 16 to 18. The task ends
 *      at 40.
 * Entry: nothing; the running task has the place of the gun, and the target's middle as step. Exit: nothing.
 */
void RunHarrierShot(void)
{
    SVECTOR unusedTurn;
    SVECTOR offset;
    SVECTOR step;
    SVECTOR muzzle;
    MATRIX unusedMatrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            muzzle.vx = 0;
            muzzle.vy = 0;
            muzzle.vz = 200;
            harrier_aim_matrix.t[0] = task->place.vx;
            harrier_aim_matrix.t[1] = task->place.vy;
            harrier_aim_matrix.t[2] = task->place.vz;
            SetRotMatrix(&harrier_aim_matrix);
            SetTransMatrix(&harrier_aim_matrix);
            RotTransSV(&muzzle, &task->place, &flag);
            piece = &effect_tasks[StartEffectTask(DrawHarrierShotFlame)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame < 15) {
            harrier_aim_matrix.t[0] = task->place.vx;
            harrier_aim_matrix.t[1] = task->place.vy;
            harrier_aim_matrix.t[2] = task->place.vz;
            SetRotMatrix(&harrier_aim_matrix);
            SetTransMatrix(&harrier_aim_matrix);
            step.vx = (task->step.vx - task->place.vx) / 8;
            step.vy = (task->step.vy - task->place.vy) / 8;
            step.vz = (task->step.vz - task->place.vz) / 8;
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawHarrierShotBullet)];
                offset.vx = rcos(task->frame * 512 + i * 0x555) >> 5;
                offset.vy = rsin(task->frame * 512 + i * 0x555) >> 5;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &piece->place, &flag);
                piece->step.vx = step.vx;
                piece->step.vy = step.vy;
                piece->step.vz = step.vz;
            }
        }
        if (task->frame >= 5 && task->frame < 15) {
            piece = &effect_tasks[StartEffectTask(DrawHarrierShotHit)];
            GetActorBonePosition(task->target, battleModels[singleTargetActor].centerPart, &piece->place);
            piece->place.vx += rand() % 800 - 400;
            piece->place.vy += rand() % 800 - 400;
            piece->place.vz += rand() % 800 - 400;
            piece->stepD = SPARK;
            piece = &effect_tasks[StartEffectTask(DrawHarrierShotHit)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rand() % 800 - 400;
            piece->place.vy += rand() % 800 - 400;
            piece->place.vz += rand() % 800 - 400;
            piece->stepD = SMALL_SPARK;
        }
        if (task->frame > 15 && task->frame < 19) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawHarrierShotHit)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
                piece->place.vx += rand() % 800 - 400;
                piece->place.vy += rand() % 800 - 400;
                piece->place.vz += rand() % 800 - 400;
                harrier_explosion_angle = rand() % 0x1000;
                piece->step.vx = rcos(harrier_explosion_angle) * 50 >> 12;
                piece->step.vz = rsin(harrier_explosion_angle) * 50 >> 12;
                piece->step.vy = -rand() % 100;
                piece->stepD = FLYING_EXPLOSION;
            }
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_harrier 801B0C20 StartHarrierShotOnTarget
 * WHAT IT DOES: Starts the task of the harrier shots for one target and aims the gun.
 * HOW: The task keeps the place of the gun and, where other tasks hold their step, the middle of the target. The turn from one to the other goes to
 *      a matrix all targets share.
 * Entry: the target, the attacker. Exit: the matrix.
 */
void StartHarrierShotOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunHarrierShot)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart6, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    way.vx = (task->step.vx - task->place.vx) / 8;
    way.vy = (task->step.vy - task->place.vy) / 8;
    way.vz = (task->step.vz - task->place.vz) / 8;
    BuildDirectionMatrix(&way, &harrier_aim_matrix);
}

/*
 * @routine m_harrier 801B0D58 StartHarrierShot
 * WHAT IT DOES: Loads the textures of the harrier shots, starts them for every target and plays the sound.
 * HOW: The first task changes the packet buffer each frame. The targets follow each other with a pause of 4.
 * Entry: the mask of the targets, the attacker. Exit: nothing.
 */
void StartHarrierShot(s32 targets, s32 attacker)
{
    StartEffectTask(HarrierShotPacketBufferTask);
    EffectTexturesLoad(harrier_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartHarrierShotOnTarget);
    PlayBattleSoundAtActor(101, attacker, 64);
}
