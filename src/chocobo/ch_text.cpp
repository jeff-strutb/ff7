#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076C520 ff7 SetUpBettingNothing */
void SetUpBettingNothing(void)
{
}

/* WHAT IT DOES: Starts the betting screen of the race.
 * HOW: Starts its music, sets the place of the shown chocobo, draws up the prizes and cards,
 *      and clears the cursor and the three cards that can be bet on.
 * Entry: nothing.
 * Exit: nothing; the state of the betting screen is set. */
/* @implements 0x0076C525 ff7 StartBettingScreen */
void StartBettingScreen(void)
{
    raceSound->command = 16;
    raceSound->value1 = 61;
    RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
    ResetPaddockPlace();
    SetUpBettingCards();
    chosenCardCount = 0;
    betRow = 0;
    betColumn = betRow;
    betBlinkCount = betColumn;
    chosenCardSlot = 0;
    thirdChosenCard = -1;
    secondChosenCard = thirdChosenCard;
    chosenCards[0] = secondChosenCard;
    betCursorShown = chosenCards[0];
    betClearedValue = 0;
}

/* WHAT IT DOES: Sets the place of the chocobo on the betting screen.
 * HOW: Stores 320, 240 and 900; the drawing does not use them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076C5DF ff7 ResetPaddockPlace */
void ResetPaddockPlace(void)
{
    paddockZ = 900;
    paddockY = 240;
    paddockX = 320;
}

/* WHAT IT DOES: Runs a frame of the betting screen.
 * HOW: L1, R1 and L2 go through the six racers. The arrows move the cursor over the fifteen
 *      cards, and circle or select bets on a card or takes the bet back; the player cannot bet
 *      when riding. Up to three cards can be held; a fourth takes the place of an older one. A
 *      card that costs more than the party has is given back; that test compares numbers
 *      without sign. Start fades the screen out, the gil is paid and the race begins. The
 *      screen shows the racer turning, its name, its top speed as the sprint speed divided by
 *      34, and its stamina divided by ten.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076C602 ff7 RunBettingScreen */
