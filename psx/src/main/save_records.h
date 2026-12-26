/* The parts of the saved game that the kernel's own routines work on. */
#ifndef SAVE_RECORDS_H
#define SAVE_RECORDS_H

/* One of the nine characters. A materia is one word: its number in the low byte, its AP above. */
typedef struct {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk02[14];
    /* 0x10 */ u8 name[12];
    /* 0x1C */ u8 weapon;
    /* 0x1D */ u8 armour;
    /* 0x1E */ u8 unk1E[3];
    /* 0x21 */ u8 levelBar;
    /* 0x22 */ u8 unk22[10];
    /* 0x2C */ s16 hp;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 mp;
    /* 0x32 */ u8 unk32[6];
    /* 0x38 */ s16 maxHp;
    /* 0x3A */ s16 maxMp;
    /* 0x3C */ s32 exp;
    /* 0x40 */ s32 weaponMateria[8];
    /* 0x60 */ s32 armourMateria[8];
    /* 0x80 */ s32 expToNext;
} SaveCharacter;                                    /* 0x84 bytes */

/* The bag. An item is one half word: its number in the low nine bits, how many above. */
typedef struct {
    /* 0x000 */ u16 item[320];
    /* 0x280 */ s32 materia[256];
} SaveBag;

extern SaveCharacter character_records[];
extern u8 party_members[];
extern SaveBag item_stock;

#endif
