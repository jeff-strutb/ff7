/* @flags /Od /Ob1 */
#include "game.h"

/* A block of sequences: how many there are and how long each one is. */
struct Tracks {
    u8 count;
    u8 length[1];
};

/* WHAT IT DOES: Finds the tables of the ten lines beside the road and puts the lines at their
 *      start.
 * HOW: The first eleven words are blocks 4 to 14 of the game file, or 18 to 28 in the minigame.
 *      The first of them says how many sequences there are; their starts are read two bytes at
 *      a time.
 * Entry: this = the lines
 * Exit: every line is ready to read its first entry */
/* @implements 0x0065D6F0 ff7 Object::StartHighwayLines */
void Object::StartHighwayLines(void)
{
    int block;
    int sequence;
    int place;
    int line;

    if (!isHighwayMinigame) {
        ((HighwayLines *)this)->sequences = (u8 *)HighwayBlock(4);
        ((HighwayLines *)this)->firstLine = HighwayBlock(5);
        ((HighwayLines *)this)->secondLine = HighwayBlock(6);
        ((HighwayLines *)this)->thirdLine = HighwayBlock(7);
        ((HighwayLines *)this)->fourthLine = HighwayBlock(8);
        ((HighwayLines *)this)->fifthLine = HighwayBlock(9);
        ((HighwayLines *)this)->sixthLine = HighwayBlock(10);
        ((HighwayLines *)this)->seventhLine = HighwayBlock(11);
        ((HighwayLines *)this)->eighthLine = HighwayBlock(12);
        ((HighwayLines *)this)->ninthLine = HighwayBlock(13);
        ((HighwayLines *)this)->tenthLine = HighwayBlock(14);
    } else {
        ((HighwayLines *)this)->sequences = (u8 *)HighwayBlock(18);
        ((HighwayLines *)this)->firstLine = HighwayBlock(19);
        ((HighwayLines *)this)->secondLine = HighwayBlock(20);
        ((HighwayLines *)this)->thirdLine = HighwayBlock(21);
        ((HighwayLines *)this)->fourthLine = HighwayBlock(22);
        ((HighwayLines *)this)->fifthLine = ((Object *)&highwayData)->FindHighwayBlock(23);
        ((HighwayLines *)this)->sixthLine = ((Object *)&highwayData)->FindHighwayBlock(24);
        ((HighwayLines *)this)->seventhLine = ((Object *)&highwayData)->FindHighwayBlock(25);
        ((HighwayLines *)this)->eighthLine = ((Object *)&highwayData)->FindHighwayBlock(26);
        ((HighwayLines *)this)->ninthLine = ((Object *)&highwayData)->FindHighwayBlock(27);
        ((HighwayLines *)this)->tenthLine = ((Object *)&highwayData)->FindHighwayBlock(28);
    }
    ((HighwayLines *)this)->sequenceCount = *((HighwayLines *)this)->sequences;
    place = ((HighwayLines *)this)->sequenceCount + 1;
    for (sequence = 0; sequence < ((HighwayLines *)this)->sequenceCount; sequence++) {
        block = ((Object *)&highwayData)->FindHighwayBlock(isHighwayMinigame ? 18 : 4);
        *(int *)((char *)this + sequence * 4 + 52) = block + ((HighwayLines *)this)->sequences[place] + ((HighwayLines *)this)->sequences[place + 1] * 256;
        place += 2;
    }
    for (line = 0; line < 10; line++) {
        *(s16 *)((char *)this + line * 2 + 0x440) = 0;
        *(u8 *)((char *)this + line + 0x435) = 1;
    }
}

/* WHAT IT DOES: Reads one step of a sequence of objects.
 * HOW: Each step has 3 bytes; the first is the object, the second is handed out as well, the
 *      third is skipped.
 * Entry: the number of the sequence; the step; the places for the two bytes; a place that is
 *        not used.
 * Exit: returns 0; both bytes are set. */
