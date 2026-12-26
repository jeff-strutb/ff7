/* The limit break Dice: Cait Sith throws up to six dice, which fall, bump into each other, tumble and come to lie on the face that was thrown. */
#include "../m_hado/attack_effects.h"

#define DICE 6
#define NO_DIE 15                       /* the throw of a die that is not there */
#define GROUND (-100)                   /* where the middle of a lying die is */
#define NEAR_ENOUGH 512                 /* a face this near to straight up lies still; 0x1000 is a turn */
#define TOUCHING 150                    /* two dice bump at this distance */

#define REQUEST ((ModelDrawRequest *)0x1F800000)

/* One die on its way. */
typedef struct {
    SVECTOR step;               /* 00: and, in the fourth value, how fast it falls faster */
    s16 turnX;                  /* 08 */
    s16 spinX;                  /* 0A */
    s16 turnZ;                  /* 0C */
    s16 spinZ;                  /* 0E */
    s16 angle;                  /* 10: how far it has tipped about its axis */
    s16 angleStep;              /* 12 */
    s32 throw;                  /* 14: 1 to 6, higher ones are drawn as they are */
    s32 unk18;                  /* 18 */
    s32 frames;                 /* 1C: until it has tipped over */
    VECTOR axis;                /* 20: the axis that brings the thrown face up */
    VECTOR heading;             /* 30: the way it goes, of length one */
} Die;

extern s32 slotResults;
extern s32 die_model[];
extern VECTOR die_face_directions[];
extern VECTOR die_up_direction;
extern VECTOR die_throw_direction;
extern void *dice_packet_pointer;
extern s32 dice_target;
extern s32 dice_attacker;
extern Die thrown_dice[];
/* Where the dice are; the fourth value is 1 while there is none. */
extern SVECTOR thrown_dice_places[];

extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern s32 CountDieFlightFrames(s32 height, s32 speed, s32 gain, s32 floor);

/*
 * @routine m_dise 801B04E0 UpdateDie
 * WHAT IT DOES: Moves one die on and draws it.
 * HOW: From frame 8 on a die that comes near another one turns off by a chance angle. valueC is what it does: 0 it falls and spins, 1 it tips over
 *      in the air, 2 it tips over on the ground. When it reaches the ground, the angle between the thrown face and straight up is taken: if it is
 *      small the die lies down, else it springs up or slides on while it turns about the axis that brings the face up. From frame 42 on the die
 *      goes to the far colour; it ends in 50.
 * Entry: nothing; the running task holds the place, the size (stepX), valueC and which die it is (stepC). Exit: the packet pointer moves on.
 */
