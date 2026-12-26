#include "game.h"

/* WHAT IT DOES: Prepares the record of the coaster's data when the program starts.
 * HOW: Clears it and asks that it is taken down at the end of the program.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E90C0 ff7 StartCoasterData */
void StartCoasterData(void)
{
    ClearCoasterData();
    KeepCoasterDataForExit();
}

/* WHAT IT DOES: Clears the record of the coaster's data.
 * HOW: Notes that no data is there and nothing is loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E90CF ff7 ClearCoasterData */
void ClearCoasterData(void)
{
    coasterBlocks = 0;
    coasterDataLoaded = 0;
}

/* WHAT IT DOES: Asks that the coaster's data is freed at the end of the program.
 * HOW: Gives the routine that does it to the runtime library.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E90E8 ff7 KeepCoasterDataForExit */
void KeepCoasterDataForExit(void)
{
    atexit((void (*)())FreeCoasterDataAtExit);
}

/* WHAT IT DOES: Frees the coaster's data at the end of the program.
 * HOW: Hands the work on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E90FA ff7 FreeCoasterDataAtExit */
void FreeCoasterDataAtExit(void)
{
    ((Object *)&coasterBlocks)->DestroyCoasterData();
}

/* WHAT IT DOES: Sets the size of the sight when the program starts.
 * HOW: Hands the work on.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9109 ff7 StartCoasterSightSize */
void StartCoasterSightSize(void)
{
    SetCoasterSightSize();
}

/* WHAT IT DOES: Sets the size of the sight.
 * HOW: 32 points times the scale of the screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9113 ff7 SetCoasterSightSize */
void SetCoasterSightSize(void)
{
    sightSize = coasterScaleX * 32;
}

/* WHAT IT DOES: Loads the coaster game and sets all values of the ride to their start.
 * HOW: Loads the files, then prepares the scenery, the models in the scene, the models, the
 *      track, the targets and the sides of the view, and makes the 100 models. The ride starts
 *      at a speed of 10000; the darkness begins at a depth of 10410 and is full at 14300.
 * Entry: nothing.
 * Exit: nothing; the state of the ride is set. */
/* @implements 0x005E9125 ff7 SetUpCoasterGame */
void SetUpCoasterGame(void)
{
    int model;

    coasterLoadMark = 0;
    coasterIsPaused = 0;
    LoadCoasterFiles();
    coasterLoadMark = 153;
    SetUpCoasterScenery();
    SetUpCoasterInstances();
    SetUpCoasterModels();
    SetUpCoasterTrack();
    SetUpCoasterTargets();
    SetUpCoasterSidePlanes();
    for (model = 0; model < 100; model++) {
        coasterModels[model] = (int)CreateCoasterModel(model);
    }
    rideStep = 0;
    ridePosition = 0;
    rideSpeed = 0x2710;
    coasterPoints = 0;
    darknessStart = 0x28aa;
    darknessEnd = 0x37dc;
    coasterIsShown = 0;
    coasterIsOver = 0;
    shownHitModel = 0;
    hitIsVisible = 0;
    hitModelAngleX = 0;
    hitModelAngleY = 0;
    hitModelAngleZ = 0;
    coasterSoundTurn = 0;
    coasterSpareVolume = 127;
    coasterSpareVolumeB = 127;
    rideNoiseVolume = 0;
    beamNoiseVolume = 0;
    hitShowTime = 0;
}

/* WHAT IT DOES: Frees the sound effects and the data of the coaster.
 * HOW: Goes through the list of 23 effects from its end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9248 ff7 UnloadCoasterFiles */
void UnloadCoasterFiles(void)
{
    int effect;

    for (effect = 22; effect >= 0; effect--) {
        UnloadSoundEffect(coasterEffects[effect], 15);
    }
    ((Object *)&coasterBlocks)->FreeCoasterData();
}

/* WHAT IT DOES: Loads the archive, the data and the sound effects of the coaster.
 * HOW: Opens the archive under number 9, reads the data and goes through the list of 23 effects
 *      from its end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9289 ff7 LoadCoasterFiles */
void LoadCoasterFiles(void)
{
    GraphicsState *graphics;
    int effect;

    graphics = GetGraphicsState();
    ChangeDiskDirectory((s8 *)GetCoasterPath(), 0);
    OpenArchive("coaster.lgp", 9);
    ((Object *)&coasterBlocks)->LoadCoasterData("xbinadr.bin", "xbin.bin");
    for (effect = 22; effect >= 0; effect--) {
        LoadSoundEffect(coasterEffects[effect], 0);
    }
}

