/* The item Echo Screen: small sprites leave the target's middle on both sides. */
#include "../m_dokufuki/battle_effect_calls.h"

#define SPRITES_A_FRAME 7
#define FRAMES 15

extern SpriteAnimation echo_screen_sprite;
extern SpriteFrameRequest echo_screen_request;
extern void *echo_screen_packets;

/*
 * @routine m_echoes 801B0020 DrawEchoScreenSprite
 * WHAT IT DOES: Draws one sprite of the Echo Screen.
 * HOW: The place is moved on the screen's two axes after it has gone through the camera's matrix. The sprite ends with its last picture.
 * Entry: nothing; the running task holds the place, the way off it in stepX and stepY, the size in stepZ and how much nearer it is in valueB.
 * Exit: the packet pointer moves on.
 */
void DrawEchoScreenSprite(void)
{
    ShownEffectTask *sprite;
    MATRIX *view;

    sprite = RUNNING_TASK;
    view = PlaceScaledBillboard(&sprite->place, sprite->stepZ, sprite->valueB);
    view->t[0] += sprite->stepX;
    view->t[1] += sprite->stepY;
    SetTransMatrix(view);
    echo_screen_request.frame = sprite->frame;
    DRAW_SPRITE(&echo_screen_request, echo_screen_packets);
    if (!battle_paused) {
        sprite->frame++;
        if (sprite->frame >= echo_screen_sprite.frames) {
            sprite->state = -1;
        }
    }
}

/*
 * @routine m_echoes 801B0108 RunEchoScreen
 * WHAT IT DOES: Runs the Echo Screen on one target.
 * HOW: For 15 frames it starts 7 sprites a frame at random places round the target's middle; few of them are near the middle. Then it tells the
 *      battle of the effect on the target and ends.
 * Entry: nothing; the running task holds the target in its state, the place, and how far the sprites go. Exit: nothing.
 */
void RunEchoScreen(void)
{
    ShownEffectTask *task;
    ShownEffectTask *sprite;
    s32 way;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame < FRAMES) {
            for (i = 0; i < SPRITES_A_FRAME; i++) {
                sprite = START_TASK(DrawEchoScreenSprite);
                sprite->place = task->place;
                way = rand() & 0x7FF;
                way = way < 0x400 ? rsin(way) - 0x1000 : 0x1000 - rsin(way);
                sprite->stepX = task->stepX * way >> 12;
                way = rand() & 0x7FF;
                way = way < 0x400 ? rsin(way) - 0x1000 : 0x1000 - rsin(way);
                sprite->stepY = task->stepY * way >> 12;
                sprite->stepZ = rand() % 0x1000 + 0x2000;
                sprite->valueB = task->valueB;
            }
        } else {
            ShowTargetHit(task->state);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_echoes 801B02BC StartEchoScreenOnTarget
 * WHAT IT DOES: Starts the Echo Screen on one target.
 * HOW: The sprites may go one and a half times the body's radius off the middle, and are drawn that radius nearer to the camera.
 * Entry: target. Exit: one task more; the sound plays from the target's side.
 */
void StartEchoScreenOnTarget(s32 target)
{
    ShownEffectTask *task;

    task = START_TASK(RunEchoScreen);
    task->state = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->stepX = task->stepY = battleModels[target].bodyRadius * 0x1800 >> 12;
    task->valueB = -battleModels[target].bodyRadius << 12 >> 12;
    PlayEffectSound(32, GetSoundPan(&task->place), 308);
}
