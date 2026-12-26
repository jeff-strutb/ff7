#include "game.h"

/* WHAT IT DOES: Draws the marks of an actor's statuses, its countdowns and the mark that shows
 *      whose command is chosen.
 * HOW: The summoned actor has none. A hidden actor has no status mark. The countdown of the
 *      death sentence comes before the one of slow-numb, then the mark of sleep and the mark of
 *      silence. The turning mark is drawn when the command window of the actor is open, or the
 *      window of a controlled enemy, unless the actor has the flag against the cursor.
 * Entry: the actor.
 * Exit: nothing; the marks are drawn. */
/* @implements 0x005B9AA0 ff7 DrawActorStatusMarks */
void DrawActorStatusMarks(s8 actor)
{
    if (actor != 3) {
        if (!(battleActorStates[actor].displayFlags & 4)) {
            if (shownActors[actor].shownStatuses & 0x200000) {
                DrawActorCountdown(actor, shownActors[actor].deathCountdown);
            } else if (shownActors[actor].shownStatuses & 0x2000) {
                DrawActorCountdown(actor, shownActors[actor].stoneCountdown);
            } else if (actorLooks[actor].statuses & 4) {
                DrawActorStatusPicture(actor, 224);
            } else if (actorLooks[actor].statuses & 0x80) {
                DrawActorStatusPicture(actor, 239);
            }
        }
        if (!(battleActorStates[actor].displayFlags & 1)) {
            if (GetBattleWindowState(1) == 2 && commandMember == actor) {
                DrawActorTurnCursor(actor);
            }
            if (GetBattleWindowState(19) == 2 && manipulatedEnemy + 4 == actor) {
                DrawActorTurnCursor(actor);
            }
        }
    }
}

/* WHAT IT DOES: Draws the turning model that marks the actor whose command is chosen.
 * HOW: The mark stands at the height of the actor and turns by 128 in each frame, 4096 being a
 *      full turn; the turn stands still while the battle is paused. A matrix with the turn and
 *      the place is joined with the view of the actor, and the shared mark model is drawn with
 *      it.
 * Entry: the actor.
 * Exit: nothing; the turn of the mark is moved on and the model is drawn. */
/* @implements 0x005B9BFE ff7 DrawActorTurnCursor */
void DrawActorTurnCursor(s8 actor)
{
    int standMatrix[12];
    float standX;
    float moveY;
    float placeZ;
    int spare;
    int ownFinalMatrix[16];
    int modelMatrix[16];
    int theTurnMatrix[16];
    int scratch;
    int scratchDataHeld[4];

    if (!(battleActorStates[actor].displayFlags & 4)) {
        scratch = (int)scratchDataHeld;
        battleActorStates[actor].turnCursorHeight = actorLooks[actor].height;
        if (!battlePaused) {
            battleActorStates[actor].turnCursorTurn += 128;
        }
        if (battleActorStates[actor].turnCursorTurn > 0x1000) {
            battleActorStates[actor].turnCursorTurn -= 0x1000;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)(actor * 0x1aec + (int)actorMarkTurns), (PsxMatrix *)(actor * 0x1aec + (int)actorMarkMatrices));
        if (IsPrimitiveDrawingOn()) {
            MakeIdentityMatrix((Matrix4 *)standMatrix);
            standX = (float)battleActorStates[actor].x;
            moveY = (float)actorLooks[actor].height;
            placeZ = (float)battleActorStates[actor].z;
            MakeRotationMatrixY((float)battleActorStates[actor].turnCursorTurn * 0.087890625f, (Matrix4 *)theTurnMatrix);
            ClearMatrixLastColumn((Matrix4 *)modelMatrix);
            ClearMatrixLastColumn((Matrix4 *)ownFinalMatrix);
            MultiplyMoveMatrix((int)theTurnMatrix, (int)standMatrix, (int)modelMatrix);
            MultiplyMoveMatrix((int)modelMatrix, actor * 0x1aec + (int)actorViewMatrices, (int)ownFinalMatrix);
            SetModelMatrix((int)ownFinalMatrix, (int *)*(int *)((char *)battleResources + 12), GetGraphicsState());
            DrawModelPolygonSet(*(int *)((char *)battleResources + 12), GetGraphicsState());
        }
    }
}

/* WHAT IT DOES: Brings colour, speed and pose of an actor in line with its statuses.
 * HOW: When the actor asks for it, the statuses shown in the menu, the frog and small forms and
 *      the colour are worked out again. After that, in each frame: stone, stop and paralysis
 *      hold the actor, haste and slow set its speed. A confused actor turns round while it is
 *      idle, a controlled one faces the wrong way while it is idle. A status colour pulses over
 *      32 frames, by a rising and falling transparency. Nothing but the first part is done
 *      while the actor fades.
 * Entry: the actor.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005B9E32 ff7 UpdateActorStatusLook */
void UpdateActorStatusLook(s8 actor)
{
    if (battleActorStates[actor].requestFlags & 0x20) {
        if (actor < 4) {
            memberStatusShown[actor] = shownActors[actor].statuses;
        }
        UpdateActorFrogForm(actor);
        UpdateActorSmallForm(actor);
        SetStatusColour(actor, ChooseStatusColour(actor));
        battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags & ~0x20;
    }
    if (actorLooks[actor].fading) {
    } else if (actorLooks[actor].statuses & 0x4000) {
        actorLooks[actor].speedState = 3;
    } else {
        actorLooks[actor].speedState = 0;
        if (actorLooks[actor].statuses & 0x100) {
            actorLooks[actor].speedState = 1;
        }
        if (actorLooks[actor].statuses & 0x200) {
            actorLooks[actor].speedState = 2;
        }
        if (actorLooks[actor].statuses & 0x400) {
            actorLooks[actor].speedState = 3;
        }
        if (actorLooks[actor].statuses & 0x2000000) {
            actorLooks[actor].speedState = 3;
        }
        if (actorLooks[actor].statuses & 0x40 && (battleActorStates[actor].actionScript == actorIdleAnimations[actor] && !battlePaused)) {
            battleActorStates[actor].turnY += 256;
        }
        if (actorLooks[actor].statuses & 0x400000 && battleActorStates[actor].actionScript == actorIdleAnimations[actor]) {
            if (!battleActorStates[actor].homeFacing) {
                battleActorStates[actor].turnY = 0x800;
            } else {
                battleActorStates[actor].turnY = 0;
            }
        }
        if (!(battleActorStates[actor].displayFlags & 8)) {
        } else if (!battlePaused) {
            if (battleActorStates[actor].pulseTimer < 16) {
                battleActorStates[actor].transparency += 128;
            } else {
                battleActorStates[actor].transparency -= 128;
            }
            battleActorStates[actor].pulseTimer--;
            battleActorStates[actor].pulseTimer &= 0x1f;
        }
    }
}

/* WHAT IT DOES: Chooses which status gives the actor its colour.
 * HOW: The first of these that the actor has counts: slow-numb, stone, poison, berserk,
 *      peerless, darkness, regen, control by manipulation. The number is the row in the table
 *      of status colours. The flag for the pulse is set at first and cleared again when no
 *      status has a colour, so stone has it too.
 * Entry: the actor.
 * Exit: the row of the colour, 0 for none; the pulse flag of the actor is set or cleared. */
/* @implements 0x005BA15B ff7 ChooseStatusColour */
int ChooseStatusColour(s8 actor)
{
    battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags | 8;
    if (actorLooks[actor].statuses & 0x2000) {
        return 10;
    }
    if (actorLooks[actor].statuses & 0x4000) {
        return 5;
    }
    if (actorLooks[actor].statuses & 8) {
        return 1;
    }
    if (actorLooks[actor].statuses & 0x800000) {
        return 3;
    }
    if (actorLooks[actor].statuses & 0x1000000) {
        return 6;
    }
    if (actorLooks[actor].statuses & 0x4000000) {
        return 8;
    }
    if (actorLooks[actor].statuses & 0x8000) {
        return 9;
    }
    if (actorLooks[actor].statuses & 0x400000) {
        return 7;
    }
    battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x8;
    return 0;
}

/* WHAT IT DOES: Gives an actor the colour and transparency of a status.
 * HOW: Kind 0 of the row is solid, 1 half and 2 three quarters transparent. The pulse starts
 *      from the beginning.
 * Entry: the actor, the row of the table.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BA2A5 ff7 SetStatusColour */
void SetStatusColour(int actor, int row)
{
    switch (statusColours[row].opacityKind) {
    case 0:
        battleActorStates[actor].transparency = 0;
        break;
    case 1:
        battleActorStates[actor].transparency = 0x800;
        break;
    case 2:
        battleActorStates[actor].transparency = 0xc00;
    }
    battleActorStates[actor].red = statusColours[row].red;
    battleActorStates[actor].green = statusColours[row].green;
    battleActorStates[actor].blue = statusColours[row].blue;
    battleActorStates[actor].pulseTimer = 0;
}

/* WHAT IT DOES: Draws the small picture of a status, such as sleep or silence, at a place in
 *      the battle.
 * HOW: Projects a square that faces the camera. When it would be smaller than 16 battle pixels,
 *      31 in high resolution, it is made that size, so that it can always be seen. In high
 *      resolution another texture with the double size is used. Nothing is drawn when one of
 *      the corners lies behind the camera.
 * Entry: a depth place that is not read, the place, the column and the row of the picture in
 *        the texture.
 * Exit: the drawing packet. */