/* @implements 0x0065DC9C ff7 Object::ReadHighwaySequence */
u8 Object::ReadHighwaySequence(u8 sequenceNumber, u8 stepNumber, u8 *modelResult, u8 *secondResult, int unusedResult)
{
    u8 *stepBytes;

    stepBytes = (u8 *)(((int *)this)[sequenceNumber + 13] + stepNumber * 3);
    *modelResult = *stepBytes;
    stepBytes++;
    *secondResult = *stepBytes;
    stepBytes++;
    return 0;
}

/* WHAT IT DOES: Goes one step on in one of the lines beside the road.
 * HOW: When the line is ready for it the next entry of 12 bytes is read. The step inside the
 *      sequence goes up by one, and after the last step the number of repeats goes down by one;
 *      at none left the line becomes ready again.
 * Entry: this = the lines; lineNumber = the line; modelResult to turnResult = where the results
 *        go
 * Exit: modelResult = the object to put down, 0 for none; sideResult to turnResult = the values
 *        of the entry: the place to the side, the height, the flags and the turn */
/* @implements 0x0065DCF3 ff7 Object::NextHighwayLineObject */
void Object::NextHighwayLineObject(u8 lineNumber, u8 *modelResult, s16 *sideResult, s16 *heightResult, s16 *flagsResult, s16 *turnResult)
{
    int unusedResult;
    int secondByte;
    u8 model;

    if (*(u8 *)((char *)this + lineNumber + 0x435)) {
        ((HighwayLineWork *)this)->entry = (HighwayLineEntry *)(*(int *)((char *)this + lineNumber * 4) + *(s16 *)((char *)this + lineNumber * 2 + 0x440) * 12);
        (*(s16 *)((char *)this + lineNumber * 2 + 0x440))++;
        *(s16 *)((char *)this + lineNumber * 2 + 0x454) = ((HighwayLineWork *)this)->entry->sequenceNumber;
        *(s16 *)((char *)this + lineNumber * 2 + 0x468) = ((HighwayLineWork *)this)->entry->repeats;
        *(s16 *)((char *)this + lineNumber * 2 + 0x47c) = ((HighwayLineWork *)this)->entry->sideways;
        *(s16 *)((char *)this + lineNumber * 2 + 0x490) = ((HighwayLineWork *)this)->entry->height;
        *(s16 *)((char *)this + lineNumber * 2 + 0x4a4) = ((HighwayLineWork *)this)->entry->flags;
        *(s16 *)((char *)this + lineNumber * 2 + 0x4b8) = ((HighwayLineWork *)this)->entry->turn;
        *(u8 *)((char *)this + lineNumber + 0x4d6) = ((Tracks *)((HighwayLineWork *)this)->sequences)->length[((HighwayLineWork *)this)->entry->sequenceNumber];
        *(u8 *)((char *)this + lineNumber + 0x4cc) = 0;
        *(u8 *)((char *)this + lineNumber + 0x435) = 0;
    }
    this->ReadHighwaySequence(*(u8 *)((char *)this + lineNumber * 2 + 0x454), *(u8 *)((char *)this + lineNumber + 0x4cc), &model, (u8 *)&secondByte, (int)&unusedResult);
    (*(u8 *)((char *)this + lineNumber + 0x4cc))++;
    if (*(u8 *)((char *)this + lineNumber + 0x4cc) == *(u8 *)((char *)this + lineNumber + 0x4d6)) {
        *(u8 *)((char *)this + lineNumber + 0x4cc) = 0;
        (*(s16 *)((char *)this + lineNumber * 2 + 0x468))--;
        if (!*(s16 *)((char *)this + lineNumber * 2 + 0x468)) {
            *(u8 *)((char *)this + lineNumber + 0x435) = 1;
        }
    }
    *modelResult = model;
    *sideResult = *(s16 *)((char *)this + lineNumber * 2 + 0x47c);
    *heightResult = *(s16 *)((char *)this + lineNumber * 2 + 0x490);
    *flagsResult = *(s16 *)((char *)this + lineNumber * 2 + 0x4a4);
    *turnResult = *(s16 *)((char *)this + lineNumber * 2 + 0x4b8);
}
