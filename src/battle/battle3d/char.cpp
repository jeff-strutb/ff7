#include "game.h"

/* WHAT IT DOES: Frees a battle model with its skeleton, weapons and animations.
 * HOW: Frees the limit animations first, then each weapon, each animation, the skeleton, the
 *      header data, the two tables and the model itself.
 * Entry: the model, or 0.
 * Exit: nothing. */
/* @implements 0x005E0170 ff7 FreeBattleModel */
void FreeBattleModel(int *model)
{
    int index;

    if (model) {
        FreeLimitAnimations((LimitAnimatedModel *)model);
        for (index = 0; index < model[6]; index++) {
            FreeSkeleton((Skeleton *)*(int *)((char *)model[7] + index * 4));
        }
        for (index = 0; index < model[2]; index++) {
            FreeAnimation(*(int *)((char *)model[3] + index * 4));
        }
        FreeSkeleton((Skeleton *)model[1]);
        FreeMemory(*model, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 71);
        FreeMemory(model[7], "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 73);
        FreeMemory(model[3], "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 75);
        FreeMemory((int)model, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 77);
    }
}

/* WHAT IT DOES: Makes an empty battle model with room for a number of animations and weapons.
 * HOW: Takes 148 bytes. The table of weapons is only made when there are weapons. The placement
 *      in the model is set to its start values.
 * Entry: the number of animations, the number of weapons.
 * Exit: the model, or 0 when there is no memory. */
/* @implements 0x005E0259 ff7 CreateBattleModel */
int CreateBattleModel(int animationCount, int weaponCount)
{
    int model;

    model = (int)AllocateClearedMemory(1, 148, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 86);
    if (model) {
        *(int *)((char *)model + 8) = animationCount;
        *(int *)((char *)model + 12) = (int)AllocateClearedMemory(animationCount, 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 90);
        *(int *)((char *)model + 24) = weaponCount;
        if (weaponCount > 0) {
            *(int *)((char *)model + 28) = (int)AllocateClearedMemory(weaponCount, 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 95);
        }
        InitModelPlacement((ModelPlacement *)(model + 32));
    }
    return model;
}

/* WHAT IT DOES: Reads the data file of a party character and makes a battle model of it, with
 *      its weapons and animations.
 * HOW: The file starts with the number of its sections and their offsets. The first section is
 *      the skeleton, the second the header data with the scripts, then come the animations: 52
 *      for the body and the rest for the weapon. The last 17 sections are the picture and
 *      sixteen weapons. The picture is written to a TIM file next to the data file and loaded
 *      from there. A model with few animations has no weapons and takes all animations for the
 *      body; the frog has neither weapons nor a picture. The matrices of the first animation
 *      are worked out ahead. When converted files are to be written, the header data, the
 *      animations, the polygons and a summary of kind 2 go to files as well. The texts for the
 *      log are never written.
 * Entry: the options for the model, the options for the driver, the name of the file.
 * Exit: the model, or 0. */
/* @implements 0x005E02E0 ff7 LoadPlayerDatFile */
int LoadPlayerDatFile(ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, int fileName)
{
    RenderState *summaryHeld;
    int *weaponSourceNow;
    int myWeaponEntries;
    u16 *theWeaponPacked;
    int ownWeaponAnimation;
    int bodyEntries;
    u16 *packed;
    SkeletonAnimation *bodyAnimation;
    int weaponAnimationCountKept;
    int ownFirstWeaponSection;
    int oneBodyAnimations;
    int headerData;
    int *theBones;
    int animationFile;
    int totalAnimations;
    int built;
    int thisWeaponsInFile;
    int pictureSection;
    int pictureSizeHere;
    int index;
    int baseNameNow[50];
    int animationCount;
    int sectionStart;
    int sectionCount;
    int *table;
    int thePictureName[50];
    int logText[50];
    int number;
    int oneViaFile;
    int *reader;
    int sectionEnd;
    int textures;
    int fileSizeUsed;
    int frames;
    MemoryBlock *fileData;
    int model;
    TimImage *timImage;
    int oneSectionSize;
    MemoryBlock *thisBase;
    int thisOldFolder[51];

    oneViaFile = 0;
    timImage = 0;
    model = 0;
    EnterBattleDataDir(thisOldFolder);
    fileData = LoadWholeFile(&fileSizeUsed, (char *)fileName);
    if (fileData) {
        thisBase = fileData;
        reader = (int *)thisBase;
        sectionCount = *reader;
        reader++;
        table = reader;
        if (0) {
            sprintf((int)logText, (int)"%s  TOTAL DATA %d \n", fileName, sectionCount);
            LogText((char *)logText);
        }
        if (0) {
            for (index = 0; index < sectionCount; index++) {
                sprintf((int)logText, (int)"OFFSET %d %d \n", index, table[index]);
                LogText((char *)logText);
            }
        }
        *(int *)&reader += sectionCount * 4;
        RemoveFileExtension((void *)fileName, (s8 *)baseNameNow);
        sprintf((int)thePictureName, (int)"%s.TIM", (int)baseNameNow);
        if (options->withoutWeapon) {
            timImage = 0;
        } else {
            pictureSection = sectionCount - 17;
            pictureSizeHere = table[pictureSection + 1] - table[pictureSection];
            SaveWholeFile(pictureSizeHere, thePictureName, (int)thisBase + table[pictureSection]);
            timImage = LoadTimImage((MemoryBlock *)thePictureName);
        }
        if (options->withoutWeapon || (!options->withoutWeapon && timImage)) {
            if (options->fewAnimations) {
                animationCount = sectionCount - 19;
                thisWeaponsInFile = 0;
                totalAnimations = animationCount;
            } else if (options->withoutWeapon) {
                animationCount = sectionCount - 2;
                thisWeaponsInFile = 0;
                totalAnimations = animationCount;
            } else {
                animationCount = sectionCount - 19;
                thisWeaponsInFile = 16;
                totalAnimations = animationCount;
            }
            model = CreateBattleModel(totalAnimations, thisWeaponsInFile);
            if (model) {
                if (options->writeConverted) {
                    animationFile = CreateAnimationFile(0, totalAnimations, (MemoryBlock *)fileName);
                }
                theBones = (int *)((int)thisBase + *table);
                options->readsWeapon = 0;
                built = BuildBattleSkeleton(options, options->pagePerPolygon, options->longTexturedForm, theBones, timImage, loadOptions, fileName);
                *(int *)((char *)model + 4) = built;
                textures = options->textureCount;
                headerData = (int)thisBase + table[1];
                oneSectionSize = table[2] - table[1];
                *(int *)model = (int)DuplicateMemory(oneSectionSize, headerData);
                if (options->writeConverted) {
                    SaveModelHeaderFile(oneSectionSize, *(int *)model, fileName);
                }
                if (built) {
                    if (options->fewAnimations) {
                        oneBodyAnimations = totalAnimations;
                        weaponAnimationCountKept = 0;
                        ownFirstWeaponSection = 0;
                    } else if (options->withoutWeapon) {
                        oneBodyAnimations = totalAnimations;
                        weaponAnimationCountKept = 0;
                        ownFirstWeaponSection = 0;
                    } else {
                        oneBodyAnimations = 52;
                        weaponAnimationCountKept = animationCount - oneBodyAnimations;
                        ownFirstWeaponSection = oneBodyAnimations + 2;
                    }
                    if (0) {
                        sprintf((int)logText, (int)"TOTAL WEAPON ANIMATIONS %d \n", weaponAnimationCountKept);
                        LogText((char *)logText);
                    }
                    for (index = 2; index < oneBodyAnimations + 2; index++) {
                        sectionStart = table[index];
                        if (index + 1 < sectionCount) {
                            sectionEnd = table[index + 1];
                        } else {
                            sectionEnd = fileSizeUsed;
                        }
                        oneSectionSize = sectionEnd - sectionStart;
                        packed = (u16 *)((int)thisBase + sectionStart);
                        bodyEntries = *(int *)((char *)built + 16) + 1;
                        number = index - 2;
                        bodyAnimation = (SkeletonAnimation *)ConvertPackedAnimation(&frames, options->flipHeight, bodyEntries, oneSectionSize, packed, oneViaFile, number, (MemoryBlock *)fileName);
                        if (bodyAnimation) {
                            *(int *)((char *)*(int *)((char *)model + 12) + number * 4) = (int)bodyAnimation;
                            if (index == 2) {
                                StoreAnimationMatrices(bodyAnimation, built);
                            }
                            if (options->writeConverted) {
                                WritePackedAnimation(frames, bodyEntries, oneSectionSize, packed, (WrittenGameFile *)animationFile);
                            }
                        }
                    }
                    for (index = ownFirstWeaponSection; index < weaponAnimationCountKept + ownFirstWeaponSection; index++) {
                        sectionStart = table[index];
                        if (index + 1 < sectionCount) {
                            sectionEnd = table[index + 1];
                        } else {
                            sectionEnd = fileSizeUsed;
                        }
                        oneSectionSize = sectionEnd - sectionStart;
                        theWeaponPacked = (u16 *)((int)thisBase + sectionStart);
                        myWeaponEntries = 1;
                        number = index - ownFirstWeaponSection + oneBodyAnimations;
                        ownWeaponAnimation = ConvertPackedAnimation(&frames, options->flipHeight, myWeaponEntries, oneSectionSize, theWeaponPacked, oneViaFile, number, (MemoryBlock *)fileName);
                        if (ownWeaponAnimation) {
                            *(int *)((char *)*(int *)((char *)model + 12) + number * 4) = ownWeaponAnimation;
                            if (options->writeConverted) {
                                WritePackedAnimation(frames, myWeaponEntries, oneSectionSize, theWeaponPacked, (WrittenGameFile *)animationFile);
                            }
                        }
                    }
                    if (weaponAnimationCountKept > 0) {
                        SetLoadBlendMode(6, loadOptions);
                        for (index = sectionCount - 16; index < sectionCount; index++) {
                            weaponSourceNow = (int *)((int)thisBase + table[index]);
                            options->readsWeapon = 1;
                            options->partNumber = index - (sectionCount - 16);
                            built = BuildBattleSkeleton(options, options->pagePerPolygon, options->longTexturedForm, weaponSourceNow, timImage, loadOptions, fileName);
                            if (built) {
                                *(int *)((char *)*(int *)((char *)model + 28) + (index - (sectionCount - 16)) * 4) = built;
                            }
                        }
                    }
                    if (options->writeConverted) {
                        summaryHeld = CreateModelSummary(2, *(int *)((char *)*(int *)((char *)model + 4) + 16));
                        if (summaryHeld) {
                            summaryHeld->hasHeaderFile = 1;
                            summaryHeld->stateBits = 1;
                            *(int *)((char *)summaryHeld + 12) = *(int *)((char *)*(int *)((char *)model + 4) + 16);
                            summaryHeld->summaryZero = 0.0f;
                            *(int *)((char *)summaryHeld + 24) = textures;
                            *(int *)((char *)summaryHeld + 28) = oneBodyAnimations;
                            summaryHeld->valueA = ownFirstWeaponSection;
                            *(int *)((char *)summaryHeld + 36) = thisWeaponsInFile;
                            *(int *)((char *)summaryHeld + 40) = weaponAnimationCountKept;
                            summaryHeld->valueB = 0.0f;
                            ListBonesInSummary((ModelSummaryBone *)summaryHeld->material, *(int *)((char *)model + 4));
                            SaveModelSummary(summaryHeld, fileName);
                            FreeModelSummary(1, summaryHeld);
                        }
                    }
                }
                if (options->writeConverted) {
                    CloseAnimationFile(animationFile);
                }
            }
            FreeTimImage(timImage);
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 463);
    }
    LeaveBattleDataDir(thisOldFolder);
    return model;
}

/* WHAT IT DOES: Puts a battle model in one frame of one of its animations or limit animations.
 * HOW: Works out the bones of the frame with the placement kept in the model. A number outside
 *      the table does nothing.
 * Entry: 1 for the limit animations, the number of the animation, the frame, the model.
 * Exit: the bones of the model have their matrices, or its parts are drawn. */
/* @implements 0x005E0CAC ff7 SetBattleModelPose */
void SetBattleModelPose(int useLimitSet, int animationNumber, int frame, int model)
{
    SkeletonAnimation *animation;

    if (model) {
        if (useLimitSet) {
            if (animationNumber >= 0 && animationNumber < *(int *)((char *)model + 16)) {
                animation = (SkeletonAnimation *)*(int *)((char *)*(int *)((char *)model + 20) + animationNumber * 4);
                DrawSkeletonFrame(frame, animation, (ModelStance *)(model + 32), (Skeleton *)*(int *)((char *)model + 4), GetGraphicsState());
            }
        } else if (animationNumber >= 0 && animationNumber < *(int *)((char *)model + 8)) {
            animation = (SkeletonAnimation *)*(int *)((char *)*(int *)((char *)model + 12) + animationNumber * 4);
            DrawSkeletonFrame(frame, animation, (ModelStance *)(model + 32), (Skeleton *)*(int *)((char *)model + 4), GetGraphicsState());
        }
    }
}

/* WHAT IT DOES: Puts the weapon of a battle model in one frame of an animation or limit
 *      animation.
 * HOW: Works like SetBattleModelPose with the skeleton of the weapon. Does nothing when the
 *      model does not have that weapon.
 * Entry: 1 for the limit animations, the number of the animation, the frame, the number of the
 *        weapon, the model.
 * Exit: the weapon has its matrix, or is drawn. */
/* @implements 0x005E0D4E ff7 SetBattleWeaponPose */
void SetBattleWeaponPose(int useLimitSet, int animationNumber, int frame, int weapon, int model)
{
    SkeletonAnimation *animation;

    if (model) {
        if (useLimitSet) {
            if (animationNumber >= 0 && animationNumber < *(int *)((char *)model + 16)) {
                animation = (SkeletonAnimation *)*(int *)((char *)*(int *)((char *)model + 20) + animationNumber * 4);
                if (weapon < *(int *)((char *)model + 24) && (*(int *)((char *)model + 28) && *(int *)((char *)*(int *)((char *)model + 28) + weapon * 4))) {
                    DrawSkeletonFrame(frame, animation, (ModelStance *)(model + 32), (Skeleton *)*(int *)((char *)*(int *)((char *)model + 28) + weapon * 4), GetGraphicsState());
                }
            }
        } else if (animationNumber >= 0 && animationNumber < *(int *)((char *)model + 8)) {
            animation = (SkeletonAnimation *)*(int *)((char *)*(int *)((char *)model + 12) + animationNumber * 4);
            if (weapon < *(int *)((char *)model + 24) && (*(int *)((char *)model + 28) && *(int *)((char *)*(int *)((char *)model + 28) + weapon * 4))) {
                DrawSkeletonFrame(frame, animation, (ModelStance *)(model + 32), (Skeleton *)*(int *)((char *)*(int *)((char *)model + 28) + weapon * 4), GetGraphicsState());
            }
        }
    }
}

/* WHAT IT DOES: Makes the name of the converted file of a weapon. Nothing calls it.
 * HOW: Gives the name of the model file an extension of the letter W and two digits.
 * Entry: the number of the weapon, the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E0E42 ff7 MakeWeaponDataFileName */
void MakeWeaponDataFileName(int weapon, void *modelName, int result)
{
    MakeNumberedFileName(87, weapon, modelName, result);
}

/* WHAT IT DOES: Frees the summary of a converted model.
 * HOW: The list of bones is freed only when it has its own memory; in a summary read from a
 *      file it lies behind the record.
 * Entry: 1 to free the list of bones too, the summary or 0.
 * Exit: nothing. */
/* @implements 0x005E0E5D ff7 FreeModelSummary */
void FreeModelSummary(int ownsBones, RenderState *summary)
{
    if (summary) {
        if (ownsBones) {
            FreeMemory(summary->material, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 547);
        }
        FreeMemory((int)summary, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 550);
    }
}

/* WHAT IT DOES: Frees a summary that was made here and not read from a file.
 * HOW: Frees the list of bones and the record.
 * Entry: the summary, or 0.
 * Exit: nothing. */
/* @implements 0x005E0E9D ff7 FreeCreatedModelSummary */
void FreeCreatedModelSummary(RenderState *summary)
{
    if (summary) {
        FreeMemory(summary->material, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 558);
        FreeMemory((int)summary, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 559);
    }
}

/* WHAT IT DOES: Makes an empty summary for a model that is to be written out as converted
 *      files.
 * HOW: Takes 52 bytes and a list with 12 bytes for each bone.
 * Entry: the kind (0 enemy, 1 stage, 2 party character), the number of bones.
 * Exit: the summary, or 0 when there is no memory. */
/* @implements 0x005E0ED7 ff7 CreateModelSummary */
RenderState *CreateModelSummary(int kind, int boneCount)
{
    RenderState *summary;

    summary = (RenderState *)AllocateClearedMemory(1, 52, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 568);
    if (summary) {
        *(int *)summary = kind;
        *(int *)((char *)summary + 12) = boneCount;
        summary->material = (int)AllocateClearedMemory(boneCount, 12, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 573);
    }
    return summary;
}

/* WHAT IT DOES: Reads the summary of a converted model: how many bones, textures, animations
 *      and weapons it has.
 * HOW: Reads the file with the extension D from the battle folder. The list of bones lies
 *      behind the 52 bytes of the record, so its address is set to there. A file that is too
 *      short is thrown away.
 * Entry: 0 for the folder on disk, 1 for the one in the archive; the file settings; the name of
 *        the model file.
 * Exit: the summary, or 0. */
/* @implements 0x005E0F30 ff7 LoadModelSummary */
RenderState *LoadModelSummary(int fromArchive, GraphicsLoadOptions *settings, MemoryBlock *modelName)
{
    RenderState *thisSummary;
    int summaryName[50];
    u32 fileSize;
    int savedFolder[51];

    if (!fromArchive) {
        EnterBattleDataDir(savedFolder);
    } else {
        EnterBattleArchiveDir(settings, savedFolder);
    }
    ReplaceFileExtension((int)modelSummaryExtension, modelName, (int)summaryName);
    thisSummary = (RenderState *)LoadWholeFileWithSettings(settings, (int *)&fileSize, summaryName);
    if (thisSummary) {
        if (fileSize >= 52) {
            thisSummary->material = 0;
            if (*(int *)((char *)thisSummary + 12) > 0) {
                thisSummary->material = (int)thisSummary + 52;
            }
        } else {
            FreeModelSummary(0, thisSummary);
            thisSummary = 0;
        }
    }
    if (!fromArchive) {
        LeaveBattleDataDir(savedFolder);
    } else {
        LeaveBattleArchiveDir(settings, savedFolder);
    }
    return thisSummary;
}

/* WHAT IT DOES: Writes the summary of a converted model to its file.
 * HOW: The file has the extension D and holds the 52 bytes of the record and 12 bytes for each
 *      bone.
 * Entry: the summary, the name of the model file.
 * Exit: the file is written. */
/* @implements 0x005E1029 ff7 SaveModelSummary */
void SaveModelSummary(RenderState *summary, int modelName)
{
    WrittenGameFile *file;
    int path[50];

    if (summary) {
        ReplaceFileExtension((int)modelSummaryExtension, (void *)modelName, (int)path);
        file = (WrittenGameFile *)OpenGameFile(3, path);
        if (file) {
            WriteGameFile(52, (int)summary, file);
            if (*(int *)((char *)summary + 12) > 0) {
                WriteGameFile(*(int *)((char *)summary + 12) * 12, summary->material, file);
            }
            CloseGameFile(file);
        }
    }
}

/* WHAT IT DOES: Copies the bones of a skeleton into the summary of a converted model.
 * HOW: Takes the parent, the length and the number of parts of each bone.
 * Entry: the list of bones in the summary, the skeleton or 0.
 * Exit: the list is filled in. */
/* @implements 0x005E10C5 ff7 ListBonesInSummary */
void ListBonesInSummary(ModelSummaryBone *summaryBones, int skeleton)
{
    int bone;

    if (skeleton) {
        for (bone = 0; bone < *(int *)((char *)skeleton + 16); bone++) {
            summaryBones->parent = *(int *)((char *)*(int *)((char *)skeleton + 20) + bone * 28 + 8);
            summaryBones->length = *(int *)((char *)*(int *)((char *)skeleton + 20) + bone * 28 + 12);
            summaryBones->partCount = *(int *)((char *)*(int *)((char *)skeleton + 20) + bone * 28 + 16);
            summaryBones++;
        }
    }
}

/* WHAT IT DOES: Builds the skeleton of a converted battle model, or one of its weapons, out of
 *      the polygon files.
 * HOW: With bones, each one takes its parent, length and number of parts from the summary; the
 *      polygons of a bone with a part come from the file with its number. Without bones the
 *      skeleton has one bone with one part and no parent; its polygons come from the weapon
 *      file or from file 0. The matrix commands are listed at the end.
 * Entry: 1 for a weapon, the number of the weapon, the number of bones, the bones of the
 *        summary, the summary, the options for the model, the options for the driver, the name
 *        of the model file.
 * Exit: the skeleton, or 0. */
/* @implements 0x005E113C ff7 BuildConvertedSkeleton */
int BuildConvertedSkeleton(int isWeapon, int weapon, int boneCount, ModelSummaryBone *summaryBone, RenderState *summary, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, int modelName)
{
    int singlePart;
    void *weaponPolygons;
    int part;
    void *polygons;
    int path[50];
    int bone;
    Skeleton *result;
    IndexedBatch *oneTarget;

    if (boneCount > 0) {
        result = CreateSkeleton(boneCount);
    } else {
        result = CreateSkeleton(boneCount + 1);
    }
    if (result) {
        oneTarget = (IndexedBatch *)*(int *)((char *)result + 20);
        if (boneCount > 0) {
            if (oneTarget) {
                for (bone = 0; bone < boneCount; bone++) {
                    oneTarget->clearedFirst = 0.0f;
                    oneTarget->clearedSecond = 0.0f;
                    *(int *)((char *)oneTarget + 8) = summaryBone->parent;
                    *(int *)((char *)oneTarget + 12) = summaryBone->length;
                    *(int *)((char *)oneTarget + 16) = summaryBone->partCount;
                    if (summaryBone->partCount > 0) {
                        *(int *)((char *)oneTarget + 24) = (int)AllocateClearedMemory(1, 8, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 706);
                        if (*(int *)((char *)oneTarget + 24)) {
                            part = *(int *)((char *)oneTarget + 24);
                            MakeModelPolygonFileName(bone, modelName, (int)path);
                            polygons = LoadPolygonFile((GraphicsLoadOptions *)((int)loadOptions + 64), 0, path);
                            *(int *)((char *)part + 4) = BuildModelFromPolygons(options, *(int *)((char *)summary + 24), modelName, polygons, 0, loadOptions, 0, GetGraphicsState());
                        }
                    }
                    summaryBone++;
                    *(int *)&oneTarget += 28;
                }
            }
        } else {
            oneTarget->clearedFirst = 0.0f;
            oneTarget->clearedSecond = 0.0f;
            *(int *)((char *)oneTarget + 8) = -1;
            oneTarget->boneLength = 0.0f;
            oneTarget->bonePartCount = 1;
            *(int *)((char *)oneTarget + 24) = (int)AllocateClearedMemory(1, 8, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 737);
            if (*(int *)((char *)oneTarget + 24)) {
                if (isWeapon) {
                    MakeWeaponPolygonFileName(weapon, modelName, (int)path);
                } else {
                    MakeModelPolygonFileName(0, modelName, (int)path);
                }
                weaponPolygons = LoadPolygonFile((GraphicsLoadOptions *)((int)loadOptions + 64), 0, path);
                singlePart = *(int *)((char *)oneTarget + 24);
                *(int *)((char *)singlePart + 4) = BuildModelFromPolygons(options, *(int *)((char *)summary + 24), modelName, weaponPolygons, 0, loadOptions, 0, GetGraphicsState());
            }
        }
        PrepareSkeleton(0, (int)result, (int)loadOptions, (int)GetGraphicsState());
    }
    return (int)result;
}

/* WHAT IT DOES: Makes the name of the converted file with the header data of a model or stage.
 * HOW: Gives the name of the model file the extension B.
 * Entry: the name of the model file, the place for the result.
 * Exit: the name is written. */
/* @implements 0x005E13B9 ff7 MakeModelHeaderFileName */
void MakeModelHeaderFileName(int modelName, int result)
{
    ReplaceFileExtension((int)modelHeaderExtension, (void *)modelName, result);
}

/* WHAT IT DOES: Writes the header data of a model or stage to its converted file.
 * HOW: Makes the name with the extension B and saves the block as it is.
 * Entry: the size of the data, the data, the name of the model file.
 * Exit: the file is written. */
/* @implements 0x005E13D3 ff7 SaveModelHeaderFile */
void SaveModelHeaderFile(int dataSize, int headerData, int modelName)
{
    int path[50];

    MakeModelHeaderFileName(modelName, (int)path);
    SaveWholeFile(dataSize, path, headerData);
}

/* WHAT IT DOES: Builds a battle model out of its converted files.
 * HOW: Makes a model for all animations and weapons of the summary. Loads the header data and
 *      the skeleton when the summary says that there are any, and of the weapons only the one
 *      that is asked for, with blend mode 6. The animations all come from one file; the way
 *      with a file for each animation is compiled out but still there.
 * Entry: 0 for the folder on disk, 1 for the one in the archive; the number of the weapon; the
 *        summary; the options for the model; the options for the driver; the name of the model
 *        file.
 * Exit: the model, or 0 without a summary or memory. */
/* @implements 0x005E140A ff7 BuildModelFromSummary */
int BuildModelFromSummary(int fromArchive, int weapon, RenderState *summary, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, MemoryBlock *modelName)
{
    int theRootEntries;
    int weaponNumber;
    int bodyPlace;
    int length;
    int headerName[50];
    int animation;
    int model;
    int thisOldFolder[51];

    if (!fromArchive) {
        EnterBattleDataDir(thisOldFolder);
    } else {
        EnterBattleArchiveDir((GraphicsLoadOptions *)((int)loadOptions + 64), thisOldFolder);
    }
    model = 0;
    if (summary) {
        model = CreateBattleModel(*(int *)((char *)summary + 28) + *(int *)((char *)summary + 40), *(int *)((char *)summary + 36));
        if (model) {
            if (*(int *)((char *)summary + 4)) {
                MakeModelHeaderFileName((int)modelName, (int)headerName);
                *(int *)model = (int)LoadWholeFileWithSettings((GraphicsLoadOptions *)((int)loadOptions + 64), &length, headerName);
            }
            if (*(int *)((char *)summary + 8)) {
                *(int *)((char *)model + 4) = BuildConvertedSkeleton(0, 0, *(int *)((char *)summary + 12), (ModelSummaryBone *)summary->material, summary, options, loadOptions, (int)modelName);
            }
            if (weapon < *(int *)((char *)summary + 36) && weapon < *(int *)((char *)summary + 36)) {
                SetLoadBlendMode(6, loadOptions);
                *(int *)((char *)*(int *)((char *)model + 28) + weapon * 4) = BuildConvertedSkeleton(1, weapon, 0, (ModelSummaryBone *)summary->material, summary, options, loadOptions, (int)modelName);
            }
            if (0) {
                if (*(int *)((char *)summary + 28) > 0) {
                    for (animation = 0; animation < *(int *)((char *)summary + 28); animation++) {
                        bodyPlace = animation;
                        *(int *)((char *)*(int *)((char *)model + 12) + bodyPlace * 4) = LoadSingleAnimationFile(options->flipHeight, bodyPlace, (GraphicsLoadOptions *)((int)loadOptions + 64), (int)modelName);
                    }
                }
                if (*(int *)((char *)summary + 40) > 0) {
                    for (animation = 0; animation < *(int *)((char *)summary + 40); animation++) {
                        weaponNumber = summary->valueA + animation;
                        theRootEntries = 1;
                        *(int *)((char *)*(int *)((char *)model + 12) + weaponNumber * 4) = LoadSingleAnimationFile(options->flipHeight, weaponNumber, (GraphicsLoadOptions *)((int)loadOptions + 64), (int)modelName);
                    }
                }
            } else {
                LoadAnimationFile(options->flipHeight, 0, (int *)*(int *)((char *)model + 12), (GraphicsLoadOptions *)((int)loadOptions + 64), modelName);
            }
        }
    }
    if (!fromArchive) {
        LeaveBattleDataDir(thisOldFolder);
    } else {
        LeaveBattleArchiveDir((GraphicsLoadOptions *)((int)loadOptions + 64), thisOldFolder);
    }
    return model;
}

/* WHAT IT DOES: Loads the animations of a limit break from a converted file into a battle
 *      model.
 * HOW: The file lies in the folder LIMIT of the battle folder. The number of animations is
 *      always 16, eight for the body and eight for the weapon.
 * Entry: the model or 0, the options for the model, the options for the driver, the name of the
 *        limit file.
 * Exit: the model holds the limit animations. */
/* @implements 0x005E16B9 ff7 LoadConvertedLimitAnims */
void LoadConvertedLimitAnims(LimitAnimatedModel *model, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, int limitFile)
{
    int limitName[50];
    int savedFolder[51];

    if (model) {
        EnterBattleArchiveDir((GraphicsLoadOptions *)((int)loadOptions + 64), savedFolder);
        sprintf((int)limitName, (int)"LIMIT/%s", limitFile);
        model->limitAnimationCount = 16;
        *(int *)((char *)model + 20) = (int)AllocateClearedMemory(*(int *)((char *)model + 16), 4, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 886);
        if (*(int *)((char *)model + 20)) {
            LoadAnimationFile(options->flipHeight, 0, (int *)*(int *)((char *)model + 20), (GraphicsLoadOptions *)((int)loadOptions + 64), (MemoryBlock *)limitName);
        }
        LeaveBattleArchiveDir((GraphicsLoadOptions *)((int)loadOptions + 64), savedFolder);
    }
}

/* WHAT IT DOES: Switches on the flags that all models of characters and enemies are loaded
 *      with.
 * HOW: Sets five bits in the flags of the options and two in a second word of flags.
 * Entry: the options for the driver.
 * Exit: the flags are set. */
/* @implements 0x005E176E ff7 SetActorLoadFlags */
void SetActorLoadFlags(GraphicsLoadOptions *loadOptions)
{
    loadOptions->flags |= 0x100000;
    loadOptions->flags |= 0x2000;
    loadOptions->flags |= 0x4000;
    loadOptions->flags |= 0x800;
    loadOptions->flags |= 0x2000000;
    *(int *)((char *)loadOptions + 88) |= 1;
    *(int *)((char *)loadOptions + 88) |= 2;
}

/* WHAT IT DOES: Loads the model of an enemy by its number.
 * HOW: The file is ENEMY and three digits. A table gives the blend mode of an enemy, 6 when it
 *      has none; a second table says which enemies have animations of the root only. Enemy 319
 *      is marked as one without a weapon. The model comes from the data file, from the
 *      converted files, or from both in turn when the converted files are written first.
 * Entry: 1 to write converted files, the number of the enemy, the options for the model, the
 *        options for the driver.
 * Exit: the model, or 0. */
/* @implements 0x005E17D8 ff7 LoadEnemyModel */
int LoadEnemyModel(int writesFiles, int enemy, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions)
{
    RenderState *summary;
    int weapon;
    int fileName[50];
    int result;

    result = 0;
    FillEnemyModelTables();
    SetModelLoadKind(writesFiles, 0, options, loadOptions);
    SetActorLoadFlags(loadOptions);
    sprintf((int)fileName, (int)"ENEMY%03d.DAT", enemy);
    if (enemyBlendModes[enemy]) {
        SetLoadBlendMode(enemyBlendModes[enemy], loadOptions);
    } else {
        SetLoadBlendMode(6, loadOptions);
    }
    if (enemyAnimatesRootOnly[enemy]) {
        options->animatesRootOnly = 1;
    } else {
        options->animatesRootOnly = 0;
    }
    if (enemy == 319) {
        options->allAnimationsOfBody = 1;
    } else {
        options->allAnimationsOfBody = 0;
    }
    if (options->writeConverted || !options->useConverted) {
        result = LoadEnemyDatFile(options, loadOptions, (MemoryBlock *)fileName);
    }
    if (options->useConverted) {
        weapon = 0;
        summary = LoadModelSummary(0, (GraphicsLoadOptions *)((int)loadOptions + 64), (MemoryBlock *)fileName);
        if (summary) {
            FreeBattleModel((int *)result);
            result = BuildModelFromSummary(0, weapon, summary, options, loadOptions, (MemoryBlock *)fileName);
            FreeModelSummary(0, summary);
        }
    }
    return result;
}

/* WHAT IT DOES: Marks the enemies whose models are loaded in a special way.
 * HOW: Gives 24 enemies blend mode 4, which is none, and enemy 138 blend mode 1. Marks 8
 *      enemies whose animations hold only the root. It is done again before every enemy.
 * Entry: nothing.
 * Exit: both tables are filled in. */
/* @implements 0x005E1956 ff7 FillEnemyModelTables */
void FillEnemyModelTables(void)
{
    enemy77BlendMode = 4;
    enemy78BlendMode = 4;
    enemy198BlendMode = 4;
    enemy199BlendMode = 4;
    enemy19BlendMode = 4;
    enemy30BlendMode = 4;
    enemy96BlendMode = 4;
    enemy97BlendMode = 4;
    enemy98BlendMode = 4;
    enemy133BlendMode = 4;
    enemy38BlendMode = 4;
    enemy48BlendMode = 4;
    enemy127BlendMode = 4;
    enemy128BlendMode = 4;
    enemy138BlendMode = 1;
    enemy164BlendMode = 4;
    enemy210BlendMode = 4;
    enemy218BlendMode = 4;
    enemy252BlendMode = 4;
    enemy296BlendMode = 4;
    enemy297BlendMode = 4;
    enemy298BlendMode = 4;
    enemy318BlendMode = 4;
    enemy331BlendMode = 4;
    enemy332BlendMode = 4;
    enemy107AnimatesRoot = 1;
    enemy138AnimatesRoot = 1;
    enemy213AnimatesRoot = 1;
    enemy214AnimatesRoot = 1;
    enemy232AnimatesRoot = 1;
    enemy255AnimatesRoot = 1;
    enemy256AnimatesRoot = 1;
    enemy300AnimatesRoot = 1;
}

/* WHAT IT DOES: Loads the model of a party character.
 * HOW: Reads the data file with all weapons, or the converted files with only the weapon the
 *      member carries. When the converted files are written first, the model from the data file
 *      is freed and built again from them.
 * Entry: 1 to write converted files, the member of the party, the options for the model, the
 *        options for the driver, the name of the file.
 * Exit: the model, or 0. */
/* @implements 0x005E1A42 ff7 LoadPlayerModel */
int LoadPlayerModel(int writesFiles, int memberNumber, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, int fileName)
{
    RenderState *summary;
    int weapon;
    PartyMemberStats *stats;
    int model;

    model = 0;
    SetModelLoadKind(writesFiles, 2, options, loadOptions);
    SetActorLoadFlags(loadOptions);
    if (options->writeConverted || !options->useConverted) {
        model = LoadPlayerDatFile(options, loadOptions, fileName);
    }
    if (options->useConverted) {
        stats = GetMemberBattleRecord(memberNumber);
        if (stats) {
            weapon = stats->weaponModel & 0xf;
        } else {
            weapon = 0;
        }
        summary = LoadModelSummary(0, (GraphicsLoadOptions *)((int)loadOptions + 64), (MemoryBlock *)fileName);
        if (summary) {
            FreeBattleModel((int *)model);
            model = BuildModelFromSummary(0, weapon, summary, options, loadOptions, (MemoryBlock *)fileName);
            FreeModelSummary(0, summary);
        }
    }
    return model;
}

/* WHAT IT DOES: Builds a battle stage out of its converted files.
 * HOW: Loads the header data and one polygon file for each part, with the number of parts and
 *      textures from the summary.
 * Entry: a value that is not read, the number of the stage, the options for the model, the
 *        options for the driver, the name of the stage file.
 * Exit: the stage, or 0. Without a summary the result is not set. */
/* @implements 0x005E1B36 ff7 BuildStageFromSummary */
void *BuildStageFromSummary(int unusedValue, int stageNumber, ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, MemoryBlock *fileName)
{
    void *partPolygons;
    RenderState *summary;
    int path[50];
    int thePart;
    void *stage;
    int size;
    int thisOldFolder[51];

    EnterBattleDataDir(thisOldFolder);
    summary = LoadModelSummary(0, (GraphicsLoadOptions *)((int)loadOptions + 64), fileName);
    if (summary) {
        stage = AllocateClearedMemory(1, 12, "C:\\FF7\\src\\battle\\battle3d\\char.cpp", 0x478);
        if (stage && (*(int *)stage = stageNumber, MakeModelHeaderFileName((int)fileName, (int)path), *(int *)((char *)stage + 4) = (int)LoadWholeFileWithSettings((GraphicsLoadOptions *)((int)loadOptions + 64), &size, path), (*(int *)((char *)stage + 8) = CreateModelList(*(int *)((char *)summary + 20), GetGraphicsState())) != 0)) {
            for (thePart = 0; thePart < *(int *)((char *)summary + 20); thePart++) {
                MakeModelPolygonFileName(thePart, (int)fileName, (int)path);
                partPolygons = LoadPolygonFile((GraphicsLoadOptions *)((int)loadOptions + 64), 0, path);
                if (partPolygons) {
                    *(int *)((char *)*(int *)((char *)*(int *)((char *)stage + 8) + 4) + thePart * 4) = BuildModelFromPolygons(options, *(int *)((char *)summary + 24), (int)fileName, partPolygons, 0, loadOptions, 0, GetGraphicsState());
                }
            }
        }
        FreeModelSummary(!options->useConverted, summary);
    }
    LeaveBattleDataDir(thisOldFolder);
    return stage;
}

/* WHAT IT DOES: Tool of the makers that writes the models of the enemies out as converted
 *      files.
 * HOW: Loads each enemy with writing switched on and frees it again. The loop would run over
 *      all 370 enemies, but is set to enemy 243 alone. For enemies 13, 15, 138, 217 and 243
 *      each texture takes the whole picture.
 * Entry: nothing.
 * Exit: the files are written; each number goes to the log. */
/* @implements 0x005E1D03 ff7 ConvertEnemyFiles */
void ConvertEnemyFiles(void)
{
    int oneModel;
    int oneLogText[50];
    int enemy;
    GraphicsLoadOptions *graphicsOptions;
    int endEnemy;
    int optionBlockKept[17];
    int firstEnemy;
    int folder[51];
    ModelLoadOptions *choice;
    int loadOptionRoom[29];

    EnterBattleDataDir(folder);
    choice = (ModelLoadOptions *)optionBlockKept;
    graphicsOptions = (GraphicsLoadOptions *)loadOptionRoom;
    InitModelOptions(choice);
    InitLoadOptions(graphicsOptions);
    firstEnemy = 0;
    endEnemy = 370;
    if (1) {
        firstEnemy = 243;
        endEnemy = 244;
    }
    for (enemy = firstEnemy; enemy < endEnemy; enemy++) {
        sprintf((int)oneLogText, (int)"CONVERTING ENEMY %d \n", enemy);
        LogText((char *)oneLogText);
        if (enemy == 13 || (enemy == 15 || (enemy == 138 || (enemy == 217 || enemy == 243)))) {
            choice->wholePicture = 1;
        }
        oneModel = LoadEnemyModel(1, enemy, choice, graphicsOptions);
        choice->wholePicture = 0;
        FreeBattleModel((int *)oneModel);
    }
    LeaveBattleDataDir(folder);
}

/* WHAT IT DOES: Tool of the makers that writes the models of the party out as converted files.
 *      Nothing calls it.
 * HOW: Loads and frees the frog without weapons, the seventeen models of the characters and the
 *      four forms of Vincent with few animations, all with writing switched on.
 * Entry: nothing.
 * Exit: the files are written; each name goes to the log. */
/* @implements 0x005E1E65 ff7 ConvertPlayerFiles */
void ConvertPlayerFiles(void)
{
    int index;
    GraphicsLoadOptions *loadOptions;
    int optionBlock[17];
    int model;
    int logTextBuffer[50];
    int thisOldFolder[51];
    ModelLoadOptions *options;
    int loadOptionBlockKept[29];
    int fileName;

    EnterBattleDataDir(thisOldFolder);
    options = (ModelLoadOptions *)optionBlock;
    loadOptions = (GraphicsLoadOptions *)loadOptionBlockKept;
    InitModelOptions(options);
    InitLoadOptions(loadOptions);
    options->withoutWeapon = 1;
    options->fewAnimations = 0;
    fileName = (int)"FROG.DAT";
    sprintf((int)logTextBuffer, (int)"CONVERTING PLAYER %s \n", fileName);
    LogText((char *)logTextBuffer);
    model = LoadPlayerModel(1, 0, options, loadOptions, fileName);
    FreeBattleModel((int *)model);
    options->withoutWeapon = 0;
    options->fewAnimations = 0;
    for (index = 0; index < 17; index++) {
        fileName = playerModelFiles[index];
        sprintf((int)logTextBuffer, (int)"CONVERTING PLAYER %s \n", fileName);
        LogText((char *)logTextBuffer);
        model = LoadPlayerModel(1, 0, options, loadOptions, fileName);
        FreeBattleModel((int *)model);
    }
    options->withoutWeapon = 0;
    options->fewAnimations = 1;
    for (index = 0; index < 4; index++) {
        fileName = vincentModelFiles[index];
        sprintf((int)logTextBuffer, (int)"CONVERTING PLAYER %s \n", fileName);
        LogText((char *)logTextBuffer);
        model = LoadPlayerModel(1, 0, options, loadOptions, fileName);
        FreeBattleModel((int *)model);
    }
    LeaveBattleDataDir(thisOldFolder);
}

/* WHAT IT DOES: Tool of the makers that writes all battle stages out as converted files.
 *      Nothing calls it.
 * HOW: Remembers the number of the present stage, loads and frees the 90 stages with writing
 *      switched on and loads the old stage again.
 * Entry: nothing.
 * Exit: the files are written; the present stage is back. */
/* @implements 0x005E2077 ff7 ConvertStageFiles */
void ConvertStageFiles(void)
{
    int message[50];
    BattleResources *battle;
    int number;
    int presentStage;

    battle = battleResources;
    if (battle) {
        presentStage = *(int *)*(int *)battle;
        FreeBattleStage(*(int *)battle);
        *(float *)&battle->stageOrState = 0.0f;
        for (number = 0; number < 90; (*(&number))++) {
            sprintf((int)message, (int)"CONVERTING STAGE %d \n", number);
            LogText((char *)message);
            LoadBattleStage(1, number, (int *)battle);
            FreeBattleStage(*(int *)battle);
            *(float *)&battle->stageOrState = 0.0f;
        }
        LoadBattleStage(0, presentStage, (int *)battle);
    }
}

/* WHAT IT DOES: Does nothing and is called by nobody.
 * HOW: The body is empty; it stands between the tools that convert the battle files.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E2133 ff7 SkipBattleConversion */
void SkipBattleConversion(void)
{
}

/* WHAT IT DOES: Tool of the makers that converts the enemies and gives all converted files
 *      their short names. Nothing calls it.
 * HOW: Runs the conversion of the enemies and then the renaming.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E2138 ff7 ConvertBattleFiles */
void ConvertBattleFiles(void)
{
    ConvertEnemyFiles();
    RenameBattleFiles();
}

/* WHAT IT DOES: Tool of the makers that gives all converted files of the battle folder their
 *      short names.
 * HOW: Takes the six kinds of files one after the other: summaries, header data, textures,
 *      polygons, weapons and animations.
 * Entry: nothing.
 * Exit: the files have new names. */
/* @implements 0x005E2147 ff7 RenameBattleFiles */
void RenameBattleFiles(void)
{
    int pattern;
    int message[50];
    int savedFolder[51];

    EnterBattleDataDir(savedFolder);
    sprintf((int)message, (int)"RENAMING BATTLE FILES \n");
    LogText((char *)message);
    pattern = (int)summaryFilePattern;
    RenameBattleFilesLike(pattern);
    pattern = (int)modelHeaderFilePattern;
    RenameBattleFilesLike(pattern);
    pattern = (int)modelTextureFilePattern;
    RenameBattleFilesLike(pattern);
    pattern = (int)modelPolygonFilePattern;
    RenameBattleFilesLike(pattern);
    pattern = (int)modelWeaponFilePattern;
    RenameBattleFilesLike(pattern);
    pattern = (int)modelAnimationFilePattern;
    RenameBattleFilesLike(pattern);
    LeaveBattleDataDir(savedFolder);
}

/* WHAT IT DOES: Gives all files that match a pattern their short names.
 * HOW: Lists the files, works out the short name of each and renames it. The log gets a line
 *      for every file and one more for an error.
 * Entry: the pattern.
 * Exit: the files have new names. */
/* @implements 0x005E222B ff7 RenameBattleFilesLike */
void RenameBattleFilesLike(int pattern)
{
    int index;
    void *directoryPointer;
    int shortName[50];
    int logText[50];

    directoryPointer = ListDirectory(0, (char *)pattern);
    if (directoryPointer) {
        for (index = 0; index < *(int *)directoryPointer; index++) {
            GetRenamedBattleFile(*(int *)((char *)directoryPointer + 4) + index * 32, (int)shortName);
            sprintf((int)logText, (int)"RENAMING %s TO %s \n", *(int *)((char *)directoryPointer + 4) + index * 32, (int)shortName);
            LogText((char *)logText);
            if (rename(*(int *)((char *)directoryPointer + 4) + index * 32, (int)shortName)) {
                sprintf((int)logText, (int)"ERROR: RENAMING %s TO %s \n", *(int *)((char *)directoryPointer + 4) + index * 32, (int)shortName);
                LogText((char *)logText);
            }
        }
        FreeDirectoryList(directoryPointer);
    }
}

/* WHAT IT DOES: Gives each entry of the table of file names its first running number.
 * HOW: The first entry gets 0, every other one the number behind the last file of the entry
 *      before it.
 * Entry: the number of entries, the table.
 * Exit: the first numbers are set. */
/* @implements 0x005E2366 ff7 NumberBattleFileNames */
void NumberBattleFileNames(int entryCount, BattleFileNameEntry *entries)
{
    int index;

    for (index = 0; index < entryCount; index++) {
        if (!index) {
            entries[index].firstNumber = 0;
        } else {
            entries[index].firstNumber = entries[index - 1].firstNumber + entries[index - 1].fileCount;
        }
    }
}

#pragma intrinsic(strcmp, strlen)

/* One entry of a table of file names. */
struct FileNameEntry {
    /* 0x00 */ char *prefix;
    /* 0x04 */ int first_index;
    /* 0x08 */ int digit_count;
    /* 0x0C */ int digit_pos;
    /* 0x10 */ int count;
    /* 0x14 */ int match_whole;
};

/* WHAT IT DOES: Turns the name of a battle file into the short name of four letters and a
 *      terminator.
 * HOW: Finds the entry of the table whose name starts with the same four bytes, comparing the
 *      whole name without its extension where the entry asks for it. The digits of the name are
 *      added to the first number of the entry. The letters behind the dot give a second number,
 *      for T, P and W together with two digits. Both numbers are written as two letters each,
 *      in base 26. An extension that is not known is reported. The running numbers of the table
 *      are filled in the first time.
 * Entry: the number of entries, the table, the name, the buffer for the result.
 * Exit: the buffer is written, or left alone when no entry fits. */
/* @implements 0x005E23D0 ff7 MakeShortBattleFileName */
void MakeShortBattleFileName(int entryCount, int entry, int fileName, int shortName)
{
    char path[200];
    int matched;
    int count;
    int number;
    int extension;
    int figure;
    int place;
    int entry_index;
    int len;
    int pos;

    if (!((FileNameEntry *)entry)[1].first_index) {
        NumberBattleFileNames(entryCount, (BattleFileNameEntry *)entry);
    }
    matched = 0;
    for (count = 0; count < entryCount; count++) {
        if (*(int *)((FileNameEntry *)entry)->prefix == *(int *)fileName) {
            if (((FileNameEntry *)entry)->match_whole) {
                RemoveFileExtension((void *)fileName, (s8 *)path);
                if (!strcmp(((FileNameEntry *)entry)->prefix, (const char *)path)) {
                    matched = 1;
                    break;
                }
            } else {
                matched = 1;
                break;
            }
        }
        entry += sizeof(FileNameEntry);
    }
    if (matched) {
        entry_index = ((FileNameEntry *)entry)->first_index;
        if (((FileNameEntry *)entry)->digit_count > 0) {
            number = 0;
            for (count = 0; count < ((FileNameEntry *)entry)->digit_count; count++) {
                figure = ((char *)fileName)[((FileNameEntry *)entry)->digit_pos + ((FileNameEntry *)entry)->digit_count - (count + 1)] - '0';
                if (!count) {
                    number = figure;
                    place = 10;
                } else {
                    number += figure * place;
                    place *= 10;
                }
            }
            entry_index += number;
        }
        extension = 0;
        pos = 0;
        len = strlen((const char *)fileName);
        if (len > 0) {
            for (pos = len - 1; pos >= 0; pos--) {
                if (((char *)fileName)[pos] == '.') {
                    break;
                }
            }
        }
        switch (((char *)fileName)[pos + 1]) {
        case 'D':
            extension = 0;
            break;
        case 'B':
            extension = 1;
            break;
        case 'T':
            extension = 2;
            extension += (((char *)fileName)[pos + 2] - '0') * 10;
            extension += ((char *)fileName)[pos + 3] - '0';
            break;
        case 'P':
            extension = 12;
            extension += (((char *)fileName)[pos + 2] - '0') * 10;
            extension += ((char *)fileName)[pos + 3] - '0';
            break;
        case 'W':
            extension = 62;
            extension += (((char *)fileName)[pos + 2] - '0') * 10;
            extension += ((char *)fileName)[pos + 3] - '0';
            break;
        case 'A':
            extension = 78;
            break;
        default:
            sprintf(path, (int)"ERROR: EXTENSION NOT SUPPORTED %s \n", fileName);
            LogText(path);
        }
        ((char *)shortName)[0] = entry_index / 26 + 'A';
        ((char *)shortName)[1] = entry_index % 26 + 'A';
        ((char *)shortName)[2] = extension / 26 + 'A';
        ((char *)shortName)[3] = extension % 26 + 'A';
        ((char *)shortName)[4] = 0;
    }
}

#pragma function(strcmp, strlen)

/* WHAT IT DOES: Gives the short name that a converted file is to get.
 * HOW: Hands both on to the routine that knows the table.
 * Entry: the long name, the place for the short name.
 * Exit: the short name is written. */
/* @implements 0x005E2878 ff7 GetRenamedBattleFile */
void GetRenamedBattleFile(int fileName, int shortName)
{
    ShortenBattleFileName(fileName, shortName);
}

/* WHAT IT DOES: Works out the short name of a battle file from the table of enemies, stages and
 *      characters.
 * HOW: Uses the table with its 23 entries.
 * Entry: the long name, the place for the short name.
 * Exit: the short name is written, or left alone when the name is not in the table. */
/* @implements 0x005E288D ff7 ShortenBattleFileName */
void ShortenBattleFileName(int fileName, int shortName)
{
    MakeShortBattleFileName(23, (int)battleFileNameTable, fileName, shortName);
}

/* WHAT IT DOES: Does nothing and is called by nobody.
 * HOW: The body is empty; it stands beside the test of the short names.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E28A9 ff7 SkipShortNameCheck */
void SkipShortNameCheck(void)
{
}

/* WHAT IT DOES: Test routine that works out the short names of seven files. Nothing calls it.
 * HOW: Takes stages, enemies, Tifa and two of Barret's models as examples and does nothing with
 *      the results.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005E28AE ff7 TestShortBattleFileNames */
void TestShortBattleFileNames(void)
{
    int shortName[50];
    int fileName;

    fileName = (int)"STAGE00.D";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"STAGE01.B";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"ENEMY000.D";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"ENEMY001.B";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"TIFA.B";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"BARRETT2.T00";
    ShortenBattleFileName(fileName, (int)shortName);
    fileName = (int)"BARRETT3.T01";
    ShortenBattleFileName(fileName, (int)shortName);
}
