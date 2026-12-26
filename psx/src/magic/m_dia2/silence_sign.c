/* The silence of a diamond card: a sign grows in front of the target while it turns, then goes into it and vanishes. */
#include "../m_hado/attack_effects.h"

#define REQUEST ((ModelDrawRequest *)0x1F800000)

extern s32 diamond_silence_model[];
extern void *diamond_silence_packet_pointer;
extern s32 diamond_silence_targets;

/*
 * @routine m_dia2 801B0F9C DrawDiamondSilenceSign
 * WHAT IT DOES: Draws the sign and moves it on.
 * HOW: It stands in front of the target, on the side the target looks to. It grows for 8 frames with an eighth of a turn in each, and from frame
 *      12 on goes back to the target and to the far colour. The target is hit in 20; the task ends in 28.
 * Entry: nothing; the running task holds the place, roll (stepX), side (stepY), distance (stepZ), size (valueC) and target (valueD). Exit: the
 *        packet pointer moves on.
 */
void DrawDiamondSilenceSign(void)
{
    SVECTOR turn;
    SVECTOR side;
    SVECTOR way;
    MATRIX matrix;
    MATRIX sideMatrix;
    VECTOR scale;
    ShownEffectTask *sign;

    sign = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = sign->stepY;
    turn.vz = sign->stepX;
    RotMatrix(&turn, &matrix);
    side.vx = 0;
    side.vy = sign->stepY;
    side.vz = 0;
    RotMatrix(&side, &sideMatrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -sign->stepZ;
    ApplyMatrix(&sideMatrix, &way, (VECTOR *)matrix.t);
    matrix.t[0] += sign->place.vx;
    matrix.t[1] += sign->place.vy;
    matrix.t[2] += sign->place.vz;
    scale.vx = scale.vy = scale.vz = sign->valueC;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = diamond_silence_model;
    REQUEST->flags = 0;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = 0;
    if (sign->frame >= 12) {
        REQUEST->flags = DRAW_HALF_CLEAR;
        REQUEST->fade -= (sign->frame - 12) * 8;
    }
    diamond_silence_packet_pointer = DrawEffectModel(REQUEST, battle_frame->depths, 12, diamond_silence_packet_pointer);
    if (sign->frame >= 28) {
        sign->state = -1;
    }
    if (!battle_paused) {
        if (sign->frame == 20) {
            ShowTargetHit(sign->valueD);
        }
        if (sign->frame < 8) {
            sign->stepX += 512;
            sign->valueC += sign->stepC;
        } else if (sign->frame >= 12) {
            sign->stepZ -= sign->valueB;
        }
        sign->frame++;
    }
}

/*
 * @routine m_dia2 801B1208 StartDiamondSilenceSign
 * WHAT IT DOES: Starts the sign in front of one target.
 * HOW: Its distance is 224 more than the target's body reaches, 1900 at most; it comes back a sixteenth of that a frame. Its size grows with the
 *      distance, up to 1266.
 * Entry: the target, the attacker (not used). Exit: the task runs.
 */
void StartDiamondSilenceSign(s32 target, s32 attacker)
{
    ShownEffectTask *sign;
    s32 reach;

    sign = START_TASK(DrawDiamondSilenceSign);
    GetActorBonePosition(target, battleModels[target].centerPart, &sign->place);
    sign->stepX = 0;
    sign->stepY = battleModels[target].turnY;
    reach = battleModels[target].bodyRadius + 224;
    if (reach > 1900) {
        reach = 1900;
    }
    sign->stepZ = reach;
    sign->valueB = reach / 16;
    if (reach > 1266) {
        reach = 1266;
    }
    sign->valueC = 0;
    sign->stepC = (reach << 12) / 2000;
    sign->valueD = target;
}

/*
 * @routine m_dia2 801B1324 PlayDiamondSilenceSign
 * WHAT IT DOES: Starts the sign and its sound.
 * HOW: The sound comes from the middle of all targets.
 * Entry: the target, the attacker. Exit: the task runs.
 */
void PlayDiamondSilenceSign(s32 target, s32 attacker)
{
    StartDiamondSilenceSign(target, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(diamond_silence_targets), 84);
}
