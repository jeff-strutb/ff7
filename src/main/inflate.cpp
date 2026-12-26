#include "game.h"

/* WHAT IT DOES: Unpacks gzip data, such as the entries of the kernel file.
 * HOW: Checks the two bytes of the mark, method 8 and that no flags are set, skips the time and
 *      the two bytes behind it, and unpacks the blocks. The 8 bytes at the end are the checksum
 *      and the size; only the size is compared with what came out. The memory for the decoding
 *      tables, 16384 bytes, lies on the stack of this routine. The loop writes the 8 bytes at
 *      the end into an array of 4 and the one that follows it, which works because the two lie
 *      side by side.
 * Entry: the packed data, where the unpacked bytes go.
 * Exit: returns the number of bytes, or -1 for any error. */
/* @implements 0x0041D270 ff7 UnpackGzip */
int UnpackGzip(u8 *packed, u8 *target)
{
    int wrongMark;
    int storedSize;
    int curTableMemory[4096];
    int byteIndex;
    int result;
    u8 trailerBytes[4];
    u8 sizeBytes[8];

    *(int *)((char *)sizeBytes + 4) = 0;
    storedSize = 0;
    packedBytes = packed;
    unpackedBytes = target;
    packedPlace = 0;
    unpackedCount = 0;
    huffmanStore = (int)curTableMemory;
    if (packedBytes[packedPlace++] != 31) {
        wrongMark = 1;
    } else {
        wrongMark = 0;
    }
    if (wrongMark | packedBytes[packedPlace++] != 139) {
        return -1;
    }
    if (packedBytes[packedPlace++] != 8) {
        return -1;
    }
    if (packedBytes[packedPlace++]) {
        return -1;
    }
    packedPlace++;
    packedPlace++;
    packedPlace++;
    packedPlace++;
    packedPlace++;
    packedPlace++;
    result = InflateBlocks();
    if (result == 3) {
        return -1;
    }
    if (result) {
        return -1;
    }
    for (byteIndex = 0; byteIndex < 8; byteIndex++) {
        trailerBytes[byteIndex] = packedBytes[packedPlace];
        packedPlace++;
    }
    *(int *)((char *)sizeBytes + 4) = trailerBytes[0] | trailerBytes[1] * 256 | (trailerBytes[2] | trailerBytes[3] * 256) << 16;
    storedSize = sizeBytes[0] | sizeBytes[1] * 256 | (sizeBytes[2] | sizeBytes[3] * 256) << 16;
    if (storedSize != unpackedCount) {
        return -1;
    }
    return storedSize;
}

/* WHAT IT DOES: Unpacks all blocks of a gzip file.
 * HOW: Clears the bit buffer and the count of written bytes and takes one block after the other
 *      up to the one marked as the last. Whole bytes that are still in the bit buffer are given
 *      back at the end.
 * Entry: nothing.
 * Exit: returns 0, or the number of the error. */
/* @implements 0x0041D4E0 ff7 InflateBlocks */
int InflateBlocks(void)
{
    int isLast;
    int result;

    unpackedCount = 0;
    inflateBitCount = 0;
    inflateBitBuffer = 0;
    do {
        huffmanEntryCount = 0;
        result = InflateBlock(&isLast);
        if (result) {
            return result;
        }
    } while (!isLast);
    while (inflateBitCount >= 8) {
        inflateBitCount -= 8;
        packedPlace--;
    }
    return 0;
}

/* WHAT IT DOES: Unpacks one block of a gzip file.
 * HOW: The first bit tells whether it is the last block, the next two its kind: 0 plain bytes,
 *      1 the fixed codes, 2 codes of its own.
 * Entry: where the mark of the last block goes.
 * Exit: returns 0, or the number of the error; 2 for a kind that does not exist. */
