#include "game.h"

/* WHAT IT DOES: Lets a snowman wait until the rider hits it.
 * HOW: A fast hit sends it flying with the rider's speed, a slow touch only lets it fade away
 *      after a while. The piece is noted, so that the balloons near it fly off.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x0072B5C0 ff7 UpdateSlopeSnowman */
void UpdateSlopeSnowman(SnowmanActor *snowman)
{
    if (snowman->hitFlags) {
        slopeHitPiece = snowman->piece;
        if (snowman->hitFlags & 2) {
            snowman->velocityX = snowman->hitVelocityX;
            snowman->velocityY = -0x28000;
            snowman->velocityZ = snowman->hitVelocityZ;
            PlaySnowboardSound(3, 240, 0);
            snowman->radius = 0;
            snowman->routine = (int)ThrowSlopeSnowman;
        } else {
            snowman->routine = (int)FadeSlopeActor;
        }
    }
}

/* WHAT IT DOES: Lets a thing of the course stand for a while and then go.
 * HOW: Waits 60 frames, blinks for 30 more and gives the actor back.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0072B642 ff7 FadeSlopeActor */
void FadeSlopeActor(RisingCubeActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a snowman that was hit fly through the air.
 * HOW: Moves it, lets it fall faster by 4096 in each frame and turns it over. It blinks on its
 *      way down and goes when it is below the ground.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x0072B69D ff7 ThrowSlopeSnowman */
void ThrowSlopeSnowman(ThrownSnowmanActor *snowman)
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

/* WHAT IT DOES: Lets a big snowman wait until the rider hits it.
 * HOW: A fast hit makes it wobble, a slow touch lets it fade away. The chocobo of snow sways
 *      all the time.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x0072B753 ff7 UpdateSlopeBigSnowman */
void UpdateSlopeBigSnowman(BigSnowmanActor *snowman)
{
    if (snowman->hitFlags) {
        if (snowman->hitFlags & 2) {
            snowman->radius = 0;
            PlaySnowboardSound(3, 240, 0);
            snowman->routine = (int)WobbleSlopeBigSnowman;
        } else {
            snowman->routine = (int)FadeSlopeActor;
        }
    }
    if (snowman->kind == 2) {
        SwaySlopeBigSnowman(snowman);
    }
}

/* WHAT IT DOES: Lets a big snowman that was hit wobble to and fro.
 * HOW: The turn follows the sine of a sine. After 120 frames it blinks for 30 more and goes.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x0072B7B8 ff7 WobbleSlopeBigSnowman */
void WobbleSlopeBigSnowman(WobblingSnowmanActor *snowman)
{
    snowman->turnX = -PsxSin(PsxSin(snowman->timer * 32) >> 4) >> 3;
    snowman->hasMatrix = 0;
    if (snowman->timer++ > 120 && snowman->fadeFrames++ > 30) {
        snowman->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets the big chocobo of snow sway from side to side.
 * HOW: The turn about z follows the sine of a sine.
 * Entry: the snowman.
 * Exit: nothing. */
/* @implements 0x0072B84A ff7 SwaySlopeBigSnowman */
void SwaySlopeBigSnowman(BigSnowmanActor *snowman)
{
    snowman->turnZ = PsxSin(PsxSin(snowman->swayFrames++ * 32) >> 4) >> 3;
    snowman->hasMatrix = 0;
}

/* WHAT IT DOES: Lets a moogle on a snowboard wait at the side until the rider comes near, and
 *      sends it across the course.
 * HOW: Starts when the rider is 1792 units away or less. It goes forwards and to the side at
 *      half his speed, at least 8 units in a frame.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072B8A5 ff7 StartSlopeCrosser */
void StartSlopeCrosser(WaitingCrosserActor *moogle)
{
    int pace;

    if (moogle->placeZ - (int)snowboard->riderZ > 0x700000) {
    } else {
        pace = (int)snowboard->velocityZ >> 1;
        if (pace < 0x8000) {
            pace = 0x8000;
        }
        moogle->velocityZ = pace;
        moogle->velocityX = moogle->goesLeft ? -pace : pace;
        moogle->fadeFrames = 0;
        moogle->radius = 64;
        moogle->routine = (int)MoveSlopeCrosser;
    }
}

/* WHAT IT DOES: Lets a moogle on a snowboard cross the course.
 * HOW: Moves it and keeps it on the ground. Near the other side it turns, and beyond the edge
 *      it goes over it. It is given back when the rider is more than 512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072B945 ff7 MoveSlopeCrosser */
void MoveSlopeCrosser(BoarderActor *moogle)
{
    int distance;

    if (moogle->hitFlags) {
        KnockOffSlopeBoarder(moogle);
    } else {
        distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
        if (distance > 512) {
            moogle->useFlags = 0;
        } else {
            moogle->placeX += moogle->velocityX;
            moogle->placeZ += moogle->velocityZ;
            moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
            distance = moogle->placeX >> 12 & 0xfffff;
            if (moogle->swayAngle) {
                if (distance < 0xf0364) {
                    moogle->turnY += 128;
                    moogle->hasMatrix = 0;
                    moogle->velocityY = -0x10000;
                    if (distance < 0xefde6) {
                        moogle->routine = (int)DropSlopeMoogle;
                    }
                }
            } else if (distance > 0xf0364) {
                moogle->turnY -= 128;
                moogle->hasMatrix = 0;
                moogle->velocityY = -0x10000;
                if (distance > 0xf08e5) {
                    moogle->routine = (int)DropSlopeMoogle;
                }
            }
        }
    }
}

/* WHAT IT DOES: Gives the height of the ground on the wide straight slope of the first course.
 * HOW: A straight line from z 45122: 22629 units down for every 84531 forwards, from height
 *      68150.
 * Entry: the place from front to back, 4096 to a unit.
 * Exit: returns the height, 4096 to a unit. */
/* @implements 0x0072BA78 ff7 GetWideSlopeHeight */
int GetWideSlopeHeight(int placeZ)
{
    placeZ = (placeZ >> 12) - 0xb042;
    return placeZ * 0x5865 / 0x14a33 + 0x10a36 << 12;
}

/* WHAT IT DOES: Knocks a moogle off its snowboard when the rider hits it.
 * HOW: Gives it three quarters of the speed of the rider and a jump upwards, and plays its cry.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072BAA4 ff7 KnockOffSlopeBoarder */
void KnockOffSlopeBoarder(BoarderActor *moogle)
{
    moogle->radius = 0;
    moogle->velocityX = moogle->hitVelocityX * 3 / 4;
    moogle->velocityY = -0x20000;
    moogle->velocityZ = moogle->hitVelocityZ * 3 / 4;
    moogle->routine = (int)ThrowSlopeBoarder;
    PlaySnowboardSound(3, 309, 0);
}

/* WHAT IT DOES: Lets a moogle fly that was knocked off its snowboard.
 * HOW: It turns over in the air. When it comes down, its actor becomes the empty snowboard,
 *      which skids on at half the speed, and a moogle that sticks in the snow is put at the
 *      place. The sound is louder the nearer the rider is. It is given back when the rider is
 *      more than 512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072BB0A ff7 ThrowSlopeBoarder */
void ThrowSlopeBoarder(ThrownBoarderActor *moogle)
{
    SlopeActor *thisStuckMoogle;
    int nextY;
    int distance;
    int groundHere;

    distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
    if (distance > 512) {
        moogle->useFlags = 0;
    } else {
        moogle->model = 211;
        moogle->secondModel = 212;
        moogle->placeX += moogle->velocityX;
        moogle->placeZ += moogle->velocityZ;
        groundHere = GetWideSlopeHeight(moogle->placeZ);
        moogle->velocityY += 0x1000;
        nextY = moogle->placeY + moogle->velocityY;
        if (moogle->velocityY > 0 && nextY > groundHere - 0x40000) {
            nextY = groundHere;
            moogle->model = 226;
            moogle->secondModel = 0;
            moogle->turnY = 512;
            moogle->routine = (int)ThrowSlopeSnowboard;
            moogle->velocityY = -0x20000;
            moogle->velocityX >>= 1;
            moogle->velocityZ >>= 1;
            moogle->timer = 0;
            stuckMoogleX = moogle->placeX;
            stuckMoogleY = nextY;
            stuckMoogleZ = moogle->placeZ;
            thisStuckMoogle = AddSlopeActor(GetWideSlopePiece(moogle->placeZ), (int)stuckMoogleTemplate, 1);
            distance = moogle->placeZ - (int)snowboard->riderZ >> 12;
            if (distance > 0 && distance < 0x1000) {
                PlaySnowboardSound(4, 427, 127 - (distance >> 5));
            }
        }
        moogle->placeY = nextY;
        if (moogle->rollFrames++ < 64) {
            moogle->turnX += -32;
            moogle->hasMatrix = 0;
        }
    }
}

/* WHAT IT DOES: Puts a new moving thing into the course.
 * HOW: Finds a free actor, copies the 72 bytes of the template to its fourth byte on and clears
 *      its speeds and counters.
 * Entry: the piece; the template; the use flags, 1 for a common one, 2 for one that stays when
 *        the rider has passed.
 * Exit: returns the actor, or 0 when none is free. */
/* @implements 0x0072BD02 ff7 AddSlopeActor */
SlopeActor *AddSlopeActor(s16 piece, int templateArg, u8 useFlags)
{
    SlopeActor *actor;

    actor = FindFreeSlopeActor();
    if (actor) {
        actor->useFlags = useFlags;
        actor->hitFlags = 0;
        actor->piece = piece;
        *(Block72 *)((char *)actor + 4) = *(Block72 *)templateArg;
        actor->velocityX = 0;
        actor->velocityY = 0;
        actor->velocityZ = 0;
        actor->velocitySpare = 0;
        actor->timer = 0;
        actor->counter = 0;
        actor->extraCount = 0;
        actor->fadeFrames = 0;
        actor->blinkCount = 0;
    }
    return actor;
}

/* WHAT IT DOES: Finds a free actor among the 32 of the course.
 * HOW: Begins behind the one that was found last.
 * Entry: nothing.
 * Exit: returns the actor, or 0 when all are in use. */
/* @implements 0x0072BDB1 ff7 FindFreeSlopeActor */
SlopeActor *FindFreeSlopeActor(void)
{
    int left;
    SlopeActor *actor;
    int slot;

    left = 32;
    for (slot = slopeActorSlot; left--; slot = slot + 1 & 0x1f) {
        actor = (SlopeActor *)(slot * 144 + (int)slopeActors);
        if (!actor->useFlags) {
            slopeActorSlot = slot + 1 & 0x1f;
            return actor;
        }
    }
    return 0;
}

/* WHAT IT DOES: Gives the piece at a place of the wide straight slope of the first course.
 * HOW: 57 pieces from piece 142 on share 84531 units.
 * Entry: the place from front to back, 4096 to a unit.
 * Exit: returns the number of the piece. */
/* @implements 0x0072BE20 ff7 GetWideSlopePiece */
int GetWideSlopePiece(int placeZ)
{
    placeZ = (placeZ >> 12) - 0xb042;
    return placeZ * 57 / 0x14a33 + 142;
}

/* WHAT IT DOES: Lets the snowboard a moogle has lost fly on.
 * HOW: Moves it, lets it fall and turns it over. After 60 frames it blinks for 30 more and
 *      goes.
 * Entry: the snowboard.
 * Exit: nothing. */
/* @implements 0x0072BE46 ff7 ThrowSlopeSnowboard */
void ThrowSlopeSnowboard(LooseBoardActor *board)
{
    if (board->timer++ > 60 && board->fadeFrames++ > 30) {
        board->useFlags = 0;
    } else {
        board->placeX += board->velocityX;
        board->velocityY += 0x1000;
        board->placeY += board->velocityY;
        board->placeZ += board->velocityZ;
        board->turnX += 0xfe00;
        board->hasMatrix = 0;
    }
}

/* WHAT IT DOES: Lets a moogle that sticks head down in the snow kick its legs.
 * HOW: Takes the next of four models every fourth frame. When the rider touches it, it stops
 *      being in his way and fades.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072BF06 ff7 KickStuckSlopeMoogle */
void KickStuckSlopeMoogle(StuckMoogleActor *moogle)
{
    if (moogle->hitFlags) {
        if (moogle->hitFlags & 2) {
            moogle->radius = 0;
            PlaySnowboardSound(3, 309, 0);
        }
        moogle->kickFrames = 0;
        moogle->routine = (int)FadeSlopeActor;
    }
    moogle->model = kickingMoogleModels[moogle->kickFrames >> 2 & 3];
    moogle->kickFrames++;
}

/* WHAT IT DOES: Lets a moogle go over the edge of the course.
 * HOW: It turns over while it flies and goes when it comes down, or when the rider is more than
 *      512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072BF8D ff7 DropSlopeMoogle */
void DropSlopeMoogle(FallingBoarderActor *moogle)
{
    int nextY;
    int distance;
    int groundHere;

    distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
    if (distance > 512) {
        moogle->useFlags = 0;
    } else {
        moogle->model = 211;
        moogle->secondModel = 212;
        moogle->placeX += moogle->velocityX;
        moogle->placeZ += moogle->velocityZ;
        groundHere = GetWideSlopeHeight(moogle->placeZ);
        moogle->velocityY += 0x1000;
        nextY = moogle->placeY + moogle->velocityY;
        if (moogle->velocityY > 0 && nextY > groundHere - 0x40000) {
            moogle->useFlags = 0;
        } else {
            moogle->placeY = nextY;
            moogle->turnX += 0xffc0;
            moogle->hasMatrix = 0;
        }
    }
}

/* WHAT IT DOES: Lets a moogle on a snowboard wait until the rider comes near, and then race
 *      him.
 * HOW: Starts when he is 512 units away or less, with his speed.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C073 ff7 StartSlopeRacer */
void StartSlopeRacer(WaitingRacerActor *moogle)
{
    if (moogle->placeZ - (int)snowboard->riderZ > 0x200000) {
    } else {
        moogle->fadeFrames = 0;
        moogle->velocityZ = (int)snowboard->velocityZ;
        moogle->radius = 64;
        moogle->routine = (int)MoveSlopeRacer;
    }
}

/* WHAT IT DOES: Lets a moogle on a snowboard race the rider.
 * HOW: It gets slower while it is ahead of him and faster while it is behind. While he goes
 *      faster than 512, it falls back no farther than 128 units and gets ahead no farther than
 *      4096. It sways from side to side. Beyond its goal it leaves the race.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C0D0 ff7 MoveSlopeRacer */
void MoveSlopeRacer(BoarderActor *moogle)
{
    int riderPlace;
    int nextPlace;
    int theLag;

    if (moogle->hitFlags) {
        KnockOffSlopeBoarder(moogle);
    } else {
        riderPlace = (int)snowboard->riderZ;
        nextPlace = moogle->velocityZ + (moogle->placeZ > riderPlace ? -0x400 : 0x800);
        if (nextPlace < 0x4000) {
            nextPlace = 0x4000;
        }
        moogle->velocityZ = nextPlace;
        nextPlace = moogle->placeZ + moogle->velocityZ;
        theLag = riderPlace - nextPlace;
        if (snowboard->speed > 512) {
            if (theLag > 0x80000) {
                nextPlace = riderPlace - 0x80000;
                if (moogle->velocityZ < (int)snowboard->velocityZ) {
                    moogle->velocityZ = (int)snowboard->velocityZ;
                }
            } else if (theLag < -0x1000000) {
                nextPlace = riderPlace + 0x1000000;
            }
        }
        moogle->placeZ = nextPlace;
        moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
        moogle->swayAngle += 16;
        moogle->placeX += PsxCos(moogle->swayAngle) * 16;
        if (nextPlace > moogle->goalZ) {
            moogle->leaveFrames = 0;
            moogle->routine = (int)LeaveSlopeRace;
        }
    }
}

/* WHAT IT DOES: Lets the racing moogle on a snowboard spin and fall.
 * HOW: The turn grows by 8 in each frame. After 30 frames it is thrown up as if it had been
 *      hit.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C249 ff7 LeaveSlopeRace */
void LeaveSlopeRace(BoarderActor *moogle)
{
    if (moogle->hitFlags) {
        KnockOffSlopeBoarder(moogle);
    } else {
        moogle->swayAngle += 16;
        moogle->placeX += PsxCos(moogle->swayAngle) * 8;
        moogle->placeZ += moogle->velocityZ;
        moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
        moogle->turnSpeed += 8;
        moogle->turnY += moogle->turnSpeed;
        moogle->hasMatrix = 0;
        if (moogle->leaveFrames++ > 30) {
            moogle->radius = 0;
            moogle->velocityY = -0x20000;
            moogle->routine = (int)ThrowSlopeBoarder;
        }
    }
}

/* WHAT IT DOES: Lets a moogle on a sled wait at the side until the rider comes near, and sends
 *      it across the course.
 * HOW: Starts when the rider is 1792 units away or less. It goes forwards and to the side at
 *      half his speed, at least 8 units in a frame.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C349 ff7 StartSledCrosser */
void StartSledCrosser(WaitingSledCrosserActor *moogle)
{
    int pace;

    if (moogle->placeZ - (int)snowboard->riderZ > 0x700000) {
    } else {
        pace = (int)snowboard->velocityZ >> 1;
        if (pace < 0x8000) {
            pace = 0x8000;
        }
        moogle->velocityZ = pace;
        moogle->velocityX = moogle->goesLeft ? -pace : pace;
        moogle->fadeFrames = 0;
        moogle->radius = 64;
        moogle->routine = (int)MoveSledCrosser;
    }
}

/* WHAT IT DOES: Lets a moogle on a sled cross the course.
 * HOW: Moves it and keeps it on the ground. Near the other side it turns, and beyond the edge
 *      it goes over it. It is given back when the rider is more than 512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C3E9 ff7 MoveSledCrosser */
void MoveSledCrosser(SledMoogleActor *moogle)
{
    int distance;

    if (moogle->hitFlags) {
        KnockOffSledMoogle(moogle);
    } else {
        distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
        if (distance > 512) {
            moogle->useFlags = 0;
        } else {
            moogle->placeX += moogle->velocityX;
            moogle->placeZ += moogle->velocityZ;
            moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
            distance = moogle->placeX >> 12 & 0xfffff;
            if (moogle->swayAngle) {
                if (distance < 0xf0364) {
                    moogle->turnY += 128;
                    moogle->hasMatrix = 0;
                    moogle->velocityY = -0x10000;
                    if (distance < 0xefde6) {
                        moogle->routine = (int)DropSlopeMoogle;
                    }
                }
            } else if (distance > 0xf0364) {
                moogle->turnY -= 128;
                moogle->hasMatrix = 0;
                moogle->velocityY = -0x10000;
                if (distance > 0xf08e5) {
                    moogle->routine = (int)DropSlopeMoogle;
                }
            }
        }
    }
}

/* WHAT IT DOES: Knocks a moogle off its sled when the rider hits it.
 * HOW: Puts the empty sled into the course with four fifths of the moogle's speed. The moogle
 *      flies with three quarters of the rider's speed, and its cry is played. The new actor is
 *      used without a look whether one was free.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C51C ff7 KnockOffSledMoogle */
void KnockOffSledMoogle(SledMoogleActor *moogle)
{
    SlopeActor *sled;

    looseSledX = moogle->placeX;
    looseSledY = moogle->placeY;
    looseSledZ = moogle->placeZ;
    looseSledTurnX = moogle->turnX;
    looseSledTurnY = moogle->turnY;
    sled = AddSlopeActor(snowboard->pieceInCourse, (int)looseSledTemplate, 1);
    sled->velocityX = moogle->velocityX * 4 / 5;
    sled->velocityY = -0x22000;
    sled->velocityZ = moogle->velocityZ * 4 / 5;
    moogle->hitFlags = 0;
    moogle->velocityX = moogle->hitVelocityX * 3 / 4;
    moogle->velocityY = -0x20000;
    moogle->velocityZ = moogle->hitVelocityZ * 3 / 4;
    moogle->model = 201;
    moogle->secondModel = 208;
    moogle->radius = 0;
    moogle->routine = (int)ThrowSlopeMoogle;
    PlaySnowboardSound(3, 309, 0);
}

/* WHAT IT DOES: Lets a moogle fly until it sticks head down in the snow.
 * HOW: It turns over in the air. When it comes down, it stands in the rider's way and kicks its
 *      legs. The sound is louder the nearer the rider is. It is given back when the rider is
 *      more than 512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C634 ff7 ThrowSlopeMoogle */
void ThrowSlopeMoogle(ThrownMoogleActor *moogle)
{
    int nextY;
    int distance;
    int groundHere;

    distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
    if (distance > 512) {
        moogle->useFlags = 0;
    } else {
        moogle->placeX += moogle->velocityX;
        moogle->placeZ += moogle->velocityZ;
        groundHere = GetWideSlopeHeight(moogle->placeZ);
        moogle->velocityY += 0x1000;
        nextY = moogle->placeY + moogle->velocityY;
        if (moogle->velocityY > 0 && nextY > groundHere - 0x40000) {
            moogle->useFlags = 1;
            moogle->piece = GetWideSlopePiece(moogle->placeZ);
            moogle->model = 213;
            moogle->secondModel = 0;
            moogle->radius = 64;
            moogle->placeY = groundHere;
            moogle->turnX = 0xff56;
            moogle->turnY = 0;
            moogle->hasMatrix = 0;
            moogle->routine = (int)KickStuckSlopeMoogle;
            moogle->lowHeight = 64;
            moogle->height = 64;
            moogle->stepFastAbove = 10;
            moogle->stepFast = 10;
            distance = moogle->placeZ - (int)snowboard->riderZ >> 12;
            if (distance > 0 && distance < 0x1000) {
                PlaySnowboardSound(4, 427, 127 - (distance >> 5));
            }
        } else {
            moogle->placeY = nextY;
            if (moogle->rollFrames++ < 64) {
                moogle->turnX += -32;
                moogle->hasMatrix = 0;
            }
        }
    }
}

/* WHAT IT DOES: Lets the sled a moogle has lost fly on.
 * HOW: Moves it, lets it fall and turns it over. After 60 frames it blinks for 30 more and
 *      goes.
 * Entry: the sled.
 * Exit: nothing. */
/* @implements 0x0072C800 ff7 ThrowSlopeSled */
void ThrowSlopeSled(LooseSledActor *sled)
{
    if (sled->timer++ > 60 && sled->fadeFrames++ > 30) {
        sled->useFlags = 0;
    }
    sled->placeX += sled->velocityX;
    sled->velocityY += 0x1000;
    sled->placeY += sled->velocityY;
    sled->placeZ += sled->velocityZ;
    sled->turnX += 0xfe00;
    sled->hasMatrix = 0;
}

/* WHAT IT DOES: Lets a moogle on a sled wait until the rider comes near, and then race him.
 * HOW: Starts when he is 512 units away or less, with his speed.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C8BE ff7 StartSledRacer */
void StartSledRacer(WaitingSledRacerActor *moogle)
{
    if (moogle->placeZ - (int)snowboard->riderZ > 0x200000) {
    } else {
        moogle->fadeFrames = 0;
        moogle->velocityZ = (int)snowboard->velocityZ;
        moogle->radius = 64;
        moogle->routine = (int)MoveSledRacer;
    }
}

/* WHAT IT DOES: Lets a moogle on a sled race the rider.
 * HOW: It gets slower while it is ahead of him and faster while it is behind. While he goes
 *      faster than 512, it falls back no farther than 128 units and gets ahead no farther than
 *      4096. It sways from side to side, twice as far as one on a snowboard. Beyond its goal it
 *      leaves the race.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072C91B ff7 MoveSledRacer */
void MoveSledRacer(SledMoogleActor *moogle)
{
    int riderPlace;
    int nextPlace;
    int theLag;

    if (moogle->hitFlags) {
        KnockOffSledMoogle(moogle);
    } else {
        riderPlace = (int)snowboard->riderZ;
        nextPlace = moogle->velocityZ + (moogle->placeZ > riderPlace ? -0x400 : 0x800);
        if (nextPlace < 0x4000) {
            nextPlace = 0x4000;
        }
        moogle->velocityZ = nextPlace;
        nextPlace = moogle->placeZ + moogle->velocityZ;
        theLag = riderPlace - nextPlace;
        if (snowboard->speed > 512) {
            if (theLag > 0x80000) {
                nextPlace = riderPlace - 0x80000;
                if (moogle->velocityZ < (int)snowboard->velocityZ) {
                    moogle->velocityZ = (int)snowboard->velocityZ;
                }
            } else if (theLag < -0x1000000) {
                nextPlace = riderPlace + 0x1000000;
            }
        }
        moogle->placeZ = nextPlace;
        moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
        moogle->swayAngle += 32;
        moogle->placeX += PsxCos(moogle->swayAngle) * 32;
        if (nextPlace > moogle->goalZ) {
            moogle->leaveFrames = 0;
            moogle->routine = (int)LeaveSledRace;
        }
    }
}

/* WHAT IT DOES: Lets the racing moogle on a sled spin and fall.
 * HOW: The turn grows by 8 in each frame. After 30 frames it is thrown up and sticks in the
 *      snow. A hit in this time is handled as for a moogle on a snowboard, so that a snowboard
 *      is left behind.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072CA94 ff7 LeaveSledRace */
void LeaveSledRace(BoarderActor *moogle)
{
    if (moogle->hitFlags) {
        KnockOffSlopeBoarder(moogle);
    } else {
        moogle->swayAngle += 16;
        moogle->placeX += PsxCos(moogle->swayAngle) * 8;
        moogle->placeZ += moogle->velocityZ;
        moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
        moogle->turnSpeed += 8;
        moogle->turnY += moogle->turnSpeed;
        moogle->hasMatrix = 0;
        if (moogle->leaveFrames++ > 30) {
            moogle->radius = 0;
            moogle->velocityY = -0x20000;
            moogle->routine = (int)ThrowSlopeMoogle;
        }
    }
}

/* WHAT IT DOES: Breaks a snow dome into three pieces when the rider hits it, and lets out what
 *      is in it.
 * HOW: A fast hit plays a sound, makes two copies of the actor with the two speeds along the
 *      ground changed over, and puts the moogle of its contents into the course. It stops early
 *      when there is no room for a copy. The jump upwards of the copies is written to the first
 *      piece instead of to them. After a slow touch the dome only fades.
 * Entry: the dome.
 * Exit: the routine to call from now on is set. */
/* @implements 0x0072CB94 ff7 BreakSlopeDome */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void BreakSlopeDome(SnowDomeActor *dome)
{
    SlopeActor *secondPiece;

    if (!dome->hitFlags) {
        return;
    }
    if (dome->hitFlags & 2) {
        dome->radius = 0;
        PlaySnowboardSound(3, 240, 0);
        dome->radius = 0;
        dome->velocityX = -0x1260;
        dome->velocityY = -0x24000;
        dome->velocityZ = -0x1a40;
        dome->model++;
        dome->routine = (int)ThrowDomePiece;
        secondPiece = FindFreeSlopeActor();
        if (!secondPiece) {
            return;
        }
        *(Block144 *)secondPiece = *(Block144 *)dome;
        secondPiece->velocityX = -dome->velocityZ;
        dome->velocityY = -0x24800;
        secondPiece->velocityZ = dome->velocityX;
        secondPiece->model = dome->model + 1;
        secondPiece = FindFreeSlopeActor();
        if (!secondPiece) {
            return;
        }
        *(Block144 *)secondPiece = *(Block144 *)dome;
        secondPiece->velocityX = dome->velocityZ;
        dome->velocityY = -0x23800;
        secondPiece->velocityZ = -dome->velocityX;
        secondPiece->model = dome->model + 2;
        switch ((u32)dome->contents) {
        case 1:
            AddTableMoogle(dome);
            break;
        case 2:
            AddThrownDomeMoogle(dome);
            break;
        case 3:
            AddRunningDomeMoogle(dome, 0);
            break;
        case 4:
            AddRunningDomeMoogle(dome, 1);
        }
    } else {
        dome->routine = (int)FadeSlopeActor;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets a piece of a broken snow dome fly.
 * HOW: Moves it and lets it fall. After 40 frames it blinks for 30 more and goes.
 * Entry: the piece.
 * Exit: nothing. */
/* @implements 0x0072CD45 ff7 ThrowDomePiece */
void ThrowDomePiece(DomePieceActor *domePiece)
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

/* WHAT IT DOES: Puts a moogle that sits at a table into the course, where a snow dome has
 *      broken.
 * HOW: Fills one template four times: for the moogle, for the bubble above it, which is not
 *      seen yet, for the table and for the cup. The moogle keeps the actors of the three
 *      others.
 * Entry: the dome.
 * Exit: nothing. */
/* @implements 0x0072CDEA ff7 AddTableMoogle */
void AddTableMoogle(SnowDomeActor *dome)
{
    SlopeActor *thing;
    SlopeActor *theMoogle;

    tableSceneModel = 216;
    tableSceneSecondModel = 217;
    tableSceneX = dome->placeX;
    tableSceneY = dome->placeY;
    tableSceneZ = dome->placeZ;
    tableSceneFloor = tableSceneY + 0x600000;
    tableSceneRoutine = (int)SeatTableMoogle;
    theMoogle = AddSlopeActor(dome->piece, (int)&tableSceneModel, 1);
    tableSceneModel = 0;
    tableSceneSecondModel = 0;
    tableSceneRoutine = (int)BlinkAngerBubble;
    theMoogle->ownValueA = (int)AddSlopeActor(dome->piece, (int)&tableSceneModel, 1);
    tableSceneModel = 220;
    tableSceneSecondModel = 0;
    tableSceneX = dome->placeX;
    tableSceneY = dome->placeY - 0x22000;
    tableSceneZ = dome->placeZ - 0x80000;
    tableSceneRoutine = 0;
    thing = AddSlopeActor(dome->piece, (int)&tableSceneModel, 1);
    theMoogle->ownValueB = thing;
    thing->velocityY = -0x18000;
    tableSceneModel = 221;
    tableSceneSecondModel = 0;
    tableSceneRoutine = 0;
    thing = AddSlopeActor(dome->piece, (int)&tableSceneModel, 1);
    theMoogle->ownValueC = (int)thing;
    thing->velocityY = -0x1e000;
}

/* WHAT IT DOES: Lets the bubble above the angry moogle blink.
 * HOW: From frame 60 on it is shown for four frames and hidden for four.
 * Entry: the bubble.
 * Exit: nothing. */
/* @implements 0x0072CF55 ff7 BlinkAngerBubble */
void BlinkAngerBubble(AngerBubbleActor *bubble)
{
    int frame;

    if ((frame = bubble->timer++) > 60) {
        bubble->model = frame & 4 ? 222 : 0;
    }
}

/* WHAT IT DOES: Lets the moogle sit at its table for a while and then throw the table at the
 *      rider.
 * HOW: After 120 frames it stands up. The table is given a sixteenth of the way to the rider as
 *      its speed and makes him fall when it hits him. The cup is thrown to a side that is
 *      picked by chance.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072CFA1 ff7 SeatTableMoogle */
void SeatTableMoogle(SittingMoogleActor *moogle)
{
    ThrownTableActor *thrown;

    if (moogle->timer++ > 120) {
        moogle->timer = 0;
        moogle->model = 218;
        moogle->secondModel = 219;
        moogle->routine = (int)AngerTableMoogle;
        moogle->radius = 64;
        moogle->height = 128;
        thrown = moogle->table;
        thrown->routine = (int)ThrowMoogleTable;
        thrown->radius = 192;
        thrown->height = 64;
        thrown->stepFastAbove = 12;
        thrown->stepFast = 12;
        thrown->stepSlowAbove = 12;
        thrown->stepSlow = 12;
        thrown->velocityX = (int)snowboard->riderX - thrown->placeX >> 4;
        thrown->velocityZ = (int)snowboard->riderZ - thrown->placeZ >> 4;
        thrown = moogle->cup;
        thrown->routine = (int)ThrowMoogleCup;
        thrown->velocityX = (16 - (rand() & 0x1f)) * 0x800;
    }
}

/* WHAT IT DOES: Lets the angry moogle stand and sit down again.
 * HOW: It sits down after 60 frames. A fast hit sends it flying and takes the bubble away;
 *      after a slow touch it goes away.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072D0B8 ff7 AngerTableMoogle */
void AngerTableMoogle(AngryMoogleActor *moogle)
{
    u8 *bubble;

    if (moogle->hitFlags) {
        if (moogle->hitFlags & 2) {
            moogle->hitFlags = 0;
            moogle->radius = 0;
            moogle->velocityX = moogle->hitVelocityX;
            moogle->velocityY = -0x20000;
            moogle->velocityZ = moogle->hitVelocityZ;
            moogle->model = 202;
            moogle->secondModel = 208;
            bubble = moogle->bubble;
            *bubble = 0;
            moogle->routine = (int)ThrowSlopeMoogle;
            PlaySnowboardSound(3, 309, 0);
        } else {
            moogle->timer = 0;
            moogle->routine = (int)FadeTableMoogle;
        }
    } else if (moogle->timer++ == 60) {
        moogle->model = 216;
        moogle->secondModel = 217;
    }
}

/* WHAT IT DOES: Lets the angry moogle and its bubble go.
 * HOW: Waits 60 frames, lets both blink for 30 more and gives them back.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072D1A3 ff7 FadeTableMoogle */
void FadeTableMoogle(LeavingMoogleActor *moogle)
{
    BubbleFadeActor *bubble;

    if (moogle->timer++ > 60) {
        bubble = moogle->bubble;
        if (moogle->fadeFrames++ > 30) {
            moogle->useFlags = 0;
            bubble->useFlags = 0;
        } else {
            bubble->fadeFrames = moogle->fadeFrames;
        }
    }
}

/* WHAT IT DOES: Lets the table fly toward the rider.
 * HOW: Moves it, lets it fall and turns it over for 21 frames. On the ground, or when it has
 *      hit him, it is no longer in his way.
 * Entry: the table.
 * Exit: nothing. */
/* @implements 0x0072D226 ff7 ThrowMoogleTable */
void ThrowMoogleTable(FlyingTableActor *table)
{
    int nextY;
    int ground;

    table->placeX += table->velocityX;
    table->placeZ += table->velocityZ;
    table->velocityY += 0x1000;
    nextY = table->placeY + table->velocityY;
    ground = GetWideSlopeHeight(table->placeZ);
    if (nextY > ground) {
        nextY = ground;
        table->radius = 0;
        table->routine = (int)FadeSlopeActor;
    }
    table->placeY = nextY;
    if (table->rollFrames++ < 21) {
        table->turnX += 96;
        table->hasMatrix = 0;
    }
    if (table->hitFlags) {
        table->radius = 0;
        table->hitFlags = 0;
        PlaySnowboardSound(3, 240, 0);
    }
}

/* WHAT IT DOES: Lets the cup fly.
 * HOW: Moves it 4 units back in each frame and lets it fall until it lies on the ground.
 * Entry: the cup.
 * Exit: nothing. */
/* @implements 0x0072D31F ff7 ThrowMoogleCup */
void ThrowMoogleCup(FlyingCupActor *cup)
{
    int nextY;
    int ground;

    cup->placeX += cup->velocityX;
    cup->placeZ -= 0x4000;
    cup->velocityY += 0x1000;
    nextY = cup->placeY + cup->velocityY;
    ground = GetWideSlopeHeight(cup->placeZ) + 32;
    if (nextY > ground) {
        nextY = ground;
        cup->routine = (int)FadeSlopeActor;
    }
    cup->placeY = nextY;
}

/* WHAT IT DOES: Lets a moogle fly out of a snow dome that has broken.
 * HOW: Gives it the place and the speed of the first piece of the dome.
 * Entry: the dome.
 * Exit: nothing. */
/* @implements 0x0072D3A4 ff7 AddThrownDomeMoogle */
void AddThrownDomeMoogle(SnowDomeActor *dome)
{
    SlopeActor *moogle;

    *(Block16 *)domeMoogleX = *(Block16 *)((char *)dome + 38);
    moogle = AddSlopeActor(snowboard->pieceInCourse, (int)domeMoogleTemplate, 1);
    *(Block16 *)((char *)moogle + 106) = *(Block16 *)((char *)dome + 106);
}

/* WHAT IT DOES: Lets a moogle fly out of a snow dome that will run away in a curve.
 * HOW: Gives it the place and the speed of the first piece of the dome and the side to which it
 *      will turn.
 * Entry: the dome; 1 for the one side, 0 for the other.
 * Exit: nothing. */
/* @implements 0x0072D416 ff7 AddRunningDomeMoogle */
void AddRunningDomeMoogle(SnowDomeActor *dome, int side)
{
    SlopeActor *moogle;

    runningMoogleTurn = side ? 32 : -32;
    *(Block16 *)runningMoogleX = *(Block16 *)((char *)dome + 38);
    moogle = AddSlopeActor(snowboard->pieceInCourse, (int)runningMoogleTemplate, 1);
    *(Block16 *)((char *)moogle + 106) = *(Block16 *)((char *)dome + 106);
}

/* WHAT IT DOES: Lets a moogle that was thrown out of a snow dome come down on its feet.
 * HOW: It turns over in the air. On the ground it stands up in the rider's way and begins to
 *      run. It is given back when the rider is more than 512 units past it.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072D499 ff7 LandDomeMoogle */
void LandDomeMoogle(DomeMoogleActor *moogle)
{
    int nextY;
    int distance;
    int groundHere;

    distance = (int)snowboard->riderZ - moogle->placeZ >> 12;
    if (distance > 512) {
        moogle->useFlags = 0;
    } else {
        moogle->placeX += moogle->velocityX;
        moogle->placeZ += moogle->velocityZ;
        groundHere = GetWideSlopeHeight(moogle->placeZ);
        moogle->velocityY += 0x1000;
        nextY = moogle->placeY + moogle->velocityY;
        if (moogle->velocityY > 0 && nextY > groundHere - 0x40000) {
            moogle->useFlags = 1;
            moogle->model = 219;
            moogle->secondModel = 218;
            moogle->radius = 64;
            moogle->placeY = groundHere;
            moogle->turnX = 0;
            moogle->turnY = 0;
            moogle->hasMatrix = 0;
            moogle->lowHeight = 64;
            moogle->height = 64;
            moogle->stepFastAbove = 10;
            moogle->stepFast = 10;
            moogle->rollFrames = 0;
            moogle->timer = 0;
            moogle->routine = (int)RunSlopeMoogle;
            PlaySnowboardSound(3, 56, 0);
        } else {
            moogle->placeY = nextY;
            if (moogle->rollFrames++ < 64) {
                moogle->turnX += -64;
                moogle->hasMatrix = 0;
            }
        }
    }
}

/* WHAT IT DOES: Lets a moogle run away in a curve.
 * HOW: After 15 frames it runs 12 units in each frame and turns a little. At the edge of the
 *      course it falls over; the models for that are set but written over at once by those for
 *      running. A fast hit sends it flying, a slow touch lets it fade.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072D62B ff7 RunSlopeMoogle */
void RunSlopeMoogle(RunningMoogleActor *moogle)
{
    int turn;
    ScreenSpriteRequest *scratch;

    scratch = (ScreenSpriteRequest *)GetScratchpad(0);
    if (moogle->hitFlags) {
        if (moogle->hitFlags & 2) {
            moogle->hitFlags = 0;
            moogle->radius = 0;
            moogle->velocityX = moogle->hitVelocityX;
            moogle->velocityY = -0x20000;
            moogle->velocityZ = moogle->hitVelocityZ;
            moogle->model = 202;
            moogle->secondModel = 208;
            moogle->routine = (int)ThrowSlopeMoogle;
            PlaySnowboardSound(3, 309, 0);
        } else {
            moogle->timer = 0;
            moogle->routine = (int)FadeSlopeActor;
        }
    } else if (moogle->isAtEdge) {
        if (moogle->turnX != 0x400) {
            moogle->turnX += 128;
            moogle->hasMatrix = 0;
        }
    } else if (moogle->timer++ < 15) {
    } else {
        moogle->turnY += moogle->turnStep;
        turn = moogle->turnY;
        moogle->turnY = turn;
        moogle->hasMatrix = 0;
        MakeUprightTurn((PsxTurnMatrix *)((int)scratch + 68), turn);
        scratch->vectorX = 0;
        scratch->vectorZ = 0xf400;
        PsxTurnShortToLong((PsxTurnMatrix *)((int)scratch + 68), (PsxShortVector *)((int)scratch + 98), (int)scratch + 86);
        moogle->placeX += scratch->turnedX * 16;
        moogle->placeZ += scratch->turnedZ * 16;
        moogle->placeY = GetWideSlopeHeight(moogle->placeZ);
        turn = moogle->placeX;
        turn = turn >> 12 & 0xfffff;
        if (turn > 0xf0900 || turn < 0xefda0) {
            moogle->isAtEdge = 1;
            moogle->model = 227;
            moogle->secondModel = 228;
        }
        moogle->model = 201;
        moogle->secondModel = GetRunningMoogleModel(moogle->timer >> 1);
    }
}

/* WHAT IT DOES: Writes the matrix of a turn about the upright axis.
 * HOW: Calls PsxMakeTurnY with the values the other way round.
 * Entry: the matrix; the angle, 4096 to a circle.
 * Exit: nothing. */
/* @implements 0x0072D86F ff7 MakeUprightTurn */
void MakeUprightTurn(PsxTurnMatrix *matrix, s16 angle)
{
    PsxMakeTurnY(angle, matrix);
}

/* WHAT IT DOES: Gives the model of a running moogle's body for a step.
 * HOW: Six models follow each other.
 * Entry: the step.
 * Exit: returns the number of the model. */
/* @implements 0x0072D885 ff7 GetRunningMoogleModel */
s16 GetRunningMoogleModel(int runStep)
{
    return runningMoogleModels[runStep % 6];
}

/* WHAT IT DOES: Lets a snowball with a moogle on it roll to and fro.
 * HOW: The step follows a cosine along the direction of the ball, and the ball turns with it.
 *      The moogle runs on top. A fast hit sends the two flying to the two sides of the rider's
 *      way; the piece is noted, so that the balloons near it fly off. After a slow touch both
 *      go after 60 frames.
 * Entry: the snowball.
 * Exit: nothing. */
/* @implements 0x0072D89D ff7 RollSlopeSnowball */
void RollSlopeSnowball(RollingBallActor *ball)
{
    int thisShift;
    BallMoogleActor *moogle;
    ScreenSpriteRequest *work;

    work = (ScreenSpriteRequest *)GetScratchpad(0);
    moogle = ball->moogle;
    if (ball->isBrushed) {
        if (ball->frame++ > 60 && (ball->fadeFrames++, moogle->fadeFrames++, ball->fadeFrames > 30)) {
            ball->useFlags = 0;
            moogle->useFlags = 0;
            return;
        }
    } else if (ball->hitFlags) {
        slopeHitPiece = ball->piece;
        if (ball->hitFlags & 2) {
            ball->radius = 0;
            work->vectorX = ball->hitVelocityX >> 12;
            work->vectorZ = ball->hitVelocityZ >> 12;
            MakeUprightTurn((PsxTurnMatrix *)((int)work + 68), 256);
            PsxTurnShortToLong((PsxTurnMatrix *)((int)work + 68), (PsxShortVector *)((int)work + 98), (int)work + 86);
            ball->velocityX = work->turnedX << 12;
            ball->velocityY = -0x28000;
            ball->velocityZ = work->turnedZ << 12;
            ball->routine = (int)ThrowSlopeSnowball;
            MakeUprightTurn((PsxTurnMatrix *)((int)work + 68), 0xf00);
            PsxTurnShortToLong((PsxTurnMatrix *)((int)work + 68), (PsxShortVector *)((int)work + 98), (int)work + 86);
            moogle->velocityX = work->turnedX << 12;
            moogle->velocityY = -0x28000;
            moogle->velocityZ = work->turnedZ << 12;
            moogle->routine = (int)ThrowSlopeSnowball;
            moogle->model = 202;
            moogle->secondModel = 208;
            PlaySnowboardSound(3, 309, 0);
        } else {
            ball->isBrushed = 1;
        }
    }
    work->vectorX = 0;
    work->vectorY = 0;
    thisShift = ball->angleShift;
    work->vectorZ = PsxCos(ball->frame++ << thisShift);
    ball->turnZ = PsxSin(ball->frame << thisShift);
    ball->hasMatrix = 0;
    MakeUprightTurn((PsxTurnMatrix *)((int)work + 68), ball->turnY + 0x400);
    PsxTurnShortToShort((PsxTurnMatrix *)((int)work + 68), (PsxShortVector *)((int)work + 98), (int)work + 98);
    thisShift = ball->pathShift;
    ball->placeX += work->vectorX << thisShift;
    moogle->placeX = ball->placeX;
    ball->placeZ += work->vectorZ << thisShift;
    moogle->placeZ = ball->placeZ;
    moogle->secondModel = GetRunningMoogleModel(moogle->frame++ >> 2);
}

/* WHAT IT DOES: Lets the snowball or the moogle on it fly off.
 * HOW: Moves it, lets it fall and turns it over. After 60 frames it blinks for 30 more and
 *      goes.
 * Entry: the snowball or the moogle.
 * Exit: nothing. */
/* @implements 0x0072DBE7 ff7 ThrowSlopeSnowball */
void ThrowSlopeSnowball(ThrownBallActor *actor)
{
    if (actor->timer++ > 60 && actor->fadeFrames++ > 30) {
        actor->useFlags = 0;
    } else {
        actor->piece = snowboard->pieceInCourse;
        actor->placeX += actor->velocityX;
        actor->velocityY += 0x1000;
        actor->placeY += actor->velocityY;
        actor->placeZ += actor->velocityZ;
        actor->turnX += 128;
        actor->hasMatrix = 0;
    }
}

/* WHAT IT DOES: Lets the moogle with the arrow stand and then hop.
 * HOW: After 15 frames it jumps up. A fast hit sends it flying, a slow touch lets it fade.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072DCBB ff7 UpdateSignMoogle */
void UpdateSignMoogle(SignMoogleActor *moogle)
{
    if (moogle->hitFlags) {
        if (moogle->hitFlags & 2) {
            KnockSignMoogle(moogle);
            return;
        }
        moogle->routine = (int)FadeSlopeActor;
    }
    if (moogle->timer++ > 15) {
        moogle->velocityY = -0x10000;
        moogle->routine = (int)HopSignMoogle;
    }
}

/* WHAT IT DOES: Lets the moogle with the arrow hop.
 * HOW: It rises and falls until it is back on the ground, with another body in the air. A fast
 *      hit sends it flying.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072DD2E ff7 HopSignMoogle */
void HopSignMoogle(SignMoogleActor *moogle)
{
    if (moogle->hitFlags & 2) {
        KnockSignMoogle(moogle);
    } else {
        moogle->velocityY += 0x1000;
        moogle->placeY += moogle->velocityY;
        if (moogle->placeY > moogle->floorY) {
            moogle->timer = 0;
            moogle->placeY = moogle->floorY;
            moogle->secondModel = 229;
            moogle->routine = (int)UpdateSignMoogle;
        } else {
            moogle->secondModel = 208;
        }
    }
}

/* WHAT IT DOES: Sends the moogle with the arrow flying when the rider hits it.
 * HOW: Gives it the speed of the rider and a jump upwards, and plays its cry. It is kept when
 *      he has passed.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072DDB8 ff7 KnockSignMoogle */
void KnockSignMoogle(SignMoogleActor *moogle)
{
    moogle->useFlags = 2;
    moogle->timer = 0;
    moogle->radius = 0;
    moogle->velocityX = moogle->hitVelocityX;
    moogle->velocityY = -0x20000;
    moogle->velocityZ = moogle->hitVelocityZ;
    moogle->routine = (int)ThrowSignMoogle;
    PlaySnowboardSound(3, 309, 0);
}

/* WHAT IT DOES: Lets the moogle with the arrow fly off.
 * HOW: Moves it, lets it fall and turns it over. After 60 frames it blinks for 30 more and
 *      goes.
 * Entry: the moogle.
 * Exit: nothing. */
/* @implements 0x0072DE18 ff7 ThrowSignMoogle */
void ThrowSignMoogle(ThrownSignMoogleActor *moogle)
{
    if (moogle->timer++ > 60 && moogle->fadeFrames++ > 30) {
        moogle->useFlags = 0;
    } else {
        moogle->placeX += moogle->velocityX;
        moogle->velocityY += 0x1000;
        moogle->placeY += moogle->velocityY;
        moogle->placeZ += moogle->velocityZ;
        moogle->turnX += 128;
        moogle->hasMatrix = 0;
    }
}

/* WHAT IT DOES: Lets a balloon float and gives the rider what it is worth when he catches it.
 * HOW: A caught balloon plays a sound and goes. Kind 3 begins the ride against the clock, kind
 *      4 gives the boost, the others give 1, 3 or 5 points. Else it takes the next of its four
 *      models every eighth frame and moves up and down. When something was hit on its piece or
 *      on the next one, it flies away.
 * Entry: the balloon.
 * Exit: nothing. */
/* @implements 0x0072DED8 ff7 UpdateSlopeBalloon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void UpdateSlopeBalloon(BalloonActor *balloon)
{
    int frame;

    if (balloon->hitFlags) {
        balloon->useFlags = 0;
        PlaySnowboardSound(3, 249, 0);
        switch (balloon->kind) {
        case 3:
            ShowTimeAttackTitle(0, 0);
            snowboard->isTimeAttack = 1;
            break;
        case 4:
            ShowBoostTitle(0, 0);
            snowboard->hasBoost = 1;
            break;
        default:
            snowboard->balloonPoints += slopeBalloonPoints[balloon->kind];
        }
    } else {
        frame = balloon->frame;
        balloon->frame++;
        balloon->model = (frame >> 3 & 3) + 184;
        balloon->drawValue = balloon->drawValue & 0xf | (frame >> 3 & 3) * 16;
        balloon->placeY += PsxSin(frame * 32) * 2;
        if (slopeHitPiece && abs(slopeHitPiece - balloon->piece) <= 1) {
            balloon->routine = (int)ReleaseSlopeBalloon;
            slopeHitPiece = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Lets a balloon fly away.
 * HOW: It rises faster and faster. After 60 frames it blinks for 30 more and goes.
 * Entry: the balloon.
 * Exit: nothing. */
/* @implements 0x0072E02D ff7 ReleaseSlopeBalloon */
void ReleaseSlopeBalloon(LeavingBalloonActor *balloon)
{
    int frame;

    if (balloon->leaveFrames++ > 60 && balloon->fadeFrames++ > 30) {
        balloon->useFlags = 0;
    } else {
        frame = balloon->frame;
        balloon->frame++;
        balloon->model = (frame >> 3 & 3) + 184;
        balloon->drawValue = balloon->drawValue & 0xf | (frame >> 3 & 3) * 16;
        balloon->placeY += balloon->velocityY;
        balloon->velocityY -= 0x800;
    }
}

/* WHAT IT DOES: Shows the title of the ride against the clock.
 * HOW: Adds an actor without a model that draws the title. It is kept when the rider has
 *      passed.
 * Entry: the piece; the second value is not used.
 * Exit: nothing. */
/* @implements 0x0072E108 ff7 ShowTimeAttackTitle */
void ShowTimeAttackTitle(s16 piece, int notUsed)
{
    slopeTitleRoutine = (int)UpdateTimeAttackTitle;
    AddSlopeActor(piece, (int)slopeTitleTemplate, 2);
}

/* WHAT IT DOES: Draws the title of the ride against the clock for 60 frames.
 * HOW: Calls DrawTimeAttackTitle and gives the actor back at the end.
 * Entry: the title.
 * Exit: nothing. */
/* @implements 0x0072E12B ff7 UpdateTimeAttackTitle */
void UpdateTimeAttackTitle(TimeAttackTitleActor *title)
{
    ((Object *)snowboardPanel)->DrawTimeAttackTitle();
    if (title->timer++ > 60) {
        title->useFlags = 0;
    }
}

/* WHAT IT DOES: Shows the title of the boost.
 * HOW: Adds an actor without a model that draws the title. It is kept when the rider has
 *      passed.
 * Entry: the piece; the second value is not used.
 * Exit: nothing. */
/* @implements 0x0072E168 ff7 ShowBoostTitle */
void ShowBoostTitle(s16 piece, int notUsed)
{
    slopeTitleRoutine = (int)UpdateBoostTitle;
    AddSlopeActor(piece, (int)slopeTitleTemplate, 2);
}

/* WHAT IT DOES: Draws the title of the boost for 60 frames.
 * HOW: Calls DrawBoostTitle and gives the actor back at the end.
 * Entry: the title.
 * Exit: nothing. */
/* @implements 0x0072E18B ff7 UpdateBoostTitle */
void UpdateBoostTitle(BoostTitleActor *title)
{
    ((Object *)snowboardPanel)->DrawBoostTitle();
    if (title->timer++ > 60) {
        title->useFlags = 0;
    }
}

/* WHAT IT DOES: Lets a tree of the first course stand until the rider hits it.
 * HOW: A fast hit makes it fall with a sound, a slow touch lets it fade.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0072E1C8 ff7 UpdateCourse1Tree */
void UpdateCourse1Tree(SlopeTreeActor *tree)
{
    if (tree->hitFlags) {
        if (tree->hitFlags & 2) {
            tree->radius = 0;
            tree->routine = (int)FellCourse1Tree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            tree->routine = (int)FadeSlopeActor;
        }
    }
}

/* WHAT IT DOES: Lets a tree of the first course fall.
 * HOW: It turns faster and faster to minus 1152 of 4096 steps of a circle, and then fades.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0072E218 ff7 FellCourse1Tree */
void FellCourse1Tree(FallingTreeActor *tree)
{
    tree->turnX -= PsxSin(tree->fallFrames++ >> 1) >> 2;
    tree->hasMatrix = 0;
    if (tree->turnX < -0x480) {
        tree->routine = (int)FadeSlopeActor;
    }
}

/* WHAT IT DOES: Lets a tree of the second course stand until the rider hits it.
 * HOW: A fast hit makes it fall with a sound, a slow touch lets it fade.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0072E288 ff7 UpdateCourse2Tree */
void UpdateCourse2Tree(LeaningTreeActor *tree)
{
    if (tree->hitFlags) {
        if (tree->hitFlags & 2) {
            tree->radius = 0;
            tree->routine = (int)FellCourse2Tree;
            PlaySnowboardSound(1, 268, 127);
        } else {
            tree->routine = (int)FadeSlopeActor;
        }
    }
}

/* WHAT IT DOES: Lets a tree of the second course fall.
 * HOW: It turns faster and faster to 1152 of 4096 steps of a circle, the other way than one of
 *      the first course, and then fades.
 * Entry: the tree.
 * Exit: nothing. */
/* @implements 0x0072E2D8 ff7 FellCourse2Tree */
void FellCourse2Tree(ToppledTreeActor *tree)
{
    tree->turnX += PsxSin(tree->fallFrames++ >> 1) >> 2;
    tree->hasMatrix = 0;
    if (tree->turnX > 0x480) {
        tree->routine = (int)FadeSlopeActor;
    }
}

/* WHAT IT DOES: Lets a rock stand until the rider hits it.
 * HOW: A fast hit plays a sound and takes it out of his way. Then it fades.
 * Entry: the rock.
 * Exit: nothing. */
/* @implements 0x0072E348 ff7 UpdateSlopeRock */
void UpdateSlopeRock(RockActor *rock)
{
    if (rock->hitFlags) {
        if (rock->hitFlags & 2) {
            rock->radius = 0;
            PlaySnowboardSound(2, 268, 0);
        }
        rock->routine = (int)FadeSlopeActor;
    }
}

/* WHAT IT DOES: Lets a cactus stand until the rider hits it.
 * HOW: A fast hit makes it fall, to the side that goes with the angle of the course there; a
 *      slow touch lets it fade.
 * Entry: the cactus.
 * Exit: nothing. */
/* @implements 0x0072E38C ff7 UpdateSlopeCactus */
void UpdateSlopeCactus(CactusActor *cactus)
{
    if (cactus->hitFlags) {
        if (cactus->hitFlags & 2) {
            cactus->radius = 0;
            PlaySnowboardSound(2, 268, 0);
            cactus->routine = snowboard->pathAngle & 0x800 ? (int)FellCactusBack : (int)FellCactusOn;
        } else {
            cactus->routine = (int)FadeSlopeActor;
        }
    }
}

/* WHAT IT DOES: Lets a cactus fall toward negative angles.
 * HOW: The turn grows by 8 in each frame. At minus 1280 it lies and fades.
 * Entry: the cactus.
 * Exit: nothing. */
/* @implements 0x0072E404 ff7 FellCactusBack */
void FellCactusBack(CactusFallingBackActor *cactus)
{
    cactus->fallSpeed += 8;
    cactus->turnX -= cactus->fallSpeed;
    cactus->hasMatrix = 0;
    if (cactus->turnX < -0x500) {
        cactus->fallSpeed = 0;
        cactus->routine = (int)FadeSlopeActor;
    }
}

/* WHAT IT DOES: Lets a cactus fall toward positive angles.
 * HOW: The turn grows by 8 in each frame. At 1280 it lies and fades.
 * Entry: the cactus.
 * Exit: nothing. */
/* @implements 0x0072E466 ff7 FellCactusOn */
void FellCactusOn(CactusFallingOnActor *cactus)
{
    cactus->fallSpeed += 8;
    cactus->turnX += cactus->fallSpeed;
    cactus->hasMatrix = 0;
    if (cactus->turnX > 0x500) {
        cactus->fallSpeed = 0;
        cactus->routine = (int)FadeSlopeActor;
    }
}

/* WHAT IT DOES: Lets a dark cube fly in a circle.
 * HOW: The circle has a radius of 448 units, and the cube rises and sinks by 64 twice in each
 *      round.
 * Entry: the cube.
 * Exit: nothing. */
/* @implements 0x0072E4C8 ff7 MoveCirclingCube */
void MoveCirclingCube(CubeActor *cube)
{
    int angle;

    if (CheckSlopeCubeHit(cube)) {
    } else {
        angle = cube->frame * 32 + cube->startAngle;
        cube->placeX = cube->centreX + PsxSin(angle) * 448;
        cube->placeZ = cube->centreZ + PsxCos(angle) * 448;
        cube->placeY = 0;
        cube->turnY += 32;
        cube->hasMatrix = 0;
        angle = cube->frame * 64 + cube->startAngle;
        cube->placeY = cube->centreY + PsxSin(angle) * 64;
        cube->frame++;
    }
}

/* WHAT IT DOES: Looks whether the rider has hit a dark cube.
 * HOW: A fast hit sends it up with his speed. After a slow touch it goes after 60 frames and 30
 *      of blinking.
 * Entry: the cube.
 * Exit: returns 1 when it must not be moved any more. */
/* @implements 0x0072E5B7 ff7 CheckSlopeCubeHit */
int CheckSlopeCubeHit(CubeActor *cube)
{
    if (cube->hitFrames) {
        if (cube->hitFrames++ > 60 && cube->fadeFrames++ > 30) {
            cube->useFlags = 0;
            return 1;
        }
    } else if (cube->hitFlags) {
        if (cube->hitFlags & 2) {
            cube->hitFrames = 0;
            cube->radius = 0;
            cube->velocityX = cube->hitVelocityX;
            cube->velocityZ = cube->hitVelocityZ;
            cube->routine = (int)RaiseSlopeCube;
            PlaySnowboardSound(2, 268, 0);
            return 1;
        }
        cube->hitFrames = 1;
    }
    return 0;
}

/* WHAT IT DOES: Lets a dark cube that was hit fly up.
 * HOW: Moves it with the speed of the rider, up and round faster and faster, and lets it fade.
 * Entry: the cube.
 * Exit: nothing. */
/* @implements 0x0072E6A4 ff7 RaiseSlopeCube */
void RaiseSlopeCube(RisingCubeActor *cube)
{
    FadeSlopeActor(cube);
    cube->placeX += cube->velocityX;
    cube->placeZ += cube->velocityZ;
    cube->velocityY -= 0xc00;
    cube->placeY += cube->velocityY;
    cube->turnY += cube->turnStep;
    cube->hasMatrix = 0;
    cube->turnStep += cube->turnStep < 0 ? -4 : 4;
}

/* WHAT IT DOES: Lets a dark cube float up and down at its place.
 * HOW: The height follows a sine of 32 units, and it turns in each frame.
 * Entry: the cube.
 * Exit: nothing. */
/* @implements 0x0072E73C ff7 MoveFloatingCube */
void MoveFloatingCube(CubeActor *cube)
{
    int angle;

    if (CheckSlopeCubeHit(cube)) {
    } else {
        angle = cube->frame * 32 + cube->startAngle;
        cube->frame++;
        cube->placeY = cube->centreY + PsxSin(angle) * 32;
        cube->turnY += cube->turnStep;
        cube->hasMatrix = 0;
    }
}

/* WHAT IT DOES: Puts the balloon for the ride against the clock on piece 3, before the courses
 *      part.
 * HOW: Only when the best score of the third course is 70 or more.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072E7C5 ff7 PlaceSlopeTimeAttackBalloon */
void PlaceSlopeTimeAttackBalloon(s16 piece, int isNew)
{
    if (isNew && snowboard->bestScoreThird >= 70) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)slopeTimeAttackBalloon);
    }
}

/* WHAT IT DOES: Puts a balloon on a piece of the course.
 * HOW: Its kind also picks its colour, and it hangs 128 units above the point given. In a ride
 *      against the clock only the balloon with the boost is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x0072E7F1 ff7 PlaceSlopeBalloon */
void PlaceSlopeBalloon(s16 piece, SlopeActorRow *row)
{
    if (row->kind != 4 && snowboard->isTimeAttack) {
    } else {
        slopeBalloonKind = row->kind;
        slopeBalloonColour = row->kind;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)slopeBalloonTemplate, row);
        slopeBalloonY -= 0x80000;
        AddSlopeActor(piece, (int)slopeBalloonTemplate, 1);
    }
}