/* WHAT IT DOES: Starts the music of the coaster and the noise of the ride.
 * HOW: Plays song 55. The volume of the third sound channel is set to 0 first; the ride itself
 *      brings it up. Then effect 375 is started there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E92FD ff7 StartCoasterSounds */
void StartCoasterSounds(void)
{
    PlayMidiSong(55, 0, 127);
    coasterSoundCommand->command = 162;
    coasterSoundCommand->firstValue = 0;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    coasterSoundCommand->command = 42;
    coasterSoundCommand->firstValue = 64;
    coasterSoundCommand->secondValue = 375;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Fades music and sounds at the end of the ride.
 * HOW: Sends commands 193 and 185, both with the time 240 and the volume 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E93A6 ff7 FadeCoasterSounds */
void FadeCoasterSounds(void)
{
    coasterSoundCommand->command = 193;
    coasterSoundCommand->firstValue = 240;
    coasterSoundCommand->secondValue = 0;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
    coasterSoundCommand->command = 185;
    coasterSoundCommand->firstValue = 240;
    coasterSoundCommand->secondValue = 0;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Plays a sound effect of the coaster.
 * HOW: Takes the first and the second sound channel in turn. Sets the volume to 0, starts the
 *      effect in the middle between left and right, and sets the volume to 127.
 * Entry: the number of the effect.
 * Exit: nothing. */
/* @implements 0x005E9455 ff7 PlayCoasterSound */
void PlayCoasterSound(s16 effect)
{
    coasterSoundTurn++;
    coasterSoundTurn = coasterSoundTurn % 2;
    if (!coasterSoundTurn) {
        coasterSoundCommand->command = 176;
        coasterSoundCommand->firstValue = 0;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        coasterSoundCommand->command = 40;
        coasterSoundCommand->firstValue = 64;
        coasterSoundCommand->secondValue = effect;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
        coasterSoundCommand->command = 160;
        coasterSoundCommand->firstValue = 127;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    }
    if (coasterSoundTurn == 1) {
        coasterSoundCommand->command = 177;
        coasterSoundCommand->firstValue = 0;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        coasterSoundCommand->command = 41;
        coasterSoundCommand->firstValue = 64;
        coasterSoundCommand->secondValue = effect;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
        coasterSoundCommand->command = 161;
        coasterSoundCommand->firstValue = 127;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* WHAT IT DOES: Starts, keeps up or stops the noise of the beam.
 * HOW: Starts effect 555 on the fourth sound channel when the noise was off. Its volume follows
 *      the power of the beam. 0 stops it by starting effect 0.
 * Entry: the power of the beam, or 0.
 * Exit: nothing. */
/* @implements 0x005E964A ff7 SetBeamSound */
void SetBeamSound(s16 power)
{
    if (!beamSoundVolume && power > 0) {
        coasterSoundCommand->command = 43;
        coasterSoundCommand->firstValue = 64;
        coasterSoundCommand->secondValue = 555;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
    }
    if (power > 0) {
        beamNoiseVolume = power;
        coasterSoundCommand->command = 179;
        coasterSoundCommand->firstValue = power;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
        beamSoundVolume = power;
    } else {
        coasterSoundCommand->command = 43;
        coasterSoundCommand->firstValue = 64;
        coasterSoundCommand->secondValue = 0;
        RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, coasterSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
        beamSoundVolume = 0;
    }
}

/* WHAT IT DOES: Sets the volumes of the noise of the ride and of the beam.
 * HOW: Sends them to the third and the fourth sound channel at every step.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E9772 ff7 SetCoasterVolumes */
void SetCoasterVolumes(void)
{
    coasterSoundCommand->command = 162;
    coasterSoundCommand->firstValue = rideNoiseVolume;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
    coasterSoundCommand->command = 163;
    coasterSoundCommand->firstValue = beamNoiseVolume;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Stops the music and the sounds of the coaster.
 * HOW: Stops the MIDI music and sends sound command 184 with 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E97FB ff7 StopCoasterSounds */
void StopCoasterSounds(void)
{
    StopMidi();
    coasterSoundCommand->command = 184;
    coasterSoundCommand->firstValue = 0;
    RunSoundCommand(coasterSoundCommand->command, coasterSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}
