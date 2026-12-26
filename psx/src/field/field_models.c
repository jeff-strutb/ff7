/* The field's models: the player at the entry, turning, walking, jumping and climbing, and who is spoken to. */
#include "ff7.h"
#include "field_loop.h"

/* The buttons, after the player's own settings. */
#define KEY_TURN_LEFT 0x4
#define KEY_TURN_RIGHT 0x8
#define KEY_TALK 0x20
#define KEY_RUN 0x40
#define KEY_UP 0x1000
#define KEY_RIGHT 0x2000
#define KEY_DOWN 0x4000
#define KEY_LEFT 0x8000

/* What a jump loses in speed with every step, 20.12. */
#define JUMP_FALL -16000

extern FieldModelState field_models[];
extern FieldState field_state;
extern FieldTriggers *field_lines;
extern SVECTOR *ground_corners;
extern ModelEntry *model_entries;
extern ModelSet *model_set;
extern s16 player_model;
extern u8 watch_lines[];

s32 InterpolateLinear(s32 from, s32 to, s32 steps, s32 step);
s32 InterpolateSmooth(s32 from, s32 to, s32 steps, s32 step);
u8 GetFieldDirection(VECTOR *from, VECTOR *to, s32 *distance);
s32 AimFieldModelAtGoal(FieldModelState *model, s16 range);
void TriangleSide(VECTOR *way, SVECTOR *end, SVECTOR *start);
s32 TriangleHeight(VECTOR *edge, VECTOR *other, VECTOR *point, SVECTOR *corner);
s32 StepFieldModel(s16 who);
void ClearFieldLineFacing(void *lines);
void EncounterStep(void);
s32 SquareRoot0(s32 square);

/* The animations of the model that stands in the field as number who. */
#define ANIMATIONS(who) \
    ((Animation *)(model_set->models[model_entries[who].model].animationsAt + model_set->models[model_entries[who].model].data))

/*
 * @routine field 800A5FB4 PlacePlayerOnWalkmesh
 * WHAT IT DOES: Puts the player at the place he enters the field, and gives him his size and speed.
 * HOW: An entry without a place means the middle of the triangle, the mean of its corners. Else the height comes from
 *      the plane of the triangle. Sizes go by the field's scale.
 * Entry: the state's entry members. Exit: player_model, the player's model; its place, triangle, radius and speed.
 */
void PlacePlayerOnWalkmesh(void)
{
    VECTOR edge, other, point;
    s16 i;

    if (field_state.playerLocked == 0) {
        player_model = field_state.playerSlot;
        field_models[player_model].triangle = field_state.entryTriangle;
        if (field_state.entryX == 0x7FFF) {
            field_models[player_model].x = (ground_corners[field_models[player_model].triangle * 3].vx
                                        + ground_corners[field_models[player_model].triangle * 3 + 1].vx
                                        + ground_corners[field_models[player_model].triangle * 3 + 2].vx) / 3 << 12;
            field_models[player_model].y = (ground_corners[field_models[player_model].triangle * 3].vy
                                        + ground_corners[field_models[player_model].triangle * 3 + 1].vy
                                        + ground_corners[field_models[player_model].triangle * 3 + 2].vy) / 3 << 12;
            field_models[player_model].z = (ground_corners[field_models[player_model].triangle * 3].vz
                                        + ground_corners[field_models[player_model].triangle * 3 + 1].vz
                                        + ground_corners[field_models[player_model].triangle * 3 + 2].vz) / 3 << 12;
        } else {
            field_models[player_model].x = field_state.entryX << 12;
            field_models[player_model].y = field_state.entryY << 12;
            TriangleSide(&edge, &ground_corners[field_models[player_model].triangle * 3 + 1],
                          &ground_corners[field_models[player_model].triangle * 3]);
            TriangleSide(&other, &ground_corners[field_models[player_model].triangle * 3 + 2],
                          &ground_corners[field_models[player_model].triangle * 3 + 1]);
            point.vx = field_state.entryX;
            point.vy = field_state.entryY;
            field_models[player_model].z = TriangleHeight(&edge, &other, &point, &ground_corners[field_models[player_model].triangle * 3]) << 12;
        }
        field_models[player_model].solidRadius = field_state.scale * 17 >> 8;
        field_models[player_model].moveSpeed = field_state.scale * 0x400 >> 9;
        field_models[player_model].animSpeed = 16;
    }
    for (i = 0; i < field_state.modelCount; i++) {
        field_models[i].turnFromKeys = 0;
    }
}