void RunBettingScreen(void)
{
    int oldRow;
    int oldColumn;
    int slot;
    int picture;

    betSoundWanted = 0;
    raceDrawCount = 0;
    TurnBettingCards(1);
    if (raceFadeLevel > 255 && raceFadeStep > 0) {
        raceFadeStep = 0;
        *betGil -= *(int *)((char *)betPrices + raceClass * 16 + chosenCardCount * 4);
        raceStage = 2;
    }
    if (raceStage == 1) {
        raceFrameCount++;
        betBlinkCount++;
        JoinRaceButtons();
        if (raceButtons != lastRaceButtons) {
            if (raceButtons & 0x800) {
                raceFadeStep = 16;
            }
            betBlinkCount = 0;
            if (raceButtons & 4) {
                watchedRacer--;
                if (watchedRacer < 0) {
                    watchedRacer = 5;
                }
                betSoundWanted = -1;
            }
            if (raceButtons & 1 || raceButtons & 8) {
                watchedRacer++;
                if (watchedRacer >= 6) {
                    watchedRacer = 0;
                }
                betSoundWanted = -1;
            }
            if ((raceButtons & 0x20 || raceButtons & 0x100) && !playerInRace) {
                betSoundWanted = -1;
                for (slot = 0; slot < 3; slot++) {
                    chosenCardSlot++;
                    if (chosenCardSlot > 2) {
                        chosenCardSlot = 0;
                    }
                    if (chosenCards[chosenCardSlot] == betColumn * 10 + betRow) {
                        *(u8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 5) = 2;
                        chosenCards[chosenCardSlot] = -1;
                        break;
                    }
                }
                if (slot == 3) {
                    for (slot = 0; slot < 3; slot++) {
                        chosenCardSlot++;
                        if (chosenCardSlot > 2) {
                            chosenCardSlot = 0;
                        }
                        if (chosenCards[chosenCardSlot] == -1 || chosenCards[chosenCardSlot] == betColumn * 10 + betRow) {
                            *(u8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 5) = 1;
                            chosenCards[chosenCardSlot] = betColumn * 10 + betRow;
                            break;
                        }
                    }
                    if (slot == 3) {
                        chosenCardSlot++;
                        if (chosenCardSlot > 2) {
                            chosenCardSlot = 0;
                        }
                        oldColumn = chosenCards[chosenCardSlot] / 10;
                        oldRow = chosenCards[chosenCardSlot] % 10;
                        *(u8 *)((char *)betCards + oldColumn * 24 + oldRow * 8 + 5) = 2;
                        *(u8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 5) = 1;
                        chosenCards[chosenCardSlot] = betColumn * 10 + betRow;
                    }
                }
                chosenCardCount = 0;
                for (picture = 0; picture < 3; picture++) {
                    if (chosenCards[picture] != -1) {
                        chosenCardCount++;
                    }
                }
                if (*betGil - *(int *)((char *)betPrices + raceClass * 16 + chosenCardCount * 4) > *betGil) {
                    *(u8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 5) = 2;
                    chosenCards[chosenCardSlot] = -1;
                    chosenCardCount--;
                }
            }
        }
        if (!playerInRace && lastRaceButtons != raceButtons) {
            if (raceButtons & 0x8000) {
                betColumn--;
                if (betColumn < 0) {
                    betColumn = 4;
                }
                betSoundWanted = -1;
            }
            if (raceButtons & 0x2000) {
                betColumn++;
                if (betColumn > 4) {
                    betColumn = 0;
                }
                betSoundWanted = -1;
            }
            if (raceButtons & 0x1000) {
                betRow--;
                if (betRow < 0) {
                    betRow = 2;
                }
                betSoundWanted = -1;
            }
            if (raceButtons & 0x4000) {
                betRow++;
                if (betRow > 2) {
                    betRow = 0;
                }
                betSoundWanted = -1;
            }
        }
        lastRaceButtons = raceButtons;
        if (betSoundWanted) {
            raceSound->command = 32;
            raceSound->value1 = 64;
            raceSound->value2 = 1;
            RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
            betSoundWanted = 0;
        }
        DrawTexturedRacePicture((RaceTexturedPicture *)betBackgroundLeft);
        DrawTexturedRacePicture((RaceTexturedPicture *)betBackgroundRight);
        ShowPaddockRacer(watchedRacer);
        for (picture = 0; picture < 10; picture++) {
            if ((picture == 6 || picture == 7) && (raceClassLoaded == 1 || raceClassLoaded == 2)) {
                betPanelsLarge[picture].sprite = 26;
            }
            DrawRacePicture((RacePicture *)(betPanels + picture * 72));
            raceDrawCount++;
        }
        raceDrawCount++;
        for (picture = 0; picture < betTextCount; picture++) {
            DrawRacePicture((RacePicture *)(betTexts + picture * 72));
            raceDrawCount++;
        }
        DrawRacePicture((RacePicture *)(racerDigits + watchedRacer * 72));
        raceDrawCount++;
        ((int (*)(int, int, int))drawRaceNumber)(*betGil - *(int *)((char *)betPrices + raceClass * 16 + chosenCardCount * 4), 276, 214);
        ((int (*)(int, int, int))drawRaceNumber)(chocoboRacers[watchedRacer].sprintSpeed / 34, 284, 43);
        ((int (*)(int, int, int))drawRaceNumber)(chocoboRacers[watchedRacer].stamina / 10, 284, 66);
        DrawPrizeList();
        DrawRaceText((GameText *)(watchedRacer * 164 + (int)&chocoboRacers[0].name), 6, 240, 88);
        FadeRaceScreen();
        DrawRaceScene();
    }
}

/* WHAT IT DOES: Draws a number on the screens of the race with 320 by 240 points.
 * HOW: Draws digit by digit from the right, 12 points apart; each digit is 16 points wide in
 *      the sprite.
 * Entry: the number, and the right place of its last digit.
 * Exit: nothing. */
/* @implements 0x0076CD3C ff7 DrawRaceNumberSmall */
void DrawRaceNumberSmall(u32 number, int right, s16 top)
{
    int pictures[2];
    u16 digitSourceX;
    float curDigitSourceU[2];
    s16 digitPlaces[386];
    int digit;
    int position;
    int finished;

    finished = 0;
    raceDrawCount++;
    if (!number) {
        position = 0;
        *(Block72 *)((char *)pictures + position * 72) = *(Block72 *)betDigitSmall;
        *(s16 *)((char *)digitPlaces + position * 72) = right;
        *(s16 *)((char *)digitPlaces + position * 72 + 2) = top;
        DrawRacePicture((RacePicture *)pictures);
        raceDrawCount++;
    } else {
        for (position = 0; position < 11 && !finished; position++) {
            *(Block72 *)((char *)pictures + position * 72) = *(Block72 *)betDigitSmall;
            digit = number % 10;
            *(s16 *)((char *)digitPlaces + position * 72) = right - position * 12;
            *(s16 *)((char *)digitPlaces + position * 72 + 2) = top;
            if (number) {
                *(s16 *)((char *)&digitSourceX + position * 72) = digit * 16 + 8;
                *(float *)((char *)curDigitSourceU + position * 72) = (float)*(u16 *)((char *)&digitSourceX + position * 72) / 256.0f;
            } else {
                finished = 1;
            }
            if (number > 0) {
                number /= 10;
                DrawRacePicture((RacePicture *)((int)pictures + position * 72));
                raceDrawCount++;
            }
        }
    }
}

