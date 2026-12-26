/* The ways a unit leaves the picture of a battle: it fades, falls apart, is pressed flat or turns away. */
#include "battle_effects.h"

extern s16 vanishScatterSteps[];
extern s16 sound_command[];
extern s32 sound_first_value[];
extern s32 sound_second_value;

void StepVanishTurning(u8 task);
void StepVanishFade(u8 task);
void StepVanishScatter(u8 task);
void StepVanishFlatten(u8 task);
void ShakeVanishingBossTask(void);
void StepVanishBoss(u8 task);
void StepVanishThin(u8 task);
void StepVanishRise(u8 task);

/*
 * @routine battle 800C2FD4 PlayVanishSound
 * WHAT IT DOES: Plays the sound of a unit that vanishes, from the side where it stands.
 * HOW: The place on the screen, 0 to 320, becomes a side from 0 to 126.
 * Entry: the unit, the sound, 0 for no sound. Exit: nothing.
 */
void PlayVanishSound(u8 unit, s16 sound, u8 wanted)
{
    if (wanted != 0) {
        sound_command[0] = 42;
        sound_second_value = sound;
        sound_first_value[0] = actorScreenPlaces[unit].screenX / 5 * 2 & 0x7F;
        RunSoundCommand();
    }
}

/*
 * @routine battle 800C3068 StepVanishTurning
 * WHAT IT DOES: Fades a unit that turns to pieces on by one picture.
 * HOW: The red goes, the unit gets clearer and every part turns by a sixty-fourth of a turn. At the end the unit is free
 *      again and its speed is the usual one.
 * Entry: the task. Exit: nothing.
 */
void StepVanishTurning(u8 task)
{
    s32 unit;
    s32 i;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 0) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
        actorLooks[unit].speedState = SPEED_NORMAL;
        ResetActorPlace(unit);
    } else {
        battleModels[unit].transparency += 128;
        battleModels[unit].red -= 16;
        for (i = 0; i < battleModels[unit].partCount; i++) {
            battleModels[unit].parts[i].turn.vy += 0x40;
        }
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C328C VanishTurningTask
 * WHAT IT DOES: Task: a unit goes in red while its parts turn, over 14 pictures.
 * HOW: Its movement stops first. The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishTurningTask(void)
{
    s32 unit;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 14;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 22, effect_tasks[current_effect_task].y);
        actorLooks[unit].speedState = SPEED_STOPPED;
        battleModels[unit].red = 248;
        battleModels[unit].green = 0;
        battleModels[unit].blue = 0;
        battleModels[unit].transparency = 0x800;
        MakeActorTransparent(unit);
        StepVanishTurning(current_effect_task);
        break;
    case 1:
        StepVanishTurning(current_effect_task);
        break;
    }
}