/* @implements 0x0041D55D ff7 InflateBlock */
int InflateBlock(int *isLast)
{
    u32 bitCount;
    int blockKind;
    u32 bitBufferKept;

    bitBufferKept = inflateBitBuffer;
    bitCount = inflateBitCount;
    while (bitCount < 1) {
        bitBufferKept |= packedBytes[packedPlace] << bitCount;
        packedPlace++;
        bitCount += 8;
    }
    *isLast = bitBufferKept & 1;
    bitBufferKept >>= 1;
    bitCount--;
    while (bitCount < 2) {
        bitBufferKept |= packedBytes[packedPlace] << bitCount;
        packedPlace++;
        bitCount += 8;
    }
    blockKind = bitBufferKept & 3;
    bitBufferKept >>= 2;
    bitCount -= 2;
    inflateBitBuffer = bitBufferKept;
    inflateBitCount = bitCount;
    if (blockKind == 2) {
        return InflateDynamicBlock();
    }
    if (!blockKind) {
        return InflateStoredBlock();
    }
    if (blockKind == 1) {
        return InflateFixedBlock();
    }
    return 2;
}

/* WHAT IT DOES: Copies a block that is not packed.
 * HOW: Goes to the next whole byte, reads the length and the same length with all bits turned
 *      round, compares the two and copies the bytes.
 * Entry: nothing.
 * Exit: returns 0, or 1 when the lengths do not fit together. */
/* @implements 0x0041D667 ff7 InflateStoredBlock */
int InflateStoredBlock(void)
{
    int length;
    u32 bitCount;
    int written;
    u32 curBitBuffer;

    curBitBuffer = inflateBitBuffer;
    bitCount = inflateBitCount;
    written = unpackedCount;
    length = bitCount & 7;
    curBitBuffer >>= length;
    bitCount -= length;
    while (bitCount < 16) {
        curBitBuffer |= packedBytes[packedPlace] << bitCount;
        packedPlace++;
        bitCount += 8;
    }
    length = curBitBuffer & 0xffff;
    curBitBuffer >>= 16;
    bitCount -= 16;
    while (bitCount < 16) {
        curBitBuffer |= packedBytes[packedPlace] << bitCount;
        packedPlace++;
        bitCount += 8;
    }
    if (length != (u16)~curBitBuffer) {
        return 1;
    }
    curBitBuffer >>= 16;
    bitCount -= 16;
    while (length--) {
        while (bitCount < 8) {
            curBitBuffer |= packedBytes[packedPlace] << bitCount;
            packedPlace++;
            bitCount += 8;
        }
        unpackedBytes[written] = curBitBuffer;
        written++;
        curBitBuffer >>= 8;
        bitCount -= 8;
    }
    unpackedCount = written;
    inflateBitBuffer = curBitBuffer;
    inflateBitCount = bitCount;
    return 0;
}

/* WHAT IT DOES: Unpacks a block that uses the fixed codes of the format.
 * HOW: The lengths of the codes are 8 bits for 0 to 143, 9 to 255, 7 to 279 and 8 to 287, and 5
 *      bits for all 30 distances. The tables are built anew for each block. The table of
 *      distances is not full, which is no error here.
 * Entry: nothing.
 * Exit: returns 0, or the number of the error. */
/* @implements 0x0041D7FF ff7 InflateFixedBlock */
int InflateFixedBlock(void)
{
    int codeLengths[288];
    HuffmanTableEntry *distances;
    int literalLookup;
    int result;
    HuffmanTableEntry *literalTableNow;
    int distanceBitsHeld;

    for (result = 0; result < 144; result++) {
        codeLengths[result] = 8;
    }
    for (; result < 256; result++) {
        codeLengths[result] = 9;
    }
    for (; result < 280; result++) {
        codeLengths[result] = 7;
    }
    for (; result < 288; result++) {
        codeLengths[result] = 8;
    }
    literalLookup = 7;
    result = BuildHuffmanTables((u32 *)codeLengths, 288, 257, (s16 *)copyLengthBases, (u8 *)copyLengthExtraBits, (int *)&literalTableNow, &literalLookup);
    if (result) {
        return result;
    }
    for (result = 0; result < 30; result++) {
        codeLengths[result] = 5;
    }
    distanceBitsHeld = 5;
    result = BuildHuffmanTables((u32 *)codeLengths, 30, 0, (s16 *)copyDistanceBases, (u8 *)copyDistanceExtraBits, (int *)&distances, &distanceBitsHeld);
    if (result > 1) {
        FreeHuffmanTables(literalTableNow);
        return result;
    }
    if (InflateCodes(literalTableNow, (int)distances, literalLookup, distanceBitsHeld)) {
        return 1;
    }
    FreeHuffmanTables(literalTableNow);
    FreeHuffmanTables(distances);
    return 0;
}

