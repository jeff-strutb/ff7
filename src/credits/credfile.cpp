#include "game.h"

/* WHAT IT DOES: Loads the pictures of the opening and makes the sprite for black areas.
 * HOW: That sprite has no picture. The options are filled twice; only the second time counts.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FAA0 ff7 LoadCreditsOpening */
void LoadCreditsOpening(void)
{
    int loadOptions[28];
    int imageFlagsUsed;
    GraphicsState *state;

    LoadCreditsNames();
    state = GetGraphicsState();
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    imageFlagsUsed |= 0x4000;
    creditsCoverSprite = CreateSprite(0, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)state->spriteKit);
}

/* WHAT IT DOES: Loads the lines and the letters of the rolling names and makes the sprite for
 *      black areas.
 * HOW: people.bin has 539 lines of 64 bytes. When it was read, the place of each line is worked
 *      out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FAFD ff7 LoadCreditsRoll */
void LoadCreditsRoll(void)
{
    int loadOptions[28];
    int imageFlagsUsed;
    GraphicsState *state;
    int failure;

    state = GetGraphicsState();
    creditsLines = (int)AllocateClearedMemory(539, 64, "C:\\FF7\\src\\Credits\\credfile.cpp", 88);
    failure = ReadCreditsFile("people.bin", 0x86c0, creditsLines);
    if (!failure) {
        PlaceCreditsLines();
    }
    LoadCreditsFonts();
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    imageFlagsUsed |= 0x4000;
    creditsCoverSprite = CreateSprite(0, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)state->spriteKit);
}

/* WHAT IT DOES: Frees the lines, the letters and the sprite for black areas after the rolling
 *      names.
 * HOW: Frees the lines when they are there, then the five sheets and the sprite.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FB9B ff7 FreeCreditsRoll */
void FreeCreditsRoll(void)
{
    int sheet;

    if (creditsLines) {
        FreeMemory(creditsLines, "C:\\FF7\\src\\Credits\\credfile.cpp", 112);
        creditsLines = 0;
    }
    for (sheet = 0; sheet < 5; sheet++) {
        FreeSpriteAt((int *)((int)&creditsFontSprites[0] + sheet * 4));
    }
    FreeSpriteAt((int *)&creditsCoverSprite);
}

/* WHAT IT DOES: Frees the pictures of the names, those behind them and those of the title.
 * HOW: Does the same in both sizes. The sprite for black areas stays.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FC05 ff7 FreeCreditsNames */
void FreeCreditsNames(void)
{
    int sheet;

    if (ReadScreenSizeMode() == 2) {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
        FreeCreditsLogo();
    } else {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
        FreeCreditsLogo();
    }
}

/* WHAT IT DOES: Frees all pictures of the opening.
 * HOW: Does the same in both sizes: the names, the pictures behind them, the title and the
 *      sprite for black areas.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FCFD ff7 FreeCreditsOpening */
void FreeCreditsOpening(void)
{
    int sheet;

    if (ReadScreenSizeMode() == 2) {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
        FreeCreditsLogo();
    } else {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
        FreeCreditsLogo();
    }
    FreeSpriteAt((int *)&creditsCoverSprite);
}

/* WHAT IT DOES: Loads the pictures of the title of the game.
 * HOW: Frees the old ones first. The large size has four pictures, the small one a single one.
 *      They come from archive 15, and converting models from source files is switched off for
 *      that time.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FE02 ff7 LoadCreditsLogo */