/* WHAT IT DOES: Writes turn and place of a thing into its template.
 * HOW: Adds the place of the piece to that of the row and multiplies by 4096.
 * Entry: the piece; the template; the row.
 * Exit: nothing. */
/* @implements 0x0072E86B ff7 SetSlopeActorPlace */
void SetSlopeActorPlace(s16 piece, SlopeActorTemplate *templateArg, SlopeActorRow *row)
{
    SlopePiecePlace *piecePlace;

    piecePlace = (SlopePiecePlace *)(snowboard->piecePlaces + piece * 12);
    templateArg->turnY = row->turnY;
    templateArg->placeX = row->x + piecePlace->x << 12;
    templateArg->placeY = row->y + piecePlace->y << 12;
    templateArg->placeZ = row->z + piecePlace->z << 12;
}

/* WHAT IT DOES: Puts the banner of the beginner course on piece 12 and starts the race of
 *      course 1 there.
 * HOW: When the piece is reached for the first time, the things are placed. In a ride against
 *      the clock whose best time is below 0x1050000, a balloon with the boost is added. When
 *      the rider is on the piece and no race is on, the number of the course is set and the
 *      race begins.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072E8D9 ff7 PlaceCourse1Start */
void PlaceCourse1Start(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course1Piece12Banner);
        if (snowboard->isTimeAttack && (snowboard->bestTimeFirst && snowboard->bestTimeFirst < 0x1050000)) {
            PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece12BoostBalloon);
        }
    }
    if (!snowboard->isRacing && snowboard->pieceInCourse == *(int *)&piece) {
        snowboard->courseNumber = 1;
        snowboard->isRacing = 1;
    }
}

