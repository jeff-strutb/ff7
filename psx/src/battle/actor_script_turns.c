/* Each picture, every unit's animation script has its turn. */
#include "battle_pictures.h"

typedef struct {
    s16 modelSlot;                      /* 0x0 */
    u8 unk2[0xA];                       /* 0x2 */
} EnemyModel;

extern EnemyModel picture_enemies[];

extern void StartActorFades(s16 unit);
void RunEnemyActorScript(s32 unit, s32 slot, ModelHeader *header);

/*
 * @routine battle 800B8EE4 RunPartyActorScripts
 * WHAT IT DOES: Runs the animation scripts of the party.
 * HOW: Skips empty places and members whose script is halted.
 * Entry: nothing. Exit: nothing.
 */
void RunPartyActorScripts(void)
{
    s32 i;
    ModelFile *model;

    for (i = 0; i < PARTY; i++) {
        if (shown_actors[i].character != -1) {
            StartActorFades(i);
            if (!(battleModels[i].displayFlags & SHOW_HALTED)) {
                model = loadedModels[actorLooks[i].modelSlot];
                RunActorScript(i, model->header->scripts, model->parts, model);
            }
        }
    }
}

/*
 * @routine battle 800B8FCC RunEnemyActorScript
 * WHAT IT DOES: Runs the animation script of one enemy.
 * HOW: Its model is the one its kind was loaded with, or the seventh when its look says so.
 * Entry: the unit; two values that are not used. Exit: nothing.
 */
void RunEnemyActorScript(s32 unit, s32 slot, ModelHeader *header)
{
    ModelFile *model;

    if (actorLooks[unit].modelSlot == 6) {
        slot = 6;
    } else {
        slot = picture_enemies[unit - FIRST_ENEMY].modelSlot;
    }
    model = loadedModels[slot];
    header = model->header;
    RunActorScript(unit, header->scripts, model->parts, model);
}

/*
 * @routine battle 800B905C RunEnemyActorScripts
 * WHAT IT DOES: Runs the animation scripts of the enemies.
 * HOW: Once for each enemy that is there, then once more for those that are to begin a new script and whose look has
 *      flag 4. The two values handed over are never set.
 * Entry: nothing. Exit: nothing.
 */
void RunEnemyActorScripts(void)
{
    s32 slot;
    ModelHeader *header;
    s32 i;

    for (i = FIRST_ENEMY; i < picture_enemy_count + FIRST_ENEMY; i++) {
        StartActorFades(i);
        if (!(battleModels[i].displayFlags & SHOW_REMOVED) && !(battleModels[i].displayFlags & SHOW_HALTED)) {
            RunEnemyActorScript(i, slot, header);
        }
    }
    for (i = FIRST_ENEMY; i < picture_enemy_count + FIRST_ENEMY; i++) {
        if (!(battleModels[i].displayFlags & SHOW_REMOVED) && !(battleModels[i].displayFlags & SHOW_HALTED)
                && battleModels[i].requestFlags & ASK_RESTART && actorLooks[i].flags & 4) {
            RunEnemyActorScript(i, slot, header);
        }
    }
}
