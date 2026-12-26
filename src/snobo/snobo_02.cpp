/* @flags /Od /Ob1 /Oi /GX */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }

/* One limb of the rider's model. */
struct RiderLimb {
    char _00[204];

    RiderLimb();
};

/* The rider's model, as it is made: one matrix pair, one place and three turns for each limb. */
struct RiderModel {
    int parts;
    int kind;
    int limbCount;
    void *spareMatrices;
    void *limbMatrices;
    void *limbPlaces;
    Block12 *turn;
    Block12 *turnFrom;
    Block12 *turnTo;
    int place[3];
    Block12 placeFrom;
    Block12 placeTo;
    RiderLimb *limb;
    int partCount;
    void *partPlaces;
    RiderPartEntry *partTable;
};

extern s16 riderLimbCounts[];
extern RiderLimbEntry *riderLimbTables[];
extern s16 riderPartCounts[];
extern RiderPartEntry *riderPartTables[];
extern Block12 riderZeroTurn;

/* WHAT IT DOES: The constructor of a limb of the rider's model. It does nothing.
 * HOW: Returns the limb as it is; ReadRiderLimb fills it afterwards.
 * Entry: nothing.
 * Exit: returns the limb. */
/* @implements 0x00725FC0 ff7 Object::InitRiderLimb */
int Object::InitRiderLimb(void)
{
    return (int)this;
}

/* WHAT IT DOES: Fills a limb of the rider's model from its entry in the table.
 * HOW: The entry names three small matrices whose cells are whole numbers of 4096 to 1. Each is
 *      turned into floats and written as a matrix of four rows: the direction of the limb, the
 *      matrix before its own turn and the matrix after it. The two limbs it hangs on, its
 *      length and the mark that it has no length are copied too.
 * Entry: this = the limb; the entry of the table.
 * Exit: the limb is filled. */
