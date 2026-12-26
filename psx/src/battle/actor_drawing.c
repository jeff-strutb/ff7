/* How the units of a battle are put together from their parts and drawn, with shadow and weapon. */
#include "battle_pictures.h"
#include "gte.h"

#define gte_ldclmv(r) __asm__ volatile("lhu $12,0(%0);lhu $13,6(%0);lhu $14,12(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" : : "r"(r) : "$12", "$13", "$14")
#define gte_stclmv(r) __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11;sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "$12", "$13", "$14", "memory")
/* The product of two turns. The second one is worked on column by column. */
#define gte_MulMatrix0(a, b, result) \
    gte_SetRotMatrix(a); \
    gte_ldclmv(b); \
    gte_rtir(); \
    gte_stclmv(result); \
    gte_ldclmv((char *)(b) + 2); \
    gte_rtir(); \
    gte_stclmv((char *)(result) + 2); \
    gte_ldclmv((char *)(b) + 4); \
    gte_rtir(); \
    gte_stclmv((char *)(result) + 4)

#define ALL_PARTS_CLEAR 158             /* a model that is always half clear */
#define CHARACTER_FILE 0x100C

/* The node a matrix hangs on, and a copy of that node's matrix. */
typedef struct {
    Node *parent;                       /* 0x00 */
    MATRIX m;                           /* 0x04 */
} ParentWork;
#define PARENT_WORK ((ParentWork *)0x1F800020)

typedef struct {
    u8 unk000[0x411];                   /* 0x000 */
    u8 weaponModel;                     /* 0x411  low half: the model in the character's file */
} PartyMemberStats;

extern WeaponModel actor_weapons[];
extern u8 partyWeaponModels[][CHARACTER_FILE];
extern s32 sword_face_places[];
extern u16 sword_shade;
extern u16 sword_shade_before;
extern s32 shadow_model[];

extern PartyMemberStats *GetMemberBattleRecord(s32 member);
extern void DrawActorStatusMarks(u8 unit);
extern void UpdateActorStatusLook(u8 unit);
extern void SetupActorSkeleton(s16 *partCount, s32 skeleton, s16 unit);
extern void EffectTexturesLoad(u8 *picture, s16 page, s16 x, s16 y);
extern void ModelMovePage(s32 *model, s16 value);
extern s32 GetCloudHpRatio(void);

void ActorPartsJoin(s32 unit);
void WeaponDraw(s16 unit);
void DrawActorWeapon(u8 unit);

/*
 * @routine battle 800BA40C QueuePartyModels
 * WHAT IT DOES: Draws the party.
 * HOW: Members whose script is halted are left out. One that has a weapon gets it after its body.
 * Entry: nothing. Exit: nothing.
 */
void QueuePartyModels(void)
{
    s32 i;

    for (i = 0; i < PARTY; i++) {
        if (!(battleModels[i].displayFlags & SHOW_HALTED)) {
            UpdateActorStatusLook(i);
            DrawBattleActor(i);
            if (battleModels[i].modelFlags & 0x80) {
                DrawActorWeapon(i);
                WeaponDraw(i);
            }
        }
    }
}

/*
 * @routine battle 800BA4C8 QueueEnemyModels
 * WHAT IT DOES: Draws the enemies.
 * HOW: Only those whose place is in use and whose script is not halted.
 * Entry: nothing. Exit: nothing.
 */
void QueueEnemyModels(void)
{
    s32 i;

    for (i = FIRST_ENEMY; i < picture_enemy_count + FIRST_ENEMY; i++) {
        if (battleModels[i].displayFlags & SHOW_IN_USE && !(battleModels[i].displayFlags & SHOW_HALTED)) {
            UpdateActorStatusLook(i);
            DrawBattleActor(i);
            if (battleModels[i].modelFlags & 0x80) {
                WeaponDraw(i);
            }
        }
    }
}

/*
 * @routine battle 800BA598 DrawBattleActor
 * WHAT IT DOES: Draws a unit with its colour, its size, the shift of its texture and its transparency, and the shadow
 *      under it.
 * HOW: Turns and scales the root, then every part, joins each part to the one it hangs on and draws it. The shadow is
 *      a model of its own that hangs on the root. The root is laid flat on the ground for it and put back
 *      afterwards. A unit that cannot be aimed at has a paler shadow.
 * Entry: the unit. Exit: the packet pointer moves on.
 */
