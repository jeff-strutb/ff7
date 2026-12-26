/* What shows a unit's state: its colour, its speed, the picture over its head, the countdown, the mark of its turn. */
#include "battle_effects.h"

#define FULL_TURN 0x1000
#define NO_COUNTDOWN 255
#define SLEEP_PICTURE 224               /* the row of a picture in the texture */
#define SILENCE_PICTURE 239
#define DIGIT_PAGE 63

/* How a state colours a unit. */
typedef struct {
    u8 kind;                            /* 0x0  0 solid, 1 half clear, 2 clearer still */
    u8 red, green, blue;                /* 0x1 */
} StatusColour;

extern StatusColour statusColours[];
extern SVECTOR statusPictureCorners[];
extern u8 statusPictureU[];
extern u16 statusPictureCounter;
extern SVECTOR countdownDigitCorners[][4];
extern s32 turnMarkModel[];
extern u8 commandMember;
extern SVECTOR *statusPicturePlace;
extern SVECTOR *countdownPlace;
extern s16 countdownDigits[];
extern s32 memberStatusShown[];
extern u8 cinematicEffectActive;
extern u8 manipulatedEnemy;
extern u8 turnMarkerHidden;
extern u8 actorIdleAnimations[];
extern u8 battleShowState;

void DrawActorTurningMark(u8 unit);
s32 ChooseStatusColour(u8 unit);
void SetStatusColour(s32 unit, s32 colour);
void *DrawStatusPicture(u32 **order, SVECTOR *place, s16 u, s16 v);
void DrawActorStatusPicture(u8 unit, s16 picture);
void SplitCountdownDigits(s16 number, s16 *digits);
void DrawActorCountdown(u8 unit, u8 number);
void *DrawCountdownDigits(u32 **order, SVECTOR *place, u8 tens, u8 ones);

/*
 * @routine battle 800C1394 DrawActorTurningMark
 * WHAT IT DOES: Draws the mark that turns over a unit.
 * HOW: The mark is the unit's last part. It stands at the unit's height and turns by a thirty-second of a turn each
 *      picture.
 * Entry: the unit. Exit: nothing.
 */
