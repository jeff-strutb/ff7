/* The numbers and words that jump up over a unit when it is hit. */
#include "battle_effects.h"

#define MISS -1
#define SECOND_WORD -2
#define LONG_WORD -3
#define EMPTY_DIGIT 152                 /* where the 0 stands in the texture */
#define NUMBER_SMALL_WORD 4             /* a small word beside the number */

/* The drawing task of one number. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 framesLeft;                     /* 0x04 */
    s16 x;                              /* 0x06 */
    s16 y;                              /* 0x08 */
    s16 baseY;                          /* 0x0A */
    s16 bounce;                         /* 0x0C  how many pictures it has been jumping */
    s16 amount;                         /* 0x0E  below 0: a word */
    s32 unit;                           /* 0x10 */
    s16 kind;                           /* 0x14 */
    u8 unk16[0xA];                      /* 0x16 */
} HitNumber;                            /* 0x20 bytes */

extern SVECTOR no_offset;
extern u8 hitNumberBounces[];
extern s16 hitNumberDigits[];

/*
 * @routine battle 800C2928 HitNumberTask
 * WHAT IT DOES: Task: shows the number of a hit over a unit for ten pictures.
 * HOW: It starts at the middle part of the unit and stays there on the stage. Each picture projects that place, lifts it
 *      by the table of the jump and keeps it inside the screen.
 * Entry: nothing. Exit: nothing.
 */
void HitNumberTask(void)
{
    HitNumber *task;
    s32 y;

    task = (HitNumber *)&drawTasks[currentDrawTask];
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        task->frame = 1;
        task->framesLeft = 11;
        task->bounce = 0;
        WORK_A = battleModels[task->unit].bones[0];
        GetActorBonePosition(task->unit, WORK_A, &actorLooks[task->unit].number.place);
        actorLooks[task->unit].number.turn.vx = actorLooks[task->unit].number.turn.vy =
            actorLooks[task->unit].number.turn.vz = 0;
        actorLooks[task->unit].number.parent = stagePartMatrices;
        break;
    case 1:
        if (task->framesLeft == 0) {
            task->state = -1;
        } else {
            RotMatrixYXZ(&actorLooks[task->unit].number.turn, &actorLooks[task->unit].number.m);
            ApplyChildMatrix(&actorLooks[task->unit].number);
            WORK_E = RotTransPers(&no_offset, &WORK_B, &WORK_C, &WORK_D);
            task->x = WORK_B;
            y = WORK_B >> 16;
            task->baseY = y;
            task->y = y - hitNumberBounces[task->bounce];
            if (task->x < 24) {
                task->x = 24;
            }
            if (task->x > 296) {
                task->x = 296;
            }
            if (task->y < 16) {
                task->y = 16;
            }
            if (task->y > 150) {
                task->y = 150;
            }
            DrawHitNumber(task->x, task->y, task->amount, hitNumberBounces[task->bounce++], task->kind);
            drawTasks[currentDrawTask].framesLeft--;
        }
        break;
    }
}

/*
 * @routine battle 800C2C1C DrawHitNumber
 * WHAT IT DOES: Draws the number of a hit, or one of three words in its place.
 * HOW: The digits go from right to left, 9 pixels each, with the middle at the task's place. The third word has two
 *      pieces, and then the case goes on and draws the number as well.
 * Entry: the place, which is taken from the task instead, the number, the jump, which is not used, the kind. Exit: nothing.
 */
void DrawHitNumber(s16 x, s16 y, s16 number, s16 bounce, s16 kind)
{
    HitNumber *task;
    s32 offset;
    s32 i;

    task = (HitNumber *)&drawTasks[currentDrawTask];
    WORK_C = GetHitNumberDigits(number, hitNumberDigits);
    switch (number) {
    case MISS:
        battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x - 12, task->y, 128, 136, 24, 11, kind);
        break;
    case SECOND_WORD:
        battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x - 16, task->y, 32, 224, 32, 10, kind);
        break;
    case LONG_WORD:
        battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x - 24, task->y, 32, 234, 32, 10, kind);
        battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x + 8, task->y, 32, 244, 18, 10, kind);
    default:
        offset = WORK_C * 4;
        if (kind & NUMBER_SMALL_WORD) {
            battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x + offset + 1, task->y + 6, 128, 147, 15, 5, kind);
        }
        for (i = 0; i < WORK_C; i++) {
            battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], task->x - 8 + offset, task->y, hitNumberDigits[3 - i], 136, 8, 11,
                                       kind);
            offset -= 9;
        }
        break;
    }
}

/*
 * @routine battle 800C2F20 GetHitNumberDigits
 * WHAT IT DOES: Takes a number apart into the places of its digits in the texture.
 * HOW: From the last digit to the first, 8 pixels each. Then the zeros in front are taken out.
 * Entry: the number, four digits. Exit: how many digits are left, 1 at least.
 */
u8 GetHitNumberDigits(s16 number, s16 *digits)
{
    s32 place;
    s16 digit;
    s32 i;

    for (i = 0; i < 4; i++) {
        place = 3 - i;
        digit = number % 10;
        number /= 10;
        digits[place] = (digit << 3) + EMPTY_DIGIT;
    }
    for (i = 0; i < 3; i++) {
        if (digits[i] == EMPTY_DIGIT) {
            digits[i] = 0;
        } else {
            return 4 - i;
        }
    }
    return 1;
}
