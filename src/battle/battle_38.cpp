#include "game.h"

/* WHAT IT DOES: Loads the model of a creature that appears in an effect.
 * HOW: Reads the data file of the creature and, when converted files are in use, reads the
 *      model from those in its place. The converted files can be written in the same go.
 * Entry: the kind of the loading, the blend mode, and the name of the file.
 * Exit: the model, or 0. */
/* @implements 0x005D35C0 ff7 LoadEffectCreature */
int LoadEffectCreature(int loadKind, int blendMode, MemoryBlock *fileName)
{
    RenderState *summary;
    GraphicsLoadOptions *loadOptions;
    int modelWork[17];
    int model;
    ModelLoadOptions *options;
    int loadWork[29];

    model = 0;
    if (fileName) {
        options = (ModelLoadOptions *)modelWork;
        loadOptions = (GraphicsLoadOptions *)loadWork;
        InitModelOptions(options);
        InitLoadOptions(loadOptions);
        SetModelLoadKind(loadKind, 4, options, loadOptions);
        options->effectCreature = 1;
        SetLoadBlendMode(blendMode, loadOptions);
        loadOptions->flags |= 0x100000;
        loadOptions->flags |= 0x2000;
        loadOptions->flags |= 0x4000;
        loadOptions->flags |= 0x800;
        loadOptions->flags |= 0x2000000;
        if (options->writeConverted || !options->useConverted) {
            model = LoadEnemyDatFile(options, loadOptions, fileName);
        }
        if (options->useConverted) {
            summary = LoadModelSummary(1, (GraphicsLoadOptions *)((int)loadOptions + 64), fileName);
            if (summary) {
                FreeBattleModel((int *)model);
                model = BuildModelFromSummary(1, 0, summary, options, loadOptions, fileName);
                FreeModelSummary(0, summary);
            }
        }
    }
    return model;
}

/* WHAT IT DOES: Draws an effect creature in one frame of its animation with a fade.
 * HOW: Colours all parts of its skeleton with the far colour and the fade. Its bones are kept
 *      in the place of the summon, actor 3. The matrix given is used as the camera.
 * Entry: the fade level, the matrix, the frame, and the model.
 * Exit: nothing; the creature is drawn. */
/* @implements 0x005D3747 ff7 DrawEffectCreature */
void DrawEffectCreature(int fade, int matrix, int frame, int model)
{
    int farColour;
    int stateWork[17];
    ModelDrawState *drawState;
    int opacity;
    int bones;
    CreatureBoneWork *workPointers;
    int summonHeld;
    int animation;
    int theAnimationNumber;

    summonHeld = 3;
    animation = 0;
    theAnimationNumber = 0;
    if (model) {
        bones = *(int *)((char *)model + 4);
        if (bones) {
            drawState = (ModelDrawState *)stateWork;
            InitVertexEffect(0, drawState);
            farColour = PsxGetFarColour();
            drawState->colour = farColour;
            opacity = FadeToAlpha(fade);
            *(u8 *)((char *)drawState + 11) = opacity;
            drawState->lightMode = 9;
            SetSkeletonColourEffect(drawState, (Skeleton *)bones);
            workPointers = (CreatureBoneWork *)(model + 32);
            workPointers->partPositions = summonHeld * 0x1aec + (int)&battleActorStates[0].partPositions;
            workPointers->boneMatrices = summonHeld * 0x1aec + (int)actorBoneMatrices;
            SetCameraMatrix(matrix, GetGraphicsState());
            if (IsPrimitiveDrawingOn()) {
                SetBattleModelPose(animation, theAnimationNumber, frame, model);
            }
        }
    }
}