/* @implements 0x005BA363 ff7 DrawStatusPicture */
PsxTexturedQuadBytes *DrawStatusPicture(int depthPlace, EffectScratchVector *place, s16 column, s16 row)
{
    ScreenPoint *firstCorner;
    int clipPoint[3];
    float thisClipW;
    int goOn;
    int i;
    int visible;
    int theMinSize;
    int depth;
    PsxTexturedQuadBytes *quad;

    visible = 1;
    quad = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    quad->tag = quad->tag & 0xffffff | 0x9000000;
    quad->code = 44;
    quad->texturePage = 63;
    quad->palette = 0x7850;
    quad->red = 128;
    quad->green = 128;
    quad->blue = 128;
    PsxRotTrans(place, (EffectScratchWork *)statusPictureShift, battleWorkC);
    PsxSetRotMatrix((PsxTurnMatrix *)statusPictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)statusPictureMatrix);
    UpdateGteMatrices();
    if (battleResolutionMode == 2) {
        SetPrimitiveSprite(11, 4, (int)battleResources->windowPictureC);
        SetPrimitiveSprite(11, 1, (int)battleResources->windowPictureC);
        column = column * 2;
        row = row * 2 + (-256);
    } else {
        SetPrimitiveSprite(11, 4, *(int *)((char *)battleResources + 44));
        SetPrimitiveSprite(11, 1, *(int *)((char *)battleResources + 44));
    }
    *battleWorkF = 0;
    *battleWorkE = 0;
    depth = PsxRotAverage4ToScreen((QuadCorners *)statusPictureCorner0, (SmokeEffectTask *)statusPictureCorner1, (TrailEdge *)statusPictureCorner2, (SmokeEffectTask *)statusPictureCorner3, (int *)((int)quad + 8), (int *)((int)quad + 16), (int *)((int)quad + 24), (int *)((int)quad + 32), (int)battleWorkA, battleWorkC);
    theMinSize = battleResolutionMode - 2 ? 16 : 31;
    *battleWorkA = quad->x1 - quad->x0;
    if (*battleWorkA < theMinSize) {
        quad->x0 = quad->x1 - theMinSize;
        quad->x2 = quad->x3 - theMinSize;
        *battleWorkE = 1;
    }
    *battleWorkA = quad->y2 - quad->y0;
    if (*battleWorkA < theMinSize) {
        quad->y1 = quad->y2 - theMinSize;
        quad->y0 = quad->y1;
        *battleWorkF = 1;
    }
    goOn = 1;
    i = 0;
    while (goOn) {
        ReadClipCorner(i, (int)clipPoint);
        if (thisClipW <= 0.0) {
            visible = 0;
            goOn = 0;
            break;
        }
        if (i == 3) {
            break;
        }
        i++;
    }
    if (visible) {
        firstCorner = GetScreenCorner(0);
        ((int (*)(int, int))SetPrimitiveDepth)(firstCorner->screenZ, firstCorner->inverseW);
        if (*battleWorkE == 1 && *battleWorkF == 1) {
            quad->u0 = column;
            quad->v0 = row;
            quad->u1 = column + battlePixelScale * 15;
            quad->v1 = row;
            quad->u2 = column;
            quad->v2 = row + battlePixelScale * 16;
            quad->u3 = column + battlePixelScale * 15;
            quad->v3 = row + battlePixelScale * 16;
        } else {
            quad->u0 = column;
            quad->v0 = row;
            quad->u1 = column + battlePixelScale * 15;
            quad->v1 = row;
            quad->u2 = column;
            quad->v2 = row + battlePixelScale * 15;
            quad->u3 = column + battlePixelScale * 15;
            quad->v3 = row + battlePixelScale * 15;
        }
        depth >>= 2;
        if (IsPrimitiveDrawingOn()) {
            DrawPsxPrimitive((PsxPacket *)quad);
        }
    }
    return quad;
}

/* WHAT IT DOES: Draws the moving picture of a status over an actor.
 * HOW: Takes the place of the first body part and the height for countdowns. The picture has
 *      four forms side by side, of which each is shown for eight frames. Nothing is drawn while
 *      the battle is paused. The whole-number place is written first and then replaced by the
 *      exact one.
 * Entry: the actor, the row of the picture in the texture.
 * Exit: nothing; the picture is drawn. */
/* @implements 0x005BA730 ff7 DrawActorStatusPicture */
void DrawActorStatusPicture(s8 actor, s16 row)
{
    statusPictureX = battleActorStates[actor].firstPartX;
    statusPictureY = actorLooks[actor].countdownHeight;
    statusPictureZ = battleActorStates[actor].firstPartZ;
    statusPictureX = (int)battleActorStates[actor].partPositions;
    statusPictureZ = (int)battleActorStates[actor].firstPartExactZ;
    if (!battlePaused) {
        battlePacketPointer = (PsxTexturedPacket *)DrawStatusPicture(battleOrderingTable + 112, (EffectScratchVector *)&statusPictureX, statusPictureColumns[statusPictureTimer >> 3 & 3], row);
        statusPictureTimer++;
    }
}

/* WHAT IT DOES: Draws the number of a countdown over an actor.
 * HOW: Takes the place of the first body part and the height for countdowns, splits the number
 *      into digits and draws the last two. 255 means that no countdown runs.
 * Entry: the actor, the number.
 * Exit: nothing; the number is drawn. */
/* @implements 0x005BA803 ff7 DrawActorCountdown */
void DrawActorCountdown(s8 actor, u8 countdown)
{
    countdownX = battleActorStates[actor].firstPartX;
    countdownY = actorLooks[actor].countdownHeight;
    countdownZ = battleActorStates[actor].firstPartZ;
    countdownX = (int)battleActorStates[actor].partPositions;
    countdownZ = (int)battleActorStates[actor].firstPartExactZ;
    if (countdown != 255) {
        SplitCountdownDigits(countdown, (s16 *)countdownDigits);
        battlePacketPointer = (PsxTexturedPacket *)DrawCountdownDigits(battleOrderingTable + 112, (EffectScratchVector *)&countdownX, countdownTens, countdownUnits);
    }
}

/* WHAT IT DOES: Splits a number into four decimal digits.
 * HOW: Divides by ten four times and fills the list from the end.
 * Entry: the number, the list to fill.
 * Exit: nothing; the list holds the digits, the highest first. */
/* @implements 0x005BA8CF ff7 SplitCountdownDigits */
void SplitCountdownDigits(s16 number, s16 *digits)
{
    int i;

    for (i = 0; i < 4; i++) {
        digits[(3 - i)] = number % 10;
        number = number / 10;
    }
}

/* WHAT IT DOES: Draws the two digits of a countdown at a place in the battle.
 * HOW: Builds two quads, projects them, and makes them larger when they would be smaller than
 *      eight battle pixels. The two digits select the texture coordinates, which differ with
 *      the resolution. In high resolution the coordinate is kept in a byte, so 256 is taken
 *      off. When both width and height had to be raised, one more pixel row of the sheet is
 *      taken, two in high resolution.
 * Entry: a depth place that is not read, the position, the two digits.
 * Exit: the packet pointer behind the quads. */
