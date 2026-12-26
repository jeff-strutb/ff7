#include "game.h"

/* WHAT IT DOES: Reads the buttons for the snowboard game.
 * HOW: Goes over a table of fourteen buttons; each has the bit it is asked for with and the bit
 *      the snowboard game knows it by. Both are the same in every row.
 * Entry: nothing.
 * Exit: the buttons that are held and those that were just pressed are set. */
/* @implements 0x00722C50 ff7 ReadSnowboardButtons */
void ReadSnowboardButtons(void)
{
    int index;

    snowboard->buttonsPressed = 0;
    snowboard->buttonsHeld = 0;
    for (index = 0; index < 14; index++) {
        if (AreButtonsPressed(snowboardButtons[index].askedBit)) {
            snowboard->buttonsPressed |= snowboardButtons[index].gameBit;
        }
        if (AreButtonsHeld(snowboardButtons[index].askedBit)) {
            snowboard->buttonsHeld |= snowboardButtons[index].gameBit;
        }
    }
}

/* WHAT IT DOES: Makes the object that draws the texts, menus and fades of the snowboard game.
 * HOW: Does nothing; LoadSnowboardPanel fills the object.
 * Entry: nothing.
 * Exit: returns the object. */
/* @implements 0x00722D0C ff7 Object::MakeSnowboardPanel */
int Object::MakeSnowboardPanel(void)
{
    return (int)this;
}

/* WHAT IT DOES: Loads the letters, the frame, the background and the titles of the snowboard
 *      game.
 * HOW: The letters are loaded twice, once for the race and once for the menus, so that they can
 *      be drawn at different times. The eight pictures of the mountains are loaded only in the
 *      story. Three more lists have no picture and take flat colours.
 * Entry: nothing.
 * Exit: returns 1, or 0 when one of the pictures is missing; the lists without a picture are
 *        not checked. */