void LoadCreditsLogo(void)
{
    int theLoadOptions[9];
    int folder;
    int notUsed[7];
    int fromArchive;
    int theArchiveNumber;
    int nameRoutine;
    int unusedNow[8];
    int imageFlags;
    int screenModeHeld;
    int sheet;
    GraphicsState *stateRef;
    int theKeptSetting;

    screenModeHeld = ReadScreenSizeMode();
    stateRef = GetGraphicsState();
    if (screenModeHeld == 2) {
        for (sheet = 0; sheet < 4; sheet++) {
            FreeSpriteAt((int *)((int)&creditsLogoSprites[0] + sheet * 4));
        }
    } else {
        for (sheet = 0; sheet < 4; sheet++) {
            FreeSpriteAt((int *)((int)&creditsLogoSprites[0] + sheet * 4));
        }
    }
    theKeptSetting = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)theLoadOptions);
    fromArchive = 1;
    theArchiveNumber = 15;
    nameRoutine = 0;
    folder = (int)creditsLogoFolder;
    theLoadOptions[0] |= 0x10;
    imageFlags |= 0x20;
    imageFlags |= 0x400;
    if (screenModeHeld == 2) {
        SetLoadBlendMode(0, (GraphicsLoadOptions *)theLoadOptions);
        for (sheet = 0; sheet < 4; sheet++) {
            creditsLogoSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsLogoNames[sheet], (SoftwareRenderer *)stateRef->spriteKit);
        }
    } else {
        SetLoadBlendMode(0, (GraphicsLoadOptions *)theLoadOptions);
        creditsLogoSprites[0] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsSmallLogoName, (SoftwareRenderer *)stateRef->spriteKit);
        for (sheet = 1; sheet < 4; sheet++) {
            creditsLogoSprites[sheet] = 0;
        }
    }
    SetSourceConversion(theKeptSetting);
}

/* WHAT IT DOES: Frees the four pictures of the title of the game.
 * HOW: Frees each and clears its pointer.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FFB3 ff7 FreeCreditsLogo */
void FreeCreditsLogo(void)
{
    int sheet;

    for (sheet = 0; sheet < 4; sheet++) {
        FreeSpriteAt((int *)((int)&creditsLogoSprites[0] + sheet * 4));
    }
}

/* WHAT IT DOES: Loads the pictures of the names in the opening and those behind them.
 * HOW: Frees the old ones first. The large size has 6 pictures for behind and 16 with names,
 *      the small one 2 and 8. Each picture with names is loaded twice: with blend mode 1 for
 *      the names themselves and with 0 for their shadows. All come from archive 15.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0079FFE8 ff7 LoadCreditsNames */
void LoadCreditsNames(void)
{
    int theLoadOptions[9];
    int folder;
    int notUsed[7];
    int fromArchive;
    int theArchiveNumber;
    int nameRoutine;
    int modelFlags;
    int unusedKept[7];
    int imageFlags;
    int screenModeHeld;
    int sheet;
    GraphicsState *stateRef;
    int theKeptSetting;

    screenModeHeld = ReadScreenSizeMode();
    stateRef = GetGraphicsState();
    if (screenModeHeld == 2) {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
    } else {
        for (sheet = 0; sheet < 6; sheet++) {
            FreeSpriteAt((int *)((int)&creditsBackSprites[0] + sheet * 4));
        }
        for (sheet = 0; sheet < 16; sheet++) {
            FreeSpriteAt((int *)((int)&creditsNameSprites[0] + sheet * 4));
            FreeSpriteAt((int *)((int)&creditsShadowSprites[0] + sheet * 4));
        }
    }
    theKeptSetting = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)theLoadOptions);
    fromArchive = 1;
    theArchiveNumber = 15;
    nameRoutine = 0;
    folder = (int)creditsNameFolder;
    theLoadOptions[0] |= 0x10;
    modelFlags |= 1;
    imageFlags |= 0x20;
    imageFlags |= 0x400;
    if (screenModeHeld == 2) {
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        for (sheet = 0; sheet < 6; sheet++) {
            creditsBackSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsBackNames[sheet], (SoftwareRenderer *)stateRef->spriteKit);
        }
        for (sheet = 0; sheet < 16; sheet++) {
            SetLoadBlendMode(1, (GraphicsLoadOptions *)theLoadOptions);
            creditsNameSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsNameFiles[sheet], (SoftwareRenderer *)stateRef->spriteKit);
            SetLoadBlendMode(0, (GraphicsLoadOptions *)theLoadOptions);
            creditsShadowSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsNameFiles[sheet], (SoftwareRenderer *)stateRef->spriteKit);
        }
    } else {
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        for (sheet = 0; sheet < 2; sheet++) {
            creditsBackSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsSmallBackNames[sheet], (SoftwareRenderer *)stateRef->spriteKit);
        }
        for (sheet = 0; sheet < 8; sheet++) {
            SetLoadBlendMode(1, (GraphicsLoadOptions *)theLoadOptions);
            creditsNameSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsSmallNameFiles[sheet], (SoftwareRenderer *)stateRef->spriteKit);
            SetLoadBlendMode(0, (GraphicsLoadOptions *)theLoadOptions);
            creditsShadowSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsSmallNameFiles[sheet], (SoftwareRenderer *)stateRef->spriteKit);
        }
        for (sheet = 2; sheet < 6; sheet++) {
            creditsBackSprites[sheet] = 0;
        }
        for (sheet = 8; sheet < 16; sheet++) {
            creditsNameSprites[sheet] = 0;
            creditsShadowSprites[sheet] = 0;
        }
    }
    SetSourceConversion(theKeptSetting);
}