/* @implements 0x005BA91C ff7 DrawCountdownDigits */
TexturedQuadPacket *DrawCountdownDigits(int depthPlace, EffectScratchVector *place, u8 tens, u8 units)
{
    ScreenPoint *tensCorner;
    ScreenPoint *firstCorner;
    int i;
    int textureColumn;
    int depthCur;
    PsxTexturedQuadBytes *tensQuad;
    TexturedQuadPacket *secondQuad;

    tensQuad = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    secondQuad = (TexturedQuadPacket *)((int)tensQuad + 40);
    for (i = 0; i < 2; i++) {
        *(int *)*(int *)((char *)&tensQuad + i * 4) = *(int *)*(int *)((char *)&tensQuad + i * 4) & 0xffffff | 0x9000000;
        *(u8 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 7) = 44;
        *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 22) = 63;
        *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 14) = 0x79d0;
        *(u8 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 4) = 128;
        *(u8 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 5) = 128;
        *(u8 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 6) = 128;
    }
    PsxRotTrans(place, (EffectScratchWork *)statusPictureShift, battleWorkC);
    PsxSetRotMatrix((PsxTurnMatrix *)statusPictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)statusPictureMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 4, *(int *)((char *)battleResources + 44));
    SetPrimitiveSprite(11, 1, *(int *)((char *)battleResources + 44));
    *battleWorkF = 0;
    *battleWorkE = 0;
    for (i = 0; i < 2; i++) {
        depthCur = PsxRotAverage4ToScreen((QuadCorners *)(i * 32 + (int)countdownCorner0), (SmokeEffectTask *)(i * 32 + (int)countdownCorner1), (TrailEdge *)(i * 32 + (int)countdownCorner2), (SmokeEffectTask *)(i * 32 + (int)countdownCorner3), (int *)(*(int *)((char *)&tensQuad + i * 4) + 8), (int *)(*(int *)((char *)&tensQuad + i * 4) + 16), (int *)(*(int *)((char *)&tensQuad + i * 4) + 24), (int *)(*(int *)((char *)&tensQuad + i * 4) + 32), (int)battleWorkA, battleWorkC);
        *battleWorkA = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 16) - *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 8);
        if (*battleWorkA < battlePixelScale * 8) {
            if (!i) {
                *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 8) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 16) - battlePixelScale * 7;
                *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 24) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 32) - battlePixelScale * 7;
            } else {
                *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 16) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 8) + battlePixelScale * 7;
                *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 32) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 24) + battlePixelScale * 7;
            }
            *battleWorkE = 1;
        }
        *battleWorkA = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 26) - *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 10);
        if (*battleWorkA < battlePixelScale * 8) {
            *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 18) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 26) - battlePixelScale * 8;
            *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 10) = *(s16 *)((char *)*(int *)((char *)&tensQuad + i * 4) + 18);
            *battleWorkF = 1;
        }
    }
    if (*battleWorkE == 1 && *battleWorkF == 1) {
        if (battleResolutionMode == 2) {
            textureColumn = (tens + 17) * 8 * 2 - 256;
            tensQuad->u0 = textureColumn;
            tensQuad->v0 = 0;
            tensQuad->u1 = textureColumn + 14;
            tensQuad->v1 = 0;
            tensQuad->u2 = textureColumn;
            tensQuad->v2 = 16;
            tensQuad->u3 = textureColumn + 14;
            tensQuad->v3 = 16;
            textureColumn = (units + 17) * 8 * 2 - 256;
            secondQuad->u0 = textureColumn;
            secondQuad->v0 = 0;
            secondQuad->u1 = textureColumn + 14;
            secondQuad->v1 = 0;
            secondQuad->u2 = textureColumn;
            secondQuad->v2 = 16;
            secondQuad->u3 = textureColumn + 14;
            secondQuad->v3 = 16;
        } else {
            textureColumn = tens * 8 + 136;
            tensQuad->u0 = textureColumn;
            tensQuad->v0 = 0;
            tensQuad->u1 = textureColumn + 7;
            tensQuad->v1 = 0;
            tensQuad->u2 = textureColumn;
            tensQuad->v2 = 8;
            tensQuad->u3 = textureColumn + 7;
            tensQuad->v3 = 8;
            textureColumn = units * 8 + 136;
            secondQuad->u0 = textureColumn;
            secondQuad->v0 = 0;
            secondQuad->u1 = textureColumn + 7;
            secondQuad->v1 = 0;
            secondQuad->u2 = textureColumn;
            secondQuad->v2 = 8;
            secondQuad->u3 = textureColumn + 7;
            secondQuad->v3 = 8;
        }
    } else if (battleResolutionMode == 2) {
        textureColumn = (tens + 17) * 8 * 2 - 256;
        tensQuad->u0 = textureColumn;
        tensQuad->v0 = 0;
        tensQuad->u1 = textureColumn + 14;
        tensQuad->v1 = 0;
        tensQuad->u2 = textureColumn;
        tensQuad->v2 = 14;
        tensQuad->u3 = textureColumn + 14;
        tensQuad->v3 = 14;
        textureColumn = (units + 17) * 8 * 2 - 256;
        secondQuad->u0 = textureColumn;
        secondQuad->v0 = 0;
        secondQuad->u1 = textureColumn + 14;
        secondQuad->v1 = 0;
        secondQuad->u2 = textureColumn;
        secondQuad->v2 = 14;
        secondQuad->u3 = textureColumn + 14;
        secondQuad->v3 = 14;
    } else {
        textureColumn = tens * 8 + 136;
        tensQuad->u0 = textureColumn;
        tensQuad->v0 = 0;
        tensQuad->u1 = textureColumn + 7;
        tensQuad->v1 = 0;
        tensQuad->u2 = textureColumn;
        tensQuad->v2 = 7;
        tensQuad->u3 = textureColumn + 7;
        tensQuad->v3 = 7;
        textureColumn = units * 8 + 136;
        secondQuad->u0 = textureColumn;
        secondQuad->v0 = 0;
        secondQuad->u1 = textureColumn + 7;
        secondQuad->v1 = 0;
        secondQuad->u2 = textureColumn;
        secondQuad->v2 = 7;
        secondQuad->u3 = textureColumn + 7;
        secondQuad->v3 = 7;
    }
    depthCur >>= 2;
    firstCorner = GetScreenCorner(0);
    ((int (*)(int, int))SetPrimitiveDepth)(firstCorner->screenZ, firstCorner->inverseW);
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive((PsxPacket *)secondQuad);
    }
    tensCorner = GetScreenCorner(0);
    ((int (*)(int, int))SetPrimitiveDepth)(tensCorner->screenZ, tensCorner->inverseW);
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive((PsxPacket *)tensQuad);
    }
    secondQuad++;
    return secondQuad;
}

/* WHAT IT DOES: Draws a rectangle of the battle's own picture sheet at a place on the screen.
 * HOW: In high resolution the sheet is doubled and spread over several textures, so the size
 *      and the place in the sheet are doubled and one of three textures is chosen. Then one
 *      quad is written straight into the sprite, with depth 0.1. Bit 1 of the options chooses
 *      palette 4 instead of 7.
 * Entry: a depth place that is not read, the place on the screen, the column and row in the
 *        sheet, the width and height, the options.
 * Exit: always 0; the quad is added. */
/* @implements 0x005BAFB8 ff7 DrawBattleSheetRect */
PsxTexturedPacket *DrawBattleSheetRect(int depthPlace, s16 xArg, s16 yArg, s16 column, s16 row, s16 width, s16 height, s16 options)
{
    int heightD;
    int topD;
    int ownWidthRight;
    int xRight;
    int heightCNow;
    int yC;
    int theXLeft;
    int thisYUpper;
    int ownWidthUpper;
    int xUpper;
    int yFirst;
    int thisXFirst;
    int sheetHeight;
    int columnCount;
    int sheetRow;
    int sheetColumn;
    ScreenVertex *cornerD;
    ScreenVertex *cornerC;
    ScreenVertex *upperRight;
    ScreenVertex *cornerA;
    float uSizeValue;
    float vSizeLocal;
    float ownU;
    float vStart;
    DrawingList *sheet;

    sheet = (DrawingList *)*(int *)((char *)battleResources + 44);
    if (!IsPrimitiveDrawingOn()) {
        return 0;
    }
    if (battleResolutionMode == 2) {
        width <<= 1;
        height <<= 1;
        column = column * 2;
        if (column > 255) {
            column = column - 256;
            row = row * 2;
            if (row > 255) {
                sheet = battleResources->windowPictureD;
                row = row - 256;
            }
        } else {
            row = row * 2;
            if (row > 255) {
                sheet = battleResources->windowPictureC;
                row = row - 256;
            }
        }
    }
    if (sheet && ReserveSpritePrimitives(1, sheet)) {
        sheetColumn = column;
        ownU = (float)sheetColumn * sheet->texelWidth;
        sheetRow = row;
        vStart = (float)sheetRow * sheet->texelHeight;
        columnCount = width;
        uSizeValue = (float)columnCount * sheet->texelWidth;
        sheetHeight = height;
        vSizeLocal = (float)sheetHeight * sheet->texelHeight;
        cornerA = sheet->currentVertices;
        thisXFirst = xArg;
        cornerA->x = (float)thisXFirst;
        yFirst = yArg;
        cornerA->y = (float)yFirst;
        *(float *)&cornerA->z = 0.1f;
        *(float *)&cornerA->rhw = 1.0f;
        *(int *)((char *)cornerA + 16) = -1;
        *(float *)&cornerA->specular = -1.7014118e+38f;
        *(float *)&cornerA->u = ownU;
        *(float *)&cornerA->v = vStart;
        upperRight = sheet->currentVertices + 1;
        xUpper = xArg;
        upperRight->x = (float)xUpper + (float)(ownWidthUpper = width);
        thisYUpper = yArg;
        upperRight->y = (float)thisYUpper;
        upperRight->z = 0x3dcccccd;
        upperRight->rhw = 0x3f800000;
        upperRight->colour = -1;
        upperRight->specular = -0x1000000;
        *(float *)&upperRight->u = ownU + uSizeValue;
        upperRight->v = *(int *)&vStart;
        cornerC = sheet->currentVertices + 2;
        theXLeft = xArg;
        cornerC->x = (float)theXLeft;
        yC = yArg;
        cornerC->y = (float)yC + (float)(heightCNow = height);
        cornerC->z = 0x3dcccccd;
        cornerC->rhw = 0x3f800000;
        cornerC->colour = -1;
        cornerC->specular = -0x1000000;
        cornerC->u = *(int *)&ownU;
        *(float *)&cornerC->v = vStart + vSizeLocal;
        cornerD = sheet->currentVertices + 3;
        xRight = xArg;
        cornerD->x = (float)xRight + (float)(ownWidthRight = width);
        topD = yArg;
        cornerD->y = (float)topD + (float)(heightD = height);
        cornerD->z = 0x3dcccccd;
        cornerD->rhw = 0x3f800000;
        cornerD->colour = -1;
        cornerD->specular = -0x1000000;
        *(float *)&cornerD->u = ownU + uSizeValue;
        *(float *)&cornerD->v = vStart + vSizeLocal;
        if (!(options & 1)) {
            *sheet->currentPalette = 7;
            sheet->lastPalette = 7;
        } else {
            *sheet->currentPalette = 4;
            sheet->lastPalette = 4;
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws the mark over the actor whose turn it is.
 * HOW: Only while the battle picture runs, no effect has the camera and the mark is not hidden.
 *      It is left out when the actor's mark is not on the screen.
 * Entry: the actor.
 * Exit: nothing; the mark is drawn. */
/* @implements 0x005BB2EA ff7 DrawActorTurnMarker */
void DrawActorTurnMarker(s8 actor)
{
    if (battleShowState == 4 && (!cinematicEffectActive && !turnMarkerHidden)) {
        if (actorScreenPlaces[actor].markX == -1 && actorScreenPlaces[actor].markY == -1) {
        } else {
            battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, actorScreenPlaces[actor].markX + 3, actorScreenPlaces[actor].markY - 14, 0, 208, 48, 16, 0);
        }
    }
}

/* WHAT IT DOES: Task that shows the number of a hit over its target for eleven frames.
 * HOW: In the first frame it notes the place of the body part that effects are aimed at. After
 *      that it projects this place in each frame and adds a small bounce from a table. The
 *      number is kept away from the edges of the battle picture, 24 pixels sideways and 16 up
 *      and down, twice that in high resolution.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the number is drawn. */
/* @implements 0x005BB380 ff7 HitNumberTask */
void HitNumberTask(void)
{
    int marginY;
    int edgeX;
    float originX;
    float theOriginY;
    float pointZ;
    float myScreenX;
    float screenY;
    int unusedNow[2];
    int clipped[4];
    int ownViewMatrix[16];
    PictureEffectTask *oneTask;

    oneTask = (PictureEffectTask *)&drawTasks[currentDrawTask];
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        oneTask->frame = 1;
        oneTask->x = 11;
        oneTask->stepX = 0;
        *battleWorkA = battleActorStates[oneTask->numberActor].centerPart;
        GetActorBonePosition(oneTask->numberActor, *battleWorkA, (PointWork *)(oneTask->numberActor * 116 + (int)hitNumberPlaces));
        actorLooks[oneTask->numberActor].numberTurnZ = 0;
        actorLooks[oneTask->numberActor].numberTurnY = 0;
        actorLooks[oneTask->numberActor].numberTurnX = 0;
        actorLooks[oneTask->numberActor].numberParentMatrix = (PsxMatrixNode *)stagePartMatrices;
        break;
    case 1:
        if (!oneTask->x) {
            oneTask->state = 0xffff;
        } else {
            PsxRotMatrixYXZ((EffectScratchVector *)(oneTask->numberActor * 116 + (int)&actorLooks[0].numberTurnX), (PsxMatrix *)(oneTask->numberActor * 116 + (int)hitNumberMatrices));
            ApplyChildMatrix((PsxMatrixNode *)(oneTask->numberActor * 116 + (int)hitNumberMatrices));
            PsxMatrixToTransposedFloat(PsxGetMatrix(), (Matrix4 *)ownViewMatrix);
            originX = (float)hitNumberOriginX;
            theOriginY = (float)hitNumberOriginY;
            pointZ = (float)hitNumberOriginZ;
            if (ProjectPointToScreen((Matrix4 *)ownViewMatrix, (int)&originX, (ClipPoint *)clipped, (ScreenPoint *)&myScreenX)) {
                oneTask->y = (int)myScreenX;
                oneTask->valueA = (int)screenY;
                oneTask->z = oneTask->valueA - hitNumberBounce[oneTask->stepX] * 2;
                switch (battleResolutionMode) {
                case 0:
                case 1:
                    edgeX = 24;
                    marginY = 16;
                    break;
                case 2:
                    edgeX = 48;
                    marginY = 32;
                }
                if (oneTask->y < *(int *)&battleViewX + edgeX) {
                    oneTask->y = *(int *)&battleViewX + edgeX;
                }
                if (oneTask->y > battleViewRight - edgeX) {
                    oneTask->y = battleViewRight - edgeX;
                }
                if (oneTask->z < *(int *)&battleViewY + marginY) {
                    oneTask->z = *(int *)&battleViewY + marginY;
                }
                if (oneTask->z > battleViewBottom - marginY) {
                    oneTask->z = battleViewBottom - marginY;
                }
                DrawHitNumber(oneTask->y, oneTask->z, oneTask->stepY, hitNumberBounce[oneTask->stepX++], oneTask->valueB);
            }
            drawTasks[currentDrawTask].framesLeft--;
        }
    }
}

/* WHAT IT DOES: Draws the number of a hit, or the word that stands in its place.
 * HOW: -1, -2 and -3 are words of the picture sheet, the last one made of two pieces; -1 is the
 *      one for a miss. All other numbers are drawn from the last digit to the first, nine
 *      battle pixels apart and centred. Bit 4 of the flags adds the small sign for MP. The
 *      first, second and fourth parameters are not read, since the place is taken from the
 *      task.
 * Entry: the place on the screen, the number, the bounce, the flags of the hit.
 * Exit: nothing; the number is drawn. */
/* @implements 0x005BB6C6 ff7 DrawHitNumber */
void DrawHitNumber(s16 screenX, s16 screenY, s16 amount, s16 bounce, s16 flags)
{
    int index;
    int across;
    OverlayTask *task;

    task = &drawTasks[currentDrawTask];
    *battleWorkC = GetHitNumberDigits(amount, &hitNumberColumns[0]);
    switch (amount) {
    case -1:
        battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor - battlePixelScale * 12, task->valueA, 128, 136, 24, 11, flags);
        break;
    case -2:
        battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor - battlePixelScale * 16, task->valueA, 32, 224, 32, 10, flags);
        break;
    case -3:
        battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor - battlePixelScale * 24, task->valueA, 32, 234, 32, 10, flags);
        battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor + battlePixelScale * 8, task->valueA, 32, 244, 18, 10, flags);
        break;
    default:
        across = *battleWorkC * 8 / 2 * battlePixelScale;
        if (flags & 4) {
            battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor + across + battlePixelScale, task->valueA + battlePixelScale * 6, 128, 147, 15, 5, flags);
        }
        for (index = 0; index < *battleWorkC; index++) {
            battlePacketPointer = DrawBattleSheetRect(battleOrderingTable + 0x4084, task->actor - battlePixelScale * 8 + across, task->valueA, hitNumberColumns[3 - index], 136, 8, 11, flags);
            across -= battlePixelScale * 9;
        }
    }
}

