/* What stands on the slope of the snowboard game in the story: the moving things, which are actors here, and the
 * routines that put each kind of them on a piece of the course. */
#ifndef STORY_PIECES_H
#define STORY_PIECES_H

typedef struct StoryActor StoryActor;

/* What an actor begins with. Each kind has one of these; what differs from actor to actor is filled in
 * before it is copied. */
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

/* The numbers that say where a moogle starts, and how it runs. The one that runs to and fro has eight, */
enum { PATROL_X, PATROL_Y, PATROL_Z, PATROL_LEFT_END, PATROL_RIGHT_END, PATROL_VELOCITY_X, PATROL_VELOCITY_Z,
       PATROL_GOAL };
/* and the one that runs across the way has seven. It starts when the rider has come as far as RIDER_Z. */
enum { CROSSING_X, CROSSING_Y, CROSSING_Z, CROSSING_STOP_X, CROSSING_RIDER_Z, CROSSING_VELOCITY_X,
       CROSSING_VELOCITY_Z };

typedef struct {
    Place place;                /* on the ground under it */
    s32 height;                 /* how high it hangs */
} StalactitePlace;

/* what each kind begins with */
extern ActorStart story_snowman_template;
extern ActorStart story_big_snowman_template;
extern ActorStart story_log_template;
extern ActorStart story_dome_template;
extern ActorStart story_crystal_group_template;
extern ActorStart story_crystal_template;
extern ActorStart story_snowy_rock_template;
extern ActorStart story_ice_rock_template;
extern ActorStart story_balloon_template;
extern ActorStart story_tree_template;
extern ActorStart story_patrol_template;
extern ActorStart story_runner_template;

/* the actors */
extern StoryActor story_actors[32];
extern s16 story_actor_slot;
extern s16 story_hit_piece;

/* the routines of the actors, in other files */
void UpdateStorySnowman(StoryActor *actor);
void HopStorySnowman(StoryActor *actor);
void DropStoryStalactite(StoryActor *actor);
void BounceStorySnowball(StoryActor *actor);
void PlaceStoryStalactite(s16 piece, s16 turn, s16 kind, StalactitePlace *place);
void PlaceStoryBouncingBall(s16 piece, s16 turn, s16 kind, Place *place);
void PlaceStoryCrossingBall(s16 piece, s16 kind, Place *place);

/* The next actor that is free, or none. The search begins behind the last one that was found. */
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

/* Puts a new actor on a piece of the course. */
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

/* A figure of snow: 0 is a snowman, 1 a moogle, 2 a chocobo. The chocobo hops, the others stand still. */
extern __inline__ void AddStorySnowman(s16 piece, s16 turn, s16 kind, Place *place)
{
    story_snowman_template.model = kind + 234;
    story_snowman_template.turn.vy = turn;
    story_snowman_template.place.x = place->x;
    story_snowman_template.floor = place->y;
    story_snowman_template.place.y = story_snowman_template.floor;
    story_snowman_template.place.z = place->z;
    if (kind == 2) {
        story_snowman_template.move = HopStorySnowman;
    } else {
        story_snowman_template.move = UpdateStorySnowman;
    }
    AddStoryActor(piece, &story_snowman_template);
}

/* A big figure of snow, of the same three kinds. */
extern __inline__ void AddStoryBigSnowman(s16 piece, s16 turn, s16 kind, Place *place)
{
    story_big_snowman_template.model = kind + 234;
    story_big_snowman_template.turn.vy = turn;
    story_big_snowman_template.place.x = place->x;
    story_big_snowman_template.place.y = place->y;
    story_big_snowman_template.place.z = place->z;
    AddStoryActor(piece, &story_big_snowman_template);
}

extern __inline__ void AddStoryLog(s16 piece, s16 turn, s16 kind, Place *place)
{
    story_log_template.model = kind + 237;
    story_log_template.turn.vy = turn;
    story_log_template.place.x = place->x;
    story_log_template.place.y = place->y;
    story_log_template.place.z = place->z;
    AddStoryActor(piece, &story_log_template);
}

/* A dome of snow. */
extern __inline__ void AddStoryDome(s16 piece, s16 turn, Place *place)
{
    story_dome_template.turn.vy = turn;
    story_dome_template.place.x = place->x;
    story_dome_template.place.y = place->y;
    story_dome_template.place.z = place->z;
    AddStoryActor(piece, &story_dome_template);
}

