#include "game.h"

/* WHAT IT DOES: Lets a big snowman of the story's slope wait until the rider hits it.
 * HOW: A fast hit makes it wobble, a slow touch lets it fade away. The chocobo of snow, known
 *      by its model, sways all the time.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00731D20 ff7 UpdateStoryBigSnowman */
void UpdateStoryBigSnowman(StoryBigSnowmanActor *snowman)
{
    if (snowman->hitFlags) {
        if (snowman->hitFlags & 2) {
            snowman->radius = 0;
            PlaySnowboardSound(3, 240, 0);
            snowman->routine = (int)WobbleStoryBigSnowman;
        } else {
            snowman->routine = (int)FadeStoryBigSnowman;
        }
    }
    if (snowman->model - 234 == 2) {
        SwayStoryBigSnowman(snowman);
    }
}

/* WHAT IT DOES: Lets a big snowman that was hit wobble to and fro.
 * HOW: The turn follows the sine of a sine. After 120 frames it blinks for 30 more and goes.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00731D8E ff7 WobbleStoryBigSnowman */
void WobbleStoryBigSnowman(StoryWobblingSnowmanActor *snowman)
{
    snowman->turnX = -PsxSin(PsxSin(snowman->timer * 32) >> 4) >> 3;
    snowman->hasMatrix = 0;
    if (snowman->timer++ > 120 && snowman->fadeFrames++ > 30) {
        snowman->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a big snowman that was only touched stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back. The chocobo of snow goes
 *      on swaying.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00731E20 ff7 FadeStoryBigSnowman */
void FadeStoryBigSnowman(StoryBigSnowmanActor *snowman)
{
    if (snowman->timer++ > 60 && snowman->fadeFrames++ > 30) {
        snowman->useFlags = 0;
    }
    if (snowman->model - 234 == 2) {
        SwayStoryBigSnowman(snowman);
    }
}

/* WHAT IT DOES: Lets the big chocobo of snow sway from side to side.
 * HOW: The turn about z follows the sine of a sine.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00731E99 ff7 SwayStoryBigSnowman */
void SwayStoryBigSnowman(StoryBigSnowmanActor *snowman)
{
    snowman->turnZ = PsxSin(PsxSin(snowman->swayFrames++ * 32) >> 4) >> 3;
    snowman->hasMatrix = 0;
}

/* WHAT IT DOES: Lets a log lie until the rider hits it, and then go.
 * HOW: A fast hit plays a sound and takes it out of his way. After any touch it waits 60 frames
 *      and blinks for 30 more.
 * Entry: the log.
 * Exit: nothing. */
/* @implements 0x00731EF4 ff7 UpdateStoryLog */
void UpdateStoryLog(StoryLogActor *log)
{
    if (log->hitFrames) {
        if (log->hitFrames++ > 60 && log->fadeFrames++ > 30) {
            log->useFlags = 0;
        }
    } else if (log->hitFlags) {
        if (log->hitFlags & 2) {
            log->radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        log->hitFrames = 1;
    }
}

/* WHAT IT DOES: Breaks a snow dome into three pieces when the rider hits it, and sometimes
 *      throws a moogle out of it.
 * HOW: A fast hit plays a sound and makes two copies of the actor with the two speeds along the
 *      ground changed over. When a digit of the time of the race, the lowest four bits of its
 *      third byte, is 7, a moogle is thrown out in the direction the rider looks. It stops
 *      early when there is no room for a copy. The jump upwards of the copies is written to the
 *      first piece instead of to them. After a slow touch the dome only fades.
 * Entry: the dome.
 * Exit: the routine to call from now on is set. */
/* @implements 0x00731FA0 ff7 BreakStoryDome */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BreakStoryDome(StoryDomeActor *dome)
{
    StoryActor *secondPiece;

    if (dome->hitFlags) {
        if (dome->hitFlags & 2) {
            dome->radius = 0;
            PlaySnowboardSound(3, 240, 0);
            dome->radius = 0;
            dome->velocityX = -0x24c0;
            dome->velocityY = -0x24000;
            dome->velocityZ = -0x3480;
            dome->model++;
            dome->routine = (int)ThrowStoryDomePiece;
            secondPiece = FindFreeStoryActor();
            if (!secondPiece) {
                return;
            }
            *(Block144 *)secondPiece = *(Block144 *)dome;
            secondPiece->velocityX = -dome->velocityZ;
            dome->velocityY = -0x24800;
            secondPiece->velocityZ = dome->velocityX;
            secondPiece->model = dome->model + 1;
            secondPiece = FindFreeStoryActor();
            if (!secondPiece) {
                return;
            }
            *(Block144 *)secondPiece = *(Block144 *)dome;
            secondPiece->velocityX = dome->velocityZ;
            dome->velocityY = -0x23800;
            secondPiece->velocityZ = -dome->velocityX;
            secondPiece->model = dome->model + 2;
            if ((snowboard->raceTime >> 16 & 0xf) == 7) {
                AddStoryDomeMoogle(dome->piece, (int)(snowboard->riderTurn * 651.8986f) + 0x800, (StoryDomePlace *)((int)dome + 38), (StoryDomeSpeed *)((int)dome + 106));
            }
        } else {
            dome->routine = (int)FadeStoryDome;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Finds a free actor among the 32 of the story's slope.
 * HOW: Begins behind the one that was found last.
 * Entry: nothing.
 * Exit: returns the actor, or 0 when all are in use. */
/* @implements 0x00732130 ff7 FindFreeStoryActor */
StoryActor *FindFreeStoryActor(void)
{
    int left;
    StoryActor *actor;
    int slot;

    left = 32;
    for (slot = storyActorSlot; left--; slot = slot + 1 & 0x1f) {
        actor = (StoryActor *)(slot * 144 + (int)storyActors);
        if (!actor->useFlags) {
            storyActorSlot = slot + 1 & 0x1f;
            return actor;
        }
    }
    return 0;
}

/* WHAT IT DOES: Lets a piece of a broken snow dome fly.
 * HOW: Moves it and lets it fall. After 40 frames it blinks for 30 more and goes.
 * Entry: the piece.
 * Exit: nothing. */
/* @implements 0x0073219F ff7 ThrowStoryDomePiece */
void ThrowStoryDomePiece(StoryDomePieceActor *domePiece)
{
    if (domePiece->timer++ > 40 && domePiece->fadeFrames++ > 30) {
        domePiece->useFlags = 0;
    } else {
        domePiece->placeX += domePiece->velocityX;
        domePiece->placeY += domePiece->velocityY;
        domePiece->placeZ += domePiece->velocityZ;
        domePiece->velocityY += 0x1000;
    }
}

/* WHAT IT DOES: Lets a snow dome that was only touched stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the dome.
 * Exit: nothing. */
/* @implements 0x00732244 ff7 FadeStoryDome */
void FadeStoryDome(StoryBrushedDomeActor *dome)
{
    if (dome->timer++ > 60 && dome->fadeFrames++ > 30) {
        dome->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a group of crystals glow until the rider hits it, and breaks it into three
 *      crystals.
 * HOW: A fast hit plays a sound and gives the group half the rider's speed and a jump upwards.
 *      The actor becomes the first single crystal; a copy with the next model is made twice,
 *      each with its speed turned to one side by 768 of 4096 steps of a circle. A slow touch
 *      lets it fade.
 * Entry: the group.
 * Exit: nothing. */
/* @implements 0x0073229F ff7 UpdateStoryCrystalGroup */
void UpdateStoryCrystalGroup(StoryCrystalActor *crystals)
{
    ScratchCorners *copy;

    GlowStoryCrystal(crystals);
    if (crystals->hitFlags) {
        if (crystals->hitFlags & 2) {
            crystals->radius = 0;
            PlaySnowboardSound(3, 393, 0);
            crystals->velocityX = crystals->hitVelocityX >> 1;
            crystals->velocityY = -0x20000;
            crystals->velocityZ = crystals->hitVelocityZ >> 1;
            crystals->model++;
            crystals->routine = (int)ThrowStoryCrystal;
            copy = GetScratchpad(39);
            *(Block144 *)copy = *(Block144 *)crystals;
            copy->corner0Z++;
            AddStoryCrystalShard(copy, 0, -768, (StoryShardWork *)((int)copy + 144));
            AddStoryCrystalShard(copy, 0x800, 768, (StoryShardWork *)((int)copy + 144));
        } else {
            crystals->routine = (int)FadeStoryCrystal;
        }
    }
}

/* WHAT IT DOES: Lets a crystal glow and dim again.
 * HOW: The value of its colouring goes up for 16 frames and down for 16.
 * Entry: the crystal.
 * Exit: nothing. */
/* @implements 0x007323AE ff7 GlowStoryCrystal */
void GlowStoryCrystal(StoryCrystalActor *crystal)
{
    int step;

    step = crystal->glowFrames & 0x1f;
    crystal->glowFrames++;
    if (step > 16) {
        step = 32 - step;
    }
    crystal->glow = step * 128;
}

/* WHAT IT DOES: Lets a crystal that was hit fly.
 * HOW: Moves it, lets it fall and turns it over. It blinks when it falls fast and goes when it
 *      is below the ground.
 * Entry: the crystal.
 * Exit: nothing. */
/* @implements 0x007323FB ff7 ThrowStoryCrystal */
void ThrowStoryCrystal(StoryCrystalActor *crystal)
{
    GlowStoryCrystal(crystal);
    crystal->placeY += crystal->velocityY;
    if (crystal->placeY > crystal->floorY) {
        crystal->useFlags = 0;
    } else {
        crystal->velocityY += 0x1000;
        crystal->placeX += crystal->velocityX;
        crystal->placeZ += crystal->velocityZ;
        crystal->turnX += 32;
        crystal->hasMatrix = 0;
        if (crystal->velocityY > 0x8000) {
            crystal->fadeFrames++;
        }
    }
}

/* WHAT IT DOES: Lets a crystal that was only touched stand for a while and then go.
 * HOW: Waits 60 frames, glowing on, blinks for 30 more and gives the actor back.
 * Entry: the crystal.
 * Exit: nothing. */
/* @implements 0x007324A9 ff7 FadeStoryCrystal */
void FadeStoryCrystal(StoryCrystalActor *crystal)
{
    if (crystal->timer++ > 60 && crystal->fadeFrames++ > 30) {
        crystal->useFlags = 0;
    } else {
        GlowStoryCrystal(crystal);
    }
}

/* WHAT IT DOES: Puts one more crystal of a broken group into the slope.
 * HOW: Copies the actor, turns it, and turns its speed about the upright axis.
 * Entry: the actor to copy; the turn of the crystal; the turn of its speed; scratch memory.
 * Exit: nothing. */
/* @implements 0x00732512 ff7 AddStoryCrystalShard */
void AddStoryCrystalShard(ScratchCorners *source, s16 crystalTurn, s16 speedTurn, StoryShardWork *work)
{
    StoryActor *shard;

    shard = FindFreeStoryActor();
    if (!shard) {
    } else {
        *(Block144 *)shard = *(Block144 *)source;
        shard->turnY += crystalTurn;
        shard->hasMatrix = 0;
        PsxMakeTurnY(speedTurn, (PsxTurnMatrix *)((int)work + 64));
        PsxTurnLongVector((PsxTurnedByMatrix *)((int)work + 64), (PsxVectorToTurn *)((int)source + 106), (PsxTurnedVector *)((int)work + 32));
        shard->velocityX = work->turnedX;
        shard->velocityZ = work->turnedZ;
    }
}

/* WHAT IT DOES: Lets a single crystal glow until the rider hits it.
 * HOW: A fast hit plays a sound and sends it flying with half his speed. A slow touch lets it
 *      fade.
 * Entry: the crystal.
 * Exit: nothing. */
/* @implements 0x0073259F ff7 UpdateStoryCrystal */
void UpdateStoryCrystal(StoryCrystalActor *crystal)
{
    GlowStoryCrystal(crystal);
    if (crystal->hitFlags) {
        if (crystal->hitFlags & 2) {
            crystal->radius = 0;
            PlaySnowboardSound(3, 393, 0);
            crystal->velocityX = crystal->hitVelocityX >> 1;
            crystal->velocityY = -0x20000;
            crystal->velocityZ = crystal->hitVelocityZ >> 1;
            crystal->routine = (int)ThrowStoryCrystal;
        } else {
            crystal->routine = (int)FadeStoryCrystal;
        }
    }
}

/* WHAT IT DOES: Lets a rock stand until the rider hits it.
 * HOW: A fast hit plays a sound and takes it out of his way. Then it fades.
 * Entry: the rock.
 * Exit: nothing. */
/* @implements 0x00732624 ff7 UpdateStoryRock */
void UpdateStoryRock(StoryRockActor *rock)
{
    if (rock->hitFlags) {
        if (rock->hitFlags & 2) {
            rock->radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        rock->routine = (int)FadeStoryRock;
    }
}

/* WHAT IT DOES: Lets a rock that was hit stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the rock.
 * Exit: nothing. */
/* @implements 0x00732668 ff7 FadeStoryRock */
void FadeStoryRock(StoryHitRockActor *rock)
{
    if (rock->timer++ > 60 && rock->fadeFrames++ > 30) {
        rock->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a balloon float and gives the rider its points when he catches it.
 * HOW: A caught balloon plays a sound and goes; the points come from storyBalloonPoints. Else
 *      it takes the next of its four models every eighth frame and moves up and down. When
 *      something was hit on its piece or on the next one, it flies away.
 * Entry: the balloon.
 * Exit: nothing. */
/* @implements 0x007326C3 ff7 UpdateStoryBalloon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void UpdateStoryBalloon(StoryBalloonActor *balloon)
{
    int frame;

    if (balloon->hitFlags) {
        balloon->useFlags = 0;
        PlaySnowboardSound(3, 249, 0);
        snowboard->balloonPoints += storyBalloonPoints[balloon->kind];
    } else {
        frame = balloon->frame;
        balloon->frame++;
        balloon->model = (frame >> 3 & 3) + 240;
        balloon->placeY += PsxSin(frame * 32) * 2;
        if (abs(storyHitPiece - balloon->piece) <= 1) {
            balloon->routine = (int)ReleaseStoryBalloon;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets a balloon fly away.
 * HOW: It rises faster and faster. After 120 frames it blinks for 30 more and goes.
 * Entry: the balloon.
 * Exit: nothing. */
/* @implements 0x0073278F ff7 ReleaseStoryBalloon */
void ReleaseStoryBalloon(StoryLeavingBalloonActor *balloon)
{
    int frame;

    if (balloon->leaveFrames++ > 120 && balloon->fadeFrames++ > 30) {
        balloon->useFlags = 0;
    } else {
        frame = balloon->frame;
        balloon->frame++;
        balloon->model = (frame >> 3 & 3) + 240;
        balloon->placeY += balloon->velocityY;
        balloon->velocityY -= 0x800;
    }
}

/* WHAT IT DOES: Lets a tree stand until the rider hits it.
 * HOW: A fast hit makes it fall with a sound, a slow touch lets it fade.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0073284D ff7 UpdateStoryTree */
void UpdateStoryTree(StoryTreeActor *tree)
{
    if (tree->hitFlags) {
        if (tree->hitFlags & 2) {
            tree->radius = 0;
            tree->routine = (int)FellStoryTree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            tree->routine = (int)FadeStoryTree;
        }
    }
}

/* WHAT IT DOES: Lets a tree fall.
 * HOW: It turns faster and faster to 1152 of 4096 steps of a circle, and then fades.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0073289D ff7 FellStoryTree */
void FellStoryTree(StoryFallingTreeActor *tree)
{
    tree->turnX += PsxSin(tree->fallFrames++ >> 1) >> 2;
    tree->hasMatrix = 0;
    if (tree->turnX > 0x480) {
        tree->routine = (int)FadeStoryTree;
    }
}

/* WHAT IT DOES: Lets a tree lie or stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0073290D ff7 FadeStoryTree */
void FadeStoryTree(StoryFallenTreeActor *tree)
{
    if (tree->restFrames++ > 60 && tree->fadeFrames++ > 30) {
        tree->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a moogle run to and fro between two places.
 * HOW: When it is less than 8 units from the place it runs to, the other place becomes the
 *      goal, its speed is turned round and it turns for 16 frames.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732968 ff7 PatrolStoryMoogle */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void PatrolStoryMoogle(StoryMoogleActor *moogle)
{
    CheckStoryMoogleHit(moogle);
    moogle->placeX += moogle->velocityX;
    moogle->placeZ += moogle->velocityZ;
    moogle->secondModel = GetStoryMoogleModel(moogle->runFrames++ >> 1);
    if (abs(*(int *)((char *)moogle + moogle->goalIndex * 4 + 60) - moogle->placeX) < 0x8000) {
        moogle->goalIndex ^= 1;
        moogle->velocityX = -moogle->velocityX;
        moogle->velocityZ = -moogle->velocityZ;
        moogle->turnFrames = 16;
        moogle->routine = (int)TurnStoryPatrol;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives the model of a running moogle's body for a step.
 * HOW: Six models follow each other.
 * Entry: the step.
 * Exit: returns the number of the model. */
/* @implements 0x00732A2B ff7 GetStoryMoogleModel */
s16 GetStoryMoogleModel(int runStep)
{
    return storyMoogleModels[runStep % 6];
}

/* WHAT IT DOES: Looks whether the rider has hit a moogle.
 * HOW: After a fast hit it flies off, after a slow touch it fades.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732A43 ff7 CheckStoryMoogleHit */
void CheckStoryMoogleHit(StoryMoogleActor *moogle)
{
    if (moogle->hitFlags) {
        if (moogle->hitFlags & 2) {
            moogle->radius = 0;
            moogle->routine = (int)ThrowStoryMoogle;
        } else {
            moogle->routine = (int)FadeStoryMoogle;
        }
    }
}

/* WHAT IT DOES: Turns a moogle that runs to and fro at the end of its way.
 * HOW: It turns by 128 of 4096 steps of a circle in each frame, running on the spot, and then
 *      runs back.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732A82 ff7 TurnStoryPatrol */
void TurnStoryPatrol(StoryMoogleActor *moogle)
{
    CheckStoryMoogleHit(moogle);
    moogle->turnY += moogle->goalIndex ? -128 : 128;
    moogle->hasMatrix = 0;
    moogle->secondModel = GetStoryMoogleModel(moogle->runFrames++ >> 1);
    moogle->turnFrames--;
    if (!moogle->turnFrames) {
        moogle->routine = (int)PatrolStoryMoogle;
    }
}

/* WHAT IT DOES: Lets a moogle that was hit fly off.
 * HOW: In the first frame it is given the rider's speed and a jump upwards, its cry is played
 *      and the piece is noted, so that balloons near it fly away and other moogles there look
 *      round. Then it spins, falls and goes when it is below the ground.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732B12 ff7 ThrowStoryMoogle */
void ThrowStoryMoogle(StoryThrownMoogleActor *moogle)
{
    if (moogle->hitFlags & 2) {
        moogle->hitFlags = 0;
        moogle->velocityX = moogle->hitVelocityX;
        moogle->velocityY = -0x20000;
        moogle->velocityZ = moogle->hitVelocityZ;
        PlaySnowboardSound(3, 309, 0);
        moogle->model = 261;
        moogle->secondModel = 267;
        storyHitPiece = moogle->piece;
    }
    moogle->placeY += moogle->velocityY;
    if (moogle->placeY > moogle->floorY) {
        moogle->useFlags = 0;
    } else {
        moogle->velocityY += 0x1000;
        moogle->placeX += moogle->velocityX;
        moogle->placeZ += moogle->velocityZ;
        moogle->turnY += 256;
        moogle->hasMatrix = 0;
        moogle->piece = snowboard->pieceInCourse;
    }
}

/* WHAT IT DOES: Lets a moogle that was only touched stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732C11 ff7 FadeStoryMoogle */
void FadeStoryMoogle(StoryBrushedMoogleActor *moogle)
{
    if (moogle->timer++ > 60 && moogle->fadeFrames++ > 30) {
        moogle->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a moogle decide whether to run across the slope.
 * HOW: While the rider has not reached a given place, it runs if he is faster than 512; else it
 *      stands still for good.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732C6C ff7 WaitStoryMoogle */
void WaitStoryMoogle(StoryWaitingMoogleActor *moogle)
{
    if ((int)snowboard->riderZ < moogle->wakeZ) {
        if (snowboard->speed > 512) {
            moogle->routine = (int)CrossStoryMoogle;
        } else {
            moogle->routine = (int)HoldStoryMoogle;
        }
    }
}

/* WHAT IT DOES: Lets a moogle run across the slope.
 * HOW: Less than 16 units from its goal it stops and turns for 8 frames.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732CB3 ff7 CrossStoryMoogle */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void CrossStoryMoogle(StoryMoogleActor *moogle)
{
    CheckStoryMoogleHit(moogle);
    moogle->placeX += moogle->velocityX;
    moogle->placeZ += moogle->velocityZ;
    moogle->secondModel = GetStoryMoogleModel(moogle->runFrames++ >> 1);
    if (abs(moogle->goalX - moogle->placeX) < 0x10000) {
        moogle->secondModel = 262;
        moogle->routine = (int)TurnStoryMoogle;
        moogle->turnFrames = 8;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Turns a moogle that has crossed the slope toward the rider.
 * HOW: It turns by 128 of 4096 steps of a circle in each frame and then begins to hop.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732D4F ff7 TurnStoryMoogle */
void TurnStoryMoogle(StoryMoogleActor *moogle)
{
    CheckStoryMoogleHit(moogle);
    moogle->turnY += moogle->velocityX > 0 ? -128 : 128;
    moogle->hasMatrix = 0;
    moogle->secondModel = GetStoryMoogleModel(moogle->runFrames++ >> 1);
    moogle->turnFrames--;
    if (!moogle->turnFrames) {
        moogle->routine = (int)HopStoryMoogle;
        moogle->turnFrames = moogle->placeY;
        moogle->runFrames = 8;
    }
}

/* WHAT IT DOES: Lets a moogle beside the slope hop.
 * HOW: It stands for a while and jumps up 8 units in the first frame. When another moogle on
 *      its piece was knocked off, it looks round instead. A fast hit sends it flying; a slow
 *      touch while it stands lets it fade.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732DF8 ff7 HopStoryMoogle */
void HopStoryMoogle(StoryHoppingMoogleActor *moogle)
{
    if (moogle->hitFlags & 2) {
        moogle->radius = 0;
        moogle->routine = (int)ThrowStoryMoogle;
    } else {
        if (moogle->hopFrames > 0) {
            moogle->secondModel = 262;
            if (moogle->hitFlags & 1) {
                moogle->routine = (int)FadeStoryMoogle;
                return;
            }
        } else if (moogle->hopFrames < 0) {
            moogle->secondModel = 267;
            moogle->placeY += moogle->velocityY;
            moogle->velocityY += 0x1000;
            if (moogle->velocityY > 0 && moogle->placeY >= moogle->groundY) {
                moogle->placeY = moogle->groundY;
                moogle->hopFrames = 16;
            }
        } else if (storyHitPiece == moogle->piece) {
            moogle->routine = (int)LookRoundStoryMoogle;
            moogle->groundY = 14;
            moogle->hopFrames = 0;
            storyHitPiece = 0;
        } else {
            moogle->velocityY = -0x8000;
        }
        moogle->hopFrames--;
    }
}

/* WHAT IT DOES: Lets a moogle stand still.
 * HOW: Only looks whether the rider hits it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732F12 ff7 HoldStoryMoogle */
void HoldStoryMoogle(StoryMoogleActor *moogle)
{
    CheckStoryMoogleHit(moogle);
}

/* WHAT IT DOES: Lets a moogle look round after one that was knocked off.
 * HOW: It turns for 14 frames, stands for 180 and turns back with open eyes to hop again.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x00732F23 ff7 LookRoundStoryMoogle */
void LookRoundStoryMoogle(StoryMoogleActor *moogle)
{
    int left;

    CheckStoryMoogleHit(moogle);
    left = moogle->turnFrames;
    moogle->turnFrames--;
    if (left > 0) {
        moogle->turnY += moogle->velocityX > 0 ? 128 : -128;
        moogle->hasMatrix = 0;
        moogle->secondModel = GetStoryMoogleModel(moogle->runFrames++ >> 1);
    } else if (left > -180) {
        moogle->secondModel = 262;
    } else {
        moogle->model = 261;
        moogle->turnFrames = 12;
        moogle->routine = (int)TurnStoryMoogle;
    }
}

/* WHAT IT DOES: Throws a moogle out of a snow dome that has broken.
 * HOW: Gives it the place and the speed of the first piece of the dome, one unit a frame faster
 *      upwards.
 * Entry: the piece; the turn; the place; the speed.
 * Exit: nothing. */
/* @implements 0x00732FE7 ff7 AddStoryDomeMoogle */
void AddStoryDomeMoogle(s16 piece, s16 turn, StoryDomePlace *place, StoryDomeSpeed *speed)
{
    StoryActor *moogle;

    storyDomeMoogleTurn = turn;
    storyDomeMoogleX = place->x;
    storyDomeMoogleY = place->y;
    storyDomeMoogleZ = place->z;
    moogle = AddStoryActor(piece, (int)storyDomeMoogleTemplate);
    moogle->velocityX = speed->velocityX;
    moogle->velocityY = speed->velocityY - 0x1000;
    moogle->velocityZ = speed->velocityZ;
}

/* WHAT IT DOES: Puts a new moving thing into the slope.
 * HOW: Finds a free actor, copies the 72 bytes of the template to its fourth byte on and clears
 *      its speeds and counters.
 * Entry: the piece; the template.
 * Exit: returns the actor, or 0 when none is free. */
/* @implements 0x00733058 ff7 AddStoryActor */
StoryActor *AddStoryActor(s16 piece, int templateArg)
{
    StoryActor *actor;

    actor = FindFreeStoryActor();
    if (actor) {
        actor->useFlags = 1;
        actor->hitFlags = 0;
        actor->piece = piece;
        *(Block72 *)((char *)actor + 4) = *(Block72 *)templateArg;
        actor->velocityX = 0;
        actor->velocityY = 0;
        actor->velocityZ = 0;
        actor->goalIndex = 0;
        actor->timer = 0;
        actor->counter = 0;
        actor->extraCount = 0;
        actor->fadeFrames = 0;
        actor->blinkCount = 0;
    }
    return actor;
}

/* WHAT IT DOES: Lets a stalactite hang until the rider comes near, and then fall.
 * HOW: It is hidden while he is more than two pieces away. It falls when his distance is less
 *      than his speed and 1024. From then on it is in his way, a big one with a radius of 96, a
 *      small one with 64.
 * Entry: the stalactite.
 * Exit: nothing. */
/* @implements 0x00733105 ff7 WaitStoryStalactite */
void WaitStoryStalactite(StoryHangingIceActor *stalactite)
{
    stalactite->fadeFrames = (stalactite->piece - snowboard->pieceInCourse > 2 ? -1 : 0) & 0xffff;
    if (GetStoryDistance((StoryRiderPoint *)((int)snowboard + 364), (StoryActorPoint *)((int)stalactite + 38)) < snowboard->speed + 0x400) {
        stalactite->routine = (int)DropStoryStalactite;
        if (stalactite->kind & 1) {
            stalactite->radius = 96;
            stalactite->height = 256;
            stalactite->lowHeight = 256;
        } else {
            stalactite->radius = 64;
            stalactite->height = 256;
            stalactite->lowHeight = 256;
        }
    }
}

/* WHAT IT DOES: Gives the distance of two points along the ground.
 * HOW: The root of the two squares, in whole units. The height is left out.
 * Entry: a point as floats; a point as whole numbers.
 * Exit: returns the distance. */
/* @implements 0x007331BB ff7 GetStoryDistance */
int GetStoryDistance(StoryRiderPoint *riderPoint, StoryActorPoint *actorPoint)
{
    int alongZ;
    int gapX;

    gapX = (int)riderPoint->x - actorPoint->x >> 12;
    alongZ = (int)riderPoint->z - actorPoint->z >> 12;
    return PsxSquareRoot0(gapX * gapX + alongZ * alongZ);
}

/* WHAT IT DOES: Lets a stalactite fall.
 * HOW: It falls faster by 4096 in each frame until it is below the ground, and fades in during
 *      the first eight frames. The sound comes 32 units before. When it hits the rider, it is
 *      out of his way.
 * Entry: the stalactite.
 * Exit: nothing. */
/* @implements 0x0073320A ff7 DropStoryStalactite */
void DropStoryStalactite(StoryFallingIceActor *stalactite)
{
    if (stalactite->timer++ < 8) {
        stalactite->drawMode = 1;
        stalactite->drawValue = (8 - stalactite->timer) * 128;
    } else {
        stalactite->drawMode = 0;
    }
    stalactite->velocityY += 0x1000;
    stalactite->placeY += stalactite->velocityY;
    if (stalactite->placeY > stalactite->floorY) {
        stalactite->routine = (int)FadeStoryStalactite;
        stalactite->timer = 60;
    }
    if (!stalactite->hasSounded && stalactite->placeY > stalactite->floorY - 0x20000) {
        PlaySnowboardSound(3, 427, 0);
        stalactite->hasSounded = 1;
    }
    if (stalactite->hitFlags & 2) {
        PlaySnowboardSound(2, 240, 0);
        stalactite->hitFlags = 0;
        stalactite->radius = 0;
    }
}

/* WHAT IT DOES: Lets a stalactite that has come down lie and then go.
 * HOW: It lies for 60 frames in the rider's way and then blinks for 30.
 * Entry: the stalactite.
 * Exit: nothing. */
/* @implements 0x0073331C ff7 FadeStoryStalactite */
void FadeStoryStalactite(StoryFallenIceActor *stalactite)
{
    if (stalactite->timer) {
        stalactite->timer--;
        if (stalactite->hitFlags & 2) {
            PlaySnowboardSound(2, 240, 0);
            stalactite->hitFlags = 0;
            stalactite->radius = 0;
        }
    } else {
        stalactite->radius = 0;
        if (stalactite->fadeFrames++ > 30) {
            stalactite->useFlags = 0;
        }
    }
}

/* WHAT IT DOES: Lets a snowball wait and then start to bounce down the slope.
 * HOW: Nothing happens while the rider is more than three pieces away. When the wait is over,
 *      it starts from its place, up to 240 units lower by chance.
 * Entry: the snowball.
 * Exit: nothing. */
/* @implements 0x007333B1 ff7 StartStorySnowball */
void StartStorySnowball(StoryWaitingBallActor *ball)
{
    if (ball->piece - snowboard->pieceInCourse > 3) {
    } else if (ball->timer--) {
        ball->fadeFrames = 0xffff;
    } else {
        ball->fadeFrames = 0;
        ball->radius = 160;
        ball->velocityY = 0x8000;
        ball->timer = ball->rollFrames;
        ball->bounces = 0;
        ball->placeX = ball->startX;
        ball->placeY = ball->startY + ((rand() & 0xf) << 16);
        ball->placeZ = ball->startZ;
        ball->routine = (int)BounceStorySnowball;
    }
}

/* WHAT IT DOES: Lets a snowball roll and bounce down the slope.
 * HOW: On the ground it jumps up with half its speed; its first three bounces are heard, louder
 *      the nearer the rider is. It blinks in its last 15 frames. Then it starts again from its
 *      place after 8 to 39 frames, or goes if it has hit the rider.
 * Entry: the snowball.
 * Exit: nothing. */
/* @implements 0x00733481 ff7 BounceStorySnowball */
void BounceStorySnowball(StoryRollingBallActor *ball)
{
    int left;

    left = ball->timer;
    ball->timer--;
    if (!left) {
        if (ball->wasHit) {
            ball->useFlags = 0;
        } else {
            ball->radius = 0;
            ball->timer = (rand() & 0x1f) + 8;
            ball->routine = (int)StartStorySnowball;
            ball->fadeFrames = 0xffff;
        }
    } else {
        if (left < 16) {
            ball->fadeFrames++;
        }
        if (ball->hitFlags) {
            ball->hitFlags = 0;
            ball->radius = 0;
            ball->wasHit = 1;
            PlaySnowboardSound(2, 240, 0);
        }
        ball->placeX += ball->velocityX;
        ball->placeZ += ball->velocityZ;
        ball->placeY += ball->velocityY;
        ball->velocityY += 0x1000;
        ball->turnZ += -ball->velocityX >> 11;
        ball->hasMatrix = 0;
        if (ball->placeY > ball->floorY) {
            ball->placeY = ball->floorY;
            ball->velocityY = -ball->velocityY >> 1;
            if (ball->bounces++ < 3) {
                PlayStoryBounceSound((7 - (ball->piece - snowboard->pieceInCourse)) * 16);
            }
        }
    }
}

/* WHAT IT DOES: Plays the sound of a snowball that bounces.
 * HOW: A quieter one is left out while the last one is not older than 10 frames.
 * Entry: the volume.
 * Exit: nothing. */
/* @implements 0x00733641 ff7 PlayStoryBounceSound */
void PlayStoryBounceSound(s16 volume)
{
    if (volume >= storyBounceVolume || snowboard->frameNumber - storyBounceFrame > 10) {
        storyBounceFrame = snowboard->frameNumber;
        storyBounceVolume = volume;
        PlaySnowboardSound(4, 427, volume);
    }
}

/* WHAT IT DOES: Lets a snowball wait and then start to roll across the slope.
 * HOW: Nothing happens while the rider is more than three pieces away. When the wait is over,
 *      it starts from its place; how long it rolls depends on its kind.
 * Entry: the snowball.
 * Exit: nothing. */
/* @implements 0x0073369E ff7 StartStoryCrossingBall */
void StartStoryCrossingBall(StoryWaitingCrosserActor *ball)
{
    if (ball->piece - snowboard->pieceInCourse > 3) {
    } else if (ball->timer--) {
        ball->fadeFrames = 0xffff;
    } else {
        ball->radius = 160;
        ball->placeX = ball->startX;
        ball->placeY = ball->startY;
        ball->placeZ = ball->startZ;
        ball->timer = storyCrossingBallTimes[ball->kind >> 1];
        ball->fadeFrames = 0;
        ball->routine = (int)RollStoryCrossingBall;
    }
}

/* WHAT IT DOES: Lets a snowball roll across the slope.
 * HOW: Moves it in a straight line and turns it by the step of its kind. It blinks in its last
 *      15 frames. Then it starts again after 8 to 39 frames, or goes if it has hit the rider.
 * Entry: the snowball.
 * Exit: nothing. */
/* @implements 0x00733754 ff7 RollStoryCrossingBall */
void RollStoryCrossingBall(StoryCrossingBallActor *ball)
{
    int left;

    if (ball->hitFlags) {
        ball->hitFlags = 0;
        ball->radius = 0;
        ball->wasHit = 1;
        PlaySnowboardSound(2, 240, 0);
    }
    left = ball->timer;
    ball->timer--;
    if (!left) {
        if (ball->wasHit) {
            ball->useFlags = 0;
        } else {
            ball->hitFlags = 0;
            ball->routine = (int)StartStoryCrossingBall;
            ball->timer = (rand() & 0x1f) + 8;
        }
    } else if (left < 16) {
        ball->fadeFrames++;
    }
    ball->placeX += ball->velocityX;
    ball->placeY += ball->velocityY;
    ball->placeZ += ball->velocityZ;
    ball->turnX += storyCrossingBallSpins[ball->kind];
    ball->hasMatrix = 0;
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 8 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733877 ff7 PlaceStoryPiece8Balloon */
void PlaceStoryPiece8Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x800, 0, (StoryPlaceRow *)storyPiece8Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon on a piece of the slope.
 * HOW: The kind picks its colour and its points, and it hangs 128 units above the point given.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x0073389B ff7 PlaceStoryBalloon */
void PlaceStoryBalloon(s16 piece, s16 turn, s16 kind, StoryPlaceRow *place)
{
    storyBalloonKind = kind;
    storyBalloonTemplate = 240;
    storyBalloonColour = kind;
    storyBalloonTurn = turn;
    storyBalloonX = place->x;
    storyBalloonY = place->y - 0x80000;
    storyBalloonZ = place->z;
    AddStoryActor(piece, (int)&storyBalloonTemplate);
}

/* WHAT IT DOES: Puts a log on piece 15 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733900 ff7 PlaceStoryPiece15Log */
void PlaceStoryPiece15Log(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryLog(piece, 0xadc, 0, (StoryLogRow *)storyPiece15Log);
    }
}

/* WHAT IT DOES: Puts a log on a piece of the slope.
 * HOW: The kind is added to the number of the first model.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x00733924 ff7 PlaceStoryLog */
void PlaceStoryLog(s16 piece, s16 turn, s16 kind, StoryLogRow *place)
{
    storyLogTemplate = kind + 237;
    storyLogTurn = turn;
    storyLogX = place->x;
    storyLogY = place->y;
    storyLogZ = place->z;
    AddStoryActor(piece, (int)&storyLogTemplate);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 16 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733977 ff7 PlaceStoryPiece16Balloon */
void PlaceStoryPiece16Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xb42, 0, (StoryPlaceRow *)storyPiece16Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 20 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073399B ff7 PlaceStoryPiece20Balloon */
void PlaceStoryPiece20Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xb73, 0, (StoryPlaceRow *)storyPiece20Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 26 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007339BF ff7 PlaceStoryPiece26Balloon */
void PlaceStoryPiece26Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x772, 0, (StoryPlaceRow *)storyPiece26Balloon);
    }
}

/* WHAT IT DOES: Puts two snowmen on piece 31 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007339E3 ff7 PlaceStoryPiece31Snowmen */
void PlaceStoryPiece31Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x43a, 0, (StorySnowmanRow *)storyPiece31FirstSnowman);
        PlaceStorySnowman(piece, 0x43a, 0, (StorySnowmanRow *)storyPiece31SecondSnowman);
    }
}

/* WHAT IT DOES: Puts a snowman on a piece of the slope.
 * HOW: The kind picks the model: the snowman, the moogle or the chocobo. The chocobo has a
 *      routine of its own that lets it hop.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x00733A20 ff7 PlaceStorySnowman */
void PlaceStorySnowman(s16 piece, s16 turn, s16 kind, StorySnowmanRow *place)
{
    storySnowmanTemplate = kind + 234;
    storySnowmanTurn = turn;
    storySnowmanX = place->x;
    storySnowmanFloor = place->y;
    storySnowmanY = storySnowmanFloor;
    storySnowmanZ = place->z;
    if (kind == 2) {
        storySnowmanRoutine = (int)HopStorySnowman;
    } else {
        storySnowmanRoutine = (int)UpdateStorySnowman;
    }
    AddStoryActor(piece, (int)&storySnowmanTemplate);
}

/* WHAT IT DOES: Lets a snowman wait until the rider hits it.
 * HOW: A fast hit sends it flying with the rider's speed, a slow touch lets it fade. The piece
 *      is noted, so that the balloons near it fly off.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00733A9C ff7 UpdateStorySnowman */
void UpdateStorySnowman(StorySnowmanActor *snowman)
{
    if (snowman->hitFlags) {
        storyHitPiece = snowman->piece;
        if (snowman->hitFlags & 2) {
            snowman->velocityX = snowman->hitVelocityX;
            snowman->velocityY = -0x28000;
            snowman->velocityZ = snowman->hitVelocityZ;
            PlaySnowboardSound(3, 240, 0);
            snowman->radius = 0;
            snowman->routine = (int)ThrowStorySnowman;
        } else {
            snowman->routine = (int)FadeStorySnowman;
        }
    }
}

/* WHAT IT DOES: Lets a snowman that was hit fly through the air.
 * HOW: Moves it, lets it fall and turns it over. It blinks on its way down and goes when it is
 *      below the ground.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00733B1E ff7 ThrowStorySnowman */
void ThrowStorySnowman(StoryThrownSnowmanActor *snowman)
{
    if (snowman->placeY > snowman->floorY) {
        snowman->useFlags = 0;
    } else {
        snowman->piece = snowboard->pieceInCourse;
        snowman->placeX += snowman->velocityX;
        snowman->placeY += snowman->velocityY;
        snowman->placeZ += snowman->velocityZ;
        snowman->velocityY += 0x1000;
        snowman->turnX -= 32;
        snowman->hasMatrix = 0;
        if (snowman->velocityY > 0) {
            snowman->fadeFrames++;
        }
    }
}

/* WHAT IT DOES: Lets a snowman that was only touched stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00733BD4 ff7 FadeStorySnowman */
void FadeStorySnowman(StoryBrushedSnowmanActor *snowman)
{
    if (snowman->timer++ > 60 && snowman->fadeFrames++ > 30) {
        snowman->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets the chocobo of snow hop until the rider hits it.
 * HOW: It jumps up after 32 to 63 frames, picked by chance, and falls back to the ground.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x00733C2F ff7 HopStorySnowman */
void HopStorySnowman(StorySnowmanActor *snowman)
{
    if (snowman->hitFlags) {
        UpdateStorySnowman(snowman);
    } else {
        if (snowman->hopWait-- < 0) {
            snowman->velocityY = -0x8000;
            snowman->hopWait = (rand() & 0x1f) + 32;
        }
        snowman->placeY += snowman->velocityY;
        snowman->velocityY += 0x1000;
        if (snowman->placeY > snowman->floorY) {
            snowman->placeY = snowman->floorY;
            snowman->velocityY = 0;
        }
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 32 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733CDE ff7 PlaceStoryPiece32Balloon */
void PlaceStoryPiece32Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x41c, 0, (StoryPlaceRow *)storyPiece32Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and two snowmen on piece 40 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733D02 ff7 PlaceStoryPiece40Snowmen */
void PlaceStoryPiece40Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x41d, 0, (StoryPlaceRow *)storyPiece40Balloon);
        PlaceStorySnowman(piece, 0x41d, 0, (StorySnowmanRow *)storyPiece40FirstSnowman);
        PlaceStorySnowman(piece, 0x41d, 0, (StorySnowmanRow *)storyPiece40SecondSnowman);
    }
}

/* WHAT IT DOES: Puts two snowmen and a balloon worth one point on piece 48 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733D58 ff7 PlaceStoryPiece48Snowmen */
void PlaceStoryPiece48Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x48d, 0, (StorySnowmanRow *)storyPiece48FirstSnowman);
        PlaceStorySnowman(piece, 0x48d, 0, (StorySnowmanRow *)storyPiece48SecondSnowman);
        PlaceStoryBalloon(piece, 0x48d, 0, (StoryPlaceRow *)storyPiece48Balloon);
    }
}

/* WHAT IT DOES: Puts a big snowman on piece 50 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733DAE ff7 PlaceStoryPiece50BigSnowman */
void PlaceStoryPiece50BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBigSnowman(piece, 0x726, 0, (StoryPlaceRow *)storyPiece50BigSnowman);
    }
}

/* WHAT IT DOES: Puts a big snowman on a piece of the slope.
 * HOW: The kind picks the model: the snowman, the moogle or the chocobo.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x00733DD2 ff7 PlaceStoryBigSnowman */
void PlaceStoryBigSnowman(s16 piece, s16 turn, s16 kind, StoryPlaceRow *place)
{
    storyBigSnowmanTemplate = kind + 234;
    storyBigSnowmanTurn = turn;
    storyBigSnowmanX = place->x;
    storyBigSnowmanY = place->y;
    storyBigSnowmanZ = place->z;
    AddStoryActor(piece, (int)&storyBigSnowmanTemplate);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 56 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733E25 ff7 PlaceStoryPiece56Balloon */
void PlaceStoryPiece56Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x8c4, 0, (StoryPlaceRow *)storyPiece56Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 58 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733E49 ff7 PlaceStoryPiece58Balloon */
void PlaceStoryPiece58Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xc00, 0, (StoryPlaceRow *)storyPiece58Balloon);
    }
}

/* WHAT IT DOES: Puts a log on piece 61 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733E6D ff7 PlaceStoryPiece61Log */
void PlaceStoryPiece61Log(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryLog(piece, 0xf1e, 0, (StoryLogRow *)storyPiece61Log);
    }
}

/* WHAT IT DOES: Puts nothing on piece 62 of the slope in the story.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00733E91 ff7 PlaceStoryPiece62Nothing */
void PlaceStoryPiece62Nothing(void)
{
}

/* WHAT IT DOES: Puts a log on piece 63 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733E96 ff7 PlaceStoryPiece63Log */
void PlaceStoryPiece63Log(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryLog(piece, 0xb90, 2, (StoryLogRow *)storyPiece63Log);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 66 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733EBA ff7 PlaceStoryPiece66Balloon */
void PlaceStoryPiece66Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x858, 0, (StoryPlaceRow *)storyPiece66Balloon);
    }
}

/* WHAT IT DOES: Puts a moogle of snow on piece 73 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733EDE ff7 PlaceStoryPiece73Snowman */
void PlaceStoryPiece73Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xe3a, 1, (StorySnowmanRow *)storyPiece73Snowman);
    }
}

/* WHAT IT DOES: Puts a moogle of snow on piece 74 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733F02 ff7 PlaceStoryPiece74Snowman */
void PlaceStoryPiece74Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xd1c, 1, (StorySnowmanRow *)storyPiece74Snowman);
    }
}