/* WHAT IT DOES: Puts a banner across the course.
 * HOW: The row names its two models, the cloth and what holds it.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072E968 ff7 PlaceSlopeBanner */
void PlaceSlopeBanner(s16 piece, char *row)
{
    slopeBannerModel = *(s16 *)(row + 8);
    slopeBannerSecondModel = *(s16 *)(row + 10);
    SetSlopeActorPlace(piece, (SlopeActorTemplate *)&slopeBannerModel, (SlopeActorRow *)row);
    AddSlopeActor(piece, (int)&slopeBannerModel, 1);
}

/* WHAT IT DOES: Puts a balloon worth three points on piece 18 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072E9B2 ff7 PlaceCourse1Piece18Balloon */
void PlaceCourse1Piece18Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece18Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 22 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072E9CF ff7 PlaceCourse1Piece22Balloon */
void PlaceCourse1Piece22Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece22Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 29 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072E9EC ff7 PlaceCourse1Piece29Balloon */
void PlaceCourse1Piece29Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece29Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 35 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA09 ff7 PlaceCourse1Piece35Balloon */
void PlaceCourse1Piece35Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece35Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 40 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA26 ff7 PlaceCourse1Piece40Balloon */
void PlaceCourse1Piece40Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece40Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 48 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA43 ff7 PlaceCourse1Piece48Balloon */
void PlaceCourse1Piece48Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece48Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 53 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA60 ff7 PlaceCourse1Piece53Balloon */
void PlaceCourse1Piece53Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece53Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 56 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA7D ff7 PlaceCourse1Piece56Balloon */
void PlaceCourse1Piece56Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece56Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 59 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EA9A ff7 PlaceCourse1Piece59Balloon */
void PlaceCourse1Piece59Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece59Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 66 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EAB7 ff7 PlaceCourse1Piece66Balloon */
void PlaceCourse1Piece66Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece66Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 70 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EAD4 ff7 PlaceCourse1Piece70Balloon */
void PlaceCourse1Piece70Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece70Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 76 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EAF1 ff7 PlaceCourse1Piece76Balloon */
void PlaceCourse1Piece76Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece76Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 82 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EB0E ff7 PlaceCourse1Piece82Balloon */
void PlaceCourse1Piece82Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece82Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 90 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EB2B ff7 PlaceCourse1Piece90Balloon */
void PlaceCourse1Piece90Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece90Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 99 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EB48 ff7 PlaceCourse1Piece99Balloon */
void PlaceCourse1Piece99Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece99Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 106 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EB65 ff7 PlaceCourse1Piece106Balloon */
void PlaceCourse1Piece106Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece106Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 108 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EB82 ff7 PlaceCourse1Piece108SignMoogle */
void PlaceCourse1Piece108SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course1Piece108SignMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle with an arrow on a piece of the course.
 * HOW: The kind picks the arrow to the left or to the right. In a ride against the clock
 *      nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x0072EB9F ff7 PlaceSignMoogle */
