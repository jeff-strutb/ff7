#include "game.h"

#pragma pack(push, 1)
/* one model of the field's list; only the names of its animations are used by name */
typedef struct FieldModelAnim {
    char name[148];
} FieldModelAnim;

typedef struct FieldModel {
    char _00[844];         /* 0x0000 */
    FieldModelAnim anims[64]; /* 0x034C */
    u8 _284C[64];           /* 0x284C */
} FieldModel;
#pragma pack(pop)

/* WHAT IT DOES: Takes memory for the list of the field's models and empties its entries.
 * HOW: An older list is freed first. An entry of 10380 bytes holds the names, the scale, the
 *      lights and up to 64 animations of a model; only the first byte or number of each part is
 *      set to 0.
 * Entry: the number of models.
 * Exit: 1, or 0 when there is no memory. */
/* @implements 0x0063CA40 ff7 AllocFieldModelList */
int AllocFieldModelList(u16 count)
{
    u16 model;

    if (fieldModelList) {
        FreeMemory((int)fieldModelList, "C:\\FF7\\field\\src\\ad_obj.cpp", 856);
        fieldModelList = 0;
    }
    fieldModelList = AllocateMemory(count * 0x288c, "C:\\FF7\\field\\src\\ad_obj.cpp", 860);
    if (!fieldModelList) {
        return 0;
    }
    for (model = 0; model < count; model++) {
        *(u8 *)((char *)fieldModelList + model * 10380) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 256) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 512) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 768) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 801) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 804) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 807) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 810) = 0;
        *(s16 *)((char *)fieldModelList + model * 10380 + 820) = 0;
        *(s16 *)((char *)fieldModelList + model * 10380 + 838) = 0;
        *(s16 *)((char *)fieldModelList + model * 10380 + 840) = 0;
        *(s16 *)((char *)fieldModelList + model * 10380 + 842) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 844) = 0;
        *(u8 *)((char *)fieldModelList + model * 10380 + 0x284c) = 0;
    }
    return 1;
}

/* WHAT IT DOES: Gives the list of the field's models back.
 * HOW: Frees the block when there is one and sets its address to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063CC72 ff7 FreeFieldModelList */
void FreeFieldModelList(void)
{
    if (fieldModelList) {
        FreeMemory((int)fieldModelList, "C:\\FF7\\field\\src\\ad_obj.cpp", 893);
        fieldModelList = 0;
    }
}

/* WHAT IT DOES: Stores the folder that the models are read from.
 * HOW: Copies the text to fieldModelPath; its length is not looked at.
 * Entry: the path.
 * Exit: nothing. */