void DrawActorTurningMark(u8 unit)
{
    battleModels[unit].parts[TURN_MARK].place.vy = actorLooks[unit].height;
    battleModels[unit].parts[TURN_MARK].turn.vy += 128;
    RotMatrixYXZ(&battleModels[unit].parts[TURN_MARK].turn, &battleModels[unit].parts[TURN_MARK].m);
    ApplyChildMatrix(&battleModels[unit].parts[TURN_MARK]);
    DRAW_REQUEST->model = turnMarkModel;
    DRAW_REQUEST->flags = 144;
    DRAW_REQUEST->textureScroll = DRAW_REQUEST->fade = DRAW_REQUEST->palette = 0;
    DRAW_REQUEST->texturePage = 32;
    battle_packet_pointer = DrawEffectModel(DRAW_REQUEST, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine battle 800C14C0 DrawActorStatusMarks
 * WHAT IT DOES: Draws what stands over a unit: a countdown, the picture of its state, the mark of a unit that is chosen
 *      for.
 * HOW: A death sentence comes before slow numbness, both before sleep, and that before silence. The mark shows over the
 *      member whose commands are open and over the enemy it controls.
 * Entry: the unit; nothing is done for the place of the summons. Exit: nothing.
 */
void DrawActorStatusMarks(u8 unit)
{
    if (unit != SUMMON_PLACE) {
        if (!(battleModels[unit].displayFlags & SHOW_HIDDEN)) {
            if (shown_actors[unit].shownStatuses & STATUS_DEATH_SENTENCE) {
                DrawActorCountdown(unit, shown_actors[unit].deathCountdown);
            } else if (shown_actors[unit].shownStatuses & STATUS_SLOW_NUMB) {
                DrawActorCountdown(unit, shown_actors[unit].stoneCountdown);
            } else if (actorLooks[unit].statuses & STATUS_SLEEP) {
                DrawActorStatusPicture(unit, SLEEP_PICTURE);
            } else if (actorLooks[unit].statuses & STATUS_SILENCE) {
                DrawActorStatusPicture(unit, SILENCE_PICTURE);
            }
        }
        if (!(battleModels[unit].displayFlags & SHOW_NO_TURN_MARK)) {
            if (GetBattleWindowState(1) == 2 && commandMember == unit) {
                DrawActorTurningMark(unit);
            }
            if (GetBattleWindowState(19) == 2 && manipulatedEnemy + FIRST_ENEMY == unit) {
                DrawActorTurningMark(unit);
            }
        }
    }
}

/*
 * @routine battle 800C169C ChooseStatusColour
 * WHAT IT DOES: Chooses the colour a unit has by its states.
 * HOW: The first state that has a colour counts. With one the unit also pulses, without one it stops to.
 * Entry: the unit. Exit: the line of statusColours[], 0 for none.
 */
s32 ChooseStatusColour(u8 unit)
{
    s32 colour;

    battleModels[unit].displayFlags |= SHOW_PULSE;
    if (actorLooks[unit].statuses & STATUS_SLOW_NUMB) {
        colour = 10;
    } else if (actorLooks[unit].statuses & STATUS_STONE) {
        colour = 5;
    } else if (actorLooks[unit].statuses & STATUS_POISON) {
        colour = 1;
    } else if (actorLooks[unit].statuses & STATUS_BERSERK) {
        colour = 3;
    } else if (actorLooks[unit].statuses & STATUS_PEERLESS) {
        colour = 6;
    } else if (actorLooks[unit].statuses & STATUS_DARKNESS) {
        colour = 8;
    } else if (actorLooks[unit].statuses & STATUS_REGEN) {
        colour = 9;
    } else if (!(actorLooks[unit].statuses & STATUS_MANIPULATE)) {
        battleModels[unit].displayFlags &= ~SHOW_PULSE;
        colour = 0;
    } else {
        colour = 7;
    }
    return colour;
}

/*
 * @routine battle 800C17A0 SetStatusColour
 * WHAT IT DOES: Gives a unit a colour of the table.
 * HOW: The line's kind says how clear the unit is; the pulse starts again.
 * Entry: the unit, the line of statusColours[]. Exit: nothing.
 */
void SetStatusColour(s32 unit, s32 colour)
{
    switch (statusColours[colour].kind) {
    case 0:
        battleModels[unit].transparency = 0;
        break;
    case 1:
        battleModels[unit].transparency = 0x800;
        break;
    case 2:
        battleModels[unit].transparency = 0xC00;
        break;
    }
    battleModels[unit].red = statusColours[colour].red;
    battleModels[unit].green = statusColours[colour].green;
    battleModels[unit].blue = statusColours[colour].blue;
    battleModels[unit].pulseTimer = 0;
}

/*
 * @routine battle 800C1908 UpdateActorStatusLook
 * WHAT IT DOES: Makes a unit look and move as its states ask.
 * HOW: Colour, frog and small forms change only when the rules have asked for it. A unit of stone stops; else haste, slow,
 *      stop and paralysis set the speed. A confused unit turns round and round and a controlled one turns its back, both
 *      only while they stand idle. A coloured unit pulses over 32 pictures.
 * Entry: the unit. Exit: nothing.
 */
void UpdateActorStatusLook(u8 unit)
{
    if (battleModels[unit].requestFlags & ASK_STATUSES) {
        if (unit < FIRST_ENEMY) {
            memberStatusShown[unit] = shown_actors[unit].statuses;
        }
        UpdateActorFrogForm(unit);
        UpdateActorSmallForm(unit);
        SetStatusColour(unit, ChooseStatusColour(unit));
        battleModels[unit].requestFlags &= ~ASK_STATUSES;
    }
    if (actorLooks[unit].fading == 0) {
        if (actorLooks[unit].statuses & STATUS_STONE) {
            actorLooks[unit].speedState = SPEED_STOPPED;
        } else {
            actorLooks[unit].speedState = SPEED_NORMAL;
            if (actorLooks[unit].statuses & STATUS_HASTE) {
                actorLooks[unit].speedState = SPEED_FAST;
            }
            if (actorLooks[unit].statuses & STATUS_SLOW) {
                actorLooks[unit].speedState = SPEED_SLOW;
            }
            if (actorLooks[unit].statuses & STATUS_STOP) {
                actorLooks[unit].speedState = SPEED_STOPPED;
            }
            if (actorLooks[unit].statuses & STATUS_PARALYSIS) {
                actorLooks[unit].speedState = SPEED_STOPPED;
            }
            if (actorLooks[unit].statuses & STATUS_CONFUSION && battleModels[unit].actionScript == actorIdleAnimations[unit]) {
                battleModels[unit].root.turn.vy += 256;
            }
            if (actorLooks[unit].statuses & STATUS_MANIPULATE && battleModels[unit].actionScript == actorIdleAnimations[unit]) {
                if (battleModels[unit].homeFacing == 0) {
                    battleModels[unit].root.turn.vy = 0x800;
                } else {
                    battleModels[unit].root.turn.vy = 0;
                }
            }
            if (battleModels[unit].displayFlags & SHOW_PULSE) {
                if (battleModels[unit].pulseTimer < 16) {
                    battleModels[unit].transparency += 128;
                } else {
                    battleModels[unit].transparency -= 128;
                }
                battleModels[unit].pulseTimer--;
                battleModels[unit].pulseTimer &= 31;
            }
        }
    }
}

/*
 * @routine battle 800C1D8C DrawStatusPicture
 * WHAT IT DOES: Draws a small picture of the battle texture at a place on the stage.
 * HOW: The corners are projected. One that would come out smaller than 16 pixels is made 16 wide or high, and the texture
 *      then goes one row further when both were too small.
 * Entry: the list by depth, the place, the picture's corner in the texture. Exit: the end of the packets.
 */
void *DrawStatusPicture(u32 **order, SVECTOR *place, s16 u, s16 v)
{
    s32 *widened = &WORK_E;
    s32 *heightened = &WORK_F;
    POLY_FT4 *poly = battle_packet_pointer;
    s32 depth;
    s32 line;

    SetPolyFT4(poly);
    poly->tpage = DIGIT_PAGE;
    poly->clut = GetClut(256, 481);
    poly->r0 = 128;
    poly->g0 = 128;
    poly->b0 = 128;
    RotTrans(place, (VECTOR *)stageViewMatrix.t, &WORK_C);
    SetRotMatrix(&stageViewMatrix);
    SetTransMatrix(&stageViewMatrix);
    *heightened = 0;
    *widened = 0;
    depth = RotAverage4(&statusPictureCorners[0], &statusPictureCorners[1], &statusPictureCorners[2], &statusPictureCorners[3], (s32 *)&poly->x0,
                        (s32 *)&poly->x1, (s32 *)&poly->x2, (s32 *)&poly->x3, &WORK_A, &WORK_C);
    WORK_A = poly->x1 - poly->x0;
    if (WORK_A < 16) {
        poly->x0 = poly->x1 - 15;
        poly->x2 = poly->x3 - 15;
        *widened = 1;
    }
    WORK_A = poly->y2 - poly->y0;
    if (WORK_A < 16) {
        poly->y0 = poly->y1 = poly->y2 - 16;
        *heightened = 1;
    }
    if (*widened == 1 && *heightened == 1) {
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + 15;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + 16;
        poly->u3 = u + 15;
        poly->v3 = v + 16;
    } else {
        poly->u0 = u;
        poly->v0 = v;
        poly->u1 = u + 15;
        poly->v1 = v;
        poly->u2 = u;
        poly->v2 = v + 15;
        poly->u3 = u + 15;
        poly->v3 = v + 15;
    }
    depth >>= 2;
    if (depth >= 2) {
        line = depth;
        if (line > 4096) {
            line = 4096;
        }
    } else {
        line = 2;
    }
    addPrim(order[line], poly);
    return poly + 1;
}

/*
 * @routine battle 800C2000 DrawActorStatusPicture
 * WHAT IT DOES: Draws the picture of a state over a unit.
 * HOW: It stands over the unit's first part. Four pictures lie side by side; the next one comes every eight drawings,
 *      counted for all units together.
 * Entry: the unit, the row of the pictures in the texture. Exit: nothing.
 */
void DrawActorStatusPicture(u8 unit, s16 picture)
{
    statusPicturePlace->vx = battleModels[unit].parts[0].place.vx;
    statusPicturePlace->vy = actorLooks[unit].pictureHeight;
    statusPicturePlace->vz = battleModels[unit].parts[0].place.vz;
    battle_packet_pointer = DrawStatusPicture((u32 **)battle_frame->depths, statusPicturePlace, statusPictureU[(statusPictureCounter >> 3) & 3], picture);
    statusPictureCounter++;
}

/*
 * @routine battle 800C20E8 SplitCountdownDigits
 * WHAT IT DOES: Takes a number apart into four digits.
 * HOW: From the last digit to the first.
 * Entry: the number, the four digits. Exit: nothing.
 */
void SplitCountdownDigits(s16 number, s16 *digits)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        digits[3 - i] = number % 10;
        number /= 10;
    }
}

