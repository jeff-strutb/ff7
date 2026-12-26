/* The playing card that starts the attacks with a card: it is drawn beside the attacker, turns over in front of the camera and is thrown at the
 * target. The last routine is the attack of this program itself. */
#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000

#define DRAW_CARD_FRAME 2
#define SHOW_CARD_FRAME 24
#define THROW_CARD_FRAME 72
#define CARD_LANDS_FRAME 90
#define CARD_HIT_FRAME 10               /* of the thrown card */
#define TURN_STEP 170                   /* of the card in front of the camera */

extern s32 club_quake_card_model[];
extern VECTOR club_quake_forward_axis;
extern VECTOR club_quake_swing_axis;
extern void *club_quake_packet_pointer;
extern s32 club_quake_targets;
extern s32 club_quake_target;
extern s32 club_quake_attacker;
extern SVECTOR club_quake_card_place;
extern VECTOR club_quake_turned_forward;
extern VECTOR club_quake_turned_swing;

extern void StartHitMark(s32 unit, s32 mark);
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);

/*
 * @routine m_club1 801B048C DrawClubQuakeDrawnCard
 * WHAT IT DOES: Draws the card that swings up beside the attacker and flies off.
 * HOW: The card swings about an axis at the attacker's side by a quarter turn in eight frames. Then it goes up, faster by a sixth each frame,
 *      and ends in frame 18.
 * Entry: nothing; the running task has the axis' place, how far the card is from it in place.pad, the speed in step.vy and the size in valueD. Exit:
 *        the packet pointer moves on.
 */
void DrawClubQuakeDrawnCard(void)
{
    SVECTOR half;
    SVECTOR facing;
    SVECTOR arm;
    MATRIX world;
    MATRIX swing;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (task->frame <= 8) {
        angle = task->frame * 128;
    } else {
        angle = 0x400;
    }
    facing.vx = 0;
    facing.vy = club_quake_card_place.pad;
    facing.vz = 0;
    RotMatrix(&facing, &world);
    BuildAxisAngleMatrix(-angle, &swing, &club_quake_swing_axis);
    MulMatrix2(&world, &swing);
    arm.vx = 0;
    arm.vy = task->place.pad;
    arm.vz = 0;
    ApplyMatrixSV(&swing, &arm, &arm);
    half.vx = 0;
    half.vy = 0;
    half.vz = 0x800;
    RotMatrix(&half, &world);
    MulMatrix2(&swing, &world);
    world.t[0] = task->place.vx + arm.vx;
    world.t[1] = task->place.vy + arm.vy;
    world.t[2] = task->place.vz + arm.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_quake_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    club_quake_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_quake_packet_pointer);
    if (task->frame >= 18) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame >= 8) {
            task->place.vy += task->step.vy;
            task->step.vy += task->step.vy / 6;
        }
        task->frame++;
    }
}

/*
 * @routine m_club1 801B06E0 DrawClubQuakeScreenCard
 * WHAT IT DOES: Draws the card in front of the camera.
 * HOW: It hangs at a distance of 896 from the camera. It comes down for eight frames, floats up and down, turns about itself for twelve frames in
 *      the middle of that, and falls out of the picture from frame 40 on. It ends in frame 48.
 * Entry: nothing; the running task has the height, the speed in step.vy and the turn in valueC. Exit: the packet pointer moves on.
 */
void DrawClubQuakeScreenCard(void)
{
    SVECTOR upright;
    SVECTOR turn;
    SVECTOR unused;             /* the original keeps room for this and unusedScale */
    MATRIX screen;
    MATRIX turned;
    VECTOR unusedScale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    upright.vx = 0x400;
    upright.vy = 0;
    upright.vz = 0;
    RotMatrix(&upright, &screen);
    screen.t[0] = 0;
    screen.t[1] = task->place.vy - 40;
    screen.t[2] = 896;
    turn.vx = 0;
    turn.vy = task->valueC;
    turn.vz = 0;
    RotMatrix(&turn, &turned);
    MulMatrix2(&turned, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_quake_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    club_quake_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_quake_packet_pointer);
    if (task->frame >= 48) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 8) {
            task->place.vy += task->step.vy;
            task->step.vy -= task->step.vy >> 5;
            if (task->step.vy < 2) {
                task->step.vy = 1;
            }
        } else if (task->frame < 40) {
            angle = (task->frame - 8) * 128;
            task->place.vy = rsin(angle) * 24 >> 12;
            if (task->frame >= 22 && task->frame < 34) {
                task->valueC -= TURN_STEP;
            }
        } else {
            task->place.vy += task->step.vy;
            task->step.vy += task->step.vy >> 2;
        }
        task->frame++;
    }
}