/*
 * @routine field 800A635C TurnPlayerWalkByShoulderKeys
 * WHAT IT DOES: Turns the player's directions an eighth of a circle to one side while a shoulder button is held.
 * HOW: The direction is 256 to the turn; 32 or 224 is added to it later.
 * Entry: the buttons, which are not used; the player's model. Exit: the model's turn.
 */
void TurnPlayerWalkByShoulderKeys(s32 keys, s16 who)
{
    if (field_state.playerLocked == 0) {
        if (field_state.mappedKeysHeld & KEY_TURN_RIGHT) {
            field_models[who].turnFromKeys = 224;
        } else if (field_state.mappedKeysHeld & KEY_TURN_LEFT) {
            field_models[who].turnFromKeys = 32;
        } else {
            field_models[who].turnFromKeys = 0;
        }
    }
}

/*
 * @routine field 800A6418 AdvanceFieldModelAnim
 * WHAT IT DOES: Moves a model's animation on.
 * HOW: The player's starts again after its last frame, that of any other model stops there.
 * Entry: the model's number. Exit: its frame.
 */
void AdvanceFieldModelAnim(s32 who)
{
    Animation *animations;

    if (model_entries[who].model != 255) {
        animations = ANIMATIONS(who);
        if (field_state.animsStopped == 0) {
            field_models[who].animFrame += field_models[who].animSpeed;
            if (who == player_model && field_state.playerLocked == 0) {
                field_models[who].lastFrame = animations[field_models[who].anim].frameCount - 1;
                if (field_models[who].animFrame > field_models[who].lastFrame << 4) {
                    field_models[who].animFrame = 0;
                }
            } else if (field_models[who].animFrame > field_models[who].lastFrame << 4) {
                field_models[who].animFrame = field_models[who].lastFrame << 4;
            }
        }
    }
}

/*
 * @routine field 800A65A4 UpdateFieldModels
 * WHAT IT DOES: Moves every model of the field on by one picture.
 * HOW: Round after round over all models. Shows or hides them; goes on with turns and with shifts of the drawn model;
 *      lets the player walk as the buttons say, eight ways, four times as fast with the run button, and half as
 *      fast again while a movie is the background; then the models that scripts let walk, jump and climb. A jump is
 *      a throw: its first speed is chosen so that it ends at the goal. On a ladder that goes up and down, mode 4, or
 *      across, mode 5, the player moves by the buttons and the animation runs backward on the way back.
 * Entry: the buttons. Exit: the models' places, directions and frames.
 */
