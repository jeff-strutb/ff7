#include "game.h"

/* WHAT IT DOES: Loads the sprites of the betting, race and result screens.
 * HOW: Ten pictures belong to the class of the race, four to all classes, eleven to the display
 *      over the race; the names depend on the class, the size of the screen, and whether single
 *      files or the archive are read. Only the course map of the present course is loaded, and
 *      the signs for riding and the stamina bar only when the player rides. In the classes B
 *      and A two panel pictures are half transparent and drawn in the second pass, and one is
 *      loaded a second time as a solid one. Two sprites without a picture follow for plain
 *      rectangles, and one for the shades of the cards with the software driver.
 * Entry: the graphics record, options for loading, nonzero when the player rides, and the class
 *        of the race.
 * Exit: nothing. */
/* @implements 0x007669B0 ff7 LoadRaceSprites */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void LoadRaceSprites(GraphicsState *graphics, GraphicsLoadOptions *options, int playerRides, int classNumber)
{
    u16 pictureUsed;
    int *sharedNames;
    int seeThrough;
    int blend;
    int *theClassNames;
    int *screenNames;
    int folderPath[64];

    raceSpriteIndex = 0;
    switch (classNumber) {
    case 0:
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                theClassNames = (int *)betPicturesCClassLarge;
            } else {
                theClassNames = (int *)betPicturesCClassSmall;
            }
        } else if (raceScreenSize == 2) {
            theClassNames = (int *)betArchiveCClassLarge;
        } else {
            theClassNames = (int *)betArchiveCClassSmall;
        }
        seeThrough = 0;
        break;
    case 1:
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                theClassNames = (int *)betPicturesBClassLarge;
            } else {
                theClassNames = (int *)betPicturesBClassSmall;
            }
        } else if (raceScreenSize == 2) {
            theClassNames = (int *)betArchiveBClassLarge;
        } else {
            theClassNames = (int *)betArchiveBClassSmall;
        }
        seeThrough = 1;
        break;
    case 2:
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                theClassNames = (int *)betPicturesAClassLarge;
            } else {
                theClassNames = (int *)betPicturesAClassSmall;
            }
        } else if (raceScreenSize == 2) {
            theClassNames = (int *)betArchiveAClassLarge;
        } else {
            theClassNames = (int *)betArchiveAClassSmall;
        }
        seeThrough = 1;
        break;
    case 3:
        if (!raceUsesArchive) {
            if (raceScreenSize == 2) {
                theClassNames = (int *)betPicturesSClassLarge;
            } else {
                theClassNames = (int *)betPicturesSClassSmall;
            }
        } else if (raceScreenSize == 2) {
            theClassNames = (int *)betArchiveSClassLarge;
        } else {
            theClassNames = (int *)betArchiveSClassSmall;
        }
        seeThrough = 0;
    }
    strcpy((char *)folderPath, (const char *)raceFilePath);
    strcat((char *)folderPath, (const char *)betFolderNames[classNumber]);
    options->path = folderPath;
    options->flags |= 0x10;
    for (pictureUsed = 0; pictureUsed < 10; pictureUsed++) {
        if (raceScreenSize != 2 && pictureUsed == 7) {
            raceSpriteIndex++;
            continue;
        }
        raceSprites[raceSpriteIndex].drawnLate = 0;
        if ((pictureUsed != 2 && pictureUsed != 3) || !seeThrough) {
            blend = 4;
            InitBlendLoadOptions(blend, options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            strcpy((char *)folderPath, (const char *)raceFilePath);
            strcat((char *)folderPath, (const char *)betFolderNames[classNumber]);
            options->path = folderPath;
            options->flags |= 0x10;
        } else {
            raceSprites[raceSpriteIndex].drawnLate = 1;
            blend = 0;
            InitBlendLoadOptions(blend, options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            strcpy((char *)folderPath, (const char *)raceFilePath);
            strcat((char *)folderPath, (const char *)betFolderNames[classNumber]);
            options->path = folderPath;
            options->flags |= 0x10;
        }
        raceSprites[raceSpriteIndex].drawings = (int)CreateSprite(1, 12, options, (char *)theClassNames[pictureUsed], (SoftwareRenderer *)graphics->spriteKit);
        raceSprites[raceSpriteIndex].loaded = 1;
        raceSprites[raceSpriteIndex].used = 0;
        raceSpriteIndex++;
    }
    if (seeThrough) {
        blend = 4;
        InitBlendLoadOptions(blend, options);
        if (raceUsesArchive) {
            options->fromArchive = 1;
            options->archiveNumber = 7;
            options->nameRoutine = 0;
        }
        strcpy((char *)folderPath, (const char *)raceFilePath);
        strcat((char *)folderPath, (const char *)betFolderNames[classNumber]);
        options->path = folderPath;
        options->flags |= 0x10;
        betPanelSolidLate = 0;
        betPanelSolidSprite = (int)CreateSprite(1, 12, options, (char *)theClassNames[3], (SoftwareRenderer *)graphics->spriteKit);
        betPanelSolidLoaded = 1;
        betPanelSolidUsed = 0;
    }
    strcpy((char *)folderPath, (const char *)raceFilePath);
    strcat((char *)folderPath, (const char *)betCommonFolder);
    options->path = folderPath;
    options->flags |= 0x10;
    if (!raceUsesArchive) {
        if (raceScreenSize == 2) {
            sharedNames = (int *)betCommonPicturesLarge;
        } else {
            sharedNames = (int *)betCommonPicturesSmall;
        }
    } else if (raceScreenSize == 2) {
        sharedNames = (int *)betCommonArchiveLarge;
    } else {
        sharedNames = (int *)betCommonArchiveSmall;
    }
    for (pictureUsed = 0; pictureUsed < 4; pictureUsed++) {
        raceSprites[raceSpriteIndex].drawnLate = 0;
        raceSprites[raceSpriteIndex].drawings = (int)CreateSprite(1, 12, options, (char *)sharedNames[pictureUsed], (SoftwareRenderer *)graphics->spriteKit);
        raceSprites[raceSpriteIndex].loaded = 1;
        raceSprites[raceSpriteIndex].used = 0;
        raceSpriteIndex++;
    }
    strcpy((char *)folderPath, (const char *)raceFilePath);
    strcat((char *)folderPath, (const char *)raceScreenFolder);
    options->path = folderPath;
    options->flags |= 0x10;
    if (!raceUsesArchive) {
        if (raceScreenSize == 2) {
            screenNames = (int *)raceScreenPicturesLarge;
        } else {
            screenNames = (int *)raceScreenPicturesSmall;
        }
    } else if (raceScreenSize == 2) {
        screenNames = (int *)raceScreenArchiveLarge;
    } else {
        screenNames = (int *)raceScreenArchiveSmall;
    }
    for (pictureUsed = 0; pictureUsed < 11; pictureUsed++) {
        if (pictureUsed == 4) {
            raceSpriteIndex++;
            continue;
        }
        raceSprites[raceSpriteIndex].drawnLate = 0;
        if (!raceOnShortCourse && pictureUsed == 6) {
            continue;
        }
        if (raceOnShortCourse == 1 && pictureUsed == 5) {
            continue;
        }
        if (pictureUsed != 6 && pictureUsed != 5) {
            blend = 4;
            InitBlendLoadOptions(blend, options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            strcpy((char *)folderPath, (const char *)raceFilePath);
            strcat((char *)folderPath, (const char *)raceScreenFolder);
            options->path = folderPath;
            options->flags |= 0x10;
        } else {
            raceSprites[raceSpriteIndex].drawnLate = 1;
            blend = 0;
            InitBlendLoadOptions(blend, options);
            if (raceUsesArchive) {
                options->fromArchive = 1;
                options->archiveNumber = 7;
                options->nameRoutine = 0;
            }
            strcpy((char *)folderPath, (const char *)raceFilePath);
            strcat((char *)folderPath, (const char *)raceScreenFolder);
            options->path = folderPath;
            options->flags |= 0x10;
        }
        if (pictureUsed < 7 || playerRides) {
            if (pictureUsed == 10 || pictureUsed == 9) {
                if (raceScreenSize == 2) {
                    options->imageFlags |= 0x40;
                } else {
                    options->imageFlags |= 0x20;
                }
            }
            if (pictureUsed == 8 || pictureUsed == 7) {
                options->imageFlags |= 0x20;
            }
            raceSprites[raceSpriteIndex].drawings = (int)CreateSprite(1, 12, options, (char *)screenNames[pictureUsed], (SoftwareRenderer *)graphics->spriteKit);
            raceSprites[raceSpriteIndex].loaded = 1;
            raceSprites[raceSpriteIndex].used = 0;
            raceSpriteIndex++;
        }
    }
    raceSpriteIndex = 24;
    flatRaceSprite = (int)CreateSprite(1, 8, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    flatRaceSpriteLoaded = 1;
    flatRaceSpriteUsed = 0;
    raceSpriteIndex++;
    blend = 0;
    InitBlendLoadOptions(blend, options);
    options->imageFlags |= 0x4000;
    if (raceUsesArchive) {
        options->fromArchive = 1;
        options->archiveNumber = 7;
        options->nameRoutine = 0;
    }
    raceSprites[raceSpriteIndex].drawings = (int)CreateSprite(1, 8, options, 0, (SoftwareRenderer *)graphics->spriteKit);
    raceSprites[raceSpriteIndex].loaded = 1;
    raceSprites[raceSpriteIndex].used = 0;
    raceSprites[raceSpriteIndex].drawnLate = 1;
    raceSpriteIndex++;
    if (raceSoftwareCards) {
        blend = 1;
        InitBlendLoadOptions(blend, options);
        options->imageFlags |= 0x4000;
        cardShadeSprite = (int)CreateSprite(1, 8, options, 0, (SoftwareRenderer *)graphics->spriteKit);
        cardShadeUsed = 0;
        cardShadeLoaded = 1;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the sprites of the betting, race and result screens.
 * HOW: Goes through 40 places and frees those that were loaded, then the sprite of the card
 *      shades.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00767699 ff7 FreeRaceSprites */
void FreeRaceSprites(void)
{
    u16 sprite;

    for (sprite = 0; sprite < 40; sprite++) {
        if (raceSprites[sprite].loaded) {
            FreeSprite((DrawingList *)raceSprites[sprite].drawings);
            raceSprites[sprite].drawings = 0;
            raceSprites[sprite].loaded = 0;
        }
    }
    if (raceSoftwareCards && cardShadeLoaded) {
        FreeSprite((DrawingList *)cardShadeSprite);
        cardShadeSprite = 0;
        cardShadeLoaded = 0;
    }
}

/* WHAT IT DOES: Empties the sprites of the screens for the next frame.
 * HOW: Only those that were used are emptied, and the sprite of the card shades.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00767754 ff7 ClearRaceSprites */
void ClearRaceSprites(void)
{
    u16 sprite;

    for (sprite = 0; sprite < 40; sprite++) {
        if (raceSprites[sprite].loaded && raceSprites[sprite].used) {
            ResetSprite((DrawingList *)raceSprites[sprite].drawings);
            raceSprites[sprite].used = 0;
        }
    }
    if (raceSoftwareCards && cardShadeUsed) {
        ResetSprite((DrawingList *)cardShadeSprite);
        cardShadeUsed = 0;
    }
}