/* @implements 0x00722D1A ff7 Object::LoadSnowboardPanel */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
u8 Object::LoadSnowboardPanel(void)
{
    int theSlot;
    int index;
    int pictureFlags;
    int zero;
    int myOptions[28];
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    zero = 0;
    memset(myOptions, 0, 112);
    ((int *)this)[1] = this->LoadPanelPicture(12, 4, "cfont.tim", 128);
    ((int *)this)[2] = this->LoadPanelPicture(12, 4, "cfont.tim", 128);
    if (!((int *)this)[1]) {
        return 0;
    }
    if (!((int *)this)[2]) {
        return 0;
    }
    ((int *)this)[3] = this->LoadPanelPicture(12, 4, "waku.tim", 128);
    if (!((int *)this)[3]) {
        return 0;
    }
    if (snowboardInStory == 1) {
        pictureFlags = 0xc80;
        ((int *)this)[6] = this->LoadPanelPicture(12, 4, "bg0A.tim", pictureFlags);
        ((int *)this)[7] = this->LoadPanelPicture(12, 4, "bg0B.tim", pictureFlags);
        ((int *)this)[8] = this->LoadPanelPicture(12, 4, "bg0C.tim", pictureFlags);
        ((int *)this)[9] = this->LoadPanelPicture(12, 4, "bg0D.tim", pictureFlags);
        ((int *)this)[10] = this->LoadPanelPicture(12, 4, "bg0E.tim", pictureFlags);
        ((int *)this)[11] = this->LoadPanelPicture(12, 4, "bg0F.tim", pictureFlags);
        ((int *)this)[12] = this->LoadPanelPicture(12, 4, "bg0G.tim", pictureFlags);
        ((int *)this)[13] = this->LoadPanelPicture(12, 4, "bg0H.tim", pictureFlags);
        for (index = 0; index < 8; index++) {
            if (!((int *)this)[index + 6]) {
                return 0;
            }
        }
    } else {
        for (theSlot = 0; theSlot < 8; theSlot++) {
            ((int *)this)[theSlot + 6] = 0;
        }
    }
    ((int *)this)[5] = this->LoadPanelPicture(10, 4, 0, 0xc00);
    *(int *)this = this->LoadPanelPicture(8, 0, 0, 0x4800);
    ((int *)this)[4] = this->LoadPanelPicture(8, 0, 0, 0);
    ((int *)this)[14] = this->LoadPanelPicture(12, 4, (char *)titlePictureName, 0);
    ((int *)this)[15] = this->LoadPanelPicture(12, 0, (char *)boostPictureName, 0);
    timeResultList = (DrawingList *)this->LoadPanelPicture(12, 4, (char *)timeResultPictureName, 0);
    scoreResultList = (DrawingList *)this->LoadPanelPicture(12, 4, (char *)scoreResultPictureName, 0);
    if (!((int *)this)[14]) {
        return 0;
    }
    if (!((int *)this)[15]) {
        return 0;
    }
    if (!timeResultList) {
        return 0;
    }
    if (!scoreResultList) {
        return 0;
    }
    this->MeasurePanelScale();
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees all drawing lists of the panel of the snowboard game.
 * HOW: The pictures of the mountains exist only in the story.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072308C ff7 Object::FreeSnowboardPanel */
void Object::FreeSnowboardPanel(void)
{
    int index;

    FreeSprite((DrawingList *)((int *)this)[1]);
    FreeSprite((DrawingList *)((int *)this)[2]);
    FreeSprite((DrawingList *)((int *)this)[3]);
    FreeSprite((DrawingList *)((int *)this)[4]);
    FreeSprite((DrawingList *)((int *)this)[5]);
    FreeSprite((DrawingList *)*(int *)this);
    if (snowboardInStory == 1) {
        for (index = 0; index < 8; index++) {
            FreeSprite((DrawingList *)((int *)this)[index + 6]);
        }
    }
    FreeSprite((DrawingList *)((int *)this)[14]);
    FreeSprite((DrawingList *)((int *)this)[15]);
    FreeSprite(timeResultList);
    FreeSprite(scoreResultList);
}

/* WHAT IT DOES: Makes a drawing list for the panel of the snowboard game, with a picture when a
 *      name is given.
 * HOW: Takes the picture from the open archive number 10. Mode 4 mixes nothing with what lies
 *      behind; any other mode is set in the options once more. Sets a bit in the settings of
 *      the finished list.
 * Entry: the kind of primitive, the way of mixing, the name of the picture or 0, and more bits
 *        for loading.
 * Exit: returns the list, or 0. */
/* @implements 0x00723163 ff7 Object::LoadPanelPicture */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::LoadPanelPicture(int kind, int blendMode, char *fileName, int extraFlags)
{
    int optionsUsed[2];
    int convertsWord;
    int curUnused[6];
    void *folder;
    int spareUsed[7];
    int thisFromArchive;
    int archiveNumberKept;
    int thisNameRoutine;
    int notUsed[8];
    int imageFlagsWord;
    GraphicsState *graphics;
    int list;

    graphics = GetGraphicsState();
    list = 0;
    memset(optionsUsed, 0, 116);
    InitBlendLoadOptions(blendMode, (GraphicsLoadOptions *)optionsUsed);
    folder = GetSnowboardPath();
    if (blendMode != 4) {
        SetLoadBlendMode(blendMode, (GraphicsLoadOptions *)optionsUsed);
    }
    convertsWord = 0;
    thisFromArchive = 1;
    archiveNumberKept = 10;
    thisNameRoutine = 0;
    if (extraFlags) {
        imageFlagsWord |= extraFlags;
    }
    list = (int)CreateSprite(1, kind, (GraphicsLoadOptions *)optionsUsed, fileName, (SoftwareRenderer *)graphics->spriteKit);
    if (list) {
        *(int *)((char *)list + 52) |= 2;
    }
    return list;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Works out how the panel's 640 by 480 grid lies on the screen.
 * HOW: Keeps the corner of the picture and by how much a place has to be divided. The division
 *      is in whole numbers, so it fits only a picture of the full, the half or a like size.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00723226 ff7 Object::MeasurePanelScale */
void Object::MeasurePanelScale(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    panelLeft = graphics->viewportX;
    panelTop = graphics->viewportY;
    panelDivisorX = 640 / graphics->viewportWidth;
    panelDivisorY = 480 / graphics->viewportHeight;
}

/* WHAT IT DOES: Runs the clock of the race and draws the time and the speed.
 * HOW: The clock counts in thousandths of a second and stops at 99 minutes, 59 seconds and 999.
 *      The shown speed changes only every other frame. In the pause the last reading of the
 *      clock is moved on, so that the time of the pause does not count; in the story the text
 *      of the pause is drawn too.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00723280 ff7 Object::DrawRacePanel */
void Object::DrawRacePanel(void)
{
    if (snowboard->isMoving) {
        if (snowboard->isRacing) {
            snowboard->clockNow = timeGetTime();
            if (!snowboard->clockBefore) {
                snowboard->clockBefore = snowboard->clockNow;
            }
            snowboard->raceTime += snowboard->clockNow - snowboard->clockBefore;
            if (snowboard->raceTime > 0x5b8d7f) {
                snowboard->raceTime = 0x5b8d7f;
            }
            snowboard->clockBefore = snowboard->clockNow;
        }
        if (snowboard->frameNumber & 1) {
            snowboard->shownSpeed = snowboard->speed * 150 / 0x800;
        }
    }
    this->DrawRaceClock(snowboard->raceTime, 16, 48);
    this->DrawRiderSpeed(snowboard->shownSpeed, 519, 48);
    this->FlushRaceLists();
    if (snowboard->isPaused) {
        snowboard->clockBefore = timeGetTime();
        if (snowboardInStory == 1) {
            this->DrawStoryPause();
        }
    }
}

/* WHAT IT DOES: Draws the time of the race and, at the Gold Saucer, the best time below it.
 * HOW: The large digits are the letters from 16 on. At the Gold Saucer dashes stand in place of
 *      the time until a course is entered.
 * Entry: the time and the place on the screen.
 * Exit: nothing. */
/* @implements 0x007233C7 ff7 Object::DrawRaceClock */
void Object::DrawRaceClock(int time, s16 x, s16 y)
{
    int white;

    white = -1;
    if (snowboard->drawsFrame == 1) {
        this->SplitRaceTime((u32 *)&time, (RaceTimeDigits *)raceClockDigits);
        this->DrawPanelText(raceClockLabel, x, y, white, ((RaceClockPanel *)this)->raceLetters);
        if (snowboardInStory == 1 || snowboard->courseNumber) {
            this->WriteTimeDigits(raceClockText, (RaceTimeDigits *)raceClockDigits, 16);
            this->DrawPanelText(raceClockText, x + 72, y, white, ((RaceClockPanel *)this)->raceLetters);
        } else {
            this->DrawPanelText(raceClockDashes, x + 72, y, white, ((RaceClockPanel *)this)->raceLetters);
        }
        if (!snowboardInStory) {
            if (snowboard->courseNumber) {
                this->DrawBestTime((u32 *)((int)snowboard + snowboard->courseNumber * 4 + 16), x, y + 30);
            } else {
                this->DrawBestTime(0, x, y + 30);
            }
        }
    }
}

/* WHAT IT DOES: Draws the best time of a course below the clock.
 * HOW: The digits are written into the text itself. Without a best time it draws dashes.
 * Entry: the place of the best time, or 0, and the place on the screen.
 * Exit: nothing. */
/* @implements 0x007234F3 ff7 Object::DrawBestTime */
void Object::DrawBestTime(u32 *time, s16 x, s16 y)
{
    int white;

    white = -1;
    this->DrawPanelText("BEST", x, y, white, ((BestTimePanel *)this)->raceLetters);
    if (time && *time) {
        this->SplitRaceTime(time, (RaceTimeDigits *)bestTimeDigits);
        this->WriteTimeDigits("00'00\"000", (RaceTimeDigits *)bestTimeDigits, 48);
        this->DrawPanelText("00'00\"000", x + 72, y, white, ((BestTimePanel *)this)->raceLetters);
    } else {
        this->DrawPanelText(emptyTimeText, x + 72, y, white, ((BestTimePanel *)this)->raceLetters);
    }
}

/* WHAT IT DOES: Writes the digits of a time into a text.
 * HOW: Leaves the marks between them alone. In the story the last digit, the thousandths, is
 *      left out and the text ends there.
 * Entry: the text, the seven digits and the number of the letter that stands for 0.
 * Exit: nothing. */
/* @implements 0x007235AA ff7 Object::WriteTimeDigits */
void Object::WriteTimeDigits(char *text, RaceTimeDigits *digits, s8 zeroLetter)
{
    *(u8 *)text = digits->tenMinutes + zeroLetter;
    *(u8 *)(text + 1) = digits->minutes + zeroLetter;
    *(u8 *)(text + 3) = digits->tenSeconds + zeroLetter;
    *(u8 *)(text + 4) = digits->seconds + zeroLetter;
    *(u8 *)(text + 6) = digits->tenths + zeroLetter;
    *(u8 *)(text + 7) = digits->hundredths + zeroLetter;
    if (!snowboardInStory) {
        *(u8 *)(text + 8) = digits->thousandths + zeroLetter;
    } else {
        *(u8 *)(text + 8) = 0;
    }
}

/* WHAT IT DOES: Takes a time in thousandths of a second apart into seven digits.
 * HOW: Two digits for the minutes, two for the seconds and three for the rest.
 * Entry: the place of the time.
 * Exit: the digits are set. */
/* @implements 0x00723645 ff7 Object::SplitRaceTime */
void Object::SplitRaceTime(u32 *time, RaceTimeDigits *digits)
{
    u32 seconds;
    u32 rest;
    u32 theMinutes;

    theMinutes = *time / 0xea60;
    digits->tenMinutes = theMinutes / 10;
    digits->minutes = theMinutes - digits->tenMinutes * 10;
    seconds = (*time - theMinutes * 1000 * 60) / 1000;
    digits->tenSeconds = seconds / 10;
    digits->seconds = seconds - digits->tenSeconds * 10;
    rest = *time - theMinutes * 1000 * 60 - seconds * 1000;
    digits->tenths = rest / 100;
    digits->hundredths = (rest - digits->tenths * 100) / 10;
    digits->thousandths = rest - digits->tenths * 100 - digits->hundredths * 10;
}

/* WHAT IT DOES: Draws the speed of the rider with its sign and its unit.
 * HOW: Fills the digits into a ready text of eight letters; zeros in front stay blank.
 * Entry: the speed and the place of the right end of the text.
 * Exit: nothing. */
/* @implements 0x0072373D ff7 Object::DrawRiderSpeed */
void Object::DrawRiderSpeed(u16 speed, s16 x, s16 y)
{
    int tens;
    int myHundreds;
    int colour;
    int ones;
    int ownText[1];
    int textEnd;

    ownText[0] = speedTextStart;
    textEnd = speedTextEnd;
    colour = -1;
    myHundreds = speed / 100;
    tens = (speed - myHundreds * 100) / 10;
    ones = speed - myHundreds * 100 - tens * 10;
    if (snowboard->drawsFrame == 1) {
        if (myHundreds) {
            *(u8 *)((char *)ownText + 2) = myHundreds + 16;
        }
        if (myHundreds || tens) {
            *(u8 *)((char *)ownText + 3) = tens + 16;
        }
        *(u8 *)&textEnd = ones + 16;
        this->DrawPanelText((char *)ownText, x - 112, y, colour, ((RiderSpeedPanel *)this)->raceLetters);
    }
}

/* WHAT IT DOES: Draws what was gathered for the menus of the snowboard game.
 * HOW: Hands the work on to FlushMenuLists.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072380E ff7 Object::DrawSnowboardMenus */
void Object::DrawSnowboardMenus(void)
{
    this->FlushMenuLists();
}

/* WHAT IT DOES: Draws the sign of the pause in the story over a darkened picture.
 * HOW: The sign is one letter of the set, in a flashing grey. The black lies at half strength.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00723821 ff7 Object::DrawStoryPause */
void Object::DrawStoryPause(void)
{
    int colour;
    s16 text;

    text = storyPauseText;
    if (snowboard->drawsFrame == 1) {
        colour = this->GetFlashColour();
        this->DrawPanelText((char *)&text, 268, 229, colour, ((StoryPausePanel *)this)->menuLetters);
        this->DrawPanelBlackVeil(128);
        this->FlushMenuLists();
    }
}

/* WHAT IT DOES: Draws one of the menus of the snowboard game with its frame and its cursor.
 * HOW: A menu is an entry of 20 bytes: the place of its first line, the number of lines, the
 *      place and size of the frame and its texts. The lines are 32 apart; the chosen one and
 *      the cursor flash.
 * Entry: the number of the menu and of the chosen line.
 * Exit: nothing. */
/* @implements 0x00723888 ff7 Object::DrawPanelMenu */
void Object::DrawPanelMenu(s16 menuNumber, s16 cursor)
{
    int myFlash;
    int theLine;
    int y;
    int x;
    PanelMenu *menu;

    menu = (PanelMenu *)(menuNumber * 20 + (int)panelMenus);
    x = menu->textX;
    y = menu->textY;
    if (snowboard->drawsFrame == 1) {
        myFlash = this->GetFlashColour();
        for (theLine = 0; theLine < menu->lineCount; theLine++, y += 32) {
            this->DrawPanelText((char *)menu->lines[theLine], x, y, theLine == cursor ? myFlash : -1, ((PanelMenuPanel *)this)->menuLetters);
        }
        this->DrawPanelText(menuCursorText, x - 18, cursor * 32 + menu->textY, myFlash, ((PanelMenuPanel *)this)->menuLetters);
        this->DrawPanelFrame(menu->frameX, menu->frameY, menu->frameWidth, menu->frameHeight);
    }
}

/* WHAT IT DOES: Draws the menu of the pause: go on, try again or leave.
 * HOW: Asks DrawPanelMenu for menu 0.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x00723998 ff7 Object::DrawPauseMenu */
void Object::DrawPauseMenu(s16 cursor)
{
    this->DrawPanelMenu(0, cursor);
}

/* WHAT IT DOES: Draws the menu of the pause in a ride against the clock, which offers options
 *      too.
 * HOW: Asks DrawPanelMenu for menu 1.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x007239B4 ff7 Object::DrawTimeAttackPauseMenu */
void Object::DrawTimeAttackPauseMenu(s16 cursor)
{
    this->DrawPanelMenu(1, cursor);
}

/* WHAT IT DOES: Draws the menu of the options: the ghost or the look of the slope.
 * HOW: Asks DrawPanelMenu for menu 2.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x007239D0 ff7 Object::DrawOptionMenu */
void Object::DrawOptionMenu(s16 cursor)
{
    this->DrawPanelMenu(2, cursor);
}

/* WHAT IT DOES: Draws the menu that chooses the ghost.
 * HOW: Asks DrawPanelMenu for menu 3.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x007239EC ff7 Object::DrawGhostMenu */
void Object::DrawGhostMenu(s16 cursor)
{
    this->DrawPanelMenu(3, cursor);
}

/* WHAT IT DOES: Draws the menu that chooses snow or the checked slope.
 * HOW: Asks DrawPanelMenu for menu 4.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x00723A08 ff7 Object::DrawSurfaceMenu */
void Object::DrawSurfaceMenu(s16 cursor)
{
    this->DrawPanelMenu(4, cursor);
}

/* WHAT IT DOES: Draws the menu at the end of a ride: try again or leave.
 * HOW: Asks DrawPanelMenu for menu 5.
 * Entry: the number of the chosen line.
 * Exit: nothing. */
/* @implements 0x00723A24 ff7 Object::DrawEndMenu */
void Object::DrawEndMenu(s16 cursor)
{
    this->DrawPanelMenu(5, cursor);
}

/* WHAT IT DOES: Draws a frame with a dark field inside it.
 * HOW: The picture of the frame is stretched to the size. The field is black at half strength,
 *      4 smaller at the left and right and 2 at the top and bottom.
 * Entry: the place and the size on the 640 by 480 grid.
 * Exit: nothing. */
/* @implements 0x00723A40 ff7 Object::DrawPanelFrame */
void Object::DrawPanelFrame(int xArg, int yArg, int width, int height)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;
    u8 colourBuffer[4];

    ReserveSpritePrimitives(1, ((FramePanel *)this)->frameList);
    cornerA = ((FramePanel *)this)->frameList->currentVertices;
    cornerA->x = (float)(xArg / panelDivisorX) + (float)panelLeft;
    cornerA->y = (float)(yArg / panelDivisorY) + (float)panelTop;
    cornerA->z = 0;
    cornerA->rhw = 0x3f800000;
    cornerA->colour = -1;
    cornerA->specular = -0x1000000;
    cornerA->u = 0;
    cornerA->v = 0;
    bottomLeft = ((FramePanel *)this)->frameList->currentVertices + 1;
    bottomLeft->x = (float)(xArg / panelDivisorX) + (float)panelLeft;
    bottomLeft->y = (float)((yArg + height) / panelDivisorY) + (float)panelTop;
    bottomLeft->z = 0;
    bottomLeft->rhw = 0x3f800000;
    bottomLeft->colour = -1;
    bottomLeft->specular = -0x1000000;
    bottomLeft->u = 0;
    bottomLeft->v = 0x3f800000;
    theTopRight = ((FramePanel *)this)->frameList->currentVertices + 2;
    theTopRight->x = (float)((xArg + width) / panelDivisorX) + (float)panelLeft;
    theTopRight->y = (float)(yArg / panelDivisorY) + (float)panelTop;
    theTopRight->z = 0;
    theTopRight->rhw = 0x3f800000;
    theTopRight->colour = -1;
    theTopRight->specular = -0x1000000;
    theTopRight->u = 0x3f800000;
    theTopRight->v = 0;
    bottomRight = ((FramePanel *)this)->frameList->currentVertices + 3;
    bottomRight->x = (float)((xArg + width) / panelDivisorX) + (float)panelLeft;
    bottomRight->y = (float)((yArg + height) / panelDivisorY) + (float)panelTop;
    bottomRight->z = 0;
    bottomRight->rhw = 0x3f800000;
    bottomRight->colour = -1;
    bottomRight->specular = -0x1000000;
    bottomRight->u = 0x3f800000;
    bottomRight->v = 0x3f800000;
    colourBuffer[0] = 0;
    colourBuffer[1] = 0;
    colourBuffer[2] = 0;
    colourBuffer[3] = 127;
    this->DrawPanelSquare((int *)colourBuffer, xArg + 4, yArg + 2, width - 8, height - 4, ((FramePanel *)this)->shadeList);
}

/* WHAT IT DOES: Draws the sky behind the slope and, in the story, the mountains.
 * HOW: The tilt of the camera moves all up and down, its turn moves the mountains sideways. The
 *      mountains go once round in 1024 steps of 64 pixels to a tile, and tiles are drawn until
 *      the screen is filled. The sky is three bands of two colours at the Gold Saucer and the
 *      last two of them in the story. All places are on the PSX grid of 320 by 240 with the
 *      middle at 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00723CB0 ff7 Object::DrawSlopeBackground */
void Object::DrawSlopeBackground(void)
{
    int bandPlace;
    int bandCount;
    SkyBand *band;
    u8 textureX;
    s16 theQuarter;
    s16 tileX;
    int thisHorizon;
    int onePacketRoom[9];
    s16 turn;
    s16 theTilt;
    BackgroundPacket *oneTile;

    if (snowboard->drawsFrame == 1) {
        oneTile = (BackgroundPacket *)onePacketRoom;
        theTilt = (int)(slopeCameraAngles * 4096.0f / 6.28318530718);
        turn = (int)(slopeCameraAngleTurn * 4096.0f / 6.28318530718);
        tileX = theTilt;
        if (tileX >= 0x800) {
            tileX |= 0xf000;
        }
        thisHorizon = -(tileX >> 2) - 64;
        if (snowboardInStory == 1) {
            tileX = 0x400 - (turn >> 2) & 0x3ff;
            textureX = tileX & 0xc0;
            theQuarter = tileX >> 8;
            tileX = -((tileX & 0x3f) + 160);
            while (1) {
                oneTile->firstColour = 0x65000000;
                oneTile->firstPlace = thisHorizon << 16 | *(int *)&tileX & 0xffff;
                oneTile->secondColour = textureX;
                oneTile->secondPlace = 0x800040;
                this->DrawMountainTile((MountainTile *)oneTile, theQuarter);
                tileX += 64;
                if (tileX >= 160) {
                    break;
                }
                textureX += 64;
                if (!textureX) {
                    theQuarter = theQuarter + 1 & 3;
                }
            }
        }
        thisHorizon += 96;
        if (!snowboardInStory) {
            bandCount = 3;
            band = (SkyBand *)saucerSkyBands;
        } else {
            bandCount = 2;
            band = (SkyBand *)storySkyBands;
        }
        for (; bandCount--; band++) {
            oneTile->secondColour = band->topColour;
            oneTile->firstColour = oneTile->secondColour;
            oneTile->fourthColour = band->bottomColour;
            oneTile->thirdColour = oneTile->fourthColour;
            bandPlace = thisHorizon + band->top << 16;
            oneTile->firstPlace = bandPlace | 0xff60;
            oneTile->secondPlace = bandPlace | 0xa0;
            bandPlace += band->height << 16;
            oneTile->thirdPlace = bandPlace | 0xff60;
            oneTile->fourthPlace = bandPlace | 0xa0;
            this->DrawSkyBand((SkyBandPacket *)oneTile);
        }
        this->FlushBackgroundLists();
    }
}

/* WHAT IT DOES: Lays white over the whole screen.
 * HOW: Draws a square of the full size with the given strength.
 * Entry: the strength, 0 to 255.
 * Exit: nothing. */
/* @implements 0x00723F13 ff7 Object::DrawPanelWhiteVeil */
void Object::DrawPanelWhiteVeil(u8 strength)
{
    u8 colour[4];

    colour[0] = 255;
    colour[1] = 255;
    colour[2] = 255;
    colour[3] = strength;
    this->DrawPanelSquare((int *)colour, 0, 0, 640, 480, (DrawingList *)*(int *)this);
}

/* WHAT IT DOES: Lays black over the whole screen.
 * HOW: Draws a square of the full size with the given strength.
 * Entry: the strength, 0 to 255.
 * Exit: nothing. */
/* @implements 0x00723F54 ff7 Object::DrawPanelBlackVeil */
void Object::DrawPanelBlackVeil(u8 strength)
{
    u8 colour[4];

    colour[0] = 0;
    colour[1] = 0;
    colour[2] = 0;
    colour[3] = strength;
    this->DrawPanelSquare((int *)colour, 0, 0, 640, 480, (DrawingList *)*(int *)this);
}

/* WHAT IT DOES: Fills the whole screen with one colour.
 * HOW: Sets the upper byte of the colour to 255 so that nothing shines through.
 * Entry: the colour.
 * Exit: nothing. */
/* @implements 0x00723F95 ff7 Object::FillPanelScreen */
void Object::FillPanelScreen(int colour)
{
    int solidColour[1];

    solidColour[0] = colour;
    *(u8 *)((char *)solidColour + 3) = 255;
    this->DrawPanelSquare(solidColour, 0, 0, 640, 480, (DrawingList *)*(int *)this);
}

/* WHAT IT DOES: Adds a square in one colour to a drawing list of the panel.
 * HOW: Writes four corners at the front of the picture, the left ones first. Draws nothing in
 *      the steps that only catch up with the clock.
 * Entry: the colour, the place and the size on the 640 by 480 grid, and the list.
 * Exit: nothing. */
/* @implements 0x00723FCE ff7 Object::DrawPanelSquare */
void Object::DrawPanelSquare(int *colourArg, int xArg, int yArg, int width, int height, DrawingList *list)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;

    if (snowboard->drawsFrame == 1) {
        ReserveSpritePrimitives(1, list);
        cornerA = list->currentVertices;
        cornerA->x = (float)(xArg / panelDivisorX) + (float)panelLeft;
        cornerA->y = (float)(yArg / panelDivisorY) + (float)panelTop;
        cornerA->z = 0;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = *colourArg;
        cornerA->specular = -0x1000000;
        cornerA->u = 0;
        cornerA->v = 0;
        bottomLeft = list->currentVertices + 1;
        bottomLeft->x = (float)(xArg / panelDivisorX) + (float)panelLeft;
        bottomLeft->y = (float)((yArg + height) / panelDivisorY) + (float)panelTop;
        bottomLeft->z = 0;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = *colourArg;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = 0;
        bottomLeft->v = 0x3f800000;
        theTopRight = list->currentVertices + 2;
        theTopRight->x = (float)((xArg + width) / panelDivisorX) + (float)panelLeft;
        theTopRight->y = (float)(yArg / panelDivisorY) + (float)panelTop;
        theTopRight->z = 0;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = *colourArg;
        theTopRight->specular = -0x1000000;
        theTopRight->u = 0x3f800000;
        theTopRight->v = 0;
        bottomRight = list->currentVertices + 3;
        bottomRight->x = (float)((xArg + width) / panelDivisorX) + (float)panelLeft;
        bottomRight->y = (float)((yArg + height) / panelDivisorY) + (float)panelTop;
        bottomRight->z = 0;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = *colourArg;
        bottomRight->specular = -0x1000000;
        bottomRight->u = 0x3f800000;
        bottomRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws one tile of the mountains behind the story's slope.
 * HOW: There are two pictures of 128 pixels for each quarter of the way round, and a tile is
 *      one half of a picture. The place is doubled from the PSX grid; the depth lies just
 *      before the far end.
 * Entry: the tile and the quarter from 0 to 3.
 * Exit: nothing. */
/* @implements 0x00724206 ff7 Object::DrawMountainTile */
void Object::DrawMountainTile(MountainTile *tile, int quarter)
{
    ScreenVertex *bottomRight;
    ScreenVertex *cornerCPointer;
    ScreenVertex *oneBottomLeft;
    ScreenVertex *topLeft;
    HalfPictureCorners *halfPicture;
    int theHeight;
    int tileY;
    int tileX;
    int halfVal;
    int whiteNow;
    int picture;
    int width;

    halfPicture = (HalfPictureCorners *)leftHalfCorners;
    whiteNow = -1;
    picture = tile->textureX / 128 + quarter * 2;
    halfVal = tile->textureX / 64;
    if (halfVal & 1) {
        halfPicture = (HalfPictureCorners *)rightHalfCorners;
    }
    ReserveSpritePrimitives(1, (DrawingList *)((int *)this)[picture + 6]);
    tileX = tile->x * 2 + 320;
    tileY = tile->y * 2 + 240;
    width = tile->width * 2;
    theHeight = tile->height * 2;
    topLeft = (ScreenVertex *)*(int *)((char *)((int *)this)[picture + 6] + 112);
    topLeft->x = (float)(tileX / panelDivisorX) + (float)panelLeft;
    topLeft->y = (float)(tileY / panelDivisorY) + (float)panelTop;
    topLeft->z = 0x3f7ff972;
    topLeft->rhw = 0x3f800000;
    topLeft->colour = whiteNow;
    topLeft->specular = -0x1000000;
    topLeft->u = halfPicture->topLeftU;
    topLeft->v = halfPicture->topLeftV;
    oneBottomLeft = (ScreenVertex *)(*(int *)((char *)((int *)this)[picture + 6] + 112) + 32);
    oneBottomLeft->x = (float)(tileX / panelDivisorX) + (float)panelLeft;
    oneBottomLeft->y = (float)((tileY + theHeight) / panelDivisorY) + (float)panelTop;
    oneBottomLeft->z = 0x3f7ff972;
    oneBottomLeft->rhw = 0x3f800000;
    oneBottomLeft->colour = whiteNow;
    oneBottomLeft->specular = -0x1000000;
    oneBottomLeft->u = halfPicture->bottomLeftU;
    oneBottomLeft->v = halfPicture->bottomLeftV;
    cornerCPointer = (ScreenVertex *)(*(int *)((char *)((int *)this)[picture + 6] + 112) + 64);
    cornerCPointer->x = (float)((tileX + width) / panelDivisorX) + (float)panelLeft;
    cornerCPointer->y = (float)(tileY / panelDivisorY) + (float)panelTop;
    cornerCPointer->z = 0x3f7ff972;
    cornerCPointer->rhw = 0x3f800000;
    cornerCPointer->colour = whiteNow;
    cornerCPointer->specular = -0x1000000;
    cornerCPointer->u = halfPicture->topRightU;
    cornerCPointer->v = halfPicture->topRightV;
    bottomRight = (ScreenVertex *)(*(int *)((char *)((int *)this)[picture + 6] + 112) + 96);
    bottomRight->x = (float)((tileX + width) / panelDivisorX) + (float)panelLeft;
    bottomRight->y = (float)((tileY + theHeight) / panelDivisorY) + (float)panelTop;
    bottomRight->z = 0x3f7ff972;
    bottomRight->rhw = 0x3f800000;
    bottomRight->colour = whiteNow;
    bottomRight->specular = -0x1000000;
    bottomRight->u = halfPicture->bottomRightU;
    bottomRight->v = halfPicture->bottomRightV;
}

/* WHAT IT DOES: Draws one band of the sky that runs from one colour to another.
 * HOW: The band always goes over the whole width; only the heights and the colours are read. It
 *      lies behind the mountains, right before the far end.
 * Entry: the band with a colour and a place for each of four corners.
 * Exit: nothing. */
/* @implements 0x007244DF ff7 Object::DrawSkyBand */
void Object::DrawSkyBand(SkyBandPacket *band)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;

    ReserveSpritePrimitives(1, ((SkyPanel *)this)->skyList);
    cornerA = ((SkyPanel *)this)->skyList->currentVertices;
    cornerA->x = (float)panelLeft + 0.0f;
    cornerA->y = (float)((band->topLeftY * 2 + 240) / panelDivisorY) + (float)panelTop;
    cornerA->z = 0x3f7fff58;
    cornerA->rhw = 0x3f800000;
    cornerA->colour = band->topLeftRed << 16 | ~0xffffff | band->topLeftGreen * 256 | band->topLeftBlue;
    cornerA->specular = -0x1000000;
    cornerA->u = 0;
    cornerA->v = 0;
    bottomLeft = ((SkyPanel *)this)->skyList->currentVertices + 1;
    bottomLeft->x = (float)panelLeft + 0.0f;
    bottomLeft->y = (float)((band->bottomLeftY * 2 + 240) / panelDivisorY) + (float)panelTop;
    bottomLeft->z = 0x3f7fff58;
    bottomLeft->rhw = 0x3f800000;
    bottomLeft->colour = band->bottomLeftRed << 16 | ~0xffffff | band->bottomLeftGreen * 256 | band->bottomLeftBlue;
    bottomLeft->specular = -0x1000000;
    bottomLeft->u = 0;
    bottomLeft->v = 0;
    theTopRight = ((SkyPanel *)this)->skyList->currentVertices + 2;
    theTopRight->x = (float)(640 / panelDivisorX) + (float)panelLeft;
    theTopRight->y = (float)((band->topRightY * 2 + 240) / panelDivisorY) + (float)panelTop;
    theTopRight->z = 0x3f7fff58;
    theTopRight->rhw = 0x3f800000;
    theTopRight->colour = band->topRightRed << 16 | ~0xffffff | band->topRightGreen * 256 | band->topRightBlue;
    theTopRight->specular = -0x1000000;
    theTopRight->u = 0;
    theTopRight->v = 0;
    bottomRight = ((SkyPanel *)this)->skyList->currentVertices + 3;
    bottomRight->x = (float)(640 / panelDivisorX) + (float)panelLeft;
    bottomRight->y = (float)((band->bottomRightY * 2 + 240) / panelDivisorY) + (float)panelTop;
    bottomRight->z = 0x3f7fff58;
    bottomRight->rhw = 0x3f800000;
    bottomRight->colour = band->bottomRightRed << 16 | ~0xffffff | band->bottomRightGreen * 256 | band->bottomRightBlue;
    bottomRight->specular = -0x1000000;
    bottomRight->u = 0;
    bottomRight->v = 0;
}

/* WHAT IT DOES: Gives a grey that swells and fades.
 * HOW: Runs from 143 to 255 and back in 16 frames.
 * Entry: nothing.
 * Exit: returns the colour. */
/* @implements 0x007247AC ff7 Object::GetFlashColour */
int Object::GetFlashColour(void)
{
    int grey;

    grey = snowboard->frameNumber & 0xf;
    if (grey >= 8) {
        grey = 15 - grey;
    }
    grey = grey * 16 + 143;
    return grey << 16 | ~0xffffff | grey * 256 | grey;
}

/* WHAT IT DOES: Sends the texts, the titles and the veil of the race to the screen.
 * HOW: Render feature 2 is off meanwhile. The pictures without mixing come first; the title for
 *      more speed and the veil are drawn in pass 1. Each list is marked as empty after it is
 *      drawn.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007247FF ff7 Object::FlushRaceLists */
void Object::FlushRaceLists(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks(((RaceListsPanel *)this)->raceLetters, graphics);
    ForgetSpriteBlocks(((RaceListsPanel *)this)->raceLetters);
    DrawSpriteBlocks(timeResultList, graphics);
    ForgetSpriteBlocks(timeResultList);
    DrawSpriteBlocks(scoreResultList, graphics);
    ForgetSpriteBlocks(scoreResultList);
    DrawSpriteBlocks(((RaceListsPanel *)this)->titleList, graphics);
    ForgetSpriteBlocks(((RaceListsPanel *)this)->titleList);
    StartDrawPass(1, graphics);
    DrawSpriteBlocks(((RaceListsPanel *)this)->boostTitleList, graphics);
    ForgetSpriteBlocks(((RaceListsPanel *)this)->boostTitleList);
    DrawSpriteBlocks(((RaceListsPanel *)this)->veilList, graphics);
    ForgetSpriteBlocks(((RaceListsPanel *)this)->veilList);
    StartDrawPass(0, graphics);
    SetRenderFeature(2, 1, graphics);
}

/* WHAT IT DOES: Sends the sky and the mountains to the screen.
 * HOW: Render feature 2 is off meanwhile, so that everything after it lies in front.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072491A ff7 Object::FlushBackgroundLists */
void Object::FlushBackgroundLists(void)
{
    int index;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    SetRenderFeature(2, 0, graphics);
    DrawSpriteBlocks((DrawingList *)((int *)this)[5], graphics);
    ForgetSpriteBlocks((DrawingList *)((int *)this)[5]);
    if (snowboardInStory == 1) {
        for (index = 0; index < 8; index++) {
            DrawSpriteBlocks((DrawingList *)((int *)this)[index + 6], graphics);
            ForgetSpriteBlocks((DrawingList *)((int *)this)[index + 6]);
        }
    }
    SetRenderFeature(2, 1, graphics);
}

/* WHAT IT DOES: Sends the menus of the snowboard game to the screen.
 * HOW: First the dark field in pass 1, then the frame and the letters. At the Gold Saucer the
 *      field is that of the frame, in the story it is the veil over the whole screen.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007249BE ff7 Object::FlushMenuLists */
void Object::FlushMenuLists(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    SetRenderFeature(2, 0, graphics);
    StartDrawPass(1, graphics);
    if (!snowboardInStory) {
        DrawSpriteBlocks(((MenuListsPanel *)this)->shadeList, graphics);
        ForgetSpriteBlocks(((MenuListsPanel *)this)->shadeList);
    } else {
        DrawSpriteBlocks(((MenuListsPanel *)this)->veilList, graphics);
        ForgetSpriteBlocks(((MenuListsPanel *)this)->veilList);
    }
    StartDrawPass(0, graphics);
    DrawSpriteBlocks(((MenuListsPanel *)this)->frameList, graphics);
    ForgetSpriteBlocks(((MenuListsPanel *)this)->frameList);
    DrawSpriteBlocks(((MenuListsPanel *)this)->menuLetters, graphics);
    ForgetSpriteBlocks(((MenuListsPanel *)this)->menuLetters);
    SetRenderFeature(2, 1, graphics);
}

/* WHAT IT DOES: Draws the picture that shows when the rider has caught the balloon for more
 *      speed.
 * HOW: It flashes and lets a little of the slope shine through. It takes the upper left part of
 *      the second title picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00724AA0 ff7 Object::DrawBoostTitle */
void Object::DrawBoostTitle(void)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;
    int colourVar;

    if (snowboard->drawsFrame == 1) {
        colourVar = this->GetFlashColour() & ~0x2f000000;
        ReserveSpritePrimitives(1, ((BoostTitlePanel *)this)->boostTitleList);
        cornerA = ((BoostTitlePanel *)this)->boostTitleList->currentVertices;
        cornerA->x = (float)(140 / panelDivisorX) + (float)panelLeft;
        cornerA->y = (float)(124 / panelDivisorY) + (float)panelTop;
        cornerA->z = 0;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = colourVar;
        cornerA->specular = -0x1000000;
        cornerA->u = 0;
        cornerA->v = 0;
        bottomLeft = ((BoostTitlePanel *)this)->boostTitleList->currentVertices + 1;
        bottomLeft->x = (float)(140 / panelDivisorX) + (float)panelLeft;
        bottomLeft->y = (float)(196 / panelDivisorY) + (float)panelTop;
        bottomLeft->z = 0;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = colourVar;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = 0;
        bottomLeft->v = 0x3f100000;
        theTopRight = ((BoostTitlePanel *)this)->boostTitleList->currentVertices + 2;
        theTopRight->x = (float)(500 / panelDivisorX) + (float)panelLeft;
        theTopRight->y = (float)(124 / panelDivisorY) + (float)panelTop;
        theTopRight->z = 0;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = colourVar;
        theTopRight->specular = -0x1000000;
        theTopRight->u = 0x3f340000;
        theTopRight->v = 0;
        bottomRight = ((BoostTitlePanel *)this)->boostTitleList->currentVertices + 3;
        bottomRight->x = (float)(500 / panelDivisorX) + (float)panelLeft;
        bottomRight->y = (float)(196 / panelDivisorY) + (float)panelTop;
        bottomRight->z = 0;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = colourVar;
        bottomRight->specular = -0x1000000;
        bottomRight->u = 0x3f340000;
        bottomRight->v = 0x3f100000;
    }
}

