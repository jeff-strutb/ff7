#include "game.h"

/* WHAT IT DOES: Does nothing. Nobody calls it.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4990 ff7 BattleMenuEmptyCallA */
void BattleMenuEmptyCallA(void)
{
}

/* WHAT IT DOES: Does nothing. Nobody calls it.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4995 ff7 BattleMenuEmptyCallB */
void BattleMenuEmptyCallB(void)
{
}

/* WHAT IT DOES: Empties the list of kept values. Nobody calls it.
 * HOW: Sets the count to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C499A ff7 ClearBattleMenuValueList */
void ClearBattleMenuValueList(void)
{
    battleMenuValueCount = 0;
}

/* WHAT IT DOES: Puts a value at the end of the list of kept values. Nobody calls it, and
 *      nothing reads the list.
 * HOW: Writes it at the count and counts one more; there is no test for a full list.
 * Entry: the value; what it stands for is not known.
 * Exit: nothing. */
/* @implements 0x006C49A9 ff7 AddBattleMenuValue */
void AddBattleMenuValue(int value)
{
    battleMenuValueList[battleMenuValueCount] = value;
    battleMenuValueCount++;
}

/* WHAT IT DOES: Does nothing. Nobody calls it.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C49CC ff7 BattleMenuEmptyCallC */
void BattleMenuEmptyCallC(void)
{
}

/* WHAT IT DOES: Keeps a number for the battle menu; nothing reads it, and its purpose is not
 *      known.
 * HOW: Stores it in one byte. The battle gives 4.
 * Entry: the number.
 * Exit: nothing. */
/* @implements 0x006C49D1 ff7 SetBattleMenuRate */
void SetBattleMenuRate(u8 rate)
{
    battleMenuSetRate = rate;
}

/* WHAT IT DOES: Makes the other of the two drawing buffers of the battle the current one.
 * HOW: Changes the pointer to the depth table from the one buffer to the other and turns the
 *      buffer number over.
 * Entry: nothing.
 * Exit: a value that was never set. */
/* @implements 0x006C49DE ff7 SwapBattleDrawBuffers */
int SwapBattleDrawBuffers(void)
{
    int notSet;

    battleOrderingTable = (int)(battleOrderingTable == (int)battleDrawBufferFirst ? battleDrawBufferSecond : battleDrawBufferFirst);
    drawBufferIndex ^= 1;
    return notSet;
}

/* WHAT IT DOES: Ends the pause of a battle.
 * HOW: Gives sound command 152, which lets the sound go on, when the battle was paused, and
 *      clears the pause.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4A1E ff7 CancelBattlePause */
void CancelBattlePause(void)
{
    if (isBattlePaused) {
        PlayBattlePauseSound(152);
    }
    isBattlePaused = 0;
}

/* WHAT IT DOES: Gives the sound command for the start or the end of a pause.
 * HOW: Hands on the number of the command, also as its first two values; all others are 0.
 * Entry: 153 at the start of a pause, 152 at its end.
 * Exit: nothing. */