/* WHAT IT DOES: Builds the tables that decode one Huffman code.
 * HOW: It counts the codes of each length, checks them, sorts the values by length, and writes
 *      linked tables of at most the given number of bits each. An entry holds the operation,
 *      the number of bits, and a value or the next table: 16 and more leads to a further table
 *      with that many bits less 16, 16 at the end is a plain byte, 15 the end of the block,
 *      less than 15 the number of extra bits, 99 an error.
 * Entry: the code lengths, their number, the number of simple values, the base values and the
 *        extra bits for the others, where the table goes, the bits to look up at once.
 * Exit: returns 0 for a full code, 1 for one that is not full, 2 for bad lengths, 3 for no
 *        memory. The bits to look up may have been made fewer or more to suit the code. */
/* @implements 0x0041D991 ff7 BuildHuffmanTables */
int BuildHuffmanTables(u32 *codeLengths, u32 codeCount, u32 simpleCount, s16 *baseValues, u8 *extraBits, int *tablePlace, int *lookupBitsPlace)
{
    int theLengthIndex;
    u32 ownLookupBits;
    int oneCodeLength;
    u32 indexNow;
    u32 tableSize;
    u32 code;
    int thisSpareCodes;
    int oneLevel;
    int theLevelStart;
    int myOffsetStart;
    int offsetsUsed[15];
    int maxLength;
    int thisDecodedBits;
    u32 *offsetPointer;
    u32 codeStep;
    int valuesByLength[287];
    void *tablesBefore;
    int myLevelTables[16];
    int lengthCounts;
    int countsFromOne[16];
    u8 curEntry[4];
    int entryValue;
    int codesLeft;
    HuffmanTableEntry *myTable;
    u32 *theLengthPointer;

    for (theLengthIndex = 0; theLengthIndex < 17; theLengthIndex++) {
        *(int *)((char *)&lengthCounts + theLengthIndex * 4) = 0;
    }
    theLengthPointer = codeLengths;
    code = codeCount;
    do {
        (*(int *)((char *)&lengthCounts + *theLengthPointer * 4))++;
        theLengthPointer++;
        code--;
    } while (code);
    if (lengthCounts == codeCount) {
        *tablePlace = 0;
        *lookupBitsPlace = 0;
        return 0;
    }
    ownLookupBits = *lookupBitsPlace;
    for (indexNow = 1; indexNow <= 16; indexNow++) {
        if (*(int *)((char *)&lengthCounts + indexNow * 4)) {
            break;
        }
    }
    oneCodeLength = indexNow;
    if (ownLookupBits < indexNow) {
        ownLookupBits = indexNow;
    }
    for (code = 16; code; code--) {
        if (*(int *)((char *)&lengthCounts + code * 4)) {
            break;
        }
    }
    maxLength = code;
    if (ownLookupBits > code) {
        ownLookupBits = code;
    }
    *lookupBitsPlace = ownLookupBits;
    for (thisSpareCodes = 1 << indexNow; indexNow < code; indexNow++, thisSpareCodes *= 2) {
        thisSpareCodes -= *(int *)((char *)&lengthCounts + indexNow * 4);
        if (thisSpareCodes < 0) {
            return 2;
        }
    }
    thisSpareCodes -= *(int *)((char *)&lengthCounts + code * 4);
    if (thisSpareCodes < 0) {
        return 2;
    }
    *(int *)((char *)&lengthCounts + code * 4) += thisSpareCodes;
    indexNow = 0;
    myOffsetStart = indexNow;
    theLengthPointer = (u32 *)countsFromOne;
    offsetPointer = (u32 *)offsetsUsed;
    while (--code != 0) {
        indexNow += *theLengthPointer;
        *offsetPointer = indexNow;
        offsetPointer++;
        theLengthPointer++;
    }
    theLengthPointer = codeLengths;
    code = 0;
    do {
        if (indexNow = *theLengthPointer++) {
            valuesByLength[*(int *)((char *)&theLevelStart + indexNow * 4)] = code;
            (*(int *)((char *)&theLevelStart + indexNow * 4))++;
        }
        code++;
    } while (code < codeCount);
    code = 0;
    theLevelStart = code;
    theLengthPointer = (u32 *)valuesByLength;
    oneLevel = -1;
    thisDecodedBits = -ownLookupBits;
    myLevelTables[0] = 0;
    myTable = 0;
    for (tableSize = 0; oneCodeLength <= maxLength; oneCodeLength++) {
        codesLeft = *(int *)((char *)&lengthCounts + oneCodeLength * 4);
        while (codesLeft--) {
            while (oneCodeLength > (int)(thisDecodedBits + ownLookupBits)) {
                oneLevel++;
                thisDecodedBits += ownLookupBits;
                tableSize = maxLength - thisDecodedBits;
                tableSize = tableSize > ownLookupBits ? ownLookupBits : tableSize;
                indexNow = oneCodeLength - thisDecodedBits;
                codeStep = 1 << indexNow;
                if (codeStep > codesLeft + 1) {
                    codeStep -= codesLeft + 1;
                    offsetPointer = (u32 *)((int)&lengthCounts + oneCodeLength * 4);
                    while ((++indexNow) < tableSize) {
                        codeStep *= 2;
                        offsetPointer++;
                        if (codeStep <= *offsetPointer) {
                            break;
                        }
                        codeStep -= *offsetPointer;
                    }
                }
                tableSize = 1 << indexNow;
                myTable = TakeHuffmanMemory(tableSize * 8 + 8);
                if (!myTable) {
                    if (oneLevel) {
                        FreeHuffmanTables((HuffmanTableEntry *)myLevelTables[0]);
                    }
                    return 3;
                }
                huffmanEntryCount = huffmanEntryCount + tableSize + 1;
                *tablePlace = (int)myTable + 8;
                tablePlace = (int *)((int)myTable + 4);
                *tablePlace = 0;
                myTable++;
                myLevelTables[oneLevel] = (int)myTable;
                if (oneLevel) {
                    *(int *)((char *)&theLevelStart + oneLevel * 4) = code;
                    curEntry[1] = ownLookupBits;
                    curEntry[0] = indexNow + 16;
                    entryValue = (int)myTable;
                    indexNow = code >> thisDecodedBits - ownLookupBits;
                    (*(Block8 **)((char *)&tablesBefore + oneLevel * 4))[indexNow] = *(Block8 *)curEntry;
                }
            }
            curEntry[1] = oneCodeLength - thisDecodedBits;
            if ((int)theLengthPointer >= (int)valuesByLength + codeCount * 4) {
                curEntry[0] = 99;
            } else if (*theLengthPointer < simpleCount) {
                curEntry[0] = (*theLengthPointer < 256) + 15;
                *(s16 *)&entryValue = *theLengthPointer;
                theLengthPointer++;
            } else {
                curEntry[0] = *(u8 *)((char *)extraBits + (*theLengthPointer - simpleCount) * 2);
                *(s16 *)&entryValue = baseValues[(*theLengthPointer - simpleCount)];
                theLengthPointer++;
            }
            codeStep = 1 << oneCodeLength - thisDecodedBits;
            for (indexNow = code >> thisDecodedBits; indexNow < tableSize; indexNow += codeStep) {
                ((Block8 *)myTable)[indexNow] = *(Block8 *)curEntry;
            }
            for (indexNow = 1 << oneCodeLength - 1; code & indexNow; indexNow >>= 1) {
                code ^= indexNow;
            }
            code ^= indexNow;
            while ((code & (1 << thisDecodedBits) - 1) != *(int *)((char *)&theLevelStart + oneLevel * 4)) {
                oneLevel--;
                thisDecodedBits -= ownLookupBits;
            }
        }
    }
    return thisSpareCodes && maxLength != 1;
}

