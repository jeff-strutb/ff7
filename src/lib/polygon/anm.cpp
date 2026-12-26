#include "game.h"

/* WHAT IT DOES: Gives the default flags for building skeleton matrices.
 * HOW: Stores 0x807B: angles on, x and z of the angles turned round, positions on with x and y
 *      turned round, and the camera matrix applied here.
 * Entry: where to put the flags.
 * Exit: nothing. */
/* @implements 0x00682A60 ff7 GetDefaultSkeletonFlags */
void GetDefaultSkeletonFlags(int *flags)
{
    *flags = 0x807b;
}

/* WHAT IT DOES: Sets the flags for building skeleton matrices.
 * HOW: Copies the flags.
 * Entry: address of the flags.
 * Exit: nothing. */
/* @implements 0x00682A6E ff7 SetSkeletonFlags */
void SetSkeletonFlags(int *flags)
{
    skeletonMatrixFlags = *flags;
}

/* WHAT IT DOES: Gives the place where the flags for building skeleton matrices are kept.
 * HOW: Returns the address.
 * Entry: nothing.
 * Exit: returns the address of the flags. */
/* @implements 0x00682A7E ff7 GetSkeletonFlagsPlace */
int GetSkeletonFlagsPlace(void)
{
    return (int)&skeletonMatrixFlags;
}

/* WHAT IT DOES: Builds the matrix of the root of a skeleton for one frame.
 * HOW: Takes the ready matrix if the animation has them. Otherwise it makes one matrix for each
 *      angle that is not 0, in the animation's order of axes, and multiplies them. The skeleton
 *      flags switch angles and position on and turn their signs round.
 * Entry: the matrix to fill, the frame, the animation, the skeleton, which is not used.
 * Exit: the matrix is filled. */
/* @implements 0x00682A88 ff7 BuildRootMatrix */
void BuildRootMatrix(Matrix4 *matrix, RootFrame *frame, SkeletonAnimation *animation, int skeleton)
{
    int axisAt;
    int firstTwo[16];
    int matrixCountUsed;
    Matrix4 *theNextMatrix;
    int firstTurn[16];
    int secondTurn[16];
    int thirdTurn[16];
    FloatVector *rootPosition;

    if (animation->hasMatrices) {
        *(Block64 *)matrix = *(Block64 *)animation->frameMatrices;
    } else {
        matrixCountUsed = 0;
        if (skeletonMatrixFlags & 1) {
            theNextMatrix = (Matrix4 *)firstTurn;
            for (axisAt = 0; axisAt < 3; axisAt++) {
                switch (*(u8 *)((char *)animation + axisAt + 12)) {
                case 0:
                    if (frame->rootAngles->x != 0.0f) {
                        if (skeletonMatrixFlags & 2) {
                            MakeRotationMatrixX(-frame->rootAngles->x, theNextMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixX)(*(int *)frame->rootAngles, (int)theNextMatrix);
                        }
                        matrixCountUsed++;
                        *(int *)&theNextMatrix += 64;
                    }
                    break;
                case 1:
                    if (frame->rootAngles->y != 0.0f) {
                        if (skeletonMatrixFlags & 4) {
                            MakeRotationMatrixY(-frame->rootAngles->y, theNextMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixY)(*(int *)((char *)frame->rootAngles + 4), (int)theNextMatrix);
                        }
                        matrixCountUsed++;
                        *(int *)&theNextMatrix += 64;
                    }
                    break;
                case 2:
                    if (frame->rootAngles->z != 0.0f) {
                        if (skeletonMatrixFlags & 8) {
                            MakeRotationMatrixZ(-frame->rootAngles->z, theNextMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixZ)(*(int *)((char *)frame->rootAngles + 8), (int)theNextMatrix);
                        }
                        matrixCountUsed++;
                        *(int *)&theNextMatrix += 64;
                    }
                }
            }
        }
        switch (matrixCountUsed) {
        case 0:
            MakeIdentityMatrix(matrix);
            break;
        case 1:
            *(Block64 *)matrix = *(Block64 *)firstTurn;
            break;
        case 2:
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)matrix);
            break;
        case 3:
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)firstTwo);
            MultiplyRotation((int)thirdTurn, (int)firstTwo, (int)matrix);
        }
        if (skeletonMatrixFlags & 0x10) {
            rootPosition = frame->rootAngles + 1;
            if (skeletonMatrixFlags & 0x20) {
                matrix->m30 = -rootPosition->x;
            } else {
                matrix->m30 = rootPosition->x;
            }
            if (skeletonMatrixFlags & 0x40) {
                matrix->m31 = -rootPosition->y;
            } else {
                matrix->m31 = rootPosition->y;
            }
            if (skeletonMatrixFlags & 0x80) {
                matrix->m32 = -rootPosition->z;
            } else {
                matrix->m32 = rootPosition->z;
            }
        }
    }
}