void DrawBattleActor(s16 unit)
{
    Node *shadow;
    ModelDrawRequest *request;
    s32 i;

    shadow = (Node *)0x1F800220;
    request = (ModelDrawRequest *)0x1F800320;
    WORK_D = 0;
    if (actorLooks[unit].flags & LOOK_OWN_SCALE) {
        WORK_A = actorLooks[unit].scaleX * battleModels[unit].scale >> 12;
        WORK_B = actorLooks[unit].scaleY * battleModels[unit].scale >> 12;
        WORK_C = actorLooks[unit].scaleZ * battleModels[unit].scale >> 12;
    } else {
        WORK_A = WORK_B = WORK_C = battleModels[unit].scale;
    }
    RotMatrixYXZ(&battleModels[unit].root.turn, &battleModels[unit].root.m);
    ApplyChildMatrix(&battleModels[unit].root);
    ScaleAndUseMatrix(&battleModels[unit].root, WORK_SCALE);
    SetFarColor(battleModels[unit].red, battleModels[unit].green, battleModels[unit].blue);
    DrawActorStatusMarks(unit);
    for (i = 0; i < battleModels[unit].partCount; i++) {
        RotMatrixYXZ(&battleModels[unit].parts[i].turn, &battleModels[unit].parts[i].m);
    }
    ActorPartsJoin(unit);
    for (i = 0; i < battleModels[unit].partCount; i++) {
        if (battleModels[unit].partModels[i] != 0) {
            gte_SetRotMatrix(&battleModels[unit].parts[i]);
            gte_SetTransMatrix(&battleModels[unit].parts[i]);
            if (battleModels[unit].modelId == ALL_PARTS_CLEAR) {
                request->flags = battleModels[unit].partFlags[i] | 0x1B8;
            } else {
                request->flags = battleModels[unit].partFlags[i] | 0x190;
            }
            request->model = battleModels[unit].partModels[i];
            request->textureScroll = actorLooks[unit].textureScroll;
            request->fade = battleModels[unit].transparency;
            request->texturePage = 32;
            request->palette = battleModels[unit].slotOffset;
            if (!(battleModels[unit].displayFlags & SHOW_HIDDEN)) {
                battle_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, battle_packet_pointer);
            }
        }
    }
    if (!(battleModels[unit].displayFlags & SHOW_HIDDEN) && !(battleModels[unit].displayFlags & SHOW_NO_SHADOW)) {
        if (!(battleSetup.activeActors & 1 << unit)) {
            SetFarColor(battleModels[unit].red / 4, battleModels[unit].red / 4, battleModels[unit].red / 4);
        } else {
            SetFarColor(0, 0, 0);
        }
        MemoryCopyFast(shadow + 1, &battleModels[unit].root, sizeof(Node));
        shadow->parent = &battleModels[unit].root;
        shadow->turn.vx = shadow->turn.vy = shadow->turn.vz = 0;
        WORK_D = 0;
        if (battleModels[unit].shadowOffsetZ == -1) {
            shadow->place.vy = 0;
            battleModels[unit].root.place.vy = 0;
            shadow->place.vx = 0;
            shadow->place.vz = 0;
        } else {
            shadow->place.vy = 0;
            battleModels[unit].root.place.vy = 0;
            shadow->place.vx = battleModels[unit].parts[0].place.vx;
            shadow->place.vz = battleModels[unit].parts[0].place.vz + battleModels[unit].shadowOffsetZ;
        }
        WORK_A = WORK_B = WORK_C = battleModels[unit].scale;
        RotMatrixYXZ(&battleModels[unit].root.turn, &battleModels[unit].root.m);
        ApplyChildMatrix(&battleModels[unit].root);
        ScaleAndUseMatrix(&battleModels[unit].root, WORK_SCALE);
        WORK_A = (u16)battleModels[unit].shadowScaleX;
        WORK_B = 4096;
        WORK_C = (u16)battleModels[unit].shadowScaleZ;
        RotMatrixYXZ(&shadow->turn, &shadow->m);
        ApplyChildMatrix(shadow);
        ScaleAndUseMatrix(shadow, WORK_SCALE);
        request->model = shadow_model;
        request->flags = 400;
        request->palette = 0;
        request->textureScroll = 0;
        request->fade = battleModels[unit].transparency;
        request->texturePage = 32;
        battle_packet_pointer = DrawEffectModel(request, &battle_frame->layers[2], 0, battle_packet_pointer);
        MemoryCopyFast(&battleModels[unit].root, shadow + 1, sizeof(Node));
    }
}