/* WHAT IT DOES: Takes memory for a decoding table.
 * HOW: Takes the next words of the store of 4096. When it does not fit, the store starts again
 *      at its beginning and the oldest tables are written over. More than 16384 bytes at once
 *      would never end.
 * Entry: the size in bytes.
 * Exit: returns the memory. */
/* @implements 0x0041E15A ff7 TakeHuffmanMemory */
HuffmanTableEntry *TakeHuffmanMemory(int byteCount)
{
    int words;
    HuffmanTableEntry *table;

    table = 0;
    words = (u32)(byteCount + 3) >> 2;
    if ((u32)(huffmanStoreUsed + words) <= 0x1000) {
        table = (HuffmanTableEntry *)(huffmanStore + huffmanStoreUsed * 4);
        huffmanStoreUsed += words;
    } else {
        huffmanStoreUsed = 0;
        table = TakeHuffmanMemory(byteCount);
    }
    return table;
}

/* WHAT IT DOES: Goes through a chain of decoding tables that is no longer needed. Nothing is
 *      freed.
 * HOW: The entry before each table leads to the next one. The memory is a store that is used
 *      round and round, so there is nothing to give back.
 * Entry: the first table or 0.
 * Exit: returns 0. */
/* @implements 0x0041E1C6 ff7 FreeHuffmanTables */
int FreeHuffmanTables(HuffmanTableEntry *firstTable)
{
    HuffmanTableEntry *nextTable;
    HuffmanTableEntry *table;

    table = firstTable;
    while (table) {
        table--;
        nextTable = (HuffmanTableEntry *)table->nextTable;
        table = nextTable;
    }
    return 0;
}