/* @implements 0x0063CCA2 ff7 SetFieldModelPath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetFieldModelPath(int path)
{
    strcpy(fieldModelPath, (const char *)path);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes a batch file that gives a list of files their long names back. Nothing is
 *      known to call it.
 * HOW: Reads short.txt and long.txt line by line, 18763 times, and writes "ren SHORT NAME" to
 *      rename.txt, where NAME is what stands after the last backslash of the long line. The
 *      last character of a long line is always cut off, whatever it is.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063CCD0 ff7 WriteRenameBatch */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void WriteRenameBatch(void)
{
    int pos;
    char name[256];
    int len;
    char command_line[256];
    int i;
    void *batch;
    int count;
    void *long_names;
    void *short_names;
    char line[256];

    short_names = OpenFieldDataFile("short.txt", "r");
    long_names = OpenFieldDataFile("long.txt", "r");
    batch = OpenFieldDataFile("rename.txt", "w");
    for (count = 0; count < 18763; count++) {
        strcpy(command_line, (const char *)"ren ");
        line[0] = 0;
        fgets((int)line, 127, (int)short_names);
        if (strlen((const char *)line) && line[strlen((const char *)line) - 1] == '\n') {
            line[strlen((const char *)line) - 1] = 0;
        }
        strcat(command_line, (const char *)line);
        strcat(command_line, (const char *)" ");
        line[0] = 0;
        fgets((int)line, 127, (int)long_names);
        line[strlen((const char *)line) - 1] = 0;
        if (strlen((const char *)line) && line[strlen((const char *)line) - 1] == '\n') {
            line[strlen((const char *)line) - 1] = 0;
        }
        pos = strlen((const char *)line);
        len = pos;
        pos--;
        while (line[pos] != '\\') {
            pos--;
        }
        for (i = pos + 1; i < len; i++) {
            name[i - pos - 1] = line[i];
        }
        name[i - pos - 1] = 0;
        strcat(command_line, (const char *)name);
        strcat(command_line, (const char *)"\n");
        WriteFileBytes(batch, command_line, strlen((const char *)command_line));
    }
    CloseFieldDataFile(batch);
    CloseFieldDataFile(short_names);
    CloseFieldDataFile(long_names);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the list of the field's models from a file.
 * HOW: Reads the counts, makes room for at most 20 models and reads for each its two names, its
 *      numbers, its lights and the list of its animations. MakeModelFilePath changes the path
 *      in the second name and in the animations' names.
 * Entry: the file's name.
 * Exit: 1, or 0 when there is no name, no file or the file does not start with 0;
 *        fieldModelList, listedModelCount and modelListHeadWord are set. */
/* @implements 0x0063D022 ff7 ReadFieldModelListFile */
int ReadFieldModelListFile(int fileName)
{
    int notUsed;
    u16 length;
    u16 item;
    u16 model;
    void *fileAt;
    u16 oneFirstWord;

    if (!fileName) {
        return 0;
    }
    fileAt = OpenFieldDataFile((char *)fileName, "rb");
    if (!fileAt) {
        return 0;
    }
    ReadFileWord(fileAt, (int)&oneFirstWord);
    if (oneFirstWord) {
        return 0;
    }
    listedModelCount = 0;
    modelListHeadWord = 0;
    ReadFileWord(fileAt, (int)&listedModelCount);
    if (listedModelCount > 20) {
        listedModelCount = 20;
    }
    ReadFileWord(fileAt, (int)&modelListHeadWord);
    AllocFieldModelList(listedModelCount);
    for (model = 0; model < listedModelCount; model++) {
        ReadFileWord(fileAt, (int)&length);
        ReadFileBytes(fileAt, (int)fieldModelList + model * 0x288c, length);
        *(u8 *)((char *)fieldModelList + model * 10380 + length) = 0;
        ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + 838);
        ReadFileWord(fileAt, (int)&length);
        ReadFileBytes(fileAt, (int)fieldModelList + model * 0x288c + 512, length);
        *(u8 *)((char *)fieldModelList + model * 10380 + length + 512) = 0;
        MakeModelFilePath((ModelFilePath *)((int)fieldModelList + model * 0x288c + 512));
        ReadFileBytes(fileAt, (int)fieldModelList + model * 0x288c + 768, 4);
        ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + 842);
        for (item = 0; item < 3; item++) {
            ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + item * 3 + 810);
            ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + item * 3 + 811);
            ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + item * 3 + 812);
            ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + item * 6 + 820);
            ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + item * 6 + 822);
            ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + item * 6 + 824);
        }
        ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + 807);
        ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + 808);
        ReadFileByte(fileAt, (int)fieldModelList + model * 0x288c + 809);
        for (item = 0; item < *(s16 *)((char *)fieldModelList + model * 10380 + 842); item++) {
            ReadFileWord(fileAt, (int)&length);
            ReadFileBytes(fileAt, (int)fieldModelList + model * 0x288c + item * 148 + 844, length);
            ((FieldModel *)fieldModelList)[model].anims[item].name[length] = 0;
            MakeModelFilePath((ModelFilePath *)((int)fieldModelList + model * 0x288c + item * 148 + 844));
            ReadFileWord(fileAt, (int)fieldModelList + model * 0x288c + item + 0x284c);
        }
    }
    CloseFieldDataFile(fileAt);
    return 1;
}

/* WHAT IT DOES: Reads a 16-bit value from the list of models in memory, with the form of the
 *      function that reads one from a file.
 * HOW: Calls TakeModelListWord.
 * Entry: a file that is not used, the place for the value.
 * Exit: always 1. */
/* @implements 0x0063D5A6 ff7 ReadModelListWord */
int ReadModelListWord(int unusedFile, s16 *valueOut)
{
    TakeModelListWord(valueOut);
    return 1;
}

/* WHAT IT DOES: Takes the next 16-bit value of the list of models in memory.
 * HOW: Copies the value from modelListPlace and moves the place on.
 * Entry: the place for the value.
 * Exit: modelListPlace is moved on by 2. */