/* A group of crystals: 0 is white, 1 yellow, 2 purple. */
extern __inline__ void AddStoryCrystalGroup(s16 piece, s16 turn, s16 kind, Place *place)
{
    story_crystal_group_template.model = kind * 3 + 248;
    story_crystal_group_template.turn.vy = turn;
    story_crystal_group_template.place.x = place->x;
    story_crystal_group_template.place.z = place->z;
    story_crystal_group_template.place.y = place->y;
    story_crystal_group_template.floor = place->y + 0x400000;
    AddStoryActor(piece, &story_crystal_group_template);
}

/* A single crystal: 249 is white, 252 yellow, 255 purple. */
extern __inline__ void AddStoryCrystal(s16 piece, s16 turn, s16 model, Place *place)
{
    story_crystal_template.model = model;
    story_crystal_template.turn.vy = turn;
    story_crystal_template.place.x = place->x;
    story_crystal_template.place.y = place->y;
    story_crystal_template.place.z = place->z;
    story_crystal_template.floor = place->y + 0x400000;
    AddStoryActor(piece, &story_crystal_template);
}

extern __inline__ void AddStorySnowyRock(s16 piece, s16 kind, Place *place)
{
    story_snowy_rock_template.model = kind + 257;
    story_snowy_rock_template.turn.vy = 0xE00;
    story_snowy_rock_template.place.x = place->x;
    story_snowy_rock_template.place.y = place->y;
    story_snowy_rock_template.place.z = place->z;
    AddStoryActor(piece, &story_snowy_rock_template);
}

extern __inline__ void AddStoryIceRock(s16 piece, Place *place)
{
    story_ice_rock_template.turn.vy = 568;
    story_ice_rock_template.place.x = place->x;
    story_ice_rock_template.place.y = place->y;
    story_ice_rock_template.place.z = place->z;
    AddStoryActor(piece, &story_ice_rock_template);
}

/* A balloon, 160 pixels above its place. The kind gives its colours and its points. */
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

extern __inline__ void AddStoryTree(s16 piece, s16 turn, Place *place, s32 kind)
{
    story_tree_template.model = kind + 230;
    story_tree_template.turn.vy = turn;
    story_tree_template.place.x = place->x;
    story_tree_template.place.y = place->y;
    story_tree_template.place.z = place->z;
    AddStoryActor(piece, &story_tree_template);
}

/* A moogle that runs to and fro. */
extern __inline__ void AddStoryPatrol(s16 piece, s16 turn, s32 *start)
{
    StoryActor *actor;

    story_patrol_template.turn.vy = turn;
    story_patrol_template.place.x = start[PATROL_X];
    story_patrol_template.place.y = start[PATROL_Y];
    story_patrol_template.floor = start[PATROL_Y] + 0x600000;
    story_patrol_template.place.z = start[PATROL_Z];
    story_patrol_template.values[0] = start[PATROL_LEFT_END];
    story_patrol_template.values[1] = start[PATROL_RIGHT_END];
    actor = AddStoryActor(piece, &story_patrol_template);
    actor->velocity.x = start[PATROL_VELOCITY_X];
    actor->velocity.z = start[PATROL_VELOCITY_Z];
    actor->goal = start[PATROL_GOAL];
}

/* A moogle that runs across the way before the rider. */
extern __inline__ void AddStoryRunner(s16 piece, s16 turn, s32 *start)
{
    StoryActor *actor;

    story_runner_template.turn.vy = turn;
    story_runner_template.place.x = start[CROSSING_X];
    story_runner_template.place.y = start[CROSSING_Y];
    story_runner_template.floor = start[CROSSING_Y] + 0x600000;
    story_runner_template.place.z = start[CROSSING_Z];
    story_runner_template.values[0] = start[CROSSING_STOP_X];
    story_runner_template.values[1] = start[CROSSING_RIDER_Z];
    actor = AddStoryActor(piece, &story_runner_template);
    actor->velocity.x = start[CROSSING_VELOCITY_X];
    actor->velocity.z = start[CROSSING_VELOCITY_Z];
}

#endif