/* WHAT IT DOES: Draws a number on the screens of the race with 640 by 480 points.
 * HOW: Draws digit by digit from the right, 12 points apart. The digits 7 to 9 lie in another
 *      part of the sprite than 0 to 6.
 * Entry: the number, and the right place of its last digit.
 * Exit: nothing. */
/* @implements 0x0076CEDB ff7 DrawRaceNumberLarge */
void DrawRaceNumberLarge(u32 number, int right, s16 top)
{
    int pictures[2];
    u16 digitSourceX;
    float curDigitSourceU[2];
    s16 digitPlaces[386];
    int digit;
    int position;
    int finished;

    finished = 0;
    raceDrawCount++;
    if (!number) {
        position = 0;
        *(Block72 *)((char *)pictures + position * 72) = *(Block72 *)betDigitLowLarge;
        *(s16 *)((char *)digitPlaces + position * 72) = right;
        *(s16 *)((char *)digitPlaces + position * 72 + 2) = top;
        DrawRacePicture((RacePicture *)pictures);
        raceDrawCount++;
    } else {
        for (position = 0; position < 11 && !finished; position++) {
            digit = number % 10;
            if (digit < 7) {
                *(Block72 *)((char *)pictures + position * 72) = *(Block72 *)betDigitLowLarge;
            } else {
                *(Block72 *)((char *)pictures + position * 72) = *(Block72 *)betDigitHighLarge;
            }
            *(s16 *)((char *)digitPlaces + position * 72) = right - position * 12;
            *(s16 *)((char *)digitPlaces + position * 72 + 2) = top;
            if (number) {
                if (digit < 7) {
                    *(s16 *)((char *)&digitSourceX + position * 72) = digit * 32 + 16;
                } else {
                    *(s16 *)((char *)&digitSourceX + position * 72) = (digit - 7) * 32 + 120;
                }
                *(float *)((char *)curDigitSourceU + position * 72) = (float)*(u16 *)((char *)&digitSourceX + position * 72) / 256.0f;
            } else {
                finished = 1;
            }
            if (number > 0) {
                number /= 10;
                DrawRacePicture((RacePicture *)((int)pictures + position * 72));
                raceDrawCount++;
            }
        }
    }
}

/* WHAT IT DOES: Shows a racer on the betting screen: chocobo and rider, turning and running.
 * HOW: A racer of personality 2 runs with the sprint animation. Every other two frames the turn
 *      goes on by one. While R2 is held, a second pad could turn and move the model, but its
 *      bits are never set.
 * Entry: the number of the racer.
 * Exit: nothing. */
/* @implements 0x0076D0BD ff7 ShowPaddockRacer */
void ShowPaddockRacer(int racer)
{
    int notUsed[18];
    RaceModel *rider;
    int oneNotUsed[4];
    RaceModel *curChocoboModel;
    int unusedStore[16];
    ChocoboRacer *current;
    int spare;
    int myPadBits;
    int thisUnused;
    int animation;
    int unused[8];

    current = &chocoboRacers[racer];
    if (current->personality == 2) {
        animation = 1;
    } else {
        animation = 0;
    }
    curChocoboModel = (RaceModel *)((int)raceModels + current->chocoboModel * 60);
    rider = (RaceModel *)((int)raceModels + current->riderModel * 60);
    if (raceButtons & 2) {
        myPadBits = raceButtons >> 16;
        if (myPadBits & 0x8000) {
            paddockTurn++;
        }
        if (myPadBits & 0x2000) {
            paddockTurn--;
        }
        if (myPadBits & 0x1000) {
            paddockAngleX++;
        }
        if (myPadBits & 0x4000) {
            paddockAngleX--;
        }
        if (myPadBits & 4) {
            paddockAngleZ++;
        }
        if (myPadBits & 1) {
            paddockAngleZ--;
        }
        if (myPadBits & 8) {
            paddockZ -= 20;
            if (paddockZ < 150) {
                paddockZ = 150;
            }
        }
        if (myPadBits & 2) {
            paddockZ += 20;
            if (paddockZ > 0x800) {
                paddockZ = 0x800;
            }
        }
        if (myPadBits & 0x80) {
            paddockX -= 20;
            if (paddockX < -0x400) {
                paddockX = -0x400;
            }
        }
        if (myPadBits & 0x20) {
            paddockX += 20;
            if (paddockX > 0x400) {
                paddockX = 0x400;
            }
        }
        if (myPadBits & 0x10) {
            paddockY -= 20;
            if (paddockY < -0x400) {
                paddockY = -0x400;
            }
        }
        if (myPadBits & 0x40) {
            paddockY += 20;
            if (paddockY > 0x400) {
                paddockY = 0x400;
            }
        }
        if (myPadBits & 0x100) {
            ResetPaddockPlace();
        }
    } else if (raceFrameCount & 2) {
        paddockTurn++;
    }
    curChocoboModel->angleX = 256 - paddockAngleX;
    rider->angleX = curChocoboModel->angleX;
    curChocoboModel->angleY = 256 - paddockTurn;
    rider->angleY = curChocoboModel->angleY;
    curChocoboModel->angleZ = 256 - paddockAngleZ;
    rider->angleZ = curChocoboModel->angleZ;
    rider->y = curChocoboModel->y;
    rider->turnedAround = 0;
    curChocoboModel->turnedAround = 0;
    paddockAnimationTime += 256;
    if (paddockAnimationTime >> 8 >= curChocoboModel->frameCount) {
        paddockAnimationTime &= 0xff;
    }
    curChocoboModel->lastAnimation = curChocoboModel->animation;
    rider->lastAnimation = rider->animation;
    curChocoboModel->animation = animation;
    curChocoboModel->frame = paddockAnimationTime >> 8;
    rider->animation = animation;
    rider->frame = paddockAnimationTime >> 8;
    PrepareRaceModel(curChocoboModel);
    PrepareRaceModel(rider);
}