/* WHAT IT DOES: Builds the matrix of the root of a skeleton for one frame, with the turn and
 *      move of an effect added.
 * HOW: Takes the ready matrix if the animation has them. Otherwise it adds the effect's angles
 *      to the frame's, makes one matrix for each sum that is not 0 in the animation's order of
 *      axes, and multiplies them. The skeleton flags switch angles and position on and turn
 *      their signs round. The effect's move is added last. The casts to double make the move
 *      load before the sum's place, as in the original.
 * Entry: the matrix to fill, the frame, the animation, the skeleton.
 * Exit: the matrix is filled. */
/* @implements 0x00682DE5 ff7 BuildRootMatrixWithEffect */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BuildRootMatrixWithEffect(Matrix4 *matrix, int *frame, EffectRootAnimation *animation, EffectRootSkeleton *skeleton)
{
    RootPoseEffect *ownEffect;
    int axisAt;
    int firstTwo[16];
    int ownMatrixCount;
    float angleZ;
    float angleY;
    float oneAngleX;
    Matrix4 *myTurnMatrix;
    int firstTurn[16];
    int secondTurn[16];
    int thirdTurn[16];
    FloatVector *rootPosition;

    if (animation->hasMatrices) {
        memcpy(matrix, (const void *)animation->frameMatrices, 64);
    } else {
        ownEffect = skeleton->poseEffect;
        ownMatrixCount = 0;
        if (skeletonMatrixFlags & 1) {
            myTurnMatrix = (Matrix4 *)firstTurn;
            for (axisAt = 0; axisAt < 3; axisAt++) {
                switch (*(u8 *)((char *)animation + axisAt + 12)) {
                case 0:
                    oneAngleX = *(float *)*frame + ownEffect->angleX;
                    if (oneAngleX != 0.0f) {
                        if (skeletonMatrixFlags & 2) {
                            MakeRotationMatrixX(-oneAngleX, myTurnMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixX)(*(int *)&oneAngleX, (int)myTurnMatrix);
                        }
                        ownMatrixCount++;
                        *(int *)&myTurnMatrix += 64;
                    }
                    break;
                case 1:
                    angleY = *(float *)((char *)*frame + 4) + ownEffect->angleY;
                    if (angleY != 0.0f) {
                        if (skeletonMatrixFlags & 4) {
                            MakeRotationMatrixY(-angleY, myTurnMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixY)(*(int *)&angleY, (int)myTurnMatrix);
                        }
                        ownMatrixCount++;
                        *(int *)&myTurnMatrix += 64;
                    }
                    break;
                case 2:
                    angleZ = *(float *)((char *)*frame + 8) + ownEffect->angleZ;
                    if (angleZ != 0.0f) {
                        if (skeletonMatrixFlags & 8) {
                            MakeRotationMatrixZ(-angleZ, myTurnMatrix);
                        } else {
                            ((int (*)(int, int))MakeRotationMatrixZ)(*(int *)&angleZ, (int)myTurnMatrix);
                        }
                        ownMatrixCount++;
                        *(int *)&myTurnMatrix += 64;
                    }
                }
            }
        }
        switch ((u32)ownMatrixCount) {
        case 0:
            MakeIdentityMatrix(matrix);
            break;
        case 1:
            memcpy(matrix, (const void *)firstTurn, 64);
            break;
        case 2:
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)matrix);
            break;
        case 3:
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)firstTwo);
            MultiplyRotation((int)thirdTurn, (int)firstTwo, (int)matrix);
        }
        if (skeletonMatrixFlags & 0x10) {
            rootPosition = (FloatVector *)(*frame + 12);
            if (skeletonMatrixFlags & 0x20) {
                matrix->m30 = -rootPosition->x;
            } else {
                matrix->m30 = rootPosition->x;
            }
            if (skeletonMatrixFlags & 0x40) {
                matrix->m31 = -rootPosition->y;
            } else {
                matrix->m31 = rootPosition->y;
            }
            if (skeletonMatrixFlags & 0x80) {
                matrix->m32 = -rootPosition->z;
            } else {
                matrix->m32 = rootPosition->z;
            }
        }
        matrix->m30 = (float)((double)ownEffect->moveX + matrix->m30);
        matrix->m31 = (float)((double)ownEffect->moveY + matrix->m31);
        matrix->m32 = (float)((double)ownEffect->moveZ + matrix->m32);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the matrix of one bone from its three angles.
 * HOW: Takes the ready matrix if the animation has one. Otherwise it makes one matrix for each
 *      angle that is not 0, in the animation's order of axes, and multiplies them. A bone with
 *      a parent is moved along z by the parent's length. The cast to double makes the length
 *      load before the sum's place, as in the original.
 * Entry: number of the bone, matrix to fill, the angles, one value that is not used, the
 *        animation, the bone, the skeleton.
 * Exit: returns the matrix that holds the result. */