void UpdateDie(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX turned;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;
    ShownEffectTask *task;
    Die *die;
    s32 i;
    s32 frames;
    s32 chance;

    task = RUNNING_TASK;
    die = &thrown_dice[task->stepC];
    thrown_dice_places[task->stepC] = task->place;
    if (task->frame > 7) {
        for (i = 0; i < DICE; i++) {
            if (thrown_dice_places[i].pad || i == task->stepC) {
                continue;
            }
            way.vx = thrown_dice_places[i].vx - task->place.vx;
            way.vy = thrown_dice_places[i].vy - task->place.vy;
            way.vz = thrown_dice_places[i].vz - task->place.vz;
            if (SquareRoot0(VectorNormal(&way, &way)) > TOUCHING) {
                continue;
            }
            way.vy = 0;
            VectorNormal(&way, &way);
            AngleBetweenVectors(&die->heading, &way, &axis);
            BuildAxisAngleMatrix(-(rand() % 200 + 400), &turned, &axis);
            way.vx = die->step.vx;
            way.vy = 0;
            way.vz = die->step.vz;
            ApplyMatrixLV(&turned, &way, &way);
            die->step.vx = way.vx;
            die->step.vz = way.vz;
            VectorNormal(&way, &way);
            die->heading = way;
            task->place.vx += die->step.vx + (die->step.vx >> 1);
            task->place.vz += die->step.vz + (die->step.vz >> 1);
        }
    }
    turn.vx = die->turnX;
    turn.vy = 0;
    turn.vz = die->turnZ;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    switch (task->valueC) {
    case 0:
        if (battle_paused) {
            break;
        }
        if (task->place.vy < GROUND) {
            task->place.vx += die->step.vx;
            task->place.vy += die->step.vy;
            task->place.vz += die->step.vz;
            die->step.vy += die->step.pad;
            die->step.pad -= die->step.pad >> 4;
            die->turnX += die->spinX;
            die->turnZ += die->spinZ;
            if (task->place.vy > GROUND) {
                task->place.vy = GROUND;
            }
        } else {
            ApplyMatrixLV(&matrix, &die_face_directions[die->throw], &way);
            i = AngleBetweenVectors(&way, &die_up_direction, &die->axis);
            if (i > NEAR_ENOUGH) {
                task->valueC = 1;
                if (i & 1) {
                    chance = rand() % 0x1000;
                    turn.vx = 0;
                    turn.vy = chance;
                    turn.vz = 0;
                    RotMatrix(&turn, &turned);
                    ApplyMatrixSV(&turned, &die->step, &die->step);
                    die->step.vx = die->step.vx / 3 * 2;
                    die->step.vz = die->step.vz / 3 * 2;
                    die->step.vy = -(rand() % 40 + 100);
                    die->step.pad = rand() % 16 + 32;
                    frames = CountDieFlightFrames(0, die->step.vy, die->step.pad, 0);
                    die->angle = 0;
                    if (i > 0x400) {
                        i = 0x400;
                    }
                    die->angleStep = (i + 0x1000) / frames;
                    die->frames = frames;
                    task->place.vy += die->step.vy;
                    die->step.vy += die->step.pad;
                    die->step.pad -= die->step.pad >> 4;
                } else {
                    chance = rand() % 600 - 300;
                    turn.vx = 0;
                    turn.vy = chance;
                    turn.vz = 0;
                    RotMatrix(&turn, &turned);
                    ApplyMatrixSV(&turned, &die->step, &die->step);
                    die->step.vx = die->step.vx / 3 * 2;
                    die->step.vz = die->step.vz / 3 * 2;
                    task->place.vy = GROUND - 1;
                    die->step.pad = 0;
                    die->step.vy = 0;
                    frames = rand() % 4 + 6;
                    die->angle = 0;
                    die->angleStep = (i + 0x2000) / frames;
                    die->frames = frames;
                    task->place.vx += die->step.vx;
                    task->place.vz += die->step.vz;
                    PlayEffectSound(32, GetSoundPan(&task->place), 550);
                }
            } else {
                task->valueC = 2;
                die->angle = i;
                die->angleStep = 0;
                die->frames = 1;
            }
        }
        break;
    case 1:
        if (!battle_paused) {
            if (task->place.vy < GROUND && die->frames > 0) {
                task->place.vx += die->step.vx;
                task->place.vy += die->step.vy;
                task->place.vz += die->step.vz;
                die->step.vy += die->step.pad;
                die->step.pad -= die->step.pad >> 4;
                if (task->place.vy > GROUND) {
                    task->place.vy = GROUND;
                }
            } else {
                task->valueC = 2;
            }
        }
    case 2:
        BuildAxisAngleMatrix(die->angle, &turned, &die->axis);
        MulMatrix2(&turned, &matrix);
        if (die->frames > 0) {
            die->angle += die->angleStep;
            die->frames--;
        } else {
            ApplyMatrixLV(&matrix, &die_face_directions[die->throw], &way);
            i = AngleBetweenVectors(&way, &die_up_direction, &axis);
            if (i > NEAR_ENOUGH) {
                chance = rand() % 0x1000;
                turn.vx = 0;
                turn.vy = chance;
                turn.vz = 0;
                RotMatrix(&turn, &turned);
                ApplyMatrixSV(&turned, &die->step, &die->step);
                task->valueC = 1;
                die->step.vx = die->step.vx / 3 * 2;
                die->step.vz = die->step.vz / 3 * 2;
                die->step.vy = -(rand() % 30 + 80);
                die->step.pad = rand() % 10 + 26;
                frames = CountDieFlightFrames(0, die->step.vy, die->step.pad, 0);
                die->angleStep = i / frames;
                die->frames = frames;
                task->place.vy += die->step.vy;
                die->step.vy += die->step.pad;
                die->step.pad -= die->step.pad >> 4;
            } else {
                die->angle += i;
                die->angleStep = 0;
                die->frames = 1;
                task->place.vy = GROUND;
            }
        }
    }
    scale.vx = scale.vy = scale.vz = task->stepX;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = die_model;
    REQUEST->flags = 0;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = 0;
    if (task->frame >= 42) {
        REQUEST->flags = DRAW_HALF_CLEAR;
        REQUEST->fade -= (task->frame - 42) * 16;
    }
    if (die->throw > 6) {
        REQUEST->fade = 0;
    }
    SetFarColor(0, 0, 0);
    dice_packet_pointer = DrawEffectModel(REQUEST, battle_frame->depths, 12, dice_packet_pointer);
    if (task->frame >= 50) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dise 801B1084 ThrowDice
 * WHAT IT DOES: Throws the dice and ends the limit break.
 * HOW: In frame 9 every die that was thrown leaves the attacker's hand, each to a chance side in front of him. The throws are four bits each in one
 *      word. The target is hit in frame 55; the task ends in 60. Nothing happens while the battle is paused.
 * Entry: nothing; attacker, target and throws are in globals. Exit: a task for each die.
 */
void ThrowDice(void)
{
    SVECTOR turn;
    MATRIX matrix;
    SVECTOR hand;
    VECTOR way;
    ShownEffectTask *task;
    ShownEffectTask *die;
    s32 side;
    s32 throws;
    s32 throw;
    s32 count;
    s32 speed;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 9) {
            GetActorBonePosition(dice_attacker, battleModels[dice_attacker].attachPart6, &hand);
            side = battleModels[dice_attacker].turnY - 350;
            throws = slotResults;
            i = 0;
            for (count = 0; i < DICE; i++) {
                throw = throws & 0xF;
                throws >>= 4;
                if (throw == NO_DIE) {
                    continue;
                }
                die = START_TASK(UpdateDie);
                die->place = hand;
                die->place.vx += rand() % 200 - 100;
                die->place.vz += rand() % 200 - 100;
                die->place.pad = 0;
                die->stepX = 1489;
                die->valueC = 0;
                die->stepC = count;
                turn.vy = side + rand() % 700;
                turn.vx = turn.vz = 0;
                RotMatrix(&turn, &matrix);
                ApplyMatrixLV(&matrix, &die_throw_direction, &way);
                speed = rand() % 30 + 80;
                thrown_dice[count].step.vx = speed * way.vx >> 12;
                thrown_dice[count].step.vy = -(rand() % 90 + 320);
                thrown_dice[count].step.vz = speed * way.vz >> 12;
                thrown_dice[count].step.pad = rand() % 20 + 80;
                thrown_dice[count].turnX = thrown_dice[count].turnZ = thrown_dice[count].angle = thrown_dice[count].angleStep = 0;
                thrown_dice[count].spinX = rand() % 100 + 400;
                thrown_dice[count].spinZ = rand() % 90 + 340;
                thrown_dice[count].heading = way;
                thrown_dice[count].throw = throw;
                count++;
            }
            PlayEffectSound(32, GetSoundPan(&hand), 21);
        }
        if (task->frame == 55) {
            ShowTargetHit(dice_target);
        }
        if (task->frame >= 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_dise 801B15B4 BeginDiceThrow
 * WHAT IT DOES: Lets the throw begin.
 * HOW: Ends itself, starts the task that throws the dice, and marks all six places as empty.
 * Entry: nothing. Exit: one task more.
 */
void BeginDiceThrow(void)
{
    s32 i;

    RUNNING_TASK->state = -1;
    START_TASK(ThrowDice)->valueC = 0;
    for (i = 0; i < DICE; i++) {
        thrown_dice_places[i].pad = 1;
    }
}