/* WHAT IT DOES: Draws the picture that shows when a ride against the clock has beaten the best
 *      time.
 * HOW: It flashes like the other titles and takes the lower part of the first title picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00724CF1 ff7 Object::DrawNewRecordTitle */
void Object::DrawNewRecordTitle(void)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;
    int colourVar;

    if (snowboard->drawsFrame == 1) {
        colourVar = this->GetFlashColour() & ~0x2f000000;
        ReserveSpritePrimitives(1, ((NewRecordPanel *)this)->titleList);
        cornerA = ((NewRecordPanel *)this)->titleList->currentVertices;
        cornerA->x = (float)(90 / panelDivisorX) + (float)panelLeft;
        cornerA->y = (float)(134 / panelDivisorY) + (float)panelTop;
        cornerA->z = 0;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = colourVar;
        cornerA->specular = -0x1000000;
        cornerA->u = 0;
        cornerA->v = 0x3eca5295;
        bottomLeft = ((NewRecordPanel *)this)->titleList->currentVertices + 1;
        bottomLeft->x = (float)(90 / panelDivisorX) + (float)panelLeft;
        bottomLeft->y = (float)(284 / panelDivisorY) + (float)panelTop;
        bottomLeft->z = 0;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = colourVar;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = 0;
        bottomLeft->v = 0x3f800000;
        theTopRight = ((NewRecordPanel *)this)->titleList->currentVertices + 2;
        theTopRight->x = (float)(550 / panelDivisorX) + (float)panelLeft;
        theTopRight->y = (float)(134 / panelDivisorY) + (float)panelTop;
        theTopRight->z = 0;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = colourVar;
        theTopRight->specular = -0x1000000;
        theTopRight->u = 0x3f800000;
        theTopRight->v = 0x3eca5295;
        bottomRight = ((NewRecordPanel *)this)->titleList->currentVertices + 3;
        bottomRight->x = (float)(550 / panelDivisorX) + (float)panelLeft;
        bottomRight->y = (float)(284 / panelDivisorY) + (float)panelTop;
        bottomRight->z = 0;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = colourVar;
        bottomRight->specular = -0x1000000;
        bottomRight->u = 0x3f800000;
        bottomRight->v = 0x3f800000;
    }
}