/* @implements 0x006831C3 ff7 BuildBoneMatrix */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
Matrix4 *BuildBoneMatrix(int boneIndex, Matrix4 *matrix, FloatVector *givenAngles, int frame, SkeletonAnimation *animation, MatrixBone *bone, int skeleton)
{
    int thisAxis;
    int axisAt;
    int firstTwo[16];
    FloatVector *boneAngles;
    int myMatrixCount;
    Matrix4 *myTurnMatrix;
    int firstTurn[16];
    int secondTurn[16];
    int thirdTurn[16];

    if (animation->hasMatrices) {
        matrix = (Matrix4 *)(animation->frameMatrices + (boneIndex + 1) * 64);
    } else {
        boneAngles = givenAngles;
        myMatrixCount = 0;
        myTurnMatrix = (Matrix4 *)firstTurn;
        for (axisAt = 0; axisAt < 3; axisAt++) {
            thisAxis = *(s8 *)((char *)animation + axisAt + 12);
            switch (thisAxis) {
            case 0:
                if (boneAngles->x != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixX)(*(int *)boneAngles, (int)myTurnMatrix);
                    myMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
                break;
            case 1:
                if (boneAngles->y != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixY)(*(int *)((char *)boneAngles + 4), (int)myTurnMatrix);
                    myMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
                break;
            case 2:
                if (boneAngles->z != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixZ)(*(int *)((char *)boneAngles + 8), (int)myTurnMatrix);
                    myMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
            }
        }
        switch ((u32)myMatrixCount) {
        case 0:
            MakeIdentityMatrix(matrix);
            break;
        case 1:
            memcpy(matrix, (const void *)firstTurn, 64);
            break;
        case 2:
            KeepMatrixRotation(matrix);
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)matrix);
            break;
        case 3:
            KeepMatrixRotation(matrix);
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)firstTwo);
            MultiplyRotation((int)thirdTurn, (int)firstTwo, (int)matrix);
        }
        if (bone->parent >= 0) {
            matrix->m32 = (float)((double)*(float *)((char *)*(int *)((char *)skeleton + 20) + bone->parent * 28 + 12) + matrix->m32);
        }
    }
    return matrix;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the matrix of one bone from its three angles, with the turn and move of
 *      an effect added.
 * HOW: Takes the ready matrix if the animation has one. Otherwise it adds the two sets of
 *      angles, makes one matrix for each sum that is not 0, in the animation's order of axes,
 *      and multiplies them. A bone with a parent is moved along z by the parent's length and
 *      then by the effect's move. The casts to double make each number load before the sum's
 *      place, as in the original.
 * Entry: number of the bone, matrix to fill, the angles, one value that is not used, the
 *        animation, the bone, the skeleton.
 * Exit: returns the matrix that holds the result. */
