/* Three small doors from the rules to the drawing part. */
#include "ff7.h"
#include "battle_rules.h"

typedef struct {
    u8 unk000[0x2B];                    /* 0x000 */
    u8 aimBone;                         /* 0x02B */
    u8 unk02C[0xB70];                   /* 0x02C */
} Model;

extern Model battleModels[];
extern u16 battleMessageFlags;
extern void AddMateriaAp(s16 slot, u16 value);

/*
 * @routine battle 800A4ACC GiveMateriaAp
 * WHAT IT DOES: Gives ability points to the materia of a party member.
 * HOW: Cuts both values to 16 bits and leaves the work to the kernel.
 * Entry: the member, the points. Exit: nothing.
 */
void GiveMateriaAp(s32 slot, s32 value)
{
    AddMateriaAp(slot, value);
}

/*
 * @routine battle 800A4AF4 WaitForBattleMessage
 * WHAT IT DOES: Draws until the picture is no longer busy. Nothing is known to call it.
 * HOW: Waits for bit 1 of battleMessageFlags to go.
 * Entry: nothing. Exit: nothing.
 */
void WaitForBattleMessage(void)
{
    while (battleMessageFlags & 2) {
        RunAnimRecords();
    }
}

/*
 * @routine battle 800A4B3C SetActorAimBone
 * WHAT IT DOES: Sets or reads one byte of a unit's model record.
 * HOW: The byte is changed unless the new value is -1.
 * Entry: the unit, the value. Exit: the byte.
 */
s32 SetActorAimBone(s32 model, s32 value)
{
    if (value != -1) {
        battleModels[model].aimBone = value;
    }
    return battleModels[model].aimBone;
}

/*
 * @routine battle 800A4B9C BattleModelsNothing
 * WHAT IT DOES: Nothing. Nothing is known to call it.
 * HOW: An empty routine.
 * Entry: nothing. Exit: nothing.
 */
void BattleModelsNothing(void)
{
}