void PlaceSignMoogle(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        signMoogleTemplate = row->kind + 230;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&signMoogleTemplate, row);
        signMoogleFloor = signMoogleY;
        AddSlopeActor(piece, (int)&signMoogleTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a moogle of snow on piece 112 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EBFC ff7 PlaceCourse1Piece112Snowman */
void PlaceCourse1Piece112Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course1Piece112Snowman);
    }
}

/* WHAT IT DOES: Puts a snowman on a piece of the course.
 * HOW: The kind picks the model: the snowman, the moogle or the chocobo. In a ride against the
 *      clock nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x0072EC19 ff7 PlaceSlopeSnowman */
void PlaceSlopeSnowman(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&slopeSnowmanTemplate, row);
        slopeSnowmanFloor = slopeSnowmanY;
        slopeSnowmanTemplate = row->kind + 178;
        AddSlopeActor(piece, (int)&slopeSnowmanTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points and two moogles of snow on piece 113 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EC78 ff7 PlaceCourse1Piece113Snowmen */
void PlaceCourse1Piece113Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece113Balloon);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course1Piece113FirstSnowman);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course1Piece113SecondSnowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 119 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072ECB9 ff7 PlaceCourse1Piece119Balloon */
void PlaceCourse1Piece119Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece119Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 125 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072ECD6 ff7 PlaceCourse1Piece125Balloon */
void PlaceCourse1Piece125Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece125Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 137 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072ECF3 ff7 PlaceCourse1Piece137Balloon */
void PlaceCourse1Piece137Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece137Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on piece 140 of course 1.
 * HOW: Places it when the piece is reached for the first time. While the rider is on the piece,
 *      CheckSlopeOverhead looks whether he hits something above him. In a ride against the
 *      clock nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072ED10 ff7 PlaceCourse1Piece140Balloon */