/* WHAT IT DOES: Puts a moogle of snow on piece 75 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733F26 ff7 PlaceStoryPiece75Snowman */
void PlaceStoryPiece75Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xc00, 1, (StorySnowmanRow *)storyPiece75Snowman);
    }
}

/* WHAT IT DOES: Puts a moogle of snow on piece 76 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733F4A ff7 PlaceStoryPiece76Snowman */
void PlaceStoryPiece76Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xae5, 1, (StorySnowmanRow *)storyPiece76Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 79 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733F6E ff7 PlaceStoryPiece79Balloon */
void PlaceStoryPiece79Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x83a, 0, (StoryPlaceRow *)storyPiece79Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 85 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733F92 ff7 PlaceStoryPiece85Balloon */
void PlaceStoryPiece85Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xee5, 0, (StoryPlaceRow *)storyPiece85Balloon);
    }
}

/* WHAT IT DOES: Puts nothing on piece 91 of the slope in the story.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00733FB6 ff7 PlaceStoryPiece91Nothing */
void PlaceStoryPiece91Nothing(void)
{
}

/* WHAT IT DOES: Puts a big snowman on piece 115 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733FBB ff7 PlaceStoryPiece115BigSnowman */
void PlaceStoryPiece115BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBigSnowman(piece, 0xe00, 0, (StoryPlaceRow *)storyPiece115BigSnowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and a balloon worth three points on piece 132 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00733FDF ff7 PlaceStoryPiece132Balloons */
void PlaceStoryPiece132Balloons(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)storyPiece132FirstBalloon);
        PlaceStoryBalloon(piece, 0xa00, 1, (StoryPlaceRow *)storyPiece132SecondBalloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth five points on piece 133 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073401C ff7 PlaceStoryPiece133Balloon */
void PlaceStoryPiece133Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 2, (StoryPlaceRow *)storyPiece133Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 138 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734040 ff7 PlaceStoryPiece138Balloon */
void PlaceStoryPiece138Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)storyPiece138Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 146 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734064 ff7 PlaceStoryPiece146Balloon */
void PlaceStoryPiece146Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)storyPiece146Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on piece 148 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734088 ff7 PlaceStoryPiece148Balloon */
void PlaceStoryPiece148Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 1, (StoryPlaceRow *)storyPiece148Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 156 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007340AC ff7 PlaceStoryPiece156Balloon */
void PlaceStoryPiece156Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)storyPiece156Balloon);
    }
}