/* WHAT IT DOES: Clears all pointers and settings of this part of the game.
 * HOW: Sets the pictures and the steps to 0 and the picture to the large size. Nothing calls
 *      it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A03D0 ff7 ResetCredits */
void ResetCredits(void)
{
    int sheet;

    creditsCoverSprite = 0;
    creditsLines = 0;
    for (sheet = 0; sheet < 6; sheet++) {
        creditsBackSprites[sheet] = 0;
    }
    for (sheet = 0; sheet < 16; sheet++) {
        creditsNameSprites[sheet] = 0;
        creditsShadowSprites[sheet] = 0;
    }
    for (sheet = 0; sheet < 4; sheet++) {
        creditsLogoSprites[sheet] = 0;
        creditsFontSprites[sheet] = 0;
    }
    creditsLastSprite = 0;
    creditsRollStep = 0;
    creditsStep = creditsRollStep;
    creditsPart = creditsStep;
    creditsStartStep = 0;
    creditsUnusedOne = 1;
    creditsUnusedZero = 0;
    creditsIsSmall = creditsUnusedZero;
    creditsMoviePlays = 0;
    creditsClearsPicture = creditsMoviePlays;
    creditsLinesRoll = 0;
    creditsIsOver = creditsLinesRoll;
    creditsIsLeaving = creditsIsOver;
}

/* WHAT IT DOES: Sets the values the opening starts with.
 * HOW: No movie runs, the picture is cleared, and the speed is set to 61 frames a second. The
 *      length of a frame is not worked out from it here.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A050A ff7 ResetCreditsOpening */
void ResetCreditsOpening(void)
{
    creditsMoviePlays = 0;
    creditsIsOver = 0;
    creditsIsLeaving = creditsIsOver;
    creditsKeepsTime = 1;
    *(int *)&creditsFrameRate = 0;
    creditsFrameRateHigh = 0x404e8000;
    creditsClearsPicture = 1;
}

/* WHAT IT DOES: Sets the values the rolling names start with.
 * HOW: The names roll, no movie runs, the picture is cleared, and the speed is 39 frames a
 *      second.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A0555 ff7 ResetCreditsRoll */
void ResetCreditsRoll(void)
{
    creditsClearsPicture = 1;
    creditsMoviePlays = 0;
    creditsIsOver = 0;
    creditsIsLeaving = creditsIsOver;
    creditsLinesRoll = 1;
    creditsKeepsTime = 1;
    *(int *)&creditsFrameRate = 0;
    creditsFrameRateHigh = 0x40438000;
}

/* WHAT IT DOES: Opens one of the four movies of this part of the game.
 * HOW: Puts the folder of the movies in front of the name.
 * Entry: the number: 0 and 1 are the signs of the two companies, 2 the explosion before the
 *        title, 3 the end after the rolling names. Any other number counts as 1.
 * Exit: nothing. */
/* @implements 0x007A05AA ff7 OpenCreditsMovie */
void OpenCreditsMovie(int movie)
{
    GraphicsState *graphics;
    int movieName;

    graphics = GetGraphicsState();
    if (movie < 0 || movie > 3) {
        movie = 1;
    }
    movieName = creditsMovieNames[movie];
    sprintf((int)creditsMoviePath, (int)"%s%s", (int)moviePath, movieName);
    OpenMovie((int)creditsMoviePath, 0, graphics->directDraw, graphics->directDraw2);
}