/* WHAT IT DOES: Unpacks the codes of one block into bytes.
 * HOW: Fills the bit buffer byte by byte until it holds enough bits and looks the code up. A
 *      plain byte is written. A length takes its extra bits, then the code of the distance and
 *      its extra bits follow, and that many bytes are copied one at a time from what was
 *      written before. Nothing checks the size of the output.
 * Entry: the table of bytes and lengths, the table of distances, the bits to look up at once in
 *        each.
 * Exit: returns 0 at the end of the block, or 1 for a code that does not exist. */
/* @implements 0x0041E1F8 ff7 InflateCodes */
int InflateCodes(HuffmanTableEntry *literalTable, int distanceTable, u32 literalBits, u32 distanceBits)
{
    int copyLength;
    int distanceMaskValue;
    u32 bitCount;
    int written;
    int literalMask;
    u32 thisBytesLeft;
    int copySource;
    InflateCodeEntry *myEntry;
    u32 bitBufferHere;

    bitBufferHere = inflateBitBuffer;
    bitCount = inflateBitCount;
    written = unpackedCount;
    literalMask = lowBitMasks[literalBits];
    distanceMaskValue = lowBitMasks[distanceBits];
    for (;;) {
        if (bitCount < literalBits) {
            bitBufferHere |= packedBytes[packedPlace] << bitCount;
            packedPlace++;
            bitCount += 8;
            continue;
        }
        myEntry = (InflateCodeEntry *)((int)literalTable + (bitBufferHere & literalMask) * 8);
        thisBytesLeft = myEntry->operation;
        if (thisBytesLeft > 16) {
            do {
                if (thisBytesLeft == 99) {
                    return 1;
                }
                bitBufferHere >>= myEntry->codeBits;
                bitCount -= myEntry->codeBits;
                thisBytesLeft -= 16;
                while (bitCount < thisBytesLeft) {
                    bitBufferHere |= packedBytes[packedPlace] << bitCount;
                    packedPlace++;
                    bitCount += 8;
                }
                myEntry = (InflateCodeEntry *)(myEntry->valueOrTable + (bitBufferHere & lowBitMasks[thisBytesLeft]) * 8);
                thisBytesLeft = myEntry->operation;
            } while (thisBytesLeft > 16);
        }
        bitBufferHere >>= myEntry->codeBits;
        bitCount -= myEntry->codeBits;
        if (thisBytesLeft == 16) {
            unpackedBytes[written] = myEntry->valueOrTable;
            written++;
        } else {
            if (thisBytesLeft == 15) {
                break;
            }
            while (bitCount < thisBytesLeft) {
                bitBufferHere |= packedBytes[packedPlace] << bitCount;
                packedPlace++;
                bitCount += 8;
            }
            copyLength = *(u16 *)((char *)myEntry + 4) + (bitBufferHere & lowBitMasks[thisBytesLeft]);
            bitBufferHere >>= thisBytesLeft;
            bitCount -= thisBytesLeft;
            while (bitCount < distanceBits) {
                bitBufferHere |= packedBytes[packedPlace] << bitCount;
                packedPlace++;
                bitCount += 8;
            }
            myEntry = (InflateCodeEntry *)(distanceTable + (bitBufferHere & distanceMaskValue) * 8);
            thisBytesLeft = myEntry->operation;
            if (thisBytesLeft > 16) {
                do {
                    if (thisBytesLeft == 99) {
                        return 1;
                    }
                    bitBufferHere >>= myEntry->codeBits;
                    bitCount -= myEntry->codeBits;
                    thisBytesLeft -= 16;
                    while (bitCount < thisBytesLeft) {
                        bitBufferHere |= packedBytes[packedPlace] << bitCount;
                        packedPlace++;
                        bitCount += 8;
                    }
                    myEntry = (InflateCodeEntry *)(myEntry->valueOrTable + (bitBufferHere & lowBitMasks[thisBytesLeft]) * 8);
                    thisBytesLeft = myEntry->operation;
                } while (thisBytesLeft > 16);
            }
            bitBufferHere >>= myEntry->codeBits;
            bitCount -= myEntry->codeBits;
            while (bitCount < thisBytesLeft) {
                bitBufferHere |= packedBytes[packedPlace] << bitCount;
                packedPlace++;
                bitCount += 8;
            }
            copySource = written - *(u16 *)((char *)myEntry + 4) - (bitBufferHere & lowBitMasks[thisBytesLeft]);
            bitBufferHere >>= thisBytesLeft;
            bitCount -= thisBytesLeft;
            thisBytesLeft = copyLength;
            if (thisBytesLeft) {
                do {
                    unpackedBytes[written] = unpackedBytes[copySource];
                    written++;
                    copySource++;
                    thisBytesLeft--;
                } while (thisBytesLeft);
            }
            copyLength = 0;
        }
    }
    unpackedCount = written;
    inflateBitBuffer = bitBufferHere;
    inflateBitCount = bitCount;
    return 0;
}

