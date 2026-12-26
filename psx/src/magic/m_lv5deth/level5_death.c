/* The enemy skill Level 5 Death: a picture and a light come up on every target under a black stage. */
#include "../m_raise/spell_calls.h"

/* The stage goes to black in 8 steps. */
#define STAGE_STEP 320
#define STAGE_DARK 0xA00

/* The colour the stage goes to and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0 the stage as it is, 0x1000 only the colour */
} StageColour;

#define STAGE ((StageColour *)&stage_colour_red)

extern u8 level5_death_textures[];
extern s32 level5_death_light_model[];
extern TintedSpriteRequest level5_death_picture_request;
extern void *level5_death_packet_pointer;
extern s32 *level5_death_packet_task;
extern s32 level5_death_targets_left;

extern void Level5DeathPacketBufferTask(void);

/*
 * @routine m_lv5deth 801B0074 DrawLevel5DeathLight
 * WHAT IT DOES: Draws the light behind the picture.
 * HOW: It comes up from black to half its light over 8 frames, and goes back to black from frame 37 on. It ends after frame 45. While the battle is
 *      paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawLevel5DeathLight(void)
{
    MATRIX spareMatrix;         /* never used; the original keeps room for it */
    VECTOR spareScale;          /* never used; the original keeps room for it */
    SVECTOR spareTurn;          /* never used; the original keeps room for it */
    MovingEffectTask *light;
    ModelDrawRequest *request;

    light = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&light->place, light->step.vx, -(light->step.vx >> 3));
    request = (ModelDrawRequest *)0x1F800000;
    request->model = level5_death_light_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0x800;
    request->texturePage = 0;
    request->palette = 0;
    if (light->frame < 8) {
        request->fade = 0x1000 - light->frame * 256;
    } else if (light->frame >= 37) {
        request->fade += (light->frame - 37) * 256;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, level5_death_packet_pointer);
    if (light->frame >= 45) {
        light->state = -1;
    }
    if (!battle_paused) {
        light->frame++;
    }
}

/*
 * @routine m_lv5deth 801B01BC DrawLevel5DeathPicture
 * WHAT IT DOES: Draws the picture on one target and hits the target.
 * HOW: Eight pictures follow each other again and again. They come up over 8 frames and go to black from frame 37 on. Frame 35 hits the target. After
 *      frame 45 the task ends and counts itself off. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place, the size in step.vx and the target in step.vy. Exit: the packet pointer moves on.
 */
void DrawLevel5DeathPicture(void)
{
    MovingEffectTask *picture;
    u8 level;

    picture = &effect_tasks[current_effect_task];
    level5_death_picture_request.frame = picture->frame & 7;
    if (picture->frame < 8) {
        level = picture->frame * 16;
    } else if (picture->frame >= 37) {
        level = 128 - (picture->frame - 37) * 16;
    } else {
        level = 128;
    }
    level5_death_picture_request.colour.r = level5_death_picture_request.colour.g = level5_death_picture_request.colour.b = level;
    PlaceScaledBillboard(&picture->place, picture->step.vx, -(picture->step.vx >> 2));
    DRAW_SPRITE(&level5_death_picture_request, level5_death_packet_pointer);
    if (picture->frame >= 45) {
        level5_death_targets_left--;
        picture->state = -1;
    }
    if (!battle_paused) {
        if (picture->frame == 35) {
            ShowTargetHit(picture->step.vy);
        }
        picture->frame++;
    }
}

/*
 * @routine m_lv5deth 801B0310 FadeStageForLevel5Death
 * WHAT IT DOES: Makes the stage dark and bright again.
 * HOW: It gets dark over 8 frames and stays so until no picture is left. Then it comes back at the same speed. After frame 53 it is as before in any
 *      case, and the task ends.
 * Entry: nothing; the running task keeps in step.vy the frame in which the stage began to come back. Exit: the stage's colour and how much of it is
 *        mixed in.
 */
void FadeStageForLevel5Death(void)
{
    MovingEffectTask *task;
    s16 level;

    task = &effect_tasks[current_effect_task];
    if (task->frame < 8) {
        STAGE->r = STAGE->g = STAGE->b = 0;
        level = task->frame * STAGE_STEP;
    } else if (level5_death_targets_left <= 0) {
        if (!task->step.vy) {
            task->step.vy = task->frame;
        }
        level = STAGE_DARK - (task->frame - task->step.vy) * STAGE_STEP;
    } else {
        level = STAGE_DARK;
    }
    if (task->frame >= 53) {
        level = 0;
        task->state = -1;
    }
    STAGE->level = level;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_lv5deth 801B0414 StartLevel5DeathOnTarget
 * WHAT IT DOES: Starts the effect on one target.
 * HOW: The picture and the light stand at the target's middle and get the sizes that make both 900 wide. The sound plays.
 * Entry: the target. Exit: nothing.
 */
void StartLevel5DeathOnTarget(s32 target)
{
    MovingEffectTask *picture;
    MovingEffectTask *light;

    picture = &effect_tasks[StartEffectTask(DrawLevel5DeathPicture)];
    GetActorBonePosition(target, battleModels[target].centerPart, &picture->place);
    picture->step.vx = (900 << 12) / 500;
    picture->step.vy = target;
    light = &effect_tasks[StartEffectTask(DrawLevel5DeathLight)];
    light->place = picture->place;
    light->step.vx = (900 << 12) / 725;
    PlayEffectSound(32, GetSoundPan(&picture->place), 170);
}

/*
 * @routine m_lv5deth 801B0508 BeginLevel5Death
 * WHAT IT DOES: Begins the enemy skill Level 5 Death.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the stage's fading and, two frames apart, the effect on every
 *      target. The targets are counted.
 * Entry: the targets as bits, the attacker. Exit: how many targets there are, in a global.
 */
void BeginLevel5Death(s32 targets, s32 attacker)
{
    MovingEffectTask *task;
    s32 count;
    s32 i;

    level5_death_packet_task = (s32 *)&effect_tasks[StartEffectTask(Level5DeathPacketBufferTask)];
    EffectTexturesLoad(level5_death_textures, 0, 0, 0);
    task = &effect_tasks[StartEffectTask(FadeStageForLevel5Death)];
    task->step.vy = 0;
    ForEachTarget(targets, attacker, 2, StartLevel5DeathOnTarget);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
        }
    }
    level5_death_targets_left = count;
}