/* WHAT IT DOES: Draws three prizes for the race and deals them to the fifteen betting cards.
 * HOW: Takes prizes at random from the list of the class until three different ones are found;
 *      some need the story to be far enough, and only one rare one is taken. The first list
 *      entry is the length of the list. The prizes are sorted from the higher number to the
 *      lower, and the rare one is put last. The first is dealt to seven cards, the second to
 *      five, the third to three, and the cards are mixed. Then all cards are laid face down and
 *      the pictures of the cards, the pairs and the prizes are set up.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076D45E ff7 SetUpBettingCards */
void SetUpBettingCards(void)
{
    int secondPick;
    int ownFirstPick;
    int theCardSwap;
    int prizeSwap;
    int pick;
    int thisHaveRare;
    int rarePrize;
    int prizeCount;
    int row;
    int columnHeld;
    int *listNow;
    int cardPrizes[15];
    int dealtKinds[15];

    row = 0;
    switch (raceClass) {
    case 0:
        racePrizeList = (RacePrizeEntry *)prizesClassC;
        break;
    case 1:
        racePrizeList = (RacePrizeEntry *)prizesClassB;
        break;
    case 2:
        racePrizeList = (RacePrizeEntry *)prizesClassA;
        break;
    case 3:
        racePrizeList = (RacePrizeEntry *)prizesClassS;
    }
    listNow = (int *)racePrizeList;
    prizeCount = *listNow;
    racePrizeList++;
    columnHeld = 0;
    racePrize3 = -1;
    racePrize2[0] = racePrize3;
    racePrize1[0] = racePrize2[0];
    thisHaveRare = 0;
    rarePrize = -1;
    while (columnHeld != 3) {
        pick = rand() % prizeCount;
        if (racePrizeList[pick].prize == racePrize1[0] || (racePrizeList[pick].prize == racePrize2[0] || racePrizeList[pick].prize == racePrize3)) {
            continue;
        }
        if (racePrizeList[pick].onlyLate) {
            if (thisHaveRare && racePrizeList[pick].rare) {
                continue;
            }
            if (raceLatePrizes) {
                racePrize1[columnHeld] = racePrizeList[pick].prize;
                columnHeld++;
            }
            if (racePrizeList[pick].rare) {
                rarePrize = racePrizeList[pick].prize;
                thisHaveRare = -1;
            }
        } else {
            if (thisHaveRare && racePrizeList[pick].rare) {
                continue;
            }
            racePrize1[columnHeld] = racePrizeList[pick].prize;
            columnHeld++;
            if (racePrizeList[pick].rare) {
                rarePrize = racePrizeList[pick].prize;
                thisHaveRare = -1;
            }
        }
        if (columnHeld >= 3) {
            break;
        }
    }
    for (columnHeld = 0; columnHeld < 3; columnHeld++) {
        for (row = 0; row < 2; row++) {
            if (racePrize1[row] > racePrize2[row]) {
                prizeSwap = racePrize1[row];
                racePrize1[row] = racePrize2[row];
                racePrize2[row] = prizeSwap;
            }
        }
    }
    if (rarePrize != -1) {
        if (racePrize1[0] == rarePrize) {
            racePrize1[0] = racePrize3;
            racePrize3 = rarePrize;
        } else if (racePrize2[0] == rarePrize) {
            racePrize2[0] = racePrize3;
            racePrize3 = rarePrize;
        }
    }
    for (columnHeld = 0; columnHeld < 7; columnHeld++) {
        cardPrizes[columnHeld] = racePrize1[0];
        dealtKinds[columnHeld] = 0;
    }
    for (columnHeld = 7; columnHeld < 12; columnHeld++) {
        cardPrizes[columnHeld] = racePrize2[0];
        dealtKinds[columnHeld] = 1;
    }
    for (columnHeld = 12; columnHeld < 15; columnHeld++) {
        cardPrizes[columnHeld] = racePrize3;
        dealtKinds[columnHeld] = 2;
    }
    for (columnHeld = 0; columnHeld < 100; columnHeld++) {
        ownFirstPick = rand() % 15;
        secondPick = rand() % 15;
        theCardSwap = cardPrizes[ownFirstPick];
        cardPrizes[ownFirstPick] = cardPrizes[secondPick];
        cardPrizes[secondPick] = theCardSwap;
        theCardSwap = dealtKinds[ownFirstPick];
        dealtKinds[ownFirstPick] = dealtKinds[secondPick];
        dealtKinds[secondPick] = theCardSwap;
    }
    for (row = 0; row < 3; row++) {
        for (columnHeld = 0; columnHeld < 5; columnHeld++) {
            *(s16 *)((char *)betCards + columnHeld * 24 + row * 8) = 0;
            *(u8 *)((char *)betCards + columnHeld * 24 + row * 8 + 2) = 0;
            *(u8 *)((char *)betCards + columnHeld * 24 + row * 8 + 3) = 0;
            *(u8 *)((char *)betCards + columnHeld * 24 + row * 8 + 6) = cardPrizes[(columnHeld + row * 5)];
            *(u8 *)((char *)betCards + columnHeld * 24 + row * 8 + 7) = dealtKinds[(columnHeld + row * 5)];
            *(u8 *)((char *)betCards + columnHeld * 24 + row * 8 + 5) = 2;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72) = 4;
            *(u8 *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 6) = 128;
            *(u8 *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 5) = 128;
            *(u8 *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 4) = 128;
            *(s16 *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 10) = 0;
            *(s16 *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 8) = 0;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 16) = 0;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 12) = 0;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 36) = 0x3f749ba6;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 48) = 0;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 44) = 34;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 40) = 34;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 56) = 0x3f080000;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 52) = 0x3f080000;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 64) = 0x42080000;
            *(int *)((char *)betCardBacks + columnHeld * 216 + row * 72 + 60) = 0x42080000;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72) = 11;
            *(u8 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 6) = 128;
            *(u8 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 5) = 128;
            *(u8 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 4) = 128;
            *(s16 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 8) = columnHeld * 34;
            *(s16 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 10) = row * 34 + 17;
            *(float *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 12) = (float)*(u16 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 8) / 256.0f;
            *(float *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 16) = (float)*(u16 *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 10) / 128.0f;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 36) = 0x3f71c433;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 48) = 0;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 44) = 34;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 40) = 34;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 52) = 0x3e051eb8;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 56) = 0x3e8a3d71;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 64) = 0x42080000;
            *(int *)((char *)betCardPairs + columnHeld * 216 + row * 72 + 60) = 0x42080000;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72) = 9;
            *(u8 *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 6) = 128;
            *(u8 *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 5) = 128;
            *(u8 *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 4) = 128;
            *(s16 *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 8) = 0;
            *(s16 *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 10) = 0;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 12) = 0;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 16) = 0;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 36) = 0x3f6eecc0;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 48) = 0;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 44) = 34;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 40) = 34;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 52) = 0x3f07ae14;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 56) = 0x3e8a3d71;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 64) = 0x42080000;
            *(int *)((char *)betCardPrizes + columnHeld * 216 + row * 72 + 60) = 0x42080000;
        }
    }
    betGil = &partyGil;
    watchedRacer = 0;
}