void PlaceCourse1Piece140Balloon(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece140Balloon);
    }
    if (piece == snowboard->pieceInCourse) {
        CheckSlopeOverhead();
    }
}

/* WHAT IT DOES: Makes the rider fall when he flies through the middle of a piece at the height
 *      of something that hangs there. What it is, is not known.
 * HOW: Only on faces 24 to 47 and 256 or more above the ground: below 448 he takes step 12,
 *      below 456 step 10, both with a sound. Nothing is done when he is in one of the two
 *      already.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072ED44 ff7 CheckSlopeOverhead */
void CheckSlopeOverhead(void)
{
    int height;

    if (snowboard->faceNumber >= 24 && snowboard->faceNumber <= 47) {
        switch ((u8)snowboard->riderStep) {
        case 10:
        case 12:
            break;
        default:
            height = (int)snowboard->groundHeight - (int)snowboard->riderY >> 12;
            if (height < 256) {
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

/* WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 142, 144, 146,
 *      155 and 161 of course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EE26 ff7 PlaceCourse1Piece142CrossingMoogle */
void PlaceCourse1Piece142CrossingMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCrossingMoogle(piece, (SlopeActorRow *)course1Piece142CrossingMoogle);
        PlaceCourse1Tree(piece, (SlopeActorRow *)course1Piece142Tree);
    }
}

/* WHAT IT DOES: Puts a moogle on a snowboard at the side of the course, ready to cross it.
 * HOW: It is hidden until it starts, and stays when the rider has passed. The turn of the row
 *      tells to which side it goes. In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072EE55 ff7 PlaceCrossingMoogle */
void PlaceCrossingMoogle(s16 piece, SlopeActorRow *row)
{
    SlopeActor *moogle;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)crossingMoogleTemplate, row);
        moogle = AddSlopeActor(piece, (int)crossingMoogleTemplate, 2);
        moogle->fadeFrames = 0xffff;
        moogle->timer = !(row->turnY & 0x800);
    }
}

/* WHAT IT DOES: Puts a tree on a piece of the first course.
 * HOW: The kind picks one of two models. In a ride against the clock nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x0072EEC3 ff7 PlaceCourse1Tree */
void PlaceCourse1Tree(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        course1TreeTemplate = row->kind + 174;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&course1TreeTemplate, row);
        AddSlopeActor(piece, (int)&course1TreeTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a moogle that crosses on a snowboard and a tree on pieces 143, 145, 147,
 *      158 and 163 of course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EF16 ff7 PlaceCourse1Piece143CrossingMoogle */
void PlaceCourse1Piece143CrossingMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCrossingMoogle(piece, (SlopeActorRow *)course1Piece143CrossingMoogle);
        PlaceCourse1Tree(piece, (SlopeActorRow *)course1Piece143Tree);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 148 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EF45 ff7 PlaceCourse1Piece148Balloon */
void PlaceCourse1Piece148Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece148Balloon);
    }
}

/* WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 149 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072EF62 ff7 PlaceCourse1Piece149SnowDome */
void PlaceCourse1Piece149SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece149SnowDome);
        PlaceRacingMoogle(piece, (SlopeActorRow *)course1Piece149RacingMoogle);
    }
}

/* WHAT IT DOES: Puts a moogle on a snowboard on the course, ready to race the rider.
 * HOW: The row gives the start of its swaying and how far it races. It is hidden until it
 *      starts and stays when the rider has passed. In a ride against the clock nothing is put
 *      there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072EF91 ff7 PlaceRacingMoogle */
void PlaceRacingMoogle(s16 piece, SlopeActorRow *row)
{
    SlopeActor *moogle;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)racingMoogleTemplate, row);
        moogle = AddSlopeActor(piece, (int)racingMoogleTemplate, 2);
        moogle->timer = row->kind;
        moogle->ownValueA = moogle->placeZ + (row->valueA << 12);
        moogle->fadeFrames = 0xffff;
    }
}

/* WHAT IT DOES: Puts a snow dome on a piece of the course.
 * HOW: The kind tells what is in it. In a ride against the clock nothing is put there.
 * Entry: the piece; the row with place and contents.
 * Exit: nothing. */
/* @implements 0x0072F00D ff7 PlaceSlopeDome */
void PlaceSlopeDome(s16 piece, SlopeActorRow *row)
{
    slopeDomeContents = row->kind;
    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)slopeDomeTemplate, row);
        AddSlopeActor(piece, (int)slopeDomeTemplate, 1);
    }
}

/* WHAT IT DOES: Puts an empty snow dome and a moogle that races on a snowboard on piece 150 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F05C ff7 PlaceCourse1Piece150SnowDome */
void PlaceCourse1Piece150SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece150SnowDome);
        PlaceRacingMoogle(piece, (SlopeActorRow *)course1Piece150RacingMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 154 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F08B ff7 PlaceCourse1Piece154Balloon */
void PlaceCourse1Piece154Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece154Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 159 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F0A8 ff7 PlaceCourse1Piece159Balloon */
void PlaceCourse1Piece159Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece159Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 167 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F0C5 ff7 PlaceCourse1Piece167Balloon */
void PlaceCourse1Piece167Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece167Balloon);
    }
}

/* WHAT IT DOES: Puts five trees on piece 168 of course 1.
 * HOW: Goes over the rows of the table and places a tree for each, when the piece is reached
 *      for the first time. In a ride against the clock nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F0E2 ff7 PlaceCourse1Piece168Trees */
void PlaceCourse1Piece168Trees(s16 piece, int isNew)
{
    int row;

    if (isNew) {
        for (row = 0; row < 5; row++) {
            PlaceCourse1Tree(piece, (SlopeActorRow *)((int)course1Piece168Trees + row * 5 * 2));
        }
    }
}

/* WHAT IT DOES: Puts six trees on piece 169 of course 1.
 * HOW: Goes over the rows of the table and places a tree for each, when the piece is reached
 *      for the first time. In a ride against the clock nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F125 ff7 PlaceCourse1Piece169Trees */
void PlaceCourse1Piece169Trees(s16 piece, int isNew)
{
    int row;

    if (isNew) {
        for (row = 0; row < 6; row++) {
            PlaceCourse1Tree(piece, (SlopeActorRow *)((int)course1Piece169Trees + row * 5 * 2));
        }
    }
}

/* WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 172 and 175 of course
 *      1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F168 ff7 PlaceCourse1Piece172CrossingSled */
void PlaceCourse1Piece172CrossingSled(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCrossingSled(piece, (SlopeActorRow *)course1Piece172CrossingSled);
        PlaceCourse1Tree(piece, (SlopeActorRow *)course1Piece172Tree);
    }
}

/* WHAT IT DOES: Puts a moogle on a sled at the side of the course, ready to cross it.
 * HOW: It is hidden until it starts, and stays when the rider has passed. The turn of the row
 *      tells to which side it goes. In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072F197 ff7 PlaceCrossingSled */
void PlaceCrossingSled(s16 piece, SlopeActorRow *row)
{
    SlopeActor *moogle;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)crossingSledTemplate, row);
        moogle = AddSlopeActor(piece, (int)crossingSledTemplate, 2);
        moogle->fadeFrames = 0xffff;
        moogle->timer = !(row->turnY & 0x800);
    }
}

/* WHAT IT DOES: Puts a moogle that crosses on a sled and a tree on pieces 173 and 176 of course
 *      1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F205 ff7 PlaceCourse1Piece173CrossingSled */
void PlaceCourse1Piece173CrossingSled(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCrossingSled(piece, (SlopeActorRow *)course1Piece173CrossingSled);
        PlaceCourse1Tree(piece, (SlopeActorRow *)course1Piece173Tree);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 174 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F234 ff7 PlaceCourse1Piece174Balloon */
void PlaceCourse1Piece174Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece174Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 178 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F251 ff7 PlaceCourse1Piece178Balloon */
void PlaceCourse1Piece178Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece178Balloon);
    }
}

/* WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 179 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F26E ff7 PlaceCourse1Piece179SnowDome */
void PlaceCourse1Piece179SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece179SnowDome);
        PlaceRacingSled(piece, (SlopeActorRow *)course1Piece179RacingSled);
    }
}

/* WHAT IT DOES: Puts a moogle on a sled on the course, ready to race the rider.
 * HOW: The row gives the start of its swaying and how far it races. It is hidden until it
 *      starts and stays when the rider has passed. In a ride against the clock nothing is put
 *      there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072F29D ff7 PlaceRacingSled */
void PlaceRacingSled(s16 piece, SlopeActorRow *row)
{
    SlopeActor *moogle;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)racingSledTemplate, row);
        moogle = AddSlopeActor(piece, (int)racingSledTemplate, 2);
        moogle->timer = row->kind;
        moogle->ownValueA = moogle->placeZ + (row->valueA << 12);
        moogle->fadeFrames = 0xffff;
    }
}

/* WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 180 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F319 ff7 PlaceCourse1Piece180SnowDome */
void PlaceCourse1Piece180SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece180SnowDome);
        PlaceRacingSled(piece, (SlopeActorRow *)course1Piece180RacingSled);
    }
}

/* WHAT IT DOES: Puts an empty snow dome and a moogle that races on a sled on piece 181 of
 *      course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F348 ff7 PlaceCourse1Piece181SnowDome */
void PlaceCourse1Piece181SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece181SnowDome);
        PlaceRacingSled(piece, (SlopeActorRow *)course1Piece181RacingSled);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 184 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F377 ff7 PlaceCourse1Piece184Balloon */
void PlaceCourse1Piece184Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece184Balloon);
    }
}

/* WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side on piece 194 of
 *      course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F394 ff7 PlaceCourse1Piece194SnowDome */
void PlaceCourse1Piece194SnowDome(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece194SnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome out of which a moogle is thrown and a snow dome with a moogle
 *      that runs away to one side on piece 195 of course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F3B1 ff7 PlaceCourse1Piece195SnowDomes */
void PlaceCourse1Piece195SnowDomes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece195FirstSnowDome);
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece195SecondSnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome with a moogle that runs away to the other side and a snow dome
 *      out of which a moogle is thrown on piece 196 of course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F3E0 ff7 PlaceCourse1Piece196SnowDomes */
void PlaceCourse1Piece196SnowDomes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece196FirstSnowDome);
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece196SecondSnowDome);
    }
}

/* WHAT IT DOES: Puts a snow dome with a moogle at a table and a snow dome with a moogle that
 *      runs away to one side on piece 197 of course 1.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F40F ff7 PlaceCourse1Piece197SnowDomes */
void PlaceCourse1Piece197SnowDomes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece197FirstSnowDome);
        PlaceSlopeDome(piece, (SlopeActorRow *)course1Piece197SecondSnowDome);
    }
}

/* WHAT IT DOES: Puts a balloon worth five points on piece 200 of course 1.
 * HOW: Places it when the piece is reached for the first time. While the rider is on the piece,
 *      CheckSlopeOverhead looks whether he hits something above him. In a ride against the
 *      clock nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F43E ff7 PlaceCourse1Piece200Balloon */
void PlaceCourse1Piece200Balloon(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece200Balloon);
    }
    if (piece == snowboard->pieceInCourse) {
        CheckSlopeOverhead();
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 204 of course 1.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F472 ff7 PlaceCourse1Piece204Balloon */
void PlaceCourse1Piece204Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course1Piece204Balloon);
    }
}

/* WHAT IT DOES: Puts the banner of the goal on piece 205 of course 1.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F48F ff7 PlaceCourse1Goal */
void PlaceCourse1Goal(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course1Piece205Banner);
    }
}

/* WHAT IT DOES: Puts the sign that keeps out on piece 206, where course 2 begins, while that
 *      course is closed.
 * HOW: Only when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F4AC ff7 PlaceCourse2ClosedSign */
void PlaceCourse2ClosedSign(s16 piece, int isNew)
{
    if (isNew && snowboard->courseParts->secondCourseClosed) {
        PlaceSlopeBanner(piece, course2Piece206Banner);
    }
}

