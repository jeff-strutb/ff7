/* What the camera, the standings, the betting screen and the result screen of the chocobo race add to chocobo.h. */
#ifndef RACE_SCREENS_H
#define RACE_SCREENS_H

#include "ff7.h"
#include "chocobo.h"

/* The betting board: five columns of three cards. Each card stands for one pair of racers. */
#define CARD_COLUMNS 5
#define CARD_ROWS 3
#define CARDS (CARD_COLUMNS * CARD_ROWS)
#define CARD_SIZE 34                            /* from one card to the next, in screen dots */
#define TICKETS 3                               /* as many cards can be bought */
#define PRIZES 3

/* The buttons of the first pad the betting screen reads besides those of chocobo.h. */
#define PAD_UP 0x1000
#define PAD_DOWN 0x4000

/* What a primitive names its palette by, and a word with three colours and the primitive's kind. */
#define CLUT_AT(x, y) ((y) << 6 | (x) >> 4)
#define PLAIN_POLY_FT4 0x2E808080               /* half see-through */
#define PLAIN_SPRT 0x64808080
#define PLAIN_SPRT_16 0x7C808080
#define COLOUR_WORD(packet) (*(u32 *)&(packet).r0)

#define copyVector(to, from) (to)->vx = (from)->vx, (to)->vy = (from)->vy, (to)->vz = (from)->vz
#define setRGB0(p, red, green, blue) (p)->r0 = (red), (p)->g0 = (green), (p)->b0 = (blue)

/* The command for the sound driver, used as one record. */
#define SOUND (*(SoundCommand *)sound_command)

/* Entries of the ordering table. A higher one is drawn earlier. */
#define TABLE_MARK 1                            /* the mark of the racer the camera follows */
#define TABLE_SIGNS 2
#define TABLE_STANDINGS 3
#define TABLE_RESULT_SIGNS 30
#define TABLE_NUMBERS 60
#define TABLE_BETTING_SIGNS 130
#define TABLE_PRIZES 1002
#define TABLE_PICTURES 1003
#define TABLE_CARDS 1004
#define TABLE_PANELS 4000

/* The record FrameBuffer of chocobo.h once more, with the parts the screens before and after the race use. */
typedef union {
    POLY_FT4 ft4;
    POLY_FT3 ft3;
    SPRT sprt;
    SPRT_16 digit;
} ScreenPacket;                                 /* 0x28 bytes */

typedef struct {
    u32 table[0x1000];
    u32 textTable[4];                           /* 4000: the texts, drawn last */
    ScreenPacket packets[2500];                 /* 4010 */
    POLY_F4 marks[RACERS];                      /* 1C6B0 */
    POLY_FT4 panel;                             /* 1C740 */
    u8 unk1C768[0x18];
    POLY_F4 bar;                                /* 1C780 */
    u8 unk1C798[0x28];
    POLY_FT4 sign;                              /* 1C7C0 */
    u8 unk1C7E8[0x1B80];
    POLY_FT4 cards[CARD_COLUMNS][CARD_ROWS];    /* 1E368 */
    POLY_FT4 pictures[CARD_COLUMNS][CARD_ROWS]; /* 1E5C0: what is drawn on the cards */
    POLY_FT4 prizes[CARD_COLUMNS][CARD_ROWS];   /* 1E818 */
    DRAWENV drawEnv;                            /* 1EA70 */
    DISPENV dispEnv;                            /* 1EACC */
} ScreenFrame;                                  /* 0x1EAE0 bytes */

#define SCREEN ((ScreenFrame *)race_frame)
#define SCREENS ((ScreenFrame *)race_frame_buffers)
#define NEXT_PACKET (SCREEN->packets[course_packet_count])

/* Hangs the packet that was filled last into the table. */
#define ADD_PACKET(entry) { \
    addPrim(&SCREEN->table[entry], &NEXT_PACKET); \
    course_packet_count++; \
}

/* Which of the two pictures is built, as one record. Other code uses its two words as globals of their own. */
typedef struct {
    u8 picture;
    FrameBuffer *frame;
} DrawnPicture;

#define DRAWN (*(DrawnPicture *)picture_number)

