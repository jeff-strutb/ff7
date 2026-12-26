#include "game.h"

/* WHAT IT DOES: Loads the menu's pictures and creates the lists for its plain shapes.
 * HOW: Loads the set of pictures for the game. Then three lists for shaded shapes and four for
 *      boxes in one colour, each with its own way of mixing with what is behind. The lists for
 *      the blended boxes and the black cover have the bit 0x4000 set in their last option.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B7120 ff7 InitMenuGraphics */
void InitMenuGraphics(void)
{
    int loadOptions[28];
    int lastOption;
    GraphicsState *graphicsState;

    LoadMenuTextures(0);
    graphicsState = GetGraphicsState();
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)loadOptions);
    opaqueShapes = CreateSprite(1, 10, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    blendedShapes = CreateSprite(1, 10, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)loadOptions);
    glowShapes = CreateSprite(1, 10, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)loadOptions);
    plainBoxes = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    lastOption |= 0x4000;
    blendedBoxes = CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    lastOption &= ~0x4000;
    InitBlendLoadOptions(1, (GraphicsLoadOptions *)loadOptions);
    glowBoxes = CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    lastOption |= 0x4000;
    fadeBoxes = CreateSprite(0, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
}

/* WHAT IT DOES: Frees every picture and list of the menu without clearing the pointers.
 * HOW: Goes over the pictures of the screen size in use, the portraits and the plain lists.
 *      Nothing calls it; the routine after it does the same and clears the pointers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B72AE ff7 FreeMenuLists */
void FreeMenuLists(void)
{
    int portrait;

    if (ReadScreenSizeMode() == 2) {
        FreeSprite((DrawingList *)fontTextureA);
        FreeSprite((DrawingList *)fontTextureB);
        FreeSprite((DrawingList *)windowTextureA);
        FreeSprite(windowTextureB);
        FreeSprite((DrawingList *)windowTextureC);
        FreeSprite(windowTextureD);
        FreeSprite(windowTextureAHalf);
        FreeSprite((DrawingList *)windowTextureAGlow);
        FreeSprite((DrawingList *)windowTextureBGlow);
        FreeSprite((DrawingList *)windowTextureCGlow);
        FreeSprite((DrawingList *)windowTextureDGlow);
    } else {
        FreeSprite(fontTextureLow);
        FreeSprite(windowTextureLow);
        FreeSprite(windowTextureLowHalf);
        FreeSprite((DrawingList *)windowTextureLowGlow);
    }
    for (portrait = 0; portrait < 3; portrait++) {
        FreeSprite((DrawingList *)partyPortraits[portrait]);
    }
    for (portrait = 0; portrait < 9; portrait++) {
        FreeSprite((DrawingList *)characterPortraits[portrait]);
    }
    FreeSprite(windowFrameTexture);
    FreeSprite(opaqueShapes);
    FreeSprite(blendedShapes);
    FreeSprite(glowShapes);
    FreeSprite((DrawingList *)plainBoxes);
    FreeSprite(blendedBoxes);
    FreeSprite(glowBoxes);
    FreeSprite(fadeBoxes);
}

/* WHAT IT DOES: Frees every picture and list of the menu.
 * HOW: Goes over the pictures of the screen size in use, the plain lists and the portraits that
 *      are loaded, and clears the pointers.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B7471 ff7 FreeMenuGraphics */