/* WHAT IT DOES: Turns and draws the fifteen betting cards of the race, three rows of five, on
 *      the betting screen and the result screen.
 * HOW: The order at +5 of a card (1 or 2, -1 for none) says which of its two sides is wanted.
 *      The state at +0 then changes the width at +2 by two a frame, down to 0 and up to 16
 *      again with the other side. The four corners are worked out from the width, so that the
 *      card seems to turn. The pair of racers is drawn at the same corners, and the prize when
 *      +3 is set. The card under the cursor blinks.
 * Entry: nonzero when, with the player in the race, the cards of the pairs with the first racer
 *        are to turn to side 1.
 * Exit: nothing; the cards' states and pictures are changed. */
/* @implements 0x0076DFA4 ff7 TurnBettingCards */
void TurnBettingCards(int turnPlayerCards)
{
    int theRow;
    int column;

    for (theRow = 0; theRow < 3; theRow++) {
        for (column = 0; column < 5; column++) {
            switch (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 5)) {
            case -1:
                break;
            case 1:
                switch ((u32)*(s16 *)((char *)betCards + column * 24 + theRow * 8)) {
                case 0:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) = 0;
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 4;
                    break;
                case 1:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 5) = 255;
                    break;
                case 2:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) = 16;
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 5;
                    break;
                case 3:
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 4;
                    break;
                case 6:
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 5;
                }
                break;
            case 2:
                switch ((u32)*(s16 *)((char *)betCards + column * 24 + theRow * 8)) {
                case 0:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) = 0;
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 6;
                    break;
                case 1:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) = 16;
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 3;
                    break;
                case 2:
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 5) = 255;
                    break;
                case 4:
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 3;
                    break;
                case 5:
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 6;
                }
            }
            switch ((u32)*(s16 *)((char *)betCards + column * 24 + theRow * 8)) {
            case 3:
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 4) = 0;
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) -= 2;
                if (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) <= 0) {
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 0;
                }
                break;
            case 4:
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 4) = 0;
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) += 2;
                if (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) >= 16) {
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 1;
                }
                break;
            case 5:
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 4) = 255;
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) -= 2;
                if (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) <= 0) {
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 0;
                }
                break;
            case 6:
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 4) = 255;
                *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 2) += 2;
                if (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) >= 16) {
                    *(s16 *)((char *)betCards + column * 24 + theRow * 8) = 2;
                }
            }
            *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 20) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 28) = column * 34 + 23 - *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) * 16 / 16;
            *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 24) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 32) = column * 34 + *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) * 16 / 16 + 23;
            if (playerInRace && turnPlayerCards) {
                if (!winnerPairs[theRow * 5 + column].lowRacer || !winnerPairs[theRow * 5 + column].highRacer) {
                    *(u8 *)((char *)betCards + column * 24 + theRow * 8 + 5) = 1;
                }
            } else if (column == betColumn && (theRow == betRow && betCursorShown)) {
                *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 4) = *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 6) = *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 5) = betBlinkCount & 8 ? 176 : 80;
            } else {
                *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 6) = 128;
                *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 5) = 128;
                *(u8 *)((char *)betCardBacks + column * 216 + theRow * 72 + 4) = 128;
            }
            if (!*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 4)) {
                *(int *)((char *)betCardBacks + column * 216 + theRow * 72) = 5;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 22) = theRow * 34 + 41 - *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 4;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 26) = theRow * 34 + *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 37;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 30) = theRow * 34 + *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 71;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 34) = theRow * 34 + 75 - *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 4;
            } else {
                *(int *)((char *)betCardBacks + column * 216 + theRow * 72) = 4;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 22) = theRow * 34 + *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 37;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 26) = theRow * 34 + 41 - *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 4;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 30) = theRow * 34 + 75 - *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 4;
                *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 34) = theRow * 34 + *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 2) / 4 + 71;
            }
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 20) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 20);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 24) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 24);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 28) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 28);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 32) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 32);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 22) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 22);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 26) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 26);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 30) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 30);
            *(s16 *)((char *)betCardPairs + column * 216 + theRow * 72 + 34) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 34);
            DrawCornerRacePicture((RaceCornerPicture *)((int)&betCardBacks[0].sprite + column * 216 + theRow * 72));
            if (raceSoftwareCards) {
                DrawCardShade((RaceCardShadePicture *)((int)&betCardBacks[0].sprite + column * 216 + theRow * 72));
            }
            DrawCornerRacePicture((RaceCornerPicture *)((int)&betCardPairs[0].sprite + column * 216 + theRow * 72));
            if (*(s8 *)((char *)betCards + column * 24 + theRow * 8 + 3)) {
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 20) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 20);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 24) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 24);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 28) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 28);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 32) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 32);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 22) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 22);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 26) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 26);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 30) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 30);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 34) = *(s16 *)((char *)betCardBacks + column * 216 + theRow * 72 + 34);
                *(s16 *)((char *)betCardPrizes + column * 216 + theRow * 72 + 10) = *(s8 *)((char *)betCards + column * 24 + theRow * 8 + 7) * 34;
                switch (*(u8 *)((char *)betCards + column * 24 + theRow * 8 + 7)) {
                case 1:
                    *(int *)((char *)betCardPrizes + column * 216 + theRow * 72 + 16) = 0x3e8a3d71;
                    break;
                case 2:
                    *(int *)((char *)betCardPrizes + column * 216 + theRow * 72 + 16) = 0x3f07ae14;
                    break;
                default:
                    *(int *)((char *)betCardPrizes + column * 216 + theRow * 72 + 16) = 0;
                }
                DrawCornerRacePicture((RaceCornerPicture *)((int)&betCardPrizes[0].sprite + column * 216 + theRow * 72));
            }
        }
    }
}

