#include "game.h"

#pragma pack(push, 1)
/* one line of the standings while they are sorted */
typedef struct RaceRank {
    int racer; /* 0x0 */
    int key;   /* 0x4: place of the racer, or its rank plus ten */
} RaceRank;
#pragma pack(pop)

/* WHAT IT DOES: Draws the race display: the standings, the racers' marks on the course map and
 *      the stamina bar.
 * HOW: Every 16th frame the six racers are sorted by their places when they are past the
 *      finish, else by their present place plus ten, and the numbers and faces of the standings
 *      are set up in that order, in one of two sizes. The face shows the animation of the racer
 *      or, after the finish, its place. Every frame the standings and the marks of the racers
 *      still running are drawn; the mark of the watched racer blinks. The right edge of a mark
 *      is read through a pointer that nothing sets, but the drawing uses only the size. When
 *      the player rides, the sign for riding by hand or by itself and the stamina bar are
 *      shown, the bar as a part of the stamina at the start. Once the race is decided, two
 *      pictures blink.
 * Entry: nothing.
 * Exit: nothing; the drawing records and the count of drawings are changed. */
/* @implements 0x00764460 ff7 DrawRaceStandings */
void DrawRaceStandings(void)
{
    int ownBlinks;
    u32 inner;
    u32 theRank;
    ChocoboRacer *ranked;
    RaceRank ranks[6];
    RaceRank curTmp;
    int thisIndex;
    ChocoboRacer *current;

    if (!(raceFrameCount % 16)) {
        for (theRank = 0; theRank < 6; theRank++) {
            if (chocoboRacers[theRank].finished) {
                ranks[theRank].key = chocoboRacers[theRank].place;
            } else {
                ranks[theRank].key = chocoboRacers[theRank].rank + 10;
            }
            ranks[theRank].racer = theRank;
        }
        for (theRank = 0; theRank < 6; theRank++) {
            for (inner = 0; inner < 5; inner++) {
                if (ranks[inner].key > ranks[inner + 1].key) {
                    curTmp = ranks[inner];
                    ranks[inner] = ranks[inner + 1];
                    ranks[inner + 1] = curTmp;
                }
            }
        }
        for (theRank = 0; theRank < 6; theRank++) {
            ranked = &chocoboRacers[ranks[theRank].racer];
            racerIcons[theRank].sprite = 17;
            racerIcons[theRank].blue = 128;
            racerIcons[theRank].green = 128;
            racerIcons[theRank].red = 128;
            racerNumberPictures[theRank].sprite = 16;
            if (playerInRace) {
                racerIcons[theRank].x0 = theRank * 40 + 8;
                racerNumberPictures[theRank].x0 = racerIcons[theRank].x0 + 8;
                racerNumberPictures[theRank].y0 = standingsY[theRank];
                racerIcons[theRank].y0 = racerNumberPictures[theRank].y0 + 22;
            } else {
                racerIcons[theRank].x0 = theRank * 50 + 16;
                racerNumberPictures[theRank].x0 = racerIcons[theRank].x0 + 8;
                racerNumberPictures[theRank].y0 = standingsY[theRank] + 140;
                racerIcons[theRank].y0 = racerNumberPictures[theRank].y0 + 22;
            }
            if (raceScreenSize == 2) {
                if (ranked->chocoboModel < 3) {
                    racerNumberPictures[theRank].sourceX = ranked->chocoboModel * 48;
                    racerNumberPictures[theRank].sourceY = 0;
                    racerNumberPictures[theRank].sourceV = 0;
                } else {
                    racerNumberPictures[theRank].sourceX = (ranked->chocoboModel - 3) * 48;
                    racerNumberPictures[theRank].sourceY = 48;
                    racerNumberPictures[theRank].sourceV = 0x3ec00000;
                }
                racerNumberPictures[theRank].sourceU = racerNumberLeftLarge[ranked->chocoboModel];
                racerNumberPictures[theRank].height = 24;
                racerNumberPictures[theRank].width = 24;
                racerNumberPictures[theRank].sourcePixelsY = 0x42400000;
                racerNumberPictures[theRank].sourcePixelsX = 0x42400000;
                racerNumberPictures[theRank].sourceWidth = racerNumberWidthLarge;
                racerNumberPictures[theRank].sourceHeight = racerNumberHeightLarge;
                if (ranked->finished) {
                    racerIcons[theRank].sourceU = racerIconLeftLarge[iconByPlace[ranked->place]];
                    if (iconByPlace[ranked->place] < 4) {
                        racerIcons[theRank].sourceY = 0;
                        racerIcons[theRank].sourceV = 0;
                        racerIcons[theRank].sourceX = iconByPlace[ranked->place] * 64;
                    } else {
                        racerIcons[theRank].sourceY = 64;
                        racerIcons[theRank].sourceV = 0x3f000000;
                        racerIcons[theRank].sourceX = (iconByPlace[ranked->place] - 4) * 64;
                    }
                } else {
                    racerIcons[theRank].sourceU = racerIconLeftLarge[iconByAnimation[ranked->animation]];
                    if (iconByAnimation[ranked->animation] < 4) {
                        racerIcons[theRank].sourceX = iconByAnimation[ranked->animation] * 64;
                        racerIcons[theRank].sourceY = 0;
                        racerIcons[theRank].sourceV = 0;
                    } else {
                        racerIcons[theRank].sourceX = (iconByAnimation[ranked->animation] - 4) * 64;
                        racerIcons[theRank].sourceY = 64;
                        racerIcons[theRank].sourceV = 0x3f000000;
                    }
                }
                racerNumberPictures[theRank].palette = 0;
                racerIcons[theRank].palette = racerIconPalettes[ranked->chocoboModel];
                racerIcons[theRank].width = 31;
                racerIcons[theRank].height = 32;
                racerIcons[theRank].sourcePixelsX = 0x427c0000;
                racerIcons[theRank].sourcePixelsY = 0x42800000;
                racerIcons[theRank].sourceWidth = racerIconWidthLarge;
                racerIcons[theRank].sourceHeight = racerIconHeightLarge;
            } else {
                racerNumberPictures[theRank].sourceX = ranked->chocoboModel * 24;
                racerNumberPictures[theRank].sourceY = 0;
                racerNumberPictures[theRank].sourceU = racerNumberLeftSmall[ranked->chocoboModel];
                racerNumberPictures[theRank].sourceV = 0;
                racerNumberPictures[theRank].height = 24;
                racerNumberPictures[theRank].width = 24;
                racerNumberPictures[theRank].sourcePixelsY = 0x41c00000;
                racerNumberPictures[theRank].sourcePixelsX = 0x41c00000;
                racerNumberPictures[theRank].sourceWidth = racerNumberWidthSmall;
                racerNumberPictures[theRank].sourceHeight = racerNumberHeightSmall;
                if (ranked->finished) {
                    racerIcons[theRank].sourceX = iconByPlace[ranked->place] * 32;
                    racerIcons[theRank].sourceU = racerIconLeftSmall[iconByPlace[ranked->place]];
                } else {
                    racerIcons[theRank].sourceU = racerIconLeftSmall[iconByAnimation[ranked->animation]];
                    racerIcons[theRank].sourceX = iconByAnimation[ranked->animation] * 32;
                }
                racerIcons[theRank].sourceY = 0;
                racerIcons[theRank].sourceV = 0;
                racerNumberPictures[theRank].palette = 0;
                racerIcons[theRank].palette = racerIconPalettes[ranked->chocoboModel];
                racerIcons[theRank].width = 31;
                racerIcons[theRank].height = 32;
                racerIcons[theRank].sourcePixelsX = 0x41f80000;
                racerIcons[theRank].sourcePixelsY = 0x42000000;
                racerIcons[theRank].sourceWidth = racerIconWidthSmall;
                racerIcons[theRank].sourceHeight = racerIconHeightSmall;
            }
        }
    }
    if (playerInRace) {
        if (chocoboRacers[0].ridesItself) {
            DrawRacePicture(ridingModePictures);
        } else {
            DrawRacePicture(ridingModePictures + 1);
        }
        raceDrawCount++;
    }
    for (thisIndex = 0; thisIndex < 6; thisIndex++) {
        if (raceDecided) {
            ownBlinks = raceFrameCount & 8;
            if (ownBlinks) {
                raceOverPictures->firstPalette = 0;
            } else {
                raceOverPictures->firstPalette = 1;
            }
            if (!playerInRace) {
                raceOverPictures->firstY = 166;
                raceOverPictures->firstX = 23;
            }
            DrawRacePicture((RacePicture *)raceOverPictures);
            raceDrawCount++;
            if (ownBlinks) {
                raceOverPictures->secondPalette = 0;
            } else {
                raceOverPictures->secondPalette = 1;
            }
            if (!playerInRace) {
                raceOverPictures->secondY = 174;
                raceOverPictures->secondX = 71;
            }
            DrawRacePicture((RacePicture *)((int)raceOverPictures + 72));
            raceDrawCount++;
        }
        if (raceStarted) {
            DrawRacePicture(&racerNumberPictures[thisIndex]);
            raceDrawCount++;
            DrawRacePicture(&racerIcons[thisIndex]);
            raceDrawCount++;
        }
        current = &chocoboRacers[thisIndex];
        if (current->finished) {
            continue;
        }
        courseMarks[thisIndex].x2 = current->x / 650 + 282;
        courseMarks[thisIndex].x0 = courseMarks[thisIndex].x2;
        courseMarks[thisIndex].x3 = *(s16 *)((char *)courseMarkSource + thisIndex * 24 + 0x186b8) + 3;
        courseMarks[thisIndex].x1 = courseMarks[thisIndex].x3;
        courseMarks[thisIndex].y1 = current->z / 610 + 40;
        courseMarks[thisIndex].y0 = courseMarks[thisIndex].y1;
        courseMarks[thisIndex].y3 = courseMarks[thisIndex].y0 + 3;
        courseMarks[thisIndex].y2 = courseMarks[thisIndex].y3;
        courseMarks[thisIndex].height = 3;
        courseMarks[thisIndex].width = 3;
        if (thisIndex == watchedRacer && raceFrameCount & 8) {
            courseMarks[thisIndex].red = courseMarkColours[thisIndex].red;
            courseMarks[thisIndex].green = courseMarkColours[thisIndex].green;
            courseMarks[thisIndex].blue = courseMarkColours[thisIndex].blue;
        } else {
            courseMarks[thisIndex].red = courseMarkColours[thisIndex].red / 2;
            courseMarks[thisIndex].green = courseMarkColours[thisIndex].green / 2;
            courseMarks[thisIndex].blue = courseMarkColours[thisIndex].blue / 2;
        }
        if (thisIndex == watchedRacer) {
            courseMarks[thisIndex].depth = 0x3e6147ae;
        } else {
            courseMarks[thisIndex].depth = 0x3e6b851f;
        }
        DrawPlainRacePicture(&courseMarks[thisIndex]);
    }
    DrawRacePicture((RacePicture *)&courseMapPicture);
    current = (ChocoboRacer *)&chocoboRacers[0].segment;
    if (playerInRace) {
        if (current->sprintTime && raceFrameCount & 4) {
            staminaFramePicture = 23;
        } else {
            staminaFramePicture = 22;
        }
        DrawRacePicture((RacePicture *)&staminaFramePicture);
        thisIndex = 208 - current->stamina * 68 / current->maxStamina;
        if (thisIndex > 209) {
            thisIndex = 209;
        }
        staminaBarY1 = thisIndex;
        staminaBarY0 = staminaBarY1;
        staminaBarHeight = staminaBarY3 - staminaBarY1;
        DrawPlainRacePicture((RaceRectPicture *)&staminaBarPicture);
    }
}

