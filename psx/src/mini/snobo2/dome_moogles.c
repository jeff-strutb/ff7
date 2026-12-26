/* The domes of snow in the snowboard game of the Gold Saucer, and the moogles that are in them. */
#include "ff7.h"
#include "slope_actors.h"

/* what a dome holds */
enum { DOME_TABLE = 1, DOME_FLYING_MOOGLE, DOME_LEFT_RUNNER, DOME_RIGHT_RUNNER };

/* the actors a moogle at its table keeps */
enum { TABLE_BUBBLE, TABLE_TABLE, TABLE_CUP };

void AddTableMoogle(StoryActor *actor);
void AddThrownDomeMoogle(StoryActor *actor);
void AddRunningDomeMoogle(StoryActor *actor, s32 isRight);
s16 GetRunningMoogleModel(s32 step);

/*
 * @routine snobo2 800AFD7C PlaceSlopeDome
 * WHAT IT DOES: Puts a dome of snow on a piece of the course. With the clock there is none.
 * HOW: The kind goes into the first of the actor's own values, where the dome's routine looks when it breaks.
 * Entry: the piece, the place; the kind says what is in the dome. Exit: one more actor.
 */
void PlaceSlopeDome(s16 piece, KindPlace *place)
{
    saucer_dome_template.values[0] = place->kind;
    if (saucer_is_race_against_clock == 0) {
        SetStartPlace(piece, &saucer_dome_template, &place->at);
        AddActor(piece, &saucer_dome_template, 1);
    }
}

/*
 * @routine snobo2 800AFEFC BreakSlopeDome
 * WHAT IT DOES: Waits until the rider hits the dome. A hard hit breaks it into three pieces and lets out what is in it, a
 *      soft one lets it go.
 * HOW: The pieces fly to three sides. The heights to which the two new ones shall fly are written to the first piece
 *      instead. Without a free actor for a piece nothing comes out.
 * Entry: the actor. Exit: its next routine, once it was hit, and up to six more actors.
 */
void BreakSlopeDome(StoryActor *actor)
{
    StoryActor *part;

    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 240, 0);
            actor->look.radius = 0;
            actor->velocity.x = -0x1260;
            actor->velocity.y = -0x24000;
            actor->velocity.z = -0x1A40;
            actor->look.model++;
            actor->look.move = ThrowDomePiece;
            part = FindFreeActor();
            if (part == NULL) {
                return;
            }
            *part = *actor;
            part->velocity.x = -actor->velocity.z;
            actor->velocity.y = -0x24800;
            part->velocity.z = actor->velocity.x;
            part->look.model = actor->look.model + 1;
            part = FindFreeActor();
            if (part == NULL) {
                return;
            }
            *part = *actor;
            part->velocity.x = actor->velocity.z;
            actor->velocity.y = -0x23800;
            part->velocity.z = -actor->velocity.x;
            part->look.model = actor->look.model + 2;
            switch (actor->look.values[0]) {
            case DOME_TABLE:
                AddTableMoogle(actor);
                break;
            case DOME_FLYING_MOOGLE:
                AddThrownDomeMoogle(actor);
                break;
            case DOME_LEFT_RUNNER:
                AddRunningDomeMoogle(actor, 0);
                break;
            case DOME_RIGHT_RUNNER:
                AddRunningDomeMoogle(actor, 1);
                break;
            }
        } else {
            actor->look.move = FadeStorySnowman;
        }
    }
}

/*
 * @routine snobo2 800B027C AddTableMoogle
 * WHAT IT DOES: Puts a moogle that sits at a table where a dome has broken.
 * HOW: Four actors: the moogle, a bubble above it that is not seen yet, the table and the cup. The moogle keeps the
 *      other three.
 * Entry: the actor of the dome. Exit: four more actors.
 */
