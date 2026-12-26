/* What the routines of the player, the torpedoes, the mines and the sea bed need beside submar.h. */
#ifndef PLAYER_AND_TORPEDOES_H
#define PLAYER_AND_TORPEDOES_H

#include "submar.h"

#define TORPEDOES_END (&torpedoes[TORPEDOES])
#define ENEMY_TORPEDOES (&torpedoes[FIRST_ENEMY_TORPEDO])

/* The states of a torpedo. */
#define TORPEDO_FREE 1
#define TORPEDO_HOMES 2              /* it steers toward its target */
#define TORPEDO_ASTRAY 4             /* it has lost its target and goes straight on */
#define TORPEDO_IN_GROUND 8          /* three ways to explode: in the ground or on a mine, */
#define TORPEDO_SPENT 0x10           /* at the end of its life, */
#define TORPEDO_HIT 0x20             /* and on its target */
#define TORPEDO_RUNS (TORPEDO_HOMES | TORPEDO_ASTRAY)
#define EXPLOSION_TIME 12

#define TURNED_RIGHT 1
#define TURNED_LEFT 2

/* The bits of the player's warnings. */
#define WARN_AHEAD 1                 /* the ground or the sea's end is near: straight ahead, */
#define WARN_LEFT 4                  /* and to either side */
#define WARN_RIGHT 8
#define WARN_GROUND 0x100            /* the submarine touches the ground */
#define WARN_STUCK 0x200             /* it cannot go on */
#define WARN_MINE 0x400
#define WARN_ENEMY_BEHIND 0x1000
#define WARN_TORPEDO_BEHIND 0x2000
#define WARN_ENEMY 0x4000
#define WARN_TORPEDO 0x8000

/* The buttons that steer. */
#define PAD_RISE 4
#define PAD_DIVE 1
#define PAD_VIEW 2
#define PAD_FAR_VIEW 8
#define PAD_FASTER 0x10
#define PAD_SLOWER 0x40
#define PAD_FIRE 0x80
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000
#define PAD_DIRECTIONS 0xF000

/* A view the player can choose. */
typedef struct {
    SVECTOR rot;
    s32 cameraOffset;
    s32 viewLength;
    s32 leansInTurns;
    s32 keepsPitch;
    s32 torpedoSide, torpedoUp;      /* where torpedoes start */
    s32 sonarRange, sonarRingWidth, sonarRingStep;
    s32 unk2C;
} SubView;

/* The shaking of the picture. submar.h has names for its later members too. */
typedef struct {
    s32 starts;                      /* set to begin it */
    s16 firstAngleX, firstAngleY;
    s32 step;                        /* how strong a hit makes it */
    s32 change;                      /* what each frame adds to the strength */
    s16 turnX, angleX;
    s16 turnY, angleY;
    s32 strength;
    s16 x, y;
} PictureShake;

extern PictureShake sub_picture_shake;

/* The three axes of a submarine or a torpedo, 4096 long. */
typedef struct {
    SVECTOR right;
    SVECTOR up;
    SVECTOR direction;
} SubAxes;

extern s32 player_sub_speeds[];
extern SubView sub_views[];
extern s32 torpedo_start_side;
extern s32 torpedo_start_up;
extern s32 sonar_ring_step;

extern void StartSubViewChange(s32 view);
extern void MoveSubView(void);
extern void GetPlayerSubAxes(SVECTOR *angles, SubAxes *axes);
extern void FirePlayerTorpedo(void);

#define WORD_OF(member) (*(s32 *)&(member))
#define LINK_TO(entry) (((u32)(entry) << 8) >> 8)
#define LINE_END 0x55555555
/* The place of a sine and its cosine in the table. */
#define TURN_INDEX(angle) (((angle) + 0x1000) & 0xFFF)
/* The sine and the cosine of an angle as one word: the cosine is the upper half. */
#define SINE_COSINE(angle) (*(u32 *)&sin_cos_rows[TURN_INDEX(angle)])

#define SHAKE_PICTURE(times) sub_picture_shake.strength += sub_picture_shake.step * (times)

#define SOUND_THREE(number, first, second) \
    sound_command.command = number; \
    sound_command.values[0] = first; \
    sound_command.values[1] = second

#endif
