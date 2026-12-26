#include "game.h"

/* WHAT IT DOES: Takes memory for the four lists of vectors that belong to the movement on the
 *      walkmesh.
 * HOW: Each list has room for 10 vectors of 16 bytes. Whether the memory was given is not
 *      looked at.
 * Entry: nothing.
 * Exit: moveVectorsOne to moveVectorsFour are set. */
/* @implements 0x00633930 ff7 AllocFieldMoveVectors */
void AllocFieldMoveVectors(void)
{
    moveVectorsOne = AllocateMemory(160, "C:\\FF7\\field\\src\\ad_human.CPP", 47);
    moveVectorsTwo = AllocateMemory(160, "C:\\FF7\\field\\src\\ad_human.CPP", 48);
    moveVectorsThree = AllocateMemory(160, "C:\\FF7\\field\\src\\ad_human.CPP", 49);
    moveVectorsFour = AllocateMemory(160, "C:\\FF7\\field\\src\\ad_human.CPP", 50);
}

/* WHAT IT DOES: Gives the four lists of movement vectors back.
 * HOW: Each list that is there is freed and its address is set to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00633999 ff7 FreeFieldMoveVectors */
void FreeFieldMoveVectors(void)
{
    if (moveVectorsOne) {
        FreeMemory((int)moveVectorsOne, "C:\\FF7\\field\\src\\ad_human.CPP", 57);
        moveVectorsOne = 0;
    }
    if (moveVectorsTwo) {
        FreeMemory((int)moveVectorsTwo, "C:\\FF7\\field\\src\\ad_human.CPP", 62);
        moveVectorsTwo = 0;
    }
    if (moveVectorsThree) {
        FreeMemory((int)moveVectorsThree, "C:\\FF7\\field\\src\\ad_human.CPP", 67);
        moveVectorsThree = 0;
    }
    if (moveVectorsFour) {
        FreeMemory((int)moveVectorsFour, "C:\\FF7\\field\\src\\ad_human.CPP", 72);
        moveVectorsFour = 0;
    }
}

/* WHAT IT DOES: Sets the four lists of movement vectors to 0. Nothing is known to call it.
 * HOW: Clears the first three numbers of each of the 10 vectors in every list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00633A40 ff7 ClearFieldMoveVectors */
void ClearFieldMoveVectors(void)
{
    u16 vector;

    for (vector = 0; vector < 10; vector++) {
        *(int *)((char *)moveVectorsFour + vector * 16) = 0;
        *(int *)((char *)moveVectorsFour + vector * 16 + 4) = 0;
        *(int *)((char *)moveVectorsFour + vector * 16 + 8) = 0;
        *(int *)((char *)moveVectorsOne + vector * 16) = 0;
        *(int *)((char *)moveVectorsOne + vector * 16 + 4) = 0;
        *(int *)((char *)moveVectorsOne + vector * 16 + 8) = 0;
        *(int *)((char *)moveVectorsTwo + vector * 16) = 0;
        *(int *)((char *)moveVectorsTwo + vector * 16 + 4) = 0;
        *(int *)((char *)moveVectorsTwo + vector * 16 + 8) = 0;
        *(int *)((char *)moveVectorsThree + vector * 16) = 0;
        *(int *)((char *)moveVectorsThree + vector * 16 + 4) = 0;
        *(int *)((char *)moveVectorsThree + vector * 16 + 8) = 0;
    }
}

/* WHAT IT DOES: Prepares the walkmesh of a field that was just entered and puts the player's
 *      model at the place of entry.
 * HOW: Finds the triangles, 24 bytes each, behind the count at the start of the section, and
 *      the list of neighbours behind the triangles. When the player is not locked his model
 *      gets the triangle of the entry. An entryX of 0x7FFF means that no place was given, and
 *      the middle of the triangle is taken; otherwise the entry point is used and its height is
 *      worked out from the triangle. The model's size, walking speed (scale * 1024 / 512) and
 *      animation speed (16) are set, and every model's walk turn is cleared.
 * Entry: nothing.
 * Exit: walkTriangles and walkNeighbours point into the walkmesh section; the state of the
 *        player's model is filled. */
/* @implements 0x00633B9F ff7 PlacePlayerOnWalkmesh */
void PlacePlayerOnWalkmesh(void)
{
    s16 iHere;
    int ownTriangleCount;
    int edgeTwoNow[4];
    int edgeOne[4];
    int groundX;
    int theGroundY;
    int unused[2];

    ownTriangleCount = *walkmeshSection;
    walkTriangles = (void *)((int)walkmeshSection + 4);
    walkNeighbours = (s16 *)((int)walkmeshSection + ownTriangleCount * 24 + 4);
    if (!playerLocked) {
        playerModelSlot = playerModel;
        fieldModelStates[playerModelSlot].triangle = entryTriangle;
        if (entryX == 0x7fff) {
            fieldModelStates[playerModelSlot].x = (*(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 8) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 16)) / 3 << 12;
            fieldModelStates[playerModelSlot].y = (*(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 2) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 10) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 18)) / 3 << 12;
            fieldModelStates[playerModelSlot].z = (*(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 4) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 12) + *(s16 *)((char *)walkTriangles + (fieldModelStates[playerModelSlot].triangle * 3) * 8 + 20)) / 3 << 12;
        } else {
            fieldModelStates[playerModelSlot].x = entryX << 12;
            fieldModelStates[playerModelSlot].y = entryY << 12;
            SubtractFieldVertices((FieldVector *)edgeOne, (PsxShortVector *)((int)walkTriangles + fieldModelStates[playerModelSlot].triangle * 3 * 8 + 8), (PsxShortVector *)((int)walkTriangles + fieldModelStates[playerModelSlot].triangle * 3 * 8));
            SubtractFieldVertices((FieldVector *)edgeTwoNow, (PsxShortVector *)((int)walkTriangles + fieldModelStates[playerModelSlot].triangle * 3 * 8 + 16), (PsxShortVector *)((int)walkTriangles + fieldModelStates[playerModelSlot].triangle * 3 * 8 + 8));
            groundX = entryX;
            theGroundY = entryY;
            fieldModelStates[playerModelSlot].z = GetHeightOnTriangle((FieldVector *)edgeOne, (FieldVector *)edgeTwoNow, (GroundPoint *)&groundX, (PsxShortVector *)((int)walkTriangles + fieldModelStates[playerModelSlot].triangle * 3 * 8)) << 12;
        }
        fieldModelStates[playerModelSlot].solidRadius = fieldScale * 34 >> 9;
        fieldModelStates[playerModelSlot].moveSpeed = fieldScale * 0x400 >> 9;
        fieldModelStates[playerModelSlot].animSpeed = 16;
    }
    for (iHere = 0; iHere < fieldModelCount; iHere++) {
        fieldModelStates[iHere].walkTurn = 0;
    }
}

/* WHAT IT DOES: Reads the number of triangles and does nothing with it. Nothing is known to
 *      call it.
 * HOW: Takes the number at the start of the walkmesh section into a variable that nothing uses.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00633FA2 ff7 ReadTriangleCountStub */
void ReadTriangleCountStub(void)
{
    int triangleCount;

    triangleCount = *(int *)walkmeshSection;
}

/* WHAT IT DOES: Does nothing. Nothing is known to call it.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00633FB4 ff7 FieldMoveStub */
void FieldMoveStub(void)
{
}

/* WHAT IT DOES: Lets the player walk aslant while a shoulder button is held.
 * HOW: Button bit 8 turns the walk by 224 units (an eighth of a turn back), bit 4 by 32 units
 *      (an eighth of a turn on), of 256 a turn; without either the turn is 0. It happens only
 *      while the player is not locked. The buttons that are given are not looked at; the ones
 *      that are down are read from the field's own buttons.
 * Entry: the buttons, the player's model.
 * Exit: walkTurn of the model is set. */
/* @implements 0x00633FB9 ff7 TurnPlayerWalkByShoulderKeys */
void TurnPlayerWalkByShoulderKeys(int keys, s16 model)
{
    if (!playerLocked) {
        if (fieldKeysHeld & 8) {
            fieldModelStates[model].walkTurn = 224;
        } else if (fieldKeysHeld & 4) {
            fieldModelStates[model].walkTurn = 32;
        } else {
            fieldModelStates[model].walkTurn = 0;
        }
    }
}

