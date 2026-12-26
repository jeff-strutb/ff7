/* Unpacks files made with gzip. The method is the public one of gzip 1.2.4: the bits of the packed
 * file are codes of different lengths, and tables turn a few bits at a time into a letter, or into a
 * length and a distance to copy from what is unpacked already. The unpacked file is the window. */
#include "ff7.h"

#define CODE_BITS_MOST 16               /* the longest code */
#define CODES_MOST 288                  /* the most codes in one set */
#define POOL_BYTES 0x4000               /* memory for tables, on the stack of UnpackGzip */
#define POOL_WORDS 0x1000
#define BAD_CODE 99

/* One entry of a table. bits says how many bits the code used up. op is 16 for a letter, 15 for the
 * end of the block, below that the number of extra bits, above 16 another table with op - 16 bits. */
typedef struct Huft {
    /* 0x00 */ u8 op;
    /* 0x01 */ u8 bits;
    /* 0x04 */ union {
        u16 base;
        struct Huft *table;
    } v;
} Huft;

extern u32 inflate_written;                  /* bytes unpacked so far */
extern u32 inflate_read;                  /* bytes read so far */
extern u8 *inflate_source;                  /* the packed file */
extern u8 *inflate_target;                  /* the unpacked file */
extern u32 *inflate_memory;                 /* the memory for tables */
extern u32 inflate_bits;                  /* bits that are read but not used */
extern u32 inflate_bit_count;                  /* how many they are */
extern u32 inflate_table_entries;                  /* table entries made */
extern u32 inflate_memory_used;                  /* words of the table memory in use */
extern s32 inflate_length_bits;
extern s32 inflate_distance_bits;
extern u32 inflate_order_lengths[];
extern u16 inflate_length_bases[];
extern u16 inflate_length_extras[];
extern u16 inflate_distance_bases[];
extern u16 inflate_distance_extras[];
extern u16 inflate_bit_masks[];

#define NEXT_BYTE() (inflate_source[inflate_read++])
#define NEED_BITS(n) while (count < (n)) { hold |= (u32)NEXT_BYTE() << count; count += 8; }
#define DROP_BITS(n) hold >>= (n); count -= (n)

s32 FreeHuffmanTables(Huft *table);

/*
 * @routine main 80015D14 TakeHuffmanMemory
 * WHAT IT DOES: Takes memory for a table.
 * HOW: Takes the next words of a block of 16384 bytes. When it is used up it starts over from the
 *      front.
 * Entry: the size in bytes. Exit: the memory.
 */
void *TakeHuffmanMemory(u32 bytes)
{
    u32 words = (bytes + 3) >> 2;
    void *memory;

    if (inflate_memory_used + words <= POOL_WORDS) {
        memory = &inflate_memory[inflate_memory_used];
        inflate_memory_used += words;
    } else {
        inflate_memory_used = 0;
        memory = TakeHuffmanMemory(bytes);
    }
    return memory;
}

/*
 * @routine main 80015D64 BuildHuffmanTables
 * WHAT IT DOES: Builds the tables that decode one set of codes.
 * HOW: Counts the codes of each length, checks that they fit, sorts the values by length, and writes
 *      linked tables of a few bits each. A table begins with a link to the one made after it.
 * Entry: the codes' lengths, how many, how many values stand for themselves, the base values and
 *        extra bits of the others, where the first table goes, the bits to look up at once.
 * Exit: 0 when all is well, 1 for a set with gaps, 2 for lengths that cannot be, 3 for no memory. The
 *       bits really looked up at once.
 */