void AddTableMoogle(StoryActor *actor)
{
    StoryActor *moogle;
    StoryActor *thing;

    saucer_table_moogle_template.model = 216;
    saucer_table_moogle_template.secondModel = 217;
    saucer_table_moogle_template.place.x = actor->look.place.x;
    saucer_table_moogle_template.place.y = actor->look.place.y;
    saucer_table_moogle_template.place.z = actor->look.place.z;
    saucer_table_moogle_template.floor = saucer_table_moogle_template.place.y + 0x600000;
    saucer_table_moogle_template.move = SeatTableMoogle;
    moogle = AddActor(actor->piece, &saucer_table_moogle_template, 1);
    saucer_table_moogle_template.model = 0;
    saucer_table_moogle_template.secondModel = 0;
    saucer_table_moogle_template.move = BlinkAngerBubble;
    moogle->look.values[TABLE_BUBBLE] = (s32)AddActor(actor->piece, &saucer_table_moogle_template, 1);
    saucer_table_moogle_template.model = 220;
    saucer_table_moogle_template.secondModel = 0;
    saucer_table_moogle_template.place.x = actor->look.place.x;
    saucer_table_moogle_template.place.y = actor->look.place.y - 0x22000;
    saucer_table_moogle_template.place.z = actor->look.place.z - 0x80000;
    saucer_table_moogle_template.move = NULL;
    thing = AddActor(actor->piece, &saucer_table_moogle_template, 1);
    moogle->look.values[TABLE_TABLE] = (s32)thing;
    thing->velocity.y = -0x18000;
    saucer_table_moogle_template.model = 221;
    saucer_table_moogle_template.secondModel = 0;
    saucer_table_moogle_template.move = NULL;
    thing = AddActor(actor->piece, &saucer_table_moogle_template, 1);
    moogle->look.values[TABLE_CUP] = (s32)thing;
    thing->velocity.y = -0x1E000;
}

/*
 * @routine snobo2 800B0748 BlinkAngerBubble
 * WHAT IT DOES: Lets the bubble above the angry moogle blink. From frame 61 on it is there for four frames of eight.
 * HOW: Counts the frames; from then on bit 2 of the count tells whether the bubble's model is shown or none.
 * Entry: the actor. Exit: its model.
 */
void BlinkAngerBubble(StoryActor *actor)
{
    s32 frame;

    frame = actor->timer++;
    if (frame > 60) {
        actor->look.model = frame & 4 ? 222 : 0;
    }
}

/*
 * @routine snobo2 800B0788 SeatTableMoogle
 * WHAT IT DOES: Lets the moogle sit at its table for 121 frames. Then it jumps up and throws the table at the rider.
 * HOW: The table gets a sixteenth of the way to him as its movement, and he falls when it hits him. The cup flies to a
 *      side by chance.
 * Entry: the actor. Exit: the next routines of the moogle, the table and the cup.
 */
void SeatTableMoogle(StoryActor *actor)
{
    StoryActor *thing;

    if (actor->timer++ > 120) {
        actor->timer = 0;
        actor->look.model = 218;
        actor->look.secondModel = 219;
        actor->look.move = AngerTableMoogle;
        actor->look.radius = 64;
        actor->look.height = 128;
        thing = (StoryActor *)actor->look.values[TABLE_TABLE];
        thing->look.move = ThrowMoogleTable;
        thing->look.radius = 192;
        thing->look.height = 64;
        thing->look.hitSteps[0] = thing->look.hitSteps[1] = thing->look.hitSteps[2] = thing->look.hitSteps[3] = 12;
        thing->velocity.x = saucer_rider.place.vx - thing->look.place.x >> 4;
        thing->velocity.z = saucer_rider.place.vz - thing->look.place.z >> 4;
        thing = (StoryActor *)actor->look.values[TABLE_CUP];
        thing->look.move = ThrowMoogleCup;
        thing->velocity.x = (16 - (rand() & 31)) * 0x800;
    }
}

/*
 * @routine snobo2 800B0888 AngerTableMoogle
 * WHAT IT DOES: Lets the angry moogle stand, and sit down again after 61 frames.
 * HOW: A hard hit throws it up and takes the bubble away, a soft one lets both go.
 * Entry: the actor. Exit: its models, and its next routine once it was hit.
 */
void AngerTableMoogle(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->hitFlags = 0;
            actor->look.radius = 0;
            actor->velocity.x = actor->hitVelocityX;
            actor->velocity.y = -0x20000;
            actor->velocity.z = actor->hitVelocityZ;
            actor->look.model = 202;
            actor->look.secondModel = 208;
            ((StoryActor *)actor->look.values[TABLE_BUBBLE])->isUsed = 0;
            actor->look.move = ThrowSlopeMoogle;
            PlaySnowboardSound(3, 309, 0);
        } else {
            actor->timer = 0;
            actor->look.move = FadeTableMoogle;
        }
    } else if (++actor->timer == 61) {
        actor->look.model = 216;
        actor->look.secondModel = 217;
    }
}

