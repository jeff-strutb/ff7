#include "game.h"

/* WHAT IT DOES: Frees the limit animations of a battle model.
 * HOW: Frees each animation and the table and sets number and table to 0.
 * Entry: the model, or 0.
 * Exit: nothing. */
/* @implements 0x005E2980 ff7 FreeLimitAnimations */
void FreeLimitAnimations(LimitAnimatedModel *model)
{
    int index;

    if (model && *(int *)((char *)model + 20)) {
        for (index = 0; index < *(int *)((char *)model + 16); index++) {
            FreeAnimation(*(int *)((char *)*(int *)((char *)model + 20) + index * 4));
        }
        model->limitAnimationCount = 0.0f;
        FreeMemory(*(int *)((char *)model + 20), "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 45);
        model->limitAnimations = 0.0f;
    }
}

/* WHAT IT DOES: Reads the animations of one limit break into a battle model.
 * HOW: The file lies in the folder LIMIT of the battle folder and starts with the number of its
 *      sections and their offsets. Fewer than 16 sections are reported in the log and nothing
 *      is loaded. The first eight animations are for the body with all its bones, the next
 *      eight for the weapon with the root alone. Limit animations that were there before are
 *      freed. The packed animations go to a converted file as well when the options say so.
 * Entry: a value that is not read, the options for the model, the model, the name of the limit
 *        file.
 * Exit: the model holds the 16 limit animations. */
/* @implements 0x005E29F5 ff7 LoadLimitAnimationFile */
void LoadLimitAnimationFile(int unusedValue, ModelLoadOptions *options, LimitAnimatedModel *model, int limitFile)
{
    int myWeaponEntries;
    u16 *theWeaponPacked;
    int ownWeaponAnimation;
    int bodyEntries;
    u16 *packed;
    int bodyAnimation;
    int animationFile;
    int oneWeaponAnimationCount;
    int firstWeaponSection;
    int bodyAnimationCount;
    int theSection;
    int skeleton;
    int begin;
    int sectionCount;
    int *table;
    int number;
    int oneViaFile;
    int *reader;
    int sectionEnd;
    int path[50];
    int fileSizeUsed;
    int frames;
    MemoryBlock *fileData;
    int curLogText[50];
    int theBytes;
    MemoryBlock *theFileStart;
    int ownSavedFolder[51];

    oneViaFile = 0;
    EnterBattleDataDir(ownSavedFolder);
    sprintf((int)path, (int)"LIMIT/%s", limitFile);
    fileData = LoadWholeFile(&fileSizeUsed, (char *)path);
    if (fileData) {
        skeleton = *(int *)((char *)model + 4);
        theFileStart = fileData;
        reader = (int *)theFileStart;
        sectionCount = *reader;
        reader++;
        table = reader;
        if (sectionCount < 16) {
            sprintf((int)curLogText, (int)"ERROR: %s TOTAL LIMIT DATA %d < 16 \n", (int)path, sectionCount);
            LogText((char *)curLogText);
        } else {
            bodyAnimationCount = 8;
            oneWeaponAnimationCount = 8;
            firstWeaponSection = 8;
            if (*(int *)((char *)model + 20)) {
                FreeLimitAnimations(model);
            }
            *(int *)((char *)model + 16) = bodyAnimationCount + oneWeaponAnimationCount;
            *(int *)((char *)model + 20) = (int)AllocateClearedMemory(*(int *)((char *)model + 16), 4, "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 118);
            if (*(int *)((char *)model + 20)) {
                if (options->writeConverted) {
                    animationFile = CreateAnimationFile(0, *(int *)((char *)model + 16), (MemoryBlock *)path);
                }
                for (theSection = 0; theSection < bodyAnimationCount; theSection++) {
                    begin = table[theSection];
                    if (theSection + 1 < sectionCount) {
                        sectionEnd = table[theSection + 1];
                    } else {
                        sectionEnd = fileSizeUsed;
                    }
                    theBytes = sectionEnd - begin;
                    packed = (u16 *)((int)theFileStart + begin);
                    bodyEntries = *(int *)((char *)skeleton + 16) + 1;
                    number = theSection;
                    bodyAnimation = ConvertPackedAnimation(&frames, options->flipHeight, bodyEntries, theBytes, packed, oneViaFile, number, (MemoryBlock *)path);
                    if (bodyAnimation) {
                        *(int *)((char *)*(int *)((char *)model + 20) + number * 4) = bodyAnimation;
                        if (options->writeConverted) {
                            WritePackedAnimation(frames, bodyEntries, theBytes, packed, (WrittenGameFile *)animationFile);
                        }
                    }
                }
                for (theSection = firstWeaponSection; theSection < oneWeaponAnimationCount + firstWeaponSection; theSection++) {
                    begin = table[theSection];
                    if (theSection + 1 < sectionCount) {
                        sectionEnd = table[theSection + 1];
                    } else {
                        sectionEnd = fileSizeUsed;
                    }
                    theBytes = sectionEnd - begin;
                    theWeaponPacked = (u16 *)((int)theFileStart + begin);
                    myWeaponEntries = 1;
                    number = theSection;
                    ownWeaponAnimation = ConvertPackedAnimation(&frames, options->flipHeight, myWeaponEntries, theBytes, theWeaponPacked, oneViaFile, number, (MemoryBlock *)path);
                    if (ownWeaponAnimation) {
                        *(int *)((char *)*(int *)((char *)model + 20) + theSection * 4) = ownWeaponAnimation;
                        if (options->writeConverted) {
                            WritePackedAnimation(frames, myWeaponEntries, theBytes, theWeaponPacked, (WrittenGameFile *)animationFile);
                        }
                    }
                }
                if (options->writeConverted) {
                    CloseAnimationFile(animationFile);
                }
            }
        }
        FreeMemory((int)fileData, "C:\\FF7\\src\\battle\\battle3d\\limitbrk.cpp", 215);
    }
    LeaveBattleDataDir(ownSavedFolder);
}