/* @implements 0x00683454 ff7 BuildBoneMatrixWithEffect */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
Matrix4 *BuildBoneMatrixWithEffect(int boneIndex, Matrix4 *matrix, FloatVector *givenAngles, int frame, EffectBoneAnimation *animation, EffectMatrixBone *bone, EffectBoneSkeleton *skeleton)
{
    int thisAxis;
    BonePoseEffect *ownEffect;
    int axisAt;
    int firstTwo[16];
    FloatVector *boneAngles;
    int ownMatrixCount;
    float angleZ;
    float angleY;
    float oneAngleX;
    Matrix4 *myTurnMatrix;
    int firstTurn[16];
    int secondTurn[16];
    int thirdTurn[16];

    if (animation->hasMatrices) {
        matrix = (Matrix4 *)(animation->frameMatrices + (boneIndex + 1) * 64);
    } else {
        ownEffect = skeleton->poseEffect;
        boneAngles = givenAngles;
        ownMatrixCount = 0;
        myTurnMatrix = (Matrix4 *)firstTurn;
        for (axisAt = 0; axisAt < 3; axisAt++) {
            thisAxis = *(s8 *)((char *)animation + axisAt + 12);
            switch (thisAxis) {
            case 0:
                oneAngleX = boneAngles->x + ownEffect->angleX;
                if (oneAngleX != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixX)(*(int *)&oneAngleX, (int)myTurnMatrix);
                    ownMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
                break;
            case 1:
                angleY = boneAngles->y + ownEffect->angleY;
                if (angleY != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixY)(*(int *)&angleY, (int)myTurnMatrix);
                    ownMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
                break;
            case 2:
                angleZ = boneAngles->z + ownEffect->angleZ;
                if (angleZ != 0.0f) {
                    ((int (*)(int, int))MakeRotationMatrixZ)(*(int *)&angleZ, (int)myTurnMatrix);
                    ownMatrixCount++;
                    *(int *)&myTurnMatrix += 64;
                }
            }
        }
        switch ((u32)ownMatrixCount) {
        case 0:
            MakeIdentityMatrix(matrix);
            break;
        case 1:
            memcpy(matrix, (const void *)firstTurn, 64);
            break;
        case 2:
            KeepMatrixRotation(matrix);
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)matrix);
            break;
        case 3:
            KeepMatrixRotation(matrix);
            MultiplyRotation((int)secondTurn, (int)firstTurn, (int)firstTwo);
            MultiplyRotation((int)thirdTurn, (int)firstTwo, (int)matrix);
        }
        if (bone->parent >= 0) {
            matrix->m32 = (float)((double)((EffectParentBone *)skeleton->bones)[bone->parent].boneLength + matrix->m32);
            matrix->m30 = (float)((double)ownEffect->moveX + matrix->m30);
            matrix->m31 = (float)((double)ownEffect->moveY + matrix->m31);
            matrix->m32 = (float)((double)ownEffect->moveZ + matrix->m32);
        }
    }
    return matrix;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Builds the matrices of all bones for one frame of an animation and hands them
 *      to the polygon sets of the parts, which are lit and drawn if the skeleton's flags ask
 *      for it.
 * HOW: The root matrix gets the scales, the turns and the place of the stance. Then the command
 *      list of the skeleton is followed: a push multiplies the matrix of a bone with the one on
 *      top of the stack, a pop goes back. An effect on the pose switches to the builders that
 *      add it. Flags of the skeleton say what is kept or done: 0x400 the root matrix before the
 *      stance, 0x800 after it, 0x2000 the places of the bones, 0x4000 their matrices, 0x100000
 *      drawing, 0x2000000 lighting. Flags for the matrices: 0x400 turns the place with the
 *      model, 0x4000 applies the matrix of the stance, 0x8000 applies the camera matrix here.
 *      An animation without bones uses angles of 0.
 * Entry: number of the frame, the animation, the stance or 0, the skeleton, the graphics
 *        record.
 * Exit: the world matrices of the parts are set; the places and matrices of the bones are
 *        stored if asked for. */