/*
 * @routine snobo2 800B0960 FadeTableMoogle
 * WHAT IT DOES: Lets the angry moogle and its bubble stand for 61 frames, flicker for 31 and go.
 * HOW: The bubble gets the moogle's count of fade frames each time, so both flicker together. The bubble is found in
 *      the moogle's own values.
 * Entry: the actor. Exit: both actors are free at the end.
 */
void FadeTableMoogle(StoryActor *actor)
{
    StoryActor *bubble;

    if (actor->timer++ > 60) {
        bubble = (StoryActor *)actor->look.values[TABLE_BUBBLE];
        if (actor->fadeFrames++ > 30) {
            actor->isUsed = 0;
            bubble->isUsed = 0;
        } else {
            bubble->fadeFrames = actor->fadeFrames;
        }
    }
}

/*
 * @routine snobo2 800B09B8 ThrowMoogleTable
 * WHAT IT DOES: Lets the table fly at the rider, turning over for 21 frames, until it is on the ground.
 * HOW: Once it has hit him it cannot do so again.
 * Entry: the actor. Exit: its place, its next routine on the ground.
 */
void ThrowMoogleTable(StoryActor *actor)
{
    s32 nextY;
    s32 ground;

    actor->look.place.x += actor->velocity.x;
    actor->look.place.z += actor->velocity.z;
    actor->velocity.y += 0x1000;
    nextY = actor->velocity.y + actor->look.place.y;
    ground = GetSlopeGround(actor->look.place.z);
    if (nextY > ground) {
        nextY = ground;
        actor->look.radius = 0;
        actor->look.move = FadeStorySnowman;
    }
    actor->look.place.y = nextY;
    if (actor->counter++ < 21) {
        actor->look.turn.vx += 96;
        actor->look.turn.pad = 0;
    }
    if (actor->hitFlags != 0) {
        actor->look.radius = 0;
        actor->hitFlags = 0;
        PlaySnowboardSound(3, 240, 0);
    }
}

/*
 * @routine snobo2 800B0AE4 ThrowMoogleCup
 * WHAT IT DOES: Lets the cup fly against the way of the ride, 4 pixels a frame, until it is on the ground.
 * HOW: Sideways it keeps its speed, and it falls faster by a pixel a frame. When the next step would take it below
 *      the ground it is put there, and the routine that lets things stand, flicker and go takes over.
 * Entry: the actor. Exit: its place, its next routine on the ground.
 */
void ThrowMoogleCup(StoryActor *actor)
{
    s32 nextY;
    s32 ground;

    actor->look.place.x += actor->velocity.x;
    actor->look.place.z -= 0x4000;
    actor->velocity.y += 0x1000;
    nextY = actor->velocity.y + actor->look.place.y;
    ground = GetSlopeGround(actor->look.place.z) + 32;
    if (nextY > ground) {
        nextY = ground;
        actor->look.move = FadeStorySnowman;
    }
    actor->look.place.y = nextY;
}

/*
 * @routine snobo2 800B0BA8 AddThrownDomeMoogle
 * WHAT IT DOES: Lets a moogle fly out of a dome that has broken, with the place and movement of the dome's first piece.
 * HOW: The place, with the height of the ground, goes into what such a moogle begins with; the movement is copied
 *      into the new actor. It is not looked at whether an actor was free.
 * Entry: the actor of the dome. Exit: one more actor.
 */
void AddThrownDomeMoogle(StoryActor *actor)
{
    StoryActor *moogle;

    *(VECTOR *)&saucer_thrown_moogle_template.place = *(VECTOR *)&actor->look.place;
    moogle = AddActor(saucer_piece_in_course, &saucer_thrown_moogle_template, 1);
    *(VECTOR *)&moogle->velocity = *(VECTOR *)&actor->velocity;
}

/*
 * @routine snobo2 800B0CF0 AddRunningDomeMoogle
 * WHAT IT DOES: Lets a moogle fly out of a dome that has broken, which will run away in a curve.
 * HOW: As for the moogle that only flies out, but the first of its own values is set to 32 or -32: the turn it makes
 *      in each frame once it runs. It is not looked at whether an actor was free.
 * Entry: the actor of the dome, the side it will turn to. Exit: one more actor.
 */
