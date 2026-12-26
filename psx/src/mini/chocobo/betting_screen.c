/* The screen before a chocobo race: the paddock with its models, the board of cards to bet on, and the prizes. */
/* @build new late li unroll addr */
#include "ff7.h"
#include "chocobo.h"
#include "race_screens.h"

#define BETTING_PANELS 10

/* The number a ticket keeps of a card. */
#define TICKET(column, row) ((column) * 10 + (row))
#define CHOSEN_CARD betting_cards[chosen_card_column][chosen_card_row]

#define NEXT_TICKET(slot) { \
    slot++; \
    if (slot > TICKETS - 1) { \
        slot = 0; \
    } \
}

#define SET_PADDOCK_CAMERA() { \
    paddock_place_z = 900; \
    paddock_place_y = 240; \
    paddock_place_x = 320; \
}

/* Changes a value of the paddock's camera by 20 and keeps it in its limit. */
#define PADDOCK_LESS(value, least) { \
    value -= 20; \
    if (value < (least)) { \
        value = (least); \
    } \
}
#define PADDOCK_MORE(value, most) { \
    value += 20; \
    if (value > (most)) { \
        value = (most); \
    } \
}

/*
 * @routine chocobo 800A9D94 RunBettingScreen
 * WHAT IT DOES: runs the betting screen until START is pressed, and takes the price of the tickets.
 * HOW: two buttons and SELECT change the racer in the paddock. In a race without the player the cross chooses a card and a
 *      button buys or gives back a ticket for it. There are three tickets: a fourth card takes the place of the oldest one.
 *      A ticket the party cannot pay is given back at once. The price goes by the class and the number of tickets.
 * Entry: nothing. Exit: nothing; the cards that were bought show their second side.
 */