/* WHAT IT DOES: Puts two signs for a jump on piece 161 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007340D0 ff7 PlaceStoryPiece161JumpSigns */
void PlaceStoryPiece161JumpSigns(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryJumpSign(piece, 0xa00, 0, (StoryJumpSignRow *)storyPiece161FirstJumpSign);
        PlaceStoryJumpSign(piece, 0xa00, 0, (StoryJumpSignRow *)storyPiece161SecondJumpSign);
    }
}

/* WHAT IT DOES: Puts a sign for a jump on a piece of the slope.
 * HOW: The kind picks the model from a table in which only the first is filled.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x0073410D ff7 PlaceStoryJumpSign */
void PlaceStoryJumpSign(s16 piece, s16 turn, s16 kind, StoryJumpSignRow *place)
{
    storyJumpSignTemplate = storyJumpSignModels[kind];
    storyJumpSignTurn = turn;
    storyJumpSignX = place->x;
    storyJumpSignY = place->y;
    storyJumpSignZ = place->z;
    AddStoryActor(piece, (int)&storyJumpSignTemplate);
}

/* WHAT IT DOES: Puts a balloon worth five points on piece 163 and makes the rider fall when he
 *      flies through the middle of the piece at the height of something that hangs there. What
 *      it is, is not known.
 * HOW: The fall comes only on faces 24 to 47 and 80 or more above the ground: below 448 he
 *      takes step 12, below 456 step 10, both with a sound. Nothing is done when he is in one
 *      of the two already.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734164 ff7 PlaceStoryPiece163Balloon */