/* The other one of the two pictures is built from here on. */
#define BEGIN_PICTURE(frame) { \
    DRAWN.picture ^= 1; \
    frame = race_frame_buffers; \
    if (race_frame == frame) { \
        frame++; \
    } \
    race_frame = frame; \
    ClearOTagR(frame->table, 0x1000); \
    ClearOTagR(SCREEN->textTable, 1); \
    DrawListSet(SCREEN->textTable); \
    if (DRAWN.picture) { \
        PacketPlaceSet(window_second_packets); \
    } else { \
        PacketPlaceSet(window_packet_buffers); \
    } \
    course_packet_count = 0; \
    DRAWN.frame = race_frame; \
}

/* The background of both screens: two pictures side by side, drawn at once. */
#define DRAW_BACKGROUND() { \
    PutDrawEnv(&SCREEN->drawEnv); \
    PutDispEnv(&SCREEN->dispEnv); \
    ClearImage(&SCREEN->drawEnv.clip, 0, 0, 0); \
    texture_page_packet.tpage = GetTPage(1, 0, 448, 256); \
    DrawPrim(&texture_page_packet); \
    DrawPrim(&betting_background_left); \
    texture_page_packet.tpage = GetTPage(1, 0, 576, 256); \
    DrawPrim(&texture_page_packet); \
    DrawPrim(&betting_background_right); \
}

/* One card of the betting board. */
typedef struct {
    s16 state;                                  /* 0 edge on, 1 shows its first side, 2 its second, 3 to 6 it turns */
    u8 width;                                   /* half of its width, 0 to 16 */
    u8 showsPrize;
    u8 side;                                    /* 0 the first one, 255 the second */
    u8 order;                                   /* the side it is to show, 1 or 2; 255 when it does */
    u8 prize;                                   /* number of the prize a ticket for it wins */
    u8 prizeRank;                               /* 0 to 2, 0 the most common */
} BettingCard;

/* The two racers a card stands for, and where the card lies. */
typedef struct {
    s16 first, second;
    s16 column, row;
} RacerPair;

/* A prize a class of races can offer. The first entry of a list is a count as one word. */
typedef struct {
    u8 prize;
    u8 needsGP;                                 /* only offered to a player with 1000 GP */
    u8 unk02;
    u8 isRare;                                  /* a race offers one of these at most */
} PrizeOffer;

/* How the chasing camera sits: the heights of the eye and of what it looks at, and how near it is (a shift). */
typedef struct {
    s16 height;
    s16 lookHeight;
    s16 nearness;
} CameraSeat;

/* the kernel's */
extern u8 window_packet_buffers[];                         /* packets of the text windows, for each of the two pictures */
extern u8 window_second_packets[];
extern u32 party_gil;                          /* the party's gil */

/* the camera */
extern SVECTOR camera_eye_goal;                      /* where the eye is to be */
extern SVECTOR camera_target_goal;                      /* and what it is to look at */
extern s32 camera_racer_is_unset;                          /* the camera's racer has to be set anew */
extern CameraSeat camera_seats[];
extern SVECTOR race_camera_eye;                      /* where the eye is; it follows camera_eye_goal */
extern SVECTOR race_camera_target;
extern VECTOR followed_ground;                       /* only y is used: height of the course where the followed racer is */
extern s16 kept_followed_racer;                          /* the racer and the camera a player's race did not switch to */
extern s16 kept_race_camera;

/* the angle tables */
extern u16 arc_sine_table[];                        /* arc sine by the coordinate from -4096 on */

/* the standings */
extern RaceColour map_mark_colours[];                 /* colours of the marks on the map */
extern RaceColour player_map_mark_colours[];                 /* those of the player's, by the colour of the chocobo */
extern s32 standings_animation_pictures[];                        /* picture of a racer by its animation */
extern s32 standings_place_pictures[];                        /* and by its place at the end */
extern SPRT leave_sign_left;                         /* two signs that blink when the race may be left */
extern SPRT leave_sign_right;
extern POLY_FT4 automatic_sign;                     /* signs of a player's race: runs by itself, or by the pad */
extern POLY_FT4 manual_sign;
extern s32 standings_line_heights[];                        /* heights of the six lines of the standings */
extern s32 racer_palettes[];                        /* palettes of the six racers, 8 words each */
extern s32 player_palette_colour_3[];                        /* palettes for the colours of chocobos */
extern s32 player_palette_colour_2[];
extern s32 player_palette_colour_1[];
extern s32 player_palette_plain[];
extern SPRT standings_pictures[];                       /* the standings: how each racer does */
extern SPRT standings_numbers[];                       /* and its number */