/*
 * @routine battle 800C33F0 StepVanishFade
 * WHAT IT DOES: Fades a unit on by one picture.
 * HOW: The red goes and the unit gets clearer. At the end it is free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishFade(u8 task)
{
    s32 unit;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 0) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
        ResetActorPlace(unit);
    } else {
        battleModels[unit].transparency += 128;
        battleModels[unit].red -= 16;
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C3578 VanishFadeTask
 * WHAT IT DOES: Task: a unit fades away in red over 14 pictures.
 * HOW: The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishFadeTask(void)
{
    s32 unit;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 14;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 22, effect_tasks[current_effect_task].y);
        battleModels[unit].red = 248;
        battleModels[unit].green = 0;
        battleModels[unit].blue = 0;
        battleModels[unit].transparency = 0x800;
        MakeActorTransparent(unit);
        StepVanishFade(current_effect_task);
        break;
    case 1:
        StepVanishFade(current_effect_task);
        break;
    }
}

/*
 * @routine battle 800C36B4 StepVanishScatter
 * WHAT IT DOES: Lets a unit that falls apart go on by one picture.
 * HOW: The red goes until none is left, the unit gets clearer, every part turns on all axes by a sixteenth of a turn and
 *      falls off by the table of steps. At the end the unit is free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishScatter(u8 task)
{
    s32 unit;
    s32 i;

    unit = actorTasks[task].actor;
    if (actorTasks[task].framesLeft == 0) {
        actorTasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
        ResetActorPlace(unit);
    } else {
        battleModels[unit].transparency += 128;
        if (battleModels[unit].red != 0) {
            battleModels[unit].red -= 16;
        }
        for (i = 0; i < battleModels[unit].partCount; i++) {
            battleModels[unit].parts[i].place.vy += vanishScatterSteps[actorTasks[task].framesLeft];
            battleModels[unit].parts[i].turn.vx += 0x100;
            battleModels[unit].parts[i].turn.vy += 0x100;
            battleModels[unit].parts[i].turn.vz += 0x100;
        }
        actorTasks[task].framesLeft--;
    }
}

/*
 * @routine battle 800C3950 VanishScatterTask
 * WHAT IT DOES: Task: a unit falls apart over 14 pictures.
 * HOW: The task says how red it starts. The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishScatterTask(void)
{
    s32 unit;

    switch (actorTasks[currentActorTask].frame) {
    case 0:
        actorTasks[currentActorTask].framesLeft = 14;
        actorTasks[currentActorTask].frame++;
        unit = actorTasks[currentActorTask].actor;
        PlayVanishSound(unit, 22, actorTasks[currentActorTask].value0);
        battleModels[unit].transparency = 0x800;
        battleModels[unit].red = actorTasks[currentActorTask].from;
        battleModels[unit].green = 0;
        battleModels[unit].blue = 0;
        MakeActorTransparent(unit);
        StepVanishScatter(currentActorTask);
        break;
    case 1:
        StepVanishScatter(currentActorTask);
        break;
    }
}

/*
 * @routine battle 800C3AA0 StepVanishFlatten
 * WHAT IT DOES: Presses a unit flat on by one picture.
 * HOW: The red goes, the unit gets clearer, wider and lower by a sixteenth. At the end it is free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishFlatten(u8 task)
{
    s32 unit;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 0) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
        ResetActorPlace(unit);
    } else {
        battleModels[unit].transparency += 128;
        battleModels[unit].red -= 16;
        actorLooks[unit].scaleX += 0x100;
        actorLooks[unit].scaleY -= 0x100;
        actorLooks[unit].scaleZ += 0x100;
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C3CA8 VanishFlattenTask
 * WHAT IT DOES: Task: a unit is pressed flat on the ground over 14 pictures.
 * HOW: The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishFlattenTask(void)
{
    s32 unit;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 14;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 22, effect_tasks[current_effect_task].y);
        battleModels[unit].red = 248;
        battleModels[unit].green = 0;
        battleModels[unit].blue = 0;
        battleModels[unit].transparency = 0x800;
        MakeActorTransparent(unit);
        StepVanishFlatten(current_effect_task);
        break;
    case 1:
        StepVanishFlatten(current_effect_task);
        break;
    }
}

/*
 * @routine battle 800C3DE4 ShakeVanishingBossTask
 * WHAT IT DOES: Drawing task: shakes a unit of the great enemies while it vanishes.
 * HOW: It stands 64 before and behind its place in turn. The first picture and the one six later are lit up in white.
 * Entry: nothing. Exit: nothing.
 */
void ShakeVanishingBossTask(void)
{
    s32 unit;
    s32 task;

    unit = drawTasks[currentDrawTask].valueA;
    task = currentDrawTask;
    if (drawTasks[task].framesLeft == 0) {
        drawTasks[task].state = -1;
    } else {
        if (drawTasks[task].framesLeft == 58 || drawTasks[task].framesLeft == 64) {
            battle_packet_pointer = AddScreenColour(250, 250, 250);
        }
        if (drawTasks[task].framesLeft & 1) {
            battleModels[unit].root.place.vz = drawTasks[task].eventNumber + 64;
        } else {
            battleModels[unit].root.place.vz = drawTasks[task].eventNumber - 64;
        }
        drawTasks[task].framesLeft--;
    }
}