void PlaceStoryPiece163Balloon(int piece, int isNew)
{
    int height;

    if (isNew) {
        PlaceStoryBalloon(piece, 0xa00, 2, (StoryPlaceRow *)storyPiece163Balloon);
    }
    if (piece == snowboard->pieceInCourse && (snowboard->faceNumber >= 24 && snowboard->faceNumber <= 47)) {
        switch ((u8)snowboard->riderStep) {
        case 10:
        case 12:
            break;
        default:
            height = (int)((snowboard->groundHeight - snowboard->riderY) / 4096.0);
            if (height < 80) {
                return;
            }
            if (height < 448) {
                snowboard->riderStep = 12;
                PlaySnowboardSound(2, 240, 0);
            } else if (height < 456) {
                snowboard->riderStep = 10;
                PlaySnowboardSound(2, 240, 0);
            }
        }
    }
}

/* WHAT IT DOES: Puts a sign for a jump on pieces 173, 181, 189, 197, 205 and 213 of the slope
 *      in the story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734270 ff7 PlaceStoryPiece173JumpSign */
void PlaceStoryPiece173JumpSign(int piece, int isNew)
{
    StoryFirstSignPiece *piecePlace;

    if (isNew) {
        piecePlace = (StoryFirstSignPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece173JumpSignX = piecePlace->x - 602 << 12;
        storyPiece173JumpSignY = piecePlace->y + 2 << 12;
        storyPiece173JumpSignZ = piecePlace->z - 442 << 12;
        PlaceStoryJumpSign(piece, 0xa00, 0, (StoryJumpSignRow *)&storyPiece173JumpSignX);
    }
}

/* WHAT IT DOES: Puts a sign for a jump on pieces 177, 185, 193, 201, 209 and 217 of the slope
 *      in the story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007342E8 ff7 PlaceStoryPiece177JumpSign */
void PlaceStoryPiece177JumpSign(int piece, int isNew)
{
    StorySecondSignPiece *piecePlace;

    if (isNew) {
        piecePlace = (StorySecondSignPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece177JumpSignX = piecePlace->x + 0x6c1 << 12;
        storyPiece177JumpSignY = piecePlace->y + 2 << 12;
        storyPiece177JumpSignZ = piecePlace->z - 0xadb << 12;
        PlaceStoryJumpSign(piece, 0xa00, 0, (StoryJumpSignRow *)&storyPiece177JumpSignX);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on pieces 174, 182, 190 and 198 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734360 ff7 PlaceStoryPiece174Balloon */
void PlaceStoryPiece174Balloon(int piece, int isNew)
{
    StoryFirstBalloonPiece *piecePlace;

    if (isNew) {
        piecePlace = (StoryFirstBalloonPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece174BalloonX = piecePlace->x + 15 << 12;
        storyPiece174BalloonY = piecePlace->y - 317 << 12;
        storyPiece174BalloonZ = piecePlace->z - 712 << 12;
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)&storyPiece174BalloonX);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on pieces 178, 186, 194 and 202 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007343D7 ff7 PlaceStoryPiece178Balloon */
void PlaceStoryPiece178Balloon(int piece, int isNew)
{
    StorySecondBalloonPiece *piecePlace;

    if (isNew) {
        piecePlace = (StorySecondBalloonPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece178BalloonX = piecePlace->x + 0x5b7 << 12;
        storyPiece178BalloonY = piecePlace->y - 317 << 12;
        storyPiece178BalloonZ = piecePlace->z - 0x870 << 12;
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)&storyPiece178BalloonX);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on pieces 206 and 214 of the slope in the
 *      story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734451 ff7 PlaceStoryPiece206Balloon */
void PlaceStoryPiece206Balloon(int piece, int isNew)
{
    StoryThirdBalloonPiece *piecePlace;

    if (isNew) {
        piecePlace = (StoryThirdBalloonPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece206BalloonX = piecePlace->x - 161 << 12;
        storyPiece206BalloonY = piecePlace->y - 378 << 12;
        storyPiece206BalloonZ = piecePlace->z - 887 << 12;
        PlaceStoryBalloon(piece, 0xa00, 1, (StoryPlaceRow *)&storyPiece206BalloonX);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on pieces 210 and 218 of the slope in the
 *      story.
 * HOW: Places it when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007344CB ff7 PlaceStoryPiece210Balloon */
void PlaceStoryPiece210Balloon(int piece, int isNew)
{
    StoryFourthBalloonPiece *piecePlace;

    if (isNew) {
        piecePlace = (StoryFourthBalloonPiece *)(snowboard->piecePlaces + piece * 12);
        storyPiece210BalloonX = piecePlace->x + 0x507 << 12;
        storyPiece210BalloonY = piecePlace->y - 378 << 12;
        storyPiece210BalloonZ = piecePlace->z - 0x91f << 12;
        PlaceStoryBalloon(piece, 0xa00, 1, (StoryPlaceRow *)&storyPiece210BalloonX);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points and a big moogle of snow on pieces 175, 179,
 *      183, 187, 191 and 195 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734545 ff7 PlaceStoryPiece175BigSnowman */
void PlaceStoryPiece175BigSnowman(s16 piece, int isNew)
{
    StoryFirstMooglePiece *piecePlace;

    if (isNew) {
        piecePlace = (StoryFirstMooglePiece *)(snowboard->piecePlaces + *(int *)&piece * 12);
        storyPiece175BalloonX = piecePlace->x + 208 << 12;
        storyPiece175BalloonY = piecePlace->y - 307 << 12;
        storyPiece175BalloonZ = piecePlace->z - 0x7ac << 12;
        PlaceStoryBalloon(piece, 0xa00, 1, (StoryPlaceRow *)&storyPiece175BalloonX);
        storyPiece175BalloonY = piecePlace->y + 333 << 12;
        PlaceStoryBigSnowman(piece, 0xa00, 1, (StoryPlaceRow *)&storyPiece175BalloonX);
    }
}

/* WHAT IT DOES: Puts a balloon worth five points and a big moogle of snow on pieces 199, 203,
 *      207, 211, 215 and 219 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. The place is counted from the
 *      place of the piece, since several pieces share this routine.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007345F1 ff7 PlaceStoryPiece199BigSnowman */
void PlaceStoryPiece199BigSnowman(s16 piece, int isNew)
{
    StorySecondMooglePiece *piecePlace;

    if (isNew) {
        piecePlace = (StorySecondMooglePiece *)(snowboard->piecePlaces + *(int *)&piece * 12);
        storyPiece199BalloonX = piecePlace->x + 208 << 12;
        storyPiece199BalloonY = piecePlace->y - 371 << 12;
        storyPiece199BalloonZ = piecePlace->z - 0x7ac << 12;
        PlaceStoryBalloon(piece, 0xa00, 2, (StoryPlaceRow *)&storyPiece199BalloonX);
        storyPiece199BalloonY = piecePlace->y + 333 << 12;
        PlaceStoryBigSnowman(piece, 0xa00, 1, (StoryPlaceRow *)&storyPiece199BalloonX);
    }
}

/* WHAT IT DOES: Puts nothing on piece 230 of the slope in the story.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073469D ff7 PlaceStoryPiece230Nothing */
void PlaceStoryPiece230Nothing(void)
{
}

/* WHAT IT DOES: Puts nothing on piece 231 of the slope in the story.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007346A2 ff7 PlaceStoryPiece231Nothing */
void PlaceStoryPiece231Nothing(void)
{
}

/* WHAT IT DOES: Puts four trees on pieces 233, 234, 235, 237, 238, 240, 241, 242, 244, 245,
 *      246, 247, 249, 250, 251, 253, 254, 255, 257, 258 and 259 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007346A7 ff7 PlaceStoryPiece233Trees */
void PlaceStoryPiece233Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts four trees on a piece of the slope.
 * HOW: The number of the piece picks one of four sets of places. A shift that goes round
 *      through four values is added, so that the trees do not stand alike on every piece, and
 *      every second one is turned another way.
 * Entry: the piece.
 * Exit: nothing. */
/* @implements 0x007346BE ff7 PlaceStoryTrees */
void PlaceStoryTrees(int piece)
{
    int oneMoved;
    int left;
    StoryTreesPiece *piecePlace;
    PsxShortVector *place;

    piecePlace = (StoryTreesPiece *)(snowboard->piecePlaces + piece * 12);
    place = (PsxShortVector *)((int)storyTreePlaces + (piece & 3) * 12 * 2);
    for (left = 4; left--; *(int *)&place += 6) {
        oneMoved = storyTreeShifts[storyTreeShiftIndex];
        storyNextTreeX = piecePlace->x + place->x + oneMoved << 12;
        storyNextTreeY = piecePlace->y + place->y << 12;
        storyNextTreeZ = piecePlace->z + place->z + oneMoved << 12;
        PlaceStoryTree(piece, left & 1 ? 0xd80 : 0xe80, (StoryTreeRow *)&storyNextTreeX, 1);
        storyTreeShiftIndex++;
        if (storyTreeShiftIndex >= 4) {
            storyTreeShiftIndex = 0;
        }
    }
}

/* WHAT IT DOES: Puts a tree on a piece of the slope.
 * HOW: The kind is added to the number of the first model.
 * Entry: the piece; the turn; the place; the kind.
 * Exit: nothing. */
/* @implements 0x007347C7 ff7 PlaceStoryTree */
void PlaceStoryTree(s16 piece, s16 turn, StoryTreeRow *place, int kind)
{
    storyTreeTemplate = kind + 230;
    storyTreeTurn = turn;
    storyTreeX = place->x;
    storyTreeY = place->y;
    storyTreeZ = place->z;
    AddStoryActor(piece, (int)&storyTreeTemplate);
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 236 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734819 ff7 PlaceStoryPiece236Trees */
void PlaceStoryPiece236Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece236Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 239 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734849 ff7 PlaceStoryPiece239Trees */
void PlaceStoryPiece239Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece239Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 243 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734879 ff7 PlaceStoryPiece243Trees */
void PlaceStoryPiece243Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece243Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 248 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007348A9 ff7 PlaceStoryPiece248Trees */
void PlaceStoryPiece248Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece248Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 252 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007348D9 ff7 PlaceStoryPiece252Trees */
void PlaceStoryPiece252Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece252Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and four trees on piece 256 of the slope in the
 *      story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734909 ff7 PlaceStoryPiece256Trees */
void PlaceStoryPiece256Trees(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryBalloon(piece, 0x600, 0, (StoryPlaceRow *)storyPiece256Balloon);
        PlaceStoryTrees(piece);
    }
}

/* WHAT IT DOES: Puts two chocobos of snow and a balloon worth one point on piece 265 of the
 *      slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734939 ff7 PlaceStoryPiece265Snowmen */
void PlaceStoryPiece265Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xa00, 2, (StorySnowmanRow *)storyPiece265FirstSnowman);
        PlaceStorySnowman(piece, 0xa00, 2, (StorySnowmanRow *)storyPiece265SecondSnowman);
        PlaceStoryBalloon(piece, 0xa00, 0, (StoryPlaceRow *)storyPiece265Balloon);
    }
}

/* WHAT IT DOES: Puts a chocobo of snow on piece 269 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073498F ff7 PlaceStoryPiece269Snowman */
void PlaceStoryPiece269Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xdc5, 2, (StorySnowmanRow *)storyPiece269Snowman);
    }
}

/* WHAT IT DOES: Puts two chocobos of snow and a balloon worth three points on piece 270 of the
 *      slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007349B3 ff7 PlaceStoryPiece270Snowmen */
void PlaceStoryPiece270Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0xe45, 2, (StorySnowmanRow *)storyPiece270FirstSnowman);
        PlaceStorySnowman(piece, 0xe45, 2, (StorySnowmanRow *)storyPiece270SecondSnowman);
        PlaceStoryBalloon(piece, 0xe28, 1, (StoryPlaceRow *)storyPiece270Balloon);
    }
}

/* WHAT IT DOES: Puts a big chocobo of snow on piece 277 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734A09 ff7 PlaceStoryPiece277BigSnowman */
void PlaceStoryPiece277BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBigSnowman(piece, 0xf55, 2, (StoryPlaceRow *)storyPiece277BigSnowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth no points on piece 301 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time, but only if the rider has more
 *      than 60 points.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734A2D ff7 PlaceStoryPiece301Balloon */
void PlaceStoryPiece301Balloon(s16 piece, int isNew)
{
    if (isNew && snowboard->totalScore > 60) {
        PlaceStoryBalloon(piece, 0xbe3, 3, (StoryPlaceRow *)storyPiece301Balloon);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 316 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734A5F ff7 PlaceStoryPiece316IceRocks */
void PlaceStoryPiece316IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece316FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece316SecondIceRock);
    }
}

/* WHAT IT DOES: Puts a rock of ice on a piece of the slope.
 * HOW: The turn is always 568.
 * Entry: the piece; the place.
 * Exit: nothing. */
/* @implements 0x00734A8E ff7 PlaceStoryIceRock */
void PlaceStoryIceRock(s16 piece, StoryIceRockRow *place)
{
    storyIceRockTurn = 568;
    storyIceRockX = place->x;
    storyIceRockY = place->y;
    storyIceRockZ = place->z;
    AddStoryActor(piece, (int)storyIceRockTemplate);
}

/* WHAT IT DOES: Puts a rock of ice on piece 317 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734AD0 ff7 PlaceStoryPiece317IceRock */
void PlaceStoryPiece317IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece317IceRock);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across and a rock of ice on piece 318 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734AED ff7 PlaceStoryPiece318CrossingSnowball */
void PlaceStoryPiece318CrossingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece318CrossingSnowball);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece318IceRock);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across the slope on a piece, again and again.
 * HOW: The kind picks its turn, its speed, its spin and its time. It is hidden until it starts,
 *      128 units above the point given.
 * Entry: the piece; the kind, 0 to 3; the place.
 * Exit: nothing. */