/* WHAT IT DOES: Moves the animation of one field model on by a frame.
 * HOW: When the wanted animation is not the one that is set, it is set and its last frame is
 *      looked up. Then the speed is added to the frame, unless all models stand still or the
 *      model is the one that waits while a slow frame is caught up. The player's animation
 *      starts again after its last frame; the animation of any other model stays on its last
 *      frame.
 * Entry: model.
 * Exit: nothing. */
/* @implements 0x00634019 ff7 AdvanceFieldModelAnim */
void AdvanceFieldModelAnim(s16 model)
{
    GraphicsState *graphicsState;

    if (fieldModelStates[model].anim != fieldModels[model].anim) {
        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + model * 400), fieldModelStates[model].anim);
        fieldModelStates[model].animFrame = 0;
    }
    if (!modelsStandStill) {
        graphicsState = GetGraphicsState();
        if (noCatchUpModel == -1) {
            fieldModelStates[model].animFrame += fieldModelStates[model].animSpeed;
        } else if (fieldFrameLate) {
            if (model != noCatchUpModel) {
                fieldModelStates[model].animFrame += fieldModelStates[model].animSpeed;
            }
        } else {
            fieldModelStates[model].animFrame += fieldModelStates[model].animSpeed;
        }
        if (model == playerModelSlot && !playerLocked) {
            fieldModelStates[model].lastFrame = fieldModels[model].scene->frameCount - 1;
            if (fieldModelStates[model].animFrame > fieldModelStates[model].lastFrame * 16) {
                fieldModelStates[model].animFrame = 0;
            }
        } else if (fieldModelStates[model].animFrame > fieldModelStates[model].lastFrame * 16) {
            fieldModelStates[model].animFrame = fieldModelStates[model].lastFrame * 16;
        }
    }
}

/* WHAT IT DOES: Moves every model of the field on by one frame: turns, shifts, the player's
 *      walk from the buttons, scripted walks, jumps and ladders.
 * HOW: First it marks which models are shown. Turns and shifts that are running go on, evenly
 *      or smoothly, and get state 3 when they are done. The player's model takes one of eight
 *      directions from the direction buttons, plus the direction that the field gives to the up
 *      button and the turn by the shoulder buttons; with the run button it moves at scale *
 *      4096 / 512, else at 1024 parts, and other speeds count while a movie plays as the
 *      background. A step that was made counts for the battles. Then the scripted ways of
 *      moving are done: 1 walks to a goal; 3 jumps, with a fall that grows with the square of
 *      the time; 4 and 5 are ladders, climbed with up and down or with left and right by the
 *      player and without any button by another model. A ladder has a step for every 4 units of
 *      its length.
 * Entry: the buttons that are down.
 * Exit: the states of all models are changed. */