void AddRunningDomeMoogle(StoryActor *actor, s32 isRight)
{
    StoryActor *moogle;

    saucer_running_moogle_template.values[0] = isRight ? 32 : -32;
    *(VECTOR *)&saucer_running_moogle_template.place = *(VECTOR *)&actor->look.place;
    moogle = AddActor(saucer_piece_in_course, &saucer_running_moogle_template, 1);
    *(VECTOR *)&moogle->velocity = *(VECTOR *)&actor->velocity;
}

/*
 * @routine snobo2 800B0E54 LandDomeMoogle
 * WHAT IT DOES: Lets a moogle from a dome fly, turning over, until it stands on the ground.
 * HOW: It falls faster by a pixel a frame and turns over once in 64 frames. When it comes down to 64 pixels above the
 *      ground it is put on it, gets the models, size and hits of a standing moogle and a sound, and the routine that
 *      lets it run takes over.
 * Entry: the actor. Exit: its place, its next routine on the ground. It is free when the rider is more than 512 pixels
 *      past it.
 */
void LandDomeMoogle(StoryActor *actor)
{
    s32 nextY;
    s32 distance;
    s32 ground;

    distance = saucer_rider.place.vz - actor->look.place.z >> 12;
    if (distance > 512) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        ground = GetSlopeGround(actor->look.place.z);
        actor->velocity.y += 0x1000;
        nextY = actor->velocity.y + actor->look.place.y;
        if (actor->velocity.y > 0 && nextY > ground - 0x40000) {
            actor->isUsed = 1;
            actor->look.model = 219;
            actor->look.secondModel = 218;
            actor->look.radius = 64;
            actor->look.place.y = ground;
            actor->look.turn.vx = 0;
            actor->look.turn.vy = 0;
            actor->look.turn.pad = 0;
            actor->look.height = actor->look.lowHeight = 64;
            actor->look.hitSteps[2] = actor->look.hitSteps[3] = 10;
            actor->timer = actor->counter = 0;
            actor->look.move = (void (*)(StoryActor *))RunSlopeMoogle;
            PlaySnowboardSound(3, 56, 0);
        } else {
            actor->look.place.y = nextY;
            if (actor->counter++ < 64) {
                actor->look.turn.vx -= 64;
                actor->look.turn.pad = 0;
            }
        }
    }
}

/*
 * @routine snobo2 800B0FE4 RunSlopeMoogle
 * WHAT IT DOES: Lets a moogle run away in a curve, 12 pixels a frame, after it has stood for 15 frames.
 * HOW: At the edge of the course it falls over. The models for that are set, but those for running take their place at
 *      once. A hard hit throws it up, a soft one lets it go.
 * Entry: the actor, the fast RAM. Exit: its place and turn, and its next routine once it was hit.
 */
void RunSlopeMoogle(StoryActor *actor, ActorWork *work)
{
    s32 turn;                   /* and then the place across the slope */

    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->hitFlags = 0;
            actor->look.radius = 0;
            actor->velocity.x = actor->hitVelocityX;
            actor->velocity.y = -0x20000;
            actor->velocity.z = actor->hitVelocityZ;
            actor->look.model = 202;
            actor->look.secondModel = 208;
            actor->look.move = ThrowSlopeMoogle;
            PlaySnowboardSound(3, 309, 0);
        } else {
            actor->timer = 0;
            actor->look.move = FadeStorySnowman;
        }
    } else if (actor->counter != 0) {
        if (actor->look.turn.vx != 0x400) {
            actor->look.turn.vx += 128;
            actor->look.turn.pad = 0;
        }
    } else if (actor->timer++ >= 15) {
        actor->look.turn.vy += actor->look.values[0];
        turn = actor->look.turn.vy;
        actor->look.turn.vy = turn;
        actor->look.turn.pad = 0;
        SET_TURN(&work->screen, turn);
        work->way.vx = 0;
        work->way.vz = -3072;
        ApplyMatrix(&work->screen, &work->way, (VECTOR *)work->screen.t);
        actor->look.place.x += work->screen.t[0] * 16;
        actor->look.place.z += work->screen.t[2] * 16;
        actor->look.place.y = GetSlopeGround(actor->look.place.z);
        turn = actor->look.place.x;
        turn = turn >> 12 & 0xFFFFF;
        if (turn > 0xF0900 || turn < 0xEFDA0) {
            actor->counter = 1;
            actor->look.model = 227;
            actor->look.secondModel = 228;
        }
        actor->look.model = 201;
        actor->look.secondModel = GetRunningMoogleModel(actor->timer >> 1);
    }
}