/* WHAT IT DOES: Draws the picture that shows when the ride against the clock begins.
 * HOW: It flashes like the other titles and takes the upper part of the first title picture.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00724F42 ff7 Object::DrawTimeAttackTitle */
void Object::DrawTimeAttackTitle(void)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;
    int colourVar;

    if (snowboard->drawsFrame == 1) {
        colourVar = this->GetFlashColour() & ~0x2f000000;
        ReserveSpritePrimitives(1, ((TimeAttackPanel *)this)->titleList);
        cornerA = ((TimeAttackPanel *)this)->titleList->currentVertices;
        cornerA->x = (float)(132 / panelDivisorX) + (float)panelLeft;
        cornerA->y = (float)(128 / panelDivisorY) + (float)panelTop;
        cornerA->z = 0;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = colourVar;
        cornerA->specular = -0x1000000;
        cornerA->u = 0;
        cornerA->v = 0;
        bottomLeft = ((TimeAttackPanel *)this)->titleList->currentVertices + 1;
        bottomLeft->x = (float)(132 / panelDivisorX) + (float)panelLeft;
        bottomLeft->y = (float)(226 / panelDivisorY) + (float)panelTop;
        bottomLeft->z = 0;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = colourVar;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = 0;
        bottomLeft->v = 0x3eca5295;
        theTopRight = ((TimeAttackPanel *)this)->titleList->currentVertices + 2;
        theTopRight->x = (float)(508 / panelDivisorX) + (float)panelLeft;
        theTopRight->y = (float)(128 / panelDivisorY) + (float)panelTop;
        theTopRight->z = 0;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = colourVar;
        theTopRight->specular = -0x1000000;
        theTopRight->u = 0x3f51408e;
        theTopRight->v = 0;
        bottomRight = ((TimeAttackPanel *)this)->titleList->currentVertices + 3;
        bottomRight->x = (float)(508 / panelDivisorX) + (float)panelLeft;
        bottomRight->y = (float)(226 / panelDivisorY) + (float)panelTop;
        bottomRight->z = 0;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = colourVar;
        bottomRight->specular = -0x1000000;
        bottomRight->u = 0x3f51408e;
        bottomRight->v = 0x3eca5295;
    }
}