/* @implements 0x00634236 ff7 UpdateFieldModels */
void UpdateFieldModels(int keys)
{
    int theDistance;
    s16 theModel;
    int edgeTwoHeld[4];
    int edgeOne;
    int deltaYNow;
    int deltaZNow;
    int notUsed;
    int ownGoalX;
    int ownGoalY;
    int unused[2];
    int moved;

    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (*(s8 *)&fieldModelStates[theModel].visible == 1) {
            fieldModels[theModel].shown = 1;
        } else {
            fieldModels[theModel].shown = 0;
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        switch (fieldModelStates[theModel].turnMode) {
        case 0:
            break;
        case 1:
            fieldModelStates[theModel].direction = InterpolateLinear(fieldModelStates[theModel].turnFrom, fieldModelStates[theModel].turnTo, fieldModelStates[theModel].turnSteps, fieldModelStates[theModel].turnStep) & 0xff;
            if (fieldModelStates[theModel].turnStep == fieldModelStates[theModel].turnSteps) {
                fieldModelStates[theModel].turnMode = 3;
            } else {
                fieldModelStates[theModel].turnStep++;
            }
            break;
        case 2:
            fieldModelStates[theModel].direction = InterpolateSmooth(fieldModelStates[theModel].turnFrom, fieldModelStates[theModel].turnTo, fieldModelStates[theModel].turnSteps, fieldModelStates[theModel].turnStep) & 0xff;
            if (fieldModelStates[theModel].turnStep == fieldModelStates[theModel].turnSteps) {
                fieldModelStates[theModel].turnMode = 3;
            } else {
                fieldModelStates[theModel].turnStep++;
            }
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        switch (fieldModelStates[theModel].offsetMode) {
        case 0:
            break;
        case 1:
            fieldModelStates[theModel].offsetX = InterpolateLinear(fieldModelStates[theModel].offsetFromX, fieldModelStates[theModel].offsetToX, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            fieldModelStates[theModel].offsetY = InterpolateLinear(fieldModelStates[theModel].offsetFromY, fieldModelStates[theModel].offsetToY, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            fieldModelStates[theModel].offsetZ = InterpolateLinear(fieldModelStates[theModel].offsetFromZ, fieldModelStates[theModel].offsetToZ, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            if (fieldModelStates[theModel].offsetStep == fieldModelStates[theModel].offsetSteps) {
                fieldModelStates[theModel].offsetMode = 3;
            } else {
                fieldModelStates[theModel].offsetStep++;
            }
            if (theModel == playerModelSlot) {
                ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
            }
            break;
        case 2:
            fieldModelStates[theModel].offsetX = InterpolateSmooth(fieldModelStates[theModel].offsetFromX, fieldModelStates[theModel].offsetToX, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            fieldModelStates[theModel].offsetY = InterpolateSmooth(fieldModelStates[theModel].offsetFromY, fieldModelStates[theModel].offsetToY, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            fieldModelStates[theModel].offsetZ = InterpolateSmooth(fieldModelStates[theModel].offsetFromZ, fieldModelStates[theModel].offsetToZ, fieldModelStates[theModel].offsetSteps, fieldModelStates[theModel].offsetStep);
            if (fieldModelStates[theModel].offsetStep == fieldModelStates[theModel].offsetSteps) {
                fieldModelStates[theModel].offsetMode = 3;
            } else {
                fieldModelStates[theModel].offsetStep++;
            }
            if (theModel == playerModelSlot) {
                ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
            }
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (!fieldModelStates[theModel].moveMode) {
            if (theModel == playerModelSlot) {
                if (playerLocked == 1) {
                    AdvanceFieldModelAnim(theModel);
                    continue;
                }
                fieldModelStates[playerModelSlot].anim = playerIdleAnim;
                TurnPlayerWalkByShoulderKeys(keys, playerModelSlot);
                if (keys & 0x40) {
                    if (!backgroundMovie) {
                        fieldModelStates[playerModelSlot].moveSpeed = fieldScale << 12 >> 9;
                    } else {
                        fieldModelStates[playerModelSlot].moveSpeed = fieldScale * 0x1800 >> 9;
                    }
                } else if (!backgroundMovie) {
                    fieldModelStates[playerModelSlot].moveSpeed = fieldScale * 0x400 >> 9;
                } else {
                    fieldModelStates[playerModelSlot].moveSpeed = fieldScale * 0xc00 >> 10;
                }
                if (keys & 0xf000) {
                    if (keys & 0x1000) {
                        fieldModelStates[theModel].moveDirection = 0;
                        if (keys & 0x8000) {
                            fieldModelStates[theModel].moveDirection = 32;
                        }
                        if (keys & 0x2000) {
                            fieldModelStates[theModel].moveDirection = 224;
                        }
                    } else if (keys & 0x4000) {
                        fieldModelStates[theModel].moveDirection = 128;
                        if (keys & 0x8000) {
                            fieldModelStates[theModel].moveDirection = 96;
                        }
                        if (keys & 0x2000) {
                            fieldModelStates[theModel].moveDirection = 160;
                        }
                    } else {
                        if (keys & 0x2000) {
                            fieldModelStates[theModel].moveDirection = 192;
                        }
                        if (keys & 0x8000) {
                            fieldModelStates[theModel].moveDirection = 64;
                        }
                    }
                    fieldModelStates[theModel].moveDirection += fieldTriggers->controlDirection + fieldModelStates[theModel].walkTurn;
                    moved = StepFieldModel(theModel);
                    if (!fieldModelStates[theModel].keepsFacing) {
                        fieldModelStates[theModel].direction = fieldModelStates[theModel].moveDirection;
                    }
                    if (fieldRequest != 1 && moved == 1) {
                        CountEncounterStep();
                    }
                }
            }
            AdvanceFieldModelAnim(theModel);
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (fieldModelStates[theModel].moveMode == 1) {
            if (modelsStandStill == 1) {
                continue;
            }
            fieldModelStates[theModel].walkTurn = 0;
            moved = AimFieldModelAtGoal(&fieldModelStates[theModel], fieldModelStates[theModel].moveRange);
            if (!moved) {
                fieldModelStates[theModel].moveState = 2;
            } else {
                fieldModelStates[theModel].moveState = 1;
                StepFieldModel(theModel);
                if (!fieldModelStates[theModel].keepsFacing) {
                    fieldModelStates[theModel].direction = fieldModelStates[theModel].moveDirection;
                }
            }
            AdvanceFieldModelAnim(theModel);
            if (theModel == playerModelSlot) {
                ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
            }
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (fieldModelStates[theModel].moveMode == 3) {
            if (!fieldModelStates[theModel].moveState) {
                fieldModelStates[theModel].walkTurn = 0;
                fieldModelStates[theModel].moveFromX = fieldModelStates[theModel].x;
                fieldModelStates[theModel].moveFromY = fieldModelStates[theModel].y;
                fieldModelStates[theModel].moveFromZ = fieldModelStates[theModel].z;
                SubtractFieldVertices((FieldVector *)&edgeOne, (PsxShortVector *)(fieldModelStates[theModel].goalTriangle * 3 * 8 + (int)walkTriangles + 8), (PsxShortVector *)(fieldModelStates[theModel].goalTriangle * 3 * 8 + (int)walkTriangles));
                SubtractFieldVertices((FieldVector *)edgeTwoHeld, (PsxShortVector *)(fieldModelStates[theModel].goalTriangle * 3 * 8 + (int)walkTriangles + 16), (PsxShortVector *)(fieldModelStates[theModel].goalTriangle * 3 * 8 + (int)walkTriangles + 8));
                ownGoalX = fieldModelStates[theModel].goalX / 0x1000;
                ownGoalY = fieldModelStates[theModel].goalY / 0x1000;
                fieldModelStates[theModel].goalZ = GetHeightOnTriangle((FieldVector *)&edgeOne, (FieldVector *)edgeTwoHeld, (GroundPoint *)&ownGoalX, (PsxShortVector *)(fieldModelStates[theModel].goalTriangle * 3 * 8 + (int)walkTriangles)) << 12;
                fieldModelStates[theModel].jumpSpeed = (fieldModelStates[theModel].goalZ - fieldModelStates[theModel].moveFromZ) / fieldModelStates[theModel].moveSteps - fieldModelStates[theModel].moveSteps * -0x3e80 / 2;
                fieldModelStates[theModel].moveStep = 0;
                fieldModelStates[theModel].moveState = 1;
            } else if (fieldModelStates[theModel].moveSteps == fieldModelStates[theModel].moveStep) {
                fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                fieldModelStates[theModel].moveState = 2;
            } else {
                fieldModelStates[theModel].moveStep++;
                fieldModelStates[theModel].x = InterpolateLinear(fieldModelStates[theModel].moveFromX, fieldModelStates[theModel].goalX, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].y = InterpolateLinear(fieldModelStates[theModel].moveFromY, fieldModelStates[theModel].goalY, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].z = fieldModelStates[theModel].jumpSpeed * fieldModelStates[theModel].moveStep + fieldModelStates[theModel].moveStep * -0x3e80 * fieldModelStates[theModel].moveStep / 2 + fieldModelStates[theModel].moveFromZ;
            }
            AdvanceFieldModelAnim(theModel);
            if (theModel == playerModelSlot) {
                ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
            }
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (fieldModelStates[theModel].moveMode == 4) {
            if (!fieldModelStates[theModel].moveState) {
                fieldModelStates[theModel].walkTurn = 0;
                fieldModelStates[theModel].moveFromX = fieldModelStates[theModel].x;
                fieldModelStates[theModel].moveFromY = fieldModelStates[theModel].y;
                fieldModelStates[theModel].moveFromZ = fieldModelStates[theModel].z;
                edgeOne = (fieldModelStates[theModel].goalX - fieldModelStates[theModel].moveFromX) / 0x1000;
                deltaYNow = (fieldModelStates[theModel].goalY - fieldModelStates[theModel].moveFromY) / 0x1000;
                deltaZNow = (fieldModelStates[theModel].goalZ - fieldModelStates[theModel].moveFromZ) / 0x1000;
                theDistance = PsxSquareRoot0(edgeOne * edgeOne + deltaYNow * deltaYNow + deltaZNow * deltaZNow);
                fieldModelStates[theModel].moveSteps = theDistance / 4;
                fieldModelStates[theModel].moveStep = 0;
                fieldModelStates[theModel].moveState = 1;
                SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + theModel * 400), fieldModelStates[theModel].anim);
                fieldModelStates[theModel].lastFrame = fieldModels[theModel].scene->frameCount - 1;
                fieldModelStates[theModel].animFrame = 0;
                if (theModel == playerModelSlot) {
                    ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
                }
            } else {
                if (theModel == playerModelSlot && !playerLocked) {
                    if (!fieldModelStates[theModel].moveRange) {
                        if (keys & 0x1000) {
                            if (!fieldModelStates[theModel].moveStep) {
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep--;
                                fieldModelStates[theModel].animFrame -= fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame < 0) {
                                    fieldModelStates[theModel].animFrame = fieldModelStates[theModel].lastFrame * 16;
                                }
                            }
                        }
                        if (keys & 0x4000) {
                            if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                                fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep++;
                                fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                                    fieldModelStates[theModel].animFrame = 0;
                                }
                            }
                        }
                    } else {
                        if (keys & 0x4000) {
                            if (!fieldModelStates[theModel].moveStep) {
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep--;
                                fieldModelStates[theModel].animFrame -= fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame < 0) {
                                    fieldModelStates[theModel].animFrame = fieldModelStates[theModel].lastFrame * 16;
                                }
                            }
                        }
                        if (keys & 0x1000) {
                            if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                                fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep++;
                                fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                                    fieldModelStates[theModel].animFrame = 0;
                                }
                            }
                        }
                    }
                } else if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                    fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                    fieldModelStates[theModel].moveState = 2;
                } else {
                    fieldModelStates[theModel].moveStep++;
                    fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                    if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                        fieldModelStates[theModel].animFrame = 0;
                    }
                }
                fieldModelStates[theModel].x = InterpolateLinear(fieldModelStates[theModel].moveFromX, fieldModelStates[theModel].goalX, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].y = InterpolateLinear(fieldModelStates[theModel].moveFromY, fieldModelStates[theModel].goalY, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].z = InterpolateLinear(fieldModelStates[theModel].moveFromZ, fieldModelStates[theModel].goalZ, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
            }
        }
    }
    for (theModel = 0; theModel < fieldModelCount; theModel++) {
        if (fieldModelStates[theModel].moveMode == 5) {
            if (!fieldModelStates[theModel].moveState) {
                fieldModelStates[theModel].walkTurn = 0;
                fieldModelStates[theModel].moveFromX = fieldModelStates[theModel].x;
                fieldModelStates[theModel].moveFromY = fieldModelStates[theModel].y;
                fieldModelStates[theModel].moveFromZ = fieldModelStates[theModel].z;
                edgeOne = (fieldModelStates[theModel].goalX - fieldModelStates[theModel].moveFromX) / 0x1000;
                deltaYNow = (fieldModelStates[theModel].goalY - fieldModelStates[theModel].moveFromY) / 0x1000;
                deltaZNow = (fieldModelStates[theModel].goalZ - fieldModelStates[theModel].moveFromZ) / 0x1000;
                theDistance = PsxSquareRoot0(edgeOne * edgeOne + deltaYNow * deltaYNow + deltaZNow * deltaZNow);
                fieldModelStates[theModel].moveSteps = theDistance / 4;
                fieldModelStates[theModel].moveStep = 0;
                fieldModelStates[theModel].moveState = 1;
                SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + theModel * 400), fieldModelStates[theModel].anim);
                fieldModelStates[theModel].lastFrame = fieldModels[theModel].scene->frameCount - 1;
                fieldModelStates[theModel].animFrame = 0;
                if (theModel == playerModelSlot) {
                    ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
                }
            } else {
                if (theModel == playerModelSlot && !playerLocked) {
                    if (!fieldModelStates[theModel].moveRange) {
                        if (keys & 0x8000) {
                            if (!fieldModelStates[theModel].moveStep) {
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep--;
                                fieldModelStates[theModel].animFrame -= fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame < 0) {
                                    fieldModelStates[theModel].animFrame = fieldModelStates[theModel].lastFrame * 16;
                                }
                            }
                        }
                        if (keys & 0x2000) {
                            if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                                fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep++;
                                fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                                    fieldModelStates[theModel].animFrame = 0;
                                }
                            }
                        }
                    } else {
                        if (keys & 0x2000) {
                            if (!fieldModelStates[theModel].moveStep) {
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep--;
                                fieldModelStates[theModel].animFrame -= fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame < 0) {
                                    fieldModelStates[theModel].animFrame = fieldModelStates[theModel].lastFrame * 16;
                                }
                            }
                        }
                        if (keys & 0x8000) {
                            if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                                fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                                fieldModelStates[theModel].moveState = 2;
                            } else {
                                fieldModelStates[theModel].moveStep++;
                                fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                                if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                                    fieldModelStates[theModel].animFrame = 0;
                                }
                            }
                        }
                    }
                } else if (fieldModelStates[theModel].moveStep == fieldModelStates[theModel].moveSteps) {
                    fieldModelStates[theModel].triangle = fieldModelStates[theModel].goalTriangle;
                    fieldModelStates[theModel].moveState = 2;
                } else {
                    fieldModelStates[theModel].moveStep++;
                    fieldModelStates[theModel].animFrame += fieldModelStates[theModel].animSpeed;
                    if (fieldModelStates[theModel].animFrame > fieldModelStates[theModel].lastFrame * 16) {
                        fieldModelStates[theModel].animFrame = 0;
                    }
                }
                fieldModelStates[theModel].x = InterpolateLinear(fieldModelStates[theModel].moveFromX, fieldModelStates[theModel].goalX, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].y = InterpolateLinear(fieldModelStates[theModel].moveFromY, fieldModelStates[theModel].goalY, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
                fieldModelStates[theModel].z = InterpolateLinear(fieldModelStates[theModel].moveFromZ, fieldModelStates[theModel].goalZ, fieldModelStates[theModel].moveSteps, fieldModelStates[theModel].moveStep);
            }
        }
    }
}

