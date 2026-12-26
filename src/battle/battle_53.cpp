#include "game.h"

/* WHAT IT DOES: Gives the record of an attack.
 * HOW: Numbers below 256 lie in the common table. Higher ones are looked up among the 32
 *      attacks that belong to the scene.
 * Entry: number of the attack.
 * Exit: the record, or 0 when the scene has no such attack. */
/* @implements 0x005DEFF0 ff7 GetAttackRecord */
AttackRecord *GetAttackRecord(int attackNumber)
{
    int index;
    AttackRecord *record;

    record = 0;
    if (attackNumber < 256) {
        record = (AttackRecord *)(attackNumber * 28 + (int)attackRecords);
    } else {
        for (index = 0; index < 32; index++) {
            if (sceneAttackIds[index] == attackNumber) {
                record = (AttackRecord *)(index * 28 + (int)sceneAttacks);
                break;
            }
        }
    }
    return record;
}