/* the screens before and after the race */
extern const SPRT betting_signs[];                 /* the signs of the betting screen */
extern const SPRT result_signs[];                 /* and of the result screen */
extern s32 ticket_prices[][TICKETS + 1];           /* what so many tickets cost, by the class */
extern RECT both_pictures_area;                         /* the whole of both pictures */
extern s32 paddock_turn_x;                          /* how the models in the paddock are turned */
extern s32 paddock_turn_y;
extern s32 paddock_turn_z;
extern POLY_F4 screen_shade_packet;                      /* the shade over the whole screen */
extern s32 result_line_heights[];                        /* heights of the six lines of the result */
extern RacerPair betting_pairs[];
extern SPRT betting_background_left;                         /* the two halves of the background */
extern SPRT betting_background_right;
extern POLY_FT3 texture_page_packet;                     /* draws nothing, sets the texture page */
extern s32 paddock_animation_frame;                          /* frame of the models in the paddock, in 256ths */
extern POLY_FT4 betting_panels[];                   /* panels of the betting screen, ten for each class */
extern POLY_FT4 result_panels[];                   /* and of the result screen, nine for each */
extern PrizeOffer prize_offers_class_3[];                 /* what the classes 3, 2, 1 and 0 can offer */
extern PrizeOffer prize_offers_class_2[];
extern PrizeOffer prize_offers_class_1[];
extern PrizeOffer prize_offers_class_0[];
extern u8 race_prize_names[][16];                     /* names of the prizes */
extern s32 paddock_place_z;                          /* where the models in the paddock stand: z, y and x */
extern s32 paddock_place_y;
extern s32 paddock_place_x;
extern PrizeOffer *race_prize_offers;                  /* the list of this race */
extern s32 race_prizes[];                        /* the three prizes of this race */
extern s32 chosen_card_blink;                          /* makes the chosen card blink */
extern s32 chosen_card_is_shown;                          /* the chosen card is shown */
extern s32 chosen_card_column;                          /* column and row of the chosen card */
extern s32 chosen_card_row;
extern BettingCard betting_cards[CARD_COLUMNS][CARD_ROWS];
extern u32 *betting_money;                         /* the money the tickets are paid from */

void PacketPlaceSet(u8 *packets);
void DrawListSet(u32 *table);
void DrawModeAdd(s32 dither, s32 toShown, s32 tpage, RECT *window);
void DrawMenuTextLow(s32 x, s32 y, u8 *text, s32 colour);
void DrawNumberLow(s32 x, s32 y, s32 number, s32 digits, s32 colour);
void RotMatrix(SVECTOR *turn, MATRIX *to);
void RotMatrixYXZ(SVECTOR *turn, MATRIX *to);
void TransMatrix(MATRIX *matrix, VECTOR *place);
void MulMatrix2(MATRIX *left, MATRIX *right);
void ApplyMatrix(MATRIX *matrix, SVECTOR *from, VECTOR *to);
void SetRotMatrix(MATRIX *matrix);
void SetTransMatrix(MATRIX *matrix);
void RotTrans(SVECTOR *from, VECTOR *to, s32 *flags);
void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
void DrawPrim(void *packet);

void BuildRaceLookMatrix(MATRIX *view, SVECTOR *eye, SVECTOR *target);
void ChooseRaceCamera(void);
void ApplyRaceCamera(void);
void DrawBettingNumber(u32 number, s32 x, s32 y);
void ShowPaddockRacer(s32 number);
void SetUpBettingCards(void);
void TurnBettingCards(s32 onlyPlayers);
void DrawPrizeList(void);
void DrawRaceText(u8 *text, s32 length, s32 x, s32 y);

#endif