/*
 * @routine battle 800C2150 DrawActorCountdown
 * WHAT IT DOES: Draws the countdown over a unit.
 * HOW: It stands over the unit's first part and shows the last two digits.
 * Entry: the unit, the number; 255 draws nothing. Exit: nothing.
 */
void DrawActorCountdown(u8 unit, u8 number)
{
    countdownPlace->vx = battleModels[unit].parts[0].place.vx;
    countdownPlace->vy = actorLooks[unit].pictureHeight;
    countdownPlace->vz = battleModels[unit].parts[0].place.vz;
    if (number != NO_COUNTDOWN) {
        SplitCountdownDigits(number, countdownDigits);
        battle_packet_pointer = DrawCountdownDigits((u32 **)battle_frame->depths, countdownPlace, countdownDigits[2], countdownDigits[3]);
    }
}

/*
 * @routine battle 800C223C DrawCountdownDigits
 * WHAT IT DOES: Draws a number of two digits at a place on the stage.
 * HOW: Each digit is a polygon of its own; one that would come out smaller than 8 pixels is made larger, away from the
 *      other. The second packet starts 40 packets after the first, not one: the size in bytes is added to a typed pointer.
 * Entry: the list by depth, the place, the two digits. Exit: the end of the packets.
 */
void *DrawCountdownDigits(u32 **order, SVECTOR *place, u8 tens, u8 ones)
{
    POLY_FT4 *polys[2];
    s32 i;
    s32 depth;
    s32 line;
    s32 u;

    polys[0] = battle_packet_pointer;
    polys[1] = polys[0] + sizeof(POLY_FT4);
    for (i = 0; i < 2; i++) {
        SetPolyFT4(polys[i]);
        polys[i]->tpage = DIGIT_PAGE;
        polys[i]->clut = GetClut(256, 487);
        polys[i]->r0 = 128;
        polys[i]->g0 = 128;
        polys[i]->b0 = 128;
    }
    RotTrans(place, (VECTOR *)stageViewMatrix.t, &WORK_C);
    SetRotMatrix(&stageViewMatrix);
    SetTransMatrix(&stageViewMatrix);
    WORK_F = 0;
    WORK_E = 0;
    for (i = 0; i < 2; i++) {
        depth = RotAverage4(&countdownDigitCorners[i][0], &countdownDigitCorners[i][1], &countdownDigitCorners[i][2], &countdownDigitCorners[i][3],
                            (s32 *)&polys[i]->x0, (s32 *)&polys[i]->x1, (s32 *)&polys[i]->x2, (s32 *)&polys[i]->x3,
                            &WORK_A, &WORK_C);
        WORK_A = polys[i]->x1 - polys[i]->x0;
        if (WORK_A < 8) {
            if (i == 0) {
                polys[i]->x0 = polys[i]->x1 - 7;
                polys[i]->x2 = polys[i]->x3 - 7;
            } else {
                polys[i]->x1 = polys[i]->x0 + 7;
                polys[i]->x3 = polys[i]->x2 + 7;
            }
            WORK_E = 1;
        }
        WORK_A = polys[i]->y2 - polys[i]->y0;
        if (WORK_A < 8) {
            polys[i]->y0 = polys[i]->y1 = polys[i]->y2 - 8;
            WORK_F = 1;
        }
    }
    if (WORK_E == 1 && WORK_F == 1) {
        u = (tens + 17) * 8;
        polys[0]->u0 = u;
        polys[0]->v0 = 0;
        polys[0]->u1 = u + 7;
        polys[0]->v1 = 0;
        polys[0]->u2 = u;
        polys[0]->v2 = 8;
        polys[0]->u3 = u + 7;
        polys[0]->v3 = 8;
        u = (ones + 17) * 8;
        polys[1]->u0 = u;
        polys[1]->v0 = 0;
        polys[1]->u1 = u + 7;
        polys[1]->v1 = 0;
        polys[1]->u2 = u;
        polys[1]->v2 = 8;
        polys[1]->u3 = u + 7;
        polys[1]->v3 = 8;
    } else {
        u = (tens + 17) * 8;
        polys[0]->u0 = u;
        polys[0]->v0 = 0;
        polys[0]->u1 = u + 7;
        polys[0]->v1 = 0;
        polys[0]->u2 = u;
        polys[0]->v2 = 7;
        polys[0]->u3 = u + 7;
        polys[0]->v3 = 7;
        u = (ones + 17) * 8;
        polys[1]->u0 = u;
        polys[1]->v0 = 0;
        polys[1]->u1 = u + 7;
        polys[1]->v1 = 0;
        polys[1]->u2 = u;
        polys[1]->v2 = 7;
        polys[1]->u3 = u + 7;
        polys[1]->v3 = 7;
    }
    depth >>= 2;
    if (depth >= 2) {
        line = depth;
        if (line > 4096) {
            line = 4096;
        }
    } else {
        line = 2;
    }
    addPrim(order[line], polys[1]);
    addPrim(order[line], polys[0]);
    polys[1]++;
    return polys[1];
}