/* WHAT IT DOES: Draws the picture that goes with the result of a ride.
 * HOW: A table of twelve entries gives the place, the size, the part of the picture and the
 *      drawing list. Pictures 0 to 7 belong to a ride against the clock, 8 to 11 to a score.
 * Entry: the number of the picture; 12 and above draw nothing.
 * Exit: nothing. */
/* @implements 0x00725193 ff7 Object::DrawResultPicture */
void Object::DrawResultPicture(int pictureNumber)
{
    ScreenVertex *bottomRight;
    ScreenVertex *theTopRight;
    ScreenVertex *bottomLeft;
    ScreenVertex *cornerA;
    ResultPicture *thisEntry;
    int white;

    white = -1;
    if (snowboard->drawsFrame == 1 && pictureNumber < 12) {
        thisEntry = (ResultPicture *)(pictureNumber * 36 + (int)resultPictures);
        ReserveSpritePrimitives(1, (DrawingList *)*thisEntry->listPointer);
        cornerA = (ScreenVertex *)*(int *)((char *)*thisEntry->listPointer + 112);
        cornerA->x = (float)(thisEntry->x / panelDivisorX) + (float)panelLeft;
        cornerA->y = (float)(thisEntry->y / panelDivisorY) + (float)panelTop;
        cornerA->z = 0;
        cornerA->rhw = 0x3f800000;
        cornerA->colour = white;
        cornerA->specular = -0x1000000;
        cornerA->u = thisEntry->leftU;
        cornerA->v = thisEntry->topV;
        bottomLeft = (ScreenVertex *)(*(int *)((char *)*thisEntry->listPointer + 112) + 32);
        bottomLeft->x = (float)(thisEntry->x / panelDivisorX) + (float)panelLeft;
        bottomLeft->y = (float)((thisEntry->y + thisEntry->height) / panelDivisorY) + (float)panelTop;
        bottomLeft->z = 0;
        bottomLeft->rhw = 0x3f800000;
        bottomLeft->colour = white;
        bottomLeft->specular = -0x1000000;
        bottomLeft->u = thisEntry->leftU;
        bottomLeft->v = thisEntry->bottomV;
        theTopRight = (ScreenVertex *)(*(int *)((char *)*thisEntry->listPointer + 112) + 64);
        theTopRight->x = (float)((thisEntry->x + thisEntry->width) / panelDivisorX) + (float)panelLeft;
        theTopRight->y = (float)(thisEntry->y / panelDivisorY) + (float)panelTop;
        theTopRight->z = 0;
        theTopRight->rhw = 0x3f800000;
        theTopRight->colour = white;
        theTopRight->specular = -0x1000000;
        theTopRight->u = thisEntry->rightU;
        theTopRight->v = thisEntry->topV;
        bottomRight = (ScreenVertex *)(*(int *)((char *)*thisEntry->listPointer + 112) + 96);
        bottomRight->x = (float)((thisEntry->x + thisEntry->width) / panelDivisorX) + (float)panelLeft;
        bottomRight->y = (float)((thisEntry->y + thisEntry->height) / panelDivisorY) + (float)panelTop;
        bottomRight->z = 0;
        bottomRight->rhw = 0x3f800000;
        bottomRight->colour = white;
        bottomRight->specular = -0x1000000;
        bottomRight->u = thisEntry->rightU;
        bottomRight->v = thisEntry->bottomV;
    }
}

