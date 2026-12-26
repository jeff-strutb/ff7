/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The pictures of the score display. */
struct HighwayDisplayPictures {
    char _00[24];

    HighwayDisplayPictures(char **names);
    ~HighwayDisplayPictures();
};

/* The score display, as it is made. */
struct ScoreDisplay {
    int largePicture;
    HighwayDisplayPictures *pictures;
    char _08[100];
    void *coverSprite;
    u8 coverOpacity;
    char _71[3];
    int fadesOut;
};

extern char *highwayMinigamePictures[];
extern char *highwayStoryPictures[];

/* Draws one part of a picture: its place and size on the screen, its place and size in the picture,
 * the colour and the depth. */
inline void DrawPart(HighwayBarPictures *picture, int kind, int x, int y, int w, int h, int u, int v, int uw, int vh, u32 r, u32 g, u32 b, float depth)
{
    ((Object *)picture)->DrawHighwayPicturePart(kind, picture->screenScale * (float)x, picture->screenScale * (float)y, picture->screenScale * (float)w, picture->screenScale * (float)h, (float)u, (float)v, (float)uw, (float)vh, r << 16 | 0xff000000 | g << 8 | b, depth);
}

/* WHAT IT DOES: Makes the sprite the screen is covered with when it goes black.
 * HOW: Fills the options with blend mode 0 and asks for a sprite without a picture. Then sets a
 *      bit of its driver settings.
 * Entry: nothing.
 * Exit: returns the sprite. */
