#include "game.h"

/* WHAT IT DOES: Sets the start values of the magic menu.
 * HOW: Chooses the window places for the screen size, sets up the five cursors and takes over
 *      the member the other screens show. For each member it also clears the uses of the All
 *      materia on every spell that cannot go to one or to all targets at will (flags 4 and 8
 *      must both be set).
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00706E10 ff7 OpenMagicMenu */
void OpenMagicMenu(void)
{
    MagicMenuSpell *spells;
    int place;
    int partyPlace;

    if (isLowResolution != 1) {
        magicRects = (MenuRects *)magicWindowRects;
    } else {
        magicRects = (MenuRects *)magicWindowRectsLow;
    }
    InitMenuCursor((MenuCursor *)magicKindCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)magicTargetCursor, 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, 0, 1, 0, 0);
    InitMenuCursor((MenuCursor *)&magicSpellColumn, 0, 0, 3, 7, 0, 0, 3, 18, 0, 0, 2, 0, 0, 1);
    InitMenuCursor((MenuCursor *)&magicSummonColumn, 0, 0, 2, 7, 0, 0, 2, 8, 0, 0, 2, 0, 0, 1);
    InitMenuCursor((MenuCursor *)&magicSkillColumn, 0, 0, 2, 7, 0, 0, 2, 12, 0, 0, 2, 0, 0, 1);
    magicMenuState = 0;
    magicMember = menuMember;
    for (partyPlace = 0; partyPlace < 3; partyPlace++) {
        spells = (MagicMenuSpell *)(partyPlace * 0x440 + (int)memberMagicLists);
        for (place = 0; place < 56; place++) {
            if (spells[place].ability != 255 && (spells[place].allCount && (!(spells[place].targetFlags & 4) || !(spells[place].targetFlags & 8)))) {
                spells[place].allCount = 0;
            }
        }
    }
}

/* WHAT IT DOES: Draws the magic menu and handles its input, for one frame.
 * HOW: magicMenuState is the step: 0 choose magic, summons or enemy skills, 1 who gets the
 *      spell, 2 the list of magic, 3 the list of summons, 4 the list of enemy skills. The
 *      drawing stands there twice, for the 640 by 480 and the 320 by 240 screen, with the cost,
 *      the added abilities and the description of the entry under the cursor. Six spells work
 *      here. 0, 1 and 2 give back 110, 660 or 1760 HP and six times the sum of the caster's
 *      magic attack and level; 51 gives back all HP; 7 brings a member back with a quarter of
 *      the HP, 8 with all of them. When a materia lets the spell go to all, left, right and the
 *      buttons 4 and 8 switch between one member and all. For all, 0 to 2 give two thirds, 7 an
 *      eighth and 8 5000 HP; 51 has no case and does nothing. For all, spell 7 takes the eighth
 *      from the highest HP of the member the cursor was on, not of the one it brings back.
 *      Character 10 pays no MP.
 * Entry: frame counter; its bit 1 makes the cursors that wait blink.
 * Exit: nothing. */