/* WHAT IT DOES: Draws the panel with the points for technique, time and balloons, the sum and
 *      the best score.
 * HOW: The frame grows from its middle over 16 frames; then a line more shows every 16 frames.
 *      The line of the sum flashes.
 * Entry: the work area, which holds the counters, and the frames since the panel began to open.
 * Exit: nothing. */
/* @implements 0x0072542C ff7 Object::DrawScorePanel */
void Object::DrawScorePanel(EffectScratchWork *work, int frames)
{
    int growth;
    int flash;

    if (snowboard->drawsFrame == 1) {
        growth = frames * 16;
        if (growth > 256) {
            growth = 256;
        }
        if (growth) {
            this->DrawPanelFrame(320 - (growth >> 4) * 11, 200 - (growth >> 4) * 6, (growth >> 4) * 22, (growth >> 4) * 12);
        }
        if (frames >= 16) {
            work->x = (frames - 16 >> 4) + 1;
            if (work->x > 5) {
                work->x = 5;
            }
            for (work->y = 0; work->y < work->x; work->y++) {
                switch (work->y) {
                case 0:
                    this->DrawPanelText((char *)scoreLabels[work->y], 170, 124, -1, ((ScorePanel *)this)->menuLetters);
                    this->DrawPoints(snowboard->techniquePoints, 344, 124, -1);
                    this->DrawPanelText((char *)scoreUnits[work->y], 360, 124, -1, ((ScorePanel *)this)->menuLetters);
                    break;
                case 1:
                    this->DrawPanelText((char *)scoreLabels[work->y], 170, 154, -1, ((ScorePanel *)this)->menuLetters);
                    this->DrawPoints(snowboard->timePoints, 344, 154, -1);
                    this->DrawPanelText((char *)scoreUnits[work->y], 360, 154, -1, ((ScorePanel *)this)->menuLetters);
                    break;
                case 2:
                    this->DrawPanelText((char *)scoreLabels[work->y], 170, 184, -1, ((ScorePanel *)this)->menuLetters);
                    this->DrawPoints(snowboard->countedBalloonPoints, 344, 184, -1);
                    this->DrawPanelText((char *)scoreUnits[work->y], 360, 184, -1, ((ScorePanel *)this)->menuLetters);
                    break;
                case 3:
                    flash = this->GetFlashColour();
                    this->DrawPanelText((char *)scoreLabels[work->y], 170, 224, flash, ((ScorePanel *)this)->menuLetters);
                    this->DrawPoints(snowboard->totalScore, 344, 224, flash);
                    this->DrawPanelText((char *)scoreUnits[work->y], 360, 224, flash, ((ScorePanel *)this)->menuLetters);
                    break;
                case 4:
                    this->DrawPanelText((char *)scoreLabels[work->y], 170, 254, -1, ((ScorePanel *)this)->menuLetters);
                    this->DrawPoints(*(u8 *)((char *)snowboard + snowboard->courseNumber + 31), 344, 254, -1);
                    this->DrawPanelText((char *)scoreUnits[work->y], 360, 254, -1, ((ScorePanel *)this)->menuLetters);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws a number of up to three digits.
 * HOW: Zeros in front stay blank; the number ends at the given place.
 * Entry: the number, the place of its right end and the colour.
 * Exit: nothing. */
/* @implements 0x0072578E ff7 Object::DrawPoints */
void Object::DrawPoints(u16 points, s16 x, s16 y, int colour)
{
    int tens;
    int myHundreds;
    int ones;
    int theText[1];

    theText[0] = blankPointsText;
    myHundreds = points / 100;
    tens = (points - myHundreds * 100) / 10;
    ones = points - myHundreds * 100 - tens * 10;
    if (myHundreds) {
        *(u8 *)theText = myHundreds + 48;
    }
    if (myHundreds || tens) {
        *(u8 *)((char *)theText + 1) = tens + 48;
    }
    *(u8 *)((char *)theText + 2) = ones + 48;
    this->DrawPanelText((char *)theText, x - 28, y, colour, ((PointsPanel *)this)->menuLetters);
}

/* WHAT IT DOES: Draws the panel with the five best times of a course.
 * HOW: The frame grows from its middle over 16 frames; then a line more shows every 4 frames.
 *      The letter of the course is written into the headline. The time that has just been put
 *      in flashes.
 * Entry: the course from 0 to 2, the place of the new time in the list, 5 for none, and the
 *        frames since the panel began to open.
 * Exit: nothing. */
/* @implements 0x00725840 ff7 Object::DrawRecordPanel */
void Object::DrawRecordPanel(int course, int rank, int frames)
{
    int theLine;
    int growthHere;
    int curLineCount;
    int firstColour;
    int secondColour;
    int thirdColourHeld;
    int fourthColour;
    int fifthColour;

    firstColour = -1;
    secondColour = -1;
    thirdColourHeld = -1;
    fourthColour = -1;
    fifthColour = -1;
    if (snowboard->drawsFrame == 1) {
        growthHere = frames * 16;
        if (growthHere > 256) {
            growthHere = 256;
        }
        if (growthHere) {
            this->DrawPanelFrame(320 - (growthHere >> 4) * 8, 200 - (growthHere >> 4) * 6, (growthHere >> 4) * 16, (growthHere >> 4) * 12);
        }
        curLineCount = frames - 16 >> 2;
        if (curLineCount > 5) {
            curLineCount = 5;
        }
        if (curLineCount > 0) {
            recordCourseLetter = course + 65;
            this->DrawPanelText("COURSE A RECORD", 216, 120, -1, ((RecordPanel *)this)->menuLetters);
            if (rank <= 4) {
                *(int *)((char *)&firstColour + rank * 4) = this->GetFlashColour();
            }
            for (theLine = 0; theLine < curLineCount; theLine++) {
                switch (theLine) {
                case 0:
                    this->DrawPanelText((char *)rankLabels[theLine], 220, 150, firstColour, ((RecordPanel *)this)->menuLetters);
                    this->DrawListedTime((u32 *)((int)snowboard + course * 20 + 36), 284, 150, firstColour);
                    break;
                case 1:
                    this->DrawPanelText((char *)rankLabels[theLine], 220, 178, secondColour, ((RecordPanel *)this)->menuLetters);
                    this->DrawListedTime((u32 *)((int)snowboard + course * 20 + 40), 284, 178, secondColour);
                    break;
                case 2:
                    this->DrawPanelText((char *)rankLabels[theLine], 220, 206, thirdColourHeld, ((RecordPanel *)this)->menuLetters);
                    this->DrawListedTime((u32 *)((int)snowboard + course * 20 + 44), 284, 206, thirdColourHeld);
                    break;
                case 3:
                    this->DrawPanelText((char *)rankLabels[theLine], 220, 234, fourthColour, ((RecordPanel *)this)->menuLetters);
                    this->DrawListedTime((u32 *)((int)snowboard + course * 20 + 48), 284, 234, fourthColour);
                    break;
                case 4:
                    this->DrawPanelText((char *)rankLabels[theLine], 220, 262, fifthColour, ((RecordPanel *)this)->menuLetters);
                    this->DrawListedTime((u32 *)((int)snowboard + course * 20 + 52), 284, 262, fifthColour);
                }
            }
        }
    }
}

/* WHAT IT DOES: Draws one time of the list of best times.
 * HOW: An empty entry is drawn as dashes.
 * Entry: the place of the time, the place on the screen and the colour.
 * Exit: nothing. */
/* @implements 0x00725B2E ff7 Object::DrawListedTime */
void Object::DrawListedTime(u32 *time, s16 x, s16 y, int colour)
{
    int digitRoom[7];
    RaceTimeDigits *digits;

    digits = (RaceTimeDigits *)digitRoom;
    this->SplitRaceTime(time, digits);
    if (*time) {
        this->WriteTimeDigits("00'00\"000", digits, 48);
        this->DrawPanelText("00'00\"000", x, y, colour, ((ListedTimePanel *)this)->menuLetters);
    } else {
        this->DrawPanelText(emptyTimeText, x, y, colour, ((ListedTimePanel *)this)->menuLetters);
    }
}

/* WHAT IT DOES: Draws a line of text on the screen.
 * HOW: Every letter takes 8 bytes of the table of letters: its place in the picture and its
 *      size. A blank is 14 wide, and each letter overlaps the one before by 2. The letters 40
 *      to 43 are the accents and go over the letter before them.
 * Entry: text = the text; xArg, yArg = x, y; colourArg = the colour; letters = the picture with
 *        the letters
 * Exit: four corners are written for each letter */
/* @implements 0x00725BB4 ff7 Object::DrawPanelText */
void Object::DrawPanelText(char *text, int xArg, int yArg, int colourArg, DrawingList *letters)
{
    ScreenVertex *bottomRight;
    ScreenVertex *cornerCPointer;
    ScreenVertex *oneBottomLeft;
    ScreenVertex *topLeft;
    u32 ownTop;
    u32 letterXWord;
    PanelGlyph *theGlyph;
    float bottomV;
    u8 oneLetter;
    float rightU;
    float theTextureLeft;
    float topV;

    if (!letters) {
        return;
    }
    while (oneLetter = *(u8 *)text++) {
        if (oneLetter == 32) {
            xArg += 14;
            continue;
        }
        if (oneLetter >= 40 && oneLetter <= 43) {
            letterXWord = xArg - ((theGlyph->size & 0xff) >> 1) - 4;
            ownTop = yArg - 6;
            theGlyph = (PanelGlyph *)&((int *)panelGlyphs)[(oneLetter - 16) * 2];
        } else {
            letterXWord = xArg;
            ownTop = yArg;
            theGlyph = (PanelGlyph *)&((int *)panelGlyphs)[(oneLetter - 16) * 2];
            xArg = xArg + (theGlyph->size & 0xff) + (-2);
        }
        if (ReserveSpritePrimitives(1, letters)) {
            theTextureLeft = (float)(theGlyph->picturePlace & 0xff) / 256.0f;
            rightU = (float)((theGlyph->picturePlace & 0xff) + (theGlyph->size & 0xffff)) / 256.0f;
            topV = (float)(theGlyph->picturePlace >> 8) / 256.0f;
            bottomV = (float)((theGlyph->picturePlace >> 8) + (theGlyph->size >> 16)) / 256.0f;
            topLeft = letters->currentVertices;
            topLeft->x = (float)(letterXWord / panelDivisorX) + (float)panelLeft;
            topLeft->y = (float)(ownTop / panelDivisorY) + (float)panelTop;
            topLeft->z = 0;
            topLeft->rhw = 0x3f800000;
            topLeft->colour = colourArg;
            topLeft->specular = -0x1000000;
            topLeft->u = *(int *)&theTextureLeft;
            topLeft->v = *(int *)&topV;
            oneBottomLeft = letters->currentVertices + 1;
            oneBottomLeft->x = (float)(letterXWord / panelDivisorX) + (float)panelLeft;
            oneBottomLeft->y = (float)((ownTop + (theGlyph->size >> 16)) / panelDivisorY) + (float)panelTop;
            oneBottomLeft->z = 0;
            oneBottomLeft->rhw = 0x3f800000;
            oneBottomLeft->colour = colourArg;
            oneBottomLeft->specular = -0x1000000;
            oneBottomLeft->u = *(int *)&theTextureLeft;
            oneBottomLeft->v = *(int *)&bottomV;
            cornerCPointer = letters->currentVertices + 2;
            cornerCPointer->x = (float)((letterXWord + (theGlyph->size & 0xffff)) / panelDivisorX) + (float)panelLeft;
            cornerCPointer->y = (float)(ownTop / panelDivisorY) + (float)panelTop;
            cornerCPointer->z = 0;
            cornerCPointer->rhw = 0x3f800000;
            cornerCPointer->colour = colourArg;
            cornerCPointer->specular = -0x1000000;
            cornerCPointer->u = *(int *)&rightU;
            cornerCPointer->v = *(int *)&topV;
            bottomRight = letters->currentVertices + 3;
            bottomRight->x = (float)((letterXWord + (theGlyph->size & 0xffff)) / panelDivisorX) + (float)panelLeft;
            bottomRight->y = (float)((ownTop + (theGlyph->size >> 16)) / panelDivisorY) + (float)panelTop;
            bottomRight->z = 0;
            bottomRight->rhw = 0x3f800000;
            bottomRight->colour = colourArg;
            bottomRight->specular = -0x1000000;
            bottomRight->u = *(int *)&rightU;
            bottomRight->v = *(int *)&bottomV;
        }
    }
}