s32 BuildHuffmanTables(u32 *lengths, u32 number, u32 simple, u16 *bases, u16 *extras, Huft **result, s32 *lookup)
{
    u32 left;
    u32 count[CODE_BITS_MOST + 1];
    u32 step;
    s32 longest;
    s32 level;
    u32 i;
    u32 j;
    s32 length;
    s32 bits;
    u32 *p;
    Huft *table;
    Huft entry;
    Huft *stack[CODE_BITS_MOST];
    u32 values[CODES_MOST];
    s32 before;
    u32 offsets[CODE_BITS_MOST + 1];
    u32 *q;
    s32 spare;
    u32 size;
    s32 n;

    for (n = 0; n < CODE_BITS_MOST + 1; n++) {
        count[n] = 0;
    }
    p = lengths;
    i = number;
    do {
        count[*p]++;
        p++;
    } while (--i);
    if (count[0] == number) {
        *result = NULL;
        *lookup = 0;
        return 0;
    }

    /* the shortest and the longest code there is */
    bits = *lookup;
    for (j = 1; j <= CODE_BITS_MOST; j++) {
        if (count[j]) {
            break;
        }
    }
    length = j;
    if ((u32)bits < j) {
        bits = j;
    }
    for (i = CODE_BITS_MOST; i; i--) {
        if (count[i]) {
            break;
        }
    }
    longest = i;
    if ((u32)bits > i) {
        bits = i;
    }
    *lookup = bits;

    /* do the codes fit? */
    for (spare = 1 << j; j < i; j++, spare <<= 1) {
        if ((spare -= count[j]) < 0) {
            return 2;
        }
    }
    if ((spare -= count[i]) < 0) {
        return 2;
    }
    count[i] += spare;

    /* where the values of each length begin */
    offsets[1] = j = 0;
    p = count + 1;
    q = offsets + 2;
    while (--i) {
        *q++ = (j += *p++);
    }

    /* the values, sorted by length */
    p = lengths;
    i = 0;
    do {
        if ((j = *p++) != 0) {
            values[offsets[j]++] = i;
        }
    } while (++i < number);

    offsets[0] = i = 0;
    p = values;
    level = -1;
    before = -bits;
    stack[0] = NULL;
    table = NULL;
    size = 0;
    for (; length <= longest; length++) {
        left = count[length];
        while (left--) {
            while (length > before + bits) {
                level++;
                before += bits;
                size = (size = longest - before) > (u32)bits ? bits : size;
                if ((step = 1 << (j = length - before)) > left + 1) {
                    step -= left + 1;
                    q = count + length;
                    while (++j < size) {
                        if ((step <<= 1) <= *++q) {
                            break;
                        }
                        step -= *q;
                    }
                }
                size = 1 << j;
                if ((table = (Huft *)TakeHuffmanMemory((size + 1) * sizeof(Huft))) == NULL) {
                    if (level) {
                        FreeHuffmanTables(stack[0]);
                    }
                    return 3;
                }
                inflate_table_entries += size + 1;
                *result = table + 1;
                *(result = &(table->v.table)) = NULL;
                stack[level] = ++table;
                if (level) {
                    offsets[level] = i;
                    entry.bits = bits;
                    entry.op = 16 + j;
                    entry.v.table = table;
                    j = i >> (before - bits);
                    stack[level - 1][j] = entry;
                }
            }

            entry.bits = length - before;
            if (p >= values + number) {
                entry.op = BAD_CODE;
            } else if (*p < simple) {
                entry.op = *p < 256 ? 16 : 15;
                entry.v.base = *p;
                p++;
            } else {
                entry.op = extras[*p - simple];
                entry.v.base = bases[*p++ - simple];
            }

            step = 1 << (length - before);
            for (j = i >> before; j < size; j += step) {
                table[j] = entry;
            }

            for (j = 1 << (length - 1); i & j; j >>= 1) {
                i ^= j;
            }
            i ^= j;

            while ((i & ((1 << before) - 1)) != offsets[level]) {
                level--;
                before -= bits;
            }
        }
    }
    return spare != 0 && longest != 1;
}

/*
 * @routine main 80016320 FreeHuffmanTables
 * WHAT IT DOES: Gives the memory of linked tables back.
 * HOW: Goes along the links. The memory is only a block on the stack, so nothing is given back.
 * Entry: the first table. Exit: 0.
 */
s32 FreeHuffmanTables(Huft *table)
{
    Huft *p = table;
    Huft *next;

    while (p != NULL) {
        next = (--p)->v.table;
        p = next;
    }
    return 0;
}