/* @implements 0x0063D5BC ff7 TakeModelListWord */
void TakeModelListWord(s16 *valueOut)
{
    *valueOut = *modelListPlace;
    *(int *)&modelListPlace += 2;
}

/* WHAT IT DOES: Reads a byte from the list of models in memory, with the form of the function
 *      that reads one from a file.
 * HOW: Calls TakeModelListByte.
 * Entry: a file that is not used, the place for the value.
 * Exit: always 1. */
/* @implements 0x0063D5DD ff7 ReadModelListByte */
int ReadModelListByte(int unusedFile, u8 *valueOut)
{
    TakeModelListByte(valueOut);
    return 1;
}

/* WHAT IT DOES: Takes the next byte of the list of models in memory.
 * HOW: Copies the byte from modelListPlace and moves the place on.
 * Entry: the place for the value.
 * Exit: modelListPlace is moved on by 1. */
/* @implements 0x0063D5F3 ff7 TakeModelListByte */
void TakeModelListByte(u8 *valueOut)
{
    *valueOut = *modelListPlace;
    (*(int *)&modelListPlace)++;
}

/* WHAT IT DOES: Reads a 32-bit value from the list of models in memory, with the form of the
 *      function that reads one from a file. Nothing is known to call it.
 * HOW: Calls TakeModelListLong.
 * Entry: a file that is not used, the place for the value.
 * Exit: always 1. */
/* @implements 0x0063D612 ff7 ReadModelListLong */
int ReadModelListLong(int unusedFile, int *valueOut)
{
    TakeModelListLong(valueOut);
    return 1;
}

/* WHAT IT DOES: Takes the next 32-bit value of the list of models in memory.
 * HOW: Copies the value from modelListPlace and moves the place on.
 * Entry: the place for the value.
 * Exit: modelListPlace is moved on by 4. */
/* @implements 0x0063D628 ff7 TakeModelListLong */
void TakeModelListLong(int *valueOut)
{
    *valueOut = *modelListPlace;
    modelListPlace++;
}

/* WHAT IT DOES: Reads a number of bytes from the list of models in memory, with the form of the
 *      function that reads them from a file.
 * HOW: Calls TakeModelListBytes.
 * Entry: a file that is not used, the place for the bytes, their number.
 * Exit: always 1. */
/* @implements 0x0063D647 ff7 ReadModelListBytes */
int ReadModelListBytes(int unusedFile, int target, int length)
{
    TakeModelListBytes(target, length);
    return 1;
}

/* WHAT IT DOES: Copies the next bytes of the list of models in memory.
 * HOW: Copies the bytes from modelListPlace and moves the place on.
 * Entry: the place for the bytes, their number.
 * Exit: modelListPlace is moved on by that number. */
/* @implements 0x0063D661 ff7 TakeModelListBytes */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void TakeModelListBytes(int target, int length)
{
    memcpy((void *)target, (const void *)modelListPlace, length);
    *(int *)&modelListPlace += length;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads the list of the field's models from part 2 of the loaded field.
 * HOW: The same as ReadFieldModelListFile, but the data are in memory, the model's second name
 *      has always 8 letters and the names are kept as they are. More than 20 models are not cut
 *      off here.
 * Entry: nonzero to do it.
 * Exit: 1, or 0; fieldModelList, listedModelCount, modelListHeadWord and modelListPlace are
 *        set. */
/* @implements 0x0063D693 ff7 ReadFieldModelList */
int ReadFieldModelList(int wanted)
{
    int notUsed;
    u16 length;
    u16 item;
    u16 model;
    int noFile;
    int oneFirstWord;

    if (!wanted) {
        return 0;
    }
    listedModelCount = 0;
    modelListHeadWord = 0;
    modelListPlace = (int *)GetFieldSection(2);
    ReadModelListWord(noFile, (s16 *)&oneFirstWord);
    ReadModelListWord(noFile, (s16 *)&listedModelCount);
    ReadModelListWord(noFile, &modelListHeadWord);
    AllocFieldModelList(listedModelCount);
    for (model = 0; model < listedModelCount; model++) {
        ReadModelListWord(noFile, (s16 *)&length);
        ReadModelListBytes(noFile, (int)fieldModelList + model * 0x288c, length);
        *(u8 *)((char *)fieldModelList + model * 10380 + length) = 0;
        ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + 838));
        ReadModelListBytes(noFile, (int)fieldModelList + model * 0x288c + 512, 8);
        *(u8 *)((char *)fieldModelList + model * 10380 + 520) = 0;
        ReadModelListBytes(noFile, (int)fieldModelList + model * 0x288c + 768, 4);
        ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + 842));
        for (item = 0; item < 3; item++) {
            ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + item * 3 + 810));
            ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + item * 3 + 811));
            ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + item * 3 + 812));
            ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + item * 6 + 820));
            ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + item * 6 + 822));
            ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + item * 6 + 824));
        }
        ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + 807));
        ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + 808));
        ReadModelListByte(noFile, (u8 *)((int)fieldModelList + model * 0x288c + 809));
        for (item = 0; item < *(s16 *)((char *)fieldModelList + model * 10380 + 842); item++) {
            ReadModelListWord(noFile, (s16 *)&length);
            ReadModelListBytes(noFile, (int)fieldModelList + model * 0x288c + item * 148 + 844, length);
            ((FieldModel *)fieldModelList)[model].anims[item].name[length] = 0;
            ReadModelListWord(noFile, (s16 *)((int)fieldModelList + model * 0x288c + item + 0x284c));
        }
    }
    return 1;
}