/* @implements 0x00734B1E ff7 PlaceStoryCrossingBall */
void PlaceStoryCrossingBall(s16 piece, s16 kind, StoryCrossingBallRow *place)
{
    StoryActor *ball;

    storyCrossingBallTurn = storyCrossingBallTurns[kind];
    storyCrossingBallStartX = place->x;
    storyCrossingBallStartY = place->y - 0x80000;
    storyCrossingBallStartZ = place->z;
    storyCrossingBallKind = kind;
    ball = AddStoryActor(piece, (int)storyCrossingBallTemplate);
    ball->velocityX = storyCrossingBallSpeeds[kind].velocityX;
    ball->velocityY = storyCrossingBallSpeeds[kind].velocityY;
    ball->velocityZ = storyCrossingBallSpeeds[kind].velocityZ;
    ball->fadeFrames = 0xffff;
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 319 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734BC5 ff7 PlaceStoryPiece319IceRock */
void PlaceStoryPiece319IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece319IceRock);
        PlaceStoryCrossingBall(piece, 1, (StoryCrossingBallRow *)storyPiece319CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 320 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734BF6 ff7 PlaceStoryPiece320IceRock */
void PlaceStoryPiece320IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece320IceRock);
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece320CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 321 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734C27 ff7 PlaceStoryPiece321IceRock */
void PlaceStoryPiece321IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece321IceRock);
        PlaceStoryCrossingBall(piece, 1, (StoryCrossingBallRow *)storyPiece321CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 322 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734C58 ff7 PlaceStoryPiece322IceRock */
void PlaceStoryPiece322IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece322IceRock);
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece322CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 323 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734C89 ff7 PlaceStoryPiece323IceRock */
void PlaceStoryPiece323IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece323IceRock);
        PlaceStoryCrossingBall(piece, 1, (StoryCrossingBallRow *)storyPiece323CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across on piece 324 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734CBA ff7 PlaceStoryPiece324CrossingSnowball */
void PlaceStoryPiece324CrossingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece324CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice on piece 325 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734CD9 ff7 PlaceStoryPiece325IceRock */
void PlaceStoryPiece325IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece325IceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 326 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734CF6 ff7 PlaceStoryPiece326IceRocks */
void PlaceStoryPiece326IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece326FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece326SecondIceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 327 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734D25 ff7 PlaceStoryPiece327IceRocks */
void PlaceStoryPiece327IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece327FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece327SecondIceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 329 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734D54 ff7 PlaceStoryPiece329IceRocks */
void PlaceStoryPiece329IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece329FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece329SecondIceRock);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across on piece 330 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734D83 ff7 PlaceStoryPiece330CrossingSnowball */
void PlaceStoryPiece330CrossingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 2, (StoryCrossingBallRow *)storyPiece330CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across and two rocks of ice on piece 331 of the
 *      slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734DA2 ff7 PlaceStoryPiece331CrossingSnowball */
void PlaceStoryPiece331CrossingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 3, (StoryCrossingBallRow *)storyPiece331CrossingSnowball);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece331FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece331SecondIceRock);
    }
}

/* WHAT IT DOES: Puts two snowballs that roll across on piece 332 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734DE5 ff7 PlaceStoryPiece332CrossingSnowballs */
void PlaceStoryPiece332CrossingSnowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 3, (StoryCrossingBallRow *)storyPiece332FirstCrossingSnowball);
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece332SecondCrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice on piece 333 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734E18 ff7 PlaceStoryPiece333IceRock */
void PlaceStoryPiece333IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece333IceRock);
    }
}

/* WHAT IT DOES: Puts a snowball that rolls across and a rock of ice on piece 334 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734E35 ff7 PlaceStoryPiece334CrossingSnowball */
void PlaceStoryPiece334CrossingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 1, (StoryCrossingBallRow *)storyPiece334CrossingSnowball);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece334IceRock);
    }
}

/* WHAT IT DOES: Puts a rock of ice and a snowball that rolls across on piece 335 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734E66 ff7 PlaceStoryPiece335IceRock */
void PlaceStoryPiece335IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece335IceRock);
        PlaceStoryCrossingBall(piece, 0, (StoryCrossingBallRow *)storyPiece335CrossingSnowball);
    }
}

/* WHAT IT DOES: Puts two snowballs that roll across on piece 336 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734E97 ff7 PlaceStoryPiece336CrossingSnowballs */
void PlaceStoryPiece336CrossingSnowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrossingBall(piece, 2, (StoryCrossingBallRow *)storyPiece336FirstCrossingSnowball);
        PlaceStoryCrossingBall(piece, 1, (StoryCrossingBallRow *)storyPiece336SecondCrossingSnowball);
    }
}

/* WHAT IT DOES: Puts a rock of ice on piece 337 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734ECA ff7 PlaceStoryPiece337IceRock */
void PlaceStoryPiece337IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece337IceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 338 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734EE7 ff7 PlaceStoryPiece338IceRocks */
void PlaceStoryPiece338IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece338FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece338SecondIceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 340 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734F16 ff7 PlaceStoryPiece340IceRocks */
void PlaceStoryPiece340IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece340FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece340SecondIceRock);
    }
}

/* WHAT IT DOES: Puts a rock of ice and two snowballs that roll across on piece 342 of the slope
 *      in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734F45 ff7 PlaceStoryPiece342IceRock */
void PlaceStoryPiece342IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece342IceRock);
        PlaceStoryCrossingBall(piece, 3, (StoryCrossingBallRow *)storyPiece342FirstCrossingSnowball);
        PlaceStoryCrossingBall(piece, 2, (StoryCrossingBallRow *)storyPiece342SecondCrossingSnowball);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 344 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734F8A ff7 PlaceStoryPiece344IceRocks */
void PlaceStoryPiece344IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece344FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece344SecondIceRock);
    }
}

/* WHAT IT DOES: Puts two rocks of ice on piece 346 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734FB9 ff7 PlaceStoryPiece346IceRocks */
void PlaceStoryPiece346IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece346FirstIceRock);
        PlaceStoryIceRock(piece, (StoryIceRockRow *)storyPiece346SecondIceRock);
    }
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on piece 358 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00734FE8 ff7 PlaceStoryPiece358PatrolMoogle */
void PlaceStoryPiece358PatrolMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0xa38, (StoryPatrolRow *)storyPiece358PatrolMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on a piece of the slope.
 * HOW: The row gives its place, its two turning places, its speed and which of them comes
 *      first.
 * Entry: the piece; the turn; the row.
 * Exit: nothing. */
