/* The same code as magic/m_hakugek1/twin_mortar.c, with the addresses of m_hakugek2 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    u8 unk00[4];                /* 00 */
    u8 frames;                  /* 04: how many it has */
    u8 unk05[3];                /* 05 */
} SpriteAnimation;
typedef struct {
    SpriteAnimation *animation;              /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08: 0x8000 takes the palette given here */
    s16 palette;                /* 0A */
} SpriteFrameRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern s32 StartDrawTask(void (*task)(void));
extern s32 single_mortar_muzzle_frames;
extern SpriteFrameRequest single_mortar_muzzle_request;
extern void *single_mortar_packet_pointer;
extern void *battle_packet_pointer;
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern TintedSpriteRequest single_mortar_fragment_request;
extern SpriteAnimation *single_mortar_fragment_animations[];
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
void RunSingleMortar(void);

/*
 * @routine m_hakugek2 801B04C8 DrawSingleMortarMuzzle
 * WHAT IT DOES: Draws the fire at a muzzle.
 * HOW: The sprite is turned along the line of fire, tilted by an eighth of a turn and played frame by frame. Ends after its last frame.
 * Entry: nothing; in the running task step is the turn. Exit: the packet pointer moves on.
 */
void DrawSingleMortarMuzzle(void)
{
    MATRIX world;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        world.m[i][0] = world.m[i][1] = world.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)world.t, &flag);
    world.m[0][0] = world.m[1][1] = world.m[2][2] = 0x3000;
    MulMatrix(&world, &battle_camera_matrix);
    RotMatrixYXZ(&task->step, &turned);
    MulMatrix(&world, &turned);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    single_mortar_muzzle_request.frame = task->frame;
    single_mortar_packet_pointer = DrawEffectSpriteFrame(&single_mortar_muzzle_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == single_mortar_muzzle_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek2 801B062C DrawSingleMortarFragment
 * WHAT IT DOES: Moves and draws one fragment of a shell.
 * HOW: It faces the camera, spins by 512 a frame and falls, faster by 20 a frame. stepC picks one of nine pictures, three of each of three
 *      sprites; the first two sprites are the same one. Fades from frame 13 on and ends at 20.
 * Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawSingleMortarFragment(void)
{
    MATRIX turned;
    MATRIX world;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 light;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        world.m[0][i] = world.m[1][i] = world.m[2][i] = 0;
    }
    light = task->frame < 12 ? 8 : 20 - task->frame;
    turn.vx = turn.vy = 0;
    turn.vz = task->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)world.t, &flag);
    world.m[0][0] = world.m[1][1] = world.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&world, &turned);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    single_mortar_fragment_request.frame = task->stepC % 3;
    single_mortar_fragment_request.animation = single_mortar_fragment_animations[task->stepC / 3];
    single_mortar_fragment_request.colour.r = single_mortar_fragment_request.colour.g = single_mortar_fragment_request.colour.b = light << 4;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&single_mortar_fragment_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 20;
        task->valueC += 512;
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek2 801B10A0 StartSingleMortarOnTarget
 * WHAT IT DOES: Starts the task of the single mortar for one target and plays the sound of the shot.
 * HOW: The task keeps the middle of the attacker, where other tasks hold their step the middle of the target, and both actors.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartSingleMortarOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunSingleMortar)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
    PlayBattleSoundAtActor(20, attacker, 0);
}