/* WHAT IT DOES: Turns the number of a hit into places in the picture sheet.
 * HOW: Each of the four digits gives a column, 152 for a zero and 8 more for each further
 *      digit. Zeros in front are cleared.
 * Entry: the number, the list to fill.
 * Exit: the number of digits to draw, at least 1. */
/* @implements 0x005BB939 ff7 GetHitNumberDigits */
s8 GetHitNumberDigits(s16 amount, s16 *columns)
{
    int i;

    for (i = 0; i < 4; i++) {
        columns[(3 - i)] = amount % 10 * 8;
        amount = amount / 10;
        columns[(3 - i)] += 152;
    }
    for (i = 0; i < 3; i++) {
        if (columns[i] == 152) {
            columns[i] = 0;
        } else {
            return 4 - i;
        }
    }
    return 1;
}

/* WHAT IT DOES: Task that lets a dying actor vanish in red while its points turn about the
 *      upright axis.
 * HOW: In the first frame it sets 14 frames, plays the sound, holds the actor's animation,
 *      colours it red and makes it half transparent. Every frame then runs the step of this way
 *      of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BB9F2 ff7 VanishTurningTask */
void VanishTurningTask(void)
{
    int actor;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 14;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 22, effectTasks[currentEffectTask].y);
        actorLooks[actor].speedState = 3;
        battleActorStates[actor].red = 248;
        battleActorStates[actor].green = 0;
        battleActorStates[actor].blue = 0;
        battleActorStates[actor].transparency = 0x800;
        MakeActorTransparent(actor);
        StepVanishTurning(currentEffectTask);
        break;
    case 1:
        StepVanishTurning(currentEffectTask);
    }
}

/* WHAT IT DOES: Plays the sound of an actor that vanishes, from the side on which it stands.
 * HOW: The place on the screen, 0 to 319, is turned into a side from 0 to 127. Nothing is
 *      played when the switch is off.
 * Entry: the actor, the sound, the switch.
 * Exit: nothing; the sound is played. */