/* WHAT IT DOES: Starts the result screen of the race.
 * HOW: Fades the music, silences the effects, starts the screen's own music, and finds the card
 *      that stands for the first two racers, whatever their order.
 * Entry: nothing.
 * Exit: nothing; the winning pair and the place of its card are set. */
/* @implements 0x0076EBEC ff7 StartResultScreen */
void StartResultScreen(void)
{
    u16 index;

    betCursorShown = -1;
    resultFrames = 0;
    raceSound->command = 193;
    raceSound->value1 = 30;
    raceSound->value2 = 30;
    RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
    StopRaceSounds();
    raceFadeStep = -16;
    raceFadeLevel = 255;
    betClearedValue = 0;
    raceSound->command = 16;
    raceSound->value1 = 0;
    RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
    for (index = 0; index < 6; index++) {
        if (chocoboRacers[index].place == 1) {
            pairLowRacer = index;
            firstRacer = pairLowRacer;
        }
        if (chocoboRacers[index].place == 2) {
            pairHighRacer = index;
        }
    }
    if (pairLowRacer > pairHighRacer) {
        index = pairLowRacer;
        pairLowRacer = pairHighRacer;
        pairHighRacer = index;
    }
    for (index = 0; index < 16; index++) {
        if (pairLowRacer == winnerPairs[index].lowRacer && pairHighRacer == winnerPairs[index].highRacer) {
            break;
        }
    }
    if (index == 16) {
        index = 0;
    }
    betColumn = winnerPairs[index].column;
    betRow = winnerPairs[index].row;
}