/* @implements 0x006581D0 ff7 Object::MakeHighwayFadeSprite */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int Object::MakeHighwayFadeSprite(void)
{
    int loadOptions[2];
    int converts;
    int unused[25];
    int myOptionFlags;
    GraphicsState *graphicsHere;
    int sprite;

    graphicsHere = GetGraphicsState();
    sprite = 0;
    memset(loadOptions, 0, 116);
    InitBlendLoadOptions(0, (GraphicsLoadOptions *)loadOptions);
    converts = highwayConvertsSource;
    SetLoadBlendMode(0, (GraphicsLoadOptions *)loadOptions);
    myOptionFlags |= 0x4000;
    sprite = (int)CreateSprite(1, 8, (GraphicsLoadOptions *)loadOptions, 0, (SoftwareRenderer *)graphicsHere->spriteKit);
    *(int *)((char *)sprite + 52) |= 2;
    return sprite;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the score display: loads its pictures and puts its parts in place.
 * HOW: Takes six picture names in the minigame and two otherwise; the list of nine ends at the
 *      first zero. Only the display of the story has bars, so only there they get their places.
 *      If a constructor throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: this = the display
 * Exit: returns this */
/* @implements 0x0065825E ff7 Object::MakeHighwayDisplay */
Object *Object::MakeHighwayDisplay(void)
{
    char *names[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int i;
    int j;

    if (isHighwayMinigame == 1) {
        for (i = 0; i <= 5; i++) {
            names[i] = highwayMinigamePictures[i];
        }
    } else {
        for (j = 0; j <= 1; j++) {
            names[j] = highwayStoryPictures[j];
        }
    }
    ((ScoreDisplay *)this)->pictures = new HighwayDisplayPictures(names);
    ((ScoreDisplay *)this)->largePicture = 0;
    if (!isHighwayMinigame) {
        this->PlaceHighwayBars();
    }
    ((ScoreDisplay *)this)->coverSprite = (void *)this->MakeHighwayFadeSprite();
    ((ScoreDisplay *)this)->coverOpacity = 0;
    ((ScoreDisplay *)this)->fadesOut = 0;
    return this;
}

/* WHAT IT DOES: Frees the pictures of the score display and the sprite for the black screen.
 * HOW: The pictures have a destructor. The sprite goes to FreeSprite.
 * Entry: this = the display
 * Exit: nothing */
/* @implements 0x006583AE ff7 Object::FreeHighwayDisplay */
void Object::FreeHighwayDisplay(void)
{
    delete ((ScoreDisplay *)this)->pictures;
    FreeSprite((DrawingList *)((ScoreDisplay *)this)->coverSprite);
}

/* WHAT IT DOES: Puts the five bars for the hit points in their places.
 * HOW: Each bar has the place of its frame, the place of the bar in it, three faces in the
 *      picture and its measures. Cloud is at the bottom in the middle, with a larger face;
 *      Barret and Tifa are at the upper left, Aerith and Red XIII at the upper right. Places in
 *      the picture are counted in its pixels, places on the screen in 320 by 240.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065840E ff7 Object::PlaceHighwayBars */
void Object::PlaceHighwayBars(void)
{
    HighwayBarLayouts *layout;

    layout = (HighwayBarLayouts *)((int)this + 8);
    layout->redXiiiFrameX = 217;
    layout->redXiiiFrameY = 40;
    layout->redXiiiBarX = layout->redXiiiFrameX + 2;
    layout->redXiiiBarY = layout->redXiiiFrameY + 9;
    layout->redXiiiFrameU = 0;
    layout->redXiiiFrameV = 0;
    layout->redXiiiOpenFaceU = 0;
    layout->redXiiiOpenFaceV = 84;
    layout->redXiiiHalfFaceU = 28;
    layout->redXiiiHalfFaceV = 84;
    layout->redXiiiShutFaceU = 56;
    layout->redXiiiShutFaceV = 84;
    layout->redXiiiFrameWidth = 84;
    layout->redXiiiFrameHeight = 16;
    layout->redXiiiFaceSize = 14;
    layout->redXiiiFaceShift = 69;
    layout->aerithFrameX = 217;
    layout->aerithFrameY = 20;
    layout->aerithBarX = layout->aerithFrameX + 2;
    layout->aerithBarY = layout->aerithFrameY + 9;
    layout->aerithFrameU = 0;
    layout->aerithFrameV = 0;
    layout->aerithOpenFaceU = 0;
    layout->aerithOpenFaceV = 28;
    layout->aerithHalfFaceU = 28;
    layout->aerithHalfFaceV = 28;
    layout->aerithShutFaceU = 56;
    layout->aerithShutFaceV = 28;
    layout->aerithFrameWidth = 84;
    layout->aerithFrameHeight = 16;
    layout->aerithFaceSize = 14;
    layout->aerithFaceShift = 69;
    layout->tifaFrameX = 20;
    layout->tifaFrameY = 20;
    layout->tifaBarX = layout->tifaFrameX + 17;
    layout->tifaBarY = layout->tifaFrameY + 9;
    layout->tifaFrameU = 0;
    layout->tifaFrameV = 34;
    layout->tifaOpenFaceU = 0;
    layout->tifaOpenFaceV = 56;
    layout->tifaHalfFaceU = 28;
    layout->tifaHalfFaceV = 56;
    layout->tifaShutFaceU = 56;
    layout->tifaShutFaceV = 56;
    layout->tifaFrameWidth = 84;
    layout->tifaFrameHeight = 16;
    layout->tifaFaceSize = 14;
    layout->tifaFaceShift = 1;
    layout->barretFrameX = 20;
    layout->barretFrameY = 40;
    layout->barretBarX = layout->barretFrameX + 17;
    layout->barretBarY = layout->barretFrameY + 9;
    layout->barretFrameU = 0;
    layout->barretFrameV = 34;
    layout->barretOpenFaceU = 0;
    layout->barretOpenFaceV = 0;
    layout->barretHalfFaceU = 28;
    layout->barretHalfFaceV = 0;
    layout->barretShutFaceU = 56;
    layout->barretShutFaceV = 0;
    layout->barretFrameWidth = 84;
    layout->barretFrameHeight = 16;
    layout->barretFaceSize = 14;
    layout->barretFaceShift = 1;
    layout->cloudFrameX = 116;
    layout->cloudFrameY = 200;
    layout->cloudBarX = layout->cloudFrameX + 25;
    layout->cloudBarY = layout->cloudFrameY + 17;
    layout->cloudFrameU = 0;
    layout->cloudFrameV = 68;
    layout->cloudOpenFaceU = 0;
    layout->cloudOpenFaceV = 112;
    layout->cloudHalfFaceU = 44;
    layout->cloudHalfFaceV = 112;
    layout->cloudShutFaceU = 88;
    layout->cloudShutFaceV = 112;
    layout->cloudFrameWidth = 92;
    layout->cloudFrameHeight = 24;
    layout->cloudFaceSize = 22;
    layout->cloudFaceShift = 1;
}

/* WHAT IT DOES: Draws the hit points of all five.
 * HOW: Someone with more than 10 hit points blinks with a chance of 1 in 30 a frame; the blink
 *      lasts one frame and shows the half open eyes, since the number of the face is counted
 *      down before it is drawn. The face with shut eyes is never shown. After a hit the colour
 *      of the bar goes back by 8 a frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006586CA ff7 Object::DrawHighwayBars */
void Object::DrawHighwayBars(void)
{
    HighwayMember *member;
    int i;

    member = (HighwayMember *)&highwayParty[0].maxHp;
    for (i = 0; i < 5; i++) {
        if (!(rand() % 30) && (member[i].faceFrame == 1 && member[i].hp > 10)) {
            member[i].faceFrame = 3;
        }
        if (member[i].faceFrame > 1) {
            member[i].faceFrame--;
        }
        this->DrawHighwayBar(i, member[i].flash, member[i].faceFrame);
        if (member[i].flash > 0) {
            member[i].flash -= 8;
        }
    }
}

/* WHAT IT DOES: Draws one bar of the score display with its two pictures.
 * HOW: The length of the bar is 64 times the value over its limit, less one. An empty value
 *      makes the first picture, the face, dark. The bar goes from one colour to the other with
 *      flash: from green to red.
 * Entry: this = the display; member = the part; flash = how far the colour has gone; faceFrame
 *        = which of the faces
 * Exit: nothing */
/* @implements 0x006587CF ff7 Object::DrawHighwayBar */
void Object::DrawHighwayBar(s16 member, u8 flash, u8 faceFrame)
{
    u8 faceGreen;
    u8 barRed;
    u8 barBlue;
    u8 faceRedUsed;
    u8 faceBlue;
    int curLength;
    HighwayMember *myMember;
    HighwayBarLayout *layoutPointer;
    u8 greenPart;
    float depthValue;

    myMember = (HighwayMember *)&highwayParty[0].maxHp;
    depthValue = 1.0f * highwayCamera->flatDepth;
    if (*(u16 *)&myMember[member].maxHp) {
        curLength = myMember[member].hp * 64 / *(u16 *)&myMember[member].maxHp - 1;
    } else {
        curLength = 0;
    }
    barRed = flash * 2;
    greenPart = 128 - flash;
    barBlue = 0;
    if (myMember[member].hp <= 0) {
        faceRedUsed = 48;
        faceGreen = 48;
        faceBlue = 48;
        curLength = 0;
    } else {
        faceRedUsed = 128;
        faceGreen = 128;
        faceBlue = 128;
    }
    layoutPointer = (HighwayBarLayout *)((int)this + member * 20 + 8);
    DrawPart(((HighwayBarDisplay *)this)->pictures, 1, layoutPointer->frameX + layoutPointer->faceShift, layoutPointer->frameY + 1, layoutPointer->faceSize, layoutPointer->faceSize, *(u8 *)((char *)layoutPointer + faceFrame + 8), *(u8 *)((char *)layoutPointer + faceFrame + 12), layoutPointer->faceSize * 2, layoutPointer->faceSize * 2, faceRedUsed, faceGreen, faceBlue, depthValue);
    DrawPart(((HighwayBarDisplay *)this)->pictures, 0, layoutPointer->frameX, layoutPointer->frameY, layoutPointer->frameWidth, layoutPointer->frameHeight, layoutPointer->frameU, layoutPointer->frameV, layoutPointer->frameWidth * 2, layoutPointer->frameHeight * 2, 128, 128, 128, depthValue);
    if (curLength) {
        DrawPart(((HighwayBarDisplay *)this)->pictures, 0, layoutPointer->barX, layoutPointer->barY, curLength, 4, 0, 118, 2, 10, barRed, greenPart, barBlue, depthValue);
    }
}

/* WHAT IT DOES: Draws a number of five digits in the large digits.
 * HOW: Counts each digit by taking its power of ten away as long as the number, raised by one,
 *      is above it. Digits 0 to 4 and 5 to 9 stand in two rows of the picture. Zeros in front
 *      are left out unless they are asked for.
 * Entry: the number; the place on the screen; 1 to show zeros in front; the depth.
 * Exit: nothing. */
/* @implements 0x00658B43 ff7 Object::DrawHighwayLargeNumber */
void Object::DrawHighwayLargeNumber(int number, int screenX, int screenY, s16 showsZeros, int depth)
{
    HighwayLargeDigits *picturesAt;
    HighwayLargeDigits *pictures;
    int theDigit;
    s8 leading;
    int curRemaining;
    int powers;
    int thousands;
    int hundreds;
    int thisTens;
    int ownOnes;
    int theI;

    powers = 0x2710;
    thousands = 1000;
    hundreds = 100;
    thisTens = 10;
    ownOnes = 1;
    leading = 1;
    curRemaining = number + 1;
    for (theI = 0; theI < 5; theI++) {
        theDigit = 0;
        while (curRemaining > *(int *)((char *)&powers + theI * 4)) {
            theDigit++;
            curRemaining -= *(int *)((char *)&powers + theI * 4);
        }
        if (theDigit) {
            leading = 0;
        }
        if (!number && theI == 4) {
            leading = 0;
        }
        if (showsZeros == 1 || (theDigit || !leading)) {
            if (theDigit < 5) {
                pictures = ((HighwayLargeDigitDisplay *)this)->pictures;
                ((Object *)pictures)->DrawHighwayPicturePart(4, (float)(screenX + theI * 10) * pictures->screenScale, (float)screenY * pictures->screenScale, pictures->screenScale * 16.0f, pictures->screenScale * 16.0f, (float)(theDigit * 32), 0.0f, 32.0f, 32.0f, -1, *(float *)&depth);
            } else {
                picturesAt = ((HighwayLargeDigitDisplay *)this)->pictures;
                ((Object *)picturesAt)->DrawHighwayPicturePart(4, (float)(screenX + theI * 10) * picturesAt->screenScale, (float)screenY * picturesAt->screenScale, picturesAt->screenScale * 16.0f, picturesAt->screenScale * 16.0f, (float)((theDigit - 5) * 32), 32.0f, 32.0f, 32.0f, -1, *(float *)&depth);
            }
        }
    }
}

/* WHAT IT DOES: Draws a number of five digits in the small digits.
 * HOW: Counts each digit by taking its power of ten away as long as the number, raised by one,
 *      is above it. All ten digits stand in one row. Zeros in front are left out unless they
 *      are asked for.
 * Entry: the number; the place on the screen; 1 to show zeros in front; the depth.
 * Exit: nothing. */
/* @implements 0x00658D12 ff7 Object::DrawHighwaySmallNumber */
void Object::DrawHighwaySmallNumber(int number, int screenX, int screenY, s16 showsZeros, int depth)
{
    HighwaySmallDigits *thisPictures;
    int thisDigit;
    s8 isLeading;
    int remaining;
    int powers;
    int thousands;
    int hundreds;
    int thisTens;
    int ownOnes;
    int theI;

    powers = 0x2710;
    thousands = 1000;
    hundreds = 100;
    thisTens = 10;
    ownOnes = 1;
    isLeading = 1;
    remaining = number + 1;
    for (theI = 0; theI < 5; theI++) {
        thisDigit = 0;
        while (remaining > *(int *)((char *)&powers + theI * 4)) {
            thisDigit++;
            remaining -= *(int *)((char *)&powers + theI * 4);
        }
        if (thisDigit) {
            isLeading = 0;
        }
        if (!number && theI == 4) {
            isLeading = 0;
        }
        if (showsZeros == 1 || (thisDigit || !isLeading)) {
            thisPictures = ((HighwaySmallDigitDisplay *)this)->pictures;
            ((Object *)thisPictures)->DrawHighwayPicturePart(5, (float)(theI * 8 + screenX) * thisPictures->screenScale, (float)screenY * thisPictures->screenScale, thisPictures->screenScale * 8.0f, thisPictures->screenScale * 16.0f, (float)(thisDigit * 16), 0.0f, 16.0f, 32.0f, -1, *(float *)&depth);
        }
    }
}

/* WHAT IT DOES: Draws the display of the minigame: the best score, the score and the large
 *      word.
 * HOW: The two labels are parts of one picture; the numbers show their zeros in front. Word 1
 *      is ready, 2 goal and 3 go; the last stands 56 lower than the middle.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00658E49 ff7 Object::DrawHighwayScore */
void Object::DrawHighwayScore(void)
{
    HighwayScoreLabels *scoreLabel;
    HighwayScoreLabels *bestLabel;
    float depth;

    depth = 1.0f * highwayCamera->flatDepth;
    bestLabel = ((HighwayScoreDisplay *)this)->pictures;
    ((Object *)bestLabel)->DrawHighwayPicturePart(3, bestLabel->screenScale * 18.0f, bestLabel->screenScale * 20.0f, bestLabel->screenScale * 108.0f, bestLabel->screenScale * 20.0f, 0.0f, 64.0f, 216.0f, 40.0f, -1, 2.0f * depth);
    this->DrawHighwaySmallNumber(highwayBestScore, 85, 24, 1, *(int *)&depth);
    scoreLabel = ((HighwayScoreDisplay *)this)->pictures;
    ((Object *)scoreLabel)->DrawHighwayPicturePart(3, scoreLabel->screenScale * 200.0f, scoreLabel->screenScale * 20.0f, scoreLabel->screenScale * 109.0f, scoreLabel->screenScale * 27.0f, 0.0f, 0.0f, 218.0f, 54.0f, -1, 2.0f * depth);
    this->DrawHighwayLargeNumber(highwayScore, 253, 26, 1, *(int *)&depth);
    if (((HighwayScoreDisplay *)this)->largePicture == 1) {
        ((Object *)((HighwayScoreDisplay *)this)->pictures)->DrawHighwayCentredPicture(0, *(int *)&depth, 0.0f, 0.0f);
    }
    if (((HighwayScoreDisplay *)this)->largePicture == 3) {
        ((Object *)((HighwayScoreDisplay *)this)->pictures)->DrawHighwayCentredPicture(1, *(int *)&depth, 0.0f, 56.0f);
    }
    if (((HighwayScoreDisplay *)this)->largePicture == 2) {
        ((Object *)((HighwayScoreDisplay *)this)->pictures)->DrawHighwayCentredPicture(2, *(int *)&depth, 0.0f, 0.0f);
    }
}

/* WHAT IT DOES: Draws the display that belongs to this chase.
 * HOW: The minigame shows the score, the story the bars of the hit points.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00658FDC ff7 Object::DrawHighwayDisplayKind */
void Object::DrawHighwayDisplayKind(void)
{
    if (isHighwayMinigame == 1) {
        this->DrawHighwayScore();
    } else {
        this->DrawHighwayBars();
    }
}

/* WHAT IT DOES: Lets the screen go black at the end of the chase.
 * HOW: Once the fade has begun, a black area over 640 by 480 gets 5 more opaque each frame, up
 *      to 255.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00659002 ff7 Object::DrawHighwayFade */
void Object::DrawHighwayFade(void)
{
    u8 colour[4];

    if (((HighwayFadeDisplay *)this)->fadesOut) {
        if (((HighwayFadeDisplay *)this)->coverOpacity <= 250) {
            ((HighwayFadeDisplay *)this)->coverOpacity += 5;
        }
        colour[0] = 0;
        colour[1] = 0;
        colour[2] = 0;
        colour[3] = ((HighwayFadeDisplay *)this)->coverOpacity;
        AddPlainRect(0, 0, 640, 480, *(int *)colour, 0, 0, ((HighwayFadeDisplay *)this)->coverSprite);
        StartDrawPass(1, GetGraphicsState());
        DrawSprite((int)((HighwayFadeDisplay *)this)->coverSprite, GetGraphicsState());
        ForgetSpriteBlocks(((HighwayFadeDisplay *)this)->coverSprite);
    }
}

/* WHAT IT DOES: Frees the memory of a new in Object::MakeHighwayDisplay when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4E0 ff7 by Object::MakeHighwayDisplay */
