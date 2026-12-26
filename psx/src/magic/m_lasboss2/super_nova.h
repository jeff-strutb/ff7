/* What the parts of an attack of the last battle share. The stage is hidden, and lights, shells and specks before a black sky grow until the
 * picture goes white. Everything is placed before the camera, whatever way that looks. */
#ifndef SUPER_NOVA_H
#define SUPER_NOVA_H

/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define ACTORS 10
#define SPECKS 100
#define SPECK_FRAMES 30

/* SkyActor.displayFlags */
#define ACTOR_HALTED 0x02

/* SkyActor.requestFlags */
#define FADE_OUT 0x02
#define FADE_IN 0x04

/* The command for the sound driver, with the middle of the picture as the place of the sound. */
#define RUN_SOUND(command, sound) \
    sound_command[0] = (command); \
    sound_first_value = 64; \
    sound_second_value = (sound); \
    RunSoundCommand()

/* Draws a sprite or a model with the matrix that was set before, and moves the packet pointer on. */
#define DRAW_SPRITE(request) \
    super_nova_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&(request), battle_frame->depths, 12, super_nova_next_packet)
#define DRAW_MODEL(request) \
    super_nova_next_packet = DrawEffectModel(&(request), battle_frame->depths, 12, super_nova_next_packet)

/* The same light for all three colours of a sprite. */
#define SET_GREY(request, shade) \
    (request).colour.r = (request).colour.g = (request).colour.b = (shade)

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x25];
    u8 displayFlags;            /* 025 */
    u8 unk026[0xE];
    u8 attachPart9;             /* 034 */
    u8 unk035[9];
    u8 requestFlags;            /* 03E */
    u8 unk03F[0xB5D];
} SkyActor;

/* One speck that flies at the camera. */
typedef struct {
    s16 inUse;                  /* 00 */
    s16 age;                    /* 02 */
    SVECTOR place;              /* 04 */
    u8 unk0C[8];                /* 0C */
} SuperNovaSpeck;

extern s16 sound_command[];
extern s32 sound_first_value;
extern s32 sound_second_value;
extern u8 cinematicEffectActive;
extern SkyActor battleModels[];

extern u8 super_nova_textures[];
extern TintedSpriteRequest super_nova_backdrop_request;
extern SVECTOR super_nova_backdrop_turn;
extern SpriteAnimation *super_nova_backdrop_animations[];
extern SVECTOR super_nova_first_shell_turn;
extern ModelDrawRequest super_nova_first_shell_request;
extern SVECTOR super_nova_pulse_shell_turn;
extern ModelDrawRequest super_nova_pulse_shell_request;
extern TintedSpriteRequest super_nova_shrinking_light_request;
extern SVECTOR super_nova_shrinking_light_turn;
extern SpriteAnimation *super_nova_shrinking_light_animations[];
extern SVECTOR super_nova_small_shell_turn;
extern ModelDrawRequest super_nova_small_shell_request;
extern SVECTOR super_nova_staying_shell_turn;
extern ModelDrawRequest super_nova_staying_shell_request;
extern SVECTOR super_nova_white_shell_turn;
extern ModelDrawRequest super_nova_white_shell_request;
extern TintedSpriteRequest super_nova_turning_light_request;
extern SVECTOR super_nova_turning_light_turn;
extern TintedSpriteRequest super_nova_still_glow_request;
extern SVECTOR super_nova_still_glow_turn;
extern TintedSpriteRequest super_nova_turning_glow_request;
extern SVECTOR super_nova_turning_glow_turn;
extern TintedSpriteRequest super_nova_bright_glow_request;
extern SVECTOR super_nova_bright_glow_turn;
extern MATRIX super_nova_speck_matrix;
extern s16 super_nova_shell_index;
extern s16 super_nova_shell_row[];
extern SuperNovaSpeck super_nova_specks[SPECKS];
extern void *super_nova_next_packet;
extern s16 super_nova_display_flags[ACTORS];
extern s32 super_nova_targets;

extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void SetTile1(TILE_1 *dot);
extern void SetSemiTrans(void *packet, s32 on);

extern void RunSoundCommand(void);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);

extern void SuperNovaPacketBufferTask(void);
extern MATRIX *SetSuperNovaPictureMatrix(SVECTOR *place, SVECTOR *turn, s16 size);
extern void DrawSuperNovaBackdrop(void);
extern void DrawSuperNovaFirstShell(void);
extern void DrawSuperNovaPulseShell(void);
extern void DrawSuperNovaShrinkingLight(void);
extern void DrawSuperNovaSmallShell(void);
extern void DrawSuperNovaStayingShell(void);
extern void DrawSuperNovaWhiteShell(void);
extern void DrawSuperNovaTurningLight(void);
extern void DrawSuperNovaStillGlow(void);
extern void DrawSuperNovaTurningGlow(void);
extern void DrawSuperNovaBrightGlow(void);
extern void AddSuperNovaSpeck(void);
extern void RunSuperNovaSpecks(void);
extern void RunSuperNova(void);

#endif