/*
 * @routine battle 800C2704 DrawBattleTexturePiece
 * WHAT IT DOES: Draws a flat piece of the battle texture on the screen.
 * HOW: Sets the texture page and a sprite. The sprite lies 20 packets behind the page's packet, not one: the size in
 *      bytes is added to a typed pointer.
 * Entry: the layer, the place, the corner in the texture, width and height, bit 0 for the other palette. Exit: the end
 *      of the   packets.
 */
void *DrawBattleTexturePiece(u32 *order, s16 x, s16 y, s16 u, s16 v, s16 width, s16 height, s32 kind)
{
    DR_MODE *mode = battle_packet_pointer;
    SPRT *sprite = (SPRT *)(mode + sizeof(SPRT));

    SetDrawMode(mode, 1, 0, 31, NULL);
    SetSprt(sprite);
    if (!(kind & 1)) {
        sprite->clut = GetClut(256, 487);
    } else {
        sprite->clut = GetClut(256, 484);
    }
    sprite->r0 = 128;
    sprite->g0 = 128;
    sprite->b0 = 128;
    sprite->u0 = u;
    sprite->v0 = v;
    sprite->w = width;
    sprite->h = height;
    sprite->x0 = x;
    sprite->y0 = y;
    addPrim(order, sprite);
    addPrim(order, mode);
    sprite++;
    return sprite;
}

/*
 * @routine battle 800C2864 DrawActorTurnMarker
 * WHAT IT DOES: Draws the mark over the unit whose turn it is.
 * HOW: Only while the battle runs, no summon is shown and no script has hidden the mark. It stands at the unit's place
 *      on the screen.
 * Entry: the unit. Exit: nothing.
 */
void DrawActorTurnMarker(u8 unit)
{
    if (battleShowState == 4 && cinematicEffectActive == 0 && turnMarkerHidden == 0) {
        battle_packet_pointer = DrawBattleTexturePiece(&battle_frame->layers[5], actorScreenPlaces[unit].markX + 3, actorScreenPlaces[unit].markY - 14, 0,
                                   0xD0, 0x30, 0x10, 0);
    }
}