/* @implements 0x0073500A ff7 PlaceStoryPatrol */
void PlaceStoryPatrol(s16 piece, s16 turn, StoryPatrolRow *row)
{
    StoryActor *moogle;

    storyPatrolTurn = turn;
    storyPatrolX = row->x;
    storyPatrolY = row->y;
    storyPatrolFloor = row->y + 0x600000;
    storyPatrolZ = row->z;
    storyPatrolGoalFirst = row->goalXFirst;
    storyPatrolGoalSecond = row->goalXSecond;
    moogle = AddStoryActor(piece, (int)storyPatrolTemplate);
    moogle->velocityX = row->velocityX;
    moogle->velocityZ = row->velocityZ;
    moogle->goalIndex = row->goalIndex;
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on piece 359 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073509F ff7 PlaceStoryPiece359PatrolMoogle */
void PlaceStoryPiece359PatrolMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0x1238, (StoryPatrolRow *)storyPiece359PatrolMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on piece 360 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007350C1 ff7 PlaceStoryPiece360PatrolMoogle */
void PlaceStoryPiece360PatrolMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0xa38, (StoryPatrolRow *)storyPiece360PatrolMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on piece 361 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007350E3 ff7 PlaceStoryPiece361PatrolMoogle */
void PlaceStoryPiece361PatrolMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0x1238, (StoryPatrolRow *)storyPiece361PatrolMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle that runs to and fro on piece 362 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735105 ff7 PlaceStoryPiece362PatrolMoogle */
void PlaceStoryPiece362PatrolMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0xa38, (StoryPatrolRow *)storyPiece362PatrolMoogle);
    }
}

/* WHAT IT DOES: Puts two moogles that run to and fro on piece 363 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735127 ff7 PlaceStoryPiece363PatrolMoogles */
void PlaceStoryPiece363PatrolMoogles(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryPatrol(piece, 0xa38, (StoryPatrolRow *)storyPiece363FirstPatrolMoogle);
        PlaceStoryPatrol(piece, 0x1238, (StoryPatrolRow *)storyPiece363SecondPatrolMoogle);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 371 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735160 ff7 PlaceStoryPiece371SnowDome */
void PlaceStoryPiece371SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece371SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome on a piece of the slope.
 * HOW: Fills the template and adds it.
 * Entry: the piece; the turn; the place.
 * Exit: nothing. */
/* @implements 0x00735182 ff7 PlaceStoryDome */
void PlaceStoryDome(s16 piece, s16 turn, StoryDomeRow *place)
{
    storyDomeTurn = turn;
    storyDomeX = place->x;
    storyDomeY = place->y;
    storyDomeZ = place->z;
    AddStoryActor(piece, (int)storyDomeTemplate);
}

/* WHAT IT DOES: Puts a snow dome on piece 373 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007351C5 ff7 PlaceStoryPiece373SnowDome */
void PlaceStoryPiece373SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece373SnowDome);
    }
}

/* WHAT IT DOES: Puts a moogle that runs across on piece 374 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007351E7 ff7 PlaceStoryPiece374CrossingMoogle */
void PlaceStoryPiece374CrossingMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryRunner(piece, 0xd8e, (StoryRunnerRow *)storyPiece374CrossingMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle that runs across the slope on a piece.
 * HOW: The row gives its place, its goal, the place that wakes it and its speed.
 * Entry: the piece; the turn; the row.
 * Exit: nothing. */
/* @implements 0x00735209 ff7 PlaceStoryRunner */
void PlaceStoryRunner(s16 piece, s16 turn, StoryRunnerRow *row)
{
    StoryActor *moogle;

    storyRunnerTurn = turn;
    storyRunnerX = row->x;
    storyRunnerY = row->y;
    storyRunnerFloor = row->y + 0x600000;
    storyRunnerZ = row->z;
    storyRunnerGoal = row->goalX;
    storyRunnerWakeZ = row->wakeZ;
    moogle = AddStoryActor(piece, (int)storyRunnerTemplate);
    moogle->velocityX = row->velocityX;
    moogle->velocityZ = row->velocityZ;
}

/* WHAT IT DOES: Puts a snow dome on piece 375 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735292 ff7 PlaceStoryPiece375SnowDome */
void PlaceStoryPiece375SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece375SnowDome);
    }
}

/* WHAT IT DOES: Puts a moogle that runs across on piece 376 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007352B4 ff7 PlaceStoryPiece376CrossingMoogle */
void PlaceStoryPiece376CrossingMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryRunner(piece, 0x58e, (StoryRunnerRow *)storyPiece376CrossingMoogle);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 377 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007352D6 ff7 PlaceStoryPiece377SnowDome */
void PlaceStoryPiece377SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece377SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 379 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007352F8 ff7 PlaceStoryPiece379SnowDome */
void PlaceStoryPiece379SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece379SnowDome);
    }
}

/* WHAT IT DOES: Puts two moogles that run across on piece 380 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073531A ff7 PlaceStoryPiece380CrossingMoogles */
void PlaceStoryPiece380CrossingMoogles(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryRunner(piece, 0xd8e, (StoryRunnerRow *)storyPiece380FirstCrossingMoogle);
        PlaceStoryRunner(piece, 0xd8e, (StoryRunnerRow *)storyPiece380SecondCrossingMoogle);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 381 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735353 ff7 PlaceStoryPiece381SnowDome */
void PlaceStoryPiece381SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece381SnowDome);
    }
}

/* WHAT IT DOES: Puts two snow domes on piece 383 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735375 ff7 PlaceStoryPiece383SnowDomes */
void PlaceStoryPiece383SnowDomes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece383FirstSnowDome);
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece383SecondSnowDome);
    }
}

/* WHAT IT DOES: Puts two moogles that run across on piece 384 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007353AE ff7 PlaceStoryPiece384CrossingMoogles */
void PlaceStoryPiece384CrossingMoogles(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryRunner(piece, 0x58e, (StoryRunnerRow *)storyPiece384FirstCrossingMoogle);
        PlaceStoryRunner(piece, 0xd8e, (StoryRunnerRow *)storyPiece384SecondCrossingMoogle);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 385 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007353E7 ff7 PlaceStoryPiece385SnowDome */
void PlaceStoryPiece385SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece385SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 387 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735409 ff7 PlaceStoryPiece387SnowDome */
void PlaceStoryPiece387SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece387SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 389 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073542B ff7 PlaceStoryPiece389SnowDome */
void PlaceStoryPiece389SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece389SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome on piece 391 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073544D ff7 PlaceStoryPiece391SnowDome */
void PlaceStoryPiece391SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece391SnowDome);
    }
}

/* WHAT IT DOES: Puts two snow domes on piece 393 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073546F ff7 PlaceStoryPiece393SnowDomes */
void PlaceStoryPiece393SnowDomes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece393FirstSnowDome);
        PlaceStoryDome(piece, 0x98e, (StoryDomeRow *)storyPiece393SecondSnowDome);
    }
}

/* WHAT IT DOES: Puts two moogles that run across on piece 394 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007354A8 ff7 PlaceStoryPiece394CrossingMoogles */
void PlaceStoryPiece394CrossingMoogles(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryRunner(piece, 0xd8e, (StoryRunnerRow *)storyPiece394FirstCrossingMoogle);
        PlaceStoryRunner(piece, 0x58e, (StoryRunnerRow *)storyPiece394SecondCrossingMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth no points on piece 401 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time, but only if the rider has more
 *      than 80 points.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007354E1 ff7 PlaceStoryPiece401Balloon */
void PlaceStoryPiece401Balloon(s16 piece, int isNew)
{
    if (isNew && snowboard->totalScore > 80) {
        PlaceStoryBalloon(piece, 0x955, 3, (StoryPlaceRow *)storyPiece401Balloon);
    }
}

/* WHAT IT DOES: Puts a group of white crystals on piece 415 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time. Then CheckStoryCeiling looks in
 *      every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735513 ff7 PlaceStoryPiece415CrystalGroup */
void PlaceStoryPiece415CrystalGroup(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 0, (StoryCrystalsRow *)storyPiece415CrystalGroup);
    }
    CheckStoryCeiling(piece);
}

/* WHAT IT DOES: Puts a group of crystals on a piece of the slope.
 * HOW: The kind picks white, yellow or purple ones.
 * Entry: the piece; the turn; the kind; the place.
 * Exit: nothing. */
/* @implements 0x00735543 ff7 PlaceStoryCrystalGroup */
void PlaceStoryCrystalGroup(s16 piece, s16 turn, s16 kind, StoryCrystalsRow *place)
{
    storyCrystalGroupTemplate = kind * 3 + 248;
    storyCrystalGroupTurn = turn;
    storyCrystalGroupX = place->x;
    storyCrystalGroupZ = place->z;
    storyCrystalGroupY = place->y;
    storyCrystalGroupFloor = place->y + 0x400000;
    AddStoryActor(piece, (int)&storyCrystalGroupTemplate);
}

/* WHAT IT DOES: Lets the rider hit the ceiling of a cave.
 * HOW: When he is on the piece, more than 576 units above the ground and not knocked down
 *      already.
 * Entry: the piece.
 * Exit: nothing. */
/* @implements 0x007355A9 ff7 CheckStoryCeiling */
void CheckStoryCeiling(int piece)
{
    if (snowboard->pieceInCourse != piece) {
    } else if (*(u8 *)((char *)snowboard + 340) == 11) {
    } else if ((int)(snowboard->groundHeight - snowboard->riderY) >> 12 > 576) {
        HitStoryCeiling();
    }
}

/* WHAT IT DOES: Knocks the rider down from the ceiling.
 * HOW: He takes step 11, and his speed upwards becomes one downwards of at least 64 units in a
 *      frame. A sound is played.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00735602 ff7 HitStoryCeiling */
