/* The command Coin: money is thrown at all targets. */
#include "yuffie_throw.h"

/*
 * @routine m_wpyu 801B037C StartCoinThrowEffect
 * WHAT IT DOES: Starts the effect of the command Coin.
 * HOW: Sets the coin's model and motion 3, which sprays coins over all targets, and starts the common part.
 * Entry: the mask of the targets, the actor that throws. Exit: model and motion are set.
 */
void StartCoinThrowEffect(s32 targets, s32 thrower)
{
    yuffie_throw_model = coin_model;
    yuffie_throw_motion = 3;
    StartYuffieWeaponThrow(targets, thrower);
}

/*
 * @routine m_wpyu 801B11F8 DrawThrownCoin
 * WHAT IT DOES: Moves and draws one coin of the command Coin.
 * HOW: The coin flies for 4 frames and stays where it is. It is shown at eight tenths of its size and turned to the way it flies. From frame 6 on it
 *      fades, and the task ends on frame 10. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the coin. Exit: the packet pointer moves on.
 */
void DrawThrownCoin(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *coin;
    ModelDrawRequest *request;
    s32 angle;

    coin = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = QUARTER_TURN;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = coin->place.vx;
    matrix.t[1] = coin->place.vy;
    matrix.t[2] = coin->place.vz;
    way.vx = coin->step.vx;
    way.vy = coin->step.vy;
    way.vz = coin->step.vz;
    VectorNormal(&way, &way);
    angle = AngleBetweenVectors(&yuffie_throw_model_axis, &way, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    scale.vx = scale.vy = scale.vz = COIN_SIZE;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 0;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = yuffie_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (coin->frame >= 6) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (coin->frame - 6) * 1024;
    }
    SetFarColor(0, 0, 0);
    yuffie_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, yuffie_packet_pointer);
    if (coin->frame >= 10) {
        coin->state = -1;
    }
    if (!battle_paused) {
        if (coin->frame < 4) {
            coin->place.vx += coin->step.vx;
            coin->place.vy += coin->step.vy;
            coin->place.vz += coin->step.vz;
        }
        coin->frame++;
    }
}

/*
 * @routine m_wpyu 801B1D00 RunCoinThrow
 * WHAT IT DOES: Runs the command Coin: sprays coins over all targets.
 * HOW: On the first frame it notes the place and size of every target, the size being at most 1200, and shares 24 coins among them. Then up to two
 *      coins fly in each frame to a random point of one target. The targets take turns in an order that is mixed anew for every round. When all coins
 *      are thrown nothing more is started. All targets show the hit on frame 25, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the last coin.
 */
void RunCoinThrow(void)
{
    SVECTOR aim;
    MovingEffectTask *throw;
    MovingEffectTask *coin;
    s32 targetRadius;
    s32 speed;
    s32 other;
    s32 count;
    s32 i;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            i = 0;
            for (count = 0; i < ACTORS; i++) {
                if (1 << i & yuffie_throw_target_mask) {
                    coin_throw_targets[count].actor = i;
                    GetActorBonePosition(i, battleModels[i].centerPart, &coin_throw_targets[count].place);
                    other = battleModels[i].bodyRadius;
                    if (other > 1200) {
                        other = 1200;
                    }
                    RADIUS(coin_throw_targets[count]) = other;
                    coin_throw_targets[count].coinsThrown = 0;
                    count++;
                }
            }
            coin_throw_target_count = count;
            coin_throw_step = COINS_MIX;
            coin_throw_share = COINS / count;
            PlayEffectSound(EFFECT_SOUND, 64, 672);
        }
        if (coin_throw_step == COINS_MIX) {
            switch (coin_throw_target_count) {
            case 0:
                break;
            case 1:
                coin_throw_order[0] = 0;
                break;
            case 2:
                i = rand() % 2;
                coin_throw_order[0] = i;
                coin_throw_order[1] = i + 1 & 1;
                break;
            default:
                for (i = 0; i < coin_throw_target_count; i++) {
                    coin_throw_order[i] = i;
                }
                for (i = 0; i < coin_throw_target_count; i++) {
                    count = coin_throw_target_count - i;
                    if (count <= 1) {
                        break;
                    }
                    other = rand() % count + i;
                    speed = coin_throw_order[i];
                    coin_throw_order[i] = coin_throw_order[other];
                    coin_throw_order[other] = speed;
                }
                break;
            }
            coin_throw_turn = coin_throw_step = COINS_THROW;
        }
        if (coin_throw_step == COINS_THROW) {
            count = coin_throw_order[coin_throw_turn];
            targetRadius = RADIUS(coin_throw_targets[count]);
            for (i = 0; i < 2; i++) {
                coin_throw_targets[count].coinsThrown++;
                if (coin_throw_targets[count].coinsThrown > coin_throw_share) {
                    break;
                }
                aim = coin_throw_targets[count].place;
                aim.vx += rand() % (targetRadius * 2) - targetRadius;
                aim.vy += rand() % (targetRadius * 2) - targetRadius;
                aim.vz += rand() % (targetRadius * 2) - targetRadius;
                yuffie_throw_direction.vx = aim.vx - yuffie_throw_start_place.vx;
                yuffie_throw_direction.vy = aim.vy - yuffie_throw_start_place.vy;
                yuffie_throw_direction.vz = aim.vz - yuffie_throw_start_place.vz;
                other = VectorNormal(&yuffie_throw_direction, &yuffie_throw_direction);
                speed = SquareRoot0(other) / 4;
                coin = &effect_tasks[StartEffectTask(DrawThrownCoin)];
                coin->place = yuffie_throw_start_place;
                coin->step.vx = speed * yuffie_throw_direction.vx >> 12;
                coin->step.vy = speed * yuffie_throw_direction.vy >> 12;
                coin->step.vz = speed * yuffie_throw_direction.vz >> 12;
                LIFE(coin) = END_FRAME - throw->frame;
            }
            coin_throw_turn++;
            if (coin_throw_turn >= coin_throw_target_count) {
                i = 0;
                for (count = 0; i < coin_throw_target_count; i++) {
                    if (coin_throw_targets[i].coinsThrown >= coin_throw_share) {
                        count++;
                    }
                }
                if (count >= coin_throw_target_count) {
                    coin_throw_step = COINS_DONE;
                } else {
                    coin_throw_step = COINS_MIX;
                }
            }
        }
        if (throw->frame == 25) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & yuffie_throw_target_mask) {
                    ShowTargetHit(i);
                }
            }
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}