void RunBettingScreen(void)
{
    s32 tickets[TICKETS];
    s32 count;
    s32 slot;
    FrameBuffer *frame;
    s32 hasMoved;
    s32 i;
    s32 tries;
    s32 column, row;

    SOUND.command = 16;
    SOUND.values[0] = (s32)betting_song;
    RunSoundCommand();
    count = 0;
    ClearImage(&both_pictures_area, 0, 0, 0);
    SET_PADDOCK_CAMERA();
    slot = 0;
    SetUpBettingCards();
    chosen_card_blink = chosen_card_column = chosen_card_row = 0;
    chosen_card_is_shown = tickets[0] = tickets[1] = tickets[2] = -1;
    while (1) {
        hasMoved = 0;
        BEGIN_PICTURE(frame);
        TurnBettingCards(1);
        if (screen_darkness > 255 && screen_darkness_step > 0) {
            screen_darkness_step = 0;
            *betting_money -= ticket_prices[race_class][count];
            break;
        }
        race_frames++;
        chosen_card_blink++;
        race_buttons = PadReadBoth();
        if (race_buttons != race_buttons_before) {
            if (race_buttons & PAD_START) {
                screen_darkness_step = 16;
            }
            chosen_card_blink = 0;
            if (race_buttons & 4) {
                followed_racer--;
                if (followed_racer < 0) {
                    followed_racer = RACERS - 1;
                }
                hasMoved = -1;
            }
            if (race_buttons & 1 || race_buttons & 8) {
                followed_racer++;
                if (followed_racer >= RACERS) {
                    followed_racer = 0;
                }
                hasMoved = -1;
            }
            if ((race_buttons & PAD_SPURT || race_buttons & PAD_SELECT) && !player_takes_part) {
                hasMoved = -1;
                for (tries = 0; tries < TICKETS; tries++) {
                    NEXT_TICKET(slot);
                    if (tickets[slot] == TICKET(chosen_card_column, chosen_card_row)) {
                        CHOSEN_CARD.order = 2;
                        tickets[slot] = -1;
                        break;
                    }
                }
                if (tries == TICKETS) {
                    for (tries = 0; tries < TICKETS; tries++) {
                        NEXT_TICKET(slot);
                        if (tickets[slot] == -1 || tickets[slot] == TICKET(chosen_card_column, chosen_card_row)) {
                            CHOSEN_CARD.order = 1;
                            tickets[slot] = TICKET(chosen_card_column, chosen_card_row);
                            break;
                        }
                    }
                    if (tries == TICKETS) {
                        NEXT_TICKET(slot);
                        column = tickets[slot] / 10;
                        row = tickets[slot] % 10;
                        betting_cards[column][row].order = 2;
                        CHOSEN_CARD.order = 1;
                        tickets[slot] = TICKET(chosen_card_column, chosen_card_row);
                    }
                }
                count = 0;
                for (i = 0; i < TICKETS; i++) {
                    if (tickets[i] != -1) {
                        count++;
                    }
                }
                if (*betting_money - ticket_prices[race_class][count] > *betting_money) {
                    CHOSEN_CARD.order = 2;
                    tickets[slot] = -1;
                    count--;
                }
            }
        }
        if (!player_takes_part && race_buttons_before != race_buttons) {
            if (race_buttons & PAD_LEFT) {
                chosen_card_column--;
                if (chosen_card_column < 0) {
                    chosen_card_column = CARD_COLUMNS - 1;
                }
                hasMoved = -1;
            }
            if (race_buttons & PAD_RIGHT) {
                chosen_card_column++;
                if (chosen_card_column > CARD_COLUMNS - 1) {
                    chosen_card_column = 0;
                }
                hasMoved = -1;
            }
            if (race_buttons & PAD_UP) {
                chosen_card_row--;
                if (chosen_card_row < 0) {
                    chosen_card_row = CARD_ROWS - 1;
                }
                hasMoved = -1;
            }
            if (race_buttons & PAD_DOWN) {
                chosen_card_row++;
                if (chosen_card_row > CARD_ROWS - 1) {
                    chosen_card_row = 0;
                }
                hasMoved = -1;
            }
        }
        race_buttons_before = race_buttons;
        VSync(1);
        DrawSync(0);
        VSync(1);
        if (hasMoved) {
            SOUND.command = 32;
            SOUND.values[0] = 64;
            SOUND.values[1] = 1;
            RunSoundCommand();
        }
        VSync(2);
        DRAW_BACKGROUND();
        ShowPaddockRacer(followed_racer);
        for (i = 0; i < BETTING_PANELS; i++) {
            NEXT_PACKET.ft4 = betting_panels[race_class * BETTING_PANELS + i];
            ADD_PACKET(TABLE_PANELS);
        }
        texture_page_packet.tpage = GetTPage(0, 0, 640, 256);
        NEXT_PACKET.ft3 = texture_page_packet;
        ADD_PACKET(TABLE_BETTING_SIGNS + 1);
        for (i = 0; i < 10; i++) {
            NEXT_PACKET.sprt = betting_signs[i];
            ADD_PACKET(TABLE_BETTING_SIGNS);
        }
        NEXT_PACKET.sprt = betting_signs[i];
        NEXT_PACKET.sprt.u0 = followed_racer * 32;
        ADD_PACKET(TABLE_BETTING_SIGNS);
        DrawBettingNumber(*betting_money - ticket_prices[race_class][count], 276, 214);
        DrawBettingNumber(racers[followed_racer].sprintSpeed / 34, 284, 43);
        DrawBettingNumber(racers[followed_racer].stamina / 10, 284, 66);
        DrawPrizeList();
        DrawRaceText(racers[followed_racer].name, 6, 240, 88);
        DrawOTag(&SCREEN->table[0xFFF]);
        DrawOTag(SCREEN->textTable);
        FadeRaceScreen();
    }
}

/*
 * @routine chocobo 800AAC00 DrawBettingNumber
 * WHAT IT DOES: draws a number on the betting screen.
 * HOW: from its last digit to the left. It always hangs in eleven pictures; those before the number are empty. 0 is one
 *      picture alone.
 * Entry: the number and the place of its last digit. Exit: nothing.
 */