void HitStoryCeiling(void)
{
    int fall;

    snowboard->riderStep = 11;
    fall = (int)snowboard->velocityY;
    if (fall < 0) {
        fall = -fall;
    }
    if (fall < 0x40000) {
        fall = 0x40000;
    }
    snowboard->velocityY = (float)fall;
    PlaySnowboardSound(2, 268, 0);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 416 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735669 ff7 PlaceStoryPiece416CrystalGroups */
void PlaceStoryPiece416CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 1, (StoryCrystalsRow *)storyPiece416FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0xd1c, 2, (StoryCrystalsRow *)storyPiece416SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals, a white crystal and a yellow crystal on piece
 *      417 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007356B2 ff7 PlaceStoryPiece417CrystalGroup */
void PlaceStoryPiece417CrystalGroup(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 0, (StoryCrystalsRow *)storyPiece417CrystalGroup);
        PlaceStoryCrystal(piece, 0xd1c, 249, (StoryCrystalRow *)storyPiece417FirstCrystal);
        PlaceStoryCrystal(piece, 0x151c, 252, (StoryCrystalRow *)storyPiece417SecondCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a single crystal on a piece of the slope.
 * HOW: The number of the model is handed over.
 * Entry: the piece; the turn; the model; the place.
 * Exit: nothing. */
/* @implements 0x0073571A ff7 PlaceStoryCrystal */
void PlaceStoryCrystal(s16 piece, s16 turn, s16 model, StoryCrystalRow *place)
{
    storyCrystalTemplate = model;
    storyCrystalTurn = turn;
    storyCrystalX = place->x;
    storyCrystalY = place->y;
    storyCrystalZ = place->z;
    storyCrystalFloor = place->y + 0x400000;
    AddStoryActor(piece, (int)&storyCrystalTemplate);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 424 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735778 ff7 PlaceStoryPiece424CrystalGroups */
void PlaceStoryPiece424CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 1, (StoryCrystalsRow *)storyPiece424FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0x51c, 2, (StoryCrystalsRow *)storyPiece424SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals on piece 425 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time. Then CheckStoryCeiling looks in
 *      every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007357C1 ff7 PlaceStoryPiece425CrystalGroup */
void PlaceStoryPiece425CrystalGroup(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 0, (StoryCrystalsRow *)storyPiece425CrystalGroup);
    }
    CheckStoryCeiling(piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 426 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007357F1 ff7 PlaceStoryPiece426CrystalGroups */
void PlaceStoryPiece426CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 1, (StoryCrystalsRow *)storyPiece426FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0x51c, 2, (StoryCrystalsRow *)storyPiece426SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals, a purple crystal and a white crystal on piece
 *      427 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073583A ff7 PlaceStoryPiece427CrystalGroup */
void PlaceStoryPiece427CrystalGroup(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 0, (StoryCrystalsRow *)storyPiece427CrystalGroup);
        PlaceStoryCrystal(piece, 0x51c, 255, (StoryCrystalRow *)storyPiece427FirstCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 249, (StoryCrystalRow *)storyPiece427SecondCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 428 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007358A2 ff7 PlaceStoryPiece428CrystalGroups */
void PlaceStoryPiece428CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 1, (StoryCrystalsRow *)storyPiece428FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0x51c, 2, (StoryCrystalsRow *)storyPiece428SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals, a yellow crystal and a purple crystal on piece
 *      429 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007358EB ff7 PlaceStoryPiece429CrystalGroup */
void PlaceStoryPiece429CrystalGroup(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 0, (StoryCrystalsRow *)storyPiece429CrystalGroup);
        PlaceStoryCrystal(piece, 0x51c, 252, (StoryCrystalRow *)storyPiece429FirstCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 255, (StoryCrystalRow *)storyPiece429SecondCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 430 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735953 ff7 PlaceStoryPiece430CrystalGroups */
void PlaceStoryPiece430CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 1, (StoryCrystalsRow *)storyPiece430FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0x51c, 2, (StoryCrystalsRow *)storyPiece430SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals, a yellow crystal and a purple crystal on piece
 *      431 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073599C ff7 PlaceStoryPiece431CrystalGroup */
void PlaceStoryPiece431CrystalGroup(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 0, (StoryCrystalsRow *)storyPiece431CrystalGroup);
        PlaceStoryCrystal(piece, 0x51c, 252, (StoryCrystalRow *)storyPiece431FirstCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 255, (StoryCrystalRow *)storyPiece431SecondCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals, a group of purple crystals, a white crystal
 *      and a yellow crystal on piece 432 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735A04 ff7 PlaceStoryPiece432CrystalGroups */
void PlaceStoryPiece432CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0x51c, 1, (StoryCrystalsRow *)storyPiece432FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0x51c, 2, (StoryCrystalsRow *)storyPiece432SecondCrystalGroup);
        PlaceStoryCrystal(piece, 0x51c, 249, (StoryCrystalRow *)storyPiece432FirstCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 252, (StoryCrystalRow *)storyPiece432SecondCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals on piece 439 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time. Then CheckStoryCeiling looks in
 *      every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735A85 ff7 PlaceStoryPiece439CrystalGroup */
void PlaceStoryPiece439CrystalGroup(int piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 0, (StoryCrystalsRow *)storyPiece439CrystalGroup);
    }
    CheckStoryCeiling(piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 440 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735AB5 ff7 PlaceStoryPiece440CrystalGroups */
void PlaceStoryPiece440CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 1, (StoryCrystalsRow *)storyPiece440FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0xd1c, 2, (StoryCrystalsRow *)storyPiece440SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of white crystals, a purple crystal, two yellow crystals and a
 *      purple crystal on piece 441 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735AFE ff7 PlaceStoryPiece441CrystalGroup */
void PlaceStoryPiece441CrystalGroup(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 0, (StoryCrystalsRow *)storyPiece441CrystalGroup);
        PlaceStoryCrystal(piece, 0x151c, 255, (StoryCrystalRow *)storyPiece441FirstCrystal);
        PlaceStoryCrystal(piece, 0x151c, 252, (StoryCrystalRow *)storyPiece441SecondCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 252, (StoryCrystalRow *)storyPiece441ThirdCrystal);
        PlaceStoryCrystal(piece, 0xd1c, 255, (StoryCrystalRow *)storyPiece441FourthCrystal);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a group of yellow crystals and a group of purple crystals on piece 442 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. Then CheckStoryCeiling looks
 *      in every frame whether the rider has hit the ceiling.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735BA2 ff7 PlaceStoryPiece442CrystalGroups */
void PlaceStoryPiece442CrystalGroups(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryCrystalGroup(piece, 0xd1c, 1, (StoryCrystalsRow *)storyPiece442FirstCrystalGroup);
        PlaceStoryCrystalGroup(piece, 0xd1c, 2, (StoryCrystalsRow *)storyPiece442SecondCrystalGroup);
    }
    CheckStoryCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 465 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735BEB ff7 PlaceStoryPiece465SnowyRocks */
void PlaceStoryPiece465SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece465FirstSnowyRock);
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece465SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a rock with snow on it on a piece of the slope.
 * HOW: The kind is added to the number of the first model; the turn is always 3584.
 * Entry: the piece; the kind; the place.
 * Exit: nothing. */
/* @implements 0x00735C1E ff7 PlaceStorySnowyRock */
void PlaceStorySnowyRock(s16 piece, s16 kind, StorySnowyRockRow *place)
{
    storySnowyRockTemplate = kind + 257;
    storySnowyRockTurn = 0xe00;
    storySnowyRockX = place->x;
    storySnowyRockY = place->y;
    storySnowyRockZ = place->z;
    AddStoryActor(piece, (int)&storySnowyRockTemplate);
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 467 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735C6F ff7 PlaceStoryPiece467SnowyRocks */
void PlaceStoryPiece467SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece467FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece467SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the other side and a snowball that
 *      bounces down from one side on piece 468 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735CA2 ff7 PlaceStoryPiece468BouncingSnowballs */
void PlaceStoryPiece468BouncingSnowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 0, (StoryRollingBallRow *)storyPiece468FirstBouncingSnowball);
        PlaceStoryBouncingBall(piece, 0x600, 1, (StoryRollingBallRow *)storyPiece468SecondBouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the side on a piece of the slope, again
 *      and again.
 * HOW: It starts 192 units to the side and 1024 above the point given. The first bit of the
 *      kind picks the side, the second a faster one that rolls for a shorter time. It is hidden
 *      until it starts.
 * Entry: the piece; the turn; the kind, 0 to 3; the place.
 * Exit: nothing. */
/* @implements 0x00735CDF ff7 PlaceStoryBouncingBall */
void PlaceStoryBouncingBall(s16 piece, s16 turn, s16 kind, StoryRollingBallRow *place)
{
    int sideShift;
    StoryActor *ball;

    sideShift = (kind & 1 ? -192 : 192) << 12;
    storyBouncingBallTurn = turn;
    storyBouncingBallStartX = place->x + sideShift;
    storyBouncingBallStartY = place->y - 0x400000;
    storyBouncingBallStartZ = place->z + sideShift;
    storyBouncingBallFloor = place->y - 0x80000;
    storyBouncingBallTime = kind & 2 ? 104 : 144;
    ball = AddStoryActor(piece, (int)storyBouncingBallTemplate);
    sideShift = storyBallSpeeds[kind] << 12;
    ball->velocityX = sideShift;
    ball->velocityZ = sideShift;
    ball->fadeFrames = 0xffff;
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 469 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735DAC ff7 PlaceStoryPiece469SnowyRocks */
void PlaceStoryPiece469SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece469FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece469SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the other side and a snowball that
 *      bounces down from one side on piece 470 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735DDF ff7 PlaceStoryPiece470BouncingSnowballs */
void PlaceStoryPiece470BouncingSnowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 0, (StoryRollingBallRow *)storyPiece470FirstBouncingSnowball);
        PlaceStoryBouncingBall(piece, 0x600, 1, (StoryRollingBallRow *)storyPiece470SecondBouncingSnowball);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 473 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735E1C ff7 PlaceStoryPiece473SnowyRocks */
void PlaceStoryPiece473SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece473FirstSnowyRock);
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece473SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 474 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735E4F ff7 PlaceStoryPiece474SnowyRocks */
void PlaceStoryPiece474SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece474FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece474SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 475 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735E82 ff7 PlaceStoryPiece475SnowyRocks */
void PlaceStoryPiece475SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece475FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece475SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from one side on piece 477 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735EB5 ff7 PlaceStoryPiece477BouncingSnowball */
void PlaceStoryPiece477BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 3, (StoryRollingBallRow *)storyPiece477BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the other side on piece 478 of the slope
 *      in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735ED9 ff7 PlaceStoryPiece478BouncingSnowball */
void PlaceStoryPiece478BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 2, (StoryRollingBallRow *)storyPiece478BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 479 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735EFD ff7 PlaceStoryPiece479SnowyRocks */
void PlaceStoryPiece479SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece479FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece479SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 480 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735F30 ff7 PlaceStoryPiece480SnowyRocks */
void PlaceStoryPiece480SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece480FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece480SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from one side and a snowball that bounces
 *      down from the other side on piece 483 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735F63 ff7 PlaceStoryPiece483BouncingSnowballs */
void PlaceStoryPiece483BouncingSnowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 1, (StoryRollingBallRow *)storyPiece483FirstBouncingSnowball);
        PlaceStoryBouncingBall(piece, 0x600, 0, (StoryRollingBallRow *)storyPiece483SecondBouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from one side on piece 484 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735FA0 ff7 PlaceStoryPiece484BouncingSnowball */
void PlaceStoryPiece484BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 3, (StoryRollingBallRow *)storyPiece484BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the other side and two rocks with snow
 *      on them on piece 485 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00735FC4 ff7 PlaceStoryPiece485BouncingSnowball */
void PlaceStoryPiece485BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 2, (StoryRollingBallRow *)storyPiece485BouncingSnowball);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece485FirstSnowyRock);
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece485SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from one side on piece 486 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736010 ff7 PlaceStoryPiece486BouncingSnowball */
void PlaceStoryPiece486BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 3, (StoryRollingBallRow *)storyPiece486BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from the other side on piece 487 of the slope
 *      in the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736034 ff7 PlaceStoryPiece487BouncingSnowball */
void PlaceStoryPiece487BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 2, (StoryRollingBallRow *)storyPiece487BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts a snowball that bounces down from one side on piece 488 of the slope in
 *      the story.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736058 ff7 PlaceStoryPiece488BouncingSnowball */
void PlaceStoryPiece488BouncingSnowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBouncingBall(piece, 0x600, 1, (StoryRollingBallRow *)storyPiece488BouncingSnowball);
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 489 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073607C ff7 PlaceStoryPiece489SnowyRocks */
void PlaceStoryPiece489SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece489FirstSnowyRock);
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece489SecondSnowyRock);
    }
}

/* WHAT IT DOES: Lets the rider hit the vaulted ceiling of the cave on piece 491.
 * HOW: Only on the faces from 60 on. Each two faces have a height of their own in
 *      storyCeilingHeights; above it he is knocked down, unless he is already.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x007360AF ff7 CheckStoryPiece491Ceiling */
void CheckStoryPiece491Ceiling(int piece)
{
    s16 strip;

    if (piece != snowboard->pieceInCourse) {
    } else {
        strip = snowboard->faceNumber - 60 >> 1;
        if (strip < 0) {
        } else if (*(s8 *)((char *)snowboard + 340) == 11) {
        } else if ((int)(snowboard->groundHeight - snowboard->riderY) >> 12 > storyCeilingHeights[strip]) {
            HitStoryCeiling();
        }
    }
}

/* WHAT IT DOES: Lets the rider hit the vaulted ceiling of the cave on pieces 492, 493, 494,
 *      495, 496, 497 and 498.
 * HOW: Only on the faces from 48 on. Each two faces have a height of their own in
 *      storyCeilingHeights; above it he is knocked down, unless he is already.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x00736133 ff7 CheckStoryPiece492Ceiling */
void CheckStoryPiece492Ceiling(int piece)
{
    s16 strip;

    if (piece != snowboard->pieceInCourse) {
    } else {
        strip = snowboard->faceNumber - 48 >> 1;
        if (strip < 0) {
        } else if (*(s8 *)((char *)snowboard + 340) == 11) {
        } else if ((int)(snowboard->groundHeight - snowboard->riderY) >> 12 > storyCeilingHeights[strip]) {
            HitStoryCeiling();
        }
    }
}

/* WHAT IT DOES: Puts two rocks with snow on them on piece 490 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007361B7 ff7 PlaceStoryPiece490SnowyRocks */
void PlaceStoryPiece490SnowyRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowyRock(piece, 0, (StorySnowyRockRow *)storyPiece490FirstSnowyRock);
        PlaceStorySnowyRock(piece, 1, (StorySnowyRockRow *)storyPiece490SecondSnowyRock);
    }
}

/* WHAT IT DOES: Puts a balloon worth no points on piece 501 of the slope in the story.
 * HOW: Places it when the piece is reached for the first time, but only if the rider has more
 *      than 80 points.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007361EA ff7 PlaceStoryPiece501Balloon */
void PlaceStoryPiece501Balloon(s16 piece, int isNew)
{
    if (isNew && snowboard->totalScore > 80) {
        PlaceStoryBalloon(piece, 0x785, 3, (StoryPlaceRow *)storyPiece501Balloon);
    }
}

/* WHAT IT DOES: Plays a sound when the rider reaches piece 518.
 * HOW: Sound 205, once.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073621C ff7 PlayStoryPiece518Sound */
void PlayStoryPiece518Sound(int piece, int isNew)
{
    if (isNew) {
        PlaySnowboardSound(4, 205, 0);
    }
}

/* WHAT IT DOES: Puts a small stalactite that falls when the rider comes near, a small
 *      stalactite that only hangs there and a big stalactite that only hangs there on piece 519
 *      of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736238 ff7 PlaceStoryPiece519Stalactites */
void PlaceStoryPiece519Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 0, (StoryStalactiteRow *)storyPiece519FirstStalactite);
        PlaceStoryStalactite(piece, 0xa00, 2, (StoryStalactiteRow *)storyPiece519SecondStalactite);
        PlaceStoryStalactite(piece, 0x400, 3, (StoryStalactiteRow *)storyPiece519ThirdStalactite);
    }
}

/* WHAT IT DOES: Hangs a stalactite above a piece of the slope.
 * HOW: The first bit of the kind picks the big one, the second one that stays there for ever
 *      and cannot be hit. Once such a one was placed, the radius in the template stays 0.
 * Entry: the piece; the turn; the kind; the row with place and height.
 * Exit: nothing. */
/* @implements 0x0073628B ff7 PlaceStoryStalactite */
void PlaceStoryStalactite(s16 piece, s16 turn, s16 kind, StoryStalactiteRow *row)
{
    StoryActor *stalactite;

    if (kind & 2) {
        storyStalactiteRoutine = 0;
        storyStalactiteRadius = 0;
    } else {
        storyStalactiteRoutine = (int)WaitStoryStalactite;
    }
    storyStalactiteTemplate = (kind & 1) + 268;
    storyStalactiteTurn = turn;
    storyStalactiteX = row->x;
    storyStalactiteY = row->y - row->hangHeight;
    storyStalactiteFloor = row->y + 0x20000;
    storyStalactiteZ = row->z;
    storyStalactiteKind = kind;
    stalactite = AddStoryActor(piece, (int)&storyStalactiteTemplate);
}

/* WHAT IT DOES: Puts a small stalactite that falls when the rider comes near and a small
 *      stalactite that only hangs there on piece 520 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736333 ff7 PlaceStoryPiece520Stalactites */
void PlaceStoryPiece520Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0x800, 0, (StoryStalactiteRow *)storyPiece520FirstStalactite);
        PlaceStoryStalactite(piece, 768, 2, (StoryStalactiteRow *)storyPiece520SecondStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that only hangs there, a big stalactite that falls when
 *      the rider comes near and a small stalactite that only hangs there on piece 525 of the
 *      slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736370 ff7 PlaceStoryPiece525Stalactites */
void PlaceStoryPiece525Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0xc00, 2, (StoryStalactiteRow *)storyPiece525FirstStalactite);
        PlaceStoryStalactite(piece, 0, 1, (StoryStalactiteRow *)storyPiece525SecondStalactite);
        PlaceStoryStalactite(piece, 0x700, 2, (StoryStalactiteRow *)storyPiece525ThirdStalactite);
    }
}