/* @implements 0x0068376A ff7 DrawSkeletonFrame */
void DrawSkeletonFrame(int frameIndex, SkeletonAnimation *animation, ModelStance *stance, Skeleton *skeleton, GraphicsState *graphics)
{
    int droppedRoot;
    int poppedMatrix;
    Matrix4 *theNewTop;
    Matrix4 *theStackTop;
    Matrix4 *firstTop;
    int theLightTurn[16];
    SceneLights *partLights;
    PolygonSet *polygon_set_now;
    int partIndex;
    DrawnBonePart *partAt;
    int anglesUsed;
    int builtMatrix;
    int boneSpace[16];
    DrawMatrixCommand *thisCommand;
    int curCommandWords[1];
    int boneIndex;
    DrawnBone *boneAt;
    float thisTurnedX;
    float movedY;
    float movedZNow;
    int angleMatrix[16];
    int beforeAxes[16];
    int beforeScale[16];
    Matrix4 *root;
    Matrix4 *curMatrixOfBone;
    Matrix4 *oneParentMatrix;
    int curBuildRoot;
    int viewMatrixRoom[3];
    int ownRowEnd0;
    int curSpare[3];
    int rowEnd1Held;
    int thisUnused[3];
    int ownViewM23;
    int unused[3];
    int viewM33;
    float thisModelScale;
    int sizeMatrixStore[16];
    DrawnFrame *myFrame;
    PointerStack *oneStack;
    Matrix4 *matrixToDraw;
    int buildBone;
    int isScaled;

    if (animation && (skeleton && (frameIndex >= 0 && frameIndex < animation->frameCount))) {
        isScaled = 0;
        thisModelScale = 1.0f;
        myFrame = (DrawnFrame *)((int)animation->frames + frameIndex * 8);
        if (animation->hasMatrices) {
            animation->frameMatrices = animation->matrices + frameIndex * (animation->boneCount + 1) * 64;
        }
        oneStack = graphics->matrixStack;
        PushStackSlot(oneStack);
        firstTop = PeekPointerStack(oneStack);
        root = firstTop;
        if (skeleton->poseEffect && *skeleton->poseEffect) {
            curBuildRoot = (int)BuildRootMatrixWithEffect;
            buildBone = (int)BuildBoneMatrixWithEffect;
        } else {
            curBuildRoot = (int)BuildRootMatrix;
            buildBone = (int)BuildBoneMatrix;
        }
        ((int (*)(int, int, int, int))curBuildRoot)((int)root, (int)myFrame, (int)animation, (int)skeleton);
        if (*(int *)((char *)skeleton + 12) & 0x400) {
            *(Block64 *)((char *)skeleton + 36) = *(Block64 *)root;
        }
        if (stance) {
            if (stance->scale != 1.0f) {
                thisModelScale = stance->scale;
                root->m30 *= thisModelScale;
                root->m31 *= thisModelScale;
                root->m32 *= thisModelScale;
                isScaled = 1;
            }
            if (isScaled) {
                *(Block64 *)beforeScale = *(Block64 *)root;
                MakeUniformScaleMatrix(*(int *)&thisModelScale, (Matrix4 *)sizeMatrixStore);
                MultiplyMoveMatrix((int)sizeMatrixStore, (int)beforeScale, (int)root);
            }
            if (stance->scaleX != 1.0f || (stance->scaleY != 1.0f || stance->scaleZ != 1.0f)) {
                *(Block64 *)beforeAxes = *(Block64 *)root;
                MakeScaleMatrix((DrawVertex *)((int)stance + 28), (Matrix4 *)sizeMatrixStore);
                MultiplyMoveMatrix((int)sizeMatrixStore, (int)beforeAxes, (int)root);
                root->m30 *= stance->scaleX;
                root->m31 *= stance->scaleY;
                root->m32 *= stance->scaleZ;
            }
            if (skeletonMatrixFlags & 0x4000) {
                MultiplyMatrixInPlace((Matrix4 *)((int)stance + 44), root);
            }
            if (stance->angleY != 0.0f) {
                ((int (*)(int, int))MakeRotationMatrixY)(*(int *)((char *)stance + 20), (int)angleMatrix);
                RotateMatrixOnAxis(1, *(int *)((char *)stance + 20), root);
            } else {
                MakeIdentityMatrix((Matrix4 *)angleMatrix);
            }
            if (stance->angleX != 0.0f) {
                RotateMatrixOnAxis(0, *(int *)((char *)stance + 16), root);
            }
            if (stance->angleZ != 0.0f) {
                RotateMatrixOnAxis(2, *(int *)((char *)stance + 24), root);
            }
            if (skeletonMatrixFlags & 0x400) {
                RotateVector((int)angleMatrix, (int)stance + 4, (int)&thisTurnedX);
                root->m30 += thisTurnedX;
                root->m31 += movedY;
                root->m32 += movedZNow;
            } else {
                root->m30 += stance->x;
                root->m31 += stance->y;
                root->m32 += stance->z;
            }
        }
        if (*(int *)((char *)skeleton + 12) & 0x800) {
            *(Block64 *)((char *)skeleton + 100) = *(Block64 *)root;
        }
        if (*(int *)((char *)skeleton + 12) & 0x2000 && stance->bonePlaces) {
            stance->bonePlaces->x = *(int *)((char *)root + 48);
            stance->bonePlaces->y = *(int *)((char *)root + 52);
            stance->bonePlaces->z = *(int *)((char *)root + 56);
        }
        if (*(int *)((char *)skeleton + 28)) {
            thisCommand = (DrawMatrixCommand *)*(int *)((char *)*(int *)((char *)skeleton + 28) + 12);
            while (thisCommand) {
                curCommandWords[0] = thisCommand->command;
                switch (*(s16 *)curCommandWords) {
                case 0:
                    break;
                case 1:
                    boneIndex = *(s16 *)((char *)curCommandWords + 2);
                    boneAt = (DrawnBone *)(*(int *)((char *)skeleton + 20) + boneIndex * 28);
                    theStackTop = PeekPointerStack(oneStack);
                    oneParentMatrix = theStackTop;
                    PushStackSlot(oneStack);
                    theNewTop = PeekPointerStack(oneStack);
                    curMatrixOfBone = theNewTop;
                    if (animation->boneCount > 0) {
                        anglesUsed = myFrame->boneAngles + boneIndex * 12;
                    } else {
                        anglesUsed = (int)drawnZeroAngles;
                    }
                    builtMatrix = ((int (*)(int, int, int, int, int, int, int))buildBone)(boneIndex, (int)boneSpace, anglesUsed, (int)myFrame, (int)animation, (int)boneAt, (int)skeleton);
                    MultiplyMoveMatrix(builtMatrix, (int)oneParentMatrix, (int)curMatrixOfBone);
                    if (skeletonMatrixFlags & 0x8000) {
                        if (*(int *)((char *)skeleton + 12) & 0x4000 && stance->boneMatrices) {
                            matrixToDraw = (Matrix4 *)(stance->boneMatrices + (boneIndex + 1) * 64);
                            MultiplyMoveMatrix((int)curMatrixOfBone, (int)graphics->cameraMatrix, (int)matrixToDraw);
                            matrixToDraw->m03 = 0;
                            matrixToDraw->m13 = 0;
                            *(float *)&matrixToDraw->m23 = 0.0f;
                            matrixToDraw->m33 = 0x3f800000;
                        } else {
                            ownRowEnd0 = 0;
                            rowEnd1Held = 0;
                            ownViewM23 = 0;
                            viewM33 = 0x3f800000;
                            matrixToDraw = (Matrix4 *)viewMatrixRoom;
                            MultiplyMoveMatrix((int)curMatrixOfBone, (int)graphics->cameraMatrix, (int)matrixToDraw);
                        }
                        if (*(int *)((char *)skeleton + 12) & 0x2000 && stance->bonePlaces) {
                            stance->bonePlaces[boneIndex + 1].x = *(int *)((char *)curMatrixOfBone + 48);
                            stance->bonePlaces[boneIndex + 1].y = *(int *)((char *)curMatrixOfBone + 52);
                            stance->bonePlaces[boneIndex + 1].z = *(int *)((char *)curMatrixOfBone + 56);
                        }
                    } else {
                        matrixToDraw = curMatrixOfBone;
                    }
                    if (boneAt->partCount > 0 && boneAt->parts) {
                        partAt = boneAt->parts;
                        for (partIndex = 0; partIndex < boneAt->partCount; partIndex++) {
                            if (partAt->model) {
                                polygon_set_now = partAt->model->polygonSet;
                                if (polygon_set_now) {
                                    SetTransformMatrix(0, (int)matrixToDraw, (int)polygon_set_now->matrixSet, graphics);
                                    if (*(int *)((char *)skeleton + 12) & 0x2000000) {
                                        partLights = polygon_set_now->lights;
                                        if (partLights) {
                                            partLights->fogMatrix = (int)GetMatrixOfKind(0, polygon_set_now->matrixSet);
                                            if (partLights->hasOwnMatrix) {
                                                MultiplyRotation((int)curMatrixOfBone, (int)partLights + 316, (int)theLightTurn);
                                                PrepareLightMatrix((Matrix4 *)theLightTurn, (int)partLights);
                                            } else {
                                                PrepareLightMatrix(curMatrixOfBone, (int)partLights);
                                            }
                                            LightPolygonSet(polygon_set_now, partLights);
                                        }
                                    }
                                    if (*(int *)((char *)skeleton + 4) && *(int *)((char *)skeleton + 12) & 0x100000) {
                                        DrawPolygonSet((int)polygon_set_now, graphics);
                                    }
                                }
                            }
                            partAt++;
                        }
                    }
                    break;
                case 2:
                    poppedMatrix = PopPointerStack(oneStack);
                }
                thisCommand = thisCommand->next;
            }
        }
        droppedRoot = PopPointerStack(oneStack);
    }
}