/* @implements 0x00706FBA ff7 RunMagicMenu */
void RunMagicMenu(int frame)
{
    int panelX;
    int entry;
    MagicScreenEntry *spells;
    int nameWidth;
    int visibleRows;
    int row;
    int columnHeld;
    int useful;
    int myMember;
    int effectCount;
    int panelRect[2];
    int colourHere;
    int curPanelY;

    if (isLowResolution != 1) {
        if (magicMenuState) {
            DrawMenuText(magicRects->window5X + 32, magicRects->window5Y + 13, (char *)(magicKindRow * 20 + (int)magicMenuTexts), 7, 0);
            DrawMenuWindow((MenuRects *)((int)magicRects + 40), 0.01f);
        } else {
            DrawMenuTitle(menuTitleNumber);
        }
        switch ((u32)magicMenuState) {
        case 0:
            DrawMenuHand(magicRects->window3X - 26, magicRects->window3Y + magicKindRow * 34 + 19, 0x3dcccccd);
            DrawMenuText(magicRects->window3X + 32, magicRects->window3Y + 13, magicMenuTexts, 7, 0x3dced917);
            if (ownedMagicKinds & 1) {
                DrawMenuText(magicRects->window3X + 32, magicRects->window3Y + 47, summonMenuText, 7, 0x3dced917);
            }
            if (ownedMagicKinds & 2) {
                DrawMenuText(magicRects->window3X + 32, magicRects->window3Y + 81, enemySkillMenuText, 7, 0x3dced917);
            }
            DrawMenuWindow((MenuRects *)((int)magicRects + 24), 0.111f);
            break;
        case 1:
        case 2:
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberMagicLists);
            entry = magicSpellColumn + magicSpellRow * 3 + magicSpellFirstRow * 3;
            if (magicMenuState == 1) {
                panelX = 167;
                curPanelY = 107;
                if (magicOnAll) {
                    DrawMenuHand(panelX, curPanelY + frame % 3 * 120 + 60, 0);
                } else {
                    DrawMenuHand(panelX, curPanelY + magicTargetMember * 120 + 60, 0);
                }
                for (myMember = 0; myMember < 3; myMember++) {
                    if (partyMembers[myMember] != 255) {
                        DrawMemberSummary(panelX + 128, curPanelY + myMember * 120 + 11, myMember, 0x3c24052d);
                        DrawPartyPortrait(panelX + 35, curPanelY + myMember * 120 + 11, myMember, 0x3c24052d);
                    }
                }
                nameWidth = GetTextWidth((char *)GetKernelText(0, spells[entry].ability, 8));
                DrawMenuText(panelX + 228 - nameWidth / 2, curPanelY - 30, (char *)GetKernelText(0, spells[entry].ability, 8), 7, 0);
                SetMenuRect((MenuRects *)panelRect, panelX + 154, curPanelY - 43, 154, 51);
                DrawMenuWindow((MenuRects *)panelRect, 0.0f);
                SetMenuRect((MenuRects *)panelRect, panelX, curPanelY, 293, 366);
                DrawMenuWindow((MenuRects *)panelRect, 0.1f);
                if (frame & 2) {
                    DrawMenuHand(magicRects->window2X + magicSpellColumn * 21 * 8 + 20, magicRects->window2Y + magicSpellRow * 36 + 24, 0x3de353f8);
                }
            } else {
                DrawMenuHand(magicRects->window2X + magicSpellColumn * 21 * 8 + 20, magicRects->window2Y + magicSpellRow * 36 + 24, 0);
            }
            if (spells[entry].ability != 255) {
                DrawMenuText(27, magicRects->window1Y + 13, (char *)GetKernelText(0, spells[entry].ability, 0), 7, 0x3e4ccccd);
            }
            DrawMenuText(magicRects->x + 227, magicRects->y + 21, addedAbilityText, 5, 0x3dced917);
            effectCount = 0;
            if (spells[entry].ability != 255) {
                for (myMember = 0; myMember < 8; myMember++) {
                    switch (myMember) {
                    case 0:
                        if (spells[entry].allCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    case 1:
                        if (spells[entry].quadraCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    default:
                        if (myMember == 7) {
                            if (spells[entry].addedEffects >> 5 & 7) {
                                colourHere = 7;
                            } else {
                                colourHere = 0;
                            }
                        } else if (spells[entry].addedEffects & 1 << myMember - 2) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                    }
                    if (colourHere) {
                        DrawMenuText(magicRects->x + effectCount / 4 * 120 + 248, magicRects->y + (effectCount & 3) * 26 + 45, (char *)((myMember + 4) * 20 + (int)magicMenuTexts), 7, 0x3e4ccccd);
                        if (!myMember) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 307, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].allCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSprite(magicRects->x + effectCount / 4 * 120 + 344, magicRects->y + (effectCount & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 1) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 307, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].quadraCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSprite(magicRects->x + effectCount / 4 * 120 + 344, magicRects->y + (effectCount & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 7) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 315, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].addedEffects >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        effectCount++;
                    }
                }
                if (!effectCount) {
                    DrawMenuText(magicRects->x + 257, magicRects->y + 56, noAbilityText, 7, 0x3dced917);
                }
            }
            DrawMenuSprite(magicRects->window4X + 27, magicRects->window4Y + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZeros(magicRects->window4X + 40, magicRects->window4Y + 77, spells[entry].mpCost, 3, 7, 0);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 18;
            magicBarFirstRow = magicSpellFirstRow;
            magicBarX = 618;
            magicBarY = magicRects->window2Y + 9;
            magicBarWidth = 17;
            magicBarHeight = magicRects->window2Height - 15;
            DrawScrollBar((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClip(0, magicRects->window2Y + 9, 640, magicRects->window2Height - 15);
            if (magicSpellScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 3; columnHeld++) {
                    switch ((u32)spells[columnHeld + magicSpellFirstRow * 3 + row * 3].ability) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        colourHere = 7;
                        break;
                    default:
                        colourHere = 0;
                    }
                    if (spells[columnHeld + magicSpellFirstRow * 3 + row * 3].ability != 255) {
                        DrawMenuText(columnHeld * 21 * 8 + 77, magicRects->window2Y + 17 + row * 36 + magicSpellRowStep * 9, (char *)GetKernelText(0, spells[columnHeld + row * 3 + magicSpellFirstRow * 3].ability, 8), colourHere, 0x3e4ccccd);
                    }
                }
            }
            EndMenuClip();
            DrawMenuWindow((MenuRects *)((int)magicRects + 32), 0.1f);
            break;
        case 3:
            DrawMenuHand(magicRects->window2X + magicSummonColumn * 309, magicRects->window2Y + magicSummonRow * 36 + 24, 0);
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberSummonLists);
            entry = magicSummonRow * 2 + magicSummonColumn + magicSummonFirstRow * 2;
            if (spells[entry].ability != 255) {
                DrawMenuText(27, magicRects->window1Y + 13, (char *)GetKernelText(1, entry, 0), 7, 0x3e4ccccd);
            }
            DrawMenuText(magicRects->x + 227, magicRects->y + 21, addedAbilityText, 5, 0x3dced917);
            effectCount = 0;
            if (spells[entry].ability != 255) {
                for (myMember = 0; myMember < 8; myMember++) {
                    switch (myMember) {
                    case 0:
                        colourHere = 0;
                        break;
                    case 1:
                        if (spells[entry].quadraCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    default:
                        if (myMember == 7) {
                            if (spells[entry].addedEffects >> 5 & 7) {
                                colourHere = 7;
                            } else {
                                colourHere = 0;
                            }
                        } else if (spells[entry].addedEffects & 1 << myMember - 2) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                    }
                    if (colourHere && myMember) {
                        DrawMenuText(magicRects->x + effectCount / 4 * 120 + 248, magicRects->y + (effectCount & 3) * 26 + 45, (char *)((myMember + 4) * 20 + (int)magicMenuTexts), 7, 0x3e4ccccd);
                        if (!myMember) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 307, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].allCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSprite(magicRects->x + effectCount / 4 * 0x1fb8 + 344, magicRects->y + (effectCount & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 1) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 307, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].quadraCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSprite(magicRects->x + effectCount / 4 * 120 + 344, magicRects->y + (effectCount & 3) * 26 + 48, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 7) {
                            DrawNumber(magicRects->x + effectCount / 4 * 120 + 315, magicRects->y + (effectCount & 3) * 26 + 48, spells[entry].addedEffects >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        effectCount++;
                    }
                }
                if (!effectCount) {
                    DrawMenuText(magicRects->x + 246, magicRects->y + 56, noAbilityText, 7, 0x3dced917);
                }
            }
            DrawMenuSprite(magicRects->window4X + 27, magicRects->window4Y + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZeros(magicRects->window4X + 38, magicRects->window4Y + 77, spells[entry].mpCost, 3, 7, 0x3dced917);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 8;
            magicBarFirstRow = magicSummonFirstRow;
            magicBarX = 618;
            magicBarY = magicRects->window2Y + 9;
            magicBarWidth = 17;
            magicBarHeight = magicRects->window2Height - 15;
            DrawScrollBar((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClip(0, magicRects->window2Y + 9, 640, magicRects->window2Height - 15);
            if (magicSummonScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                    if (spells[row * 2 + columnHeld + magicSummonFirstRow * 2].ability != 255) {
                        DrawMenuText(columnHeld * 620 / 2 + 47, magicRects->window2Y + 17 + row * 36 + magicSummonRowStep * 9, (char *)GetKernelText(1, spells[row * 2 + columnHeld + magicSummonFirstRow * 2].ability, 8), 7, 0x3dced917);
                    }
                }
            }
            EndMenuClip();
            DrawMenuWindow((MenuRects *)((int)magicRects + 32), 0.1f);
            break;
        case 4:
            DrawMenuHand(magicRects->window2X + magicSkillColumn * 309, magicRects->window2Y + magicSkillRow * 36 + 24, 0);
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberEnemySkillLists);
            entry = magicSkillRow * 2 + magicSkillColumn + magicSkillFirstRow * 2;
            if (spells[entry].ability != 255) {
                DrawMenuText(27, magicRects->window1Y + 13, (char *)GetKernelText(2, entry, 0), 7, 0x3e4ccccd);
            }
            DrawMenuText(magicRects->x + 237, magicRects->y + 26, addedAbilityText, 5, 0x3dced917);
            if (spells[entry].ability != 255) {
                DrawMenuText(magicRects->x + 257, magicRects->y + 56, noAbilityText, 7, 0x3dced917);
            }
            DrawMenuSprite(magicRects->window4X + 27, magicRects->window4Y + 13, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZeros(magicRects->window4X + 40, magicRects->window4Y + 77, spells[entry].mpCost, 3, 7, 0x3dced917);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 12;
            magicBarFirstRow = magicSkillFirstRow;
            magicBarX = 618;
            magicBarY = magicRects->window2Y + 9;
            magicBarWidth = 17;
            magicBarHeight = magicRects->window2Height - 15;
            DrawScrollBar((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClip(0, magicRects->window2Y + 9, 640, magicRects->window2Height - 15);
            if (magicSkillScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                    if (spells[row * 2 + columnHeld + magicSkillFirstRow * 2].ability != 255) {
                        DrawMenuText(columnHeld * 618 / 2 + 47, magicRects->window2Y + 17 + row * 36 + magicSkillRowStep * 9, (char *)GetKernelText(2, spells[row * 2 + columnHeld + magicSkillFirstRow * 2].ability, 8), 7, 0x3dced917);
                    }
                }
            }
            EndMenuClip();
            DrawMenuWindow((MenuRects *)((int)magicRects + 32), 0.1f);
        }
        DrawMagicMenuHeader();
        DrawMenuWindow(magicRects, 0.3f);
        DrawMenuWindow((MenuRects *)((int)magicRects + 8), 0.305f);
        DrawMenuWindow((MenuRects *)((int)magicRects + 16), 0.4f);
    } else {
        if (magicMenuState) {
            DrawMenuTextLow(magicRects->window5X + 16, magicRects->window5Y + 7, (char *)(magicKindRow * 20 + (int)magicMenuTexts), 7, 0);
            DrawMenuWindowLow((MenuRects *)((int)magicRects + 40), 0.01f);
        } else {
            DrawMenuTitleLow(menuTitleNumber);
        }
        switch ((u32)magicMenuState) {
        case 0:
            DrawMenuHandLow(magicRects->window3X - 13, magicRects->window3Y + magicKindRow * 17 + 10, 0x3dcccccd);
            DrawMenuTextLow(magicRects->window3X + 16, magicRects->window3Y + 7, magicMenuTexts, 7, 0x3dced917);
            if (ownedMagicKinds & 1) {
                DrawMenuTextLow(magicRects->window3X + 16, magicRects->window3Y + 24, summonMenuText, 7, 0x3dced917);
            }
            if (ownedMagicKinds & 2) {
                DrawMenuTextLow(magicRects->window3X + 16, magicRects->window3Y + 41, enemySkillMenuText, 7, 0x3dced917);
            }
            DrawMenuWindowLow((MenuRects *)((int)magicRects + 24), 0.111f);
            break;
        case 1:
        case 2:
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberMagicLists);
            entry = magicSpellColumn + magicSpellRow * 3 + magicSpellFirstRow * 3;
            if (magicMenuState == 1) {
                panelX = 84;
                curPanelY = 54;
                if (magicOnAll) {
                    DrawMenuHandLow(panelX, curPanelY + frame % 3 * 60 + 30, 0);
                } else {
                    DrawMenuHandLow(panelX, curPanelY + magicTargetMember * 60 + 30, 0);
                }
                for (myMember = 0; myMember < 3; myMember++) {
                    if (partyMembers[myMember] != 255) {
                        DrawMemberSummaryLow(panelX + 64, curPanelY + myMember * 60 + 6, myMember, 0x3c24052d);
                        DrawPartyPortraitLow(panelX + 18, curPanelY + myMember * 60 + 6, myMember, 0x3c24052d);
                    }
                }
                nameWidth = GetTextWidthLow((char *)GetKernelText(0, spells[entry].ability, 8));
                DrawMenuTextLow(panelX + 114 - nameWidth / 2, curPanelY - 15, (char *)GetKernelText(0, spells[entry].ability, 8), 7, 0);
                SetMenuRect((MenuRects *)panelRect, panelX + 77, curPanelY - 22, 77, 26);
                DrawMenuWindowLow((MenuRects *)panelRect, 0.0f);
                SetMenuRect((MenuRects *)panelRect, panelX, curPanelY, 146, 183);
                DrawMenuWindowLow((MenuRects *)panelRect, 0.1f);
                if (frame & 2) {
                    DrawMenuHandLow(magicRects->window2X + magicSpellColumn * 11 * 8 + 10, magicRects->window2Y + magicSpellRow * 18 + 12, 0x3de353f8);
                }
            } else {
                DrawMenuHandLow(magicRects->window2X + magicSpellColumn * 11 * 8 + 10, magicRects->window2Y + magicSpellRow * 18 + 12, 0);
            }
            if (spells[entry].ability != 255) {
                DrawMenuTextLow(14, magicRects->window1Y + 7, (char *)GetKernelText(0, spells[entry].ability, 0), 7, 0x3e4ccccd);
            }
            DrawMenuTextLow(magicRects->x + 114, magicRects->y + 11, addedAbilityText, 5, 0x3dced917);
            effectCount = 0;
            if (spells[entry].ability != 255) {
                for (myMember = 0; myMember < 8; myMember++) {
                    switch (myMember) {
                    case 0:
                        if (spells[entry].allCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    case 1:
                        if (spells[entry].quadraCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    default:
                        if (myMember == 7) {
                            if (spells[entry].addedEffects >> 5 & 7) {
                                colourHere = 7;
                            } else {
                                colourHere = 0;
                            }
                        } else if (spells[entry].addedEffects & 1 << myMember - 2) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                    }
                    if (colourHere) {
                        DrawMenuTextLow(magicRects->x + effectCount / 4 * 60 + 124, magicRects->y + (effectCount & 3) * 13 + 23, (char *)((myMember + 4) * 20 + (int)magicMenuTexts), 7, 0x3e4ccccd);
                        if (!myMember) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 154, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].allCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSpriteLow(magicRects->x + effectCount / 4 * 60 + 173, magicRects->y + (effectCount & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 1) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 154, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].quadraCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSpriteLow(magicRects->x + effectCount / 4 * 60 + 173, magicRects->y + (effectCount & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 7) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 158, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].addedEffects >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        effectCount++;
                    }
                }
                if (!effectCount) {
                    DrawMenuTextLow(magicRects->x + 129, magicRects->y + 28, noAbilityText, 7, 0x3dced917);
                }
            }
            DrawMenuSpriteLow(magicRects->window4X + 14, magicRects->window4Y + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZerosLow(magicRects->window4X + 20, magicRects->window4Y + 39, spells[entry].mpCost, 3, 7, 0);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 18;
            magicBarFirstRow = magicSpellFirstRow;
            magicBarX = 309;
            magicBarY = magicRects->window2Y + 5;
            magicBarWidth = 9;
            magicBarHeight = magicRects->window2Height - 8;
            DrawScrollBarLow((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClipLow(0, magicRects->window2Y + 5, 320, magicRects->window2Height - 8);
            if (magicSpellScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 3; columnHeld++) {
                    switch ((u32)spells[columnHeld + magicSpellFirstRow * 3 + row * 3].ability) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        colourHere = 7;
                        break;
                    default:
                        colourHere = 0;
                    }
                    if (spells[columnHeld + magicSpellFirstRow * 3 + row * 3].ability != 255) {
                        DrawMenuTextLow(columnHeld * 11 * 8 + 39, magicRects->window2Y + 9 + row * 18 + magicSpellRowStep * 5, (char *)GetKernelText(0, spells[columnHeld + row * 3 + magicSpellFirstRow * 3].ability, 8), colourHere, 0x3e4ccccd);
                    }
                }
            }
            EndMenuClipLow();
            DrawMenuWindowLow((MenuRects *)((int)magicRects + 32), 0.1f);
            break;
        case 3:
            DrawMenuHandLow(magicRects->window2X + magicSummonColumn * 154, magicRects->window2Y + magicSummonRow * 18 + 12, 0);
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberSummonLists);
            entry = magicSummonRow * 2 + magicSummonColumn + magicSummonFirstRow * 2;
            if (spells[entry].ability != 255) {
                DrawMenuTextLow(14, magicRects->window1Y + 7, (char *)GetKernelText(1, entry, 0), 7, 0x3e4ccccd);
            }
            DrawMenuTextLow(magicRects->x + 114, magicRects->y + 11, addedAbilityText, 5, 0x3dced917);
            effectCount = 0;
            if (spells[entry].ability != 255) {
                for (myMember = 0; myMember < 8; myMember++) {
                    switch (myMember) {
                    case 0:
                        colourHere = 0;
                        break;
                    case 1:
                        if (spells[entry].quadraCount) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                        break;
                    default:
                        if (myMember == 7) {
                            if (spells[entry].addedEffects >> 5 & 7) {
                                colourHere = 7;
                            } else {
                                colourHere = 0;
                            }
                        } else if (spells[entry].addedEffects & 1 << myMember - 2) {
                            colourHere = 7;
                        } else {
                            colourHere = 0;
                        }
                    }
                    if (colourHere && myMember) {
                        DrawMenuTextLow(magicRects->x + effectCount / 4 * 60 + 124, magicRects->y + (effectCount & 3) * 13 + 23, (char *)((myMember + 4) * 20 + (int)magicMenuTexts), 7, 0x3e4ccccd);
                        if (!myMember) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 154, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].allCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSpriteLow(magicRects->x + effectCount / 4 * 60 + 173, magicRects->y + (effectCount & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 1) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 154, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].quadraCount, 3, 7, 0x3e4ccccd);
                            DrawMenuSpriteLow(magicRects->x + effectCount / 4 * 60 + 173, magicRects->y + (effectCount & 3) * 13 + 24, 120, 8, 8, 8, 7, 0, 0, 0x3e4ccccd);
                        } else if (myMember == 7) {
                            DrawNumberLow(magicRects->x + effectCount / 4 * 60 + 158, magicRects->y + (effectCount & 3) * 13 + 24, spells[entry].addedEffects >> 5 & 7, 3, 7, 0x3e4ccccd);
                        }
                        effectCount++;
                    }
                }
                if (!effectCount) {
                    DrawMenuTextLow(magicRects->x + 123, magicRects->y + 28, noAbilityText, 7, 0x3dced917);
                }
            }
            DrawMenuSpriteLow(magicRects->window4X + 14, magicRects->window4Y + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZerosLow(magicRects->window4X + 19, magicRects->window4Y + 39, spells[entry].mpCost, 3, 7, 0x3dced917);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 8;
            magicBarFirstRow = magicSummonFirstRow;
            magicBarX = 309;
            magicBarY = magicRects->window2Y + 5;
            magicBarWidth = 9;
            magicBarHeight = magicRects->window2Height - 8;
            DrawScrollBarLow((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClipLow(0, magicRects->window2Y + 5, 320, magicRects->window2Height - 8);
            if (magicSummonScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                    if (spells[row * 2 + columnHeld + magicSummonFirstRow * 2].ability != 255) {
                        DrawMenuTextLow(columnHeld * 310 / 2 + 24, magicRects->window2Y + 9 + row * 18 + magicSummonRowStep * 5, (char *)GetKernelText(1, spells[row * 2 + columnHeld + magicSummonFirstRow * 2].ability, 8), 7, 0x3dced917);
                    }
                }
            }
            EndMenuClipLow();
            DrawMenuWindowLow((MenuRects *)((int)magicRects + 32), 0.1f);
            break;
        case 4:
            DrawMenuHandLow(magicRects->window2X + magicSkillColumn * 154, magicRects->window2Y + magicSkillRow * 18 + 12, 0);
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberEnemySkillLists);
            entry = magicSkillRow * 2 + magicSkillColumn + magicSkillFirstRow * 2;
            if (spells[entry].ability != 255) {
                DrawMenuTextLow(14, magicRects->window1Y + 7, (char *)GetKernelText(2, entry, 0), 7, 0x3e4ccccd);
            }
            DrawMenuTextLow(magicRects->x + 119, magicRects->y + 13, addedAbilityText, 5, 0x3dced917);
            if (spells[entry].ability != 255) {
                DrawMenuTextLow(magicRects->x + 129, magicRects->y + 28, noAbilityText, 7, 0x3dced917);
            }
            DrawMenuSpriteLow(magicRects->window4X + 14, magicRects->window4Y + 7, 0, 16, 40, 16, 1, 0, 0, 0x3c23d70a);
            if (spells[entry].ability != 255) {
                DrawNumberZerosLow(magicRects->window4X + 20, magicRects->window4Y + 39, spells[entry].mpCost, 3, 7, 0x3dced917);
            }
            magicBarVisibleRows = 7;
            magicBarTotalRows = 12;
            magicBarFirstRow = magicSkillFirstRow;
            magicBarX = 309;
            magicBarY = magicRects->window2Y + 5;
            magicBarWidth = 9;
            magicBarHeight = magicRects->window2Height - 8;
            DrawScrollBarLow((ScrollBar *)&magicBarVisibleRows, 0);
            BeginMenuClipLow(0, magicRects->window2Y + 5, 320, magicRects->window2Height - 8);
            if (magicSkillScrollState) {
                visibleRows = 8;
            } else {
                visibleRows = 7;
            }
            for (row = 0; row < visibleRows; row++) {
                for (columnHeld = 0; columnHeld < 2; columnHeld++) {
                    if (spells[row * 2 + columnHeld + magicSkillFirstRow * 2].ability != 255) {
                        DrawMenuTextLow(columnHeld * 309 / 2 + 24, magicRects->window2Y + 9 + row * 18 + magicSkillRowStep * 5, (char *)GetKernelText(2, spells[row * 2 + columnHeld + magicSkillFirstRow * 2].ability, 8), 7, 0x3dced917);
                    }
                }
            }
            EndMenuClipLow();
            DrawMenuWindowLow((MenuRects *)((int)magicRects + 32), 0.1f);
        }
        DrawMagicMenuHeaderLow();
        DrawMenuWindowLow(magicRects, 0.3f);
        DrawMenuWindowLow((MenuRects *)((int)magicRects + 8), 0.305f);
        DrawMenuWindowLow((MenuRects *)((int)magicRects + 16), 0.4f);
    }
    MoveMenuCursor((MenuCursor *)(magicMenuState * 56 + (int)magicKindCursor));
    if (!GetMenuTransition()) {
        switch ((u32)magicMenuState) {
        case 0:
            if (AreButtonsPressed(32)) {
                switch (magicKindRow) {
                case 1:
                    if (ownedMagicKinds & 1) {
                        magicMenuState = magicKindRow + 2;
                        PlaySoundEffect(1);
                    } else {
                        PlaySoundEffect(3);
                    }
                    break;
                case 2:
                    if (ownedMagicKinds & 2) {
                        magicMenuState = magicKindRow + 2;
                        PlaySoundEffect(1);
                    } else {
                        PlaySoundEffect(3);
                    }
                    break;
                default:
                    magicMenuState = magicKindRow + 2;
                    PlaySoundEffect(1);
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    PlaySoundEffect(4);
                    StartMenuTransition(5, 0);
                    SetMenuScreen(0);
                } else {
                    if (IsMenuButtonRepeated(4)) {
                        PlaySoundEffect(1);
                        do {
                            magicMember--;
                            if (magicMember < 0) {
                                magicMember = 2;
                            }
                        } while (partyMembers[magicMember] == 255);
                    } else {
                        if (IsMenuButtonRepeated(8)) {
                            PlaySoundEffect(1);
                            do {
                                magicMember++;
                                if (magicMember > 2) {
                                    magicMember = 0;
                                }
                            } while (partyMembers[magicMember] == 255);
                        }
                    }
                }
            }
            break;
        case 1:
            entry = magicSpellColumn + magicSpellRow * 3 + magicSpellFirstRow * 3;
            spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberMagicLists);
            if (AreButtonsPressed(32)) {
                if (memberStats[magicMember].mp >= spells[entry].mpCost) {
                    if (!magicOnAll) {
                        if (partyMembers[magicTargetMember] == 255) {
                            PlaySoundEffect(3);
                        } else {
                            switch ((u32)spells[entry].ability) {
                            case 0:
                                if (!IsMagicTargetHpFull(magicTargetMember) && memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                    HealMemberHp(magicTargetMember, panelX + 110);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                                break;
                            case 1:
                                if (!IsMagicTargetHpFull(magicTargetMember) && memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                    HealMemberHp(magicTargetMember, panelX + 660);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                                break;
                            case 2:
                                if (!IsMagicTargetHpFull(magicTargetMember) && memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                    HealMemberHp(magicTargetMember, panelX + 0x6e0);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                                break;
                            case 51:
                                if (!IsMagicTargetHpFull(magicTargetMember) && memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    HealMemberHp(magicTargetMember, 0x2710);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                                break;
                            case 7:
                                if (!memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    HealMemberHp(magicTargetMember, memberStats[magicTargetMember].maxHp / 4);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                                break;
                            case 8:
                                if (!memberStats[magicTargetMember].hp) {
                                    if (partyMembers[magicMember] != 10) {
                                        TakeMemberMp(magicMember, spells[entry].mpCost);
                                    }
                                    HealMemberHp(magicTargetMember, 0x2710);
                                    PlaySoundEffect(263);
                                } else {
                                    PlaySoundEffect(3);
                                }
                            }
                        }
                    } else {
                        switch ((u32)spells[entry].ability) {
                        case 0:
                            myMember = 0;
                            for (useful = myMember; myMember < 3; myMember++) {
                                if (partyMembers[myMember] != 255 && !IsMagicTargetHpFull(myMember)) {
                                    useful = 1;
                                }
                            }
                            if (useful) {
                                if (partyMembers[magicMember] != 10) {
                                    TakeMemberMp(magicMember, spells[entry].mpCost);
                                }
                                panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                for (myMember = 0; myMember < 3; myMember++) {
                                    if (partyMembers[myMember] != 255 && memberStats[myMember].hp) {
                                        HealMemberHp(myMember, (panelX * 2 + 220) / 3);
                                    }
                                }
                                PlaySoundEffect(263);
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 1:
                            myMember = 0;
                            for (useful = myMember; myMember < 3; myMember++) {
                                if (partyMembers[myMember] != 255 && !IsMagicTargetHpFull(myMember)) {
                                    useful = 1;
                                }
                            }
                            if (useful) {
                                if (partyMembers[magicMember] != 10) {
                                    TakeMemberMp(magicMember, spells[entry].mpCost);
                                }
                                panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                for (myMember = 0; myMember < 3; myMember++) {
                                    if (partyMembers[myMember] != 255 && memberStats[myMember].hp) {
                                        HealMemberHp(myMember, (panelX * 2 + 0x528) / 3);
                                    }
                                }
                                PlaySoundEffect(263);
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 2:
                            myMember = 0;
                            for (useful = myMember; myMember < 3; myMember++) {
                                if (partyMembers[myMember] != 255 && !IsMagicTargetHpFull(myMember)) {
                                    useful = 1;
                                }
                            }
                            if (useful) {
                                if (partyMembers[magicMember] != 10) {
                                    TakeMemberMp(magicMember, spells[entry].mpCost);
                                }
                                panelX = (memberStats[magicMember].magicAttack + characterRecords[characterRecordNumbers[partyMembers[magicMember]]].level) * 6;
                                for (myMember = 0; myMember < 3; myMember++) {
                                    if (partyMembers[myMember] != 255 && memberStats[myMember].hp) {
                                        HealMemberHp(myMember, (panelX * 2 + 0xdc0) / 3);
                                    }
                                }
                                PlaySoundEffect(263);
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 7:
                            myMember = 0;
                            for (useful = myMember; myMember < 3; myMember++) {
                                if (partyMembers[myMember] != 255 && !memberStats[myMember].hp) {
                                    useful = 1;
                                }
                            }
                            if (useful) {
                                if (partyMembers[magicMember] != 10) {
                                    TakeMemberMp(magicMember, spells[entry].mpCost);
                                }
                                for (myMember = 0; myMember < 3; myMember++) {
                                    if (partyMembers[myMember] != 255 && !memberStats[myMember].hp) {
                                        HealMemberHp(myMember, memberStats[magicTargetMember].maxHp / 4 / 2);
                                    }
                                }
                                PlaySoundEffect(263);
                            } else {
                                PlaySoundEffect(3);
                            }
                            break;
                        case 8:
                            myMember = 0;
                            for (useful = myMember; myMember < 3; myMember++) {
                                if (partyMembers[myMember] != 255 && !memberStats[myMember].hp) {
                                    useful = 1;
                                }
                            }
                            if (useful) {
                                if (partyMembers[magicMember] != 10) {
                                    TakeMemberMp(magicMember, spells[entry].mpCost);
                                }
                                for (myMember = 0; myMember < 3; myMember++) {
                                    if (partyMembers[myMember] != 255 && !memberStats[myMember].hp) {
                                        HealMemberHp(myMember, 0x1388);
                                    }
                                }
                                PlaySoundEffect(263);
                            } else {
                                PlaySoundEffect(3);
                            }
                        }
                    }
                } else {
                    OpenMenuMessage(".OT", 7);
                    PlaySoundEffect(3);
                }
            } else {
                if (AreButtonsPressed(64)) {
                    PlaySoundEffect(4);
                    magicMenuState = 2;
                } else if (spells[entry].allCount && buttonsPressed & 0xa00c) {
                    PlaySoundEffect(1);
                    magicOnAll ^= 1;
                }
            }
            break;
        case 2:
            if (AreButtonsPressed(32)) {
                entry = magicSpellColumn + magicSpellRow * 3 + magicSpellFirstRow * 3;
                spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberMagicLists);
                if (spells[entry].ability != 255 && memberStats[magicMember].hp) {
                    switch ((u32)spells[entry].ability) {
                    case 0:
                    case 1:
                    case 2:
                    case 7:
                    case 8:
                    case 51:
                        magicOnAll = 0;
                        PlaySoundEffect(1);
                        magicMenuState = 1;
                        break;
                    default:
                        PlaySoundEffect(3);
                    }
                } else {
                    PlaySoundEffect(3);
                }
            } else {
                if (IsMenuButtonRepeated(64)) {
                    magicMenuState = 0;
                    PlaySoundEffect(4);
                }
            }
            break;
        case 3:
            if (IsMenuButtonRepeated(64)) {
                magicMenuState = 0;
                PlaySoundEffect(4);
            }
            break;
        case 4:
            if (IsMenuButtonRepeated(64)) {
                magicMenuState = 0;
                PlaySoundEffect(4);
            }
        }
    }
    entry = magicSpellColumn + magicSpellRow * 3 + magicSpellFirstRow * 3;
    spells = (MagicScreenEntry *)(magicMember * 0x440 + (int)memberMagicLists);
}

/* WHAT IT DOES: Tells whether a party member has the most HP, so that a healing spell would be
 *      wasted.
 * HOW: Compares the HP in the battle values with the highest HP.
 * Entry: party place.
 * Exit: 1 when full, else 0. */
/* @implements 0x0070A758 ff7 IsMagicTargetHpFull */
int IsMagicTargetHpFull(int member)
{
    if (memberStats[member].maxHp == memberStats[member].hp) {
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Draws the portrait and the values of the member the magic menu shows, on the
 *      640 by 480 screen.
 * HOW: The values stand at 103, 39, the portrait at 16, 39.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070A78A ff7 DrawMagicMenuHeader */
void DrawMagicMenuHeader(void)
{
    DrawMemberSummary(103, 39, magicMember, 0x3e4ccccd);
    DrawPartyPortrait(16, 39, magicMember, 0x3dcccccd);
}

/* WHAT IT DOES: Draws the portrait and the values of the member the magic menu shows, on the
 *      320 by 240 screen.
 * HOW: The values stand at 52, 20, the portrait at 8, 20.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0070A7BE ff7 DrawMagicMenuHeaderLow */
void DrawMagicMenuHeaderLow(void)
{
    DrawMemberSummaryLow(52, 20, magicMember, 0x3e4ccccd);
    DrawPartyPortraitLow(8, 20, magicMember, 0x3dcccccd);
}