/* WHAT IT DOES: Puts the banner of the expert course, a balloon worth three points and a
 *      pointed rock on piece 219 and starts the race of course 2 there.
 * HOW: When the piece is reached for the first time, the things are placed. In a ride against
 *      the clock whose best time is below 0x1200000, a balloon with the boost is added. When
 *      the rider is on the piece and no race is on, the number of the course is set and the
 *      race begins.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F4DC ff7 PlaceCourse2Start */
void PlaceCourse2Start(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course2Piece219Banner);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece219FirstBalloon);
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece219RockSpire);
        if (snowboard->isTimeAttack && (snowboard->bestTimeSecond && snowboard->bestTimeSecond < 0x1200000)) {
            PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece219BoostBalloon);
        }
    }
    if (!snowboard->isRacing && snowboard->pieceInCourse == *(int *)&piece) {
        snowboard->courseNumber = 2;
        snowboard->isRacing = 1;
    }
}

/* WHAT IT DOES: Puts a pointed rock on a piece of the course.
 * HOW: In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072F58E ff7 PlaceRockSpire */
void PlaceRockSpire(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)rockSpireTemplate, row);
        AddSlopeActor(piece, (int)rockSpireTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 221 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F5CF ff7 PlaceCourse2Piece221RockSpire */
void PlaceCourse2Piece221RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece221RockSpire);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece221Balloon);
    }
}

/* WHAT IT DOES: Puts a pointed rock on piece 222 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F5FE ff7 PlaceCourse2Piece222RockSpire */
void PlaceCourse2Piece222RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece222RockSpire);
    }
}

/* WHAT IT DOES: Puts a pointed rock on piece 224 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F61B ff7 PlaceCourse2Piece224RockSpire */
void PlaceCourse2Piece224RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece224RockSpire);
    }
}

/* WHAT IT DOES: Puts a pointed rock on piece 225 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F638 ff7 PlaceCourse2Piece225RockSpire */
void PlaceCourse2Piece225RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece225RockSpire);
    }
}

/* WHAT IT DOES: Puts a pointed rock and a balloon worth one point on piece 226 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F655 ff7 PlaceCourse2Piece226RockSpire */
void PlaceCourse2Piece226RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece226RockSpire);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece226Balloon);
    }
}

/* WHAT IT DOES: Puts a pointed rock on piece 227 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F684 ff7 PlaceCourse2Piece227RockSpire */
void PlaceCourse2Piece227RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece227RockSpire);
    }
}

/* WHAT IT DOES: Puts a pointed rock on piece 228 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F6A1 ff7 PlaceCourse2Piece228RockSpire */
void PlaceCourse2Piece228RockSpire(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece228RockSpire);
    }
}

/* WHAT IT DOES: Puts two pointed rocks on piece 229 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F6BE ff7 PlaceCourse2Piece229RockSpires */
void PlaceCourse2Piece229RockSpires(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece229FirstRockSpire);
        PlaceRockSpire(piece, (SlopeActorRow *)course2Piece229SecondRockSpire);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 233 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F6ED ff7 PlaceCourse2Piece233Balloon */
void PlaceCourse2Piece233Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece233Balloon);
    }
}

/* WHAT IT DOES: Puts a cactus on piece 237 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F70A ff7 PlaceCourse2Piece237Cactus */
void PlaceCourse2Piece237Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece237Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on a piece of the course.
 * HOW: In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072F733 ff7 PlaceSlopeCactus */
void PlaceSlopeCactus(s16 piece, SlopeActorRow *row)
{
    SlopeActor *cactus;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)slopeCactusTemplate, row);
        cactus = AddSlopeActor(piece, (int)slopeCactusTemplate, 1);
    }
}

/* WHAT IT DOES: Lets the rider hit the ceiling of a cave.
 * HOW: When he is on the piece, more than 576 units above the ground and not knocked down
 *      already.
 * Entry: the piece.
 * Exit: nothing. */
/* @implements 0x0072F77A ff7 CheckSlopeCeiling */
void CheckSlopeCeiling(int piece)
{
    if (snowboard->pieceInCourse != piece) {
    } else if (*(u8 *)((char *)snowboard + 340) == 11) {
    } else if ((int)snowboard->groundHeight - (int)snowboard->riderY >> 12 > 576) {
        HitSlopeCeiling();
    }
}

/* WHAT IT DOES: Knocks the rider down from the ceiling.
 * HOW: He takes step 11, and his speed upwards becomes one downwards of at least 64 units in a
 *      frame. A sound is played.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0072F7DF ff7 HitSlopeCeiling */
void HitSlopeCeiling(void)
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

/* WHAT IT DOES: Puts a cactus on piece 238 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F846 ff7 PlaceCourse2Piece238Cactus */
void PlaceCourse2Piece238Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece238Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 239 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F86F ff7 PlaceCourse2Piece239Cactus */
void PlaceCourse2Piece239Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece239Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 240 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F898 ff7 PlaceCourse2Piece240Cactus */
void PlaceCourse2Piece240Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece240Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 241 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F8C1 ff7 PlaceCourse2Piece241Cactus */
void PlaceCourse2Piece241Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece241Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus and a balloon worth one point on piece 242 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F8EA ff7 PlaceCourse2Piece242Cactus */
void PlaceCourse2Piece242Cactus(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece242Cactus);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece242Balloon);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a cactus on piece 243 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F925 ff7 PlaceCourse2Piece243Cactus */
void PlaceCourse2Piece243Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece243Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 244 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F94E ff7 PlaceCourse2Piece244Cactus */
void PlaceCourse2Piece244Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece244Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 245 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F977 ff7 PlaceCourse2Piece245Cactus */
void PlaceCourse2Piece245Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece245Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 248 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F9A0 ff7 PlaceCourse2Piece248Balloon */
void PlaceCourse2Piece248Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece248Balloon);
    }
}

/* WHAT IT DOES: Puts a cactus on piece 252 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F9BD ff7 PlaceCourse2Piece252Cactus */
void PlaceCourse2Piece252Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece252Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts two cacti on piece 253 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072F9E6 ff7 PlaceCourse2Piece253Cacti */
void PlaceCourse2Piece253Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece253FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece253SecondCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 254 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FA21 ff7 PlaceCourse2Piece254Balloon */
void PlaceCourse2Piece254Balloon(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece254Balloon);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts two cacti on piece 255 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FA4A ff7 PlaceCourse2Piece255Cacti */
void PlaceCourse2Piece255Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece255FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece255SecondCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a cactus on piece 256 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FA85 ff7 PlaceCourse2Piece256Cactus */
void PlaceCourse2Piece256Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece256Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts two cacti on piece 257 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FAAE ff7 PlaceCourse2Piece257Cacti */
void PlaceCourse2Piece257Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece257FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece257SecondCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts two cacti on piece 258 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FAE9 ff7 PlaceCourse2Piece258Cacti */
void PlaceCourse2Piece258Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece258FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece258SecondCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a cactus on piece 259 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FB24 ff7 PlaceCourse2Piece259Cactus */
void PlaceCourse2Piece259Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece259Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts two cacti and a balloon worth one point on piece 260 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FB4D ff7 PlaceCourse2Piece260Cacti */
void PlaceCourse2Piece260Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece260FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece260SecondCactus);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece260Balloon);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a cactus on piece 261 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FB9A ff7 PlaceCourse2Piece261Cactus */
void PlaceCourse2Piece261Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece261Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a cactus on piece 262 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FBC3 ff7 PlaceCourse2Piece262Cactus */
void PlaceCourse2Piece262Cactus(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece262Cactus);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 265 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FBEC ff7 PlaceCourse2Piece265Balloon */
void PlaceCourse2Piece265Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece265Balloon);
    }
}

/* WHAT IT DOES: Puts three cacti on piece 269 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FC09 ff7 PlaceCourse2Piece269Cacti */
void PlaceCourse2Piece269Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece269FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece269SecondCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece269ThirdCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts nothing on piece 270 of course 2, but lets the rider hit the ceiling
 *      there.
 * HOW: Calls CheckSlopeCeiling in every frame.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x0072FC56 ff7 CheckCourse2Piece270Ceiling */
void CheckCourse2Piece270Ceiling(int piece)
{
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 271 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FC67 ff7 PlaceCourse2Piece271Balloon */
void PlaceCourse2Piece271Balloon(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece271Balloon);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts three cacti on piece 272 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FC90 ff7 PlaceCourse2Piece272Cacti */
void PlaceCourse2Piece272Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece272FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece272SecondCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece272ThirdCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts nothing on piece 273 of course 2, but lets the rider hit the ceiling
 *      there.
 * HOW: Calls CheckSlopeCeiling in every frame.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x0072FCDD ff7 CheckCourse2Piece273Ceiling */
void CheckCourse2Piece273Ceiling(int piece)
{
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 274 of course 2.
 * HOW: Places it when the piece is reached for the first time. Then CheckSlopeCeiling looks in
 *      every frame whether the rider has hit the ceiling. In a ride against the clock nothing
 *      is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FCEE ff7 PlaceCourse2Piece274Balloon */
void PlaceCourse2Piece274Balloon(int piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece274Balloon);
    }
    CheckSlopeCeiling(piece);
}

/* WHAT IT DOES: Puts three cacti on piece 275 of course 2.
 * HOW: Places them when the piece is reached for the first time. Then CheckSlopeCeiling looks
 *      in every frame whether the rider has hit the ceiling. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FD17 ff7 PlaceCourse2Piece275Cacti */
void PlaceCourse2Piece275Cacti(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece275FirstCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece275SecondCactus);
        PlaceSlopeCactus(piece, (SlopeActorRow *)course2Piece275ThirdCactus);
    }
    CheckSlopeCeiling(*(int *)&piece);
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 281 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FD64 ff7 PlaceCourse2Piece281Balloon */
void PlaceCourse2Piece281Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece281Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 286 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FD81 ff7 PlaceCourse2Piece286Balloon */
void PlaceCourse2Piece286Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece286Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 295 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FD9E ff7 PlaceCourse2Piece295Balloon */
void PlaceCourse2Piece295Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece295Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points and two cubes that circle on piece 301 of
 *      course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FDBB ff7 PlaceCourse2Piece301CirclingCubes */
void PlaceCourse2Piece301CirclingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece301Balloon);
        PlaceCirclingCube(piece, (SlopeActorRow *)course2Piece301FirstCirclingCube);
        PlaceCirclingCube(piece, (SlopeActorRow *)course2Piece301SecondCirclingCube);
    }
}

/* WHAT IT DOES: Puts a dark cube that flies in a circle on a piece of the course.
 * HOW: The place is the middle of the circle, 96 units above the point given; the kind is the
 *      angle at which it begins. In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072FDFC ff7 PlaceCirclingCube */
void PlaceCirclingCube(s16 piece, SlopeActorRow *row)
{
    SlopeActor *cube;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)circlingCubeTemplate, row);
        cube = AddSlopeActor(piece, (int)circlingCubeTemplate, 1);
        cube->extraCount = row->kind;
        cube->ownValueA = cube->placeX;
        cube->ownValueB = (SlopeActor *)cube->placeZ;
        cube->ownValueC = cube->placeY - 0x60000;
    }
}

/* WHAT IT DOES: Puts two cubes that float up and down on piece 302 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FE7D ff7 PlaceCourse2Piece302FloatingCubes */
void PlaceCourse2Piece302FloatingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece302FirstFloatingCube);
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece302SecondFloatingCube);
    }
}

/* WHAT IT DOES: Puts a dark cube that floats up and down on a piece of the course.
 * HOW: The row gives how high it floats, how fast it turns and the angle at which it begins. In
 *      a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x0072FEAC ff7 PlaceFloatingCube */
void PlaceFloatingCube(s16 piece, SlopeActorRow *row)
{
    SlopeActor *cube;

    if (snowboard->isTimeAttack) {
    } else {
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)floatingCubeTemplate, row);
        cube = AddSlopeActor(piece, (int)floatingCubeTemplate, 1);
        cube->extraCount = row->valueB;
        cube->ownValueD = row->valueA;
        cube->ownValueC = cube->placeY - (row->kind << 12);
    }
}

/* WHAT IT DOES: Puts two cubes that float up and down on piece 303 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FF29 ff7 PlaceCourse2Piece303FloatingCubes */
void PlaceCourse2Piece303FloatingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece303FirstFloatingCube);
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece303SecondFloatingCube);
    }
}

/* WHAT IT DOES: Puts two cubes that float up and down on piece 304 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FF58 ff7 PlaceCourse2Piece304FloatingCubes */
void PlaceCourse2Piece304FloatingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece304FirstFloatingCube);
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece304SecondFloatingCube);
    }
}

/* WHAT IT DOES: Puts two cubes that float up and down on piece 305 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FF87 ff7 PlaceCourse2Piece305FloatingCubes */
void PlaceCourse2Piece305FloatingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece305FirstFloatingCube);
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece305SecondFloatingCube);
    }
}

/* WHAT IT DOES: Puts a cube that floats up and down on piece 306 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FFB6 ff7 PlaceCourse2Piece306FloatingCube */
void PlaceCourse2Piece306FloatingCube(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece306FloatingCube);
    }
}

/* WHAT IT DOES: Puts two cubes that float up and down on piece 307 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0072FFD3 ff7 PlaceCourse2Piece307FloatingCubes */
void PlaceCourse2Piece307FloatingCubes(s16 piece, int isNew)
{
    if (isNew) {
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece307FirstFloatingCube);
        PlaceFloatingCube(piece, (SlopeActorRow *)course2Piece307SecondFloatingCube);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the right, a balloon worth one point and
 *      two chocobos of snow on piece 309 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730002 ff7 PlaceCourse2Piece309SignMoogle */
void PlaceCourse2Piece309SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece309SignMoogle);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece309Balloon);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece309FirstSnowman);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece309SecondSnowman);
    }
}

/* WHAT IT DOES: Puts a big chocobo of snow on piece 314 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730055 ff7 PlaceCourse2Piece314BigSnowman */
void PlaceCourse2Piece314BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece314BigSnowman);
    }
}

/* WHAT IT DOES: Puts a big snowman on a piece of the course.
 * HOW: The kind picks the model: the snowman, the moogle or the chocobo. In a ride against the
 *      clock nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x00730072 ff7 PlaceSlopeBigSnowman */
void PlaceSlopeBigSnowman(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        slopeBigSnowmanKind = row->kind;
        slopeBigSnowmanTemplate = row->kind + 178;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&slopeBigSnowmanTemplate, row);
        AddSlopeActor(piece, (int)&slopeBigSnowmanTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a chocobo of snow on piece 317 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007300D3 ff7 PlaceCourse2Piece317Snowman */
void PlaceCourse2Piece317Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece317Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 318 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007300F0 ff7 PlaceCourse2Piece318Balloon */
void PlaceCourse2Piece318Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece318Balloon);
    }
}

/* WHAT IT DOES: Puts a chocobo of snow on piece 319 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073010D ff7 PlaceCourse2Piece319Snowman */
void PlaceCourse2Piece319Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece319Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and a chocobo of snow on piece 323 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073012A ff7 PlaceCourse2Piece323Snowman */
void PlaceCourse2Piece323Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece323Balloon);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece323Snowman);
    }
}

/* WHAT IT DOES: Puts a chocobo of snow on piece 326 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730159 ff7 PlaceCourse2Piece326Snowman */
void PlaceCourse2Piece326Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece326Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point and two chocobos of snow on piece 328 of course
 *      2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730176 ff7 PlaceCourse2Piece328Snowmen */
void PlaceCourse2Piece328Snowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece328Balloon);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece328FirstSnowman);
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece328SecondSnowman);
    }
}

/* WHAT IT DOES: Puts a tree on piece 332 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007301B7 ff7 PlaceCourse2Piece332Tree */
void PlaceCourse2Piece332Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece332Tree);
    }
}

/* WHAT IT DOES: Puts a tree on a piece of the second course.
 * HOW: The kind picks one of two models. In a ride against the clock nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x007301D4 ff7 PlaceCourse2Tree */
void PlaceCourse2Tree(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        course2TreeTemplate = row->kind + 174;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&course2TreeTemplate, row);
        AddSlopeActor(piece, (int)&course2TreeTemplate, 1);
    }
}