/* WHAT IT DOES: Unpacks one block that brings its own Huffman codes.
 * HOW: It reads the lengths of the codes, which are packed by a code of their own, builds the
 *      two tables and unpacks with them. In that first code 16 repeats the last length 3 to 6
 *      times, 17 stands for 3 to 10 zeros and 18 for 11 to 138. Where one of the two tables is
 *      not full it returns -1. The call behind each of these returns frees the table, but is
 *      never reached. The compiler drops it from the code.
 * Entry: the bit buffer and its bit count.
 * Exit: returns 0 when done, 1 to 3 or -1 for an error. */
/* @implements 0x0041E618 ff7 InflateDynamicBlock */
int InflateDynamicBlock(void)
{
    u32 allLengths;
    int theLookupMask;
    int previousLength;
    LengthCodeEntry *tableEntry;
    u32 bitCountValue;
    u32 number;
    u32 lookupBits;
    u32 literalCodes;
    u32 thisIndex;
    HuffmanTableEntry *myLiteralTable;
    int distanceLookupVar;
    u32 distanceCount;
    int codeLengthsKept[316];
    u32 curBitBuffer;
    u32 lengthCodeCount;

    curBitBuffer = inflateBitBuffer;
    bitCountValue = inflateBitCount;
    while (bitCountValue < 5) {
        curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
        packedPlace++;
        bitCountValue += 8;
    }
    literalCodes = (curBitBuffer & 0x1f) + 257;
    curBitBuffer >>= 5;
    bitCountValue -= 5;
    while (bitCountValue < 5) {
        curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
        packedPlace++;
        bitCountValue += 8;
    }
    distanceCount = (curBitBuffer & 0x1f) + 1;
    curBitBuffer >>= 5;
    bitCountValue -= 5;
    while (bitCountValue < 4) {
        curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
        packedPlace++;
        bitCountValue += 8;
    }
    lengthCodeCount = (curBitBuffer & 0xf) + 4;
    curBitBuffer >>= 4;
    bitCountValue -= 4;
    if (literalCodes > 286 || distanceCount > 30) {
        return 1;
    }
    for (number = 0; number < lengthCodeCount; number++) {
        while (bitCountValue < 3) {
            curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
            packedPlace++;
            bitCountValue += 8;
        }
        codeLengthsKept[lengthCodeOrder[number]] = curBitBuffer & 7;
        curBitBuffer >>= 3;
        bitCountValue -= 3;
    }
    for (; number < 19; number++) {
        codeLengthsKept[lengthCodeOrder[number]] = 0;
    }
    lookupBits = 7;
    thisIndex = BuildHuffmanTables((u32 *)codeLengthsKept, 19, 19, 0, 0, (int *)&myLiteralTable, (int *)&lookupBits);
    if (thisIndex) {
        if (thisIndex == 1) {
            FreeHuffmanTables(myLiteralTable);
        }
        return thisIndex;
    }
    allLengths = literalCodes + distanceCount;
    theLookupMask = lowBitMasks[lookupBits];
    previousLength = 0;
    thisIndex = previousLength;
    while (thisIndex < allLengths) {
        while (bitCountValue < lookupBits) {
            curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
            packedPlace++;
            bitCountValue += 8;
        }
        tableEntry = (LengthCodeEntry *)((curBitBuffer & theLookupMask) * 8 + (int)myLiteralTable);
        number = tableEntry->codeBits;
        curBitBuffer >>= number;
        bitCountValue -= number;
        number = tableEntry->codeLength;
        if (number < 16) {
            previousLength = number;
            codeLengthsKept[thisIndex] = previousLength;
            thisIndex++;
        } else if (number == 16) {
            while (bitCountValue < 2) {
                curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
                packedPlace++;
                bitCountValue += 8;
            }
            number = (curBitBuffer & 3) + 3;
            curBitBuffer >>= 2;
            bitCountValue -= 2;
            if (thisIndex + number > allLengths) {
                return 1;
            }
            while (number--) {
                codeLengthsKept[thisIndex] = previousLength;
                thisIndex++;
            }
        } else if (number == 17) {
            while (bitCountValue < 3) {
                curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
                packedPlace++;
                bitCountValue += 8;
            }
            number = (curBitBuffer & 7) + 3;
            curBitBuffer >>= 3;
            bitCountValue -= 3;
            if (thisIndex + number > allLengths) {
                return 1;
            }
            while (number--) {
                codeLengthsKept[thisIndex] = 0;
                thisIndex++;
            }
            previousLength = 0;
        } else {
            while (bitCountValue < 7) {
                curBitBuffer |= packedBytes[packedPlace] << bitCountValue;
                packedPlace++;
                bitCountValue += 8;
            }
            number = (curBitBuffer & 0x7f) + 11;
            curBitBuffer >>= 7;
            bitCountValue -= 7;
            if (thisIndex + number > allLengths) {
                return 1;
            }
            while (number--) {
                codeLengthsKept[thisIndex] = 0;
                thisIndex++;
            }
            previousLength = 0;
        }
    }
    FreeHuffmanTables(myLiteralTable);
    inflateBitBuffer = curBitBuffer;
    inflateBitCount = bitCountValue;
    lookupBits = literalLookupBits;
    thisIndex = BuildHuffmanTables((u32 *)codeLengthsKept, literalCodes, 257, (s16 *)copyLengthBases, (u8 *)copyLengthExtraBits, (int *)&myLiteralTable, (int *)&lookupBits);
    if (thisIndex) {
        if (thisIndex == 1) {
            return -1;
            FreeHuffmanTables(myLiteralTable);
        }
        return thisIndex;
    }
    distanceLookupVar = distanceLookupBits;
    thisIndex = BuildHuffmanTables((u32 *)((int)codeLengthsKept + literalCodes * 4), distanceCount, 0, (s16 *)copyDistanceBases, (u8 *)copyDistanceExtraBits, (int *)&tableEntry, &distanceLookupVar);
    if (thisIndex) {
        if (thisIndex == 1) {
            return -1;
            FreeHuffmanTables((HuffmanTableEntry *)tableEntry);
        }
        FreeHuffmanTables(myLiteralTable);
        return thisIndex;
    }
    if (InflateCodes(myLiteralTable, (int)tableEntry, lookupBits, distanceLookupVar)) {
        return 1;
    }
    FreeHuffmanTables(myLiteralTable);
    FreeHuffmanTables((HuffmanTableEntry *)tableEntry);
    return 0;
}