/* WHAT IT DOES: Asks the program to go to the field that an exit leads to.
 * HOW: Copies the exit's target field, and the place, triangle and direction where the player
 *      comes in.
 * Entry: the exit that the player crossed.
 * Exit: fieldRequest is 1, the entry values are set. */
/* @implements 0x006361A3 ff7 TakeFieldExit */
void TakeFieldExit(FieldGateway *exit)
{
    fieldRequest = 1;
    fieldRequestValue = exit->targetField;
    entryX = exit->entryX;
    entryY = exit->entryY;
    entryTriangle = exit->entryTriangle;
    entryDirection = exit->entryDirection;
}

/* WHAT IT DOES: Finds the model that the player speaks to and marks it, so that its talk script
 *      starts.
 * HOW: Works only when the talk button was just pressed. Every other model that can be spoken
 *      to and whose height differs by less than 256 gets an angle: how far the player must turn
 *      to look at it, or 256 when it is farther away than its talk distance plus the size of
 *      the player. The model with the smallest angle under 64, a quarter turn to either side,
 *      is taken.
 * Entry: nothing.
 * Exit: talkedTo of the chosen model is 1. */
/* @implements 0x006361F4 ff7 CheckTalkToModel */
void CheckTalkToModel(void)
{
    s16 thisBestModel;
    int oneModel;
    s16 thisAngles[16];
    int theModelX;
    int modelYWord;
    int modelZCur;
    int notUsed;
    int distanceVar;
    int playerX;
    int thePlayerY;
    int thisPlayerZ;
    int unused;
    s16 myBestAngle;

    if (fieldKeysHeld & 0x20 && !(fieldKeysHeldBefore & 0x20)) {
        playerX = fieldModelStates[playerModelSlot].x >> 12;
        thePlayerY = fieldModelStates[playerModelSlot].y >> 12;
        thisPlayerZ = fieldModelStates[playerModelSlot].z >> 12;
        for (oneModel = 0; oneModel < scriptedModelCount; oneModel++) {
            thisAngles[oneModel] = 256;
            if (oneModel != playerModelSlot && !*(s8 *)&fieldModelStates[oneModel].talkOff) {
                theModelX = fieldModelStates[oneModel].x >> 12;
                modelYWord = fieldModelStates[oneModel].y >> 12;
                modelZCur = fieldModelStates[oneModel].z >> 12;
                if (playerX == theModelX && thePlayerY == modelYWord) {
                    continue;
                }
                if (thisPlayerZ - modelZCur > -256 && thisPlayerZ - modelZCur < 256) {
                    thisAngles[oneModel] = fieldModelStates[playerModelSlot].direction - (GetFieldDirection((FieldPoint *)&playerX, (FieldPoint *)&theModelX, &distanceVar) & 0xff) & 0xff;
                    if (thisAngles[oneModel] > 128) {
                        thisAngles[oneModel] = 256 - thisAngles[oneModel];
                    }
                    if (distanceVar >= *(u16 *)&fieldModelStates[oneModel].talkRadius + fieldModelStates[playerModelSlot].solidRadius) {
                        thisAngles[oneModel] = 256;
                    }
                }
            }
        }
        thisBestModel = playerModelSlot;
        myBestAngle = 64;
        for (oneModel = 0; oneModel < scriptedModelCount; oneModel++) {
            if (thisAngles[oneModel] < myBestAngle) {
                myBestAngle = thisAngles[oneModel];
                thisBestModel = oneModel;
            }
        }
        if (thisBestModel != playerModelSlot && myBestAngle != 64) {
            fieldModelStates[thisBestModel].talkedTo = 1;
        }
    }
}

/* WHAT IT DOES: Gives the sine of an angle.
 * HOW: Reads the first number of the angle's entry in fieldSineCosineTable.
 * Entry: the angle, 256 units a turn.
 * Exit: the sine, 4096 for 1. */
/* @implements 0x0063645B ff7 FieldSine */
s16 FieldSine(u8 angle)
{
    return fieldSineCosineTable[angle].sine;
}

/* WHAT IT DOES: Gives the cosine of an angle.
 * HOW: Reads the second number of the angle's entry in fieldSineCosineTable.
 * Entry: the angle, 256 units a turn.
 * Exit: the cosine, 4096 for 1. */
/* @implements 0x00636470 ff7 FieldCosine */
s16 FieldCosine(u8 angle)
{
    return fieldSineCosineTable[angle].cosine;
}

/* WHAT IT DOES: Works out in which direction one point lies from another, and how far away it
 *      is.
 * HOW: Brings the two differences to parts of 128 of the distance and looks the smaller one up
 *      in a table that turns it into an angle; the signs choose the eighth of the turn. The
 *      result has 192 taken off, and only its low byte counts. Two points at the same place
 *      would divide by 0.
 * Entry: the point to look from, the point to look at, the place for the distance.
 * Exit: the direction, 256 units a turn; the distance is stored. */
/* @implements 0x00636485 ff7 GetFieldDirection */
int GetFieldDirection(FieldPoint *from, FieldPoint *to, int *distanceOut)
{
    u8 thisAngle;
    int deltaY;
    int deltaX;

    deltaX = to->x - from->x;
    deltaY = to->y - from->y;
    *distanceOut = deltaX * deltaX + deltaY * deltaY;
    *distanceOut = PsxSquareRoot0(*distanceOut);
    deltaX = (deltaX << 12) / *distanceOut / 32;
    deltaY = (deltaY << 12) / *distanceOut / 32;
    if (deltaX * deltaX > deltaY * deltaY) {
        if (deltaX > 0) {
            if (deltaY > 0) {
                thisAngle = fieldArcSineTable[deltaY];
            } else {
                thisAngle = 256 - fieldArcSineTable[-deltaY];
            }
        } else if (deltaY > 0) {
            thisAngle = 128 - fieldArcSineTable[deltaY];
        } else {
            thisAngle = fieldArcSineTable[-deltaY] + 128;
        }
    } else if (deltaY > 0) {
        if (deltaX > 0) {
            thisAngle = 64 - fieldArcSineTable[deltaX];
        } else {
            thisAngle = 128 - (64 - fieldArcSineTable[-deltaX]);
        }
    } else if (deltaX > 0) {
        thisAngle = 256 - (64 - fieldArcSineTable[deltaX]);
    } else {
        thisAngle = 64 - fieldArcSineTable[-deltaX] + 128;
    }
    return thisAngle - 192;
}

