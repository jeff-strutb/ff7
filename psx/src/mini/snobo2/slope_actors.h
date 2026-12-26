/* What stands and moves on the slope of the snowboard game of the Gold Saucer: the records of its places, what each
 * kind begins with, and the small routines all kinds share. */
#ifndef SLOPE_ACTORS_H
#define SLOPE_ACTORS_H

#include "saucer_board.h"

/* Where a thing stands: the way it looks, and its place in pixels, measured from the piece of the course. */
typedef struct { s16 turn, x, y, z; } SlopePlace;

/* a thing that comes in several kinds */
typedef struct {
    SlopePlace at;
    s16 kind;                   /* for a cube that circles: the angle it begins at */
} KindPlace;

typedef struct {
    SlopePlace at;
    s16 model;                  /* the cloth, */
    s16 secondModel;            /* and what holds it */
} BannerPlace;

/* a moogle that races the rider */
typedef struct {
    SlopePlace at;
    s16 startAngle;             /* where its swaying begins */
    s16 distance;               /* how far it races, in pixels */
} RacerPlace;

typedef struct {
    SlopePlace at;
    s16 height;                 /* how high it hangs */
    s16 isBig;                  /* a boulder, else an icicle */
    s16 neverFalls;
} HangingIcePlace;

typedef struct {
    SlopePlace at;
    s16 height;                 /* how high it floats */
    s16 spin;                   /* how fast it turns */
    s16 startAngle;
} FloatingCubePlace;

typedef struct {
    SlopePlace at;
    s16 startTime;
    s16 angleShift;             /* how fast it rolls to and fro, as a shift */
    s16 speedShift;             /* and how far */
    s16 isBig;
} SnowballPlace;

/* What moving the actors keeps in the fast RAM. It lies over the values of the slope's drawing and takes the place of
 * the rider's piece and the camera's matrix from them. */
typedef struct {
    s16 unk00;
    u8 isMoving;
    u8 unk03;
    s32 unk04[5];
    Place origin;               /* place of the piece the rider is on */
    s16 piece;                  /* number of that piece in the course */
    s16 unk26;
    s32 unk28[7];
    MATRIX screen;              /* the actor's matrix */
    MATRIX unk64;
    MATRIX view;
    s32 unkA4[126];
    VECTOR rider;               /* the rider's place in pixels */
    s32 unk2AC[62];
    SVECTOR way;                /* a movement, for the routines of the actors */
} ActorWork;

/* what each kind begins with */
extern ActorStart saucer_title_template;           /* a title */
extern ActorStart saucer_snowman_template;           /* snowman */
extern ActorStart saucer_big_snowman_template;           /* big snowman */
extern ActorStart saucer_crossing_moogle_template;           /* moogle on a snowboard that crosses the way */
extern ActorStart saucer_stuck_moogle_template;           /* moogle that sticks in the snow */
extern s16 saucer_stuck_moogle_models[4];               /* and the models of its legs */
extern ActorStart saucer_racing_moogle_template;           /* moogle on a snowboard that races */
extern ActorStart saucer_crossing_sled_template;           /* moogle on a sled that crosses the way */
extern ActorStart saucer_empty_sled_template;           /* sled without its moogle */
extern ActorStart saucer_racing_sled_template;           /* moogle on a sled that races */
extern ActorStart saucer_dome_template;           /* dome of snow */
extern ActorStart saucer_table_moogle_template;           /* moogle at a table, and what belongs to it */
extern ActorStart saucer_thrown_moogle_template;           /* moogle that flies out of a dome */
extern ActorStart saucer_running_moogle_template;           /* and one that will run away */
extern ActorStart saucer_snowball_template;           /* rolling snowball */
extern ActorStart saucer_snowball_moogle_template;           /* the moogle on it */
extern s16 saucer_running_moogle_models[6];               /* models of a moogle that runs */
extern ActorStart saucer_sign_moogle_template;           /* moogle with an arrow */
extern ActorStart saucer_balloon_template;           /* balloon */
extern u16 saucer_balloon_points[6];               /* and the points for each kind of it */
extern ActorStart saucer_course_1_tree_template;           /* tree of the first course */
extern ActorStart saucer_course_2_tree_template;           /* tree of the second course */
extern ActorStart saucer_banner_template;           /* banner */
extern ActorStart saucer_rock_spire_template;           /* pointed rock */
extern ActorStart saucer_ice_rock_template;           /* rock of ice */
extern ActorStart saucer_cactus_template;           /* cactus */
extern ActorStart saucer_hanging_ice_template;           /* hanging ice */
extern ActorStart saucer_circling_cube_template;           /* cube that flies in a circle */
extern ActorStart saucer_floating_cube_template;           /* cube that floats up and down */

extern Place saucer_piece_places[];              /* the places of the course's pieces */
extern s16 saucer_hit_piece;                  /* the piece something was hit on; balloons near it fly away */
extern s16 cleared_with_saucer_actors;
extern s32 rcos(s32 angle);