/* WHAT IT DOES: Works out the matrices of the root and all bones for one frame and keeps them
 *      in the animation.
 * HOW: Points the animation at the place of the frame in its table and follows the command list
 *      of the skeleton. Each bone's own matrix is stored, not yet multiplied with that of its
 *      parent.
 * Entry: number of the frame, the animation, the skeleton.
 * Exit: the matrices of the frame are filled. */
/* @implements 0x006840A0 ff7 StoreFrameMatrices */
void StoreFrameMatrices(int frameIndex, SkeletonAnimation *animation, int skeleton)
{
    int droppedRoot;
    int poppedMatrix;
    Matrix4 *theNewTop;
    Matrix4 *theStackTop;
    Matrix4 *firstTop;
    FloatVector *anglesHere;
    Matrix4 *builtMatrix;
    int boneSpace[16];
    StoreMatrixCommand *thisCommand;
    int curCommandWords[1];
    int boneIndex;
    MatrixBone *thisBone;
    Matrix4 *rootMatrix;
    Matrix4 *boneMatrix;
    Matrix4 *ownParentMatrix;
    RootFrame *curFrame;
    PointerStack *ownStack;

    if (animation && (skeleton && (frameIndex >= 0 && frameIndex < animation->frameCount))) {
        curFrame = (RootFrame *)((int)animation->frames + frameIndex * 8);
        animation->frameMatrices = animation->matrices + frameIndex * (animation->boneCount + 1) * 64;
        ownStack = GetGraphicsState()->matrixStack;
        PushStackSlot(ownStack);
        firstTop = PeekPointerStack(ownStack);
        rootMatrix = firstTop;
        BuildRootMatrix(rootMatrix, curFrame, animation, skeleton);
        if (*(int *)((char *)skeleton + 12) & 0x400) {
            *(Block64 *)((char *)skeleton + 36) = *(Block64 *)rootMatrix;
        }
        *(Block64 *)animation->frameMatrices = *(Block64 *)rootMatrix;
        if (*(int *)((char *)skeleton + 28)) {
            thisCommand = (StoreMatrixCommand *)*(int *)((char *)*(int *)((char *)skeleton + 28) + 12);
            while (thisCommand) {
                curCommandWords[0] = thisCommand->command;
                switch (*(s16 *)curCommandWords) {
                case 0:
                    break;
                case 1:
                    boneIndex = *(s16 *)((char *)curCommandWords + 2);
                    thisBone = (MatrixBone *)(*(int *)((char *)skeleton + 20) + boneIndex * 28);
                    theStackTop = PeekPointerStack(ownStack);
                    ownParentMatrix = theStackTop;
                    PushStackSlot(ownStack);
                    theNewTop = PeekPointerStack(ownStack);
                    boneMatrix = theNewTop;
                    if (animation->boneCount > 0) {
                        anglesHere = (FloatVector *)(curFrame->boneAngles + boneIndex * 12);
                    } else {
                        anglesHere = (FloatVector *)storedZeroAngles;
                    }
                    builtMatrix = BuildBoneMatrix(boneIndex, (Matrix4 *)boneSpace, anglesHere, (int)curFrame, animation, thisBone, skeleton);
                    *(Block64 *)((char *)animation->frameMatrices + (boneIndex + 1) * 64) = *(Block64 *)builtMatrix;
                    break;
                case 2:
                    poppedMatrix = PopPointerStack(ownStack);
                }
                thisCommand = thisCommand->next;
            }
        }
        droppedRoot = PopPointerStack(ownStack);
    }
}