/* WHAT IT DOES: Turns a walking model towards its goal and tells whether it still has to walk.
 * HOW: The model has arrived when it is nearer than its own size plus the given distance. When
 *      less than one step, or 2 units, is left, it is put on the goal. Otherwise the walking
 *      direction is set to the goal's direction less the walk turn.
 * Entry: the model's state, the distance at which the walk ends.
 * Exit: 0 when it has arrived, else 1. */
/* @implements 0x00636611 ff7 AimFieldModelAtGoal */
int AimFieldModelAtGoal(FieldModelState *modelState, s16 range)
{
    int deltaY;
    int myDistance;
    int stepSquaredHeld;
    int deltaX;
    int theReachSquared;
    int ownGoalX;
    int ownGoalY;
    int unused[2];
    int placeXNow;
    int placeY;
    int unusedKept[2];

    placeXNow = modelState->x >> 12;
    placeY = modelState->y >> 12;
    ownGoalX = modelState->goalX >> 12;
    ownGoalY = modelState->goalY >> 12;
    deltaX = ownGoalX - placeXNow;
    deltaY = ownGoalY - placeY;
    myDistance = deltaX * deltaX + deltaY * deltaY;
    theReachSquared = (modelState->solidRadius + range) * (modelState->solidRadius + range) + 0x1000;
    if (range && myDistance <= theReachSquared) {
        return 0;
    }
    stepSquaredHeld = modelState->moveSpeed * modelState->moveSpeed >> 16;
    if (myDistance < stepSquaredHeld || myDistance < 4) {
        modelState->x = modelState->goalX;
        modelState->y = modelState->goalY;
        return 0;
    }
    modelState->moveDirection = (u8)GetFieldDirection((FieldPoint *)&placeXNow, (FieldPoint *)&ownGoalX, &myDistance) - modelState->walkTurn;
    return 1;
}

/* WHAT IT DOES: Checks whether a step stays on the walkmesh and finds the triangle and the
 *      height where it ends.
 * HOW: Tests the point against the three sides of the triangle. When it lies outside a side it
 *      goes on with the neighbour there, until the point is inside. A side without a neighbour,
 *      or with one that a script has locked, is a wall; the direction of the step along that
 *      side then says which way the model can slide.
 * Entry: the triangle number, which is changed; the point; the step; the place for the wall's
 *        side.
 * Exit: 0 when the way is free, with the height stored in the point; 8 or -8 when a wall is
 *        there, the angle to turn by to slide along it. blockedTriangle and blockedSide tell
 *        where the wall is. */
/* @implements 0x00636727 ff7 FollowWalkmeshToPoint */
int FollowWalkmeshToPoint(u16 *triangle, WalkPoint *point, WalkStep *step, EffectScratchWork *edgeOut)
{
    s16 neighbour;
    int sideOneNow;
    int theTurn;
    int thisSideThree;
    int sideTwo;
    int edgeOneXHeld;
    int theEdgeOneY;
    int myEdgeOneZ;
    int notUsed;
    int edgeTwoX;
    int edgeTwoY;
    int theEdgeTwoZ;
    int spare;
    int edgeThreeX;
    int edge_three_y;
    int edgeThreeZ;
    int unusedUsed;
    int curPointX;
    int pointYKept;
    int pointZ;
    int unusedNow;

    neighbour = 0;
    sideOneNow = 0;
    sideTwo = 0;
    thisSideThree = 0;
    theTurn = 0;
    theTurn = 0;
    curPointX = point->x / 0x1000;
    pointYKept = point->y / 0x1000;
    pointZ = 0;
    blockedTriangle = 0xffff;
    while (1) {
        SubtractFieldVertices((FieldVector *)&edgeOneXHeld, (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8 + 8), (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8));
        SubtractFieldVertices((FieldVector *)&edgeTwoX, (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8 + 16), (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8 + 8));
        SubtractFieldVertices((FieldVector *)&edgeThreeX, (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8), (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8 + 16));
        sideOneNow = theEdgeOneY * (curPointX - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8)) - edgeOneXHeld * (pointYKept - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8 + 2));
        sideTwo = edgeTwoY * (curPointX - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8 + 8)) - edgeTwoX * (pointYKept - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8 + 10));
        thisSideThree = edge_three_y * (curPointX - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8 + 16)) - edgeThreeX * (pointYKept - *(s16 *)((char *)walkTriangles + (*triangle * 3) * 8 + 18));
        if (sideOneNow >= 0 && (sideTwo >= 0 && thisSideThree >= 0)) {
            break;
        }
        if (sideOneNow < 0) {
            neighbour = walkNeighbours[*triangle * 3];
            if (neighbour >= 0 && !(lockedTriangleBits[neighbour >> 3] >> neighbour % 8 & 1)) {
                *triangle = neighbour;
            } else {
                edgeOut->x = edgeOneXHeld;
                edgeOut->y = theEdgeOneY;
                edgeOut->z = myEdgeOneZ;
                if (edgeOneXHeld * step->stepX + theEdgeOneY * step->stepY >= 0) {
                    theTurn = 8;
                } else {
                    theTurn = -8;
                }
                blockedTriangle = *triangle;
                blockedSide = 0;
                break;
            }
        } else if (sideTwo < 0) {
            neighbour = walkNeighbours[*triangle * 3 + 1];
            if (neighbour >= 0 && !(lockedTriangleBits[neighbour >> 3] >> neighbour % 8 & 1)) {
                *triangle = neighbour;
            } else {
                edgeOut->x = edgeTwoX;
                edgeOut->y = edgeTwoY;
                edgeOut->z = theEdgeTwoZ;
                if (edgeTwoX * step->stepX + edgeTwoY * step->stepY >= 0) {
                    theTurn = 8;
                } else {
                    theTurn = -8;
                }
                blockedTriangle = *triangle;
                blockedSide = 1;
                break;
            }
        } else if (thisSideThree < 0) {
            neighbour = walkNeighbours[*triangle * 3 + 2];
            if (neighbour >= 0 && !(lockedTriangleBits[neighbour >> 3] >> neighbour % 8 & 1)) {
                *triangle = neighbour;
            } else {
                edgeOut->x = edgeThreeX;
                edgeOut->y = edge_three_y;
                edgeOut->z = edgeThreeZ;
                if (edgeThreeX * step->stepX + edge_three_y * step->stepY >= 0) {
                    theTurn = 8;
                } else {
                    theTurn = -8;
                }
                blockedTriangle = *triangle;
                blockedSide = 2;
                break;
            }
        }
    }
    point->height = GetHeightOnTriangle((FieldVector *)&edgeOneXHeld, (FieldVector *)&edgeTwoX, (GroundPoint *)&curPointX, (PsxShortVector *)((int)walkTriangles + *triangle * 3 * 8));
    return theTurn;
}

/* WHAT IT DOES: Moves one field model a step in the direction it walks, unless something is in
 *      the way.
 * HOW: Takes the slope of the triangle it stands on, so that a step on a slope is shorter, and
 *      tries the step straight on and 32 units of angle to either side, against the walkmesh
 *      and against the other models. When only one side is blocked it turns the model by 8 and
 *      tries again, up to 16 times (2 for the player's model while playerSlideOff is 1). For
 *      the player's model it also tests the lines of the scripts, the exits, unless they are
 *      off, and the triggers of the background, and sets the animation of walking or running.
 *      In field 263 model 1, and in field 558 every model but the player's, is never stopped.
 * Entry: the model's number.
 * Exit: 1 when it moved, 0 when not; the model's place, triangle and direction are changed. */
