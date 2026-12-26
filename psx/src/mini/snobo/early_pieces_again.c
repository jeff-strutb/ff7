/* The same code as mini/snobo/early_pieces.c, with the addresses of snobo (tools/clone.py). */
#include "ff7.h"
typedef struct { s32 x, y, z; } Place;
typedef struct StoryActor StoryActor;
typedef struct {
    s16 model;
    s16 secondModel;            /* drawn at the same place, 0 for none */
    s16 scaleShift;             /* how often its size is doubled */
    s16 unk06;
    s32 drawMode;               /* how the model is coloured, */
    s32 drawValue;              /* and the value that goes with it */
    s16 radius;                 /* distance at which it is hit, 0 when it cannot be */
    s16 height;                 /* height up to which it is hit */
    s16 lowHeight;              /* height above which a hit is one from above */
    u8 hitSteps[4];             /* the rider's step after a hit: slow, slow from above, fast, fast from above */
    SVECTOR turn;               /* the fourth value is set while the matrix fits the turns */
    s16 unk22;
    Place place;                /* a pixel is 0x1000 */
    s32 floor;                  /* height of the ground under it */
    void (*move)(StoryActor *actor);
    s32 values[4];              /* for its routine */
} ActorStart;
struct StoryActor {
    u8 isUsed;
    u8 hitFlags;                /* 1: the rider touches it, 2: he does so at a speed above 256 */
    s16 piece;                  /* the piece of the course it stands on */
    ActorStart look;
    MATRIX turnMatrix;
    Place velocity;             /* movement per frame */
    s32 goal;                   /* which of two places it goes to */
    s32 hitVelocityX;           /* the rider's movement when he hit it */
    s32 hitVelocityZ;
    s16 timer;
    s16 counter;
    s16 extraCount;
    s16 fadeFrames;             /* with an odd number it is not drawn */
};
extern ActorStart story_balloon_template;
extern StoryActor story_actors[32];
extern s16 story_actor_slot;
extern __inline__ StoryActor *FindFreeStoryActor(void)
{
    StoryActor *actor;
    s32 count;
    s32 index;

    count = 32;
    for (index = story_actor_slot; --count != -1; index = index + 1 & 31) {
        actor = &story_actors[index];
        if (actor->isUsed == 0) {
            story_actor_slot = index + 1 & 31;
            return actor;
        }
    }
    return NULL;
}
extern __inline__ StoryActor *AddStoryActor(s16 piece, ActorStart *start)
{
    StoryActor *actor;

    actor = FindFreeStoryActor();
    if (actor != NULL) {
        actor->isUsed = 1;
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
extern __inline__ void AddStoryBalloon(s16 piece, s16 turn, s16 kind, Place *place)
{
    story_balloon_template.values[0] = kind;
    story_balloon_template.model = 240;
    story_balloon_template.drawValue = kind << 6 | 0x2007C00;
    story_balloon_template.turn.vy = turn;
    story_balloon_template.place.x = place->x;
    story_balloon_template.place.y = place->y - 0xA0000;
    story_balloon_template.place.z = place->z;
    AddStoryActor(piece, &story_balloon_template);
}
extern Place piece_146_balloon_place;
extern Place piece_156_balloon_place;

/*
 * @routine snobo 800B00A0 PlaceStoryPiece146Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 146 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece146Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 0, &piece_146_balloon_place);
    }
}

/*
 * @routine snobo 800B035C PlaceStoryPiece156Balloon
 * WHAT IT DOES: Puts a balloon worth one point on piece 156 of the course.
 * HOW: Only when the piece is drawn for the first time: a balloon of kind 0, turned by 2560 (4096 is a full turn),
 *      160 pixels above its place.
 * Entry: the piece's number, whether it is drawn for the first time. Exit: nothing.
 */
void PlaceStoryPiece156Balloon(s32 piece, s32 isFirst)
{
    if (isFirst != 0) {
        AddStoryBalloon(piece, 2560, 0, &piece_156_balloon_place);
    }
}