/* @implements 0x00725FCE ff7 Object::ReadRiderLimb */
void Object::ReadRiderLimb(RiderLimbEntry *entry)
{
    RiderAfterCells *afterCells;
    float after00Held;
    float oneAfter01;
    float after02Held;
    int after03Here;
    float cBA;
    float after11;
    float after12Now;
    int ownAfter13;
    float after20Held;
    float ownCCB;
    float after22Held;
    int theAfter23;
    int myAfter30;
    int curAfter31;
    int after32Now;
    int cDDNow;
    RiderBeforeCells *beforeCellsRef;
    float theBefore00;
    float curBefore01;
    float curBAC;
    int bAD;
    float before10Used;
    float ownBefore11;
    float before12;
    int theBBD;
    float bCAHere;
    float thisBefore21;
    float before22Here;
    int before23;
    int oneBefore30;
    int before31Held;
    int before32Kept;
    int bDD;
    RiderAxisCells *ownAxis;
    float aAA;
    float aABHeld;
    float axis02Value;
    int myAxis03;
    float aBAKept;
    float axis11;
    float curAxis12;
    int theAxis13;
    float theACA;
    float thisACB;
    float thisAxis22;
    int thisAxis23;
    int axis30Used;
    int aDB;
    int axis32;
    int myAxis33;
    int afterFirstKept[16];
    int afterCopy[16];
    int theBeforeFirst[16];
    int thisBeforeSecond[16];
    int axisFirst[16];
    int axisCopy[16];

    ownAxis = entry->axis;
    aAA = (float)ownAxis->cell00 / 4096.0f;
    aABHeld = (float)ownAxis->cell01 / 4096.0f;
    axis02Value = (float)ownAxis->cell02 / 4096.0f;
    myAxis03 = 0;
    aBAKept = (float)ownAxis->cell10 / 4096.0f;
    axis11 = (float)ownAxis->cell11 / 4096.0f;
    curAxis12 = (float)ownAxis->cell12 / 4096.0f;
    theAxis13 = 0;
    theACA = (float)ownAxis->cell20 / 4096.0f;
    thisACB = (float)ownAxis->cell21 / 4096.0f;
    thisAxis22 = (float)ownAxis->cell22 / 4096.0f;
    thisAxis23 = 0;
    axis30Used = 0;
    aDB = 0;
    axis32 = 0;
    myAxis33 = 0x3f800000;
    *(Block64 *)axisFirst = *(Block64 *)&aAA;
    *(Block64 *)axisCopy = *(Block64 *)axisFirst;
    *(Block64 *)((char *)this + 12) = *(Block64 *)axisCopy;
    ((RiderLimbValues *)this)->placeParent = entry->placeParent;
    beforeCellsRef = entry->before;
    theBefore00 = (float)beforeCellsRef->cell00 / 4096.0f;
    curBefore01 = (float)beforeCellsRef->cell01 / 4096.0f;
    curBAC = (float)beforeCellsRef->cell02 / 4096.0f;
    bAD = 0;
    before10Used = (float)beforeCellsRef->cell10 / 4096.0f;
    ownBefore11 = (float)beforeCellsRef->cell11 / 4096.0f;
    before12 = (float)beforeCellsRef->cell12 / 4096.0f;
    theBBD = 0;
    bCAHere = (float)beforeCellsRef->cell20 / 4096.0f;
    thisBefore21 = (float)beforeCellsRef->cell21 / 4096.0f;
    before22Here = (float)beforeCellsRef->cell22 / 4096.0f;
    before23 = 0;
    oneBefore30 = 0;
    before31Held = 0;
    before32Kept = 0;
    bDD = 0x3f800000;
    *(Block64 *)theBeforeFirst = *(Block64 *)&theBefore00;
    *(Block64 *)thisBeforeSecond = *(Block64 *)theBeforeFirst;
    *(Block64 *)((char *)this + 76) = *(Block64 *)thisBeforeSecond;
    ((RiderLimbValues *)this)->turnParent = entry->turnParent;
    afterCells = entry->after;
    after00Held = (float)afterCells->cell00 / 4096.0f;
    oneAfter01 = (float)afterCells->cell01 / 4096.0f;
    after02Held = (float)afterCells->cell02 / 4096.0f;
    after03Here = 0;
    cBA = (float)afterCells->cell10 / 4096.0f;
    after11 = (float)afterCells->cell11 / 4096.0f;
    after12Now = (float)afterCells->cell12 / 4096.0f;
    ownAfter13 = 0;
    after20Held = (float)afterCells->cell20 / 4096.0f;
    ownCCB = (float)afterCells->cell21 / 4096.0f;
    after22Held = (float)afterCells->cell22 / 4096.0f;
    theAfter23 = 0;
    myAfter30 = 0;
    curAfter31 = 0;
    after32Now = 0;
    cDDNow = 0x3f800000;
    *(Block64 *)afterFirstKept = *(Block64 *)&after00Held;
    *(Block64 *)afterCopy = *(Block64 *)afterFirstKept;
    *(Block64 *)((char *)this + 140) = *(Block64 *)afterCopy;
    ((RiderLimbValues *)this)->length = (float)entry->length;
    ((RiderLimbValues *)this)->hasNoLength = entry->hasNoLength ? 1 : 0;
}

/* WHAT IT DOES: Turns the 209 poses of the rider into angles the program can use.
 * HOW: Takes memory for each pose and writes three angles for every limb. The table holds them
 *      as 4096 steps to a circle; they are multiplied by 0.0015339808 to make them radians.
 * Entry: this = the model, its kind and number of limbs set.
 * Exit: the list of poses is filled. */
/* @implements 0x0072656D ff7 Object::ReadRiderPoses */
void Object::ReadRiderPoses(void)
{
    int limb;
    PsxShortVector *source;
    int pose;

    ((RiderPoseOwner *)this)->poses = (int *)AllocSnowboardMemory(836);
    for (pose = 0; pose < 209; pose++) {
        ((RiderPoseOwner *)this)->poses[pose] = (int)AllocSnowboardMemory(((RiderPoseOwner *)this)->limbCount * 12);
        source = (PsxShortVector *)(riderPoseTables[((RiderPoseOwner *)this)->kind] + pose * riderPoseSizes[((RiderPoseOwner *)this)->kind] * 4);
        for (limb = 0; limb < ((RiderPoseOwner *)this)->limbCount; limb++) {
            *(float *)((char *)((RiderPoseOwner *)this)->poses[pose] + limb * 12) = (float)source->x * 0.0015339808f;
            *(float *)((char *)((RiderPoseOwner *)this)->poses[pose] + limb * 12 + 4) = (float)source->y * 0.0015339808f;
            *(float *)((char *)((RiderPoseOwner *)this)->poses[pose] + limb * 12 + 8) = (float)source->z * 0.0015339808f;
            *(int *)&source += 6;
        }
    }
}