/* @implements 0x005BBB0C ff7 PlayVanishSound */
void PlayVanishSound(s8 actor, s16 sound, s8 withSound)
{
    if (withSound) {
        RunSoundCommand(42, actorScreenPlaces[actor].screenX / 5 * 2 & 0x7f, sound, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Does one frame of the vanishing in red with points that turn about the upright
 *      axis.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales,
 *      its script is marked as idle and it goes back to its start place. In the other frames it
 *      becomes more transparent and less red, and the points turn by 22.5 degrees.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BBB4E ff7 StepVanishTurning */
void StepVanishTurning(s8 slot)
{
    int actor;
    int unused;

    actor = effectTasks[slot].z;
    if (!effectTasks[slot].x) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
        actorLooks[actor].speedState = 0;
        ResetActorPlace(actor);
    } else {
        battleActorStates[actor].transparency += 128;
        battleActorStates[actor].red -= 16;
        battleActorStates[actor].vertexEffectOn = 1;
        battleActorStates[actor].vertexTurnY += 22.5f;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task that lets a dying actor vanish in red, the normal way.
 * HOW: In the first frame it sets 14 frames, plays the sound, colours the actor red and makes
 *      it half transparent. Every frame then runs the step of this way of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BBC94 ff7 VanishRedTask */
void VanishRedTask(void)
{
    int actor;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 14;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 22, effectTasks[currentEffectTask].y);
        battleActorStates[actor].red = 248;
        battleActorStates[actor].green = 0;
        battleActorStates[actor].blue = 0;
        battleActorStates[actor].transparency = 0x800;
        MakeActorTransparent(actor);
        StepVanishRed(currentEffectTask);
        break;
    case 1:
        StepVanishRed(currentEffectTask);
    }
}

/* WHAT IT DOES: Does one frame of the normal vanishing in red.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales,
 *      its script is marked as idle and it goes back to its start place. In the other frames it
 *      becomes more transparent and less red.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BBDA2 ff7 StepVanishRed */
void StepVanishRed(s8 slot)
{
    int actor;

    actor = effectTasks[slot].z;
    if (!effectTasks[slot].x) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
        ResetActorPlace(actor);
    } else {
        battleActorStates[actor].transparency += 128;
        battleActorStates[actor].red -= 16;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task that lets an actor vanish while its points turn in all directions and
 *      rise.
 * HOW: In the first frame it sets 14 frames, plays the sound, takes the red part of the colour
 *      from the task and makes the actor half transparent. Every frame then runs the step of
 *      this way of vanishing.
 * Entry: none; the number of the actor, the red part and the sound switch come from the running
 *        actor task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BBEA1 ff7 VanishScatterTask */
void VanishScatterTask(void)
{
    int who;

    switch (actorTasks[currentActorTask].phase) {
    case 0:
        actorTasks[currentActorTask].framesLeft = 14;
        actorTasks[currentActorTask].phase++;
        who = actorTasks[currentActorTask].actor;
        PlayVanishSound(who, 22, actorTasks[currentActorTask].value0);
        battleActorStates[who].transparency = 0x800;
        battleActorStates[who].red = actorTasks[currentActorTask].otherActor;
        battleActorStates[who].green = 0;
        battleActorStates[who].blue = 0;
        MakeActorTransparent(who);
        StepVanishScatter(currentActorTask);
        break;
    case 1:
        StepVanishScatter(currentActorTask);
    }
}

/* WHAT IT DOES: Moves an actor on by one frame of the vanishing with points that turn in all
 *      directions and rise.
 * HOW: Each frame makes the actor more transparent, counts the red part of its colour down by
 *      16, turns the points by 22.5 degrees about all three axes and lifts them by a step from
 *      a table. On the last frame the task ends, the flags of the actor are cleared and it goes
 *      back to its start place.
 * Entry: the slot of the actor task.
 * Exit: nothing; the record of the actor is changed. */
/* @implements 0x005BBFBD ff7 StepVanishScatter */
void StepVanishScatter(s8 slot)
{
    int who;
    int unused;

    who = actorTasks[slot].actor;
    if (!actorTasks[slot].framesLeft) {
        actorTasks[slot].state = 0xffff;
        battleActorStates[who].displayFlags = battleActorStates[who].displayFlags & ~0x80;
        actorLooks[who].flags = actorLooks[who].flags & ~0x20;
        battleActorStates[who].scriptIdle = 1;
        ResetActorPlace(who);
    } else {
        battleActorStates[who].transparency += 128;
        if (battleActorStates[who].red) {
            battleActorStates[who].red -= 16;
        }
        battleActorStates[who].vertexEffectOn = 1;
        battleActorStates[who].vertexShiftY += vanishLiftSteps[actorTasks[slot].framesLeft];
        battleActorStates[who].vertexTurnX += 22.5f;
        battleActorStates[who].vertexTurnY += 22.5f;
        battleActorStates[who].vertexTurnZ += 22.5f;
        actorTasks[slot].framesLeft--;
    }
}

/* WHAT IT DOES: Task that lets a dying actor vanish in red while it is pressed flat.
 * HOW: In the first frame it sets 14 frames, plays the sound, colours the actor red and makes
 *      it half transparent. Every frame then runs the step of this way of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC18F ff7 VanishFlattenTask */
void VanishFlattenTask(void)
{
    int actor;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 14;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 22, effectTasks[currentEffectTask].y);
        battleActorStates[actor].red = 248;
        battleActorStates[actor].green = 0;
        battleActorStates[actor].blue = 0;
        battleActorStates[actor].transparency = 0x800;
        MakeActorTransparent(actor);
        StepVanishFlatten(currentEffectTask);
        break;
    case 1:
        StepVanishFlatten(currentEffectTask);
    }
}

/* WHAT IT DOES: Does one frame of the vanishing in which the actor is pressed flat.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales,
 *      its script is marked as idle and it goes back to its start place. In the other frames it
 *      becomes more transparent and less red, wider by a sixteenth and lower by a sixteenth.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC29D ff7 StepVanishFlatten */
void StepVanishFlatten(s8 slot)
{
    int actor;

    actor = effectTasks[slot].z;
    if (!effectTasks[slot].x) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
        ResetActorPlace(actor);
    } else {
        battleActorStates[actor].transparency += 128;
        battleActorStates[actor].red -= 16;
        actorLooks[actor].scaleX += 256;
        actorLooks[actor].scaleY -= 256;
        actorLooks[actor].scaleZ += 256;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task that lets an actor vanish slowly, shaking, with flashes of the screen.
 * HOW: In the first frame it sets 64 frames, plays sound 448, starts the task that shakes the
 *      actor, colours it red and makes it half transparent. Every frame then runs the step of
 *      this way of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC3FC ff7 VanishBossTask */
void VanishBossTask(void)
{
    int actor;
    int shakeSlot;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 64;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 448, effectTasks[currentEffectTask].y);
        shakeSlot = StartDrawTask((int)ShakeVanishingBossTask);
        drawTasks[shakeSlot].valueA = actor;
        drawTasks[shakeSlot].framesLeft = 64;
        drawTasks[shakeSlot].eventNumber = battleActorStates[actor].z;
        battleActorStates[actor].red = 255;
        battleActorStates[actor].green = 0;
        battleActorStates[actor].blue = 0;
        battleActorStates[actor].transparency = 0x800;
        MakeActorTransparent(actor);
        StepVanishBoss(currentEffectTask);
        break;
    case 1:
        StepVanishBoss(currentEffectTask);
    }
}

/* WHAT IT DOES: Task that shakes an actor that vanishes slowly and flashes the screen.
 * HOW: The actor stands 64 in front of its place in one frame and 64 behind it in the next. The
 *      screen flashes in the first frame and six frames later.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the actor is moved. */
/* @implements 0x005BC55C ff7 ShakeVanishingBossTask */
void ShakeVanishingBossTask(void)
{
    int slot;
    int thisActor;

    thisActor = drawTasks[currentDrawTask].valueA;
    slot = currentDrawTask;
    if (!drawTasks[slot].framesLeft) {
        drawTasks[slot].state = 0xffff;
    } else {
        if (drawTasks[slot].framesLeft == 58 || drawTasks[slot].framesLeft == 64) {
            battlePacketPointer = AddScreenColour(250, 250, 250);
        }
        if (drawTasks[slot].framesLeft & 1) {
            battleActorStates[thisActor].z = drawTasks[slot].eventNumber + 64;
        } else {
            battleActorStates[thisActor].z = drawTasks[slot].eventNumber - 64;
        }
        drawTasks[slot].framesLeft--;
    }
}

/* WHAT IT DOES: Does one frame of the slow vanishing.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales,
 *      its script is marked as idle and it goes back to its start place. In the other frames it
 *      becomes more transparent and less red, in 64 small steps. The task ends when one frame
 *      is left, not none, and the actor is then set to invisible.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC65D ff7 StepVanishBoss */
void StepVanishBoss(s8 slot)
{
    int actor;

    actor = effectTasks[slot].z;
    if (effectTasks[slot].x == 1) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
        battleActorStates[actor].red = 0;
        battleActorStates[actor].transparency = 0x1000;
        ResetActorPlace(actor);
    } else {
        battleActorStates[actor].transparency += 32;
        battleActorStates[actor].red -= 4;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task that lets an actor vanish as a turning silhouette without width.
 * HOW: In the first frame it sets 16 frames, plays the sound, colours the actor grey and leaves
 *      it solid. Every frame then runs the step of this way of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC782 ff7 VanishThinSpinTask */
void VanishThinSpinTask(void)
{
    int actor;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 16;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 22, effectTasks[currentEffectTask].y);
        battleActorStates[actor].red = 128;
        battleActorStates[actor].green = 128;
        battleActorStates[actor].blue = 128;
        battleActorStates[actor].transparency = 0;
        MakeActorTransparent(actor);
        StepVanishThinSpin(currentEffectTask);
        break;
    case 1:
        StepVanishThinSpin(currentEffectTask);
    }
}

/* WHAT IT DOES: Does one frame of the vanishing as a turning silhouette without width.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales
 *      and its script is marked as idle; it does not go back to its start place. In the other
 *      frames it becomes more transparent and darker, its width is 0 and it turns by a
 *      sixteenth of a full turn.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BC890 ff7 StepVanishThinSpin */