/*
 * @routine m_club1 801B08F8 DrawClubQuakeFlyingCard
 * WHAT IT DOES: Draws the card that is thrown at the target.
 * HOW: It flies on, faster by a sixteenth each frame. Frame 10 makes the mark on the target, one for each side of the screen, and its sound. From
 *      frame 12 on the card fades; it ends in frame 20.
 * Entry: nothing; the running task has place and step, the turn in valueC and the size in valueD. Exit: the packet pointer moves on.
 */
void DrawClubQuakeFlyingCard(void)
{
    SVECTOR turn;
    SVECTOR unused[2];          /* the original keeps room for these and unusedMatrix */
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 pan;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->valueC;
    turn.vz = 0x800;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_quake_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = DRAW_HALF_CLEAR;
        request->fade = 128 - (task->frame - 12) * 16;
    }
    club_quake_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_quake_packet_pointer);
    if (task->frame >= 20) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == CARD_HIT_FRAME) {
            pan = GetSoundPan(&task->place);
            if (pan > 64) {
                StartHitMark(club_quake_target, 280);
            } else {
                StartHitMark(club_quake_target, 24);
            }
            PlayEffectSound(32, pan, 472);
        }
        task->place.vx += task->step.vx;
        task->place.vz += task->step.vz;
        task->step.vx += task->step.vx >> 4;
        task->step.vz += task->step.vz >> 4;
        task->frame++;
    }
}

/*
 * @routine m_club1 801B0B30 RunClubQuakeCard
 * WHAT IT DOES: Runs the card from its first sight to the throw.
 * HOW: Frame 2 draws it beside the attacker, frame 24 shows it in front of the camera. Frame 72 throws it from the camera's place, at the height of
 *      the target, so that it needs twelve frames at its first speed; it is turned the way it flies. The task ends in frame 90.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunClubQuakeCard(void)
{
    SVECTOR unused;             /* the original keeps room for it */
    MATRIX turned;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *task;
    MovingEffectTask *card;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == DRAW_CARD_FRAME) {
            card = &effect_tasks[StartEffectTask(DrawClubQuakeDrawnCard)];
            card->place = club_quake_card_place;
            distance = battleModels[club_quake_attacker].place.vy - club_quake_card_place.vy;
            if (distance < 0) {
                distance = -distance;
            }
            card->place.pad = distance;
            card->step.vy = -300;
            card->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan(&club_quake_card_place), 469);
        }
        if (task->frame == SHOW_CARD_FRAME) {
            card = &effect_tasks[StartEffectTask(DrawClubQuakeScreenCard)];
            card->place.vy = -266;
            card->step.vy = 33;
            card->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == THROW_CARD_FRAME) {
            GetActorBonePosition(club_quake_target, battleModels[club_quake_target].centerPart, &task->place);
            way.vx = task->place.vx - camera_eye.vx;
            way.vy = 0;
            way.vz = task->place.vz - camera_eye.vz;
            distance = VectorNormal(&way, &way);
            distance = SquareRoot0(distance) / 12;
            angle = AngleBetweenVectors(&club_quake_forward_axis, &way, &axis);
            BuildAxisAngleMatrix(angle, &turned, &axis);
            ApplyMatrixLV(&turned, &club_quake_forward_axis, &way);
            if (axis.vy < 0) {
                angle = -angle;
            }
            card = &effect_tasks[StartEffectTask(DrawClubQuakeFlyingCard)];
            card->place.vx = camera_eye.vx;
            card->place.vy = task->place.vy;
            card->place.vz = camera_eye.vz;
            card->step.vx = distance * way.vx >> 12;
            card->step.vy = 0;
            card->step.vz = distance * way.vz >> 12;
            card->valueC = angle;
            card->valueD = 0x2666;
            PlayEffectSound(32, GetSoundPan(&task->place), 471);
        }
        if (task->frame >= CARD_LANDS_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_club1 801B0E9C NoteClubQuakePlaces
 * WHAT IT DOES: Notes where the attacker holds the card and which way the attacker looks.
 * HOW: The place is 224 above a part of the attacker; the attacker's turn goes into its fourth word. Two axes are turned with the attacker.
 * Entry: nothing. Exit: the place of the card and the two turned axes, which nothing in this program reads.
 */
void NoteClubQuakePlaces(void)
{
    SVECTOR facing;
    MATRIX turned;

    GetActorBonePosition(club_quake_attacker, battleModels[club_quake_attacker].attachPart10, &club_quake_card_place);
    club_quake_card_place.vy -= 224;
    club_quake_card_place.pad = battleModels[club_quake_attacker].turnY;
    facing.vx = 0;
    facing.vy = club_quake_card_place.pad;
    facing.vz = 0;
    RotMatrix(&facing, &turned);
    ApplyMatrixLV(&turned, &club_quake_forward_axis, &club_quake_turned_forward);
    ApplyMatrixLV(&turned, &club_quake_swing_axis, &club_quake_turned_swing);
}