/*
 * @routine main 80016340 InflateCodes
 * WHAT IT DOES: Unpacks the codes of one block.
 * HOW: Looks bits up in the first table. A letter is written. A length is followed by a distance from
 *      the second table, and that many bytes are copied from what is unpacked.
 * Entry: the tables for lengths and distances, the bits to look up at once in each. Exit: 0, or 1 for
 *        a code that does not exist.
 */
s32 InflateCodes(Huft *lengthTable, Huft *distanceTable, s32 lengthBits, s32 distanceBits)
{
    u32 e;
    u32 n;
    u32 d;
    u32 w;
    Huft *t;
    u32 lengthMask;
    u32 distanceMask;
    u32 hold;
    u32 count;

    hold = inflate_bits;
    count = inflate_bit_count;
    w = inflate_written;
    lengthMask = inflate_bit_masks[lengthBits];
    distanceMask = inflate_bit_masks[distanceBits];
    for (;;) {
        NEED_BITS((u32)lengthBits)
        if ((e = (t = lengthTable + (hold & lengthMask))->op) > 16) {
            do {
                if (e == BAD_CODE) {
                    return 1;
                }
                DROP_BITS(t->bits);
                e -= 16;
                NEED_BITS(e)
            } while ((e = (t = t->v.table + (hold & inflate_bit_masks[e]))->op) > 16);
        }
        DROP_BITS(t->bits);
        if (e == 16) {
            inflate_target[w++] = t->v.base;
        } else {
            if (e == 15) {
                break;
            }
            NEED_BITS(e)
            n = t->v.base + (hold & inflate_bit_masks[e]);
            DROP_BITS(e);
            NEED_BITS((u32)distanceBits)
            if ((e = (t = distanceTable + (hold & distanceMask))->op) > 16) {
                do {
                    if (e == BAD_CODE) {
                        return 1;
                    }
                    DROP_BITS(t->bits);
                    e -= 16;
                    NEED_BITS(e)
                } while ((e = (t = t->v.table + (hold & inflate_bit_masks[e]))->op) > 16);
            }
            DROP_BITS(t->bits);
            NEED_BITS(e)
            d = w - t->v.base - (hold & inflate_bit_masks[e]);
            DROP_BITS(e);
            e = n;
            if (e) {
                do {
                    inflate_target[w++] = inflate_target[d++];
                } while (--e);
            }
            n = 0;
        }
    }
    inflate_written = w;
    inflate_bits = hold;
    inflate_bit_count = count;
    return 0;
}

/*
 * @routine main 800166C0 InflateStoredBlock
 * WHAT IT DOES: Copies a block that was stored without packing.
 * HOW: Goes to the next whole byte. The size stands there twice, the second time with its bits turned
 *      round.
 * Entry: nothing. Exit: 0, or 1 when the two sizes do not agree.
 */
s32 InflateStoredBlock(void)
{
    u32 n;
    u32 w;
    u32 hold;
    u32 count;

    hold = inflate_bits;
    count = inflate_bit_count;
    w = inflate_written;
    n = count & 7;
    DROP_BITS(n);
    NEED_BITS(16)
    n = hold & 0xFFFF;
    DROP_BITS(16);
    NEED_BITS(16)
    if (n != (u16)~hold) {
        return 1;
    }
    DROP_BITS(16);
    while (n--) {
        NEED_BITS(8)
        inflate_target[w++] = hold;
        DROP_BITS(8);
    }
    inflate_written = w;
    inflate_bits = hold;
    inflate_bit_count = count;
    return 0;
}

/*
 * @routine main 80016808 InflateFixedBlock
 * WHAT IT DOES: Unpacks a block that uses the codes the method itself lays down.
 * HOW: Writes down the lengths of these codes, builds the two tables and unpacks with them.
 * Entry: nothing. Exit: 0, or the number of an error.
 */