/* WHAT IT DOES: Puts a tree on piece 333 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730227 ff7 PlaceCourse2Piece333Tree */
void PlaceCourse2Piece333Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece333Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 334 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730244 ff7 PlaceCourse2Piece334Tree */
void PlaceCourse2Piece334Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece334Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 335 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730261 ff7 PlaceCourse2Piece335Tree */
void PlaceCourse2Piece335Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece335Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 336 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073027E ff7 PlaceCourse2Piece336Tree */
void PlaceCourse2Piece336Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece336Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 337 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073029B ff7 PlaceCourse2Piece337Tree */
void PlaceCourse2Piece337Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece337Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 338 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007302B8 ff7 PlaceCourse2Piece338Tree */
void PlaceCourse2Piece338Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece338Tree);
    }
}

/* WHAT IT DOES: Puts two trees on piece 339 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007302D5 ff7 PlaceCourse2Piece339Trees */
void PlaceCourse2Piece339Trees(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece339FirstTree);
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece339SecondTree);
    }
}

/* WHAT IT DOES: Puts two trees and a balloon worth three points on piece 340 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730304 ff7 PlaceCourse2Piece340Trees */
void PlaceCourse2Piece340Trees(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece340FirstTree);
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece340SecondTree);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece340Balloon);
    }
}

/* WHAT IT DOES: Puts a tree on piece 341 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730345 ff7 PlaceCourse2Piece341Tree */
void PlaceCourse2Piece341Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece341Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 342 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730362 ff7 PlaceCourse2Piece342Tree */
void PlaceCourse2Piece342Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece342Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 343 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073037F ff7 PlaceCourse2Piece343Tree */
void PlaceCourse2Piece343Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece343Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 344 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073039C ff7 PlaceCourse2Piece344Tree */
void PlaceCourse2Piece344Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece344Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 345 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007303B9 ff7 PlaceCourse2Piece345Tree */
void PlaceCourse2Piece345Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece345Tree);
    }
}

/* WHAT IT DOES: Puts two trees on piece 346 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007303D6 ff7 PlaceCourse2Piece346Trees */
void PlaceCourse2Piece346Trees(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece346FirstTree);
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece346SecondTree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 347 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730405 ff7 PlaceCourse2Piece347Tree */
void PlaceCourse2Piece347Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece347Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 348 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730422 ff7 PlaceCourse2Piece348Tree */
void PlaceCourse2Piece348Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece348Tree);
    }
}

/* WHAT IT DOES: Puts a tree on piece 349 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073043F ff7 PlaceCourse2Piece349Tree */
void PlaceCourse2Piece349Tree(s16 piece, int isNew)
{
    if (isNew) {
        PlaceCourse2Tree(piece, (SlopeActorRow *)course2Piece349Tree);
    }
}

/* WHAT IT DOES: Puts a balloon worth five points and a big chocobo of snow on piece 350 of
 *      course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073045C ff7 PlaceCourse2Piece350BigSnowman */
void PlaceCourse2Piece350BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece350Balloon);
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece350BigSnowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 355 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073048B ff7 PlaceCourse2Piece355Balloon */
void PlaceCourse2Piece355Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece355Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 356 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007304A8 ff7 PlaceCourse2Piece356SignMoogle */
void PlaceCourse2Piece356SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece356SignMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 360 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007304C5 ff7 PlaceCourse2Piece360Balloon */
void PlaceCourse2Piece360Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece360Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 361 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007304E2 ff7 PlaceCourse2Piece361SignMoogle */
void PlaceCourse2Piece361SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece361SignMoogle);
    }
}

/* WHAT IT DOES: Puts a big chocobo of snow on piece 364 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007304FF ff7 PlaceCourse2Piece364BigSnowman */
void PlaceCourse2Piece364BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece364BigSnowman);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 366 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073051C ff7 PlaceCourse2Piece366SignMoogle */
void PlaceCourse2Piece366SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece366SignMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 371 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730539 ff7 PlaceCourse2Piece371Balloon */
void PlaceCourse2Piece371Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece371Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 373 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730556 ff7 PlaceCourse2Piece373SignMoogle */
void PlaceCourse2Piece373SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece373SignMoogle);
    }
}

/* WHAT IT DOES: Puts a big chocobo of snow on piece 378 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730573 ff7 PlaceCourse2Piece378BigSnowman */
void PlaceCourse2Piece378BigSnowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece378BigSnowman);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the right on piece 380 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730590 ff7 PlaceCourse2Piece380SignMoogle */
void PlaceCourse2Piece380SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece380SignMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 384 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007305AD ff7 PlaceCourse2Piece384Balloon */
void PlaceCourse2Piece384Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece384Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 385 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007305CA ff7 PlaceCourse2Piece385SignMoogle */
void PlaceCourse2Piece385SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece385SignMoogle);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 390 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007305E7 ff7 PlaceCourse2Piece390Balloon */
void PlaceCourse2Piece390Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece390Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 393 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730604 ff7 PlaceCourse2Piece393Balloon */
void PlaceCourse2Piece393Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece393Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 396 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730621 ff7 PlaceCourse2Piece396Balloon */
void PlaceCourse2Piece396Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece396Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 402 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073063E ff7 PlaceCourse2Piece402Balloon */
void PlaceCourse2Piece402Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece402Balloon);
    }
}

/* WHAT IT DOES: Puts a hopping moogle with an arrow to the left on piece 407 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073065B ff7 PlaceCourse2Piece407SignMoogle */
void PlaceCourse2Piece407SignMoogle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSignMoogle(piece, (SlopeActorRow *)course2Piece407SignMoogle);
    }
}

/* WHAT IT DOES: Puts a chocobo of snow on piece 410 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730678 ff7 PlaceCourse2Piece410Snowman */
void PlaceCourse2Piece410Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course2Piece410Snowman);
    }
}

/* WHAT IT DOES: Puts two big chocobos of snow on piece 416 of course 2.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730695 ff7 PlaceCourse2Piece416BigSnowmen */
void PlaceCourse2Piece416BigSnowmen(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece416FirstBigSnowman);
        PlaceSlopeBigSnowman(piece, (SlopeActorRow *)course2Piece416SecondBigSnowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 418 of course 2.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007306C4 ff7 PlaceCourse2Piece418Balloon */
void PlaceCourse2Piece418Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course2Piece418Balloon);
    }
}

/* WHAT IT DOES: Puts the banner of the goal on piece 420 of course 2.
 * HOW: Places it when the piece is reached for the first time. The place of the banner has no
 *      name of its own: the bytes of a short text are read as its first two numbers.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007306E1 ff7 PlaceCourse2Goal */
void PlaceCourse2Goal(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course2Piece420Banner);
    }
}

/* WHAT IT DOES: Puts the sign that keeps out on piece 421, where course 3 begins, while that
 *      course is closed.
 * HOW: Only when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007306FE ff7 PlaceCourse3ClosedSign */
void PlaceCourse3ClosedSign(s16 piece, int isNew)
{
    if (isNew && snowboard->courseParts->thirdCourseClosed) {
        PlaceSlopeBanner(piece, course3Piece421Banner);
    }
}

/* WHAT IT DOES: Puts the banner of the crazy course on piece 425 and starts the race of course
 *      3 there.
 * HOW: When the piece is reached for the first time, the things are placed. In a ride against
 *      the clock whose best time is below 0x1350000, a balloon with the boost is added. When
 *      the rider is on the piece and no race is on, the number of the course is set and the
 *      race begins.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730731 ff7 PlaceCourse3Start */
void PlaceCourse3Start(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course3Piece425Banner);
        if (snowboard->isTimeAttack && (snowboard->bestTimeThird && snowboard->bestTimeThird < 0x1350000)) {
            PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece425BoostBalloon);
        }
    }
    if (!snowboard->isRacing && snowboard->pieceInCourse == *(int *)&piece) {
        snowboard->courseNumber = 3;
        snowboard->isRacing = 1;
    }
}

/* WHAT IT DOES: Puts two balloons worth one point on piece 431 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007307C0 ff7 PlaceCourse3Piece431Balloons */
void PlaceCourse3Piece431Balloons(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece431FirstBalloon);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece431SecondBalloon);
    }
}

/* WHAT IT DOES: Puts two balloons worth one point on piece 432 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007307EF ff7 PlaceCourse3Piece432Balloons */
void PlaceCourse3Piece432Balloons(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece432FirstBalloon);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece432SecondBalloon);
    }
}

/* WHAT IT DOES: Puts two balloons worth one point on piece 433 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073081E ff7 PlaceCourse3Piece433Balloons */
void PlaceCourse3Piece433Balloons(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece433FirstBalloon);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece433SecondBalloon);
    }
}

/* WHAT IT DOES: Puts two balloons worth one point on piece 434 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073084D ff7 PlaceCourse3Piece434Balloons */
void PlaceCourse3Piece434Balloons(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece434FirstBalloon);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece434SecondBalloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on piece 437 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073087C ff7 PlaceCourse3Piece437Balloon */
void PlaceCourse3Piece437Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece437Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 454 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730899 ff7 PlaceCourse3Piece454Balloon */
void PlaceCourse3Piece454Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece454Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 459 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007308B6 ff7 PlaceCourse3Piece459Balloon */
void PlaceCourse3Piece459Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece459Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 463 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007308D3 ff7 PlaceCourse3Piece463Balloon */
void PlaceCourse3Piece463Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece463Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 467 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007308F0 ff7 PlaceCourse3Piece467Balloon */
void PlaceCourse3Piece467Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece467Balloon);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 473 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073090D ff7 PlaceCourse3Piece473Snowman */
void PlaceCourse3Piece473Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece473Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 488 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073092A ff7 PlaceCourse3Piece488Balloon */
void PlaceCourse3Piece488Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece488Balloon);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 493 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730947 ff7 PlaceCourse3Piece493Icicle */
void PlaceCourse3Piece493Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece493Icicle);
    }
}

/* WHAT IT DOES: Hangs a piece of ice above a piece of the course.
 * HOW: The row gives how high it hangs, whether it is a boulder or an icicle, and whether it
 *      stays there for ever. In a ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x00730964 ff7 PlaceHangingIce */
void PlaceHangingIce(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        hangingIceRoutine = row->valueB ? 0 : (int)WaitHangingIce;
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&hangingIceModel, row);
        hangingIceIsBoulder = row->valueA;
        hangingIceModel = row->valueA ? 241 : 246;
        hangingIceFloor = hangingIceY;
        hangingIceY -= row->kind << 12;
        AddSlopeActor(piece, (int)&hangingIceModel, 1);
    }
}

/* WHAT IT DOES: Lets a piece of ice hang until the rider comes near, and then fall.
 * HOW: It is hidden while he is more than two pieces away. It falls when his distance is less
 *      than his speed and 1024. From then on it is in his way, a boulder with a radius of 384,
 *      an icicle with 64.
 * Entry: the ice.
 * Exit: nothing. */
/* @implements 0x00730A08 ff7 WaitHangingIce */
void WaitHangingIce(HangingIceActor *ice)
{
    ice->fadeFrames = (ice->piece - snowboard->pieceInCourse > 2 ? -1 : 0) & 0xffff;
    if (GetSlopeDistance((SlopeRiderPoint *)((int)snowboard + 364), (SlopeActorPoint *)((int)ice + 38)) < snowboard->speed + 0x400) {
        ice->routine = (int)DropHangingIce;
        if (ice->isBoulder) {
            ice->radius = 384;
            ice->height = 256;
            ice->lowHeight = 256;
        } else {
            ice->radius = 64;
            ice->height = 256;
            ice->lowHeight = 256;
        }
    }
}

/* WHAT IT DOES: Gives the distance of two points along the ground.
 * HOW: The root of the two squares, in whole units. The height is left out.
 * Entry: a point as floats; a point as whole numbers.
 * Exit: returns the distance. */
/* @implements 0x00730ABA ff7 GetSlopeDistance */
int GetSlopeDistance(SlopeRiderPoint *riderPoint, SlopeActorPoint *actorPoint)
{
    int alongZ;
    int gapX;

    gapX = (int)riderPoint->x - actorPoint->x >> 12;
    alongZ = (int)riderPoint->z - actorPoint->z >> 12;
    return PsxSquareRoot0(gapX * gapX + alongZ * alongZ);
}

/* WHAT IT DOES: Lets a piece of ice fall.
 * HOW: It falls faster by 4096 in each frame until it is below the ground. The sound comes 32
 *      units before. In the ride of the story it also fades in during the first eight frames.
 *      When it hits the rider, it is out of his way.
 * Entry: the ice.
 * Exit: nothing. */
/* @implements 0x00730B09 ff7 DropHangingIce */
void DropHangingIce(FallingIceActor *ice)
{
    if (snowboardInStory == 1) {
        if (ice->timer++ < 8) {
            ice->drawMode = 1;
            ice->drawValue = (8 - ice->timer) * 128;
        } else {
            ice->drawMode = 0;
        }
    }
    ice->velocityY += 0x1000;
    ice->placeY += ice->velocityY;
    if (ice->placeY > ice->floorY) {
        ice->routine = (int)FadeFallenIce;
        ice->timer = 60;
    }
    if (!ice->hasSounded && ice->placeY > ice->floorY - 0x20000) {
        PlaySnowboardSound(3, 427, 0);
        ice->hasSounded = 1;
    }
    if (ice->hitFlags & 2) {
        PlaySnowboardSound(2, 240, 0);
        ice->hitFlags = 0;
        ice->radius = 0;
    }
}

/* WHAT IT DOES: Lets a piece of ice that has come down lie and then go.
 * HOW: It lies for 60 frames in the rider's way and then blinks for 30.
 * Entry: the ice.
 * Exit: nothing. */
/* @implements 0x00730C24 ff7 FadeFallenIce */
void FadeFallenIce(FallenIceActor *ice)
{
    if (ice->timer) {
        ice->timer--;
        if (ice->hitFlags & 2) {
            PlaySnowboardSound(2, 240, 0);
            ice->hitFlags = 0;
            ice->radius = 0;
        }
    } else {
        ice->radius = 0;
        if (ice->fadeFrames++ > 30) {
            ice->useFlags = 0;
        }
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 494 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730CB9 ff7 PlaceCourse3Piece494Icicle */
void PlaceCourse3Piece494Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece494Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 495 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730CD6 ff7 PlaceCourse3Piece495Icicle */
void PlaceCourse3Piece495Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece495Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 496 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730CF3 ff7 PlaceCourse3Piece496Icicle */
void PlaceCourse3Piece496Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece496Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 497 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730D10 ff7 PlaceCourse3Piece497Icicle */
void PlaceCourse3Piece497Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece497Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 498 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730D2D ff7 PlaceCourse3Piece498Icicle */
void PlaceCourse3Piece498Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece498Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 499 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730D4A ff7 PlaceCourse3Piece499Icicle */
void PlaceCourse3Piece499Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece499Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 500 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730D67 ff7 PlaceCourse3Piece500Icicle */
void PlaceCourse3Piece500Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece500Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 501 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730D84 ff7 PlaceCourse3Piece501Icicle */
void PlaceCourse3Piece501Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece501Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 502 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730DA1 ff7 PlaceCourse3Piece502Icicle */
void PlaceCourse3Piece502Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece502Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 503 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730DBE ff7 PlaceCourse3Piece503Icicle */
void PlaceCourse3Piece503Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece503Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 504 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730DDB ff7 PlaceCourse3Piece504Icicle */
void PlaceCourse3Piece504Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece504Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 505 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730DF8 ff7 PlaceCourse3Piece505Icicle */
void PlaceCourse3Piece505Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece505Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 506 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730E15 ff7 PlaceCourse3Piece506Icicle */
void PlaceCourse3Piece506Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece506Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 507 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730E32 ff7 PlaceCourse3Piece507Icicle */
void PlaceCourse3Piece507Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece507Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 508 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730E4F ff7 PlaceCourse3Piece508Icicle */
void PlaceCourse3Piece508Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece508Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 509 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730E6C ff7 PlaceCourse3Piece509Icicle */
void PlaceCourse3Piece509Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece509Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 510 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730E89 ff7 PlaceCourse3Piece510Icicle */
void PlaceCourse3Piece510Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece510Icicle);
    }
}

/* WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth
 *      one point on piece 513 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730EA6 ff7 PlaceCourse3Piece513IceBoulder */