void UpdateFieldModels(s32 keys)
{
    VECTOR edge, other, point;
    Model *model;
    Animation *animations;
    s32 length;
    s32 moved;
    s16 i;

    for (i = 0; i < field_state.modelCount; i++) {
        if (model_entries[i].model != 255) {
            model = &model_set->models[model_entries[i].model];
            if (field_models[i].visible == 1) {
                model->on = 1;
            } else {
                model->on = 0;
            }
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        switch (field_models[i].turnMode) {
        case 0:
            break;
        case 1:
            field_models[i].direction = InterpolateLinear(field_models[i].turnFrom, field_models[i].turnTo, field_models[i].turnSteps, field_models[i].turnStep);
            if (field_models[i].turnStep == field_models[i].turnSteps) {
                field_models[i].turnMode = 3;
            } else {
                field_models[i].turnStep++;
            }
            break;
        case 2:
            field_models[i].direction = InterpolateSmooth(field_models[i].turnFrom, field_models[i].turnTo, field_models[i].turnSteps, field_models[i].turnStep);
            if (field_models[i].turnStep == field_models[i].turnSteps) {
                field_models[i].turnMode = 3;
            } else {
                field_models[i].turnStep++;
            }
            break;
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        switch (field_models[i].offsetMode) {
        case 0:
            break;
        case 1:
            field_models[i].offsetX = InterpolateLinear(field_models[i].offsetFromX, field_models[i].offsetToX, field_models[i].offsetSteps, field_models[i].offsetStep);
            field_models[i].offsetY = InterpolateLinear(field_models[i].offsetFromY, field_models[i].offsetToY, field_models[i].offsetSteps, field_models[i].offsetStep);
            field_models[i].offsetZ = InterpolateLinear(field_models[i].offsetFromZ, field_models[i].offsetToZ, field_models[i].offsetSteps, field_models[i].offsetStep);
            if (field_models[i].offsetStep == field_models[i].offsetSteps) {
                field_models[i].offsetMode = 3;
            } else {
                field_models[i].offsetStep += 1;
            }
            if (i == player_model) {
                ClearFieldLineFacing(watch_lines);
            }
            break;
        case 2:
            field_models[i].offsetX = InterpolateSmooth(field_models[i].offsetFromX, field_models[i].offsetToX, field_models[i].offsetSteps, field_models[i].offsetStep);
            field_models[i].offsetY = InterpolateSmooth(field_models[i].offsetFromY, field_models[i].offsetToY, field_models[i].offsetSteps, field_models[i].offsetStep);
            field_models[i].offsetZ = InterpolateSmooth(field_models[i].offsetFromZ, field_models[i].offsetToZ, field_models[i].offsetSteps, field_models[i].offsetStep);
            if (field_models[i].offsetStep == field_models[i].offsetSteps) {
                field_models[i].offsetMode = 3;
            } else {
                field_models[i].offsetStep += 1;
            }
            if (i == player_model) {
                ClearFieldLineFacing(watch_lines);
            }
            break;
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        if (field_models[i].moveMode == 0) {
            if (i == player_model) {
                if (field_state.playerLocked == 1) {
                    AdvanceFieldModelAnim(i);
                    continue;
                }
                TurnPlayerWalkByShoulderKeys(keys, i);
                field_models[player_model].anim = field_state.idleAnim;
                if (keys & KEY_RUN) {
                    if (field_state.backgroundMovie == 0) {
                        field_models[player_model].moveSpeed = field_state.scale << 12 >> 9;
                    } else {
                        field_models[player_model].moveSpeed = field_state.scale * 0x1800 >> 9;
                    }
                } else if (field_state.backgroundMovie == 0) {
                    field_models[player_model].moveSpeed = field_state.scale * 0x400 >> 9;
                } else {
                    field_models[player_model].moveSpeed = field_state.scale * 0xC00 >> 10;
                }
                if (keys & (KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT)) {
                    if (keys & KEY_UP) {
                        field_models[i].moveDirection = 0;
                        if (keys & KEY_LEFT) {
                            field_models[i].moveDirection = 32;
                        }
                        if (keys & KEY_RIGHT) {
                            field_models[i].moveDirection = 224;
                        }
                    } else if (keys & KEY_DOWN) {
                        field_models[i].moveDirection = 128;
                        if (keys & KEY_LEFT) {
                            field_models[i].moveDirection = 96;
                        }
                        if (keys & KEY_RIGHT) {
                            field_models[i].moveDirection = 160;
                        }
                    } else {
                        if (keys & KEY_RIGHT) {
                            field_models[i].moveDirection = 192;
                        }
                        if (keys & KEY_LEFT) {
                            field_models[i].moveDirection = 64;
                        }
                    }
                    field_models[i].moveDirection += field_lines->controlTurn + field_models[i].turnFromKeys;
                    moved = StepFieldModel(i);
                    if (field_models[i].keepsFacing == 0) {
                        field_models[i].direction = field_models[i].moveDirection;
                    }
                    if (field_state.request != 1 && moved == 1) {
                        EncounterStep();
                    }
                }
            }
            AdvanceFieldModelAnim(i);
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        if (field_models[i].moveMode == 1 && field_state.animsStopped != 1) {
            field_models[i].turnFromKeys = 0;
            if (AimFieldModelAtGoal(&field_models[i], field_models[i].moveRange) == 0) {
                field_models[i].moveState = 2;
            } else {
                field_models[i].moveState = 1;
                StepFieldModel(i);
                if (field_models[i].keepsFacing == 0) {
                    field_models[i].direction = field_models[i].moveDirection;
                }
            }
            AdvanceFieldModelAnim(i);
            if (i == player_model) {
                ClearFieldLineFacing(watch_lines);
            }
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        if (field_models[i].moveMode == 3) {
            if (field_models[i].moveState == 0) {
                field_models[i].turnFromKeys = 0;
                field_models[i].fromX = field_models[i].x;
                field_models[i].fromY = field_models[i].y;
                field_models[i].fromZ = field_models[i].z;
                TriangleSide(&edge, &ground_corners[field_models[i].goalTriangle * 3 + 1], &ground_corners[field_models[i].goalTriangle * 3]);
                TriangleSide(&other, &ground_corners[field_models[i].goalTriangle * 3 + 2], &ground_corners[field_models[i].goalTriangle * 3 + 1]);
                point.vx = field_models[i].goalX / 0x1000;
                point.vy = field_models[i].goalY / 0x1000;
                field_models[i].goalZ = TriangleHeight(&edge, &other, &point, &ground_corners[field_models[i].goalTriangle * 3]) << 12;
                field_models[i].jumpSpeed = (field_models[i].goalZ - field_models[i].fromZ) / field_models[i].moveSteps - field_models[i].moveSteps * JUMP_FALL / 2;
                field_models[i].moveStep = 0;
                field_models[i].moveState = 1;
            } else if (field_models[i].moveSteps == field_models[i].moveStep) {
                field_models[i].triangle = field_models[i].goalTriangle;
                field_models[i].moveState = 2;
            } else {
                field_models[i].moveStep++;
                field_models[i].x = InterpolateLinear(field_models[i].fromX, field_models[i].goalX, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].y = InterpolateLinear(field_models[i].fromY, field_models[i].goalY, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].z = field_models[i].jumpSpeed * field_models[i].moveStep
                                + field_models[i].moveStep * JUMP_FALL * field_models[i].moveStep / 2 + field_models[i].fromZ;
            }
            AdvanceFieldModelAnim(i);
            if (i == player_model) {
                ClearFieldLineFacing(watch_lines);
            }
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        if (field_models[i].moveMode == 4 && model_entries[i].model != 255) {
            animations = ANIMATIONS(i);
            if (field_models[i].moveState == 0) {
                field_models[i].turnFromKeys = 0;
                field_models[i].fromX = field_models[i].x;
                field_models[i].fromY = field_models[i].y;
                field_models[i].fromZ = field_models[i].z;
                edge.vx = (field_models[i].goalX - field_models[i].fromX) / 0x1000;
                edge.vy = (field_models[i].goalY - field_models[i].fromY) / 0x1000;
                edge.vz = (field_models[i].goalZ - field_models[i].fromZ) / 0x1000;
                length = SquareRoot0(edge.vx * edge.vx + edge.vy * edge.vy + edge.vz * edge.vz);
                field_models[i].moveSteps = length / 4;
                field_models[i].moveStep = 0;
                field_models[i].moveState = 1;
                field_models[i].lastFrame = animations[field_models[i].anim].frameCount - 1;
                if (i == player_model) {
                    ClearFieldLineFacing(watch_lines);
                }
            } else {
                if (i == player_model && field_state.playerLocked == 0) {
                    if (field_models[i].moveRange == 0) {
                        if (keys & KEY_UP) {
                            if (field_models[i].moveStep == 0) {
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep--;
                                field_models[i].animFrame -= field_models[i].animSpeed;
                                if (field_models[i].animFrame < 0) {
                                    field_models[i].animFrame = field_models[i].lastFrame << 4;
                                }
                            }
                        }
                        if (keys & KEY_DOWN) {
                            if (field_models[i].moveStep == field_models[i].moveSteps) {
                                field_models[i].triangle = field_models[i].goalTriangle;
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep++;
                                field_models[i].animFrame += field_models[i].animSpeed;
                                if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                                    field_models[i].animFrame = 0;
                                }
                            }
                        }
                    } else {
                        if (keys & KEY_DOWN) {
                            if (field_models[i].moveStep == 0) {
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep--;
                                field_models[i].animFrame -= field_models[i].animSpeed;
                                if (field_models[i].animFrame < 0) {
                                    field_models[i].animFrame = field_models[i].lastFrame << 4;
                                }
                            }
                        }
                        if (keys & KEY_UP) {
                            if (field_models[i].moveStep == field_models[i].moveSteps) {
                                field_models[i].triangle = field_models[i].goalTriangle;
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep++;
                                field_models[i].animFrame += field_models[i].animSpeed;
                                if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                                    field_models[i].animFrame = 0;
                                }
                            }
                        }
                    }
                } else {
                    if (field_models[i].moveStep == field_models[i].moveSteps) {
                        field_models[i].triangle = field_models[i].goalTriangle;
                        field_models[i].moveState = 2;
                    } else {
                        field_models[i].moveStep++;
                        field_models[i].animFrame += field_models[i].animSpeed;
                        if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                            field_models[i].animFrame = 0;
                        }
                    }
                }
                field_models[i].x = InterpolateLinear(field_models[i].fromX, field_models[i].goalX, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].y = InterpolateLinear(field_models[i].fromY, field_models[i].goalY, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].z = InterpolateLinear(field_models[i].fromZ, field_models[i].goalZ, field_models[i].moveSteps, field_models[i].moveStep);
            }
        }
    }
    for (i = 0; i < field_state.modelCount; i++) {
        if (field_models[i].moveMode == 5 && model_entries[i].model != 255) {
            animations = ANIMATIONS(i);
            if (field_models[i].moveState == 0) {
                field_models[i].turnFromKeys = 0;
                field_models[i].fromX = field_models[i].x;
                field_models[i].fromY = field_models[i].y;
                field_models[i].fromZ = field_models[i].z;
                edge.vx = (field_models[i].goalX - field_models[i].fromX) / 0x1000;
                edge.vy = (field_models[i].goalY - field_models[i].fromY) / 0x1000;
                edge.vz = (field_models[i].goalZ - field_models[i].fromZ) / 0x1000;
                length = SquareRoot0(edge.vx * edge.vx + edge.vy * edge.vy + edge.vz * edge.vz);
                field_models[i].moveSteps = length / 4;
                field_models[i].moveStep = 0;
                field_models[i].moveState = 1;
                field_models[i].lastFrame = animations[field_models[i].anim].frameCount - 1;
                if (i == player_model) {
                    ClearFieldLineFacing(watch_lines);
                }
            } else {
                if (i == player_model && field_state.playerLocked == 0) {
                    if (field_models[i].moveRange == 0) {
                        if (keys & KEY_LEFT) {
                            if (field_models[i].moveStep == 0) {
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep--;
                                field_models[i].animFrame -= field_models[i].animSpeed;
                                if (field_models[i].animFrame < 0) {
                                    field_models[i].animFrame = field_models[i].lastFrame << 4;
                                }
                            }
                        }
                        if (keys & KEY_RIGHT) {
                            if (field_models[i].moveStep == field_models[i].moveSteps) {
                                field_models[i].triangle = field_models[i].goalTriangle;
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep++;
                                field_models[i].animFrame += field_models[i].animSpeed;
                                if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                                    field_models[i].animFrame = 0;
                                }
                            }
                        }
                    } else {
                        if (keys & KEY_RIGHT) {
                            if (field_models[i].moveStep == 0) {
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep--;
                                field_models[i].animFrame -= field_models[i].animSpeed;
                                if (field_models[i].animFrame < 0) {
                                    field_models[i].animFrame = field_models[i].lastFrame << 4;
                                }
                            }
                        }
                        if (keys & KEY_LEFT) {
                            if (field_models[i].moveStep == field_models[i].moveSteps) {
                                field_models[i].triangle = field_models[i].goalTriangle;
                                field_models[i].moveState = 2;
                            } else {
                                field_models[i].moveStep++;
                                field_models[i].animFrame += field_models[i].animSpeed;
                                if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                                    field_models[i].animFrame = 0;
                                }
                            }
                        }
                    }
                } else {
                    if (field_models[i].moveStep == field_models[i].moveSteps) {
                        field_models[i].triangle = field_models[i].goalTriangle;
                        field_models[i].moveState = 2;
                    } else {
                        field_models[i].moveStep++;
                        field_models[i].animFrame += field_models[i].animSpeed;
                        if (field_models[i].animFrame > field_models[i].lastFrame << 4) {
                            field_models[i].animFrame = 0;
                        }
                    }
                }
                field_models[i].x = InterpolateLinear(field_models[i].fromX, field_models[i].goalX, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].y = InterpolateLinear(field_models[i].fromY, field_models[i].goalY, field_models[i].moveSteps, field_models[i].moveStep);
                field_models[i].z = InterpolateLinear(field_models[i].fromZ, field_models[i].goalZ, field_models[i].moveSteps, field_models[i].moveStep);
            }
        }
    }
}

/*
 * @routine field 800A82A0 TakeFieldExit
 * WHAT IT DOES: Asks for the field that an exit leads to.
 * HOW: Copies where the player comes in there.
 * Entry: the exit. Exit: the state's request is 1.
 */
void TakeFieldExit(Gateway *gateway)
{
    field_state.request = 1;
    field_state.requestValue = gateway->field;
    field_state.entryX = gateway->toX;
    field_state.entryY = gateway->toY;
    field_state.entryTriangle = gateway->toTriangle;
    field_state.entryDirection = gateway->toDirection;
}

/*
 * @routine field 800A8304 CheckTalkToModel
 * WHAT IT DOES: Finds the model the player speaks to when the button is pressed.
 * HOW: The one he looks at most nearly counts, less than 64 steps of 256 to either side. It must be able to speak,
 *      stand less than 256 higher or lower, and be nearer than its talk radius and the player's radius together.
 * Entry: the state's buttons. Exit: that model's talked is 1. It is declared to give a value and sets none.
 */
s32 CheckTalkToModel(void)
{
    VECTOR player, model;
    s16 angles[16];
    s32 distance;
    s32 i;
    s16 who;
    s16 nearest;

    if ((field_state.mappedKeysHeld & KEY_TALK) && !(field_state.mappedKeysHeldBefore & KEY_TALK)) {
        player.vx = field_models[player_model].x >> 12;
        player.vy = field_models[player_model].y >> 12;
        player.vz = field_models[player_model].z >> 12;
        for (i = 0; i < field_state.modelCount; i++) {
            angles[i] = 256;
            if (i != player_model && field_models[i].talkOff == 0) {
                model.vx = field_models[i].x >> 12;
                model.vy = field_models[i].y >> 12;
                model.vz = field_models[i].z >> 12;
                if (player.vx == model.vx && player.vy == model.vy) {
                    continue;
                }
                if (player.vz - model.vz > -256 && player.vz - model.vz < 256) {
                    angles[i] = (field_models[player_model].direction - GetFieldDirection(&player, &model, &distance)) & 0xFF;
                    if (angles[i] > 128) {
                        angles[i] = 256 - angles[i];
                    }
                    if (distance >= field_models[i].talkRadius + field_models[player_model].solidRadius) {
                        angles[i] = 256;
                    }
                }
            }
        }
        who = player_model;
        nearest = 64;
        for (i = 0; i < field_state.modelCount; i++) {
            if (angles[i] < nearest) {
                nearest = angles[i];
                who = i;
            }
        }
        if (who != player_model && nearest != 64) {
            field_models[who].talked = 1;
        }
    }
}