void FreeMenuGraphics(void)
{
    int portrait;

    if (ReadScreenSizeMode() == 2) {
        FreeSpriteAt(&fontTextureA);
        FreeSpriteAt(&fontTextureB);
        FreeSpriteAt(&windowTextureA);
        FreeSpriteAt((int *)&windowTextureB);
        FreeSpriteAt(&windowTextureC);
        FreeSpriteAt((int *)&windowTextureD);
        FreeSpriteAt((int *)&windowTextureAHalf);
        FreeSpriteAt(&windowTextureAGlow);
        FreeSpriteAt(&windowTextureBGlow);
        FreeSpriteAt(&windowTextureCGlow);
        FreeSpriteAt(&windowTextureDGlow);
    } else {
        FreeSpriteAt((int *)&fontTextureLow);
        FreeSpriteAt((int *)&windowTextureLow);
        FreeSpriteAt((int *)&windowTextureLowHalf);
        FreeSpriteAt(&windowTextureLowGlow);
    }
    FreeSpriteAt((int *)&windowFrameTexture);
    FreeSpriteAt((int *)&opaqueShapes);
    FreeSpriteAt((int *)&blendedShapes);
    FreeSpriteAt((int *)&glowShapes);
    FreeSpriteAt(&plainBoxes);
    FreeSpriteAt((int *)&blendedBoxes);
    FreeSpriteAt((int *)&glowBoxes);
    FreeSpriteAt((int *)&fadeBoxes);
    for (portrait = 0; portrait < 3; portrait++) {
        if (partyPortraits[portrait]) {
            FreeSpriteAt((int *)((int)&partyPortraits[0] + portrait * 4));
        }
    }
    for (portrait = 0; portrait < 9; portrait++) {
        if (characterPortraits[portrait]) {
            FreeSpriteAt((int *)((int)&characterPortraits[0] + portrait * 4));
        }
    }
}

/* WHAT IT DOES: Loads the font and window pictures again, in the set for the menu or the set
 *      for the game.
 * HOW: Frees the pictures first. For 640 by 480 the font is in two files and the windows in
 *      four, else each in one. A window picture is loaded several times, once for each way of
 *      mixing with what is behind. The frame of the windows comes from the third picture with
 *      another option set. The files are in an archive, and the conversion of source files is
 *      off meanwhile.
 * Entry: 1 for the set of the menu, 0 for that of the game.
 * Exit: nothing. */