void DrawBettingNumber(u32 number, s32 x, s32 y)
{
    SPRT_16 digits[11];
    s32 i;
    s32 digit;

    texture_page_packet.tpage = GetTPage(0, 0, 640, 256);
    NEXT_PACKET.ft3 = texture_page_packet;
    ADD_PACKET(TABLE_NUMBERS + 1);
    if (number == 0) {
        digits[0].x0 = x;
        digits[0].y0 = y;
        digits[0].u0 = 8;
        digits[0].v0 = 240;
        digits[0].clut = CLUT_AT(576, 487);
        setlen(&digits[0], 3);
        COLOUR_WORD(digits[0]) = PLAIN_SPRT_16;
        NEXT_PACKET.digit = digits[0];
        ADD_PACKET(TABLE_NUMBERS);
    } else {
        for (i = 0; i < 11; i++) {
            digit = number % 10;
            digits[i].x0 = x - i * 12;
            digits[i].y0 = y;
            if (number) {
                digits[i].u0 = digit * 16 + 8;
            } else {
                digits[i].u0 = 240;
            }
            digits[i].v0 = 240;
            digits[i].clut = CLUT_AT(576, 487);
            setlen(&digits[i], 3);
            COLOUR_WORD(digits[i]) = PLAIN_SPRT_16;
            NEXT_PACKET.digit = digits[i];
            ADD_PACKET(TABLE_NUMBERS);
            number /= 10;
        }
    }
}

/*
 * @routine chocobo 800AAF1C ShowPaddockRacer
 * WHAT IT DOES: draws a racer and its chocobo in the paddock.
 * HOW: they turn on the spot. While a button of the first pad is held the second pad turns and moves them by hand.
 * Entry: the number of the racer. Exit: nothing.
 */
void ShowPaddockRacer(s32 number)
{
    MATRIX view;
    SVECTOR turn;
    VECTOR place;
    Racer *racer;
    Model *model;
    ModelAnimation *animations;
    s32 animation;
    s32 second;

    racer = &racers[number];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0x800;
    RotMatrix(&turn, &view);
    place.vx = paddock_place_x;
    place.vy = paddock_place_y;
    place.vz = paddock_place_z;
    TransMatrix(&view, &place);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    PushMatrix();
    animation = racer->kind == 2;
    model = &race_models->models[racer->chocobo];
    animations = MODEL_ANIMATIONS(model);
    if (race_buttons & 2) {
        second = (u32)race_buttons >> 16;
        if (second & PAD_LEFT) {
            paddock_turn_y++;
        }
        if (second & PAD_RIGHT) {
            paddock_turn_y--;
        }
        if (second & PAD_UP) {
            paddock_turn_x++;
        }
        if (second & PAD_DOWN) {
            paddock_turn_x--;
        }
        if (second & 4) {
            paddock_turn_z++;
        }
        if (second & 1) {
            paddock_turn_z--;
        }
        if (second & 8) {
            PADDOCK_LESS(paddock_place_z, 150);
        }
        if (second & 2) {
            PADDOCK_MORE(paddock_place_z, 2048);
        }
        if (second & 0x80) {
            PADDOCK_LESS(paddock_place_x, -1024);
        }
        if (second & 0x20) {
            PADDOCK_MORE(paddock_place_x, 1024);
        }
        if (second & 0x10) {
            PADDOCK_LESS(paddock_place_y, -1024);
        }
        if (second & 0x40) {
            PADDOCK_MORE(paddock_place_y, 1024);
        }
        if (second & PAD_SELECT) {
            SET_PADDOCK_CAMERA();
        }
    } else if (race_frames & 2) {
        paddock_turn_y++;
    }
    race_models->models[racer->rider].angleX = model->angleX = -paddock_turn_x;
    race_models->models[racer->rider].angleY = model->angleY = -paddock_turn_y;
    race_models->models[racer->rider].angleZ = model->angleZ = -paddock_turn_z;
    paddock_animation_frame += 256;
    if (paddock_animation_frame >> 8 >= animations[animation].frameCount) {
        paddock_animation_frame &= 0xFF;
    }
    MODEL_DRAW_MODE = 3;
    ModelPose(model, &view, animation, paddock_animation_frame >> 8);
    ModelDraw(model);
    MODEL_DRAW_MODE = 3;
    ModelPose(&race_models->models[racer->rider], &view, animation, paddock_animation_frame >> 8);
    ModelDraw(&race_models->models[racer->rider]);
    PopMatrix();
}