/*
 * @routine battle 800BACEC ActorPartsJoin
 * WHAT IT DOES: Joins every part of a unit to the part it hangs on.
 * HOW: Copies the parent's matrix to fast RAM and lets the geometry processor multiply; the parts lie in an order in
 *      which a parent is always done before.
 * Entry: the unit. Exit: the parts' matrices lead to the screen.
 */
void ActorPartsJoin(s32 unit)
{
    ParentWork *work;
    s32 i;

    work = PARENT_WORK;
    for (i = 0; i < battleModels[unit].partCount; i++) {
        Node *part;

        part = &battleModels[unit].parts[i];
        work->parent = part->parent;
        work->m = work->parent->m;
        gte_MulMatrix0(&work->m, &part->m, &part->m);
        gte_SetRotMatrix(&work->m);
        gte_SetTransMatrix(&work->m);
        gte_ldv0(&part->place);
        gte_rt();
        gte_stlvnl(part->m.t);
    }
}

/*
 * @routine battle 800BAF34 ApplyChildMatrix
 * WHAT IT DOES: Joins a node to the node it hangs on and sets the result for drawing.
 * HOW: Works on a copy of the parent's matrix, which the product of the turns and the node's place go through.
 * Entry: the node, its own turn already in its matrix. Exit: its matrix leads to the screen.
 */
void ApplyChildMatrix(Node *node)
{
    s32 flag;

    PARENT_WORK->parent = node->parent;
    PARENT_WORK->m = PARENT_WORK->parent->m;
    MulMatrix2(&PARENT_WORK->m, &node->m);
    SetRotMatrix(&PARENT_WORK->m);
    SetTransMatrix(&PARENT_WORK->m);
    RotTrans(&node->place, (VECTOR *)node->m.t, &flag);
    SetRotMatrix(&node->m);
    SetTransMatrix(&node->m);
}

/*
 * @routine battle 800BAFF8 ScaleAndUseMatrix
 * WHAT IT DOES: Scales a node's matrix and sets it for drawing.
 * HOW: Three calls of the library.
 * Entry: the node, the scale. Exit: nothing.
 */
void ScaleAndUseMatrix(Node *node, VECTOR *scale)
{
    ScaleMatrix(&node->m, scale);
    SetRotMatrix(&node->m);
    SetTransMatrix(&node->m);
}

/*
 * @routine battle 800BB030 WeaponDraw
 * WHAT IT DOES: Draws the weapon in a unit's hand.
 * HOW: As for the unit itself: colour, turns, places, then each part that has a model.
 * Entry: the unit. Exit: the packet pointer moves on.
 */
void WeaponDraw(s16 unit)
{
    ModelDrawRequest *request;
    s32 i;

    request = (ModelDrawRequest *)0x1F800020;
    SetFarColor(battleModels[unit].red, battleModels[unit].green, battleModels[unit].blue);
    SetRotMatrix(&battleModels[unit].root.m);
    SetTransMatrix(&battleModels[unit].root.m);
    for (i = 0; i < actor_weapons[unit].partCount; i++) {
        RotMatrixYXZ(&actor_weapons[unit].parts[i].turn, &actor_weapons[unit].parts[i].m);
    }
    for (i = 0; i < actor_weapons[unit].partCount; i++) {
        ApplyChildMatrix(&actor_weapons[unit].parts[i]);
        if (actor_weapons[unit].models[i] != 0) {
            request->model = actor_weapons[unit].models[i];
            request->flags = actor_weapons[unit].partFlags[i] | 0x180;
            request->textureScroll = 0;
            request->fade = battleModels[unit].transparency;
            request->texturePage = 32;
            request->palette = battleModels[unit].slotOffset;
            if (!(battleModels[unit].displayFlags & SHOW_HIDDEN)) {
                battle_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, battle_packet_pointer);
            }
        }
    }
}

