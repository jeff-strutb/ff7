/* The coins of a diamond card: a shower of coins springs up from the target, with sparks and lights round it, and falls to the ground. */
#include "../m_hado/attack_effects.h"

#define GLITTERS 200                    /* the places of the sparks and lights are used in turn */
#define GLITTER_SIZE 0x1400             /* before a chance part is taken of it */

#define REQUEST ((ModelDrawRequest *)0x1F800000)

/* A spark or a light: its place, and its size in the fourth value. */
extern SVECTOR diamond_coin_glitters[];
extern s32 diamond_coin_model[];
extern SpriteFrameRequest diamond_coin_light_request;
extern SpriteFrameRequest diamond_coin_spark_request;
extern void *diamond_coin_packet_pointer;
extern s32 diamond_coin_target;
extern s32 diamond_coin_next_glitter;

/*
 * @routine m_dia1 801B0F9C DrawDiamondCoinLights
 * WHAT IT DOES: Draws four lights round the target.
 * HOW: Each is an animated sprite with its own place and size, nearer to the camera by an eighth of its size. Ends after three frames.
 * Entry: nothing; the running task holds the first of the four places. Exit: the packet pointer moves on.
 */
void DrawDiamondCoinLights(void)
{
    ShownEffectTask *task;
    s32 next;
    s32 i;

    task = RUNNING_TASK;
    diamond_coin_light_request.frame = task->frame;
    next = task->valueE;
    for (i = 0; i < 4; i++) {
        PlaceScaledBillboard(&diamond_coin_glitters[next], diamond_coin_glitters[next].pad, -(diamond_coin_glitters[next].pad >> 3));
        diamond_coin_packet_pointer = DrawEffectSpriteFrame(&diamond_coin_light_request, battle_frame->depths, 12, diamond_coin_packet_pointer);
        next++;
        if (next >= GLITTERS) {
            next = 0;
        }
    }
    if (task->frame >= 2) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dia1 801B10B8 DrawDiamondCoinSparks
 * WHAT IT DOES: Draws two sparks where the coins come out.
 * HOW: As the lights, with another sprite, for eight frames.
 * Entry: nothing; the running task holds the first of the two places. Exit: the packet pointer moves on.
 */
void DrawDiamondCoinSparks(void)
{
    ShownEffectTask *task;
    s32 next;
    s32 i;

    task = RUNNING_TASK;
    diamond_coin_spark_request.frame = task->frame;
    next = task->valueE;
    for (i = 0; i < 2; i++) {
        PlaceScaledBillboard(&diamond_coin_glitters[next], diamond_coin_glitters[next].pad, -(diamond_coin_glitters[next].pad >> 3));
        diamond_coin_packet_pointer = DrawEffectSpriteFrame(&diamond_coin_spark_request, battle_frame->depths, 12, diamond_coin_packet_pointer);
        next++;
        if (next >= GLITTERS) {
            next = 0;
        }
    }
    if (task->frame >= 7) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dia1 801B11D4 DrawDiamondCoin
 * WHAT IT DOES: Draws one coin and moves it on.
 * HOW: The coin turns about two axes. It is thrown up and falls faster and faster; on the ground it springs up again by a chance part and loses a
 *      third of its way to the side. From frame 24 on it goes to the far colour, and ends after 31 frames.
 * Entry: nothing; the running task holds place, steps, turns (valueC, valueD) and size (valueE). Exit: the packet pointer moves on.
 */
void DrawDiamondCoin(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *coin;

    coin = RUNNING_TASK;
    turn.vx = coin->valueC;
    turn.vy = 0;
    turn.vz = coin->valueD;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = coin->place.vx;
    matrix.t[1] = coin->place.vy;
    matrix.t[2] = coin->place.vz;
    scale.vx = scale.vy = scale.vz = coin->valueE;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = diamond_coin_model;
    REQUEST->flags = 0;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = 0;
    if (coin->frame >= 24) {
        REQUEST->flags = DRAW_HALF_CLEAR;
        REQUEST->fade = 128 - (coin->frame - 24) * 21;
    }
    diamond_coin_packet_pointer = DrawEffectModel(REQUEST, battle_frame->depths, 12, diamond_coin_packet_pointer);
    if (coin->frame >= 30) {
        coin->state = -1;
    }
    if (!battle_paused) {
        coin->place.vx += coin->stepX;
        coin->place.vz += coin->stepZ;
        if (coin->place.vy < 0) {
            coin->place.vy += coin->stepY;
            coin->stepY += coin->valueB;
            coin->valueB -= coin->valueB >> 4;
        } else {
            coin->stepX = coin->stepX / 3 * 2;
            coin->stepZ = coin->stepZ / 3 * 2;
            coin->stepY = -((coin->stepY >> 2) + rand() % 45);
            coin->valueB = (coin->valueB >> 3) + rand() % 25;
            coin->place.vy += coin->stepY;
        }
        coin->valueC += coin->stepC;
        coin->valueD += coin->stepD;
        coin->frame++;
    }
}

/*
 * @routine m_dia1 801B1500 RunDiamondCoinShower
 * WHAT IT DOES: Runs the shower of coins frame by frame.
 * HOW: Six coins in each of the frames 4 to 10, each to a chance side; two sparks at the source in each of the frames 1 to 13; four lights over the
 *      whole target in each of the frames 8 to 19. The target is hit in 35 and the task ends in 40. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the source and the target's reach (valueE). Exit: nothing.
 */
void RunDiamondCoinShower(void)
{
    VECTOR way;
    ShownEffectTask *task;
    ShownEffectTask *coin;
    s32 i;
    s32 next;
    s32 reach;
    s32 width;
    s32 height;
    s32 size;
    s32 spin;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame >= 4 && task->frame <= 10) {
            for (i = 0; i < 6; i++) {
                coin = START_TASK(DrawDiamondCoin);
                coin->place = task->place;
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = 0;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                reach = rand() % 80 + 60;
                coin->stepX = reach * way.vx >> 12;
                coin->stepY = -(rand() % 60 + 165);
                coin->stepZ = reach * way.vz >> 12;
                coin->valueB = rand() % 22 + 26;
                next = rand() % 6 - 3;
                if (!next) {
                    next = 3;
                }
                spin = (rand() % 72 + 84) * next;
                coin->stepC = spin;
                coin->valueC = spin * 2;
                spin = (rand() % 67 + 46) * next;
                coin->stepD = spin;
                coin->valueD = spin;
                coin->valueE = 0x492;
            }
        }
        if (task->frame >= 1 && task->frame <= 13) {
            next = diamond_coin_next_glitter;
            START_TASK(DrawDiamondCoinSparks)->valueE = next;
            reach = 256;
            width = reach * 2;
            size = GLITTER_SIZE;
            for (i = 0; i < 2; i++) {
                diamond_coin_glitters[next].vx = task->place.vx + (rand() % width - reach);
                diamond_coin_glitters[next].vy = task->place.vy + (rand() % width - reach);
                diamond_coin_glitters[next].vz = task->place.vz + (rand() % width - reach);
                diamond_coin_glitters[next].pad = size * (rand() % 0x1000 + 0xA00) >> 12;
                next++;
                if (next >= GLITTERS) {
                    next = 0;
                }
            }
            diamond_coin_next_glitter = next;
        }
        if (task->frame >= 8 && task->frame <= 19) {
            next = diamond_coin_next_glitter;
            START_TASK(DrawDiamondCoinLights)->valueE = next;
            reach = task->valueE;
            width = reach * 2;
            size = GLITTER_SIZE;
            height = -task->place.vy;
            for (i = 0; i < 4; i++) {
                diamond_coin_glitters[next].vx = task->place.vx + (rand() % width - reach);
                diamond_coin_glitters[next].vy = task->place.vy + rand() % height;
                diamond_coin_glitters[next].vz = task->place.vz + (rand() % width - reach);
                diamond_coin_glitters[next].pad = size * (rand() % 0xE00 + 0x800) >> 12;
                next++;
                if (next >= GLITTERS) {
                    next = 0;
                }
            }
            diamond_coin_next_glitter = next;
        }
        if (task->frame == 35) {
            ShowTargetHit(diamond_coin_target);
        }
        if (task->frame >= 40) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_dia1 801B1BCC StartDiamondCoinShower
 * WHAT IT DOES: Starts the shower of coins at one target.
 * HOW: The coins come from over the target's middle, 512 higher than its tenth body part. The lights reach 768 further than its body, 1900 at most.
 * Entry: the target, the attacker (not used). Exit: the task runs.
 */
void StartDiamondCoinShower(s32 target, s32 attacker)
{
    ShownEffectTask *task;
    SVECTOR head;
    s32 reach;

    task = START_TASK(RunDiamondCoinShower);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].attachPart10, &head);
    task->place.vy = head.vy - 512;
    reach = battleModels[target].bodyRadius + 768;
    if (reach > 1900) {
        reach = 1900;
    }
    task->valueE = reach;
    diamond_coin_next_glitter = 0;
    PlayEffectSound(32, GetSoundPan(&task->place), 475);
}