/*
 * @routine chocobo 800AB410 SetUpBettingCards
 * WHAT IT DOES: chooses the three prizes of a race and lays out the board.
 * HOW: draws from the list of the class until there are three different ones. At most one of them is rare, and some come up
 *      only when the player has 1000 GP. They are sorted, but the rare one goes last. Seven cards carry the first prize,
 *      five the second and three the third, shuffled by a hundred swaps.
 * Entry: nothing. Exit: nothing; the money the tickets are paid from is set, and the first racer is shown.
 */
void SetUpBettingCards(void)
{
    s32 prizes[CARDS];
    s32 ranks[CARDS];
    s32 offerCount;
    s32 hasRare;
    s32 rare;
    s32 old;
    s32 row;
    s32 i;
    s32 n;
    s32 pick;
    s32 one, other;

    switch (race_class) {
    case 0:
        race_prize_offers = prize_offers_class_0;
        break;
    case 1:
        race_prize_offers = prize_offers_class_1;
        break;
    case 2:
        race_prize_offers = prize_offers_class_2;
        break;
    case 3:
        race_prize_offers = prize_offers_class_3;
        break;
    }
    offerCount = *(s32 *)race_prize_offers;
    race_prize_offers++;
    i = 0;
    race_prizes[0] = race_prizes[1] = race_prizes[2] = -1;
    hasRare = 0;
    rare = -1;
    while (i != PRIZES) {
        pick = rand() % offerCount;
        if (race_prize_offers[pick].prize == race_prizes[0] || race_prize_offers[pick].prize == race_prizes[1] || race_prize_offers[pick].prize == race_prizes[2]) {
            continue;
        }
        if (race_prize_offers[pick].needsGP) {
            if (hasRare && race_prize_offers[pick].isRare) {
                continue;
            }
            if (has_enough_gp) {
                race_prizes[i] = race_prize_offers[pick].prize;
                i++;
            }
            if (race_prize_offers[pick].isRare) {
                rare = race_prize_offers[pick].prize;
                hasRare = -1;
            }
        } else {
            if (hasRare && race_prize_offers[pick].isRare) {
                continue;
            }
            race_prizes[i] = race_prize_offers[pick].prize;
            i++;
            if (race_prize_offers[pick].isRare) {
                rare = race_prize_offers[pick].prize;
                hasRare = -1;
            }
        }
        if (i >= PRIZES) {
            break;
        }
    }
    for (i = 0; i < PRIZES; i++) {
        for (n = 0; n < PRIZES - 1; n++) {
            if (race_prizes[n] > race_prizes[n + 1]) {
                old = race_prizes[n];
                race_prizes[n] = race_prizes[n + 1];
                race_prizes[n + 1] = old;
            }
        }
    }
    if (rare != -1) {
        if (race_prizes[0] == rare) {
            race_prizes[0] = race_prizes[2];
            race_prizes[2] = rare;
        } else if (race_prizes[1] == rare) {
            race_prizes[1] = race_prizes[2];
            race_prizes[2] = rare;
        }
    }
    for (i = 0; i < 7; i++) {
        prizes[i] = race_prizes[0];
        ranks[i] = 0;
    }
    for (i = 7; i < 12; i++) {
        prizes[i] = race_prizes[1];
        ranks[i] = 1;
    }
    for (i = 12; i < CARDS; i++) {
        prizes[i] = race_prizes[2];
        ranks[i] = 2;
    }
    for (i = 0; i < 100; i++) {
        one = rand() % CARDS;
        other = rand() % CARDS;
        old = prizes[one];
        prizes[one] = prizes[other];
        prizes[other] = old;
        old = ranks[one];
        ranks[one] = ranks[other];
        ranks[other] = old;
    }
    for (row = 0; row < CARD_ROWS; row++) {
        for (i = 0; i < CARD_COLUMNS; i++) {
            betting_cards[i][row].state = 0;
            betting_cards[i][row].width = 0;
            betting_cards[i][row].showsPrize = 0;
            betting_cards[i][row].prize = prizes[row * CARD_COLUMNS + i];
            betting_cards[i][row].prizeRank = ranks[row * CARD_COLUMNS + i];
            betting_cards[i][row].order = 2;
            setlen(&SCREENS[0].cards[i][row], 9);
            setlen(&SCREENS[1].cards[i][row], 9);
        }
    }
    betting_money = &party_gil;
    followed_racer = 0;
}