/* @implements 0x006C4A42 ff7 PlayBattlePauseSound */
void PlayBattlePauseSound(u16 soundCommand)
{
    RunSoundCommand(soundCommand, soundCommand, soundCommand, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Draws the battle menu, reads its input and handles the pause button for one
 *      step.
 * HOW: The menu steps more often than the battle picture. In the first step after the picture's
 *      buffer changed it takes over the members with a full limit gauge and hides the pointer.
 *      Then it draws the pointer and the windows for the screen size, reads the buttons, and
 *      passes the pause on to the battle once per picture. The windows and the time gauges
 *      stand still in a pause. The pause button (0x800) counts only while the battle picture
 *      runs.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4A73 ff7 RunBattleMenu */
void RunBattleMenu(void)
{
    int unused[2];

    battleDrawBufferChanged = 0;
    if (lastMenuDrawBuffer != drawBufferIndex) {
        battleDrawBufferChanged = 1;
        limitReadyMembersShown = limitReadyMembers;
        HideBattlePointer();
        battleMenuValueCount = 0;
    }
    battlePointerPlace ^= 1;
    BattleMenuPrepareDraw();
    if (isLowResolution != 1) {
        DrawBattleTargetPointer(battlePointerPlace * 16 + (int)battlePointerPlaces);
        DrawBattleWindows();
    } else {
        DrawBattleTargetPointerLow(battlePointerPlace * 16 + (int)battlePointerPlaces);
        DrawBattleWindowsLow();
    }
    ReadInputDevices(GetGraphicsState());
    if (lastMenuDrawBuffer != drawBufferIndex) {
        lastMenuDrawBuffer = drawBufferIndex;
        battlePaused = isBattlePaused;
    }
    if (!isBattlePaused) {
        UpdateBattleMenu();
    }
    if (AreButtonsPressed(0x800) && battleShowState == 4) {
        isBattlePaused ^= 1;
        if (isBattlePaused) {
            PlayBattlePauseSound(153);
        } else {
            PlayBattlePauseSound(152);
        }
    }
    if (!isBattlePaused) {
        UpdateAtbGauges();
    }
    battleMenuFrame++;
}

/* WHAT IT DOES: Does nothing with the screen size and colour it is given.
 * HOW: Only sets a local value to 240.
 * Entry: width, height, view distance, three parts of a colour; none is used.
 * Exit: nothing. */
/* @implements 0x006C4BC8 ff7 SetBattleMenuScreen */
void SetBattleMenuScreen(int width, int height, int viewDistance, u8 red, u8 green, u8 blue)
{
    int screenHeight;

    screenHeight = 240;
}

/* WHAT IT DOES: Loads the pictures only the battle menu uses: slots, coin and arena reels.
 * HOW: Cait Sith's slots are loaded only when he is in the party. The large screen has two
 *      pictures for the slots and three for the arena reels, the small one a single picture for
 *      each. The conversion of source files is off meanwhile. Then it chooses the window
 *      places, the menu's part of the screen, lets the menu draw, closes all windows, and notes
 *      whether the graphics card can change transparency within one shape. The locals
 *      behind the nine words of the load options are its later parts.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4BD7 ff7 LoadBattleMenuTextures */
void LoadBattleMenuTextures(void)
{
    int name;
    int theLoadOptions[9];
    int optionsPath;
    int notUsed[7];
    int optionsFromArchive;
    int optionsArchive;
    int nameRoutineHere;
    int ownOptionsModelFlags;
    int unused[7];
    int myOptionsImageFlags;
    int memberUsed;
    GraphicsState *oneGraphics;
    int oldConversion;

    for (memberUsed = 0; memberUsed < 3; memberUsed++) {
        if (partyMembers[memberUsed] != 255 && characterRecords[characterRecordNumbers[partyMembers[memberUsed]]].character == 6) {
            caitSlotsLoaded = 1;
        }
    }
    oneGraphics = GetGraphicsState();
    oldConversion = GetSourceConversion();
    SetSourceConversion(0);
    InitBlendLoadOptions(4, (GraphicsLoadOptions *)theLoadOptions);
    optionsFromArchive = 1;
    optionsArchive = 4;
    nameRoutineHere = 0;
    optionsPath = (int)battleMenuPicturePath;
    ownOptionsModelFlags |= 1;
    myOptionsImageFlags |= 0x20;
    if (ReadScreenSizeMode() == 2) {
        if (caitSlotsLoaded) {
            SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
            name = (int)"ketcy2a.tim";
            caitSlotTextureA = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
            SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
            name = (int)"ketcy2b.tim";
            caitSlotTextureB = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        }
        myOptionsImageFlags &= ~0x20;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"zeni_h.tim";
        coinTexture = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        myOptionsImageFlags |= 0x20;
        theLoadOptions[0] |= 0x10;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"coloa.tim";
        arenaReelTextureA = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"colob.tim";
        arenaReelTextureB = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"coloc.tim";
        arenaReelTextureC = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    } else {
        if (caitSlotsLoaded) {
            SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
            name = (int)"ketcy2.tim";
            caitSlotTextureLow = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        }
        myOptionsImageFlags &= ~0x20;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"zeni.tim";
        coinTexture = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
        myOptionsImageFlags |= 0x20;
        theLoadOptions[0] |= 0x10;
        SetLoadBlendMode(4, (GraphicsLoadOptions *)theLoadOptions);
        name = (int)"colo.tim";
        arenaReelTextureLow = CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, (char *)name, (SoftwareRenderer *)oneGraphics->spriteKit);
    }
    SetUpBattleMenuLayout();
    battleMenuSetRate = 2;
    SetBattleMenuScreenArea();
    SetMenuDrawing(1);
    ClearBattleWindows();
    if (oneGraphics->deviceFlags & 1) {
        canShadeTransparency = 1;
    } else {
        canShadeTransparency = 0;
    }
    SetSourceConversion(oldConversion);
}

/* WHAT IT DOES: Frees the pictures only the battle menu uses.
 * HOW: Frees the data of the arena reels too when they were loaded. Goes by the screen size, as
 *      the loading did, and forgets that Cait Sith's slots are there.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C4F6D ff7 FreeBattleMenuTextures */
void FreeBattleMenuTextures(void)
{
    if (arenaReelData) {
        FreeMemory((int)arenaReelData, "C:\\FF7\\src\\menu\\btlmenu\\english\\callback.cpp", 525);
        arenaReelData = 0;
    }
    if (ReadScreenSizeMode() == 2) {
        if (caitSlotsLoaded) {
            FreeSpriteAt((int *)&caitSlotTextureA);
            FreeSpriteAt((int *)&caitSlotTextureB);
            caitSlotsLoaded = 0;
        }
        FreeSpriteAt((int *)&arenaReelTextureA);
        FreeSpriteAt((int *)&arenaReelTextureB);
        FreeSpriteAt((int *)&arenaReelTextureC);
        FreeSpriteAt((int *)&coinTexture);
    } else {
        if (caitSlotsLoaded) {
            FreeSpriteAt((int *)&caitSlotTextureLow);
            caitSlotsLoaded = 0;
        }
        FreeSpriteAt((int *)&arenaReelTextureLow);
        FreeSpriteAt((int *)&coinTexture);
    }
}

/* WHAT IT DOES: Draws all that the battle menu collected and empties the effect lists.
 * HOW: First everything solid: boxes, shapes, window pictures and letters. Then everything half
 *      transparent or added to the picture, the black cover last. Each screen size has its own
 *      lists. Only the lists of boxes and shapes in the second round are marked as old.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C5044 ff7 FlushBattleMenu */
void FlushBattleMenu(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (isLowResolution != 1) {
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSprite(plainBoxes, graphics);
        DrawSpriteBlocks(opaqueShapes, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureA, graphics);
        DrawSpriteBlocks(windowTextureB, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureC, graphics);
        DrawSpriteBlocks(windowFrameTexture, graphics);
        DrawSpriteBlocks(windowTextureD, graphics);
        DrawSpriteBlocks((DrawingList *)fontTextureA, graphics);
        DrawSpriteBlocks((DrawingList *)fontTextureB, graphics);
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(blendedBoxes, graphics);
        DrawSpriteBlocks(glowBoxes, graphics);
        DrawSpriteBlocks(blendedShapes, graphics);
        DrawSpriteBlocks(glowShapes, graphics);
        DrawSpriteBlocks(windowTextureAHalf, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureAGlow, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureCGlow, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureBGlow, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureDGlow, graphics);
        DrawSpriteBlocks(fadeBoxes, graphics);
        ForgetSpriteBlocks(blendedBoxes);
        ForgetSpriteBlocks(glowBoxes);
        ForgetSpriteBlocks(blendedShapes);
        ForgetSpriteBlocks(glowShapes);
        ForgetSpriteBlocks(fadeBoxes);
    } else {
        StartDrawPass(0, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSprite(plainBoxes, graphics);
        DrawSpriteBlocks(opaqueShapes, graphics);
        DrawSpriteBlocks(windowTextureLow, graphics);
        DrawSpriteBlocks(fontTextureLow, graphics);
        DrawSpriteBlocks(windowFrameTexture, graphics);
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(blendedBoxes, graphics);
        DrawSpriteBlocks(glowBoxes, graphics);
        DrawSpriteBlocks(blendedShapes, graphics);
        DrawSpriteBlocks(glowShapes, graphics);
        DrawSpriteBlocks(windowTextureLowHalf, graphics);
        DrawSpriteBlocks((DrawingList *)windowTextureLowGlow, graphics);
        DrawSpriteBlocks(fadeBoxes, graphics);
        ForgetSpriteBlocks(blendedBoxes);
        ForgetSpriteBlocks(glowBoxes);
        ForgetSpriteBlocks(blendedShapes);
        ForgetSpriteBlocks(glowShapes);
        ForgetSpriteBlocks(fadeBoxes);
    }
}

/* WHAT IT DOES: Sets place and size of the menu picture on the screen from the screen size.
 * HOW: 0 is a 320 by 240 screen, 1 a 320 by 240 picture in the middle of a 640 by 480 screen,
 *      anything else the full 640 by 480 screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006C53B4 ff7 SetBattleMenuScreenArea */
void SetBattleMenuScreenArea(void)
{
    int screenMode;

    screenMode = ReadScreenSizeMode();
    if (!screenMode) {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else if (screenMode == 1) {
        menuOriginX = 160;
        menuOriginY = 120;
        menuWidth = 320;
        menuHeight = 240;
        isLowResolution = 1;
    } else {
        menuOriginX = 0;
        menuOriginY = 0;
        menuWidth = 640;
        menuHeight = 480;
        isLowResolution = 0;
    }
}

/* WHAT IT DOES: Loads the font and window pictures a battle scene uses for itself.
 * HOW: The large screen has two halves of the font and four quarters of the window pictures;
 *      the small one has one picture of each, the window picture once half transparent and once
 *      solid. Adds two lists of shapes without a picture, one half transparent and one added to
 *      what is behind. The conversion of source files is off meanwhile.
 * Entry: the record to fill, the load options, the sprite kit for the new sprites.
 * Exit: nothing. */
/* @implements 0x006C546A ff7 CreateBattleTextTextures */
void CreateBattleTextTextures(BattleMenuTextures *textures, GraphicsLoadOptions *loadOptions, int spriteKit)
{
    int fileNameUsed;
    int screenMode;
    int oldConversion;

    screenMode = ReadScreenSizeMode();
    oldConversion = GetSourceConversion();
    SetSourceConversion(0);
    loadOptions->convertsSource = 0;
    loadOptions->fromArchive = 1;
    loadOptions->archiveNumber = 4;
    loadOptions->nameRoutine = 0;
    loadOptions->path = battleTextPicturePath;
    loadOptions->flags |= 0x10;
    loadOptions->textureMakeFlags |= 1;
    loadOptions->imageFlags |= 0x20;
    if (screenMode == 2) {
        SetLoadBlendMode(4, loadOptions);
        fileNameUsed = (int)"usfont_a_l.tim";
        textures->fontPictureA = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        SetLoadBlendMode(4, loadOptions);
        fileNameUsed = (int)"usfont_b_l.tim";
        textures->fontPictureB = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        loadOptions->imageFlags &= ~0x20;
        loadOptions->imageFlags |= 0x80;
        fileNameUsed = (int)"btl_win_a_l.tim";
        SetLoadBlendMode(0, loadOptions);
        textures->windowPictureAHalf = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        fileNameUsed = (int)"btl_win_b_l.tim";
        SetLoadBlendMode(4, loadOptions);
        textures->windowPictureB = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        fileNameUsed = (int)"btl_win_c_l.tim";
        SetLoadBlendMode(4, loadOptions);
        textures->windowPictureC = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        fileNameUsed = (int)"btl_win_d_l.tim";
        SetLoadBlendMode(4, loadOptions);
        textures->windowPictureD = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
    } else {
        SetLoadBlendMode(4, loadOptions);
        fileNameUsed = (int)"usfont_l.tim";
        textures->fontPictureA = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        loadOptions->imageFlags &= ~0x20;
        loadOptions->imageFlags |= 0x80;
        fileNameUsed = (int)"btl_win_l.tim";
        SetLoadBlendMode(4, loadOptions);
        textures->windowPictureB = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        SetLoadBlendMode(0, loadOptions);
        textures->windowPictureAHalf = (int)CreateSprite(1, 12, loadOptions, (char *)fileNameUsed, (SoftwareRenderer *)spriteKit);
        textures->fontPictureB = 0;
        textures->windowPictureD = 0;
        textures->windowPictureC = 0;
    }
    SetLoadBlendMode(0, loadOptions);
    textures->shapesHalf = (int)CreateSprite(1, 10, loadOptions, 0, (SoftwareRenderer *)spriteKit);
    SetLoadBlendMode(1, loadOptions);
    textures->shapesAdded = (int)CreateSprite(1, 8, loadOptions, 0, (SoftwareRenderer *)spriteKit);
    SetSourceConversion(oldConversion);
    loadOptions->convertsSource = oldConversion;
}