/* WHAT IT DOES: Runs a frame of the result screen: the order of the racers, the cards and the
 *      prize.
 * HOW: Writes the names of the racers by their places with their numbers. After 10 frames all
 *      cards turn over with a sound. After 30 frames, when the player rode and did not win, all
 *      cards are turned to the losing side. After 110 frames they turn over again, and at 115
 *      the prizes appear and the winning card is looked at: when it was bet on, the prize is
 *      stored for the field script, and in any case the place of the first racer. From frame
 *      160 on a button fades the screen out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076EE0D ff7 RunResultScreen */
void RunResultScreen(void)
{
    int row4Value;
    int columnLastHere;
    int rowThird;
    int columnThird;
    int oneRowSecond;
    int columnSecondHere;
    int rowFirst;
    int curColumnFirst;
    int racerIndex;
    int notUsed;
    int place;
    int unused;

    raceDrawCount = 0;
    TurnBettingCards(0);
    for (place = 0; place < 6; place++) {
        for (racerIndex = 0; racerIndex < 6; racerIndex++) {
            if (chocoboRacers[racerIndex].place == place + 1) {
                DrawRaceText((GameText *)(racerIndex * 164 + (int)&chocoboRacers[0].name), 7, 220, resultRowY[place]);
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].x2 = 298;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].x0 = 298;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].x3 = 314;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].x1 = 314;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y2 = resultRowY[place];
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y0 = resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y2;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y3 = resultRowY[place] + 16;
                resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y1 = resultNumberCorners[chocoboRacers[racerIndex].chocoboModel].y3;
                DrawRacePicture((RacePicture *)(chocoboRacers[racerIndex].chocoboModel * 72 + (int)resultNumberPictures));
                raceDrawCount++;
            }
        }
    }
    if (resultFrames == 10) {
        raceSound->command = 40;
        raceSound->value1 = 64;
        raceSound->value2 = 132;
        RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
    }
    if (resultFrames == 10) {
        for (rowFirst = 0; rowFirst < 3; rowFirst++) {
            for (curColumnFirst = 0; curColumnFirst < 5; curColumnFirst++) {
                *(u8 *)((char *)betCards + curColumnFirst * 24 + rowFirst * 8 + 5) = *(s8 *)((char *)betCards + curColumnFirst * 24 + rowFirst * 8 + 4) ? 1 : 2;
            }
        }
    }
    if (resultFrames == 30 && (playerInRace && firstRacer != chocoboRacers[0].chocoboModel)) {
        for (oneRowSecond = 0; oneRowSecond < 3; oneRowSecond++) {
            for (columnSecondHere = 0; columnSecondHere < 5; columnSecondHere++) {
                *(u8 *)((char *)betCards + columnSecondHere * 24 + oneRowSecond * 8 + 5) = 1;
            }
        }
    }
    if (resultFrames == 110) {
        for (rowThird = 0; rowThird < 3; rowThird++) {
            for (columnThird = 0; columnThird < 5; columnThird++) {
                *(u8 *)((char *)betCards + columnThird * 24 + rowThird * 8 + 5) = *(s8 *)((char *)betCards + columnThird * 24 + rowThird * 8 + 4) ? 1 : 2;
            }
        }
    }
    if (resultFrames == 115) {
        for (row4Value = 0; row4Value < 3; row4Value++) {
            for (columnLastHere = 0; columnLastHere < 5; columnLastHere++) {
                *(u8 *)((char *)betCards + columnLastHere * 24 + row4Value * 8 + 3) = 255;
            }
        }
        if (*(s8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 4)) {
            racePrizeResult = racePrizeCodes[*(u8 *)((char *)betCards + betColumn * 24 + betRow * 8 + 6)].code;
        }
        racePlaceResult = chocoboRacers[0].place - 1;
    }
    resultFrames++;
    raceFrameCount++;
    betBlinkCount += 2;
    JoinRaceButtons();
    if (raceButtons != lastRaceButtons && (raceButtons & 0x8f0 && resultFrames >= 160)) {
        raceFadeStep = 16;
    }
    if (raceFadeLevel > 255 && raceFadeStep > 0) {
        raceFadeStep = 0;
        raceSound->command = 193;
        raceSound->value1 = 30;
        raceSound->value2 = 30;
        RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
        raceStage = 6;
    }
    if (raceStage == 5) {
        DrawTexturedRacePicture((RaceTexturedPicture *)betBackgroundLeft);
        DrawTexturedRacePicture((RaceTexturedPicture *)betBackgroundRight);
        for (place = 0; place < 9; place++) {
            DrawRacePicture((RacePicture *)(resultPanels + place * 72));
            raceDrawCount++;
        }
        for (place = 0; place < 11; place++) {
            DrawRacePicture((RacePicture *)(resultTexts + place * 72));
            raceDrawCount++;
        }
        pairDigits[pairLowRacer].x0 = 213;
        pairDigits[pairLowRacer].y0 = 10;
        DrawRacePicture((RacePicture *)((int)pairDigits + pairLowRacer * 72));
        raceDrawCount++;
        pairDigits[pairHighRacer].x0 = 243;
        pairDigits[pairHighRacer].y0 = 10;
        DrawRacePicture((RacePicture *)((int)pairDigits + pairHighRacer * 72));
        raceDrawCount++;
        raceDrawCount++;
        DrawPrizeList();
        FadeRaceScreen();
        DrawRaceScene();
    }
}