/* WHAT IT DOES: Sets the colours of the faces in the standings and of the marks on the course
 *      map.
 * HOW: The player's face and mark take the colour of the kind of the chocobo, Teioh's a dark
 *      one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00765069 ff7 SetUpRacerColours */
void SetUpRacerColours(void)
{
    int unusedWidth;
    int unusedHeight;
    int spareStep;
    int thisRacerCount;

    unusedWidth = 624;
    unusedHeight = 250;
    spareStep = 16;
    thisRacerCount = 6;
    racerIconPalettes[0] = 0;
    secondRacerPalette = 3;
    thirdRacerPalette = 8;
    fourthRacerPalette = 5;
    fifthRacerPalette = 6;
    sixthRacerPalette = 7;
    if (raceShowsPlayer) {
        switch (raceChocoboKind) {
        case 0:
            racerIconPalettes[0] = 1;
            break;
        case 1:
            racerIconPalettes[0] = 2;
            break;
        case 2:
            racerIconPalettes[0] = 3;
            break;
        case 3:
            racerIconPalettes[0] = 4;
            break;
        case 4:
            racerIconPalettes[0] = 1;
        }
    }
    if (raceAgainstTeioh) {
        secondRacerPalette = 4;
    }
    if (playerInRace) {
        *(int *)courseMarkColours = chocoboKindMarkColours[raceChocoboKind];
    }
    if (raceAgainstTeioh) {
        teiohMarkBlue = 128;
        teiohMarkGreen = teiohMarkBlue;
        teiohMarkRed = teiohMarkGreen;
    }
}