/* @implements 0x006B7628 ff7 LoadMenuTextures */
void LoadMenuTextures(int forMenu)
{
    int fileNameUsed;
    int oneLoadOptions[9];
    int thePath;
    int ownUnused[7];
    int oneInArchive;
    int archiveNumber;
    int fileRoutine;
    int modelBits;
    int unused[7];
    int lastOptionKept;
    int sizeMode;
    GraphicsState *graphicsState;
    int oldConversion;

    sizeMode = ReadScreenSizeMode();
    graphicsState = GetGraphicsState();
    if (sizeMode == 2) {
        FreeSpriteAt(&fontTextureA);
        FreeSpriteAt(&fontTextureB);
        FreeSpriteAt(&windowTextureA);
        FreeSpriteAt((int *)&windowTextureB);
        FreeSpriteAt(&windowTextureC);
        FreeSpriteAt((int *)&windowTextureD);
        FreeSpriteAt((int *)&windowTextureAHalf);
        FreeSpriteAt(&windowTextureAGlow);
        FreeSpriteAt(&windowTextureBGlow);
        FreeSpriteAt(&windowTextureCGlow);
        FreeSpriteAt(&windowTextureDGlow);
    } else {
        FreeSpriteAt((int *)&fontTextureLow);
        FreeSpriteAt((int *)&windowTextureLow);
        FreeSpriteAt((int *)&windowTextureLowHalf);
        FreeSpriteAt(&windowTextureLowGlow);
    }
    FreeSpriteAt((int *)&windowFrameTexture);
    oldConversion = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)oneLoadOptions);
    oneInArchive = 1;
    archiveNumber = 4;
    fileRoutine = 0;
    thePath = (int)menuTexturePath;
    oneLoadOptions[0] |= 0x10;
    modelBits |= 1;
    lastOptionKept |= 0x20;
    if (sizeMode == 2) {
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        fileNameUsed = (int)(forMenu ? "usfont_a_h.tim" : "usfont_a_l.tim");
        fontTextureA = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        fileNameUsed = (int)(forMenu ? "usfont_b_h.tim" : "usfont_b_l.tim");
        fontTextureB = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        fileNameUsed = (int)(forMenu ? "btl_win_a_h.tim" : "btl_win_a_l.tim");
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureA = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(0, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureAHalf = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(1, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureAGlow = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        fileNameUsed = (int)(forMenu ? "btl_win_b_h.tim" : "btl_win_b_l.tim");
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureB = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(1, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureBGlow = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        fileNameUsed = (int)(forMenu ? "btl_win_c_h.tim" : "btl_win_c_l.tim");
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureC = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(1, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureCGlow = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        lastOptionKept &= ~0x20;
        lastOptionKept |= 0x80;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowFrameTexture = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        lastOptionKept &= ~0x80;
        lastOptionKept |= 0x20;
        fileNameUsed = (int)(forMenu ? "btl_win_d_h.tim" : "btl_win_d_l.tim");
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureD = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(1, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureDGlow = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
    } else {
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        fileNameUsed = (int)(forMenu ? "usfont_h.tim" : "usfont_l.tim");
        fontTextureLow = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        fileNameUsed = (int)(forMenu ? "btl_win_h.tim" : "btl_win_l.tim");
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureLow = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(0, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureLowHalf = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        SetLoadBlendMode(1, (GraphicsLoadOptions *)oneLoadOptions);
        windowTextureLowGlow = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
        lastOptionKept &= ~0x20;
        lastOptionKept |= 0x80;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)oneLoadOptions);
        windowFrameTexture = CreateSprite(1, 12, (GraphicsLoadOptions *)oneLoadOptions, (char *)fileNameUsed, (SoftwareRenderer *)graphicsState->spriteKit);
    }
    SetSourceConversion(oldConversion);
}

/* WHAT IT DOES: Loads the portrait of a character for one place of the party.
 * HOW: Frees the one that is there. The file depends on the screen size. The files are in an
 *      archive, and the conversion of source files is off meanwhile.
 * Entry: character, party place.
 * Exit: nothing. */
/* @implements 0x006B7C7A ff7 LoadPartyPortrait */
void LoadPartyPortrait(int character, int member)
{
    int optionsUsed[9];
    int folder;
    int unused[7];
    int inArchive;
    int curArchiveNumber;
    int nameRoutine;
    int unusedUsed[9];
    GraphicsState *graphicsState;
    int oldConversion;

    graphicsState = GetGraphicsState();
    if (partyPortraits[member]) {
        FreeSpriteAt((int *)((int)&partyPortraits[0] + member * 4));
    }
    oldConversion = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)optionsUsed);
    inArchive = 1;
    curArchiveNumber = 4;
    nameRoutine = 0;
    folder = (int)partyPortraitPath;
    SetLoadBlendMode(4, (GraphicsLoadOptions *)optionsUsed);
    partyPortraits[member] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)optionsUsed, ReadScreenSizeMode() == 2 ? (char *)portraitFiles[character] : (char *)portraitFilesLow[character], (SoftwareRenderer *)graphicsState->spriteKit);
    SetSourceConversion(oldConversion);
}

/* WHAT IT DOES: Loads the portraits of all nine characters.
 * HOW: Mode 1 has the chocobo as the last one, for naming it. Mode 2 frees the portraits of the
 *      party first, as the screens inside the main menu do. The conversion of source files is
 *      switched off and stays off.
 * Entry: the mode, 0 to 2.
 * Exit: nothing. */
