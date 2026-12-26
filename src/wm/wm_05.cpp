#include "game.h"

/* WHAT IT DOES: Clears which models are loaded.
 * HOW: No model has a place in memory. The airship has its propellers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EA90 ff7 ResetWorldModels */
void ResetWorldModels(void)
{
    int model;

    for (model = 0; model < 43; model++) {
        worldModelPlaces[model] = 255;
        extraModelsPrepared[model] = 0;
    }
    extraWorldModelFile = 0;
    clearedModelValue = 0;
    areExtraModelsLoaded = 0;
    areWorldModelsReady = areExtraModelsLoaded;
    isWorldFigureReady = areWorldModelsReady;
    clearedModelValueTwo = 0;
    extraModelDropFrames = 0;
    wantedWorldFigure = extraModelDropFrames;
    isWorldFigureLoading = wantedWorldFigure;
    worldModelSet = isWorldFigureLoading;
    hasHighwindJets = 0;
}

/* WHAT IT DOES: Gives up the extra models, 32 and above.
 * HOW: Their places are cleared, and after three frames blocks of the map may be read again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EB3A ff7 DropExtraWorldModels */
void DropExtraWorldModels(void)
{
    int model;

    if (areExtraModelsLoaded) {
        areExtraModelsLoaded = 0;
        extraModelDropFrames = 3;
        for (model = 0; model < 43; model++) {
            extraModelsPrepared[model] = 0;
        }
        for (model = 32; model < 43; model++) {
            worldModelPlaces[model] = 255;
        }
    }
}

/* WHAT IT DOES: Drops the extra models when no entity uses them any more.
 * HOW: Counts the three frames until blocks of the map may be read again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EBA7 ff7 UpdateWorldModelLoad */
void UpdateWorldModelLoad(void)
{
    if (areExtraModelsLoaded && !HasExtraModelEntity()) {
        DropExtraWorldModels();
    }
    if (extraModelDropFrames) {
        extraModelDropFrames--;
        if (!extraModelDropFrames) {
            AllowWorldBlockLoad();
        }
    }
}

/* WHAT IT DOES: Gives the record of a loaded model.
 * HOW: The figures 0 to 2 share one place; when another one is asked for it is loaded. The
 *      models up to 31 lie in the set of the map kind. The extra models from 32 on are only
 *      marked as prepared and never given, so they do not show.
 * Entry: the model number; a wrong one counts as 0.
 * Exit: the record or 0. */
/* @implements 0x0075EBE7 ff7 GetWorldModel */
WorldModelSlot *GetWorldModel(s16 model)
{
    int modelData;
    int dataIndex;

    if (model < 0 || model >= 43) {
        model = 0;
    }
    if (worldModelPlaces[model] < 0) {
        if (model < 3) {
            RequestWorldFigure(model);
        } else if (model < 32) {
            return 0;
        }
    }
    if (model < 3) {
        return isWorldFigureReady ? (WorldModelSlot *)playerFigureSlot : 0;
    }
    if (model < 32) {
        return areWorldModelsReady ? (WorldModelSlot *)((worldModelPlaces[model] - 1) * 184 + (int)worldModelSlots) : 0;
    }
    if (areExtraModelsLoaded) {
        dataIndex = worldModelPlaces[model] - 13;
        if (!extraModelsPrepared[model]) {
            modelData = extraWorldModelFile->firstModel + dataIndex * 36;
            extraModelsPrepared[model] = 1;
        }
        return 0;
    }
    return 0;
}

/* WHAT IT DOES: Loads the figure of the player.
 * HOW: Only starts when the file loader is free. Here the loading ends at once.
 * Entry: the model number, 0 to 2.
 * Exit: nothing. */
/* @implements 0x0075ECE6 ff7 RequestWorldFigure */
void RequestWorldFigure(s16 model)
{
    if (!isWorldFigureLoading && ClaimWorldLoader(2)) {
        isWorldFigureReady = 0;
        LoadWorldPlayerModel(model);
        isWorldFigureLoading = 1;
    }
    wantedWorldFigure = model;
    FinishWorldFigureLoad();
}

/* WHAT IT DOES: Ends the loading of the player's figure.
 * HOW: Gives the loader free and marks the figure as loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075ED32 ff7 FinishWorldFigureLoad */
void FinishWorldFigureLoad(void)
{
    if (isWorldFigureLoading) {
        isWorldFigureLoading = 0;
        ReleaseWorldLoader(2);
        MarkWorldFigureLoaded();
    }
}

/* WHAT IT DOES: Marks which of the three figures is loaded.
 * HOW: Clears the places of all three and gives the first place to the wanted one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075ED59 ff7 MarkWorldFigureLoaded */
void MarkWorldFigureLoaded(void)
{
    isWorldFigureReady = 1;
    worldModelPlaceCid = 255;
    worldModelPlaceTifa = worldModelPlaceCid;
    worldModelPlaces[0] = worldModelPlaceTifa;
    worldModelPlaces[wantedWorldFigure] = 0;
}

/* WHAT IT DOES: Chooses the set of models for the kind of map.
 * HOW: Reads the places of the models at once.
 * Entry: the set: 0 overworld, 1 under water, 2 snowfield.
 * Exit: nothing. */
/* @implements 0x0075ED92 ff7 SetWorldModelSet */
void SetWorldModelSet(s16 modelSet)
{
    worldModelSet = modelSet;
    ReadWorldModelPlaces();
}

/* WHAT IT DOES: Reads the place of each model in the set from the table.
 * HOW: Copies the models 3 to 31; the table has 32 bytes for each set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EDA5 ff7 ReadWorldModelPlaces */
void ReadWorldModelPlaces(void)
{
    int model;

    for (model = 3; model < 32; model++) {
        worldModelPlaces[model] = *(u8 *)((char *)worldModelPlaceTable + worldModelSet * 32 + model);
    }
    areWorldModelsReady = 1;
}

/* WHAT IT DOES: Stops loading models.
 * HOW: Clears the mark that the player's figure is being loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0075EDED ff7 CancelWorldModelLoad */
void CancelWorldModelLoad(void)
{
    isWorldFigureLoading = 0;
}

/* WHAT IT DOES: Notes that the airship has its jets instead of the propellers.
 * HOW: A script sets it.
 * Entry: 1 for jets.
 * Exit: nothing. */
/* @implements 0x0075EDFC ff7 SetHighwindUpgraded */
void SetHighwindUpgraded(int isUpgraded)
{
    hasHighwindJets = isUpgraded;
}

/* WHAT IT DOES: Tells whether the airship has its jets.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x0075EE09 ff7 IsHighwindUpgraded */
int IsHighwindUpgraded(void)
{
    return hasHighwindJets;
}
