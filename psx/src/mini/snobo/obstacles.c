/* What else stands on the slope: logs, domes of snow, crystals, rocks, balloons and trees. What each does in a frame. */
#include "ff7.h"
#include "snobo.h"
#include "story_pieces.h"
#include "actor_routines.h"

extern void AddStoryDomeMoogle();        /* moogles.c has it with its short numbers */

/* Lets a crystal glow and go dark again, in 32 frames. */
extern __inline__ void GlowStoryCrystal(StoryActor *actor)
{
    s32 glow;

    glow = actor->counter & 31;
    actor->counter++;
    if (glow > 16) {
        glow = 32 - glow;
    }
    actor->look.drawValue = glow * 128;
}

/*
 * @routine snobo 800ABEC8 UpdateStoryLog
 * WHAT IT DOES: Waits until the rider hits the log. After that it stands for 61 frames, flickers for 31 and goes.
 * HOW: Any hit starts the time; one at a speed above 256 also sounds, and the log cannot be hit again. The time goes
 *      up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void UpdateStoryLog(StoryActor *actor)
{
    if (actor->timer != 0) {
        if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
            actor->isUsed = 0;
        }
    } else if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        actor->timer = 1;
    }
}

/*
 * @routine snobo 800ABF74 BreakStoryDome
 * WHAT IT DOES: Waits until the rider hits the dome of snow. A hard hit breaks it into three, a soft one lets it go.
 * HOW: The pieces fly three ways. When the seconds of the race's time end in 7, a moogle flies out as well, turned
 *      towards the rider. Without a free actor there are fewer pieces and no moogle.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void BreakStoryDome(StoryActor *actor)
{
    StoryActor *part;

    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 240, 0);
            actor->look.radius = 0;
            actor->velocity.x = -9408;
            actor->velocity.y = -0x24000;
            actor->velocity.z = -13440;
            actor->look.model++;
            actor->look.move = ThrowStoryDomePiece;
            part = FindFreeStoryActor();
            if (part == NULL) {
                return;
            }
            *part = *actor;
            part->velocity.x = -actor->velocity.z;
            actor->velocity.y = -0x24800;
            part->velocity.z = actor->velocity.x;
            part->look.model = actor->look.model + 1;
            part = FindFreeStoryActor();
            if (part == NULL) {
                return;
            }
            *part = *actor;
            part->velocity.x = actor->velocity.z;
            actor->velocity.y = -0x23800;
            part->velocity.z = -actor->velocity.x;
            part->look.model = actor->look.model + 2;
            if ((race_time.all & 0xF0000) == 0x70000) {
                AddStoryDomeMoogle(actor->piece, story_rider.angle.vy + 0x800, &actor->look.place, &actor->velocity);
            }
        } else {
            actor->look.move = FadeStoryDome;
        }
    }
}

/*
 * @routine snobo 800AC218 ThrowStoryDomePiece
 * WHAT IT DOES: Lets a piece of a dome, or what else was thrown up, fly for 41 frames, then flicker and go.
 * HOW: It falls faster by the same amount every frame. It goes on flying while it flickers.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowStoryDomePiece(StoryActor *actor)
{
    if (actor->timer++ > 40 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        actor->look.place.x += actor->velocity.x;
        actor->look.place.y += actor->velocity.y;
        actor->look.place.z += actor->velocity.z;
        actor->velocity.y += 0x1000;
    }
}

/*
 * @routine snobo 800AC2F4 UpdateStoryCrystalGroup
 * WHAT IT DOES: Lets a group of crystals glow until the rider hits it. A hard hit breaks it into three crystals.
 * HOW: The group's own actor becomes the first one. The others are made from a copy in the fast RAM and fly off at 67
 *      degrees to either side.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryCrystalGroup(StoryActor *actor)
{
    StoryActor *copy;

    GlowStoryCrystal(actor);
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 393, 0);
            actor->velocity.x = actor->hitVelocityX >> 1;
            actor->velocity.y = -0x20000;
            actor->velocity.z = actor->hitVelocityZ >> 1;
            actor->look.model++;
            actor->look.move = ThrowStoryCrystal;
            copy = (StoryActor *)(FAST_RAM + 0x98);
            *copy = *actor;
            copy->look.model++;
            AddStoryCrystalShard(copy, 0, -768, (MathWork *)(copy + 1));
            AddStoryCrystalShard(copy, 0x800, 768, (MathWork *)(copy + 1));
        } else {
            actor->look.move = FadeStoryCrystal;
        }
    }
}

/*
 * @routine snobo 800AC458 ThrowStoryCrystal
 * WHAT IT DOES: Lets a crystal fly that was hit, until it is below the ground.
 * HOW: It turns over, and flickers when it falls fast.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ThrowStoryCrystal(StoryActor *actor)
{
    GlowStoryCrystal(actor);
    actor->look.place.y += actor->velocity.y;
    if (actor->look.place.y > actor->look.floor) {
        actor->isUsed = 0;
    } else {
        actor->velocity.y += 0x1000;
        actor->look.place.x += actor->velocity.x;
        actor->look.place.z += actor->velocity.z;
        actor->look.turn.vx += 32;
        actor->look.turn.pad = 0;
        if (actor->velocity.y > 0x8000) {
            actor->fadeFrames++;
        }
    }
}

/*
 * @routine snobo 800AC518 FadeStoryCrystal
 * WHAT IT DOES: Lets a crystal glow for 61 more frames, flicker for 31 and go.
 * HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30. The
 *      glow goes on until the end.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryCrystal(StoryActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        GlowStoryCrystal(actor);
    }
}

/*
 * @routine snobo 800AC598 AddStoryCrystalShard
 * WHAT IT DOES: Makes one more crystal that flies off from a broken group.
 * HOW: Takes the next free of the 32 actors and copies the given one into it. The movement is turned about the
 *      upright axis by the angle, so its speed upwards stays that of the copy.
 * Entry: the actor it is a copy of, how far it is turned, the angle between their ways, the fast RAM. Exit: a new
 *        actor, if one is free.
 */