/* @implements 0x006B7D53 ff7 LoadCharacterPortraits */
void LoadCharacterPortraits(int portraitMode)
{
    int pictureFile;
    int thisOptions[9];
    int pathNow;
    int unused[7];
    int inArchive;
    int curArchiveNumber;
    int nameRoutine;
    int unusedNow[9];
    int portrait;
    GraphicsState *oneGraphicsState;

    oneGraphicsState = GetGraphicsState();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)thisOptions);
    inArchive = 1;
    curArchiveNumber = 4;
    nameRoutine = 0;
    pathNow = (int)characterPortraitPath;
    SetLoadBlendMode(4, (GraphicsLoadOptions *)thisOptions);
    if (portraitMode == 2) {
        for (portrait = 0; portrait < 3; portrait++) {
            if (partyPortraits[portrait]) {
                FreeSpriteAt((int *)((int)&partyPortraits[0] + portrait * 4));
            }
        }
    }
    for (portrait = 0; portrait < 9; portrait++) {
        if (characterPortraits[portrait]) {
            FreeSpriteAt((int *)((int)&characterPortraits[0] + portrait * 4));
        }
        if (ReadScreenSizeMode() == 2) {
            if (portraitMode == 1 && portrait == 8) {
                pictureFile = chocoboPortraitFile;
            } else {
                pictureFile = portraitFiles[portrait];
            }
        } else if (portraitMode == 1 && portrait == 8) {
            pictureFile = chocoboPortraitFileLow;
        } else {
            pictureFile = portraitFilesLow[portrait];
        }
        characterPortraits[portrait] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)thisOptions, (char *)pictureFile, (SoftwareRenderer *)oneGraphicsState->spriteKit);
    }
}

/* WHAT IT DOES: Loads the picture of the Buster Sword shown behind the start choice.
 * HOW: Frees the one that is there. The file is in an archive, and the conversion of source
 *      files is off meanwhile.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B7EA7 ff7 LoadTitlePicture */
void LoadTitlePicture(void)
{
    int pictureFile;
    int thisOptions[9];
    int pathNow;
    int unused[7];
    int inArchive;
    int curArchiveNumber;
    int nameRoutine;
    int oneModelBits;
    int unusedUsed[8];
    GraphicsState *graphicsState;
    int oldConversion;

    graphicsState = GetGraphicsState();
    oldConversion = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)thisOptions);
    inArchive = 1;
    curArchiveNumber = 4;
    nameRoutine = 0;
    pathNow = (int)titlePicturePath;
    oneModelBits |= 1;
    if (titlePicture) {
        FreeSpriteAt((int *)&titlePicture);
    }
    pictureFile = (int)"buster.tim";
    titlePicture = CreateSprite(1, 12, (GraphicsLoadOptions *)thisOptions, (char *)pictureFile, (SoftwareRenderer *)graphicsState->spriteKit);
    SetSourceConversion(oldConversion);
}

/* WHAT IT DOES: Sets every picture and list of the menu to nothing.
 * HOW: Also clears place and size of the picture and notes that the graphics card can change
 *      transparency within a shape.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B7F4D ff7 ClearMenuGraphics */
void ClearMenuGraphics(void)
{
    int portrait;

    windowTextureA = 0;
    windowTextureB = 0;
    windowTextureC = 0;
    windowTextureD = 0;
    windowTextureAHalf = 0;
    windowTextureAGlow = 0;
    windowTextureBGlow = 0;
    windowTextureCGlow = 0;
    windowTextureDGlow = 0;
    windowFrameTexture = 0;
    opaqueShapes = 0;
    blendedShapes = 0;
    glowShapes = 0;
    plainBoxes = 0;
    blendedBoxes = 0;
    glowBoxes = 0;
    fadeBoxes = 0;
    fontTextureA = 0;
    fontTextureB = 0;
    for (portrait = 0; portrait < 3; portrait++) {
        partyPortraits[portrait] = 0;
    }
    for (portrait = 0; portrait < 9; portrait++) {
        characterPortraits[portrait] = 0;
    }
    titlePicture = 0;
    fontTextureLow = 0;
    windowTextureLow = 0;
    windowTextureLowHalf = 0;
    windowTextureLowGlow = 0;
    unusedMenuPicture = 0;
    menuOriginX = 0;
    menuOriginY = 0;
    menuWidth = 0;
    menuHeight = 0;
    canShadeTransparency = 1;
    unusedMenuValue = 0;
}

/* WHAT IT DOES: Frees the portraits of all nine characters.
 * HOW: Only those that are loaded.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006B80DB ff7 FreeCharacterPortraits */
void FreeCharacterPortraits(void)
{
    int portrait;

    for (portrait = 0; portrait < 9; portrait++) {
        if (characterPortraits[portrait]) {
            FreeSpriteAt((int *)((int)&characterPortraits[0] + portrait * 4));
        }
    }
}