/* WHAT IT DOES: Works out the matrices of all frames of an animation ahead.
 * HOW: Allocates a matrix for the root and each bone of every frame and fills them frame by
 *      frame. Then the animation is marked as having them.
 * Entry: the animation, the skeleton. Nothing is done if the matrices are there already.
 * Exit: nothing. */
/* @implements 0x006842C2 ff7 StoreAnimationMatrices */
void StoreAnimationMatrices(SkeletonAnimation *animation, int skeleton)
{
    int frameIndex;

    if (animation && (skeleton && !*(int *)((char *)animation + 24))) {
        *(int *)((char *)animation + 28) = (int)AllocateClearedMemory(*(int *)((char *)animation + 4) * (*(int *)((char *)animation + 8) + 1), 64, "C:\\lib\\src\\polygon\\anm.cpp", 0x404);
        if (*(int *)((char *)animation + 28)) {
            for (frameIndex = 0; frameIndex < *(int *)((char *)animation + 4); frameIndex++) {
                StoreFrameMatrices(frameIndex, animation, skeleton);
            }
            animation->hasMatrices = 1;
        }
    }
}

/* WHAT IT DOES: Draws the polygon set of every part of a skeleton.
 * HOW: Goes through the bones and their parts and leaves out parts without a model.
 * Entry: the skeleton or 0, the graphics record.
 * Exit: nothing. */
/* @implements 0x00684356 ff7 DrawSkeletonParts */
void DrawSkeletonParts(Skeleton *skeleton, GraphicsState *graphics)
{
    int ownPolygonSet;
    int partIndex;
    SkeletonPart *part;
    int boneIndex;
    SkeletonPartsBone *bone;

    if (skeleton) {
        bone = skeleton->bones;
        for (boneIndex = 0; boneIndex < skeleton->boneCount; boneIndex++) {
            if (bone->partCount > 0 && (part = bone->parts) != 0) {
                for (partIndex = 0; partIndex < bone->partCount; partIndex++) {
                    if (part->model) {
                        ownPolygonSet = part->model->polygonSet;
                        DrawPolygonSet(ownPolygonSet, graphics);
                    }
                    part++;
                }
            }
            bone++;
        }
    }
}

/* WHAT IT DOES: Multiplies the vertex colours of every part of a skeleton by a colour.
 * HOW: Goes through the bones and their parts and leaves out parts without a model.
 * Entry: the colour, the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x00684403 ff7 MultiplySkeletonColour */
void MultiplySkeletonColour(int colour, MultipliedSkeleton *skeleton)
{
    int ownPolygonSet;
    int partIndex;
    MultipliedPart *part;
    int boneIndex;
    MultipliedBone *bone;

    if (skeleton) {
        bone = skeleton->bones;
        for (boneIndex = 0; boneIndex < skeleton->boneCount; boneIndex++) {
            if (bone->partCount > 0 && (part = bone->parts) != 0) {
                for (partIndex = 0; partIndex < bone->partCount; partIndex++) {
                    if (part->model) {
                        ownPolygonSet = part->model->polygonSet;
                        MultiplyPolygonSetColour(colour, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    part++;
                }
            }
            bone++;
        }
    }
}

/* WHAT IT DOES: Adds a colour to the vertex colours of every part of a skeleton.
 * HOW: Goes through the bones and their parts and leaves out parts without a model.
 * Entry: the colour, the skeleton or 0, one value that is not used.
 * Exit: nothing. */
/* @implements 0x006844B0 ff7 AddSkeletonColour */
void AddSkeletonColour(int colour, int skeleton, int unusedValue)
{
    int ownPolygonSet;
    int partIndex;
    int part;
    int boneIndex;
    int bone;

    if (skeleton) {
        bone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)bone + 16) > 0 && (part = *(int *)((char *)bone + 24)) != 0) {
                for (partIndex = 0; partIndex < *(int *)((char *)bone + 16); partIndex++) {
                    if (*(int *)((char *)part + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)part + 4) + 4);
                        AddPolygonSetColour(colour, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    *(&part) += 8;
                }
            }
            *(&bone) += 28;
        }
    }
}