void StepVanishThinSpin(s8 slot)
{
    int actor;

    actor = effectTasks[slot].z;
    if (!effectTasks[slot].x) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
    } else {
        battleActorStates[actor].transparency += 128;
        battleActorStates[actor].red -= 8;
        battleActorStates[actor].green -= 8;
        battleActorStates[actor].blue -= 8;
        actorLooks[actor].scaleX = 0;
        actorLooks[actor].scaleY = 0x1000;
        actorLooks[actor].scaleZ = 0x1000;
        battleActorStates[actor].turnY += 256;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task that lets an actor vanish as a silhouette without depth that rises.
 * HOW: In the first frame it sets 16 frames, plays the sound, colours the actor grey and leaves
 *      it solid. Every frame then runs the step of this way of vanishing.
 * Entry: none; the number of the actor and the sound switch come from the running effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BCA1A ff7 VanishRiseTask */
void VanishRiseTask(void)
{
    int actor;

    switch (effectTasks[currentEffectTask].frame) {
    case 0:
        effectTasks[currentEffectTask].x = 16;
        effectTasks[currentEffectTask].frame++;
        actor = effectTasks[currentEffectTask].z;
        PlayVanishSound(actor, 22, effectTasks[currentEffectTask].y);
        battleActorStates[actor].red = 128;
        battleActorStates[actor].green = 128;
        battleActorStates[actor].blue = 128;
        battleActorStates[actor].transparency = 0;
        MakeActorTransparent(actor);
        StepVanishRise(currentEffectTask);
        break;
    case 1:
        StepVanishRise(currentEffectTask);
    }
}

/* WHAT IT DOES: Does one frame of the vanishing as a silhouette without depth that rises.
 * HOW: On the last frame the task ends, the actor loses its vanishing flag and its own scales
 *      and its script is marked as idle; it does not go back to its start place. In the other
 *      frames it becomes more transparent and darker, its depth is 0 and it rises by 128.
 * Entry: the slot of the effect task.
 * Exit: nothing; the actor is changed. */
/* @implements 0x005BCB28 ff7 StepVanishRise */
void StepVanishRise(s8 slot)
{
    int actor;

    actor = effectTasks[slot].z;
    if (!effectTasks[slot].x) {
        effectTasks[slot].state = 0xffff;
        battleActorStates[actor].displayFlags = battleActorStates[actor].displayFlags & ~0x80;
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x20;
        battleActorStates[actor].scriptIdle = 1;
    } else {
        battleActorStates[actor].transparency += 128;
        battleActorStates[actor].red -= 8;
        battleActorStates[actor].green -= 8;
        battleActorStates[actor].blue -= 8;
        actorLooks[actor].scaleX = 0x1000;
        actorLooks[actor].scaleY = 0x1000;
        actorLooks[actor].scaleZ = 0;
        battleActorStates[actor].y -= 128;
        effectTasks[slot].x--;
    }
}

/* WHAT IT DOES: Task of the battle that covers the screen more and more until nothing of the
 *      picture is left.
 * HOW: Raises the level by 16 for 15 frames and then holds it at 255; the task does not end by
 *      itself. The cover is drawn with the routine that lays black over the screen, for which
 *      only the red part counts as the strength.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the cover is drawn. */
/* @implements 0x005BCCB2 ff7 FadeToBlackTask */
void FadeToBlackTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].frame = 1;
        drawTasks[currentDrawTask].framesLeft = 15;
        drawTasks[currentDrawTask].valueA = 16;
        screenFlashOn = 1;
        screenFadeBlue = 0;
        screenFadeGreen = screenFadeBlue;
        screenFadeRed = screenFadeGreen;
        if (screenCoversOn) {
            battlePacketPointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
        }
        screenFadeRed += drawTasks[currentDrawTask].valueA;
        screenFadeBlue = screenFadeRed;
        screenFadeGreen = screenFadeBlue;
        drawTasks[currentDrawTask].framesLeft--;
        break;
    case 1:
        if (!drawTasks[currentDrawTask].framesLeft) {
            drawTasks[currentDrawTask].frame = 2;
            screenFadeBlue = 255;
            screenFadeGreen = screenFadeBlue;
            screenFadeRed = screenFadeGreen;
            if (screenCoversOn) {
                battlePacketPointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
            }
        } else {
            if (screenCoversOn) {
                battlePacketPointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
            }
            screenFadeRed += drawTasks[currentDrawTask].valueA;
            screenFadeBlue = screenFadeRed;
            screenFadeGreen = screenFadeBlue;
            drawTasks[currentDrawTask].framesLeft--;
        }
        break;
    case 2:
        if (screenCoversOn) {
            battlePacketPointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
        }
    }
}

/* WHAT IT DOES: Task that moves the shaded bands over the screen at the start of a battle.
 * HOW: Sets 21 frames and the place of the lower band in the first frame, then draws the bands
 *      in each frame.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the bands are drawn. */
/* @implements 0x005BCF0D ff7 CloseScreenBandsTask */
void CloseScreenBandsTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].framesLeft = 21;
        drawTasks[currentDrawTask].frame++;
        drawTasks[currentDrawTask].valueA = battlePixelScale * 83;
        drawTasks[currentDrawTask].eventNumber = 0;
        DrawScreenBands(currentDrawTask);
        break;
    case 1:
        DrawScreenBands(currentDrawTask);
    }
}

/* WHAT IT DOES: Draws the shaded bands for one frame and moves them apart.
 * HOW: The upper band is solid for 50 battle pixels and fades out over 33. The lower band fades
 *      in over 33 and is solid down to the edge of the picture. Both move away from the middle
 *      by four battle pixels in each frame, so the picture is uncovered from the middle.
 * Entry: the slot of the draw task.
 * Exit: nothing; the bands are drawn and moved. */
/* @implements 0x005BCFC0 ff7 DrawScreenBands */
void DrawScreenBands(s16 slot)
{
    int shadeHeight;
    int thisSolidHeight;

    if (!drawTasks[slot].framesLeft) {
        drawTasks[slot].state = 0xffff;
    } else {
        if (screenCoversOn) {
            battlePacketPointer = (PsxTexturedPacket *)DrawShadedBand(battleViewX, drawTasks[slot].eventNumber + *(int *)&battleViewY, battleViewWidth, battlePixelScale * 50, (ScreenBandShade *)bandShadeSolid);
            battlePacketPointer = (PsxTexturedPacket *)DrawShadedBand(battleViewX, drawTasks[slot].eventNumber + battlePixelScale * 50 + *(int *)&battleViewY, battleViewWidth, battlePixelScale * 33, (ScreenBandShade *)bandShadeFadeOut);
            thisSolidHeight = *(int *)&battleViewHeight - (drawTasks[slot].valueA + battlePixelScale * 33);
            if (thisSolidHeight > 0) {
                battlePacketPointer = (PsxTexturedPacket *)DrawShadedBand(battleViewX, drawTasks[slot].valueA + *(int *)&battleViewY, battleViewWidth, battlePixelScale * 33, (ScreenBandShade *)bandShadeFadeIn);
                battlePacketPointer = (PsxTexturedPacket *)DrawShadedBand(battleViewX, drawTasks[slot].valueA + battlePixelScale * 33 + *(int *)&battleViewY, battleViewWidth, thisSolidHeight, (ScreenBandShade *)bandShadeSolid);
            } else {
                shadeHeight = battlePixelScale * 33 + thisSolidHeight;
                if (shadeHeight > 0) {
                    battlePacketPointer = (PsxTexturedPacket *)DrawShadedBand(battleViewX, drawTasks[slot].valueA + *(int *)&battleViewY, battleViewWidth, shadeHeight, (ScreenBandShade *)bandShadeFadeIn);
                }
            }
            drawTasks[slot].valueA += battlePixelScale * 4;
            drawTasks[slot].eventNumber -= battlePixelScale * 4;
        }
        drawTasks[slot].framesLeft--;
    }
}

/* WHAT IT DOES: Draws a black rectangle whose strength runs from the top edge to the bottom
 *      edge.
 * HOW: Builds a packet of a face with four black corners. The two upper corners get the first
 *      strength, the two lower ones the second.
 * Entry: the place, the width and height, the two strengths.
 * Exit: the drawing packet. */
/* @implements 0x005BD200 ff7 DrawShadedBand */
PsxShadedQuadBytes *DrawShadedBand(s16 x, s16 y, s16 width, s16 height, ScreenBandShade *bandShade)
{
    u8 codeCopyKept[4];
    PsxShadedQuadBytes *packet;
    ScreenBandShade *shade;

    battlePacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    packet = (PsxShadedQuadBytes *)battlePacketPointer;
    packet->tag = packet->tag & 0xffffff | 0x8000000;
    packet->code = 56;
    if (1) {
        packet->code = packet->code | 2;
        codeCopyKept[3] = packet->code;
    } else {
        packet->code = packet->code & ~0x2;
        codeCopyKept[3] = packet->code;
    }
    SetPrimitiveBlendMode(0);
    UseExtraPrimitiveSprites(1);
    shade = bandShade;
    SetPrimitiveCornerAlphas(shade->upperStrength, shade->upperStrength, shade->lowerStrength, shade->lowerStrength);
    packet->red0 = 0;
    packet->green0 = 0;
    packet->blue0 = 0;
    packet->red1 = 0;
    packet->green1 = 0;
    packet->blue1 = 0;
    packet->red2 = 0;
    packet->green2 = 0;
    packet->blue2 = 0;
    packet->red3 = 0;
    packet->green3 = 0;
    packet->blue3 = 0;
    packet->x0 = x;
    packet->y0 = y;
    packet->x1 = x + width;
    packet->y1 = y;
    packet->x2 = x;
    packet->y2 = y + height;
    packet->x3 = x + width;
    packet->y3 = y + height;
    SetPrimitiveDepth(0.0f, 1.0f);
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    return packet;
}

/* WHAT IT DOES: Brightens the whole battle picture by a colour.
 * HOW: Draws the cover for the screen with the way of blending 1 and depth 0.1.
 * Entry: red, green and blue.
 * Exit: the drawing packet. */
/* @implements 0x005BD3A6 ff7 AddScreenColour */
PsxTexturedPacket *AddScreenColour(u8 red, u8 green, u8 blue)
{
    return (PsxTexturedPacket *)DrawScreenCover(red, green, blue, 1, 0x3dcccccd);
}

/* WHAT IT DOES: Lays black over the whole battle picture.
 * HOW: Draws the cover for the screen in way 2, at depth 0. Only the first value counts, as the
 *      strength of the black.
 * Entry: the strength, two values that change nothing.
 * Exit: the drawing packet. */
/* @implements 0x005BD3C6 ff7 CoverScreenWithBlack */
PsxTexturedPacket *CoverScreenWithBlack(u8 strength, u8 unusedGreen, u8 unusedBlue)
{
    return (PsxTexturedPacket *)DrawScreenCover(strength, unusedGreen, unusedBlue, 2, 0);
}

/* WHAT IT DOES: Draws a face over the whole battle picture, either to brighten it or to darken
 *      it.
 * HOW: Way 2 draws a black face with the red part as its strength. Every other way draws a face
 *      of the given colour. The face reaches one pixel over the right and the lower edge.
 * Entry: red, green and blue, the way, the depth as the bits of a float.
 * Exit: the drawing packet. */