/* WHAT IT DOES: Puts two small stalactites that only hang there on piece 526 of the slope in
 *      the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007363C3 ff7 PlaceStoryPiece526Stalactites */
void PlaceStoryPiece526Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0x600, 2, (StoryStalactiteRow *)storyPiece526FirstStalactite);
        PlaceStoryStalactite(piece, 0xc00, 2, (StoryStalactiteRow *)storyPiece526SecondStalactite);
    }
}

/* WHAT IT DOES: Puts two small stalactites that only hang there on piece 527 of the slope in
 *      the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736400 ff7 PlaceStoryPiece527Stalactites */
void PlaceStoryPiece527Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0x600, 2, (StoryStalactiteRow *)storyPiece527FirstStalactite);
        PlaceStoryStalactite(piece, 0xc00, 2, (StoryStalactiteRow *)storyPiece527SecondStalactite);
    }
}

/* WHAT IT DOES: Puts four small stalactites that fall when the rider comes near on piece 528 of
 *      the slope in the story.
 * HOW: Places them when the piece is reached for the first time. The row of the third one
 *      begins in the middle of the second, so that it hangs far off the slope.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073643D ff7 PlaceStoryPiece528Stalactites */
void PlaceStoryPiece528Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0xe00, 0, (StoryStalactiteRow *)storyPiece528FirstStalactite);
        PlaceStoryStalactite(piece, 0x700, 0, (StoryStalactiteRow *)storyPiece528SecondStalactite);
        PlaceStoryStalactite(piece, 256, 0, (StoryStalactiteRow *)storyPiece528ThirdStalactite);
        PlaceStoryStalactite(piece, 768, 0, (StoryStalactiteRow *)storyPiece528FourthStalactite);
    }
}

/* WHAT IT DOES: Puts two small stalactites that only hang there and a big stalactite that only
 *      hangs there on piece 529 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007364AC ff7 PlaceStoryPiece529Stalactites */
void PlaceStoryPiece529Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 2, (StoryStalactiteRow *)storyPiece529FirstStalactite);
        PlaceStoryStalactite(piece, 0x800, 2, (StoryStalactiteRow *)storyPiece529SecondStalactite);
        PlaceStoryStalactite(piece, 0x400, 3, (StoryStalactiteRow *)storyPiece529ThirdStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that falls when the rider comes near and a small
 *      stalactite that only hangs there on piece 530 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007364FF ff7 PlaceStoryPiece530Stalactites */
void PlaceStoryPiece530Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 0, (StoryStalactiteRow *)storyPiece530FirstStalactite);
        PlaceStoryStalactite(piece, 256, 2, (StoryStalactiteRow *)storyPiece530SecondStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that falls when the rider comes near and a small
 *      stalactite that only hangs there on piece 531 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736539 ff7 PlaceStoryPiece531Stalactites */
void PlaceStoryPiece531Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 0, (StoryStalactiteRow *)storyPiece531FirstStalactite);
        PlaceStoryStalactite(piece, 0x500, 2, (StoryStalactiteRow *)storyPiece531SecondStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that falls when the rider comes near and a big
 *      stalactite that only hangs there on piece 532 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736573 ff7 PlaceStoryPiece532Stalactites */
void PlaceStoryPiece532Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 0, (StoryStalactiteRow *)storyPiece532FirstStalactite);
        PlaceStoryStalactite(piece, 0, 3, (StoryStalactiteRow *)storyPiece532SecondStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that only hangs there and a small stalactite that falls
 *      when the rider comes near on piece 533 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007365AA ff7 PlaceStoryPiece533Stalactites */
void PlaceStoryPiece533Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 2, (StoryStalactiteRow *)storyPiece533FirstStalactite);
        PlaceStoryStalactite(piece, 0xc00, 0, (StoryStalactiteRow *)storyPiece533SecondStalactite);
    }
}

/* WHAT IT DOES: Puts a small stalactite that only hangs there and a big stalactite that only
 *      hangs there on piece 534 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007365E4 ff7 PlaceStoryPiece534Stalactites */
void PlaceStoryPiece534Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 768, 2, (StoryStalactiteRow *)storyPiece534FirstStalactite);
        PlaceStoryStalactite(piece, 0xf00, 3, (StoryStalactiteRow *)storyPiece534SecondStalactite);
    }
}

/* WHAT IT DOES: Puts two small stalactites that fall when the rider comes near and two small
 *      stalactites that only hang there on piece 535 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00736621 ff7 PlaceStoryPiece535Stalactites */
void PlaceStoryPiece535Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 0, (StoryStalactiteRow *)storyPiece535FirstStalactite);
        PlaceStoryStalactite(piece, 0x400, 0, (StoryStalactiteRow *)storyPiece535SecondStalactite);
        PlaceStoryStalactite(piece, 0x800, 2, (StoryStalactiteRow *)storyPiece535ThirdStalactite);
        PlaceStoryStalactite(piece, 0xc00, 2, (StoryStalactiteRow *)storyPiece535FourthStalactite);
    }
}

/* WHAT IT DOES: Puts a big stalactite that falls when the rider comes near and a small
 *      stalactite that only hangs there on piece 536 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073668D ff7 PlaceStoryPiece536Stalactites */
void PlaceStoryPiece536Stalactites(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryStalactite(piece, 0, 1, (StoryStalactiteRow *)storyPiece536FirstStalactite);
        PlaceStoryStalactite(piece, 512, 2, (StoryStalactiteRow *)storyPiece536SecondStalactite);
    }
}

/* WHAT IT DOES: Puts three chocobos of snow on piece 557 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007366C7 ff7 PlaceStoryPiece557Snowmen */
void PlaceStoryPiece557Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece557FirstSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece557SecondSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece557ThirdSnowman);
    }
}

/* WHAT IT DOES: Puts two chocobos of snow on piece 558 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073671D ff7 PlaceStoryPiece558Snowmen */
void PlaceStoryPiece558Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece558FirstSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece558SecondSnowman);
    }
}

/* WHAT IT DOES: Puts three chocobos of snow on piece 559 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073675A ff7 PlaceStoryPiece559Snowmen */
void PlaceStoryPiece559Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece559FirstSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece559SecondSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece559ThirdSnowman);
    }
}

/* WHAT IT DOES: Puts two chocobos of snow on piece 560 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007367B0 ff7 PlaceStoryPiece560Snowmen */
void PlaceStoryPiece560Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece560FirstSnowman);
        PlaceStorySnowman(piece, 0x12ab, 2, (StorySnowmanRow *)storyPiece560SecondSnowman);
    }
}

/* WHAT IT DOES: Puts two big chocobos of snow on piece 561 of the slope in the story.
 * HOW: Places them when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007367ED ff7 PlaceStoryPiece561BigSnowmen */
void PlaceStoryPiece561BigSnowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceStoryBigSnowman(piece, 683, 2, (StoryPlaceRow *)storyPiece561FirstBigSnowman);
        PlaceStoryBigSnowman(piece, 683, 2, (StoryPlaceRow *)storyPiece561SecondBigSnowman);
    }
}

/* WHAT IT DOES: Forgets which pieces of the story's slope were reached already.
 * HOW: Clears 604 bytes, four at a time, and the note about the piece where something was hit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073682A ff7 ClearStoryPieces */
void ClearStoryPieces(void)
{
    int left;
    int *word;

    left = 151;
    word = (int *)&storyPiecesReached[0];
    while (left--) {
        *word = 0;
        word++;
    }
    storyHitPiece = 0;
}

/* WHAT IT DOES: Runs the routine of a piece of the story's slope when the piece is reached.
 * HOW: Tells the routine whether the piece is reached for the first time.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x0073686F ff7 PlaceStoryPieceThings */
void PlaceStoryPieceThings(s16 piece)
{
    int isNew;

    isNew = 0;
    if (!storyPiecesReached[piece]) {
        storyPiecesReached[piece] = 1;
        isNew = 1;
    }
    if (storyPieceRoutines[piece]) {
        ((int (*)(int, int))storyPieceRoutines[piece])(piece, isNew);
    }
}

/* WHAT IT DOES: Takes all moving things off the story's slope.
 * HOW: Clears the use flags of the 32 actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007368C4 ff7 ClearStoryActors */
void ClearStoryActors(void)
{
    int left;
    u8 *actor;

    left = 32;
    for (actor = (u8 *)storyActors; left--; actor += 144) {
        *actor = 0;
    }
    storyActorSlot = 0;
}

/* WHAT IT DOES: Moves the actors of the slope, puts them into the list of things to draw and
 *      looks for hits.
 * HOW: Goes over the 32 actors of storyActors. One behind the rider is taken out. The routine
 *      of the actor is called, its turn is made once and kept, and the rider is compared with
 *      the height and the circle of the actor. How fast he is and whether he comes from above
 *      pick the step he takes: 128 lets him stumble or fall by his speed, 0 stops him, and 255
 *      does nothing. For 8 frames after a fall nothing can be hit.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x0073690A ff7 MoveStoryActors */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MoveStoryActors(StoryActorWork *work)
{
    StoryActorSecondDrawing *secondEntry;
    StoryActorDrawing *entry;
    s16 *theCell;
    int slot;
    int amount;
    int value;
    int hitKind;
    StoryActorEntry *thing;
    StoryRiderSpot *theRiderPlace;
    int thisRadius;

    work->riderPiece = snowboard->pieceInCourse;
    work->moves = snowboard->isMoving;
    theRiderPlace = (StoryRiderSpot *)((int)work + 0x4ec);
    theRiderPlace->x = (int)snowboard->riderX >> 12;
    theRiderPlace->y = (int)snowboard->riderY >> 12;
    theRiderPlace->z = (int)snowboard->riderZ >> 12;
    slot = 0;
    for (thing = (StoryActorEntry *)storyActors; slot < 32; slot++, thing++) {
        if (!thing->useFlags) {
            continue;
        }
        if (thing->piece < work->riderPiece) {
            thing->useFlags = 0;
            storyActorSlot = slot;
            continue;
        }
        if (work->moves && (thing->routine && (((int (*)(int))thing->routine)((int)thing), !thing->useFlags))) {
            continue;
        }
        if (thing->fadeFrames == 0xffff) {
            continue;
        }
        if (snowboard->drawsFrame && (thing->fadeFrames && (thing->blinkCount++, thing->blinkCount & 1))) {
            continue;
        }
        if (!thing->hasMatrix) {
            PsxRotMatrixYXZ((EffectScratchVector *)((int)thing + 30), (PsxMatrix *)((int)work + 68));
            amount = thing->scaleShift;
            if (amount) {
                theCell = (s16 *)((int)work + 68);
                value = 9;
                while (value--) {
                    *theCell <<= amount;
                    theCell++;
                }
            }
            memcpy((void *)((int)thing + 76), (const void *)((int)work + 68), 30);
            thing->hasMatrix = 1;
        } else {
            memcpy((void *)((int)work + 68), (const void *)((int)thing + 76), 30);
        }
        work->drawnX = (thing->placeX >> 12) - work->viewX;
        work->drawnY = (thing->placeY >> 12) - work->viewY;
        work->drawnZ = (thing->placeZ >> 12) - work->viewZ;
        PsxMatrixToFloat((PsxMatrix *)((int)work + 68), (Matrix4 *)((int)work + 108));
        if (snowboard->drawsFrame) {
            entry = (StoryActorDrawing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(entry, (const void *)((int)work + 108), 64);
            entry->matrixKind = 0;
            entry->model = thing->model;
            entry->drawMode = thing->drawMode;
            entry->drawValue = thing->drawValue;
            if (thing->secondModel) {
                secondEntry = (StoryActorSecondDrawing *)(slopeThingCount * 76 + (int)slopeThings);
                slopeThingCount++;
                secondEntry->matrixKind = 2;
                secondEntry->model = thing->secondModel;
                secondEntry->drawMode = thing->drawMode;
                secondEntry->drawValue = thing->drawValue;
            }
        }
        if (!thing->radius) {
            continue;
        }
        if (thing->piece != work->riderPiece) {
            continue;
        }
        switch ((u8)snowboard->riderStep) {
        case 10:
        case 12:
        case 14:
            if (snowboard->stepFrames < 8) {
                continue;
            }
        }
        amount = thing->placeY >> 12;
        value = amount - thing->height;
        if (theRiderPlace->y < value) {
            continue;
        }
        value = amount + 256;
        if (theRiderPlace->y > value) {
            continue;
        }
        value = amount - thing->lowHeight;
        hitKind = theRiderPlace->y < value;
        thisRadius = thing->radius;
        value = abs(theRiderPlace->x - (thing->placeX >> 12));
        if (value > thisRadius) {
            continue;
        }
        amount = abs(theRiderPlace->z - (thing->placeZ >> 12));
        if (amount > thisRadius) {
            continue;
        }
        value = PsxSquareRoot0(value * value + amount * amount);
        if (value > thisRadius) {
            continue;
        }
        thing->hitFlags |= 1;
        if (thing->stepSlow == 255) {
            continue;
        }
        RestoreRiderPlace();
        if (snowboard->speed > 256) {
            hitKind += 2;
            thing->hitFlags |= 2;
            thing->hitVelocityX = (int)snowboard->velocityX;
            thing->hitVelocityZ = (int)snowboard->velocityZ;
        }
        if (*(u8 *)((char *)thing + hitKind + 26)) {
            value = *(u8 *)((char *)thing + hitKind + 26);
            if (value == 128) {
                if (*(s8 *)((char *)snowboard + 340) == 11) {
                    value = 12;
                } else {
                    value = snowboard->speed > 640 ? 8 : 12;
                }
            }
            if (value == 8) {
                if (snowboard->faceNumber % 12 >= 6) {
                    value++;
                }
                snowboard->velocityX -= snowboard->velocityX * 0.5f;
                snowboard->velocityZ -= snowboard->velocityZ * 0.5f;
            }
            snowboard->riderStep = value;
        } else {
            snowboard->velocityZ = 0.0f;
            snowboard->velocityX = 0.0f;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