/*
 * @routine battle 800BB2A8 DrawActorWeapon
 * WHAT IT DOES: Gives Cloud's last sword the brightness that GetCloudHpRatio asks for.
 * HOW: Only for the first character with weapon model 15, and only when the value has changed. The three corner
 *      colours of 34 faces are made grey from their red part, then masked with the new value.
 * Entry: the unit. Exit: nothing; the colours in the character's file are changed.
 */
void DrawActorWeapon(u8 unit)
{
    s32 i;
    s32 file;
    s32 offset;
    u32 shade;
    u32 *colours;

    if (battleModels[unit].modelId == 0 && (GetMemberBattleRecord(unit)->weaponModel & 0xF) == 15) {
        sword_shade = GetCloudHpRatio();
        if (sword_shade != sword_shade_before) {
            shade = sword_shade >> 8;
            shade = ((shade << 8) + shade) | 0xFFFF0000;
            for (i = 0; i < 34; i++) {
                file = unit * CHARACTER_FILE;
                offset = sword_face_places[i] + (s32)partyWeaponModels;
                colours = (u32 *)(file + offset);
                colours[0] = ((colours[0] & 0xFFFF0000) | (colours[0] & 0xFF0000) >> 8 | (colours[0] & 0xFF0000) >> 16) & shade;
                colours[1] = ((colours[1] & 0xFFFF0000) | (colours[1] & 0xFF0000) >> 8 | (colours[1] & 0xFF0000) >> 16) & shade;
                colours[2] = ((colours[2] & 0xFFFF0000) | (colours[2] & 0xFF0000) >> 8 | (colours[2] & 0xFF0000) >> 16) & shade;
            }
        }
        sword_shade_before = sword_shade;
    }
}

/*
 * @routine battle 800BB430 SetActorPicturePlace
 * WHAT IT DOES: Tells the models of a unit's parts where their picture lies in video memory.
 * HOW: Hands the value to ModelMovePage for each part that has a model.
 * Entry: the unit, the value. Exit: nothing.
 */
void SetActorPicturePlace(s16 unit, s16 value)
{
    s32 i;

    for (i = 0; i < battleModels[unit].partCount; i++) {
        if (battleModels[unit].partModels[i] != 0) {
            ModelMovePage(battleModels[unit].partModels[i], value);
        }
    }
}

/*
 * @routine battle 800BB4F8 StagePictureLoad
 * WHAT IT DOES: Sends the picture of the stage to video memory.
 * HOW: The picture is the last part of the stage's file, which was read to 801B0000: its count says which.
 * Entry: nothing. Exit: nothing.
 */
void StagePictureLoad(void)
{
    s32 *file;

    file = (s32 *)OVERLAY;
    EffectTexturesLoad((u8 *)(file[file[0]] + (s32)file), 0, 0, 0);
}

/*
 * @routine battle 800BB538 ResetActorMatrices
 * WHAT IT DOES: Hangs a unit's model on the right node of the stage and puts it in its first pose.
 * HOW: On a stage of kind 2 the two sides stand on nodes of their own. The unit in the fourth place, which a summon
 *      takes, hangs on the camera.
 * Entry: the unit, its skeleton, whether it is an enemy. Exit: nothing.
 */
void ResetActorMatrices(s16 unit, s32 skeleton, s32 enemy)
{
    StageHeader *stage;

    stage = STAGE_HEADER;
    if (stage->kind == 2) {
        if (enemy == 0) {
            SetMatrixParent(&stagePartMatrices[0], &battleModels[unit].root);
        } else {
            SetMatrixParent(&stagePartMatrices[1], &battleModels[unit].root);
        }
    } else if (unit == 3) {
        SetMatrixParent(&battle_camera_matrix, &battleModels[unit].root);
    } else {
        SetMatrixParent(&stagePartMatrices[0], &battleModels[unit].root);
    }
    SetMatrixParent(&battleModels[unit].root, &battleModels[unit].parts[0]);
    SetupActorSkeleton(&battleModels[unit].partCount, skeleton, unit);
}

/*
 * @routine battle 800BB67C SetMatrixParent
 * WHAT IT DOES: Hangs one node on another.
 * HOW: Notes the parent in the child.
 * Entry: the parent, the child. Exit: nothing.
 */
void SetMatrixParent(Node *parent, Node *child)
{
    child->parent = parent;
}