/* @implements 0x005BD3E3 ff7 DrawScreenCover */
PsxPacket *DrawScreenCover(u8 redArg, u8 greenArg, u8 blueArg, s8 coverKind, int depthBits)
{
    u8 codeCopy[4];
    PsxPacket *curPacket;
    int unused;

    battlePacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    curPacket = (PsxPacket *)battlePacketPointer;
    curPacket->tag = curPacket->tag & 0xffffff | 0x5000000;
    curPacket->code = 40;
    if (1) {
        curPacket->code = curPacket->code | 2;
        codeCopy[3] = curPacket->code;
    } else {
        curPacket->code = curPacket->code & ~0x2;
        codeCopy[3] = curPacket->code;
    }
    if (coverKind == 2) {
        SetPrimitiveBlendMode(0);
        UseExtraPrimitiveSprites(1);
        SetPrimitiveAlpha(redArg);
        curPacket->red = 0;
        curPacket->green = 0;
        curPacket->blue = 0;
    } else {
        curPacket->red = redArg;
        curPacket->green = greenArg;
        curPacket->blue = blueArg;
    }
    curPacket->x0 = battleViewX;
    curPacket->y0 = battleViewY;
    curPacket->x1 = battleViewRight + 1;
    curPacket->y1 = battleViewY;
    curPacket->x2 = battleViewX;
    curPacket->y2 = battleViewBottom + 1;
    curPacket->x3 = battleViewRight + 1;
    curPacket->y3 = battleViewBottom + 1;
    ((int (*)(int, int))SetPrimitiveDepth)(depthBits, 0x3f800000);
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive(curPacket);
    }
    return curPacket;
}

/* WHAT IT DOES: Changes an actor into a frog or back when the frog status came or went.
 * HOW: Does nothing when form and status agree. The frog model lies in slot 6 of the loaded
 *      models; without the status the actor gets its own slot back, an enemy slot 0. Then the
 *      data of the model is read again and the animation script started anew. A party member
 *      that is just acting with one of the animations 29 to 33 goes on with animation 16. For
 *      an enemy two locals are handed on that were never set.
 * Entry: the actor.
 * Exit: nothing; model and script of the actor are changed. */
/* @implements 0x005BD559 ff7 UpdateActorFrogForm */
void UpdateActorFrogForm(s8 actor)
{
    BattleModelHeader *enemyHeader;
    int slot;
    int unused;
    BattleModelHeader *header;

    if (actorLooks[actor].statuses & 0x800) {
        if (actorLooks[actor].flags & 0x40) {
            return;
        }
        actorLooks[actor].flags = actorLooks[actor].flags | 0x40;
        actorLooks[actor].modelSlot = 6;
        battleActorStates[actor].actionScript = 5;
    } else {
        if (!(actorLooks[actor].flags & 0x40)) {
            return;
        }
        actorLooks[actor].flags = actorLooks[actor].flags & ~0x40;
        if (actor < 4) {
            actorLooks[actor].modelSlot = actor;
            CountToEightOnFrog(actor);
        } else {
            actorLooks[actor].modelSlot = 0;
            battleActorStates[actor].scriptIdle = 1;
        }
    }
    battleActorStates[actor].requestFlags = battleActorStates[actor].requestFlags | 1;
    if (actor < 4) {
        LoadPlayerActorData(actor);
        if (actor == actingActor && (battleActorStates[actor].actionScript == 29 || (battleActorStates[actor].actionScript == 30 || (battleActorStates[actor].actionScript == 31 || (battleActorStates[actor].actionScript == 32 || battleActorStates[actor].actionScript == 33))))) {
            battleActorStates[actor].scriptIdle = 0;
            battleActorStates[actor].actionScript = 16;
        }
        slot = actorLooks[actor].modelSlot;
        header = (BattleModelHeader *)*(int *)loadedModels[slot];
        battleActorStates[actor].model = loadedModels[slot];
        RunActorScript(actor, (u8 **)((int)header + 104), 0, 0);
    } else {
        LoadEnemyActorData(actor);
        RunEnemyActorScript(actor, slot, enemyHeader);
    }
}

/* WHAT IT DOES: Makes an actor small or gives it its size back when the small status came or
 *      went.
 * HOW: Does nothing when size and status agree. Otherwise it starts a task that changes the
 *      scale by 128 in 16 frames, half the normal size in all.
 * Entry: the actor.
 * Exit: nothing; a draw task is started. */
/* @implements 0x005BD7B7 ff7 UpdateActorSmallForm */
void UpdateActorSmallForm(s8 actorArg)
{
    int slot;

    if (actorLooks[actorArg].statuses & 0x1000) {
        if (actorLooks[actorArg].flags & 0x80) {
            return;
        }
        actorLooks[actorArg].flags = actorLooks[actorArg].flags | 0x80;
        slot = StartDrawTask((int)ScaleActorDrawTask);
        drawTasks[slot].actor = actorArg;
        drawTasks[slot].framesLeft = 16;
        drawTasks[slot].frame = 0xff80;
    } else {
        if (!(actorLooks[actorArg].flags & 0x80)) {
            return;
        }
        actorLooks[actorArg].flags = actorLooks[actorArg].flags & ~0x80;
        slot = StartDrawTask((int)ScaleActorDrawTask);
        drawTasks[slot].actor = actorArg;
        drawTasks[slot].framesLeft = 16;
        drawTasks[slot].frame = 128;
    }
}

/* WHAT IT DOES: Task that changes the size of an actor step by step when the small status comes
 *      or goes.
 * HOW: Adds the step to the scale until the frames are used up.
 * Entry: none; reads the running draw task.
 * Exit: nothing; the scale of the actor is changed. */
/* @implements 0x005BD8DD ff7 ScaleActorDrawTask */
void ScaleActorDrawTask(void)
{
    if (!drawTasks[currentDrawTask].framesLeft) {
        drawTasks[currentDrawTask].state = 0xffff;
    } else {
        battleActorStates[drawTasks[currentDrawTask].actor].scale += drawTasks[currentDrawTask].frame;
        drawTasks[currentDrawTask].framesLeft--;
    }
}

/* WHAT IT DOES: Task that changes the size of an actor step by step and then lets its script go
 *      on.
 * HOW: Adds the step to the scale until the frames are used up, then marks the script of the
 *      actor as idle.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the scale of the actor is changed. */
/* @implements 0x005BD97F ff7 ScaleActorTask */
void ScaleActorTask(void)
{
    if (!effectTasks[currentEffectTask].x) {
        effectTasks[currentEffectTask].state = 0xffff;
        battleActorStates[effectTasks[currentEffectTask].y].scriptIdle = 1;
    } else {
        battleActorStates[effectTasks[currentEffectTask].y].scale += effectTasks[currentEffectTask].frame;
        effectTasks[currentEffectTask].x--;
    }
}

/* WHAT IT DOES: Gives the 256 rain drops of battle 58 their places and loads the picture of the
 *      splashes.
 * HOW: The drops are spread at random over 16384 units in both directions of the ground and
 *      stand at a random height above it. All hang on the matrix of the camera. The picture is
 *      made only when the battle's resources are there.
 * Entry: nothing.
 * Exit: nothing; the drops and the sprite are set. */
/* @implements 0x005BDA3F ff7 SetupStageRain */
void SetupStageRain(void)
{
    GraphicsLoadOptions *oneLoadOptions;
    int optionData[29];
    BattleResources *resources;
    int pool;
    StageRainDrop *drop;
    int dropIndex;
    StageRainState *dropState;

    drop = (StageRainDrop *)stageRainDrops;
    dropState = (StageRainState *)stageRainStates;
    for (dropIndex = 0; dropIndex < 256; dropIndex++) {
        drop->x = (AiRandomWord() & 0x3fff) - 0x2000;
        drop->y = -0x2710 - AiRandomWord() / 2;
        drop->z = (AiRandomWord() & 0x3fff) - 0x2000;
        drop->turnX = 0;
        drop->turnY = 0;
        drop->turnZ = 0;
        drop->parentMatrix = (PsxTurnMatrix *)battleCameraMatrix;
        drop++;
        dropState->phase = 0;
        dropState->splashColumn = 0;
        *(int *)&dropState += 2;
    }
    if (battleResources) {
        resources = battleResources;
        pool = resources->drawingPool;
        if (pool) {
            oneLoadOptions = (GraphicsLoadOptions *)optionData;
            InitBlendLoadOptions(1, oneLoadOptions);
            oneLoadOptions->textureKind = 1;
            oneLoadOptions->optionBits |= 1;
            oneLoadOptions->frameCounter = *(int *)((char *)pool + 24);
            oneLoadOptions->path = GetBattleDataDir();
            resources->rainPicture = CreateSprite(1, 12, oneLoadOptions, "RAIN7.TIM", (SoftwareRenderer *)*(int *)((char *)pool + 20));
        }
    }
}

/* WHAT IT DOES: Moves and draws the rain drops and their splashes.
 * HOW: A drop falls by 400 in each frame. When it is below the ground, its splash runs through
 *      seven pictures of 32 pixels on the ground, and then it starts again at a random height.
 *      Nothing moves or is drawn while the battle is paused.
 * Entry: nothing.
 * Exit: nothing; the drops are moved and drawn. */
/* @implements 0x005BDBBF ff7 DrawStageRain */
void DrawStageRain(void)
{
    StageRainDrop *drop;
    int dropIndex;
    StageRainState *dropState;

    drop = (StageRainDrop *)stageRainDrops;
    dropState = (StageRainState *)stageRainStates;
    for (dropIndex = 0; dropIndex < 256; dropIndex++) {
        switch (dropState->phase) {
        case 0:
            if (drop->y > 0) {
                dropState->phase = 1;
            } else if (!battlePaused) {
                drop->y += 400;
            }
            break;
        case 8:
            dropState->phase = 0;
            dropState->splashColumn = 0;
            drop->y = -0x2710 - AiRandomWord() / 2;
            break;
        default:
            if (!battlePaused) {
                drop->y = 0xfffe;
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)((int)drop + 30), (PsxMatrix *)drop);
        ApplyChildMatrix((PsxMatrixNode *)drop);
        UpdateGteMatrices();
        switch (dropState->phase) {
        case 0:
            if (!battlePaused) {
                battlePacketPointer = (PsxTexturedPacket *)DrawRainStreak(battleOrderingTable + 112);
            }
            break;
        default:
            if (!battlePaused) {
                dropState->phase++;
                battlePacketPointer = DrawRainSplash(battleOrderingTable + 0x4078, dropState->splashColumn);
                dropState->splashColumn += 32;
            }
        }
        *(int *)&drop += 52;
        *(int *)&dropState += 2;
    }
}

