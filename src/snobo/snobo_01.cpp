/* @flags /Od /Ob1 /Oi */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }
inline float atan2f(float y, float x) { return ((float)atan2((double)y, (double)x)); }
inline float sqrtf(float x) { return ((float)sqrt((double)x)); }

/* WHAT IT DOES: Command 0 of the rider's animation script: the script has ended.
 * HOW: Returns 1 and stays on the same line, so that the script stops here until the rider
 *      takes another step.
 * Entry: nothing.
 * Exit: returns 1: nothing more in this frame. */
/* @implements 0x00720330 ff7 EndRiderScript */
int EndRiderScript(void)
{
    return 1;
}

/* WHAT IT DOES: Command 1 of the rider's animation script: moves the model to another pose.
 * HOW: Notes the pose and starts the move with the frames and the curve of the command. The
 *      script waits until the move is done.
 * Entry: the command.
 * Exit: returns 1: nothing more in this frame. */
/* @implements 0x0072033A ff7 ScriptRiderPose */
int ScriptRiderPose(RiderPoseCommand *command)
{
    riderPoseWanted = command->pose;
    ((Object *)snowboard->riderModel)->StartRiderPose(riderPoseWanted, command->frames, command->curve);
    riderScriptLine++;
    return 1;
}

/* WHAT IT DOES: Command 2 of the rider's animation script: begins a loop.
 * HOW: Keeps the line after this one and the number of repeats. Loops may stand in each other
 *      three deep; a fourth one stops the script.
 * Entry: the command.
 * Exit: returns 0 to go on, 1 when there are too many loops. */
