/* The same code as magic/m_hikari/light_flash.c, with the addresses of m_hikari2 (tools/clone.py). */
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
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 stepX;                  /* 0C */
    s16 stepY;                  /* 0E: often an angle */
    s16 stepZ;                  /* 10 */
    s16 valueB;                 /* 12: often how fast that angle grows */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18 */
    s16 stepD;                  /* 1A */
    s16 valueE;                 /* 1C: often which one of several it is */
    s16 valueF;                 /* 1E */
} ShownEffectTask;
#define RUNNING_TASK ((ShownEffectTask *)&effect_tasks[current_effect_task])
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u16 shadowScaleX;           /* 008 */
    u16 shadowScaleZ;           /* 00A */
    u8 unk00C[6];
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x11];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[6];
    u8 attachPart7;             /* 032: body parts an effect may hang on */
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x10B];
    MATRIX matrix;              /* 140 */
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 blue_glow_flash_frames;
extern SpriteFrameRequest blue_glow_flash_request;
extern void *blue_glow_packet_pointer;
extern s32 rand(void);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
#define START_TASK(run) ((ShownEffectTask *)&effect_tasks[StartEffectTask(run)])
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern void ShowTargetHit(s32 target);
#define ACTORS 10
#define SOUND_IN_THE_MIDDLE 64
#define STAGE_DARK 0x1000
#define ACTOR_HALTED 0x02
extern s16 stage_fade_level;
extern s32 ratan2(s32 y, s32 x);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void StartBlueGlow(s32 frames);
extern void EndBlueGlow(s32 frames);
#define EXPLOSION_SOUND 149
extern s16 blue_glow_display_flags[];
extern void DrawBlueGlowExplosion(void);
void RunBlueHikari(void);
void DrawBlueHikariFlash(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
#define FLASH_SOUND 107
extern u8 blue_glow_textures_1[];
extern u8 blue_glow_textures_2[];
extern void BlueHikariPacketBufferTask(void);
void StartBlueHikariOnTarget(s32 target, s32 attacker);

/*
 * @routine m_hikari2 801B0228 DrawBlueHikariFlash
 * WHAT IT DOES: Draws the flash at the attacker.
 * HOW: Shows one picture of its sprite each frame and ends the task after the last.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawBlueHikariFlash(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    blue_glow_flash_request.frame = task->frame;
    blue_glow_packet_pointer = DrawEffectSpriteFrame(&blue_glow_flash_request, battle_frame->depths, 12, blue_glow_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == blue_glow_flash_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari2 801B039C RunBlueHikari
 * WHAT IT DOES: Runs the attack on one target frame by frame.
 * HOW: Frame 0 starts the flash, 100 before the attacker. In frames 2 and 3 the stage is dark and every actor halts. A blue glow
 *      comes in frame 4 and goes from 20 on. Frame 30 tells the battle of the hit, and two explosions a frame open at random
 *      places around the target in frames 31 to 34. The task ends at 40.
 * Entry: nothing; the running task has the place the flash comes from, a second place where others have their step, and the target in stepD.
 * Exit: nothing.
 */
void RunBlueHikari(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    SVECTOR ahead;
    MATRIX aim;
    s32 flag;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = START_TASK(DrawBlueHikariFlash);
            piece->stepX = 0;
            piece->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
            ahead.vx = ahead.vy = 0;
            ahead.vz = 100;
            RotMatrixYXZ((SVECTOR *)&piece->stepX, &aim);
            aim.t[0] = aim.t[1] = aim.t[2] = 0;
            SetRotMatrix(&aim);
            SetTransMatrix(&aim);
            RotTransSV(&ahead, &ahead, &flag);
            piece->place.vx = task->place.vx + ahead.vx;
            piece->place.vy = task->place.vy + ahead.vy;
            piece->place.vz = task->place.vz + ahead.vz;
        }
        if (task->frame == 2) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            stage_fade_level = STAGE_DARK;
            for (i = 0; i < ACTORS; i++) {
                blue_glow_display_flags[i] = battleModels[i].displayFlags;
                battleModels[i].displayFlags |= ACTOR_HALTED;
            }
        }
        if (task->frame == 4) {
            stage_fade_level = 0;
            StartBlueGlow(15);
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].displayFlags = blue_glow_display_flags[i];
            }
        }
        if (task->frame == 20) {
            EndBlueGlow(15);
        }
        if (task->frame == 30) {
            ShowTargetHit(task->stepD);
            PlayBattleSoundAtActor(EXPLOSION_SOUND, task->stepD, SOUND_IN_THE_MIDDLE);
        }
        if (task->frame > 30 && task->frame < 35) {
            for (i = 0; i < 2; i++) {
                piece = START_TASK(DrawBlueGlowExplosion);
                GetActorBonePosition(task->stepD, battleModels[task->stepD].centerPart, &piece->place);
                piece->place.vx += rand() % 1000 - 500;
                piece->place.vy += rand() % 1000 - 500;
                piece->place.vz += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari2 801B07CC StartBlueHikariOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The flash comes from the attacker's body part 9.
 * Entry: target: the actor that is hit. attacker: the actor who attacks. Exit: nothing.
 */
void StartBlueHikariOnTarget(s32 target, s32 attacker)
{
    ShownEffectTask *task;

    task = START_TASK(RunBlueHikari);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    task->stepD = target;
}

/*
 * @routine m_hikari2 801B0854 StartBlueHikariTasks
 * WHAT IT DOES: Loads the textures and starts the attack on every target.
 * HOW: Four frames lie between one target and the next.
 * Entry: targets: the mask of the targets. attacker: the actor who attacks. Exit: nothing.
 */
void StartBlueHikariTasks(s32 targets, s32 attacker)
{
    StartEffectTask(BlueHikariPacketBufferTask);
    EffectTexturesLoad(blue_glow_textures_1, 0, 0, 0);
    EffectTexturesLoad(blue_glow_textures_2, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartBlueHikariOnTarget);
    PlayBattleSoundAtActor(FLASH_SOUND, attacker, SOUND_IN_THE_MIDDLE);
}