/*
 * @routine chocobo 800ABABC TurnBettingCards
 * WHAT IT DOES: turns and draws the fifteen cards of the board.
 * HOW: a card that is to show its other side grows narrow by two a frame until it stands edge on, then wide again. Its top
 *      and bottom edges slant while it turns, one way for the first side and the other way for the second. On it lies the
 *      picture of the pair, and at the end the picture of the prize. The chosen card blinks.
 * Entry: not 0 when, in a race with the player, the cards of pairs with the player are to show their first side.
 * Exit: nothing; the packets are in the table of the picture that is built.
 */
void TurnBettingCards(s32 onlyPlayers)
{
    s32 column;
    s32 row;

    for (row = 0; row < CARD_ROWS; row++) {
        for (column = 0; column < CARD_COLUMNS; column++) {
            switch (betting_cards[column][row].order) {
            case 0:
                break;
            case 1:
                switch (betting_cards[column][row].state) {
                case 0:
                    betting_cards[column][row].width = 0;
                    betting_cards[column][row].state = 4;
                    break;
                case 1:
                    betting_cards[column][row].order = 255;
                    break;
                case 2:
                    betting_cards[column][row].width = 16;
                    betting_cards[column][row].state = 5;
                    break;
                case 3:
                    betting_cards[column][row].state = 4;
                    break;
                case 6:
                    betting_cards[column][row].state = 5;
                    break;
                }
                break;
            case 2:
                switch (betting_cards[column][row].state) {
                case 0:
                    betting_cards[column][row].width = 0;
                    betting_cards[column][row].state = 6;
                    break;
                case 1:
                    betting_cards[column][row].width = 16;
                    betting_cards[column][row].state = 3;
                    break;
                case 2:
                    betting_cards[column][row].order = 255;
                    break;
                case 4:
                    betting_cards[column][row].state = 3;
                    break;
                case 5:
                    betting_cards[column][row].state = 6;
                    break;
                case 6:
                    break;
                }
                break;
            }
            switch (betting_cards[column][row].state) {
            case 3:
                betting_cards[column][row].side = 0;
                betting_cards[column][row].width -= 2;
                if (betting_cards[column][row].width <= 0) {
                    betting_cards[column][row].state = 0;
                }
                break;
            case 4:
                betting_cards[column][row].side = 0;
                betting_cards[column][row].width += 2;
                if (betting_cards[column][row].width >= 16) {
                    betting_cards[column][row].state = 1;
                }
                break;
            case 5:
                betting_cards[column][row].side = 255;
                betting_cards[column][row].width -= 2;
                if (betting_cards[column][row].width <= 0) {
                    betting_cards[column][row].state = 0;
                }
                break;
            case 6:
                betting_cards[column][row].side = 255;
                betting_cards[column][row].width += 2;
                if (betting_cards[column][row].width >= 16) {
                    betting_cards[column][row].state = 2;
                }
                break;
            }
            SCREEN->cards[column][row].x0 = SCREEN->cards[column][row].x2 = column * CARD_SIZE + 23 - betting_cards[column][row].width;
            SCREEN->cards[column][row].x1 = SCREEN->cards[column][row].x3 = column * CARD_SIZE + 23 + betting_cards[column][row].width;
            if (player_takes_part && onlyPlayers) {
                COLOUR_WORD(SCREEN->cards[column][row]) = PLAIN_POLY_FT4;
                if (!betting_pairs[row * CARD_COLUMNS + column].first || !betting_pairs[row * CARD_COLUMNS + column].second) {
                    betting_cards[column][row].order = 1;
                }
            } else if (column == chosen_card_column && row == chosen_card_row && chosen_card_is_shown) {
                SCREEN->cards[column][row].r0 = SCREEN->cards[column][row].b0 = SCREEN->cards[column][row].g0 = chosen_card_blink & 8 ? 176 : 80;
                SCREEN->cards[column][row].code = 0x2E;
            } else {
                COLOUR_WORD(SCREEN->cards[column][row]) = PLAIN_POLY_FT4;
            }
            SCREEN->cards[column][row].u0 = SCREEN->cards[column][row].u2 = 64;
            SCREEN->cards[column][row].u1 = SCREEN->cards[column][row].u3 = 98;
            if (!betting_cards[column][row].side) {
                SCREEN->cards[column][row].tpage = GetTPage(1, 1, 576, 256);
                SCREEN->cards[column][row].clut = GetClut(320, 490);
                SCREEN->cards[column][row].v0 = SCREEN->cards[column][row].v1 = 0;
                SCREEN->cards[column][row].v2 = SCREEN->cards[column][row].v3 = 34;
                SCREEN->cards[column][row].y0 = row * CARD_SIZE + 41 - betting_cards[column][row].width / 4 + 4;
                SCREEN->cards[column][row].y1 = betting_cards[column][row].width / 4 + row * CARD_SIZE + 37;
                SCREEN->cards[column][row].y2 = betting_cards[column][row].width / 4 + row * CARD_SIZE + 71;
                SCREEN->cards[column][row].y3 = row * CARD_SIZE + 75 - betting_cards[column][row].width / 4 + 4;
            } else {
                SCREEN->cards[column][row].tpage = GetTPage(1, 1, 576, 256);
                SCREEN->cards[column][row].clut = GetClut(320, 491);
                SCREEN->cards[column][row].v0 = SCREEN->cards[column][row].v1 = 34;
                SCREEN->cards[column][row].v2 = SCREEN->cards[column][row].v3 = 68;
                SCREEN->cards[column][row].y0 = betting_cards[column][row].width / 4 + row * CARD_SIZE + 37;
                SCREEN->cards[column][row].y1 = row * CARD_SIZE + 41 - betting_cards[column][row].width / 4 + 4;
                SCREEN->cards[column][row].y2 = row * CARD_SIZE + 75 - betting_cards[column][row].width / 4 + 4;
                SCREEN->cards[column][row].y3 = betting_cards[column][row].width / 4 + row * CARD_SIZE + 71;
            }
            SCREEN->pictures[column][row] = SCREEN->cards[column][row];
            SCREEN->pictures[column][row].tpage = GetTPage(0, 0, 640, 256);
            SCREEN->pictures[column][row].clut = CLUT_AT(576, 488);
            SCREEN->pictures[column][row].u0 = SCREEN->pictures[column][row].u2 = column * CARD_SIZE;
            SCREEN->pictures[column][row].u1 = SCREEN->pictures[column][row].u3 = column * CARD_SIZE + 34;
            SCREEN->pictures[column][row].v0 = SCREEN->pictures[column][row].v1 = row * CARD_SIZE + 104;
            SCREEN->pictures[column][row].v2 = SCREEN->pictures[column][row].v3 = row * CARD_SIZE + 138;
            if (betting_cards[column][row].showsPrize) {
                SCREEN->prizes[column][row] = SCREEN->cards[column][row];
                SCREEN->prizes[column][row].tpage = GetTPage(0, 0, 640, 256);
                SCREEN->prizes[column][row].clut = CLUT_AT(576, 489);
                SCREEN->prizes[column][row].u0 = SCREEN->prizes[column][row].u2 = 208;
                SCREEN->prizes[column][row].u1 = SCREEN->prizes[column][row].u3 = 242;
                SCREEN->prizes[column][row].v0 = SCREEN->prizes[column][row].v1 = betting_cards[column][row].prizeRank * 34 + 144;
                SCREEN->prizes[column][row].v2 = SCREEN->prizes[column][row].v3 = betting_cards[column][row].prizeRank * 34 + 178;
                COLOUR_WORD(SCREEN->prizes[column][row]) = PLAIN_POLY_FT4;
                addPrim(&SCREEN->table[TABLE_PRIZES], &SCREEN->prizes[column][row]);
            }
            addPrim(&SCREEN->table[TABLE_PICTURES], &SCREEN->pictures[column][row]);
            addPrim(&SCREEN->table[TABLE_CARDS], &SCREEN->cards[column][row]);
        }
    }
}