/*
 * @routine battle 800C3F44 StepVanishBoss
 * WHAT IT DOES: Fades a great enemy on by one picture.
 * HOW: The red goes and the unit gets clearer, both slowly. The last picture leaves it invisible and free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishBoss(u8 task)
{
    s32 unit;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 1) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
        battleModels[unit].red = 0;
        battleModels[unit].transparency = 0x1000;
        ResetActorPlace(unit);
    } else {
        battleModels[unit].transparency += 32;
        battleModels[unit].red -= 4;
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C40F4 VanishBossTask
 * WHAT IT DOES: Task: a great enemy shakes and fades away in red over 64 pictures.
 * HOW: A drawing task shakes it. The first picture prepares both and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishBossTask(void)
{
    s32 unit;
    s32 shake;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 64;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 448, effect_tasks[current_effect_task].y);
        shake = StartDrawTask(ShakeVanishingBossTask);
        drawTasks[shake].valueA = unit;
        drawTasks[shake].framesLeft = 64;
        drawTasks[shake].eventNumber = battleModels[unit].root.place.vz;
        battleModels[unit].red = 255;
        battleModels[unit].green = 0;
        battleModels[unit].blue = 0;
        battleModels[unit].transparency = 0x800;
        MakeActorTransparent(unit);
        StepVanishBoss(current_effect_task);
        break;
    case 1:
        StepVanishBoss(current_effect_task);
        break;
    }
}

/*
 * @routine battle 800C428C StepVanishThin
 * WHAT IT DOES: Fades a unit without width on by one picture.
 * HOW: White goes to nothing, the unit gets clearer and turns by a sixteenth of a turn. At the end it is free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishThin(u8 task)
{
    s32 unit;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 0) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
    } else {
        battleModels[unit].transparency += 128;
        battleModels[unit].red -= 8;
        battleModels[unit].green -= 8;
        battleModels[unit].blue -= 8;
        actorLooks[unit].scaleX = 0;
        actorLooks[unit].scaleY = 0x1000;
        actorLooks[unit].scaleZ = 0x1000;
        battleModels[unit].root.turn.vy += 0x100;
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C44B4 VanishThinTask
 * WHAT IT DOES: Task: a unit becomes a turning sheet of light and fades over 16 pictures.
 * HOW: The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishThinTask(void)
{
    s32 unit;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 16;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 22, effect_tasks[current_effect_task].y);
        battleModels[unit].red = 128;
        battleModels[unit].green = 128;
        battleModels[unit].blue = 128;
        battleModels[unit].transparency = 0;
        MakeActorTransparent(unit);
        StepVanishThin(current_effect_task);
        break;
    case 1:
        StepVanishThin(current_effect_task);
        break;
    }
}

/*
 * @routine battle 800C45EC StepVanishRise
 * WHAT IT DOES: Fades a unit without depth on by one picture.
 * HOW: White goes to nothing, the unit gets clearer and rises by 128. At the end it is free again.
 * Entry: the task. Exit: nothing.
 */
void StepVanishRise(u8 task)
{
    s32 unit;

    unit = effect_tasks[task].z;
    if (effect_tasks[task].x == 0) {
        effect_tasks[task].state = -1;
        battleModels[unit].displayFlags &= ~SHOW_IN_USE;
        actorLooks[unit].flags &= ~LOOK_OWN_SCALE;
        battleModels[unit].scriptIdle = 1;
    } else {
        battleModels[unit].transparency += 128;
        battleModels[unit].red -= 8;
        battleModels[unit].green -= 8;
        battleModels[unit].blue -= 8;
        actorLooks[unit].scaleX = 0x1000;
        actorLooks[unit].scaleY = 0x1000;
        actorLooks[unit].scaleZ = 0;
        battleModels[unit].root.place.vy -= 128;
        effect_tasks[task].x--;
    }
}

/*
 * @routine battle 800C4814 VanishRiseTask
 * WHAT IT DOES: Task: a unit becomes a sheet of light and rises while it fades over 16 pictures.
 * HOW: The first picture prepares it and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void VanishRiseTask(void)
{
    s32 unit;

    switch (effect_tasks[current_effect_task].frame) {
    case 0:
        effect_tasks[current_effect_task].x = 16;
        effect_tasks[current_effect_task].frame++;
        unit = effect_tasks[current_effect_task].z;
        PlayVanishSound(unit, 22, effect_tasks[current_effect_task].y);
        battleModels[unit].red = 128;
        battleModels[unit].green = 128;
        battleModels[unit].blue = 128;
        battleModels[unit].transparency = 0;
        MakeActorTransparent(unit);
        StepVanishRise(current_effect_task);
        break;
    case 1:
        StepVanishRise(current_effect_task);
        break;
    }
}