/* WHAT IT DOES: Draws the splash of a rain drop flat on the ground.
 * HOW: Projects a square of 256 units with the present matrix. The corners of the packet itself
 *      are not filled in from the projection here; the library keeps them for the drawing.
 * Entry: a depth place that is not read, the column of the picture.
 * Exit: always 0; the packet is drawn. */
/* @implements 0x005BDD37 ff7 DrawRainSplash */
PsxTexturedPacket *DrawRainSplash(int depthPlace, s16 column)
{
    int splashSprite;
    int unused[2];
    PsxTexturedQuadBytes *quad;

    quad = (PsxTexturedQuadBytes *)GetPrimitiveBuffer();
    quad->tag = quad->tag & 0xffffff | 0x9000000;
    quad->code = 44;
    quad->texturePage = 650;
    quad->palette = 0x7f94;
    quad->red = 128;
    quad->green = 128;
    quad->blue = 128;
    PsxRotAverage4Again((QuadCorners *)rainSplashCorner0, (SmokeEffectTask *)rainSplashCorner1, (TrailEdge *)rainSplashCorner2, (SmokeEffectTask *)rainSplashCorner3, (int)battleWorkA, battleWorkC);
    quad->u0 = column + 1;
    quad->v0 = 1;
    quad->u1 = column + 30;
    quad->v1 = 1;
    quad->u2 = column + 1;
    quad->v2 = 31;
    quad->u3 = column + 30;
    quad->v3 = 31;
    splashSprite = (int)battleResources->rainPicture;
    quad->code |= 2;
    SetPrimitiveSprite(11, 1, splashSprite);
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive((PsxPacket *)quad);
    }
    return 0;
}

/* WHAT IT DOES: Draws a falling rain drop as a line.
 * HOW: The line is 600 units high and runs from nearly black at the top to grey at the bottom.
 * Entry: a depth place that is not read.
 * Exit: the drawing packet. */
/* @implements 0x005BDE48 ff7 DrawRainStreak */
PsxShadedQuadBytes *DrawRainStreak(int depthPlace)
{
    int flagWord;
    int depth;
    PsxShadedQuadBytes *line;
    int theFogDepth;

    line = (PsxShadedQuadBytes *)GetPrimitiveBuffer();
    line->tag = line->tag & 0xffffff | 0x4000000;
    line->code = 80;
    line->code |= 2;
    PsxTransformCorner0((ScratchCorners *)rainStreakTop, (int)&theFogDepth, &flagWord);
    depth = PsxTransformCorner1((EffectScratchVector *)rainStreakBottom, (int)&theFogDepth, &flagWord);
    line->red1 = 128;
    line->green1 = 128;
    line->blue1 = 128;
    line->red0 = 1;
    line->green0 = 1;
    line->blue0 = 1;
    if (IsPrimitiveDrawingOn()) {
        DrawPsxPrimitive((PsxPacket *)line);
    }
    return line;
}

/* WHAT IT DOES: Empties the queue of battle messages.
 * HOW: Sets the text of all 64 places to -1.
 * Entry: nothing.
 * Exit: nothing; the queue is empty. */
/* @implements 0x005BDEF5 ff7 ClearBattleMessages */
void ClearBattleMessages(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        battleMessages[i].text = 0xffff;
    }
}

/* WHAT IT DOES: Puts a message in the queue with its wait, its time on the screen and whether
 *      it has a sound.
 * HOW: Takes the first free place. The wait is kept one lower than given. A time of 0 is
 *      replaced by the normal time of the message speed. A message for which there is no place
 *      is lost.
 * Entry: the text, the frames to wait, the frames to stay, not 0 for a sound.
 * Exit: nothing; the queue is changed. */
/* @implements 0x005BDF26 ff7 QueueBattleMessage */
void QueueBattleMessage(s16 messageText, s8 wait, u8 stayFrames, s16 withSound)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (battleMessages[i].text == -1) {
            battleMessages[i].text = messageText;
            battleMessages[i].wait = wait - 1;
            battleMessages[i].withSound = withSound;
            if (!stayFrames) {
                battleMessages[i].stayFrames = GetMessageFrames();
            } else {
                battleMessages[i].stayFrames = stayFrames;
            }
            break;
        }
    }
}

/* WHAT IT DOES: Shows the first message of the queue and moves the queue on when its time is
 *      up.
 * HOW: First counts the wait down with an empty top window. Then the sound 727 is played once
 *      and the message is kept in the window until its frames are used up. After that all
 *      messages move up by one place, and again as long as the first place is empty. Time only
 *      passes while effects may move on.
 * Entry: nothing.
 * Exit: nothing; the queue and the flag for a message on the screen are changed. */
/* @implements 0x005BDFC2 ff7 RunBattleMessages */
void RunBattleMessages(void)
{
    int place;
    int round;

    battleMessageFlags = battleMessageFlags | 2;
    if (battleMessages[0].text != -1) {
        if (!battleMessages[0].wait) {
            if (battleMessages[0].withSound) {
                PlayBattleSoundCentred(727);
                battleMessages[0].withSound = 0;
            }
            if (!battleMessages[0].stayFrames) {
                battleMessages[0].text = 0xffff;
                for (round = 0; round < 64; round++) {
                    if (battleMessages[0].text == -1) {
                        for (place = 0; place < 63; place++) {
                            battleMessages[place].text = battleMessages[place + 1].text;
                            battleMessages[place].wait = battleMessages[place + 1].wait;
                            battleMessages[place].stayFrames = battleMessages[place + 1].stayFrames;
                            battleMessages[place].withSound = battleMessages[place + 1].withSound;
                        }
                        lastBattleMessageText = 0xffff;
                    }
                }
                return;
            }
            if (IsPrimitiveDrawingOn()) {
                ShowBattleMessage(battleMessages[0].text);
            }
            if (!battlePaused && effectsAdvance) {
                battleMessages[0].stayFrames--;
            }
            return;
        }
        if (!battlePaused && effectsAdvance) {
            battleMessages[0].wait--;
        }
    }
    ShowBattleMessage(-1);
    battleMessageFlags = battleMessageFlags & ~0x2;
}

/* WHAT IT DOES: Picks the model of each party member and sorts the three by model number.
 * HOW: Barret has four models and Vincent three, chosen by the form in the high four bits of
 *      the weapon model. Cloud has another model in battle 78, the last duel with Sephiroth.
 *      Everyone else has the model of the character number, and an empty place gets 200. The
 *      sorting swaps neighbours in two rounds.
 * Entry: nothing.
 * Exit: nothing; the list of models with their places in the party is set. */
/* @implements 0x005BE17B ff7 ChoosePlayerModels */
void ChoosePlayerModels(void)
{
    int swapped;
    int pass;
    int member;
    PartyMemberStats *memberStatsRecord;

    for (member = 0; member < 3; member++) {
        if (shownActors[member].character == -1) {
            playerModelOrder[member].model = 200;
        } else {
            switch (shownActors[member].character) {
            case 1:
                memberStatsRecord = GetMemberBattleRecord(member);
                swapped = memberStatsRecord->weaponModel & 0xf0;
                switch (swapped) {
                case 16:
                    playerModelOrder[member].model = 11;
                    break;
                case 32:
                    playerModelOrder[member].model = 12;
                    break;
                case 48:
                    playerModelOrder[member].model = 13;
                    break;
                default:
                    playerModelOrder[member].model = 1;
                }
                break;
            case 7:
                memberStatsRecord = GetMemberBattleRecord(member);
                swapped = memberStatsRecord->weaponModel & 0xf0;
                switch (swapped) {
                case 16:
                    playerModelOrder[member].model = 14;
                    break;
                case 32:
                    playerModelOrder[member].model = 15;
                    break;
                default:
                    playerModelOrder[member].model = 7;
                }
                break;
            default:
                if (battleSetup == 78 && !shownActors[member].character) {
                    playerModelOrder[member].model = 16;
                } else {
                    playerModelOrder[member].model = shownActors[member].character;
                }
            }
        }
        playerModelOrder[member].partySlot = member;
    }
    for (pass = 0; pass < 2; pass++) {
        for (member = 0; member < 2; member++) {
            if (playerModelOrder[member].model > playerModelOrderNext[member].model) {
                swapped = playerModelOrder[member].model;
                playerModelOrder[member].model = playerModelOrderNext[member].model;
                playerModelOrderNext[member].model = swapped;
                swapped = playerModelOrder[member].partySlot;
                playerModelOrder[member].partySlot = playerModelOrderNext[member].partySlot;
                playerModelOrderNext[member].partySlot = swapped;
            }
        }
    }
}

/* WHAT IT DOES: Gives the number of frames a battle message stays on the screen.
 * HOW: A quarter of the message speed from the options plus 4.
 * Entry: nothing.
 * Exit: the number of frames. */
/* @implements 0x005BE3E5 ff7 GetMessageFrames */
int GetMessageFrames(void)
{
    return (battleMessageSpeed >> 2) + 4;
}

/* WHAT IT DOES: Does nothing.
 * HOW: The Knights of Round summon calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005BE3F7 ff7 KnightsUnusedHook */
void KnightsUnusedHook(void)
{
}