void PlaceCourse3Piece513IceBoulder(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece513IceBoulder);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece513Balloon);
    }
}

/* WHAT IT DOES: Puts an icicle that hangs there on piece 514 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730ED5 ff7 PlaceCourse3Piece514Icicle */
void PlaceCourse3Piece514Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece514Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 515 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730EF2 ff7 PlaceCourse3Piece515Icicle */
void PlaceCourse3Piece515Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece515Icicle);
    }
}

/* WHAT IT DOES: Puts an icicle that falls when the rider comes near on piece 516 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730F0F ff7 PlaceCourse3Piece516Icicle */
void PlaceCourse3Piece516Icicle(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece516Icicle);
    }
}

/* WHAT IT DOES: Puts a boulder of ice that falls when the rider comes near and a balloon worth
 *      one point on piece 519 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730F2C ff7 PlaceCourse3Piece519IceBoulder */
void PlaceCourse3Piece519IceBoulder(s16 piece, int isNew)
{
    if (isNew) {
        PlaceHangingIce(piece, (SlopeActorRow *)course3Piece519IceBoulder);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece519Balloon);
    }
}

/* WHAT IT DOES: Puts a balloon worth three points on piece 532 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730F5B ff7 PlaceCourse3Piece532Balloon */
void PlaceCourse3Piece532Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece532Balloon);
    }
}

/* WHAT IT DOES: Puts a small rock of ice on piece 537 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00730F78 ff7 PlaceCourse3Piece537IceRock */
void PlaceCourse3Piece537IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece537IceRock);
    }
}

/* WHAT IT DOES: Puts a rock of ice on a piece of the course.
 * HOW: The kind picks the big one, with a radius of 256, or the small one, with 192. In a ride
 *      against the clock nothing is put there.
 * Entry: the piece; the row with place and kind.
 * Exit: nothing. */
/* @implements 0x00730F95 ff7 PlaceIceRock */
void PlaceIceRock(s16 piece, SlopeActorRow *row)
{
    if (snowboard->isTimeAttack) {
    } else {
        if (row->kind) {
            iceRockModel = 242;
            iceRockRadius = 256;
        } else {
            iceRockModel = 243;
            iceRockRadius = 192;
        }
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&iceRockModel, row);
        AddSlopeActor(piece, (int)&iceRockModel, 1);
    }
}

/* WHAT IT DOES: Puts nothing on piece 539 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00731007 ff7 PlaceCourse3Piece539Nothing */
void PlaceCourse3Piece539Nothing(void)
{
}

/* WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 540 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073100C ff7 PlaceCourse3Piece540IceRock */
void PlaceCourse3Piece540IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece540IceRock);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece540Balloon);
    }
}

/* WHAT IT DOES: Puts a small rock of ice on piece 543 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073103B ff7 PlaceCourse3Piece543IceRock */
void PlaceCourse3Piece543IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece543IceRock);
    }
}

/* WHAT IT DOES: Puts a big rock of ice on piece 544 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731058 ff7 PlaceCourse3Piece544IceRock */
void PlaceCourse3Piece544IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece544IceRock);
    }
}

/* WHAT IT DOES: Puts a small rock of ice on piece 545 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731075 ff7 PlaceCourse3Piece545IceRock */
void PlaceCourse3Piece545IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece545IceRock);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 546 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731092 ff7 PlaceCourse3Piece546Balloon */
void PlaceCourse3Piece546Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece546Balloon);
    }
}

/* WHAT IT DOES: Puts nothing on piece 547 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007310AF ff7 PlaceCourse3Piece547Nothing */
void PlaceCourse3Piece547Nothing(void)
{
}

/* WHAT IT DOES: Puts nothing on piece 548 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007310B4 ff7 PlaceCourse3Piece548Nothing */
void PlaceCourse3Piece548Nothing(void)
{
}

/* WHAT IT DOES: Puts a big rock of ice on piece 549 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007310B9 ff7 PlaceCourse3Piece549IceRock */
void PlaceCourse3Piece549IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece549IceRock);
    }
}

/* WHAT IT DOES: Puts nothing on piece 550 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007310D6 ff7 PlaceCourse3Piece550Nothing */
void PlaceCourse3Piece550Nothing(void)
{
}

/* WHAT IT DOES: Puts nothing on piece 551 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007310DB ff7 PlaceCourse3Piece551Nothing */
void PlaceCourse3Piece551Nothing(void)
{
}

/* WHAT IT DOES: Puts a small rock of ice on piece 552 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007310E0 ff7 PlaceCourse3Piece552IceRock */
void PlaceCourse3Piece552IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece552IceRock);
    }
}

/* WHAT IT DOES: Puts a big rock of ice and a balloon worth one point on piece 553 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007310FD ff7 PlaceCourse3Piece553IceRock */
void PlaceCourse3Piece553IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece553IceRock);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece553Balloon);
    }
}

/* WHAT IT DOES: Puts nothing on piece 554 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073112C ff7 PlaceCourse3Piece554Nothing */
void PlaceCourse3Piece554Nothing(void)
{
}

/* WHAT IT DOES: Puts nothing on piece 557 of course 3.
 * HOW: Empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00731131 ff7 PlaceCourse3Piece557Nothing */
void PlaceCourse3Piece557Nothing(void)
{
}

/* WHAT IT DOES: Puts a small rock of ice on piece 560 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731136 ff7 PlaceCourse3Piece560IceRock */
void PlaceCourse3Piece560IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece560IceRock);
    }
}

/* WHAT IT DOES: Puts a small rock of ice and a balloon worth one point on piece 561 of course
 *      3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731153 ff7 PlaceCourse3Piece561IceRock */
void PlaceCourse3Piece561IceRock(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece561IceRock);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece561Balloon);
    }
}

/* WHAT IT DOES: Puts two small rocks of ice on piece 563 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731182 ff7 PlaceCourse3Piece563IceRocks */
void PlaceCourse3Piece563IceRocks(s16 piece, int isNew)
{
    if (isNew) {
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece563FirstIceRock);
        PlaceIceRock(piece, (SlopeActorRow *)course3Piece563SecondIceRock);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 574 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007311B1 ff7 PlaceCourse3Piece574Snowman */
void PlaceCourse3Piece574Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece574Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 575 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007311CE ff7 PlaceCourse3Piece575Balloon */
void PlaceCourse3Piece575Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece575Balloon);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 576 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007311EB ff7 PlaceCourse3Piece576Snowman */
void PlaceCourse3Piece576Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece576Snowman);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 577 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731208 ff7 PlaceCourse3Piece577Snowman */
void PlaceCourse3Piece577Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece577Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 578 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731225 ff7 PlaceCourse3Piece578Balloon */
void PlaceCourse3Piece578Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece578Balloon);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 579 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731242 ff7 PlaceCourse3Piece579Snowman */
void PlaceCourse3Piece579Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece579Snowman);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 580 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073125F ff7 PlaceCourse3Piece580Snowman */
void PlaceCourse3Piece580Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece580Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 581 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073127C ff7 PlaceCourse3Piece581Balloon */
void PlaceCourse3Piece581Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece581Balloon);
    }
}

/* WHAT IT DOES: Puts a snowman on piece 582 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731299 ff7 PlaceCourse3Piece582Snowman */
void PlaceCourse3Piece582Snowman(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeSnowman(piece, (SlopeActorRow *)course3Piece582Snowman);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 589 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007312B6 ff7 PlaceCourse3Piece589Balloon */
void PlaceCourse3Piece589Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece589Balloon);
    }
}

/* WHAT IT DOES: Puts a big snowball that a moogle rolls and a balloon worth one point on piece
 *      603 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007312D3 ff7 PlaceCourse3Piece603Snowball */
void PlaceCourse3Piece603Snowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece603Snowball);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece603Balloon);
    }
}

/* WHAT IT DOES: Puts a snowball with a moogle on it on a piece of the course.
 * HOW: The row gives the size, how fast and how far it rolls and the frame at which it begins.
 *      The moogle stands on top; both actors are used without a look whether one was free. In a
 *      ride against the clock nothing is put there.
 * Entry: the piece; the row.
 * Exit: nothing. */
/* @implements 0x00731302 ff7 PlaceRollingSnowball */
void PlaceRollingSnowball(s16 piece, SlopeActorRow *row)
{
    SlopeActor *runner;
    SlopeActor *ball;

    if (snowboard->isTimeAttack) {
    } else {
        if (row->valueC) {
            slopeSnowballModel = 232;
            slopeSnowballRadius = 160;
            slopeSnowballHeight = 256;
            slopeSnowballLowHeight = 224;
        } else {
            slopeSnowballModel = 233;
            slopeSnowballRadius = 96;
            slopeSnowballHeight = 192;
            slopeSnowballLowHeight = 160;
        }
        SetSlopeActorPlace(piece, (SlopeActorTemplate *)&slopeSnowballModel, row);
        ball = AddSlopeActor(piece, (int)&slopeSnowballModel, 1);
        ball->placeY -= (row->valueC ? 128 : 64) << 12;
        ballMoogleY = ball->placeY - ((row->valueC ? 128 : 64) << 12);
        ballMoogleTurn = row->turnY;
        runner = AddSlopeActor(piece, (int)ballMoogleTemplate, 1);
        ball->ownValueA = (int)runner;
        ball->ownValueB = (SlopeActor *)row->valueA;
        ball->ownValueC = (int)((SlopeActor *)row->valueB);
        ball->counter = row->kind;
    }
}

/* WHAT IT DOES: Puts a small snowball that a moogle rolls on piece 607 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073143E ff7 PlaceCourse3Piece607Snowball */
void PlaceCourse3Piece607Snowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece607Snowball);
    }
}

/* WHAT IT DOES: Puts two small snowballs that a moogle rolls and a balloon worth three points
 *      on piece 611 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073145B ff7 PlaceCourse3Piece611Snowballs */
void PlaceCourse3Piece611Snowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece611FirstSnowball);
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece611SecondSnowball);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece611Balloon);
    }
}

/* WHAT IT DOES: Puts a big snowball that a moogle rolls on piece 616 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x0073149C ff7 PlaceCourse3Piece616Snowball */
void PlaceCourse3Piece616Snowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece616Snowball);
    }
}

/* WHAT IT DOES: Puts two small snowballs that a moogle rolls and a balloon worth five points on
 *      piece 620 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007314B9 ff7 PlaceCourse3Piece620Snowballs */
void PlaceCourse3Piece620Snowballs(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece620FirstSnowball);
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece620SecondSnowball);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece620Balloon);
    }
}

/* WHAT IT DOES: Puts a small snowball that a moogle rolls and a balloon worth one point on
 *      piece 627 of course 3.
 * HOW: Places them when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x007314FA ff7 PlaceCourse3Piece627Snowball */
void PlaceCourse3Piece627Snowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece627Snowball);
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece627Balloon);
    }
}

/* WHAT IT DOES: Puts a big snowball that a moogle rolls on piece 631 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731529 ff7 PlaceCourse3Piece631Snowball */
void PlaceCourse3Piece631Snowball(s16 piece, int isNew)
{
    if (isNew) {
        PlaceRollingSnowball(piece, (SlopeActorRow *)course3Piece631Snowball);
    }
}

/* WHAT IT DOES: Puts a balloon worth one point on piece 634 of course 3.
 * HOW: Places it when the piece is reached for the first time. In a ride against the clock
 *      nothing is put there.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731546 ff7 PlaceCourse3Piece634Balloon */
void PlaceCourse3Piece634Balloon(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBalloon(piece, (SlopeActorRow *)course3Piece634Balloon);
    }
}

/* WHAT IT DOES: Puts the banner of the goal on piece 635 of course 3.
 * HOW: Places it when the piece is reached for the first time.
 * Entry: the number of the piece; 1 when the piece is new.
 * Exit: nothing. */
/* @implements 0x00731563 ff7 PlaceCourse3Goal */
void PlaceCourse3Goal(s16 piece, int isNew)
{
    if (isNew) {
        PlaceSlopeBanner(piece, course3Piece635Banner);
    }
}

/* WHAT IT DOES: Forgets which pieces of the course were reached already.
 * HOW: Clears 640 bytes, four at a time, and the note about the piece where something was hit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00731580 ff7 ClearSlopePieces */
void ClearSlopePieces(void)
{
    int left;
    int *word;

    left = 160;
    word = (int *)&slopePiecesReached[0];
    while (left--) {
        *word = 0;
        word++;
    }
    slopeHitPiece = 0;
}

/* WHAT IT DOES: Runs the routine of a piece of the course when the piece is reached.
 * HOW: Tells the routine whether the piece is reached for the first time.
 * Entry: the number of the piece.
 * Exit: nothing. */
/* @implements 0x007315C5 ff7 PlaceSlopePieceThings */
void PlaceSlopePieceThings(s16 piece)
{
    int isNew;

    isNew = 0;
    if (!slopePiecesReached[piece]) {
        slopePiecesReached[piece] = 1;
        isNew = 1;
    }
    if (slopePieceRoutines[piece]) {
        ((int (*)(int, int))slopePieceRoutines[piece])(piece, isNew);
    }
}

/* WHAT IT DOES: Takes all moving things off the course.
 * HOW: Clears the use flags of the 32 actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0073161A ff7 ClearSlopeActors */
void ClearSlopeActors(void)
{
    int left;
    u8 *actor;

    left = 32;
    for (actor = (u8 *)slopeActors; left--; actor += 144) {
        *actor = 0;
    }
    slopeActorSlot = 0;
    slopeActorsSpare = 0;
}

/* WHAT IT DOES: Moves and draws the moving things of the course and looks which of them the
 *      rider hits.
 * HOW: An actor on a piece behind the rider is given back unless it is to stay. Its routine
 *      moves it. Then its matrix is worked out if its turns have changed, and it is added to
 *      the things to draw, a fading one only in every second frame. The rider hits it when he
 *      is within its height and radius. How fast he is and whether he comes from above pick the
 *      step he takes: 128 lets him stumble or fall by his speed, 129 lets him fall with a
 *      quarter of it, 0 stops him, and 255 does nothing. For 8 frames after a fall nothing can
 *      be hit.
 * Entry: the work area.
 * Exit: nothing. */
/* @implements 0x00731669 ff7 MoveSlopeActors */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MoveSlopeActors(SlopeActorWork *work)
{
    SlopeActorSecondDrawing *secondEntry;
    SlopeActorDrawing *entry;
    s16 *theCell;
    int slot;
    int amount;
    int value;
    int hitKind;
    SlopeActorEntry *thing;
    SlopeRiderSpot *theRiderPlace;
    int thisRadius;

    work->riderPiece = snowboard->pieceInCourse;
    work->moves = snowboard->isMoving;
    theRiderPlace = (SlopeRiderSpot *)((int)work + 0x4ec);
    theRiderPlace->x = (int)snowboard->riderX >> 12;
    theRiderPlace->y = (int)snowboard->riderY >> 12;
    theRiderPlace->z = (int)snowboard->riderZ >> 12;
    slot = 0;
    for (thing = (SlopeActorEntry *)slopeActors; slot < 32; slot++, thing++) {
        if (!thing->useFlags) {
            continue;
        }
        if (!(thing->useFlags & 2) && thing->piece < work->riderPiece) {
            thing->useFlags = 0;
            slopeActorSlot = slot;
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
            PsxRotMatrix((EffectScratchVector *)((int)thing + 30), (PsxTurnMatrix *)((int)work + 68));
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
        if (snowboard->drawsFrame && thing->model) {
            entry = (SlopeActorDrawing *)(slopeThingCount * 76 + (int)slopeThings);
            slopeThingCount++;
            memcpy(entry, (const void *)((int)work + 108), 64);
            entry->matrixKind = 0;
            entry->model = thing->model;
            entry->drawMode = thing->drawMode;
            entry->drawValue = thing->drawValue;
            if (thing->secondModel) {
                secondEntry = (SlopeActorSecondDrawing *)(slopeThingCount * 76 + (int)slopeThings);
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
        if (!(thing->useFlags & 2) && thing->piece != work->riderPiece) {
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
            } else if (value == 129) {
                value = 12;
                snowboard->velocityX *= 0.25f;
                snowboard->velocityZ *= 0.25f;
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