/* WHAT IT DOES: Replaces the start of a model's path by the folder that the models are read
 *      from.
 * HOW: Builds the folder from fieldModelPath and fieldCharFolder and adds the name without its
 *      old start: 11 characters, or 13 or 16 when the characters after the first are "1d".
 *      Among those, a path with "tor" at characters 17 to 19 and a doubled backslash at
 *      character 32 gets a single one there first.
 * Entry: the path, changed in place.
 * Exit: nothing. */
/* @implements 0x0063DB51 ff7 MakeModelFilePath */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MakeModelFilePath(ModelFilePath *path)
{
    u16 thisFolderLength;
    u16 theLength;
    u16 index;
    char fullPath[256];

    theLength = strlen((const char *)path);
    if (theLength > 0) {
        strcpy(fullPath, (const char *)fieldModelPath);
        strcat(fullPath, (const char *)fieldCharFolder);
        thisFolderLength = strlen((const char *)fullPath);
        if (path->startDigit == 49 && path->startLetter == 100) {
            if (path->folderLetterT == 116 && (path->folderLetterO == 111 && (path->folderLetterR == 114 && (path->slashFirst == 92 && path->slashSecond == 92)))) {
                for (index = 33; index < theLength - 1; index++) {
                    *(u8 *)((char *)path + index) = *(u8 *)((char *)path + index + 1);
                }
                *(u8 *)((char *)path + theLength - 1) = 0;
            }
            if (path->startEnd == 92) {
                for (index = 16; index < theLength; index++) {
                    fullPath[thisFolderLength + index - 16] = *(u8 *)((char *)path + index);
                }
                fullPath[thisFolderLength + index - 16] = 0;
            } else {
                for (index = 13; index < theLength; index++) {
                    fullPath[thisFolderLength + index - 13] = *(u8 *)((char *)path + index);
                }
                fullPath[thisFolderLength + index - 13] = 0;
            }
        } else {
            for (index = 11; index < theLength; index++) {
                fullPath[thisFolderLength + index - 11] = *(u8 *)((char *)path + index);
            }
            fullPath[thisFolderLength + index - 11] = 0;
        }
        strcpy((char *)path, (const char *)fullPath);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the models of the field with their lights, face pictures, skeletons and
 *      animations.
 * HOW: Frees up to 20 sets of lights first, then goes through the models and at last frees the
 *      list of them. What is not there is passed over.
 * Entry: nothing.
 * Exit: fieldModels is 0. */
/* @implements 0x0063DED8 ff7 FreeFieldModels */
void FreeFieldModels(void)
{
    u16 anim;
    u16 model;

    for (model = 0; model < 20; model++) {
        if (modelLights[model]) {
            FreeLightSet(1, (SceneLights *)modelLights[model]);
            modelLights[model] = 0;
        }
    }
    for (model = 0; model < fieldModelCount; model++) {
        if (fieldModels) {
            FreeModelEyeTextures((EyeTextureModel *)((int)fieldModels + model * 400));
            if (fieldModels[model].scene) {
                if (fieldModels[model].scene->skeleton) {
                    FreeSkeleton(fieldModels[model].scene->skeleton);
                }
                FreeMemory((int)fieldModels[model].scene, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x53c);
                fieldModels[model].scene = 0;
            }
            for (anim = 0; anim < fieldModels[model].animCount; anim++) {
                if (fieldModels[model].anims && fieldModels[model].anims[anim]) {
                    FreeAnimation(fieldModels[model].anims[anim]);
                    fieldModels[model].anims[anim] = 0;
                }
            }
            if (fieldModels[model].anims) {
                FreeMemory((int)fieldModels[model].anims, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x54a);
                fieldModels[model].anims = 0;
            }
        }
    }
    if (fieldModels) {
        FreeMemory((int)fieldModels, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x551);
        fieldModels = 0;
    }
}

/* WHAT IT DOES: Loads every model in the list of the field's models, with its lights, its
 *      animations and its face pictures.
 * HOW: The scale stands in the list as text; one over 4096 is replaced by the field's own scale
 *      from a table. The scale divided by 4096 and times 30.4309 is the size on the PC. Three
 *      lights and the even light are made from the list; the directions are turned to the axes
 *      of the models. The skeleton is loaded with the first animation, and the skeleton's file
 *      name says whose face pictures belong to it. In field 343 the even light of models 3, 4,
 *      5 and 7 is changed to 128, 100, 0 first, and in field 428 model 14 loses one flag of its
 *      lights. An animation that cannot be read is reported in a box.
 * Entry: the options for loading, which are changed; the graphics record.
 * Exit: 1, or 0 when there is no list or something could not be loaded. */
/* @implements 0x0063E1EB ff7 LoadFieldModels */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int LoadFieldModels(GraphicsLoadOptions *loadOptions, GraphicsState *graphicsState)
{
    int message_used[64];
    int drive;
    int ownFileName[64];
    int folder[64];
    int extensionStore[64];
    u16 curAnim;
    u16 i;
    FieldModelSlot *thisSlot;
    int curVectorX;
    int thisVectorY;
    int vectorZUsed;
    float lightThreeX;
    float lightThreeY;
    float lightThreeZ;
    u8 lightOneColourHere[4];
    u8 evenLightColourUsed[4];
    int myAxisMatrix[16];
    int path[64];
    float theLightOneX;
    float theLightOneY;
    float theLightOneZ;
    u8 lightThreeColourHeld[4];
    float lightTwoX;
    float lightTwoYUsed;
    float light_two_z_value;
    u8 lightTwoColourStore[4];

    if (!fieldModelList) {
        return 0;
    }
    FreeFieldModels();
    for (i = 0; i < 20; i++) {
        modelLights[i] = 0;
    }
    if (fieldNumber == 343) {
        fieldModelList->evenLightRedThree = 128;
        fieldModelList->evenLightGreenThree = 100;
        fieldModelList->evenLightBlueThree = 0;
        fieldModelList->evenLightRedFour = 128;
        fieldModelList->evenLightGreenFour = 100;
        fieldModelList->evenLightBlueFour = 0;
        fieldModelList->evenLightRedFive = 128;
        fieldModelList->evenLightGreenFive = 100;
        fieldModelList->evenLightBlueFive = 0;
        fieldModelList->evenLightRedSeven = 128;
        fieldModelList->evenLightGreenSeven = 100;
        fieldModelList->evenLightBlueSeven = 0;
    }
    fieldModelCount = listedModelCount;
    modelLoadCleared = 0;
    fieldModels = (FieldModelEntry *)AllocateMemory(fieldModelCount * 400, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x5a7);
    if (!fieldModels) {
        return 0;
    }
    SetAxisSwapMatrix((Matrix4 *)myAxisMatrix);
    for (i = 0; i < fieldModelCount; i++) {
        modelDrawnLate[i] = 0;
        thisSlot = (FieldModelSlot *)((int)fieldModels + i * 400);
        thisSlot->isUsed = 0;
        thisSlot->drawnX = 0;
        thisSlot->drawnY = 0;
        thisSlot->drawnZ = 0;
        thisSlot->clearedFirst = 0;
        thisSlot->clearedSecond = 0;
        thisSlot->effect = 0;
        thisSlot->shown = 0;
        thisSlot->modelScale = atoi((int)fieldModelList + i * 0x288c + 768);
        if (thisSlot->modelScale > 0x1000) {
            thisSlot->modelScale = fieldModelScales[fieldNumber].modelScale;
        }
        loadOptions->scale = (float)thisSlot->modelScale / 4096.0f * 30.4309f;
        theLightOneX = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 820) / 4096.0f;
        theLightOneY = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 822) / 4096.0f;
        theLightOneZ = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 824) / 4096.0f;
        lightTwoX = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 826) / 4096.0f;
        lightTwoYUsed = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 828) / 4096.0f;
        light_two_z_value = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 830) / 4096.0f;
        lightThreeX = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 832) / 4096.0f;
        lightThreeY = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 834) / 4096.0f;
        lightThreeZ = -(float)*(s16 *)((char *)fieldModelList + i * 10380 + 836) / 4096.0f;
        curVectorX = *(int *)&theLightOneX;
        thisVectorY = *(int *)&theLightOneY;
        vectorZUsed = *(int *)&theLightOneZ;
        RotateVectorBack((int)myAxisMatrix, (int)&curVectorX, (int)&theLightOneX);
        curVectorX = *(int *)&lightTwoX;
        thisVectorY = *(int *)&lightTwoYUsed;
        vectorZUsed = *(int *)&light_two_z_value;
        RotateVectorBack((int)myAxisMatrix, (int)&curVectorX, (int)&lightTwoX);
        curVectorX = *(int *)&lightThreeX;
        thisVectorY = *(int *)&lightThreeY;
        vectorZUsed = *(int *)&lightThreeZ;
        RotateVectorBack((int)myAxisMatrix, (int)&curVectorX, (int)&lightThreeX);
        lightOneColourHere[2] = *(u8 *)((char *)fieldModelList + i * 10380 + 810);
        lightOneColourHere[1] = *(u8 *)((char *)fieldModelList + i * 10380 + 811);
        lightOneColourHere[0] = *(u8 *)((char *)fieldModelList + i * 10380 + 812);
        lightOneColourHere[3] = 255;
        lightTwoColourStore[2] = *(u8 *)((char *)fieldModelList + i * 10380 + 813);
        lightTwoColourStore[1] = *(u8 *)((char *)fieldModelList + i * 10380 + 814);
        lightTwoColourStore[0] = *(u8 *)((char *)fieldModelList + i * 10380 + 815);
        lightTwoColourStore[3] = 255;
        lightThreeColourHeld[2] = *(u8 *)((char *)fieldModelList + i * 10380 + 816);
        lightThreeColourHeld[1] = *(u8 *)((char *)fieldModelList + i * 10380 + 817);
        lightThreeColourHeld[0] = *(u8 *)((char *)fieldModelList + i * 10380 + 818);
        lightThreeColourHeld[3] = 255;
        evenLightColourUsed[2] = *(u8 *)((char *)fieldModelList + i * 10380 + 807);
        evenLightColourUsed[1] = *(u8 *)((char *)fieldModelList + i * 10380 + 808);
        evenLightColourUsed[0] = *(u8 *)((char *)fieldModelList + i * 10380 + 809);
        evenLightColourUsed[3] = 255;
        loadOptions->passedValue = (int)CreateLightSet((int)&theLightOneX, (int)&lightTwoX, (int)&lightThreeX, *(int *)lightOneColourHere, *(int *)lightTwoColourStore, *(int *)lightThreeColourHeld, *(int *)evenLightColourUsed);
        modelLights[i] = loadOptions->passedValue;
        if (modelLightFlagOff) {
            *(int *)modelLights[i] &= ~0x8;
        }
        thisSlot->animCount = *(s16 *)((char *)fieldModelList + i * 10380 + 842);
        thisSlot->listAttribute = *(s16 *)((char *)fieldModelList + i * 10380 + 838);
        thisSlot->inView = 0;
        thisSlot->shown = 0;
        thisSlot->loadedMark = 1;
        thisSlot->anim = 0;
        thisSlot->anims = (int *)AllocateMemory(thisSlot->animCount * 4, "C:\\FF7\\field\\src\\ad_obj.cpp", 0x602);
        for (curAnim = 0; curAnim < thisSlot->animCount; curAnim++) {
            thisSlot->anims[curAnim] = (int)LoadFieldAnim(loadOptions, (int)fieldModelList + i * 0x288c + curAnim * 148 + 844);
            if (!thisSlot->anims[curAnim]) {
                sprintf((int)message_used, (int)"Fail to load %s", (int)fieldModelList + i * 0x288c + curAnim * 148 + 844);
                MessageBoxA(GetActiveWindow(), (int)message_used, (int)"Error", 16);
                return 0;
            }
            *(int *)((char *)thisSlot + curAnim * 4 + 36) = *(u8 *)((char *)fieldModelList + i * 10380 + curAnim + 0x284c);
            ScaleAnimation((float)thisSlot->modelScale / 4096.0f * 30.4309f, thisSlot->anims[curAnim]);
        }
        if (thisSlot->animCount > 0) {
            _splitpath((int)fieldModelList + i * 0x288c + 512, (int)&drive, (int)folder, (int)ownFileName, (int)extensionStore);
            thisSlot->faceKind = GetModelFaceKind((int)ownFileName);
            strcpy((char *)path, (const char *)&drive);
            strcat((char *)path, (const char *)folder);
            thisSlot->scene = LoadFieldModelScene(30, (SkeletonAnimation *)*thisSlot->anims, loadOptions, graphicsState, (int)fieldModelList + i * 0x288c + 512, (int)path);
            SetFieldModelAnim(thisSlot, 0);
            if (!thisSlot->scene) {
                return 0;
            }
            thisSlot->scene->isPlaying = 1;
            if (thisSlot->faceKind == 9) {
                LoadModelEyeTextures((EyeTextureNames *)characterFacePictures, thisSlot);
            } else {
                LoadModelEyeTextures((EyeTextureNames *)(thisSlot->faceKind * 20 + (int)characterFacePictures), thisSlot);
            }
        }
    }
    if (fieldNumber == 428) {
        *lightsOfModelFourteen &= ~0x1;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Tells from the name of a skeleton file which character's face pictures the
 *      model gets.
 * HOW: Compares the name, without regard to capitals, with a list of ten names. In the archives
 *      the files have names of four letters, outside them their full names. Aerith has two
 *      skeletons.
 * Entry: the name without folder and extension.
 * Exit: 0 Cloud, 1 Tifa, 2 Aerith, 3 Barret, 4 Red XIII, 5 Cid, 6 Vincent, 7 Yuffie, 8 Cait
 *        Sith, 9 for any other model. */
/* @implements 0x0063EDDA ff7 GetModelFaceKind */
int GetModelFaceKind(int name)
{
    if (fieldUsesArchives) {
        if (!_strcmpi(name, (int)"AAAA")) {
            return 0;
        }
        if (!_strcmpi(name, (int)"ACGD")) {
            return 3;
        }
        if (!_strcmpi(name, (int)"AAGB")) {
            return 1;
        }
        if (!_strcmpi(name, (int)"ADDA")) {
            return 4;
        }
        if (!_strcmpi(name, (int)"ABDA")) {
            return 5;
        }
        if (!_strcmpi(name, (int)"ABJB")) {
            return 7;
        }
        if (!_strcmpi(name, (int)"AEBC")) {
            return 8;
        }
        if (!_strcmpi(name, (int)"AEHD")) {
            return 6;
        }
        if (!_strcmpi(name, (int)"AUFF")) {
            return 2;
        }
        if (!_strcmpi(name, (int)"CAHC")) {
            return 2;
        }
    } else {
        if (!_strcmpi(name, (int)"n_cloud")) {
            return 0;
        }
        if (!_strcmpi(name, (int)"ballet")) {
            return 3;
        }
        if (!_strcmpi(name, (int)"n_tifa")) {
            return 1;
        }
        if (!_strcmpi(name, (int)"red")) {
            return 4;
        }
        if (!_strcmpi(name, (int)"cid")) {
            return 5;
        }
        if (!_strcmpi(name, (int)"yufi")) {
            return 7;
        }
        if (!_strcmpi(name, (int)"ketcy")) {
            return 8;
        }
        if (!_strcmpi(name, (int)"vincent")) {
            return 6;
        }
        if (!_strcmpi(name, (int)"n_erith")) {
            return 2;
        }
        if (!_strcmpi(name, (int)"earithf")) {
            return 2;
        }
    }
    return 9;
}