/* WHAT IT DOES: Gives every part of a skeleton its kept vertex colours back.
 * HOW: Goes through the bones and their parts and leaves out parts without a model.
 * Entry: the skeleton or 0, one value that is not used.
 * Exit: nothing. */
/* @implements 0x0068455D ff7 RestoreSkeletonColours */
void RestoreSkeletonColours(int skeleton, int unusedValue)
{
    int ownPolygonSet;
    int partIndex;
    int part;
    int boneIndex;
    int bone;

    if (skeleton) {
        bone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)bone + 16) > 0 && (part = *(int *)((char *)bone + 24)) != 0) {
                for (partIndex = 0; partIndex < *(int *)((char *)bone + 16); partIndex++) {
                    if (*(int *)((char *)part + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)part + 4) + 4);
                        RestorePolygonSetColours(ownPolygonSet);
                    }
                    *(&part) += 8;
                }
            }
            *(&bone) += 28;
        }
    }
}

/* WHAT IT DOES: Gives every part of a skeleton a colour effect and applies it.
 * HOW: Goes through the bones and their parts and leaves out parts without a model.
 * Entry: the effect, the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x00684603 ff7 SetSkeletonColourEffect */
void SetSkeletonColourEffect(ModelDrawState *effect, Skeleton *skeleton)
{
    int ownPolygonSet;
    int partIndex;
    int part;
    int boneIndex;
    int thisBone;
    GraphicsState *graphicsState;

    if (skeleton) {
        graphicsState = GetGraphicsState();
        thisBone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)thisBone + 16) > 0 && (part = *(int *)((char *)thisBone + 24)) != 0) {
                for (partIndex = 0; partIndex < *(int *)((char *)thisBone + 16); partIndex++) {
                    if (*(int *)((char *)part + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)part + 4) + 4);
                        ApplyPolygonSetEffect(effect, (DrawnPolygonSet *)ownPolygonSet);
                    }
                    *(&part) += 8;
                }
            }
            *(&thisBone) += 28;
        }
    }
}

/* WHAT IT DOES: Calls a routine for the polygon set of every part of a skeleton.
 * HOW: The routine gets the value that is handed on and the polygon set.
 * Entry: the value to hand on, the routine, the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x006846B8 ff7 ForEachSkeletonPart */
void ForEachSkeletonPart(int passedValue, int routine, Skeleton *skeleton)
{
    int ownPolygonSet;
    int partIndex;
    int part;
    int boneIndex;
    int thisBone;
    GraphicsState *graphicsState;

    if (skeleton) {
        graphicsState = GetGraphicsState();
        thisBone = *(int *)((char *)skeleton + 20);
        for (boneIndex = 0; boneIndex < *(int *)((char *)skeleton + 16); boneIndex++) {
            if (*(int *)((char *)thisBone + 16) > 0 && (part = *(int *)((char *)thisBone + 24)) != 0) {
                for (partIndex = 0; partIndex < *(int *)((char *)thisBone + 16); partIndex++) {
                    if (*(int *)((char *)part + 4)) {
                        ownPolygonSet = *(int *)((char *)*(int *)((char *)part + 4) + 4);
                        ((int (*)(int, int))routine)(passedValue, ownPolygonSet);
                    }
                    *(&part) += 8;
                }
            }
            *(&thisBone) += 28;
        }
    }
}

/* WHAT IT DOES: Keeps the present vertex colours of every part of a skeleton as the ones to
 *      restore.
 * HOW: Calls the routine for one polygon set for all parts.
 * Entry: the skeleton or 0.
 * Exit: nothing. */
/* @implements 0x0068476B ff7 KeepSkeletonColours */
void KeepSkeletonColours(int skeleton)
{
    int passedValue;

    passedValue = 0;
    ForEachSkeletonPart(passedValue, (int)KeepSkeletonPartColours, (Skeleton *)skeleton);
}

/* WHAT IT DOES: Keeps the present vertex colours of one part of a skeleton.
 * HOW: Hands the polygon set on.
 * Entry: a value that is not used, the polygon set.
 * Exit: nothing. */
/* @implements 0x0068478F ff7 KeepSkeletonPartColours */
void KeepSkeletonPartColours(int unusedValue, int polygonSet)
{
    KeepPolygonSetColours(polygonSet);
}
