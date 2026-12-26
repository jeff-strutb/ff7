/* An attack of the last battle: an orb grows before the attacker, bursts, and a beam goes through the targets with rings running along it. */
#ifndef ORB_BEAM_H
#define ORB_BEAM_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10

/* The command for the sound driver, with the middle of the picture as the place of the sound. */
#define RUN_SOUND(command, sound) \
    do { \
        sound_command[0] = (command); \
        sound_first_value = 64; \
        sound_second_value = (sound); \
        RunSoundCommand(); \
    } while (0)

/* Draws a sprite or a model with the matrix that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request, packets) packets = DrawEffectSpriteFrame(&(request), battle_frame->depths, 12, packets)
#define DRAW_MODEL(request, packets) packets = DrawEffectModel(&(request), battle_frame->depths, 12, packets)

/* Everything that shows one actor in the battle, with the field used here. */
typedef struct {
    u8 unk000[0x3A];
    u8 attachPart15;            /* 03A: where the orb is */
    u8 unk03B[0xB61];
} AttackActor;

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

extern s16 sound_command[];
extern s32 sound_first_value;
extern s32 sound_second_value;
extern u8 cinematicEffectActive;
extern AttackActor battleModels[];

extern u8 lasboss1_textures[];
extern s32 lasboss1_bolt_frames;                  /* how many pictures the bolt's animation has */
extern LongAnimation lasboss1_dust_animation;
extern LongAnimation lasboss1_debris_animation;
extern s16 lasboss1_ring_width;
extern s16 lasboss1_camera_script[];
extern SpriteFrameRequest lasboss1_orb_spark_request;
extern SpriteFrameRequest lasboss1_bolt_request;
extern ModelDrawRequest lasboss1_orb_request;
extern SVECTOR lasboss1_orb_spark_step;
extern SpriteFrameRequest lasboss1_dust_request;
extern SpriteFrameRequest lasboss1_debris_request;
extern VECTOR lasboss1_shell_scale;
extern ModelDrawRequest lasboss1_shell_request;
extern VECTOR lasboss1_beam_scale;
extern SVECTOR lasboss1_beam_turn;
extern ModelDrawRequest lasboss1_beam_request;
extern SVECTOR lasboss1_ring_turn;
extern ModelDrawRequest lasboss1_ring_request;
extern s16 lasboss1_camera_shake;
extern SVECTOR lasboss1_space_turn;
extern void *lasboss1_next_packet;
extern s16 lasboss1_targets;
extern SVECTOR lasboss1_target_middle;
extern MATRIX lasboss1_space_matrix;

extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);

extern void RunSoundCommand(void);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);

extern void StartLasboss1Camera(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void Lasboss1PacketBufferTask(void);
extern void FlashLasboss1Screen(void);
extern void DrawLasboss1OrbSpark(void);
extern void DrawLasboss1HitPicture(void);
extern void DrawLasboss1Bolt(void);
extern void DrawLasboss1Orb(void);
extern void DrawLasboss1Dust(void);
extern void DrawLasboss1Debris(void);
extern void DrawLasboss1Shell(void);
extern void RunLasboss1Spray(void);
extern void DrawLasboss1Beam(void);
extern void DrawLasboss1Ring(void);
extern void ShakeLasboss1Camera(void);
extern void RunLasboss1(void);

#endif