s32 InflateFixedBlock(void)
{
    s32 i;
    u32 lengths[CODES_MOST];
    Huft *lengthTable;
    s32 lengthBits;
    Huft *distanceTable;
    s32 distanceBits;

    for (i = 0; i < 144; i++) {
        lengths[i] = 8;
    }
    for (; i < 256; i++) {
        lengths[i] = 9;
    }
    for (; i < 280; i++) {
        lengths[i] = 7;
    }
    for (; i < 288; i++) {
        lengths[i] = 8;
    }
    lengthBits = 7;
    if ((i = BuildHuffmanTables(lengths, 288, 257, inflate_length_bases, inflate_length_extras, &lengthTable, &lengthBits)) != 0) {
        return i;
    }
    for (i = 0; i < 30; i++) {
        lengths[i] = 5;
    }
    distanceBits = 5;
    if ((i = BuildHuffmanTables(lengths, 30, 0, inflate_distance_bases, inflate_distance_extras, &distanceTable, &distanceBits)) > 1) {
        FreeHuffmanTables(lengthTable);
        return i;
    }
    if (InflateCodes(lengthTable, distanceTable, lengthBits, distanceBits)) {
        return 1;
    }
    FreeHuffmanTables(lengthTable);
    FreeHuffmanTables(distanceTable);
    return 0;
}

/*
 * @routine main 800169B8 InflateDynamicBlock
 * WHAT IT DOES: Unpacks a block that brings its own codes.
 * HOW: The lengths of the codes are packed too, with a set of codes of their own that comes first. In
 *      them 16 repeats the last length, 17 and 18 stand for runs of 0. Then the two tables are built
 *      and the block is unpacked.
 * Entry: nothing. Exit: 0, or the number of an error; -1 when a table has gaps.
 */
s32 InflateDynamicBlock(void)
{
    s32 i;
    u32 j;
    u32 last;
    u32 mask;
    u32 total;
    Huft *lengthTable;
    s32 lengthBits;
    Huft *distanceTable;
    s32 distanceBits;
    u32 orderCodes;
    u32 lengthCodes;
    u32 distanceCodes;
    u32 lengths[286 + 30];
    u32 hold;
    u32 count;

    hold = inflate_bits;
    count = inflate_bit_count;
    NEED_BITS(5)
    lengthCodes = 257 + (hold & 0x1F);
    DROP_BITS(5);
    NEED_BITS(5)
    distanceCodes = 1 + (hold & 0x1F);
    DROP_BITS(5);
    NEED_BITS(4)
    orderCodes = 4 + (hold & 0xF);
    DROP_BITS(4);
    if (lengthCodes > 286 || distanceCodes > 30) {
        return 1;
    }

    for (j = 0; j < orderCodes; j++) {
        NEED_BITS(3)
        lengths[inflate_order_lengths[j]] = hold & 7;
        DROP_BITS(3);
    }
    for (; j < 19; j++) {
        lengths[inflate_order_lengths[j]] = 0;
    }
    lengthBits = 7;
    if ((i = BuildHuffmanTables(lengths, 19, 19, NULL, NULL, &lengthTable, &lengthBits)) != 0) {
        if (i == 1) {
            FreeHuffmanTables(lengthTable);
        }
        return i;
    }

    total = lengthCodes + distanceCodes;
    mask = inflate_bit_masks[lengthBits];
    i = last = 0;
    while ((u32)i < total) {
        NEED_BITS((u32)lengthBits)
        j = (distanceTable = lengthTable + (hold & mask))->bits;
        DROP_BITS(j);
        j = distanceTable->v.base;
        if (j < 16) {
            lengths[i++] = last = j;
        } else if (j == 16) {
            NEED_BITS(2)
            j = 3 + (hold & 3);
            DROP_BITS(2);
            if ((u32)i + j > total) {
                return 1;
            }
            while (j--) {
                lengths[i++] = last;
            }
        } else if (j == 17) {
            NEED_BITS(3)
            j = 3 + (hold & 7);
            DROP_BITS(3);
            if ((u32)i + j > total) {
                return 1;
            }
            while (j--) {
                lengths[i++] = 0;
            }
            last = 0;
        } else {
            NEED_BITS(7)
            j = 11 + (hold & 0x7F);
            DROP_BITS(7);
            if ((u32)i + j > total) {
                return 1;
            }
            while (j--) {
                lengths[i++] = 0;
            }
            last = 0;
        }
    }
    FreeHuffmanTables(lengthTable);

    inflate_bits = hold;
    inflate_bit_count = count;
    lengthBits = inflate_length_bits;
    if ((i = BuildHuffmanTables(lengths, lengthCodes, 257, inflate_length_bases, inflate_length_extras, &lengthTable, &lengthBits)) != 0) {
        if (i == 1) {
            return -1;
        }
        return i;
    }
    distanceBits = inflate_distance_bits;
    if ((i = BuildHuffmanTables(lengths + lengthCodes, distanceCodes, 0, inflate_distance_bases, inflate_distance_extras, &distanceTable, &distanceBits)) != 0) {
        if (i == 1) {
            return -1;
        }
        FreeHuffmanTables(lengthTable);
        return i;
    }
    if (InflateCodes(lengthTable, distanceTable, lengthBits, distanceBits)) {
        return 1;
    }
    FreeHuffmanTables(lengthTable);
    FreeHuffmanTables(distanceTable);
    return 0;
}