void AddStoryCrystalShard(StoryActor *from, s16 turn, s16 way, MathWork *work)
{
    StoryActor *actor;

    actor = FindFreeStoryActor();
    if (actor != NULL) {
        *actor = *from;
        actor->look.turn.vy += turn;
        actor->look.turn.pad = 0;
        SET_TURN(&work->turn, way);
        ApplyMatrixLV(&work->turn, (VECTOR *)&from->velocity, &work->vector[0]);
        actor->velocity.x = work->vector[0].vx;
        actor->velocity.z = work->vector[0].vz;
    }
}

/*
 * @routine snobo 800AC704 UpdateStoryCrystal
 * WHAT IT DOES: Lets a single crystal glow until the rider hits it. A hard hit throws it, a soft one lets it go.
 * HOW: The glow gets stronger for 16 frames and weaker for 16. A hit at a speed above 256 sounds and gives it half of
 *      the rider's movement and 32 pixels a frame upwards; it cannot be hit again.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryCrystal(StoryActor *actor)
{
    GlowStoryCrystal(actor);
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(3, 393, 0);
            actor->velocity.x = actor->hitVelocityX >> 1;
            actor->velocity.y = -0x20000;
            actor->velocity.z = actor->hitVelocityZ >> 1;
            actor->look.move = ThrowStoryCrystal;
        } else {
            actor->look.move = FadeStoryCrystal;
        }
    }
}

/*
 * @routine snobo 800AC7BC UpdateStoryRock
 * WHAT IT DOES: Waits until the rider hits the rock, then lets it go. After a hard hit it cannot be hit again.
 * HOW: A hard hit is one at a speed above 256, and only that one sounds. The next routine is the same after both.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryRock(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        actor->look.move = FadeStoryRock;
    }
}

/*
 * @routine snobo 800AC86C UpdateStoryBalloon
 * WHAT IT DOES: Lets a balloon float up and down until the rider touches it, and gives him its points.
 * HOW: Its four models follow each other, eight frames each. When a snowman was hit on its piece or on one beside it,
 *      the balloon flies away.
 * Entry: the actor. Exit: balloon_count has the points and the actor is free.
 */
void UpdateStoryBalloon(StoryActor *actor)
{
    s32 time;

    if (actor->hitFlags != 0) {
        actor->isUsed = 0;
        PlaySnowboardSound(3, 249, 0);
        balloon_count += balloon_values[actor->look.values[0]];
    } else {
        time = actor->timer++;
        actor->look.model = (time >> 3 & 3) + 240;
        actor->look.place.y += rsin(time * 32) * 2;
        if (abs(story_hit_piece - actor->piece) < 2) {
            actor->look.move = ReleaseStoryBalloon;
        }
    }
}

/*
 * @routine snobo 800AC950 ReleaseStoryBalloon
 * WHAT IT DOES: Lets a balloon rise faster and faster for 121 frames, then flicker and go.
 * HOW: It begins at rest and gets half a pixel a frame faster. The four models go on, eight frames each. When the
 *      count of frames is above 120, a second one hides it in every other frame until that is above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void ReleaseStoryBalloon(StoryActor *actor)
{
    s32 time;

    if (actor->extraCount++ > 120 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    } else {
        time = actor->timer;
        actor->timer++;
        actor->look.model = (time >> 3 & 3) + 240;
        actor->look.place.y += actor->velocity.y;
        actor->velocity.y -= 0x800;
    }
}

/*
 * @routine snobo 800AC9DC UpdateStoryTree
 * WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
 * HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
 *      routine tips it over. A soft one goes straight to the routine that takes it away.
 * Entry: the actor. Exit: its next routine, once it was hit.
 */
void UpdateStoryTree(StoryActor *actor)
{
    if (actor->hitFlags != 0) {
        if (actor->hitFlags & 2) {
            actor->look.radius = 0;
            actor->look.move = FellStoryTree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            actor->look.move = FadeStoryTree;
        }
    }
}

/*
 * @routine snobo 800ACA48 FellStoryTree
 * WHAT IT DOES: Lets a tree fall over, faster and faster, to a little more than a right angle.
 * HOW: Each frame adds a quarter of a sine to its turn, and the sine's angle grows by 1 in every second frame. It
 *      lies when the turn is above 0x480, where 0x400 is a right angle.
 * Entry: the actor. Exit: its turn, and its next routine when it lies.
 */
void FellStoryTree(StoryActor *actor)
{
    actor->look.turn.vx += rsin(actor->timer++ >> 1) >> 2;
    actor->look.turn.pad = 0;
    if (actor->look.turn.vx > 0x480) {
        actor->look.move = FadeStoryTree;
    }
}

/*
 * @routine snobo 800ACAB8 FadeStoryTree
 * WHAT IT DOES: Leaves a tree there for 61 more frames, lets it flicker for 31 and go.
 * HOW: It has a count of its own, so the frames it took to fall do not matter. Above 60 the flicker count begins,
 *      which hides it in every other frame until it is above 30.
 * Entry: the actor. Exit: the actor is free at the end.
 */
void FadeStoryTree(StoryActor *actor)
{
    if (actor->counter++ > 60 && actor->fadeFrames++ > 30) {
        actor->isUsed = 0;
    }
}