/* the routines that put a thing on a piece */
void PlaceSlopeSnowman(s16 piece, KindPlace *place);
void PlaceSlopeBigSnowman(s16 piece, KindPlace *place);
void PlaceCrossingMoogle(s16 piece, SlopePlace *place);
void PlaceRacingMoogle(s16 piece, RacerPlace *place);
void PlaceCrossingSled(s16 piece, SlopePlace *place);
void PlaceRacingSled(s16 piece, RacerPlace *place);
void PlaceSlopeDome(s16 piece, KindPlace *place);
void PlaceRollingSnowball(s16 piece, SnowballPlace *place);
void PlaceSignMoogle(s16 piece, KindPlace *place);
void PlaceSlopeBalloon(s16 piece, KindPlace *place);
void PlaceCourse1Tree(s16 piece, KindPlace *place);
void PlaceCourse2Tree(s16 piece, KindPlace *place);
void PlaceSlopeBanner(s16 piece, BannerPlace *place);
void PlaceRockSpire(s16 piece, SlopePlace *place);
void PlaceIceRock(s16 piece, KindPlace *place);
void PlaceSlopeCactus(s16 piece, SlopePlace *place);
void PlaceHangingIce(s16 piece, HangingIcePlace *place);
void PlaceCirclingCube(s16 piece, KindPlace *place);
void PlaceFloatingCube(s16 piece, FloatingCubePlace *place);
void CheckSlopeCeiling(void);

/* the routines of the actors */
void UpdateSlopeSnowman(StoryActor *actor);
void ThrowSlopeSnowman(StoryActor *actor);
void WobbleSlopeBigSnowman(StoryActor *actor);
void SwaySlopeBigSnowman(StoryActor *actor);
void MoveSlopeCrosser(StoryActor *actor);
void KnockOffSlopeBoarder(StoryActor *actor);
void ThrowSlopeBoarder(StoryActor *actor);
void ThrowSlopeSnowboard(StoryActor *actor);
void KickStuckSlopeMoogle(StoryActor *actor);
void DropSlopeMoogle(StoryActor *actor);
void MoveSlopeRacer(StoryActor *actor);
void LeaveSlopeRace(StoryActor *actor);
void MoveSledCrosser(StoryActor *actor);
void KnockOffSledMoogle(StoryActor *actor);
void ThrowSlopeMoogle(StoryActor *actor);
void ThrowSlopeSled(StoryActor *actor);
void MoveSledRacer(StoryActor *actor);
void LeaveSledRace(StoryActor *actor);
void ThrowDomePiece(StoryActor *actor);
void BlinkAngerBubble(StoryActor *actor);
void SeatTableMoogle(StoryActor *actor);
void AngerTableMoogle(StoryActor *actor);
void FadeTableMoogle(StoryActor *actor);
void ThrowMoogleTable(StoryActor *actor);
void ThrowMoogleCup(StoryActor *actor);
void RunSlopeMoogle(StoryActor *actor, ActorWork *work);
void ThrowSlopeSnowball(StoryActor *actor);
void UpdateSignMoogle(StoryActor *actor);
void HopSignMoogle(StoryActor *actor);
void KnockSignMoogle(StoryActor *actor);
void ThrowSignMoogle(StoryActor *actor);
void ReleaseSlopeBalloon(StoryActor *actor);
void UpdateTimeAttackTitle(StoryActor *actor);
void UpdateBoostTitle(StoryActor *actor);
void FellCourse1Tree(StoryActor *actor);
void FellCourse2Tree(StoryActor *actor);
void FellCactusBack(StoryActor *actor);
void FellCactusOn(StoryActor *actor);
void WaitHangingIce(StoryActor *actor);
void DropHangingIce(StoryActor *actor);
void FadeFallenIce(StoryActor *actor);
void RaiseSlopeCube(StoryActor *actor);
void FadeStorySnowman(StoryActor *actor);

/* The next actor that is free, or none. The search begins behind the last one that was found. */
extern __inline__ StoryActor *FindFreeActor(void)
{
    StoryActor *actor;
    s32 count;
    s32 index;

    count = 32;
    for (index = saucer_actor_slot; --count != -1; index = index + 1 & 31) {
        actor = &saucer_actors[index];
        if (actor->isUsed == 0) {
            saucer_actor_slot = index + 1 & 31;
            return actor;
        }
    }
    return NULL;
}

/* Puts a new actor on a piece of the course. With 2 in isUsed it stays when the rider has passed, and he can hit it
 * wherever he is. */
extern __inline__ StoryActor *AddActor(s16 piece, ActorStart *start, u8 isUsed)
{
    StoryActor *actor;

    actor = FindFreeActor();
    if (actor != NULL) {
        actor->isUsed = isUsed;
        actor->hitFlags = 0;
        actor->piece = piece;
        actor->look = *start;
        actor->velocity.x = 0;
        actor->velocity.y = 0;
        actor->velocity.z = 0;
        actor->goal = 0;
        actor->timer = 0;
        actor->counter = 0;
        actor->extraCount = 0;
        actor->fadeFrames = 0;
    }
    return actor;
}

/* Works out where a new actor begins from its place on a piece. */
extern __inline__ void SetStartPlace(s16 piece, ActorStart *start, SlopePlace *place)
{
    Place *origin;

    origin = &saucer_piece_places[piece];
    start->turn.vy = place->turn;
    start->place.x = place->x + origin->x << 12;
    start->place.y = place->y + origin->y << 12;
    start->place.z = place->z + origin->z << 12;
}

/* The height of the ground on the straight part of the first course, which begins with piece 142. */
extern __inline__ s32 GetSlopeGround(s32 z)
{
    z = (z >> 12) - 0xB042;
    return z * 0x5865 / 0x14A33 + 0x10A36 << 12;
}

/* The piece of that part a place lies on. */
extern __inline__ s32 GetPieceAt(s32 z)
{
    z = (z >> 12) - 0xB042;
    return z / 1483 + 142;
}

/* Lets an actor stand for 61 frames, flicker for 31 and go. */
extern __inline__ void FadeActor(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}

#endif