/* @implements 0x0072038D ff7 ScriptRiderLoop */
int ScriptRiderLoop(RiderLoopCommand *command)
{
    if (riderLoopDepth >= 3) {
        return 1;
    }
    riderLoopDepth++;
    riderLoopStarts[riderLoopDepth] = riderScriptLine + 1;
    riderLoopRepeats[riderLoopDepth] = command->repeats;
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Command 3 of the rider's animation script: goes back to the start of the loop.
 * HOW: Takes one off the repeats and goes back, or leaves the loop when none are left. Outside
 *      of a loop it stops the script.
 * Entry: nothing.
 * Exit: returns 0 to go on, 1 when no loop is open. */
/* @implements 0x007203F5 ff7 ScriptRiderLoopEnd */
int ScriptRiderLoopEnd(void)
{
    if (riderLoopDepth <= 0) {
        return 1;
    }
    if (riderLoopRepeats[riderLoopDepth]) {
        riderLoopRepeats[riderLoopDepth]--;
        riderScriptLine = riderLoopStarts[riderLoopDepth];
    } else {
        riderScriptLine++;
        riderLoopDepth--;
    }
    return 0;
}

/* WHAT IT DOES: Command 4 of the rider's animation script: goes on at another line.
 * HOW: Sets the line from the command.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x00720478 ff7 ScriptRiderJumpTo */
int ScriptRiderJumpTo(RiderJumpToCommand *command)
{
    riderScriptLine = command->line;
    return 0;
}

/* WHAT IT DOES: Command 5 of the rider's animation script: names the line to go to when an
 *      event comes.
 * HOW: Marks one of the four events as awaited, forgets that it may have come already and keeps
 *      the line.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x0072048E ff7 ScriptRiderAwaitEvent */
int ScriptRiderAwaitEvent(RiderAwaitEventCommand *command)
{
    riderEventAwaited[command->event] = 1;
    riderEventReported[command->event] = 0;
    riderEventLines[command->event] = command->line;
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Command 6 of the rider's animation script: waits.
 * HOW: Returns 1 without moving on. Only an event or another step of the rider ends the wait.
 * Entry: nothing.
 * Exit: returns 1: nothing more in this frame. */
/* @implements 0x007204D9 ff7 ScriptRiderWait */
int ScriptRiderWait(void)
{
    return 1;
}

/* WHAT IT DOES: Command 7 of the rider's animation script: gives the rider another step.
 * HOW: Writes the step without the bit that says it is running, so that it starts anew in the
 *      next frame.
 * Entry: the command.
 * Exit: returns 1: nothing more in this frame. */
/* @implements 0x007204E3 ff7 ScriptRiderStep */
int ScriptRiderStep(RiderStepCommand *command)
{
    snowboard->riderStep = command->step;
    return 1;
}

/* WHAT IT DOES: Command 8 of the rider's animation script: makes the rider jump off.
 * HOW: Sets a speed upwards of 512 times the value of the command and the usual fall of 4096 in
 *      each frame, and counts the first frame in the air.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x00720502 ff7 ScriptRiderLeap */
int ScriptRiderLeap(RiderLeapCommand *command)
{
    snowboard->velocityY = -(float)command->strength * 512.0f;
    snowboard->fallStep = 0x45800000;
    snowboard->airFrames = 1;
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Command 9 of the rider's animation script: waits for a button.
 * HOW: Looks up the button in riderButtonMasks. With the second value set it waits until the
 *      button is up instead.
 * Entry: the command.
 * Exit: returns 0 when the button is as wanted, else 1 to wait. */
/* @implements 0x0072055E ff7 ScriptRiderAwaitButton */
int ScriptRiderAwaitButton(RiderAwaitButtonCommand *command)
{
    u16 buttons;

    buttons = snowboard->buttonsHeld;
    if (command->waitsForRelease) {
        buttons = ~buttons;
    }
    if (buttons & riderButtonMasks[command->button]) {
        riderScriptLine++;
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Command 10 of the rider's animation script: goes on at a line that depends on
 *      what the step decided.
 * HOW: riderScriptChoice picks one of the three lines of the command; with 0 the script simply
 *      goes on.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x007205CD ff7 ScriptRiderChoose */
int ScriptRiderChoose(u8 *command)
{
    if (riderScriptChoice) {
        riderScriptLine = command[riderScriptChoice];
    } else {
        riderScriptLine++;
    }
    return 0;
}

/* WHAT IT DOES: Command 11 of the rider's animation script: no longer waits for an event.
 * HOW: Clears the mark of the event.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x00720609 ff7 ScriptRiderForgetEvent */
int ScriptRiderForgetEvent(RiderForgetEventCommand *command)
{
    riderEventAwaited[command->event] = 0;
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Command 12 of the rider's animation script: hands a value to the routine of the
 *      step.
 * HOW: Writes riderScriptSignal; the steps read it as a number of pushes, or as the sign that a
 *      part of the animation has been reached.
 * Entry: the command.
 * Exit: returns 0 to go on. */
/* @implements 0x00720631 ff7 ScriptRiderSetSignal */
int ScriptRiderSetSignal(RiderSignalCommand *command)
{
    riderScriptSignal = command->signal;
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Command 13 of the rider's animation script: does nothing.
 * HOW: Goes on to the next line.
 * Entry: nothing.
 * Exit: returns 0 to go on. */
/* @implements 0x00720656 ff7 ScriptRiderNothing */
int ScriptRiderNothing(void)
{
    riderScriptLine++;
    return 0;
}

/* WHAT IT DOES: Stops the animation of the rider's model and forgets the sound of his board.
 * HOW: The time left for the move to a pose is set to 0, the sound to none and its volume to
 *      127, so that the next frame starts the sound again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072066D ff7 ResetRiderModelAndSound */
void ResetRiderModelAndSound(void)
{
    RiderModelState *model;

    model = snowboard->riderModel;
    model->poseTimeLeft = 0;
    riderSoundNow = 0;
    riderSoundVolume = 127;
}

/* WHAT IT DOES: Reports an event to the rider's animation script.
 * HOW: Marks the event as having come. The script goes to the line it named for it, if it waits
 *      for it.
 * Entry: the event, 0 to 3; 0 is the landing.
 * Exit: nothing. */
/* @implements 0x0072069C ff7 ReportRiderEvent */
void ReportRiderEvent(int event)
{
    riderEventReported[event] = 1;
}

/* WHAT IT DOES: Runs the step the rider is in and builds the matrix of his model.
 * HOW: The number of the step picks the routine that is called; bit 0x8000 tells it whether the
 *      step is new. A new step sets the script and the frame counter back. When drawing is on,
 *      the matrix is the tilt of the board times the turn of the rider, with the place in its
 *      last row, and the model is drawn with it.
 * Entry: the place; the work area; 1 to move the rider; 1 to draw his shadow as well.
 * Exit: nothing. */
/* @implements 0x007206AB ff7 UpdateRider */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void UpdateRider(FloatVector *place, EffectScratchWork *work, int movesRider, int drawsShadow)
{
    float myAngle;
    Matrix4 *turnMatrix;
    float turnSine;
    float curCosine;
    int joined[16];
    int turnedHere[16];
    int tilt[16];
    int isNew;
    int routine;

    riderPoseSet = (RiderPoseSet *)(snowboard->riderKind * 24 + (int)riderPoseSets);
    if (movesRider) {
        if (snowboard->riderStep & 0x8000) {
            isNew = 0;
        } else {
            ResetRiderScript();
            snowboard->riderStep |= 0x8000;
            isNew = 1;
            snowboard->stepFrames = 0;
        }
        routine = riderStepRoutines[snowboard->riderStep & 0xff];
        ((int (*)(int, int, int))routine)((int)snowboard + 328, isNew, (int)work);
        snowboard->stepFrames++;
        UpdateBoardSound((RiderSounding *)((int)snowboard + 328));
    }
    if (snowboard->drawsFrame == 1) {
        MakeTurnYXZ((SnowboardState *)((int)snowboard + 432), (Matrix4 *)tilt);
        myAngle = snowboard->riderTurn;
        turnMatrix = (Matrix4 *)turnedHere;
        turnSine = sinf(myAngle);
        curCosine = cosf(myAngle);
        *(int *)&turnMatrix->m00 = *(int *)&curCosine;
        *(int *)&turnMatrix->m01 = 0;
        *(int *)&turnMatrix->m02 = *(int *)&turnSine;
        turnMatrix->m03 = 0;
        *(int *)&turnMatrix->m10 = 0;
        *(int *)&turnMatrix->m11 = 0x3f800000;
        *(int *)&turnMatrix->m12 = 0;
        turnMatrix->m13 = 0;
        turnMatrix->m20 = -turnSine;
        *(int *)&turnMatrix->m21 = 0;
        *(int *)&turnMatrix->m22 = *(int *)&curCosine;
        turnMatrix->m23 = 0;
        *(int *)&turnMatrix->m30 = 0;
        *(int *)&turnMatrix->m31 = 0;
        *(int *)&turnMatrix->m32 = 0;
        turnMatrix->m33 = 0x3f800000;
        MultiplyRotation((int)tilt, (int)turnedHere, (int)joined);
        MultiplyRotation((int)joined, (int)riderModelTurn, (int)snowboard + 508);
        snowboard->modelX = *(int *)&place->x;
        snowboard->modelY = *(int *)&place->y;
        snowboard->modelZ = *(int *)&place->z;
        ((Object *)snowboard->riderModel)->DrawRiderModel((int)snowboard + 508);
        if (drawsShadow) {
            AddRiderShadow((int)work);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the rider's animation script back to its first line.
 * HOW: Clears the line, the open loops, the choice and the signal, stops the model's move
 *      between poses, takes away the mark that holds the rider still and forgets all four
 *      events.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00720984 ff7 ResetRiderScript */
void ResetRiderScript(void)
{
    RiderModelState *oneModel;
    int event;

    riderScriptLine = 0;
    riderLoopDepth = 0;
    riderScriptChoice = 0;
    riderScriptSignal = 0;
    oneModel = snowboard->riderModel;
    oneModel->poseTimeLeft = 0;
    snowboard->motionFlags = 0;
    for (event = 0; event < 4; event++) {
        riderEventAwaited[event] = 0;
        riderEventReported[event] = 0;
    }
}

/* WHAT IT DOES: Puts the rider's shadow on the ground below him while he is high above it.
 * HOW: It shows from the height that riderShadowHeights gives for his step until he is down
 *      again. The matrix is the slope of the ground times the turn of the rider, at the height
 *      of the ground. The shadow is model 272 in the ride of the story and 173 otherwise, and
 *      is drawn half seen through.
 * Entry: the work area, which is not used.
 * Exit: one entry is added to slopeThings while the shadow shows. */
/* @implements 0x00720A00 ff7 AddRiderShadow */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void AddRiderShadow(int work)
{
    float myAngle;
    Matrix4 *turnMatrix;
    float turnSine;
    float thisCosine;
    SlopeShadowEntry *slopeEntry;
    StoryShadowEntry *storyEntry;
    int place[2];
    int placeZ;
    int tiltHere[16];
    int riderMatrixArea[16];
    int shadowMatrix[12];
    int myShadowX;
    float shadowYWord;
    int shadowZ;
    int unused;
    s16 theStartHeight;
    s16 curHeight;

    curHeight = (int)(snowboard->groundHeight - snowboard->riderY) >> 12;
    if (riderShadowShown) {
        if (curHeight <= 0) {
            riderShadowShown = 0;
        }
    } else {
        theStartHeight = riderShadowHeights[*(s8 *)((char *)snowboard + 340)];
        if (theStartHeight && theStartHeight < curHeight) {
            riderShadowShown = 1;
        }
    }
    if (riderShadowShown) {
        MakeIdentityMatrix((Matrix4 *)shadowMatrix);
        GetRiderPlace((FloatVector *)place);
        MakeTurnYXZ((SnowboardState *)((int)snowboard + 420), (Matrix4 *)tiltHere);
        myAngle = -snowboard->riderTurn;
        turnMatrix = (Matrix4 *)riderMatrixArea;
        turnSine = sinf(myAngle);
        thisCosine = cosf(myAngle);
        *(int *)&turnMatrix->m00 = *(int *)&thisCosine;
        *(int *)&turnMatrix->m01 = 0;
        *(int *)&turnMatrix->m02 = *(int *)&turnSine;
        turnMatrix->m03 = 0;
        *(int *)&turnMatrix->m10 = 0;
        *(int *)&turnMatrix->m11 = 0x3f800000;
        *(int *)&turnMatrix->m12 = 0;
        turnMatrix->m13 = 0;
        turnMatrix->m20 = -turnSine;
        *(int *)&turnMatrix->m21 = 0;
        *(int *)&turnMatrix->m22 = *(int *)&thisCosine;
        turnMatrix->m23 = 0;
        *(int *)&turnMatrix->m30 = 0;
        *(int *)&turnMatrix->m31 = 0;
        *(int *)&turnMatrix->m32 = 0;
        turnMatrix->m33 = 0x3f800000;
        MultiplyRotation((int)tiltHere, (int)riderMatrixArea, (int)shadowMatrix);
        myShadowX = place[0];
        shadowYWord = snowboard->groundHeight * 0.00024414062f - (float)snowboard->pieceY;
        shadowZ = placeZ;
        if (snowboardInStory == 1) {
            storyEntry = (StoryShadowEntry *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(storyEntry, (const void *)shadowMatrix, 64);
            storyEntry->matrixKind = 0;
            storyEntry->model = 272;
            storyEntry->drawMode = 3;
            storyEntry->drawValue = 2;
        } else {
            slopeEntry = (SlopeShadowEntry *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(slopeEntry, (const void *)shadowMatrix, 64);
            slopeEntry->matrixKind = 0;
            slopeEntry->model = 173;
            slopeEntry->drawMode = 3;
            slopeEntry->drawValue = 2;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Step 26 of the rider: only plays his animation.
 * HOW: When the step is new, three values of the game's state are cleared that nothing else
 *      uses.
 * Entry: the rider's motion, which is not used; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00720D1E ff7 HoldRiderScript */
void HoldRiderScript(int rider, int isNew)
{
    if (isNew) {
        snowboard->heldValueZ = 0;
        snowboard->heldValueY = 0;
        snowboard->heldValueX = 0;
    }
    RunRiderScript();
}

/* WHAT IT DOES: Plays the rider's animation: runs his script and moves the model on by one
 *      frame.
 * HOW: A new step first sets the script back. Events that have come are looked at next. While
 *      the model has reached its pose, commands are carried out until one says to wait; a
 *      command number of 14 or more stops too. Each step has 64 lines of four bytes in the
 *      scripts of the rider.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00720D5D ff7 RunRiderScript */
void RunRiderScript(void)
{
    float timeLeft;
    u8 *command;

    if (!(snowboard->riderStep & 0x8000)) {
        ResetRiderScript();
    }
    CheckRiderEvents();
    *(int *)&timeLeft = snowboard->riderModel->poseTimeLeft;
    if (timeLeft == 0.0f) {
        while (1) {
            command = (u8 *)(riderPoseSet->scripts + (snowboard->riderStep & 0xff) * 64 * 4 + riderScriptLine * 4);
            if (*command >= 14) {
                break;
            }
            if (((int (*)(int))riderScriptCommands[*command])((int)command)) {
                break;
            }
        }
    }
    ((Object *)snowboard->riderModel)->MoveRiderPose(1.0f);
}

/* WHAT IT DOES: Sends the rider's script to another line when an event it waits for has come.
 * HOW: The first event that is both awaited and reported is taken: the line is set, its two
 *      marks are cleared and the move between poses is cut short.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00720E1D ff7 CheckRiderEvents */
void CheckRiderEvents(void)
{
    RiderModelState *oneModel;
    int event;

    for (event = 0; event < 4; event++) {
        if (riderEventAwaited[event] && riderEventReported[event]) {
            riderScriptLine = riderEventLines[event];
            riderEventReported[event] = 0;
            riderEventAwaited[event] = 0;
            oneModel = snowboard->riderModel;
            oneModel->poseTimeLeft = 0;
            break;
        }
    }
}

/* WHAT IT DOES: Steps 1 and 7 of the rider: rides straight on and takes the player's buttons.
 * HOW: The button for jumping starts a jump when he is less than 8 frames in the air. Left and
 *      right start a turn above a speed of 32; below it he turns on the spot by a 128th of a
 *      circle in each frame. Down or the button for braking starts the brake above 256, and up
 *      starts to push off below 256.
 * Entry: the rider's motion.
 * Exit: the step is changed when a button asks for it. */
/* @implements 0x00720E9B ff7 RideStraight */
void RideStraight(RiderRide *rider)
{
    rider->boardTurn = 0.0f;
    rider->pullShift = 0;
    riderScriptChoice = rider->speed < 256;
    RunRiderScript();
    if (snowboard->buttonsPressed & 0x40 && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (snowboard->buttonsHeld & 0x8000) {
        if (rider->speed > 32) {
            rider->step = 17;
        } else {
            rider->turn -= 0.049087387f;
        }
    } else if (snowboard->buttonsHeld & 0x2000) {
        if (rider->speed > 32) {
            rider->step = 18;
        } else {
            rider->turn += 0.049087387f;
        }
    } else if (snowboard->buttonsHeld & 0x4080 && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard->buttonsHeld & 0x1000) {
        rider->step = 2;
    }
    TurnRiderToCourse(rider);
}

/* WHAT IT DOES: Step 17 of the rider: steers to the left.
 * HOW: How far he leans grows to 32, or to 128 at twice the speed while a shoulder button is
 *      held for a sharp turn, and goes back when left is let go. Up to 32 moves the model
 *      toward the pose for the left side; the rest turns the board across the way he goes. Then
 *      the way he goes is turned. He loses his footing when he leans too far for his speed
 *      (step 23); else jump, the other side, brake or push may follow, and step 1 when he
 *      stands upright again.
 * Entry: the rider's motion; 1 when the step is new; the work area, which is only handed on.
 * Exit: speed, turn and perhaps the step are changed. */
/* @implements 0x00721002 ff7 SteerRiderLeft */
void SteerRiderLeft(RiderRide *rider, int isNew, int work)
{
    int change;
    int goal;

    if (isNew) {
        rider->lean = 0;
        rider->sharpTurnTime = 0;
        rider->pullShift = 0;
        ((Object *)snowboard->riderModel)->SetRiderStartPose(riderPoseSet->uprightPose);
    }
    goal = snowboard->buttonsHeld & 0x8000 ? snowboard->buttonsHeld & 0xc ? 128 : 32 : 0;
    change = snowboard->buttonsHeld & 0xc ? 2 : 1;
    if (!goal) {
        change *= 2;
    }
    if (rider->lean < goal) {
        rider->lean += change;
        if (rider->lean > goal) {
            rider->lean = goal;
        }
    } else if (rider->lean > goal) {
        rider->lean -= change;
        if (rider->lean < 0) {
            rider->lean = 0;
        }
    }
    goal = rider->lean;
    if (goal > 32) {
        rider->boardTurn = (float)(-(goal - 32) * 8) * 0.0015339808f;
        goal = 32;
    } else {
        rider->boardTurn = 0.0f;
    }
    ((Object *)snowboard->riderModel)->BlendRiderPoses(-1, riderPoseSet->leftPose, (float)(goal * 128) / 4096.0f);
    if (rider->lean > 32) {
        rider->sharpTurnTime += rider->lean >> 5;
    } else if (rider->sharpTurnTime) {
        rider->sharpTurnTime--;
    }
    TurnRiderCourse(rider, -rider->lean, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider)) {
        rider->step = 23;
    } else if (snowboard->buttonsPressed & 0x40 && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (!rider->lean) {
        rider->step = snowboard->buttonsHeld & 0x2000 ? 18 : 1;
    } else if (snowboard->buttonsHeld & 0x4080 && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard->buttonsHeld & 0x1000) {
        rider->step = 2;
    }
}

/* WHAT IT DOES: Step 18 of the rider: steers to the right.
 * HOW: How far he leans grows to 32, or to 128 at twice the speed while a shoulder button is
 *      held for a sharp turn, and goes back when right is let go. Up to 32 moves the model
 *      toward the pose for the right side; the rest turns the board across the way he goes.
 *      Then the way he goes is turned. He loses his footing when he leans too far for his speed
 *      (step 24); else jump, the other side, brake or push may follow, and step 1 when he
 *      stands upright again.
 * Entry: the rider's motion; 1 when the step is new; the work area, which is only handed on.
 * Exit: speed, turn and perhaps the step are changed. */
/* @implements 0x007212D7 ff7 SteerRiderRight */
void SteerRiderRight(RiderRide *rider, int isNew, int work)
{
    int change;
    int goal;

    if (isNew) {
        rider->lean = 0;
        rider->sharpTurnTime = 0;
        rider->pullShift = 0;
        ((Object *)snowboard->riderModel)->SetRiderStartPose(riderPoseSet->uprightPose);
    }
    goal = snowboard->buttonsHeld & 0x2000 ? snowboard->buttonsHeld & 0xc ? 128 : 32 : 0;
    change = snowboard->buttonsHeld & 0xc ? 2 : 1;
    if (!goal) {
        change *= 2;
    }
    if (rider->lean < goal) {
        rider->lean += change;
        if (rider->lean > goal) {
            rider->lean = goal;
        }
    } else if (rider->lean > goal) {
        rider->lean -= change;
        if (rider->lean < 0) {
            rider->lean = 0;
        }
    }
    goal = rider->lean;
    if (goal > 32) {
        rider->boardTurn = (float)(goal * 8 + (-256)) * 0.0015339808f;
        goal = 32;
    } else {
        rider->boardTurn = 0.0f;
    }
    ((Object *)snowboard->riderModel)->BlendRiderPoses(-1, riderPoseSet->rightPose, (float)(goal * 128) / 4096.0f);
    if (rider->lean > 32) {
        rider->sharpTurnTime += rider->lean >> 5;
    } else if (rider->sharpTurnTime) {
        rider->sharpTurnTime--;
    }
    TurnRiderCourse(rider, rider->lean, work);
    TurnRiderToCourse(rider);
    if (LosesRiderFooting(rider)) {
        rider->step = 24;
    } else if (snowboard->buttonsPressed & 0x40 && rider->airFrames < 8) {
        rider->step = ChooseRiderJump(rider);
    } else if (!rider->lean) {
        rider->step = snowboard->buttonsHeld & 0x8000 ? 17 : 1;
    } else if (snowboard->buttonsHeld & 0x4080 && rider->speed > 256) {
        rider->step = 22;
    } else if (rider->speed < 256 && snowboard->buttonsHeld & 0x1000) {
        rider->step = 2;
    }
}

/* WHAT IT DOES: Picks the kind of jump the rider makes.
 * HOW: Above a speed of 1024 he makes the big jump on ground that is marked for it or on a
 *      piece marked for it. Else left and right choose the jump to that side.
 * Entry: the rider's motion.
 * Exit: returns the step: 6 the big jump, 5 left, 4 right, 3 straight. */
/* @implements 0x007215A7 ff7 ChooseRiderJump */
int ChooseRiderJump(RiderRide *rider)
{
    if (rider->speed > 0x400) {
        if (snowboard->groundKind & 8) {
            return 6;
        }
        if (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 1) {
            return 6;
        }
    }
    if (snowboard->buttonsHeld & 0x8000) {
        return 5;
    }
    if (snowboard->buttonsHeld & 0x2000) {
        return 4;
    }
    return 3;
}

/* WHAT IT DOES: Turns the way the rider goes to one side.
 * HOW: The turn gets smaller with his speed and, above 8 frames in the air, with the time in
 *      the air; above 24 there is none. The speed left gets smaller with the turn.
 * Entry: the rider's motion; how far he leans, below 0 for left; the work area, which is not
 *        used.
 * Exit: the two parts of the speed along the ground are set. */
/* @implements 0x00721643 ff7 TurnRiderCourse */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TurnRiderCourse(RiderRide *rider, int lean, int work)
{
    int thisSpeedPart;
    float angle;
    float turned[2];
    float ownTurnedZ;

    if (rider->airFrames > 24) {
        return;
    }
    thisSpeedPart = rider->speed * rider->speed >> 15;
    lean = lean * (384 - thisSpeedPart) / 384;
    if (rider->airFrames > 8) {
        lean = lean * (24 - rider->airFrames) >> 4;
    }
    angle = (float)(lean >> 2) * 0.0015339808f;
    ((int (*)(int, int, int))TurnVectorUpright)(*(int *)&angle, (int)rider + 48, (int)turned);
    thisSpeedPart = 0x4000 - (thisSpeedPart * abs(lean) >> 4) >> 2;
    rider->velocityX = (float)thisSpeedPart * turned[0] / 4096.0f;
    rider->velocityZ = (float)thisSpeedPart * ownTurnedZ / 4096.0f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns a vector about the upright axis.
 * HOW: Writes the matrix of the turn and multiplies the vector by it.
 * Entry: the angle; the vector; where the result goes.
 * Exit: nothing. */
/* @implements 0x00721722 ff7 TurnVectorUpright */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TurnVectorUpright(float angle, int vector, int result)
{
    Matrix4 *turnMatrix;
    float turnSine;
    float cosine;
    int turn[16];

    turnMatrix = (Matrix4 *)turn;
    turnSine = sinf(angle);
    cosine = cosf(angle);
    *(int *)&turnMatrix->m00 = *(int *)&cosine;
    *(int *)&turnMatrix->m01 = 0;
    *(int *)&turnMatrix->m02 = *(int *)&turnSine;
    turnMatrix->m03 = 0;
    *(int *)&turnMatrix->m10 = 0;
    *(int *)&turnMatrix->m11 = 0x3f800000;
    *(int *)&turnMatrix->m12 = 0;
    turnMatrix->m13 = 0;
    turnMatrix->m20 = -turnSine;
    *(int *)&turnMatrix->m21 = 0;
    *(int *)&turnMatrix->m22 = *(int *)&cosine;
    turnMatrix->m23 = 0;
    *(int *)&turnMatrix->m30 = 0;
    *(int *)&turnMatrix->m31 = 0;
    *(int *)&turnMatrix->m32 = 0;
    turnMatrix->m33 = 0x3f800000;
    RotateVectorBack((int)turn, vector, result);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells whether the rider leans too far for his speed.
 * HOW: The limit is 140 less the square of the speed over 65536. In the air he never slips.
 * Entry: the rider's motion.
 * Exit: returns 1 when he slips. */
/* @implements 0x007217FF ff7 LosesRiderFooting */
int LosesRiderFooting(RiderRide *rider)
{
    if (rider->airFrames) {
        return 0;
    }
    return 140 - (rider->speed * rider->speed >> 16) < rider->lean;
}

/* WHAT IT DOES: Steps 3 to 5 of the rider: a jump straight on or to one side.
 * HOW: The script of the step does the jump; here the board is put straight and the rider is
 *      turned to the way he goes.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x0072183E ff7 RunRiderJump */
void RunRiderJump(RiderRide *rider)
{
    rider->boardTurn = 0.0f;
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/* WHAT IT DOES: Step 6 of the rider: the big jump.
 * HOW: The script of the step does the jump; here the board is put straight and the rider is
 *      turned to the way he goes.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x0072185E ff7 RunRiderBigJump */
void RunRiderBigJump(RiderRide *rider)
{
    rider->boardTurn = 0.0f;
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/* WHAT IT DOES: Steps 8 and 9 of the rider: he stumbles to one side after a hit.
 * HOW: At the start the speed falls to a third, or to a half in the story, and one mistake is
 *      counted. The way he goes swings to the side of the hit, less in every frame, with some
 *      chance added while left or right is held.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x0072187E ff7 StumbleRider */
void StumbleRider(RiderStumble *rider, int isNew)
{
    float speedLeft;
    s16 swing;

    if (isNew) {
        if (!snowboardInStory) {
            speedLeft = 0.33333334f;
        } else {
            speedLeft = 0.5f;
        }
        rider->swing = rider->step - 8 ? 24 : -24;
        rider->boardTurn = 0;
        rider->velocityX *= speedLeft;
        rider->velocityZ *= speedLeft;
        rider->pullShift = 0;
        snowboard->mistakeCount++;
    }
    swing = snowboard->buttonsHeld & 0x8000 ? -((rand() & 0xf) + 4) : snowboard->buttonsHeld & 0x2000 ? (rand() & 0xf) + 4 : 0;
    swing += rider->swing;
    TurnVectorInPlace((float)swing * 0.0015339808f, (int)rider + 48);
    if (rider->swing) {
        rider->swing += rider->swing > 0 ? -2 : 2;
    }
    RunRiderScript();
    TurnRiderToCourse((RiderRide *)rider);
}

/* WHAT IT DOES: Turns a vector about the upright axis, in place.
 * HOW: Writes the matrix of the turn, multiplies the vector by it and copies the result back.
 * Entry: the angle; the vector.
 * Exit: the vector is turned. */
/* @implements 0x007219E8 ff7 TurnVectorInPlace */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TurnVectorInPlace(float angle, int vector)
{
    Matrix4 *turnMatrix;
    float turnSine;
    float cosine;
    int thisTurn[16];
    int resultX;
    int myTurnedY;
    int resultZ;

    turnMatrix = (Matrix4 *)thisTurn;
    turnSine = sinf(angle);
    cosine = cosf(angle);
    *(int *)&turnMatrix->m00 = *(int *)&cosine;
    *(int *)&turnMatrix->m01 = 0;
    *(int *)&turnMatrix->m02 = *(int *)&turnSine;
    turnMatrix->m03 = 0;
    *(int *)&turnMatrix->m10 = 0;
    *(int *)&turnMatrix->m11 = 0x3f800000;
    *(int *)&turnMatrix->m12 = 0;
    turnMatrix->m13 = 0;
    turnMatrix->m20 = -turnSine;
    *(int *)&turnMatrix->m21 = 0;
    *(int *)&turnMatrix->m22 = *(int *)&cosine;
    turnMatrix->m23 = 0;
    *(int *)&turnMatrix->m30 = 0;
    *(int *)&turnMatrix->m31 = 0;
    *(int *)&turnMatrix->m32 = 0;
    turnMatrix->m33 = 0x3f800000;
    RotateVectorBack((int)thisTurn, vector, (int)&resultX);
    *(Block12 *)vector = *(Block12 *)&resultX;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Step 2 of the rider: pushes himself along while he is slow, and turns with left
 *      and right.
 * HOW: While riderScriptSignal counts down, a push of 12288 is added in the direction he looks.
 *      The turn is up to 32 of 4096 steps of a circle and gets smaller with his speed. The
 *      script learns whether to stop pushing.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: the direction and the speed are turned; riderScriptChoice is 0 only when the speed is
 *        below 256 and up is held. */
/* @implements 0x00721AD9 ff7 PushRiderOff */
void PushRiderOff(RiderPush *rider, int isNew)
{
    float angle;
    float turnLimit;

    if (isNew) {
        rider->pullShift = 1;
    }
    if (riderScriptSignal) {
        float pushVector[3] = {0.0f, 0.0f, -12288.0f};

        TurnVectorInPlace(rider->turn, (int)pushVector);
        rider->velocityX += pushVector[0];
        rider->velocityZ += pushVector[2];
        riderScriptSignal--;
    }
    turnLimit = (float)(32 - (rider->speed >> 4)) * 0.0015339808f;
    angle = snowboard->buttonsHeld & 0x8000 ? -turnLimit : snowboard->buttonsHeld & 0x2000 ? turnLimit : 0.0f;
    if (angle != 0.0f) {
        rider->turn += angle;
        TurnVectorInPlace(angle, (int)rider + 48);
    }
    riderScriptChoice = rider->speed >= 256 || !(snowboard->buttonsHeld & 0x1000);
    RunRiderScript();
    if ((rider->step & 0xff) != 2) {
        rider->pullShift = 0;
    }
}

/* WHAT IT DOES: Steps 13 and 15 of the rider: he lies on the ground and gets up again.
 * HOW: At the start he stands still, and the way of getting up that the fall has chosen is
 *      handed to the script. Once the script gives its signal, he turns toward the direction of
 *      the course by up to a 256th of a circle in each frame.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00721C61 ff7 GetRiderUp */
void GetRiderUp(RiderGetUp *rider, int isNew)
{
    if (isNew) {
        riderScriptChoice = riderGetUpChoice;
        rider->velocityX = 0;
        rider->velocityZ = 0;
        rider->motionFlags |= 1;
    }
    RunRiderScript();
    if (riderScriptSignal) {
        rider->turn = ((float (*)(float, int, int))TurnTowardAngle)((float)snowboard->pathAngle * 0.0015339808f, *(int *)((char *)rider + 136), 0x3cc90fdb);
    }
}

/* WHAT IT DOES: Steps 19 to 21 and 25 of the rider: he stands still until up is held.
 * HOW: At the start his speed is taken away. The script learns in every frame whether up is
 *      held.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00721CE6 ff7 HoldRiderStill */
void HoldRiderStill(RiderHold *rider, int isNew)
{
    if (isNew) {
        rider->velocityZ = 0;
        rider->velocityX = 0;
        rider->motionFlags |= 1;
    }
    riderScriptChoice = snowboard->buttonsHeld & 0x1000 ? 1 : 0;
    RunRiderScript();
}

/* WHAT IT DOES: Step 22 of the rider: brakes with the board across the way.
 * HOW: How far he brakes grows by 2 up to 32 while down or the button for braking is held and
 *      goes back when it is let go. The model stands between two poses along a sine. On the
 *      ground he loses a 32nd of his speed in each frame. When he is upright again, step 1
 *      follows.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00721D32 ff7 BrakeRider */
void BrakeRider(RiderRide *rider, int isNew)
{
    float lossPart;
    int wanted;
    int amount;

    if (isNew) {
        rider->spinSpeed = 0;
        rider->lean = 0;
        rider->pullShift = 4;
    }
    amount = rider->lean;
    wanted = snowboard->buttonsHeld & 0x4080 && !rider->spinSpeed ? 32 : 0;
    if (wanted > amount) {
        amount += 2;
    } else if (wanted < amount) {
        amount -= 2;
        if (amount < 0) {
            amount = 0;
        }
    }
    rider->lean = amount;
    ((Object *)snowboard->riderModel)->BlendRiderPoses(riderPoseSet->brakeStartPose, riderPoseSet->brakePose, (float)-PsxSin(amount * 32 + 0x800) / 4096.0f);
    if (!rider->airFrames) {
        lossPart = 0.03125f;
        rider->velocityX -= rider->velocityX * lossPart;
        rider->velocityZ -= rider->velocityZ * lossPart;
        TurnRiderToCourse(rider);
    }
    if (!rider->lean) {
        rider->step = 1;
        rider->pullShift = 0;
    }
}

/* WHAT IT DOES: Step 23 of the rider: he has steered too hard to the left and spins.
 * HOW: At the start the spin is set to 128 steps to the left for 64 frames and a mistake is
 *      counted. The way he goes is still turned as he leaned.
 * Entry: the rider's motion; 1 when the step is new; the work area, which is only handed on.
 * Exit: nothing. */
/* @implements 0x00721E8E ff7 SpinRiderLeft */
void SpinRiderLeft(RiderRide *rider, int isNew, int work)
{
    if (isNew) {
        rider->spinSpeed = 0xff80;
        rider->spinTurn = 0;
        rider->spinFrames = 64;
        rider->boardTurn = 0.0f;
        rider->pullShift = 0;
        snowboard->mistakeCount++;
    }
    TurnRiderCourse(rider, -rider->lean, work);
    TurnSpinningRider(rider, work);
}

/* WHAT IT DOES: Step 24 of the rider: he has steered too hard to the right and spins.
 * HOW: At the start the spin is set to 128 steps to the right for 64 frames and a mistake is
 *      counted. The way he goes is turned to the left as in the other spin, though he leaned to
 *      the right.
 * Entry: the rider's motion; 1 when the step is new; the work area, which is only handed on.
 * Exit: nothing. */
/* @implements 0x00721F0D ff7 SpinRiderRight */
void SpinRiderRight(RiderRide *rider, int isNew, int work)
{
    if (isNew) {
        rider->spinSpeed = 128;
        rider->spinTurn = 0;
        rider->spinFrames = 64;
        rider->boardTurn = 0.0f;
        rider->pullShift = 0;
        snowboard->mistakeCount++;
    }
    TurnRiderCourse(rider, -rider->lean, work);
    TurnSpinningRider(rider, work);
}

/* WHAT IT DOES: Turns the rider while he spins.
 * HOW: The spin gets up to its speed in eight frames, runs until its frames are over or he is
 *      slower than 512, and then stops in two frames. When it has stopped, event 1 is reported
 *      to the script.
 * Entry: the rider's motion; the work area, which is not used.
 * Exit: nothing. */
/* @implements 0x00721F8C ff7 TurnSpinningRider */
void TurnSpinningRider(RiderRide *rider, int work)
{
    if (rider->speed < 512) {
        rider->spinFrames = 0;
    }
    if (rider->spinFrames) {
        if (rider->spinSpeed != rider->spinTurn) {
            rider->spinTurn += rider->spinSpeed >> 3;
        }
        rider->spinFrames--;
    } else if (rider->spinTurn) {
        rider->spinTurn -= rider->spinSpeed >> 1;
    } else {
        riderSpinOver = 1;
    }
    rider->turn = (float)rider->spinTurn * 0.0015339808f + rider->turn;
    RunRiderScript();
}

/* WHAT IT DOES: Steps 10, 12 and 14 of the rider: he crashes and falls.
 * HOW: At the start he keeps half his speed, in step 12 backwards. Two mistakes are counted.
 *      Above a speed of 1280 the frame number picks one of three ways of getting up, else it is
 *      the plain one. When the script gives its signal he slides to a stop.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00722050 ff7 CrashRider */
void CrashRider(RiderRide *rider, int isNew)
{
    float keepPart;

    if (isNew) {
        keepPart = 0.5f;
        if ((rider->step & 0xff) == 12) {
            rider->velocityX = -rider->velocityX;
            rider->velocityZ = -rider->velocityZ;
        }
        rider->velocityX *= keepPart;
        rider->velocityZ *= keepPart;
        rider->boardTurn = 0.0f;
        rider->pullShift = 0;
        snowboard->mistakeCount += 2;
        riderGetUpChoice = rider->speed > 0x500 ? snowboard->frameNumber % 3 + 1 : 0;
    }
    if (riderScriptSignal) {
        SlideFallenRider(rider);
    }
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/* WHAT IT DOES: Step 11 of the rider: he is knocked down, for example by a ceiling.
 * HOW: Counts one mistake at the start and lets him slide to a stop.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x0072214A ff7 KnockRiderDown */
void KnockRiderDown(RiderRide *rider, int isNew)
{
    if (isNew) {
        rider->boardTurn = 0.0f;
        snowboard->mistakeCount++;
    }
    SlideFallenRider(rider);
    RunRiderScript();
    TurnRiderToCourse(rider);
}

/* WHAT IT DOES: Lets the rider who has fallen slide to a stop.
 * HOW: Only when he is no more than 4 frames in the air. He loses a 32nd of his speed in each
 *      frame; below 384 the slope pulls him less. When he is slower than 256, or after 240
 *      frames, the script is told that he has stopped.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x00722193 ff7 SlideFallenRider */
void SlideFallenRider(RiderRide *rider)
{
    float lossPart;

    lossPart = 0.03125f;
    if (rider->airFrames > 4) {
    } else {
        rider->velocityX -= rider->velocityX * lossPart;
        rider->velocityZ -= rider->velocityZ * lossPart;
        if (rider->speed < 384) {
            rider->pullShift = 3;
        }
        if ((!riderScriptChoice && rider->speed < 256) || rider->stepFrames > 240) {
            rider->pullShift = 0;
            riderScriptChoice = 1;
        }
    }
}

/* WHAT IT DOES: Step 16 of the rider: waits for the player to set off.
 * HOW: Once the script has given its signal, up starts to push off.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x00722235 ff7 WaitForRiderStart */
void WaitForRiderStart(RiderStart *rider)
{
    RunRiderScript();
    if (riderScriptSignal && snowboard->buttonsHeld & 0x1000) {
        rider->step = 2;
    }
}

/* WHAT IT DOES: The steps in which the rider stands still: 0, 27 and 29 to 31.
 * HOW: Plays the animation and sets the mark that keeps him from being moved.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x00722269 ff7 HoldRiderInPlace */
void HoldRiderInPlace(int *rider)
{
    RunRiderScript();
    *rider |= 1;
}

/* WHAT IT DOES: Step 28 of the rider: brakes behind the goal and turns to a stop. In the story
 *      it does nothing.
 * HOW: He loses a 16th of his speed in each frame and turns faster and faster until he looks
 *      along the piece, half a turn round, to within 64 of 4096 steps. Then he stands still and
 *      the script is told so.
 * Entry: the rider's motion; 1 when the step is new.
 * Exit: nothing. */
/* @implements 0x00722280 ff7 StopRiderAtGoal */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StopRiderAtGoal(RiderGoalStop *rider, int isNew)
{
    int turnUnits;
    float friction;

    if (snowboardInStory == 1) {
    } else {
        if (isNew) {
            rider->turnStep = 0;
        }
        if (!riderScriptChoice) {
            friction = 0.0625f;
            rider->velocityX -= rider->velocityX * friction;
            rider->velocityZ -= rider->velocityZ * friction;
            if (rider->turnStep < 64) {
                rider->turnStep += 8;
            }
            rider->turn -= (float)rider->turnStep * 0.0015339808f;
            turnUnits = (int)(rider->turn * 651.8986f);
            if ((abs(turnUnits - snowboard->pieceAngle) + 0x800 & 0xfff) < 64) {
                riderScriptChoice = 1;
                rider->velocityZ = 0.0f;
                rider->velocityX = 0.0f;
                rider->motionFlags |= 1;
            }
        }
        RunRiderScript();
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns the rider to the way he goes.
 * HOW: Only when his speed is 128 or more. The angle comes near by a 256th of a circle in each
 *      frame.
 * Entry: the rider's motion.
 * Exit: the angle he looks in is set. */
/* @implements 0x00722394 ff7 TurnRiderToCourse */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TurnRiderToCourse(RiderRide *rider)
{
    float courseAngle;
    float speedZ;
    float speedXUsed;

    if (rider->speed >= 128) {
        speedXUsed = rider->velocityX;
        speedZ = rider->velocityZ;
        courseAngle = atan2f(speedXUsed, speedZ);
        rider->turn = ((float (*)(float, int, int))TurnTowardAngle)(courseAngle + 3.1415927f, *(int *)((char *)rider + 136), 0x3cc90fdb);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out the speed of the rider and moves him along the slope.
 * HOW: On the ground the pull of the slope against his speed counts in full; one along with it
 *      counts less the faster he goes. With the boost it counts twice. On ground of the kind 8
 *      his speed is also given to him downwards, so that he stays on the ground. In the air he
 *      only loses a small part of his speed, more the longer he is up. The length of the speed
 *      is worked out at the end.
 * Entry: the rider's motion; the second value is not used.
 * Exit: place, speed, direction and the length of the speed over 256 are set. */
/* @implements 0x007223FD ff7 AccelerateRider */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void AccelerateRider(RiderMotion *rider, int notUsed)
{
    int myAirDivisor;
    int downSpeed;
    int speedSignZ;
    int thePullSignZ;
    int goesRight;
    int thisPullSignX;
    int length;
    int divisor;
    float square;
    float curShortZ;
    float shortXWord;
    float curScale;
    int shift;
    float curAirLoss;
    u8 firstSignKept;
    float addZ;
    float pullZ;
    float addX;
    float pullX;
    u8 speedSignKept;
    float onePullPart;
    float slowPart;
    float inverse;

    if (!(rider->motionFlags & 1)) {
        if (rider->airFrames < 1) {
            divisor = 1 << rider->pullShift;
            onePullPart = 1.0f / (float)divisor;
            pullX = rider->slopePullX * onePullPart;
            addX = rider->velocityX;
            length = rider->speed;
            slowPart = 1.0f - (float)length / 2048.0f;
            if (pullX >= 0.0f) {
                thisPullSignX = 1;
            } else {
                thisPullSignX = 0;
            }
            firstSignKept = thisPullSignX;
            if (addX >= 0.0f) {
                goesRight = 1;
            } else {
                goesRight = 0;
            }
            speedSignKept = goesRight;
            if (firstSignKept != speedSignKept) {
                addX = pullX;
            } else {
                addX = slowPart * pullX;
            }
            pullZ = rider->slopePullZ * onePullPart;
            addZ = rider->velocityZ;
            if (pullZ >= 0.0f) {
                thePullSignZ = 1;
            } else {
                thePullSignZ = 0;
            }
            firstSignKept = thePullSignZ;
            if (addZ >= 0.0f) {
                speedSignZ = 1;
            } else {
                speedSignZ = 0;
            }
            speedSignKept = speedSignZ;
            if (firstSignKept != speedSignKept) {
                addZ = pullZ;
            } else {
                addZ = slowPart * pullZ;
            }
            if (!snowboardInStory && snowboard->hasBoost) {
                addX *= 2.0f;
                addZ *= 2.0f;
            }
            rider->velocityX += addX;
            rider->velocityZ += addZ;
            if (((rider->step & 0xff) < 3 || (rider->step & 0xff) > 6) && snowboard->groundKind & 8) {
                downSpeed = rider->speed * 0x800 / 0x800;
                rider->velocityY = (float)downSpeed;
                rider->fallStep = 0;
            }
        } else {
            shift = 16 - (rider->airFrames >> 2);
            if (shift < 6) {
                shift = 6;
            }
            myAirDivisor = 1 << shift;
            curAirLoss = 1.0f / (float)myAirDivisor;
            rider->velocityX -= rider->velocityX * curAirLoss;
            rider->velocityZ -= rider->velocityZ * curAirLoss;
        }
        square = rider->velocityX * rider->velocityX + rider->velocityZ * rider->velocityZ;
        inverse = 1.0f / sqrtf(square);
        rider->headingX = rider->velocityX * inverse;
        rider->headingY = 0;
        rider->headingZ = rider->velocityZ * inverse;
        rider->placeX += rider->velocityX;
        rider->placeZ += rider->velocityZ;
    }
    curScale = 0.00390625f;
    shortXWord = rider->velocityX * curScale;
    curShortZ = rider->velocityZ * curScale;
    rider->speed = (int)sqrtf(shortXWord * shortXWord + curShortZ * curShortZ);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets the rider fall until he touches the ground.
 * HOW: Adds the fall to the speed and the speed to the height; down is the larger number. On
 *      pieces marked with 32 a rider on the ground is kept on it, but not in the story. When he
 *      touches the ground, event 0 is reported to the script and the fall starts from the speed
 *      he came down with, less 4096.
 * Entry: the rider's motion.
 * Exit: height, speed downwards and the frames in the air are set. */
/* @implements 0x00722746 ff7 LandRider */
void LandRider(RiderFall *rider)
{
    rider->velocityY += rider->fallStep;
    rider->height += rider->velocityY;
    if (!snowboardInStory && (snowboard->coursePart->pieceFlags[snowboard->pieceInPart] & 0x20 && !rider->airFrames)) {
        rider->height = rider->groundHeight;
    }
    if (rider->height > rider->groundHeight) {
        rider->height = rider->groundHeight;
        rider->fallStep = rider->velocityY;
        rider->velocityY = 0.0f;
        rider->airFrames = 0;
        riderEventReported[0] = 1;
        if (rider->fallStep > 4096.0f) {
            rider->fallStep -= 4096.0f;
        } else {
            rider->fallStep = 4096.0f;
        }
    } else {
        rider->airFrames++;
        rider->fallStep = 4096.0f;
    }
}

/* WHAT IT DOES: Turns an angle toward another one by no more than a given step.
 * HOW: Takes the shorter way round.
 * Entry: the angle wanted; the angle now; the largest step.
 * Exit: returns the new angle, between 0 and a full circle. */
/* @implements 0x0072284A ff7 TurnTowardAngle */
float TurnTowardAngle(float wanted, float angle, float largestStep)
{
    float difference;

    difference = ((float (*)(int))WrapAngleToCircle)(*(int *)&wanted) - ((float (*)(int))WrapAngleToCircle)(*(int *)&angle);
    if (difference < 0.0f) {
        difference += 6.2831855f;
    }
    if (difference < 3.1415927f) {
        if (difference > largestStep) {
            difference = largestStep;
        }
    } else {
        difference = -(6.2831855f - difference);
        largestStep = -largestStep;
        if (difference < largestStep) {
            difference = largestStep;
        }
    }
    return WrapAngleToCircle(angle + difference);
}

/* WHAT IT DOES: Brings an angle between 0 and a full circle.
 * HOW: Takes away or adds full circles until it fits.
 * Entry: the angle.
 * Exit: returns it. */
/* @implements 0x007228F1 ff7 WrapAngleToCircle */
float WrapAngleToCircle(float angle)
{
    while (angle > 6.2831855f) {
        angle -= 6.2831855f;
    }
    while (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* WHAT IT DOES: Slows the rider down when he hits the edge of the course, or lets him stumble
 *      or fall.
 * HOW: His step, his speed in three classes and the angle of the hit in three classes pick an
 *      entry of riderEdgeHits. 255 does nothing, 254 takes a quarter of the speed with a
 *      scraping sound, 8 makes him stumble to the side away from the half of the piece he is
 *      on, and any other entry is the next step.
 * Entry: the rider's motion; how steep the hit was.
 * Exit: speed or step is changed. */
/* @implements 0x00722935 ff7 BounceRider */
void BounceRider(RiderBounce *rider, int hitAngle)
{
    u16 outcome;
    int entry;

    entry = (rider->step & 0xff) * 9;
    if (rider->speed > 512) {
        entry++;
    }
    if (rider->speed > 0x500) {
        entry++;
    }
    if (hitAngle > 512) {
        entry += 3;
    }
    if (hitAngle > 0x400) {
        entry += 3;
    }
    outcome = riderEdgeHits[entry];
    switch (outcome) {
    case 255:
        break;
    case 254:
        PlaySnowboardSound(3, 309, 0);
        rider->velocityX -= rider->velocityX / 4.0f;
        rider->velocityZ -= rider->velocityZ / 4.0f;
        break;
    case 8:
        if (snowboard->faceNumber % 12 > 6) {
            outcome++;
        }
    default:
        PlaySnowboardSound(3, 239, 0);
        rider->step = outcome;
    }
}

/* WHAT IT DOES: Keeps the sound of the board on the snow going.
 * HOW: The step picks the sound; none while he is more than 8 frames in the air, and another
 *      one on ground of the kind 4. When the sound changes, sound command 40 starts it and
 *      command 164 stops it. Its volume follows an eighth of the speed, up to 127, through
 *      command 160.
 * Entry: the rider's motion.
 * Exit: nothing. */
/* @implements 0x00722A64 ff7 UpdateBoardSound */
void UpdateBoardSound(RiderSounding *rider)
{
    s16 volume;
    s16 thisSound;

    if (rider->airFrames > 8) {
        thisSound = 0;
    } else {
        thisSound = riderBoardSounds[rider->step];
        if (thisSound == 237 && snowboard->groundKind & 4) {
            thisSound = 261;
        }
    }
    if (thisSound != riderSoundNow) {
        riderSoundNow = thisSound;
        switch (thisSound) {
        case 0:
            riderSoundVolume = 0;
            snowboard->soundCommand->command = 164;
            snowboard->soundCommand->firstValue = 1;
            snowboard->soundCommand->secondValue = 0;
            break;
        default:
            snowboard->soundCommand->command = 40;
            snowboard->soundCommand->firstValue = 64;
            snowboard->soundCommand->secondValue = thisSound;
        }
        RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, snowboard->soundCommand->secondValue, 0, 0, 0, 0, 0, 0);
    }
    if (thisSound) {
        volume = rider->speed >> 3;
        if (volume >= 128) {
            volume = 127;
        }
        if (volume != riderSoundVolume) {
            snowboard->soundCommand->command = 160;
            riderSoundVolume = volume;
            snowboard->soundCommand->firstValue = riderSoundVolume;
            RunSoundCommand(snowboard->soundCommand->command, snowboard->soundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}