/*
 * @routine main 80016F90 InflateBlock
 * WHAT IT DOES: Unpacks one block.
 * HOW: Three bits stand in front: whether it is the last block, and how it was packed.
 * Entry: where to put the first of these. Exit: 0, or the number of an error; 2 for a way of packing
 *        that does not exist.
 */
s32 InflateBlock(s32 *last)
{
    u32 kind;
    u32 hold;
    u32 count;

    hold = inflate_bits;
    count = inflate_bit_count;
    NEED_BITS(1)
    *last = hold & 1;
    DROP_BITS(1);
    NEED_BITS(2)
    kind = hold & 3;
    DROP_BITS(2);
    inflate_bits = hold;
    inflate_bit_count = count;
    if (kind == 2) {
        return InflateDynamicBlock();
    }
    if (kind == 0) {
        return InflateStoredBlock();
    }
    if (kind == 1) {
        return InflateFixedBlock();
    }
    return 2;
}

/*
 * @routine main 8001708C InflateBlocks
 * WHAT IT DOES: Unpacks all blocks of a file.
 * HOW: Goes on until a block says it is the last, then gives back the whole bytes it read too much.
 * Entry: nothing. Exit: 0, or the number of an error.
 */
s32 InflateBlocks(void)
{
    s32 last;
    s32 error;

    inflate_written = 0;
    inflate_bit_count = 0;
    inflate_bits = 0;
    do {
        inflate_table_entries = 0;
        if ((error = InflateBlock(&last)) != 0) {
            return error;
        }
    } while (!last);
    while (inflate_bit_count >= 8) {
        inflate_bit_count -= 8;
        inflate_read--;
    }
    return 0;
}

/*
 * @routine main 80017108 UnpackGzip
 * WHAT IT DOES: Unpacks a gzip file.
 * HOW: Checks the four bytes that say what it is, goes over the rest of the header, unpacks, and
 *      compares the size with the one that stands at the file's end. The check sum is not looked at.
 * Entry: the file, where to. Exit: the unpacked size, or -1 when something is wrong.
 */
s32 UnpackGzip(u8 *source, u8 *dest)
{
    u8 trailer[8];
    u32 pool[POOL_BYTES / 4];
    s32 i;
    s32 error;
    u32 size;

    inflate_memory = pool;
    inflate_source = source;
    inflate_target = dest;
    inflate_read = 0;
    inflate_written = 0;
    if ((NEXT_BYTE() != 0x1F) | (NEXT_BYTE() != 0x8B)) {
        return -1;
    }
    if (NEXT_BYTE() != 8) {
        return -1;
    }
    if (NEXT_BYTE() != 0) {
        return -1;
    }
    inflate_read += 6;
    error = InflateBlocks();
    if (error == 3) {
        return -1;
    }
    if (error != 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        trailer[i] = NEXT_BYTE();
    }
    size = (trailer[4] | (trailer[5] << 8)) | ((trailer[6] | (trailer[7] << 8)) << 16);
    if (size != inflate_written) {
        return -1;
    }
    return size;
}