/* WHAT IT DOES: Loads the sheets with letters and the last picture for the rolling names.
 * HOW: Frees the old ones first. There are five, from archive 15, the same in both sizes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A0615 ff7 LoadCreditsFonts */
void LoadCreditsFonts(void)
{
    int theLoadOptions[9];
    int folder;
    int notUsed[7];
    int fromArchive;
    int theArchiveNumber;
    int nameRoutine;
    int unusedNow[8];
    int imageFlags;
    int sheet;
    GraphicsState *stateRef;
    int theKeptSetting;

    stateRef = GetGraphicsState();
    for (sheet = 0; sheet < 5; sheet++) {
        FreeSpriteAt((int *)((int)&creditsFontSprites[0] + sheet * 4));
    }
    theKeptSetting = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)theLoadOptions);
    fromArchive = 1;
    theArchiveNumber = 15;
    nameRoutine = 0;
    folder = (int)creditsFontFolder;
    imageFlags |= 0x20;
    imageFlags |= 0x400;
    SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
    for (sheet = 0; sheet < 5; sheet++) {
        creditsFontSprites[sheet] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)creditsFontNames[sheet], (SoftwareRenderer *)stateRef->spriteKit);
    }
    SetSourceConversion(theKeptSetting);
}

/* WHAT IT DOES: Reads a file from the archive of this part of the game.
 * HOW: Takes only the name and the ending of the path and looks them up in archive 15.
 * Entry: the path, the number of bytes and the place for them.
 * Exit: 0, or 1 when there is no such file. */
/* @implements 0x007A0708 ff7 ReadCreditsFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ReadCreditsFile(char *filePath, int byteCount, int buffer)
{
    int driveName;
    int folderName[64];
    int fileEnding[64];
    void *theArchiveFile;
    int fileName[64];

    _splitpath((int)filePath, (int)&driveName, (int)folderName, (int)fileName, (int)fileEnding);
    strcat((char *)fileName, (const char *)fileEnding);
    theArchiveFile = (void *)FindArchiveFile((char *)fileName, 15);
    if (theArchiveFile) {
        ReadArchiveFile(theArchiveFile, 15, buffer, byteCount);
        return 0;
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the word ERROR in place of a line with a font that does not exist.
 * HOW: Writes the five letters with font 0 and palette 1.
 * Entry: the line.
 * Exit: nothing; the line is changed. */
/* @implements 0x007A07BA ff7 SetCreditsErrorLine */
void SetCreditsErrorLine(CreditsLine *textLine)
{
    textLine->font = 0;
    textLine->palette = 1;
    textLine->x = -1;
    textLine->height = 0x7fff;
    textLine->letter1 = 4;
    textLine->letter2 = 17;
    textLine->letter3 = 17;
    textLine->letter4 = 14;
    textLine->letter5 = 17;
    textLine->letter6 = 127;
    textLine->height = 80;
}

/* WHAT IT DOES: Works out the place of each line of the rolling names.
 * HOW: Each of the 539 lines is put to the middle of the picture by the width of its text. The
 *      heights are halved for the small size. A line with a font that does not exist is
 *      replaced, but its old number is still used for the width.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007A081A ff7 PlaceCreditsLines */
void PlaceCreditsLines(void)
{
    int widthShift;
    int lineNumber;
    int smallSize;
    int lineWidth;
    int theFont;

    smallSize = ReadScreenSizeMode() != 2;
    for (lineNumber = 0; lineNumber < 539; lineNumber++) {
        theFont = *(int *)((char *)creditsLines + lineNumber * 64);
        if (theFont < 0 || theFont > 5) {
            SetCreditsErrorLine((CreditsLine *)(creditsLines + lineNumber * 64));
        }
        widthShift = theFont / 3 + smallSize;
        lineWidth = GetCreditsTextWidth((s8 *)(creditsLines + lineNumber * 64 + 12), widthShift);
        *(int *)((char *)creditsLines + lineNumber * 64 + 8) = creditsWidth - lineWidth >> 1;
        *(int *)((char *)creditsLines + lineNumber * 64 + 60) >>= smallSize;
    }
}