/* WHAT IT DOES: Makes the model of the rider.
 * HOW: Takes the number of limbs of the kind from riderLimbCounts, takes memory for their
 *      matrices, places and turns, and gives each limb its entry of 20 bytes of
 *      riderLimbTables. If a constructor throws, the memory it was to fill is freed by code the
 *      compiler adds.
 * Entry: this = the model; the kind of rider.
 * Exit: every limb is at its start and ReadRiderPoses has read the poses. */
/* @implements 0x0072669B ff7 Object::SetupRiderModel */
void Object::SetupRiderModel(int riderKind)
{
    int limbNo;

    ((RiderModel *)this)->kind = riderKind;
    ((RiderModel *)this)->place[0] = 0;
    ((RiderModel *)this)->place[1] = 0;
    ((RiderModel *)this)->place[2] = 0;
    ((RiderModel *)this)->placeFrom = *(Block12 *)((RiderModel *)this)->place;
    ((RiderModel *)this)->placeTo = *(Block12 *)((RiderModel *)this)->place;
    ((RiderModel *)this)->limbCount = riderLimbCounts[riderKind];
    ((RiderModel *)this)->spareMatrices = AllocSnowboardMemory(((RiderModel *)this)->limbCount * 64);
    ((RiderModel *)this)->limbMatrices = AllocSnowboardMemory(((RiderModel *)this)->limbCount * 64);
    ((RiderModel *)this)->limbPlaces = AllocSnowboardMemory(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turn = (Block12 *)AllocSnowboardMemory(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turnFrom = (Block12 *)AllocSnowboardMemory(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turnTo = (Block12 *)AllocSnowboardMemory(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->limb = new RiderLimb[((RiderModel *)this)->limbCount];
    for (limbNo = 0; limbNo < ((RiderModel *)this)->limbCount; limbNo++) {
        ((RiderModel *)this)->turn[limbNo] = riderZeroTurn;
        ((RiderModel *)this)->turnFrom[limbNo] = riderZeroTurn;
        ((RiderModel *)this)->turnTo[limbNo] = riderZeroTurn;
        ((Object *)&((RiderModel *)this)->limb[limbNo])->ReadRiderLimb(&riderLimbTables[riderKind][limbNo]);
    }
    ((RiderModel *)this)->partCount = riderPartCounts[riderKind];
    ((RiderModel *)this)->partPlaces = AllocSnowboardMemory(((RiderModel *)this)->partCount * 12);
    ((RiderModel *)this)->partTable = riderPartTables[riderKind];
    this->ReadRiderPoses();
}

/* WHAT IT DOES: Frees all memory of the rider's model.
 * HOW: Frees the 209 poses, the list of them, and then the places, limbs, turns and matrices,
 *      and clears the pointers.
 * Entry: this = the model.
 * Exit: the model holds nothing. */
/* @implements 0x00726953 ff7 Object::FreeRiderModel */
void Object::FreeRiderModel(void)
{
    int limbMatricesNow;
    int world_matrices;
    int places;
    int turns;
    int turnsFromCur;
    int toMemoryKept;
    int limbs;
    int parts;
    int *poses;
    int poseMemory;
    int pose;

    for (pose = 0; pose < 209; pose++) {
        poseMemory = ((RiderModelMemory *)this)->poses[pose];
        FreeSnowboardMemory(poseMemory);
    }
    poses = ((RiderModelMemory *)this)->poses;
    FreeSnowboardMemory((int)poses);
    parts = ((RiderModelMemory *)this)->partPlaces;
    FreeSnowboardMemory(parts);
    limbs = ((RiderModelMemory *)this)->limbs;
    FreeSnowboardMemory(limbs);
    toMemoryKept = ((RiderModelMemory *)this)->turnTo;
    FreeSnowboardMemory(toMemoryKept);
    turnsFromCur = ((RiderModelMemory *)this)->turnFrom;
    FreeSnowboardMemory(turnsFromCur);
    turns = ((RiderModelMemory *)this)->turn;
    FreeSnowboardMemory(turns);
    places = ((RiderModelMemory *)this)->limbPlaces;
    FreeSnowboardMemory(places);
    world_matrices = ((RiderModelMemory *)this)->limbMatrices;
    FreeSnowboardMemory(world_matrices);
    limbMatricesNow = ((RiderModelMemory *)this)->spareMatrices;
    FreeSnowboardMemory(limbMatricesNow);
    ((RiderModelMemory *)this)->poses = 0;
    ((RiderModelMemory *)this)->partPlaces = 0;
    ((RiderModelMemory *)this)->limbs = 0;
    ((RiderModelMemory *)this)->turnTo = 0;
    ((RiderModelMemory *)this)->turnFrom = 0;
    ((RiderModelMemory *)this)->turn = 0;
    ((RiderModelMemory *)this)->limbPlaces = 0;
    ((RiderModelMemory *)this)->limbMatrices = 0;
    ((RiderModelMemory *)this)->spareMatrices = 0;
}

/* WHAT IT DOES: The destructor of the rider's model.
 * HOW: Calls FreeRiderModel.
 * Entry: this = the model.
 * Exit: nothing. */
/* @implements 0x00726AAF ff7 Object::CloseRiderModel */
void Object::CloseRiderModel(void)
{
    this->FreeRiderModel();
}

/* WHAT IT DOES: Copies the turns of all limbs from one list to another.
 * HOW: Three values for each limb of the model.
 * Entry: this = the model; the list to read; the list to write.
 * Exit: nothing. */
/* @implements 0x00726AC2 ff7 Object::CopyRiderTurns */
void Object::CopyRiderTurns(RiderTurnSource *source, RiderTurnTarget *target)
{
    int limb;

    for (limb = 0; limb < ((RiderLimbTotal *)this)->limbCount; limb++) {
        target[limb].turnX = source[limb].turnX;
        target[limb].turnY = source[limb].turnY;
        target[limb].turnZ = source[limb].turnZ;
    }
}

/* WHAT IT DOES: Sets the pose from which a blend begins.
 * HOW: Copies the turns of the pose to the first of the two lists and keeps the place of the
 *      model as the place to begin from.
 * Entry: this = the model; the pose.
 * Exit: nothing. */
/* @implements 0x00726B3E ff7 Object::SetRiderStartPose */
void Object::SetRiderStartPose(int pose)
{
    this->CopyRiderTurns((RiderTurnSource *)((RiderPoseStart *)this)->poses[pose], ((RiderPoseStart *)this)->turnFrom);
    *(Block12 *)((char *)this + 48) = *(Block12 *)((char *)this + 36);
}

/* WHAT IT DOES: A curve that goes on evenly.
 * HOW: Returns the value as it is.
 * Entry: how far, 0 to 1.
 * Exit: returns how far on the curve, 0 to 1. */
/* @implements 0x00726B83 ff7 RiderCurveStraight */
float RiderCurveStraight(float part)
{
    return part;
}

/* WHAT IT DOES: A curve that starts slowly and ends slowly.
 * HOW: The sine from minus a quarter turn to a quarter turn, moved to lie between 0 and 1.
 * Entry: how far, 0 to 1.
 * Exit: returns how far on the curve, 0 to 1. */
/* @implements 0x00726B8B ff7 RiderCurveSoftEnds */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float RiderCurveSoftEnds(float part)
{
    float sine;

    sine = sin((double)((part - 0.5f) * 3.1415927f));
    return (sine + 1.0f) * 0.5f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives a curve that starts slowly and ends fast.
 * HOW: One less the sine of half of the value plus one, in half turns.
 * Entry: how far, 0 to 1.
 * Exit: returns how far on the curve, 0 to 1. */
/* @implements 0x00726BB6 ff7 RiderCurveSlowStart */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float RiderCurveSlowStart(float part)
{
    return 1.0f - sinf((part + 1.0f) * 0.5f * 3.1415927f);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: A curve that starts fast and ends slowly.
 * HOW: Minus the sine of the value plus two, in quarter turns.
 * Entry: how far, 0 to 1.
 * Exit: returns how far on the curve, 0 to 1. */
/* @implements 0x00726BE1 ff7 RiderCurveSlowEnd */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float RiderCurveSlowEnd(float part)
{
    float height;
    float angle;

    angle = (part + 2.0f) * 1.570796326795;
    height = sin((double)angle);
    return -height;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Starts to move the rider's model from the pose it is in to another one.
 * HOW: Copies the turns and the place of now as the start and those of the pose as the goal,
 *      and keeps the time and the curve.
 * Entry: this = the model; the pose; the time in frames; the number of the curve.
 * Exit: nothing. */
/* @implements 0x00726C07 ff7 Object::StartRiderPose */
void Object::StartRiderPose(int pose, int frames, int curve)
{
    this->CopyRiderTurns(((RiderPoseMove *)this)->turn, ((RiderPoseMove *)this)->turnFrom);
    this->CopyRiderTurns((RiderTurnSource *)((RiderPoseMove *)this)->poses[pose], ((RiderPoseMove *)this)->turnTo);
    *(Block12 *)((char *)this + 48) = *(Block12 *)((char *)this + 36);
    *(Block12 *)((char *)this + 60) = *(Block12 *)((char *)riderPosePlaces[((RiderPoseMove *)this)->kind] + pose * 12);
    ((RiderPoseMove *)this)->timeWhole = (float)frames;
    ((RiderPoseMove *)this)->timeLeft = (float)frames;
    ((RiderPoseMove *)this)->curve = riderPoseCurves[curve];
}

/* WHAT IT DOES: Goes one step on from one pose to another.
 * HOW: The time left gets smaller by the time given, or by 2 when that is not between 0 and 8.
 *      The curve turns the part of the time that has passed into the part of the way.
 * Entry: this = the model; the time that has passed.
 * Exit: the turns of the limbs and the place are between the two poses; nothing is done when no
 *        time is left. */
/* @implements 0x00726CAF ff7 Object::MoveRiderPose */
void Object::MoveRiderPose(float timePassed)
{
    int limb;
    float part;

    if (((RiderPoseMotion *)this)->timeLeft == 0.0f) {
        return;
    }
    if (timePassed > 8.0f || timePassed <= 0.0f) {
        timePassed = 2.0f;
    }
    ((RiderPoseMotion *)this)->timeLeft -= timePassed;
    if (((RiderPoseMotion *)this)->timeLeft < 0.0f) {
        ((RiderPoseMotion *)this)->timeLeft = 0.0f;
    }
    part = ((float (*)(float))((RiderPoseMotion *)this)->curve)((((RiderPoseMotion *)this)->timeWhole - ((RiderPoseMotion *)this)->timeLeft) / ((RiderPoseMotion *)this)->timeWhole);
    if (part < 0.0f) {
        part = 0.0f;
    }
    if (part > 1.0f) {
        part = 1.0f;
    }
    for (limb = 0; limb < ((RiderPoseMotion *)this)->limbCount; limb++) {
        ((FloatVector *)((RiderPoseMotion *)this)->turn)[limb].x = ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].x + (((FloatVector *)((RiderPoseMotion *)this)->turnTo)[limb].x - ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].x) * part;
        ((FloatVector *)((RiderPoseMotion *)this)->turn)[limb].y = ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].y + (((FloatVector *)((RiderPoseMotion *)this)->turnTo)[limb].y - ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].y) * part;
        ((FloatVector *)((RiderPoseMotion *)this)->turn)[limb].z = ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].z + (((FloatVector *)((RiderPoseMotion *)this)->turnTo)[limb].z - ((FloatVector *)((RiderPoseMotion *)this)->turnFrom)[limb].z) * part;
    }
    ((RiderPoseMotion *)this)->placeX = ((RiderPoseMotion *)this)->fromX + (((RiderPoseMotion *)this)->toX - ((RiderPoseMotion *)this)->fromX) * part;
    ((RiderPoseMotion *)this)->placeY = ((RiderPoseMotion *)this)->fromY + (((RiderPoseMotion *)this)->toY - ((RiderPoseMotion *)this)->fromY) * part;
    ((RiderPoseMotion *)this)->placeZ = ((RiderPoseMotion *)this)->fromZ + (((RiderPoseMotion *)this)->toZ - ((RiderPoseMotion *)this)->fromZ) * part;
}

/* WHAT IT DOES: Puts the model between two poses.
 * HOW: Every turn of every limb and the place are taken in a straight line between the two.
 * Entry: this = the model; the first pose, below 0 for the one kept in the model; the second
 *        pose; how far, 0 to 1.
 * Exit: nothing. */
/* @implements 0x00726EBB ff7 Object::BlendRiderPoses */
void Object::BlendRiderPoses(int firstPose, int secondPose, float blend)
{
    FloatVector *secondPlace;
    FloatVector *second;
    int myLimb;
    FloatVector *theFirstPlace;
    float progress;
    FloatVector *first;

    first = firstPose < 0 ? ((RiderPoseBlend *)this)->turnFrom : (FloatVector *)((RiderPoseBlend *)this)->poses[firstPose];
    second = (FloatVector *)((RiderPoseBlend *)this)->poses[secondPose];
    progress = blend;
    for (myLimb = 0; myLimb < ((RiderPoseBlend *)this)->limbCount; myLimb++) {
        ((FloatVector *)((RiderPoseBlend *)this)->turn)[myLimb].x = first[myLimb].x + (second[myLimb].x - first[myLimb].x) * progress;
        ((FloatVector *)((RiderPoseBlend *)this)->turn)[myLimb].y = first[myLimb].y + (second[myLimb].y - first[myLimb].y) * progress;
        ((FloatVector *)((RiderPoseBlend *)this)->turn)[myLimb].z = first[myLimb].z + (second[myLimb].z - first[myLimb].z) * progress;
    }
    theFirstPlace = firstPose < 0 ? (FloatVector *)((int)this + 48) : (FloatVector *)(riderPosePlaces[((RiderPoseBlend *)this)->kind] + firstPose * 12);
    secondPlace = (FloatVector *)(riderPosePlaces[((RiderPoseBlend *)this)->kind] + secondPose * 12);
    ((RiderPoseBlend *)this)->placeX = theFirstPlace->x + (secondPlace->x - theFirstPlace->x) * progress;
    ((RiderPoseBlend *)this)->placeY = theFirstPlace->y + (secondPlace->y - theFirstPlace->y) * progress;
    ((RiderPoseBlend *)this)->placeZ = theFirstPlace->z + (secondPlace->z - theFirstPlace->z) * progress;
}

/* WHAT IT DOES: Works out where every limb of the model is, and draws the parts of the model.
 * HOW: The matrix of a limb is its turns about z, x and y between its two fixed matrices, times
 *      the matrix of the limb it hangs on. The places of the limbs are added up in the same
 *      way, each a limb's length along its direction. Lengths are taken as an eighth, the
 *      finished places as a sixteenth, and the model stands 1031 units above its place. Each
 *      part is then drawn with the matrix of its limb at the place of the limb it names, turned
 *      half round about x.
 * Entry: this = the model; the matrix of the whole model.
 * Exit: the matrices and places of the limbs and the places of the parts are set. */
/* @implements 0x0072706E ff7 Object::DrawRiderModel */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::DrawRiderModel(int riderMatrix)
{
    Matrix4 *flipMatrix;
    float flipSineUsed;
    float thisFlipCosine;
    float myAngleY;
    Matrix4 *matrixYUsed;
    float sineY;
    float curCosineY;
    float myAngleX;
    Matrix4 *aroundXUsed;
    float sineX;
    float cosineXHere;
    float angleZ;
    Matrix4 *matrixZ;
    float ownSineZ;
    float thisCosineZ;
    int partNo;
    int placeLimbHere;
    int placedPart;
    int scaleXHere;
    int scaleYNow;
    int scale_z_cur;
    int placeParent;
    int curAddedLimb;
    int turnParent;
    int nextLimb;
    int myLimb;
    int firstMatrix[16];
    float thePartX;
    float partYUsed;
    float placeZ;
    int turned[16];
    float reachX;
    float reachYHeld;
    float alongZ;
    int drawMatrix[12];
    int drawXNow;
    int drawYWord;
    int lastZ;
    int unusedNow;
    int modelMatrixSpace[12];
    float modelX;
    float curModelY;
    float modelZ;
    int spareVar;

    for (myLimb = 0; myLimb < ((RiderModelDrawing *)this)->limbCount; myLimb++) {
        *(int *)&angleZ = ((RiderLimbTurn *)((RiderModelDrawing *)this)->turn)[myLimb].turnZ;
        matrixZ = (Matrix4 *)drawMatrix;
        ownSineZ = sinf(angleZ);
        thisCosineZ = cosf(angleZ);
        *(int *)&matrixZ->m00 = *(int *)&thisCosineZ;
        matrixZ->m01 = -ownSineZ;
        *(int *)&matrixZ->m02 = 0;
        matrixZ->m03 = 0;
        *(int *)&matrixZ->m10 = *(int *)&ownSineZ;
        *(int *)&matrixZ->m11 = *(int *)&thisCosineZ;
        *(int *)&matrixZ->m12 = 0;
        matrixZ->m13 = 0;
        *(int *)&matrixZ->m20 = 0;
        *(int *)&matrixZ->m21 = 0;
        *(int *)&matrixZ->m22 = 0x3f800000;
        matrixZ->m23 = 0;
        *(int *)&matrixZ->m30 = 0;
        *(int *)&matrixZ->m31 = 0;
        *(int *)&matrixZ->m32 = 0;
        matrixZ->m33 = 0x3f800000;
        *(int *)&myAngleX = ((RiderLimbTurn *)((RiderModelDrawing *)this)->turn)[myLimb].turnX;
        aroundXUsed = (Matrix4 *)turned;
        sineX = sinf(myAngleX);
        cosineXHere = cosf(myAngleX);
        *(int *)&aroundXUsed->m00 = 0x3f800000;
        *(int *)&aroundXUsed->m01 = 0;
        *(int *)&aroundXUsed->m02 = 0;
        aroundXUsed->m03 = 0;
        *(int *)&aroundXUsed->m10 = 0;
        *(int *)&aroundXUsed->m11 = *(int *)&cosineXHere;
        aroundXUsed->m12 = -sineX;
        aroundXUsed->m13 = 0;
        *(int *)&aroundXUsed->m20 = 0;
        *(int *)&aroundXUsed->m21 = *(int *)&sineX;
        *(int *)&aroundXUsed->m22 = *(int *)&cosineXHere;
        aroundXUsed->m23 = 0;
        *(int *)&aroundXUsed->m30 = 0;
        *(int *)&aroundXUsed->m31 = 0;
        *(int *)&aroundXUsed->m32 = 0;
        aroundXUsed->m33 = 0x3f800000;
        MultiplyRotation((int)drawMatrix, (int)turned, (int)firstMatrix);
        *(int *)&myAngleY = ((RiderLimbTurn *)((RiderModelDrawing *)this)->turn)[myLimb].turnY;
        matrixYUsed = (Matrix4 *)turned;
        sineY = sinf(myAngleY);
        curCosineY = cosf(myAngleY);
        *(int *)&matrixYUsed->m00 = *(int *)&curCosineY;
        *(int *)&matrixYUsed->m01 = 0;
        *(int *)&matrixYUsed->m02 = *(int *)&sineY;
        matrixYUsed->m03 = 0;
        *(int *)&matrixYUsed->m10 = 0;
        *(int *)&matrixYUsed->m11 = 0x3f800000;
        *(int *)&matrixYUsed->m12 = 0;
        matrixYUsed->m13 = 0;
        matrixYUsed->m20 = -sineY;
        *(int *)&matrixYUsed->m21 = 0;
        *(int *)&matrixYUsed->m22 = *(int *)&curCosineY;
        matrixYUsed->m23 = 0;
        *(int *)&matrixYUsed->m30 = 0;
        *(int *)&matrixYUsed->m31 = 0;
        *(int *)&matrixYUsed->m32 = 0;
        matrixYUsed->m33 = 0x3f800000;
        MultiplyRotation((int)firstMatrix, (int)turned, (int)drawMatrix);
        MultiplyRotation(((RiderModelDrawing *)this)->limbs + myLimb * 204 + 76, (int)drawMatrix, (int)turned);
        MultiplyRotation((int)turned, ((RiderModelDrawing *)this)->limbs + myLimb * 204 + 140, ((RiderModelDrawing *)this)->limbMatrices + myLimb * 64);
    }
    reachX = 0.0f;
    reachYHeld = 0.0f;
    for (nextLimb = 0; nextLimb < ((RiderModelDrawing *)this)->limbCount; nextLimb++) {
        turnParent = ((RiderLimbJoint *)((RiderModelDrawing *)this)->limbs)[nextLimb].turnParent;
        if (turnParent >= 0 && turnParent < nextLimb) {
            MultiplyRotation(((RiderModelDrawing *)this)->limbMatrices + turnParent * 64, ((RiderModelDrawing *)this)->limbMatrices + nextLimb * 64, (int)drawMatrix);
            *(Block64 *)((char *)((RiderModelDrawing *)this)->limbMatrices + nextLimb * 64) = *(Block64 *)drawMatrix;
        }
        if (!((RiderLimbJoint *)((RiderModelDrawing *)this)->limbs)[nextLimb].hasNoLength) {
            MultiplyRotation(((RiderModelDrawing *)this)->limbMatrices + nextLimb * 64, ((RiderModelDrawing *)this)->limbs + nextLimb * 204 + 12, (int)drawMatrix);
            alongZ = ((RiderLimbJoint *)((RiderModelDrawing *)this)->limbs)[nextLimb].length * 0.125f;
            RotateVectorBack((int)drawMatrix, (int)&reachX, ((RiderModelDrawing *)this)->limbPlaces + nextLimb * 12);
        }
    }
    for (curAddedLimb = 0; curAddedLimb < ((RiderModelDrawing *)this)->limbCount; curAddedLimb++) {
        placeParent = ((RiderLimbJoint *)((RiderModelDrawing *)this)->limbs)[curAddedLimb].placeParent;
        if (placeParent >= 0 && placeParent < curAddedLimb) {
            ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[curAddedLimb].x += ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[placeParent].x;
            ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[curAddedLimb].y += ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[placeParent].y;
            ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[curAddedLimb].z += ((FloatVector *)((RiderModelDrawing *)this)->limbPlaces)[placeParent].z;
        }
    }
    scaleXHere = 0x3f800000;
    scaleYNow = -0x40800000;
    scale_z_cur = -0x40800000;
    *(Block64 *)modelMatrixSpace = *(Block64 *)riderMatrix;
    RotateVectorBack((int)modelMatrixSpace, (int)this + 36, (int)&reachX);
    reachYHeld -= 1031.0f;
    MakeScaleMatrix((DrawVertex *)&scaleXHere, (Matrix4 *)turned);
    MultiplyRotation((int)modelMatrixSpace, (int)turned, (int)drawMatrix);
    thePartX = reachX * 0.0625f + modelX;
    partYUsed = reachYHeld * 0.0625f + curModelY;
    placeZ = alongZ * 0.0625f + modelZ;
    for (placedPart = 0; placedPart < ((RiderModelDrawing *)this)->partCount; placedPart++) {
        placeLimbHere = ((RiderPartEntry *)((RiderModelDrawing *)this)->partTable)[placedPart].placeLimb;
        if (((RiderPartEntry *)((RiderModelDrawing *)this)->partTable)[placedPart].placeLimb >= 0) {
            RotateVectorBack((int)drawMatrix, ((RiderModelDrawing *)this)->limbPlaces + placeLimbHere * 12, ((RiderModelDrawing *)this)->partPlaces + placedPart * 12);
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].x += thePartX;
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].y += partYUsed;
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].z += placeZ;
        } else {
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].x = thePartX;
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].y = partYUsed;
            ((FloatVector *)((RiderModelDrawing *)this)->partPlaces)[placedPart].z = placeZ;
        }
    }
    for (partNo = 0; partNo < ((RiderModelDrawing *)this)->partCount; partNo++) {
        flipMatrix = (Matrix4 *)firstMatrix;
        flipSineUsed = sinf(3.1415927f);
        thisFlipCosine = cosf(3.1415927f);
        *(int *)&flipMatrix->m00 = 0x3f800000;
        *(int *)&flipMatrix->m01 = 0;
        *(int *)&flipMatrix->m02 = 0;
        flipMatrix->m03 = 0;
        *(int *)&flipMatrix->m10 = 0;
        *(int *)&flipMatrix->m11 = *(int *)&thisFlipCosine;
        flipMatrix->m12 = -flipSineUsed;
        flipMatrix->m13 = 0;
        *(int *)&flipMatrix->m20 = 0;
        *(int *)&flipMatrix->m21 = *(int *)&flipSineUsed;
        *(int *)&flipMatrix->m22 = *(int *)&thisFlipCosine;
        flipMatrix->m23 = 0;
        *(int *)&flipMatrix->m30 = 0;
        *(int *)&flipMatrix->m31 = 0;
        *(int *)&flipMatrix->m32 = 0;
        flipMatrix->m33 = 0x3f800000;
        MultiplyRotation(((RiderModelDrawing *)this)->limbMatrices + ((RiderPartEntry *)((RiderModelDrawing *)this)->partTable)[partNo].turnLimb * 64, (int)firstMatrix, (int)turned);
        MultiplyRotation((int)firstMatrix, (int)turned, (int)drawMatrix);
        MultiplyRotation((int)modelMatrixSpace, (int)drawMatrix, (int)turned);
        TransposeRotation((Matrix4 *)turned, (Matrix4 *)drawMatrix);
        *(Block12 *)&thePartX = *(Block12 *)((char *)((RiderModelDrawing *)this)->partPlaces + partNo * 12);
        KeepMatrixRotation((Matrix4 *)turned);
        drawXNow = *(int *)&thePartX;
        drawYWord = *(int *)&partYUsed;
        lastZ = *(int *)&placeZ;
        ((Object *)((RiderModelDrawing *)this)->parts)->DrawTmdPart((int)drawMatrix, ((RiderPartEntry *)((RiderModelDrawing *)this)->partTable)[partNo].model, ((RiderPartEntry *)((RiderModelDrawing *)this)->partTable)[partNo].drawMode, 0);
    }
    ((Object *)((RiderModelDrawing *)this)->parts)->FlushTmdLists();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the memory of a new in Object::SetupRiderModel when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB520 ff7 by Object::SetupRiderModel */