/* WHAT IT DOES: Writes the three prizes of the race under the cards, each with its mark.
 * HOW: Takes the names from the table of prizes; each mark stands 21 points under the one
 *      before.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076F47D ff7 DrawPrizeList */
void DrawPrizeList(void)
{
    int mark;

    DrawRaceText((GameText *)(racePrize1[0] * 16 + (int)racePrizeNames), 14, 37, 172);
    DrawRaceText((GameText *)(racePrize2[0] * 16 + (int)racePrizeNames), 14, 37, 192);
    DrawRaceText((GameText *)(racePrize3 * 16 + (int)racePrizeNames), 14, 37, 212);
    for (mark = 0; mark < 3; mark++) {
        prizeMarkCorners[mark].x2 = 15;
        prizeMarkCorners[mark].x0 = 15;
        prizeMarkCorners[mark].y1 = mark * 21 + 169;
        prizeMarkCorners[mark].y0 = prizeMarkCorners[mark].y1;
        prizeMarkCorners[mark].x3 = 31;
        prizeMarkCorners[mark].x1 = 31;
        prizeMarkCorners[mark].y3 = mark * 21 + 185;
        prizeMarkCorners[mark].y2 = prizeMarkCorners[mark].y3;
        DrawRacePicture((RacePicture *)(mark * 72 + (int)prizeMarkPictures));
        raceDrawCount++;
    }
}

/* WHAT IT DOES: Writes a text on the screens of the race.
 * HOW: Doubles the place for 640 by 480 and moves it below the margin; the colour is always 7
 *      and the colour that was asked for is not used.
 * Entry: the text in the game's own letters, the colour, and the place in the 320 by 240
 *        layout.
 * Exit: nothing. */
/* @implements 0x0076F5CB ff7 DrawRaceText */
void DrawRaceText(GameText *text, int colour, int left, int top)
{
    if (raceScreenSize == 2) {
        DrawMenuText(left * 2, top * 2 + 8, (char *)text, 7, 0x3ee147ae);
    } else {
        DrawMenuTextLow(left, top + 4, (char *)text, 7, 0x3ee147ae);
    }
}

/* WHAT IT DOES: Draws the fade over the screen and moves it on.
 * HOW: Draws a black rectangle with the present darkness, then adds the step. The darkness
 *      stays between 0 and 256, and at 0 the step stops.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0076F61A ff7 FadeRaceScreen */
void FadeRaceScreen(void)
{
    if (raceFadeLevel) {
        raceFadeBlue = raceFadeLevel;
        raceFadeGreen = raceFadeBlue;
        raceFadeDarkness = raceFadeGreen;
        DrawRaceFade((RaceFadePicture *)raceFadePicture);
    }
    raceFadeLevel += raceFadeStep;
    if (raceFadeLevel < 0) {
        raceFadeLevel = 0;
        raceFadeStep = 0;
    } else if (raceFadeLevel > 256) {
        raceFadeLevel = 256;
    }
}