/* @implements 0x00636BB1 ff7 StepFieldModel */
int StepFieldModel(s16 model)
{
    int theSlopeY;
    int wall_ahead_used;
    int slopeX;
    int wallHereHeld;
    int theEdgeOneX;
    int theEdgeOneY;
    int myEdgeOneZ;
    int notUsed;
    int edgeTwoX;
    int edgeTwoY;
    int edgeTwoZKept;
    int theUnused;
    int curNormalX;
    int normalY;
    int curNormalZ;
    int not_used_word;
    int theNextX;
    int myNextY;
    int nextZHere;
    int oneNotUsed;
    int probeXUsed;
    int probeYValue;
    int probeZNow;
    int spare;
    int reachXValue;
    int reachY;
    int unused[2];
    GraphicsState *graphicsState;
    int wallRightNow;
    int thisModelRight;
    int wallLeftUsed;
    int model_ahead_var;
    u32 triesUsed;
    int modelLeftValue;
    u16 oneTriangle;

    oneTriangle = fieldModelStates[model].triangle;
    theEdgeOneX = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 8) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8);
    theEdgeOneY = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 10) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 2);
    myEdgeOneZ = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 12) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 4);
    edgeTwoX = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 16) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 8);
    edgeTwoY = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 18) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 10);
    edgeTwoZKept = *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 20) - *(s16 *)((char *)walkTriangles + (oneTriangle * 3) * 8 + 12);
    FieldCrossProduct((EffectScratchWork *)&theEdgeOneX, (EffectScratchWork *)&edgeTwoX, (EffectScratchWork *)&curNormalX);
    curNormalX /= 256;
    normalY /= 256;
    curNormalZ /= 256;
    PsxVectorNormal((EffectScratchWork *)&curNormalX, (EffectScratchWork *)&curNormalX);
    curNormalX = (curNormalZ << 12) / PsxSquareRoot12(curNormalX * curNormalX / 0x1000 + curNormalZ * curNormalZ / 0x1000);
    normalY = (curNormalZ << 12) / PsxSquareRoot12(normalY * normalY / 0x1000 + curNormalZ * curNormalZ / 0x1000);
    if (curNormalX > 0x1000) {
        curNormalX = 0x1000;
    }
    if (curNormalX < -0x1000) {
        curNormalX = -0x1000;
    }
    if (normalY > 0x1000) {
        normalY = 0x1000;
    }
    if (normalY < -0x1000) {
        normalY = -0x1000;
    }
    if (curNormalZ > 0x1000) {
        curNormalZ = 0x1000;
    }
    if (curNormalZ < -0x1000) {
        curNormalZ = -0x1000;
    }
    slopeX = curNormalX;
    if (slopeX < 0) {
        slopeX = -slopeX;
    }
    theSlopeY = normalY;
    if (theSlopeY < 0) {
        theSlopeY = -theSlopeY;
    }
    triesUsed = 0;
    graphicsState = GetGraphicsState();
    while (1) {
        triesUsed++;
        if (model == playerModelSlot && playerSlideOff == 1) {
            if (triesUsed > 2) {
                playerSlideOff = 0;
                break;
            }
        } else if (triesUsed > 16) {
            break;
        }
        theNextX = FieldSine(fieldModelStates[model].moveDirection) * slopeX / 0x1000;
        myNextY = -(FieldCosine(fieldModelStates[model].moveDirection) * theSlopeY) / 0x1000;
        theNextX = theNextX * fieldModelStates[model].moveSpeed / 256;
        myNextY = myNextY * fieldModelStates[model].moveSpeed / 256;
        theNextX = fieldModelStates[model].x + theNextX;
        myNextY = fieldModelStates[model].y + myNextY;
        nextZHere = fieldModelStates[model].z;
        reachXValue = FieldSine(fieldModelStates[model].moveDirection + 32) * fieldModelStates[model].solidRadius;
        reachY = -FieldCosine(fieldModelStates[model].moveDirection + 32) * fieldModelStates[model].solidRadius;
        probeXUsed = theNextX + reachXValue;
        probeYValue = myNextY + reachY;
        probeZNow = nextZHere;
        wallLeftUsed = FollowWalkmeshToPoint(&oneTriangle, (WalkPoint *)&probeXUsed, (WalkStep *)&reachXValue, (EffectScratchWork *)&edgeTwoX);
        if (TouchesOtherFieldModel(model, (WalkPoint *)&probeXUsed)) {
            modelLeftValue = 1;
        } else {
            modelLeftValue = 0;
        }
        oneTriangle = fieldModelStates[model].triangle;
        reachXValue = FieldSine(fieldModelStates[model].moveDirection - 32) * fieldModelStates[model].solidRadius;
        reachY = -FieldCosine(fieldModelStates[model].moveDirection - 32) * fieldModelStates[model].solidRadius;
        probeXUsed = theNextX + reachXValue;
        probeYValue = myNextY + reachY;
        probeZNow = nextZHere;
        wallRightNow = FollowWalkmeshToPoint(&oneTriangle, (WalkPoint *)&probeXUsed, (WalkStep *)&reachXValue, (EffectScratchWork *)&curNormalX);
        if (TouchesOtherFieldModel(model, (WalkPoint *)&probeXUsed)) {
            thisModelRight = 1;
        } else {
            thisModelRight = 0;
        }
        oneTriangle = fieldModelStates[model].triangle;
        reachXValue = FieldSine(fieldModelStates[model].moveDirection) * fieldModelStates[model].solidRadius;
        reachY = -FieldCosine(fieldModelStates[model].moveDirection) * fieldModelStates[model].solidRadius;
        probeXUsed = theNextX + reachXValue;
        probeYValue = myNextY + reachY;
        probeZNow = nextZHere;
        wall_ahead_used = FollowWalkmeshToPoint(&oneTriangle, (WalkPoint *)&probeXUsed, (WalkStep *)&reachXValue, (EffectScratchWork *)&theEdgeOneX);
        if (TouchesOtherFieldModel(model, (WalkPoint *)&probeXUsed) && !wall_ahead_used) {
            model_ahead_var = 8;
        } else {
            model_ahead_var = 0;
        }
        if (!wall_ahead_used && (!wallLeftUsed && (!wallRightNow && (!model_ahead_var && (!modelLeftValue && !thisModelRight))))) {
            break;
        }
        if (model == playerModelSlot && !playerLocked) {
            if (model_ahead_var || (modelLeftValue || thisModelRight)) {
                break;
            }
        } else if (wall_ahead_used && (!wallLeftUsed && !wallRightNow)) {
            fieldModelStates[model].moveDirection -= wall_ahead_used;
        } else if (model_ahead_var && (!modelLeftValue && !thisModelRight)) {
            fieldModelStates[model].moveDirection -= model_ahead_var;
        }
        if (wallLeftUsed && wallRightNow) {
            break;
        }
        if (wallLeftUsed || modelLeftValue) {
            fieldModelStates[model].moveDirection -= 8;
        } else if (wallRightNow || thisModelRight) {
            fieldModelStates[model].moveDirection += 8;
        }
    }
    wallHereHeld = FollowWalkmeshToPoint((u16 *)(model * 136 + (int)&fieldModelStates[0].triangle), (WalkPoint *)&theNextX, (WalkStep *)&reachXValue, (EffectScratchWork *)&theEdgeOneX);
    if (model == playerModelSlot && !playerLocked) {
        playerSlideOff = TouchFieldLines(&fieldModelStates[model], (FieldLine *)&fieldLines[0].startX, (WalkPoint *)&theNextX);
        if (!gatewaysDisabled) {
            TouchFieldExits(&fieldModelStates[model], (FieldGateway *)((int)fieldTriggers + 56), (WalkPoint *)&theNextX);
        }
        TouchBackgroundTriggers(&fieldModelStates[model], (FieldLine *)((int)fieldTriggers + 344), (WalkPoint *)&theNextX);
    }
    if (fieldNumber == 263 && model == 1) {
        wall_ahead_used = 0;
        wallLeftUsed = 0;
        wallRightNow = 0;
        model_ahead_var = 0;
        modelLeftValue = 0;
        thisModelRight = 0;
        wallHereHeld = 0;
    }
    if (fieldNumber == 558 && model != playerModelSlot) {
        wall_ahead_used = 0;
        wallLeftUsed = 0;
        wallRightNow = 0;
        model_ahead_var = 0;
        modelLeftValue = 0;
        thisModelRight = 0;
        wallHereHeld = 0;
    }
    if (!wall_ahead_used && (!wallLeftUsed && (!wallRightNow && (!model_ahead_var && (!modelLeftValue && (!thisModelRight && !wallHereHeld)))))) {
        fieldModelStates[model].x = theNextX;
        fieldModelStates[model].y = myNextY;
        fieldModelStates[model].z = nextZHere << 12;
        if (!fieldModelStates[model].moveMode && model == playerModelSlot) {
            fieldModelStates[model].animSpeed = 16;
            if (heldKeys & 0x40) {
                if (fieldModels[model].animCount > playerRunAnim) {
                    fieldModelStates[model].anim = playerRunAnim;
                } else {
                    fieldModelStates[model].anim = 0;
                }
            } else if (fieldModels[model].animCount > playerWalkAnim) {
                fieldModelStates[model].anim = playerWalkAnim;
            } else {
                fieldModelStates[model].anim = 0;
            }
        }
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Tells whether a model would stand in another one at a given place.
 * HOW: Looks at every other model that is solid and whose height differs by less than 128; the
 *      two touch when they are nearer than half the sum of their sizes. When the player's model
 *      touches another, that one is marked so that its touch script starts.
 * Entry: the model, the place it wants to go to.
 * Exit: 1 when it touches one, else 0. */
/* @implements 0x00637694 ff7 TouchesOtherFieldModel */
int TouchesOtherFieldModel(s16 model, WalkPoint *point)
{
    int radius;
    int heightGap;
    s16 other;
    int thisDeltaY;
    int curDeltaX;
    int distanceSquared;
    int curReachSquared;
    int touchesUsed;

    touchesUsed = 0;
    radius = fieldModelStates[model].solidRadius;
    for (other = 0; other < scriptedModelCount; other++) {
        if (other != model && !*(s8 *)&fieldModelStates[other].solidOff) {
            heightGap = (fieldModelStates[other].z >> 12) - point->height;
            if (heightGap > -127 && heightGap < 128) {
                curDeltaX = fieldModelStates[other].x - point->x >> 12;
                thisDeltaY = fieldModelStates[other].y - point->y >> 12;
                curReachSquared = (radius + fieldModelStates[other].solidRadius) / 2;
                curReachSquared *= curReachSquared;
                distanceSquared = curDeltaX * curDeltaX + thisDeltaY * thisDeltaY;
                if (curReachSquared > distanceSquared) {
                    if (model == playerModelSlot) {
                        fieldModelStates[other].touchedByPlayer = 1;
                    }
                    touchesUsed = 1;
                }
            }
        }
    }
    return touchesUsed;
}

/* WHAT IT DOES: Finds the point of a line that is nearest to a given point.
 * HOW: Puts the point straight down on the line and works out the place from the part of the
 *      line's length.
 * Entry: the line, the point, the place for the nearest point.
 * Exit: the square of the distance, or -1 when the nearest point would lie past one of the
 *        ends. */
/* @implements 0x006377E9 ff7 FindNearestPointOnFieldLine */
int FindNearestPointOnFieldLine(FieldLine *line, FieldPoint *point, FieldPoint *nearestOut)
{
    int distanceSquared;

    distanceSquared = -(((line->startX - point->x) * (line->endX - line->startX) + (line->startY - point->y) * (line->endY - line->startY) + (line->startZ - point->z) * (line->endZ - line->startZ)) * 256) / ((line->endX - line->startX) * (line->endX - line->startX) + (line->endY - line->startY) * (line->endY - line->startY) + (line->endZ - line->startZ) * (line->endZ - line->startZ));
    nearestOut->x = (distanceSquared * (line->endX - line->startX) >> 8) + line->startX;
    nearestOut->y = (distanceSquared * (line->endY - line->startY) >> 8) + line->startY;
    nearestOut->z = (distanceSquared * (line->endZ - line->startZ) >> 8) + line->startZ;
    if (((line->startX - nearestOut->x >= 0 && line->endX - nearestOut->x <= 0) || (line->startX - nearestOut->x <= 0 && line->endX - nearestOut->x >= 0)) && ((line->startY - nearestOut->y >= 0 && line->endY - nearestOut->y <= 0) || (line->startY - nearestOut->y <= 0 && line->endY - nearestOut->y >= 0))) {
        distanceSquared = (nearestOut->x - point->x) * (nearestOut->x - point->x) + (nearestOut->y - point->y) * (nearestOut->y - point->y) + (nearestOut->z - point->z) * (nearestOut->z - point->z);
    } else {
        distanceSquared = -1;
    }
    return distanceSquared;
}

/* WHAT IT DOES: Tests a step of the player against the 32 lines of the scripts and marks which
 *      of their scripts have to start.
 * HOW: A line counts when it is on and nearer than the size of the player. Coming near it marks
 *      the line as entered, going away as left. When the step changes the side of the line it
 *      is marked as crossed; when the player walks towards it, within 64 units of angle, it is
 *      marked as walked against and as faced. A slip: the test whether the player stands right
 *      on the line compares the place down with itself.
 * Entry: the player's state, the lines, the place after the step.
 * Exit: 1 when a line that is touched keeps the player from sliding, else 0. */
/* @implements 0x00637A2B ff7 TouchFieldLines */
u8 TouchFieldLines(FieldModelState *modelState, FieldLine *lines, WalkPoint *nextPlace)
{
    u8 stopsSlidingNow;
    int lineVar;
    int myNextRoom[4];
    int nearestRoomBuffer[4];
    int placeRoomHeld[4];
    FieldPoint *nearest;
    int sideAfter;
    FieldPoint *thePlace;
    NextPlaceAtLines *next;
    int sideBefore;
    int distanceSquared;

    stopsSlidingNow = 0;
    thePlace = (FieldPoint *)placeRoomHeld;
    next = (NextPlaceAtLines *)myNextRoom;
    nearest = (FieldPoint *)nearestRoomBuffer;
    thePlace->x = modelState->x >> 12;
    thePlace->y = modelState->y >> 12;
    thePlace->z = modelState->z >> 12;
    next->x = nextPlace->x >> 12;
    next->y = nextPlace->y >> 12;
    next->z = modelState->z >> 12;
    for (lineVar = 0; lineVar < 32; lineVar++, lines++) {
        if (*(s8 *)((char *)lines + 12) == 1) {
            lines->isFaced = 0;
            distanceSquared = FindNearestPointOnFieldLine(lines, thePlace, nearest);
            if (distanceSquared != -1 && distanceSquared < modelState->solidRadius * modelState->solidRadius) {
                if (lines->slideOff == 1) {
                    stopsSlidingNow = 1;
                }
                if (!lines->touching) {
                    lines->entered = 1;
                }
                lines->touching = 1;
                sideBefore = (lines->endX - lines->startX) * (thePlace->y - lines->startY) - (thePlace->x - lines->startX) * (lines->endY - lines->startY);
                sideAfter = (lines->endX - lines->startX) * (next->y - lines->startY) - (next->x - lines->startX) * (lines->endY - lines->startY);
                if ((sideBefore >= 0 && sideAfter < 0) || ((sideAfter >= 0 && sideBefore < 0) || ((sideBefore > 0 && sideAfter <= 0) || (sideAfter > 0 && sideBefore <= 0)))) {
                    lines->crossed = 1;
                }
                if (thePlace->x != nearest->x || thePlace->y != thePlace->y) {
                    lines->directionToLine = GetFieldDirection(thePlace, nearest, &distanceSquared);
                    if ((u8)(lines->directionToLine - modelState->moveDirection + 64) < 128) {
                        lines->walkedAgainst = 1;
                        lines->isFaced = 1;
                    }
                } else {
                    lines->walkedAgainst = 1;
                    lines->isFaced = 1;
                }
            } else {
                if (lines->touching == 1) {
                    lines->left = 1;
                }
                lines->touching = 0;
            }
        }
    }
    return stopsSlidingNow;
}

/* WHAT IT DOES: Tests every frame whether the player stands on a line of the scripts, also
 *      while he does not walk.
 * HOW: Marks lines as entered or left as he comes nearer than his own size or goes away. When
 *      he faces a line, within 32 units of angle, and has just pressed the talk button, the
 *      line is marked as pressed.
 * Entry: the player's state, the lines.
 * Exit: nothing. */
/* @implements 0x00637CA5 ff7 UpdateFieldLines */
void UpdateFieldLines(FieldModelState *modelState, FieldLine *lines)
{
    int theLine;
    int nearestRoom[4];
    int placeRoom[4];
    FieldPoint *oneNearest;
    FieldPoint *place;
    int distanceSquared;

    place = (FieldPoint *)placeRoom;
    oneNearest = (FieldPoint *)nearestRoom;
    if (linesStopWhenLocked && playerLocked == 1) {
    } else {
        place->x = modelState->x >> 12;
        place->y = modelState->y >> 12;
        place->z = modelState->z >> 12;
        for (theLine = 0; theLine < 32; theLine++, lines++) {
            if (*(s8 *)((char *)lines + 12) == 1) {
                distanceSquared = FindNearestPointOnFieldLine(lines, place, oneNearest);
                if (distanceSquared != -1 && distanceSquared < modelState->solidRadius * modelState->solidRadius) {
                    if (!lines->touching) {
                        lines->entered = 1;
                    }
                    lines->touching = 1;
                } else {
                    if (lines->touching == 1) {
                        lines->left = 1;
                    }
                    lines->touching = 0;
                }
                if (lines->isFaced == 1 && ((u8)(lines->directionToLine - modelState->moveDirection + 32) < 64 && (fieldKeysHeld & 0x20 && !(fieldKeysHeldBefore & 0x20)))) {
                    lines->pressed = 1;
                }
            }
        }
    }
}

/* WHAT IT DOES: Forgets for all 32 lines that the player faces them.
 * HOW: Sets isFaced of each line to 0. It is done when the player moves and when a field is
 *      entered.
 * Entry: the lines.
 * Exit: nothing. */
/* @implements 0x00637DF8 ff7 ClearFieldLineFacing */
void ClearFieldLineFacing(FieldLine *lines)
{
    int line;

    for (line = 0; line < 32; line++, lines++) {
        lines->isFaced = 0;
    }
}

/* WHAT IT DOES: Tests a step of the player against the 12 exits of the field and takes the one
 *      that he crosses.
 * HOW: An exit whose target is 0x7FFF is not used. The others count when they are nearer than
 *      the size of the player and the step ends on the other side of the line.
 * Entry: the player's state, the exits, the place after the step.
 * Exit: nothing. */
/* @implements 0x00637E2A ff7 TouchFieldExits */
void TouchFieldExits(FieldModelState *modelState, FieldGateway *exits, WalkPoint *nextPlace)
{
    int exit;
    int nextRoom[4];
    int nearest_room_cur[4];
    int placeRoom[4];
    FieldPoint *oneNearest;
    int mySideAfter;
    FieldPoint *place;
    NextPlaceAtExits *theNext;
    int mySideBefore;
    int distanceSquared;

    place = (FieldPoint *)placeRoom;
    theNext = (NextPlaceAtExits *)nextRoom;
    oneNearest = (FieldPoint *)nearest_room_cur;
    place->x = modelState->x >> 12;
    place->y = modelState->y >> 12;
    place->z = modelState->z >> 12;
    theNext->x = nextPlace->x >> 12;
    theNext->y = nextPlace->y >> 12;
    theNext->z = modelState->z >> 12;
    for (exit = 0; exit < 12; exit++, exits++) {
        if (exits->targetField != 0x7fff) {
            distanceSquared = FindNearestPointOnFieldLine((FieldLine *)exits, place, oneNearest);
            if (distanceSquared != -1 && distanceSquared < modelState->solidRadius * modelState->solidRadius) {
                mySideBefore = (exits->endX - exits->startX) * (place->y - exits->startY) - (place->x - exits->startX) * (exits->endY - exits->startY);
                mySideAfter = (exits->endX - exits->startX) * (theNext->y - exits->startY) - (theNext->x - exits->startX) * (exits->endY - exits->startY);
                if ((mySideBefore >= 0 && mySideAfter < 0) || ((mySideAfter >= 0 && mySideBefore < 0) || ((mySideBefore > 0 && mySideAfter <= 0) || (mySideAfter > 0 && mySideBefore <= 0)))) {
                    TakeFieldExit(exits);
                }
            }
        }
    }
}

/* WHAT IT DOES: Shows or hides the state of a tile group that a trigger of the background
 *      belongs to.
 * HOW: An even way sets the state's bit, an odd way clears it.
 * Entry: the trigger, the way 0 to 5.
 * Exit: 1 when the bit was changed, else 0. */
/* @implements 0x00637FE4 ff7 SwitchBackgroundTrigger */
s16 SwitchBackgroundTrigger(FieldLine *trigger, u8 way)
{
    u8 stateBit;
    s16 changed;

    changed = 0;
    switch (way) {
    case 0:
    case 2:
    case 4:
        stateBit = 1 << *(u8 *)&trigger->entity;
        if (!(tileGroupStates[trigger->active] & stateBit)) {
            changed = 1;
        }
        tileGroupStates[trigger->active] |= stateBit;
        break;
    case 1:
    case 3:
    case 5:
        stateBit = 1 << *(u8 *)&trigger->entity ^ 0xff;
        if ((tileGroupStates[trigger->active] | stateBit) == 255) {
            changed = 1;
        }
        tileGroupStates[trigger->active] &= stateBit;
    }
    return changed;
}

/* WHAT IT DOES: Tests a step of the player against the 12 triggers that change the background,
 *      such as doors that open.
 * HOW: A trigger of group 255 is not used. One that is nearer than the size of the player, and
 *      that he walks towards, is switched its way. When he is away, ways 2 to 5 are switched
 *      back; for ways 4 and 5 only when he stands on the right side of the line. Each change
 *      plays the sound that the trigger names: 0, 54, 122 or 298.
 * Entry: the player's state, the triggers, 16 bytes each, the place after the step.
 * Exit: nothing. */
/* @implements 0x006380E7 ff7 TouchBackgroundTriggers */
void TouchBackgroundTriggers(FieldModelState *modelState, FieldLine *triggers, WalkPoint *nextPlace)
{
    int ownTrigger;
    int nextRoomHeld[4];
    int nearestRoom[4];
    s16 curSoundsLow[2];
    s16 soundsHigh[2];
    u8 myDirection;
    int placeRoom[4];
    FieldPoint *oneNearest;
    FieldPoint *place;
    NextPlaceAtTriggers *theNext;
    int distanceSquared;

    curSoundsLow[0] = 0;
    curSoundsLow[1] = 54;
    soundsHigh[0] = 122;
    soundsHigh[1] = 298;
    place = (FieldPoint *)placeRoom;
    theNext = (NextPlaceAtTriggers *)nextRoomHeld;
    oneNearest = (FieldPoint *)nearestRoom;
    place->x = modelState->x >> 12;
    place->y = modelState->y >> 12;
    place->z = modelState->z >> 12;
    theNext->x = nextPlace->x >> 12;
    theNext->y = nextPlace->y >> 12;
    theNext->z = modelState->z >> 12;
    for (ownTrigger = 0; ownTrigger < 12; ownTrigger++, *(int *)&triggers += 16) {
        if (triggers->active != 255) {
            distanceSquared = FindNearestPointOnFieldLine(triggers, place, oneNearest);
            if (distanceSquared != -1 && distanceSquared < modelState->solidRadius * modelState->solidRadius) {
                if (place->x == oneNearest->x && place->y == oneNearest->y) {
                    if (SwitchBackgroundTrigger(triggers, triggers->touching) == 1) {
                        PlayFieldSound(curSoundsLow[triggers->crossed]);
                    }
                } else {
                    myDirection = GetFieldDirection(place, oneNearest, &distanceSquared);
                    if ((u8)(myDirection - modelState->moveDirection + 64) < 128 && SwitchBackgroundTrigger(triggers, triggers->touching) == 1) {
                        PlayFieldSound(curSoundsLow[triggers->crossed]);
                    }
                }
            } else {
                if (triggers->touching > 3 && (triggers->endX - triggers->startX) * (place->y - triggers->startY) - (triggers->endY - triggers->startY) * (place->x - triggers->startX) > 0) {
                    continue;
                }
                if ((triggers->touching == 2 || triggers->touching == 4) && SwitchBackgroundTrigger(triggers, 1) == 1) {
                    PlayFieldSound(curSoundsLow[triggers->crossed]);
                }
                if ((triggers->touching == 3 || triggers->touching == 5) && SwitchBackgroundTrigger(triggers, 0) == 1) {
                    PlayFieldSound(curSoundsLow[triggers->crossed]);
                }
            }
        }
    }
}

/* WHAT IT DOES: Puts the parts of the background that belong to triggers in their state at the
 *      start.
 * HOW: Each trigger that is used is switched to the opposite of its way.
 * Entry: the triggers.
 * Exit: nothing. */
/* @implements 0x00638390 ff7 ResetBackgroundTriggers */
void ResetBackgroundTriggers(FieldLine *triggers)
{
    int trigger;

    for (trigger = 0; trigger < 12; trigger++, *(int *)&triggers += 16) {
        if (triggers->active != 255) {
            switch (triggers->touching) {
            case 0:
            case 2:
            case 4:
                SwitchBackgroundTrigger(triggers, 1);
                break;
            case 1:
            case 3:
            case 5:
                SwitchBackgroundTrigger(triggers, 0);
            }
        }
    }
}
