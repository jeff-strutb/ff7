#include "game.h"

/* WHAT IT DOES: Reads the data file of an enemy or effect creature and makes a battle model of
 *      it.
 * HOW: The file starts with the number of its sections and their offsets. An enemy has the
 *      skeleton, the header data with the scripts, the animations and at the end the picture,
 *      which is written to a TIM file and loaded from there. When the count of sections less
 *      three is 33, the enemy carries a weapon: 16 animations for the body, 16 for the weapon
 *      and the weapon in the section before the picture; enemy 319 is left out of this rule. An
 *      effect creature has offsets counted in words of four bytes, no picture, no header data
 *      and one animation. When converted files are to be written, the parts and a summary of
 *      kind 0 go to files as well. The texts for the log are never written.
 * Entry: the options for the model, the options for the driver, the name of the file.
 * Exit: the model, or 0 without a file or picture. */
/* @implements 0x005E3870 ff7 LoadEnemyDatFile */
int LoadEnemyDatFile(ModelLoadOptions *options, GraphicsLoadOptions *loadOptions, MemoryBlock *fileName)
{
    RenderState *summaryHeld;
    int *weaponSourceNow;
    int weaponStart;
    int myWeaponEntries;
    u16 *theWeaponPacked;
    int ownWeaponAnimation;
    int sectionStartNow;
    int bodyEntries;
    u16 *packed;
    int bodyAnimation;
    int headerData;
    int *theBones;
    int animationFile;
    int lastSectionWord;
    int bodySection;
    int oneWeaponAnimationCount;
    int built;
    int bodyAnimationCount;
    int theHasWeapon;
    int weaponsInFile;
    int imageSection;
    int pictureSize;
    int thisSection;
    int baseNameHere[50];
    int myScale;
    int animationTotalUsed;
    int sectionCount;
    int *table;
    int thePictureName[50];
    int logText[50];
    int myNoPicture;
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
    myNoPicture = 1;
    fileData = LoadWholeFile(&fileSizeUsed, (char *)fileName);
    if (fileData) {
        thisBase = fileData;
        reader = (int *)thisBase;
        sectionCount = *reader;
        reader++;
        table = reader;
        if (0) {
            sprintf((int)logText, (int)"%s  TOTAL DATA %d \n", (int)fileName, sectionCount);
            LogText((char *)logText);
        }
        if (0) {
            for (thisSection = 0; thisSection < sectionCount; thisSection++) {
                sprintf((int)logText, (int)"OFFSET %d %d \n", thisSection, table[thisSection]);
                LogText((char *)logText);
            }
        }
        *(int *)&reader += sectionCount * 4;
        if (options->effectCreature) {
            myScale = 4;
            myNoPicture = 0;
        } else {
            myScale = 1;
            RemoveFileExtension(fileName, (s8 *)baseNameHere);
            sprintf((int)thePictureName, (int)"%s.TIM", (int)baseNameHere);
            imageSection = sectionCount - 1;
            pictureSize = fileSizeUsed - table[imageSection] * myScale;
            SaveWholeFile(pictureSize, thePictureName, (int)thisBase + table[imageSection]);
            timImage = LoadTimImage((MemoryBlock *)thePictureName);
            if (timImage) {
                myNoPicture = 0;
            }
        }
        if (!myNoPicture) {
            if (options->effectCreature) {
                theHasWeapon = 0;
                animationTotalUsed = 1;
                weaponsInFile = 0;
                bodyAnimationCount = animationTotalUsed;
                oneWeaponAnimationCount = 0;
            } else {
                animationTotalUsed = sectionCount - 3;
                theHasWeapon = 0;
                if (animationTotalUsed == 33) {
                    theHasWeapon = 1;
                    if (options->allAnimationsOfBody) {
                        theHasWeapon = 0;
                    }
                }
                if (theHasWeapon) {
                    weaponsInFile = 1;
                    bodyAnimationCount = 16;
                    oneWeaponAnimationCount = 16;
                } else {
                    weaponsInFile = 0;
                    bodyAnimationCount = animationTotalUsed;
                    oneWeaponAnimationCount = 0;
                }
                if (0) {
                    sprintf((int)logText, (int)"TOTAL ANIMATIONS %d WEAPONS %d \n", bodyAnimationCount, weaponsInFile);
                    LogText((char *)logText);
                }
            }
            model = CreateBattleModel(bodyAnimationCount + oneWeaponAnimationCount, weaponsInFile);
            if (model) {
                if (options->writeConverted) {
                    animationFile = CreateAnimationFile(0, bodyAnimationCount + oneWeaponAnimationCount, fileName);
                }
                theBones = (int *)((int)thisBase + *table * myScale);
                options->readsWeapon = 0;
                built = BuildBattleSkeleton(options, options->pagePerPolygon, options->longTexturedForm, theBones, timImage, loadOptions, (int)fileName);
                *(int *)((char *)model + 4) = built;
                textures = options->textureCount;
                if (options->effectCreature) {
                    bodySection = 1;
                    lastSectionWord = bodyAnimationCount + bodySection;
                } else {
                    headerData = (int)thisBase + table[1] * myScale;
                    oneSectionSize = table[2] * myScale - table[1] * myScale;
                    *(int *)model = (int)DuplicateMemory(oneSectionSize, headerData);
                    if (options->writeConverted) {
                        SaveModelHeaderFile(oneSectionSize, *(int *)model, (int)fileName);
                    }
                    bodySection = 2;
                    lastSectionWord = bodyAnimationCount + 2;
                }
                if (built) {
                    for (thisSection = bodySection; thisSection < lastSectionWord; thisSection++) {
                        sectionStartNow = table[thisSection] * myScale;
                        if (thisSection + 1 < sectionCount) {
                            sectionEnd = table[thisSection + 1] * myScale;
                        } else {
                            sectionEnd = fileSizeUsed;
                        }
                        oneSectionSize = sectionEnd - sectionStartNow;
                        packed = (u16 *)((int)thisBase + sectionStartNow);
                        if (options->animatesRootOnly) {
                            bodyEntries = 1;
                        } else {
                            bodyEntries = *(int *)((char *)built + 16) + 1;
                        }
                        number = thisSection - bodySection;
                        bodyAnimation = ConvertPackedAnimation(&frames, options->flipHeight, bodyEntries, oneSectionSize, packed, oneViaFile, number, fileName);
                        if (bodyAnimation) {
                            *(int *)((char *)*(int *)((char *)model + 12) + number * 4) = bodyAnimation;
                            if (options->writeConverted) {
                                WritePackedAnimation(frames, bodyEntries, oneSectionSize, packed, (WrittenGameFile *)animationFile);
                            }
                        }
                    }
                    for (thisSection = bodyAnimationCount + 2; thisSection < bodyAnimationCount + oneWeaponAnimationCount + 2; thisSection++) {
                        weaponStart = table[thisSection] * myScale;
                        if (thisSection + 1 < sectionCount) {
                            sectionEnd = table[thisSection + 1] * myScale;
                        } else {
                            sectionEnd = fileSizeUsed;
                        }
                        oneSectionSize = sectionEnd - weaponStart;
                        theWeaponPacked = (u16 *)((int)thisBase + weaponStart);
                        myWeaponEntries = 1;
                        number = thisSection - 2;
                        ownWeaponAnimation = ConvertPackedAnimation(&frames, options->flipHeight, myWeaponEntries, oneSectionSize, theWeaponPacked, oneViaFile, number, fileName);
                        if (ownWeaponAnimation) {
                            *(int *)((char *)*(int *)((char *)model + 12) + number * 4) = ownWeaponAnimation;
                            if (options->writeConverted) {
                                WritePackedAnimation(frames, myWeaponEntries, oneSectionSize, theWeaponPacked, (WrittenGameFile *)animationFile);
                            }
                        }
                    }
                    if (weaponsInFile > 0) {
                        thisSection = sectionCount - 2;
                        weaponSourceNow = (int *)((int)thisBase + table[thisSection] * myScale);
                        options->readsWeapon = 1;
                        options->partNumber = 0;
                        built = BuildBattleSkeleton(options, options->pagePerPolygon, options->longTexturedForm, weaponSourceNow, timImage, loadOptions, (int)fileName);
                        if (built) {
                            *(int *)*(int *)((char *)model + 28) = built;
                        }
                    }
                    if (options->writeConverted) {
                        summaryHeld = CreateModelSummary(0, *(int *)((char *)*(int *)((char *)model + 4) + 16));
                        if (summaryHeld) {
                            if (options->effectCreature) {
                                summaryHeld->hasHeaderFile = 0.0f;
                            } else {
                                summaryHeld->hasHeaderFile = 1;
                            }
                            summaryHeld->stateBits = 1;
                            *(int *)((char *)summaryHeld + 12) = *(int *)((char *)*(int *)((char *)model + 4) + 16);
                            summaryHeld->summaryZero = 0.0f;
                            *(int *)((char *)summaryHeld + 24) = textures;
                            *(int *)((char *)summaryHeld + 28) = bodyAnimationCount;
                            summaryHeld->valueA = bodyAnimationCount + 2;
                            *(int *)((char *)summaryHeld + 36) = weaponsInFile;
                            *(int *)((char *)summaryHeld + 40) = oneWeaponAnimationCount;
                            summaryHeld->valueB = 0.0f;
                            ListBonesInSummary((ModelSummaryBone *)summaryHeld->material, *(int *)((char *)model + 4));
                            SaveModelSummary(summaryHeld, (int)fileName);
                            FreeCreatedModelSummary(summaryHeld);
                        }
                    }
                }
                if (options->writeConverted) {
                    CloseAnimationFile(animationFile);
                }
            }
            FreeTimImage(timImage);
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\enemy.cpp", 418);
    }
    LeaveBattleDataDir(thisOldFolder);
    return model;
}
