/* Taking a model file apart: the model goes to its place in memory, the textures go to the video memory. */
#include "ff7.h"
#include "battle_rules.h"
#include "battle_picture.h"

/* The file begins with the number of its parts; the offsets of the parts follow. The last ones of a member's file
 * are the textures and then fifteen weapons. */
#define LOADED ((s32 *)0x801B0000)
#define MEMBER_TEXTURES -16
#define FIRST_WEAPON -15
#define WEAPON_SIZE 0x1000
#define STAGE_WITH_ONE_TEXTURE 78

extern u8 partyModelMemory[][0xF000];
extern Member *GetMemberBattleRecord(s32 member);

/*
 * @routine battle 800B5C1C ReadMemberWeaponModel
 * WHAT IT DOES: Copies the model of a member of the party and of its weapon out of the loaded file.
 * HOW: The file holds all the weapons the character can carry. The member's record says which one is in its hand.
 * Entry: the member. Exit: nothing.
 */
void ReadMemberWeaponModel(s32 member)
{
    s32 *file;
    s32 weapon;
    s32 count;

    file = LOADED;
    MemoryCopyFast(partyModelMemory[member], file, file[file[0] + MEMBER_TEXTURES]);
    weapon = GetMemberBattleRecord(member)->weaponModel & 0xF;
    count = file[0];
    MemoryCopyFast(partyWeaponModels[member], (void *)(file[count + weapon + FIRST_WEAPON] + (s32)file), WEAPON_SIZE);
}

/*
 * @routine battle 800B5CD4 UnpackEnemyModel
 * WHAT IT DOES: Copies the model of an enemy out of the loaded file.
 * HOW: The textures behind it stay out.
 * Entry: the kind of enemy, 0 to 2. Exit: the size of the model.
 */
s32 UnpackEnemyModel(s32 kind)
{
    MemoryCopyFast(loadedModels[kind + 3], LOADED, LOADED[LOADED[0]]);
    return LOADED[LOADED[0]];
}

/*
 * @routine battle 800B5D38 LoadEnemyTextures
 * WHAT IT DOES: Sends the textures of an enemy to the video memory and hands them to every enemy of that kind.
 * HOW: Each kind has its own texture page; one stage needs other pages.
 * Entry: the kind of enemy, 0 to 2. Exit: nothing.
 */
void LoadEnemyTextures(s32 kind)
{
    s32 *file;
    s32 *textures;
    s32 i;

    file = LOADED;
    if (battleSetup.stage == STAGE_WITH_ONE_TEXTURE) {
        EffectTexturesLoad((u8 *)(file[file[0]] + (s32)file), kind + 19, 0, 0);
    } else {
        EffectTexturesLoad((u8 *)(file[file[0]] + (s32)file), kind + 18, 0, (kind + 3) * 3);
    }
    for (i = 4; i < formationShown.enemyCount + 4; i++) {
        if (formationShown.places[i - 4].modelIndex == kind + 3) {
            textures = &file[file[0]];
            KeepActorPalettes((u8 *)((s32)file + *textures), i);
        }
    }
}

/*
 * @routine battle 800B5E64 FinishPartyModel
 * WHAT IT DOES: Sends the textures of a member of the party to the video memory.
 * HOW: Each of the three has its own texture page and palettes. The marks above the member hang on its root.
 * Entry: the member. Exit: nothing.
 */
void FinishPartyModel(s32 member)
{
    s32 page;
    s32 actor;
    s32 offset;

    switch (member) {
    case 0:
        page = 0;
        actor = 0;
        offset = 0;
        break;
    case 1:
        page = 16;
        actor = 1;
        offset = 192;
        break;
    case 2:
        page = 17;
        actor = 2;
        offset = 384;
        break;
    }
    if (battleSetup.shownActors[member].character != -1) {
        s32 *file = LOADED;

        EffectTexturesLoad((u8 *)(file[file[0] + MEMBER_TEXTURES] + (s32)file), page, 0, member * 3);
        KeepActorPalettes((u8 *)(file[file[0] + MEMBER_TEXTURES] + (s32)file), actor);
        battleModels[member].slotOffset = offset;
        SetMatrixParent(&battleModels[member].root, &battleModels[member].parts[MARKS]);
    }
}
