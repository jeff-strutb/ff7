/* The same code as magic/m_energy/energy_shot.c, with the addresses of m_hado (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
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
extern void *battle_packet_pointer;
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern void *DrawEffectSpriteFrame(SpriteFrameRequest *request, u32 *order, s32 shift, void *packet);
typedef struct {
    SpriteAnimation *animation; /* 00 */
    CVECTOR colour;             /* 04 */
    u16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} TintedSpriteRequest;
extern MATRIX battle_camera_matrix;
extern void RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);
#undef battleModels
#define DRAW_SPRITE(request, packets) \
    packets = DrawEffectSpriteFrame((SpriteFrameRequest *)(request), battle_frame->depths, 12, packets)
typedef struct {
    MATRIX matrix;              /* 00 */
    SVECTOR turn;               /* 20 */
    SVECTOR place;              /* 28 */
    s32 unk30;                  /* 30 */
} FigurePart;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[4];
    s16 homeTurn;               /* 018 */
    u8 unk01A[0xB];
    u8 displayFlags;            /* 025 */
    u8 unk026[5];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 unk036[0x12A];
    SVECTOR turn;               /* 160 */
    SVECTOR place;              /* 168 */
    u8 unk170[4];
    FigurePart parts[50];       /* 174 */
} JointedFigure;
extern JointedFigure battleModels[];
extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern TintedSpriteRequest wave_shot_fragment_request;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
extern void SetFarColor(s32 r, s32 g, s32 b);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
#define DRAW_MODEL(request, packets) \
    packets = DrawEffectModel(request, battle_frame->depths, 12, packets)
extern SVECTOR wave_shot_ring_turn;
extern ModelDrawRequest wave_shot_ring_request;
extern void *wave_shot_packet_pointer;
#define DRAW_HALF_CLEAR 0x08
#define DRAW_OWN_SHADE 0x80
extern SVECTOR camera_target;
extern s32 rand(void);
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);
#define DRAW_BOTH_SIDES 0x20
extern MovingEffectTask drawTasks[];
#define DUST_A_FRAME 6
extern s32 wave_shot_dome_model[];
extern s32 wave_shot_dome_shade_model[];
extern s16 wave_shot_dome_light;
extern ModelDrawRequest wave_shot_dome_request;
extern void DrawWaveShotCloud(void);
extern MATRIX *PlaceScaledBillboard(SVECTOR *place, s16 size, s32 nearer);
extern s32 wave_shot_explosion_picture_count;
extern SpriteFrameRequest wave_shot_explosion_request;
extern TintedSpriteRequest wave_shot_muzzle_request;
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);
#define FLIGHT_FRAMES 6
extern s32 wave_shot_beam_model_1[];
extern s32 wave_shot_beam_model_2[];
extern s16 wave_shot_beam_light;
extern ModelDrawRequest wave_shot_beam_request;
extern SVECTOR wave_shot_beam_turn;
extern MATRIX wave_shot_matrix;
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 wave_shot_ball_model_1[];
extern s32 wave_shot_ball_model_2[];
extern s32 wave_shot_ball_model_3[];
extern s16 wave_shot_ball_light;
extern VECTOR wave_shot_ball_scale;
extern ModelDrawRequest wave_shot_ball_request;
extern TintedSpriteRequest wave_shot_ball_light_request;
extern SVECTOR wave_shot_ball_turn;
extern SVECTOR wave_shot_ball_place;
extern s32 StartEffectTask(void (*task)(void));
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern u8 stage_colour_red;
extern u8 stage_colour_green;
extern u8 stage_colour_blue;
extern void FadeStageBrightness(s32 level, s32 frames);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
void RunWaveShot(void);
extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern u8 wave_shot_textures[];
extern void WaveShotPacketBufferTask(void);
void StartWaveShotOnTarget(s32 target, s32 attacker);

/*
 * @routine m_hado 801B0584 DrawWaveShotFragment
 * WHAT IT DOES: Draws one glowing fragment thrown up by the wave shot and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
 * Entry: nothing; the running task holds the place, the step, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawWaveShotFragment(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 22 ? 8 : 30 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    wave_shot_fragment_request.frame = piece->stepC;
    wave_shot_fragment_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    wave_shot_fragment_request.colour.r = wave_shot_fragment_request.colour.g = wave_shot_fragment_request.colour.b = light << 4;
    DRAW_SPRITE(&wave_shot_fragment_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->valueC += 0x200;
        piece->frame++;
        if (piece->frame == 30) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B07A0 DrawWaveShotRing
 * WHAT IT DOES: Draws the ring that spreads from the place that was hit.
 * HOW: The ring grows from nothing and fades out in 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveShotRing(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    RotMatrix(&wave_shot_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    wave_shot_ring_request.fade = ring->frame * 256;
    DRAW_MODEL(&wave_shot_ring_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 15) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B08E8 DrawWaveShotDome
 * WHAT IT DOES: Draws the dome of light that opens where the wave shot hits.
 * HOW: Two domes turn against each other and grow; the outer one is drawn a second time with its own shade. For 22 frames 6 clouds of dust start
 *      on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the dome ends at 30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawWaveShotDome(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *dome;
    MovingEffectTask *cloud;
    s16 distance;
    s16 angle;
    s16 i;

    dome = &effect_tasks[current_effect_task];
    turn.vy = dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 300 + 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    wave_shot_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    wave_shot_dome_request.model = wave_shot_dome_model;
    wave_shot_dome_request.fade = wave_shot_dome_light << 3;
    DRAW_MODEL(&wave_shot_dome_request, wave_shot_packet_pointer);
    wave_shot_dome_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    wave_shot_dome_request.model = wave_shot_dome_shade_model;
    wave_shot_dome_request.fade = 0x1000 - wave_shot_dome_light * 512;
    DRAW_MODEL(&wave_shot_dome_request, wave_shot_packet_pointer);
    turn.vy = -dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 280 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    wave_shot_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    wave_shot_dome_request.model = wave_shot_dome_model;
    wave_shot_dome_request.fade = wave_shot_dome_light << 3;
    DRAW_MODEL(&wave_shot_dome_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (i = 0; i < DUST_A_FRAME; i++) {
                angle = rand() % 0x1000;
                cloud = &drawTasks[StartDrawTask(DrawWaveShotCloud)];
                cloud->place.vx = dome->place.vx + (rcos(angle) * distance >> 12);
                cloud->place.vz = dome->place.vz + (rsin(angle) * distance >> 12);
                cloud->place.vy = -150;
                cloud->stepC = 2;
            }
        }
        camera_target.vy += dome->frame % 2 * 16 - 8;
        if (dome->frame > 14) {
            wave_shot_dome_light--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B0D04 DrawWaveShotExplosion
 * WHAT IT DOES: Draws one explosion near the target.
 * HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveShotExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&explosion->place, 0x2000, 0);
    wave_shot_explosion_request.frame = explosion->frame;
    DRAW_SPRITE(&wave_shot_explosion_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        explosion->frame++;
        if (explosion->frame >= wave_shot_explosion_picture_count) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B0DC0 DrawWaveShotMuzzleLight
 * WHAT IT DOES: Draws the light at the place the shot leaves from.
 * HOW: It gets smaller from the start and darker from frame 6 on, and changes between two pictures. It ends after 10 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawWaveShotMuzzleLight(void)
{
    MovingEffectTask *muzzle;
    s16 light;

    muzzle = &effect_tasks[current_effect_task];
    light = muzzle->frame < 6 ? 4 : 10 - muzzle->frame;
    PlaceScaledBillboard(&muzzle->place, 0x3000 - muzzle->frame * 600, 0);
    wave_shot_muzzle_request.frame = muzzle->frame % 2;
    wave_shot_muzzle_request.colour.r = wave_shot_muzzle_request.colour.g = wave_shot_muzzle_request.colour.b = light << 5;
    DRAW_SPRITE(&wave_shot_muzzle_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        muzzle->frame++;
        if (muzzle->frame == 10) {
            muzzle->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B0EF8 DrawWaveShotBeam
 * WHAT IT DOES: Draws the beam between the attacker and the ball of energy.
 * HOW: Two models one after the other, turned the way the shot flies. They get longer up to the target and thinner, and fade out from frame 7 on.
 *      The beam ends after 10 frames.
 * Entry: nothing; the running task holds the place and the full length in valueD. Exit: the packet pointer moves on.
 */
void DrawWaveShotBeam(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *beam;

    beam = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&wave_shot_beam_turn, &matrix);
    MulMatrix0(&wave_shot_matrix, &matrix, &matrix);
    scale.vx = scale.vz = 0x2000 - beam->frame * 512;
    scale.vy = beam->valueD * beam->frame / FLIGHT_FRAMES;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = beam->place.vx;
    matrix.t[1] = beam->place.vy;
    matrix.t[2] = beam->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    wave_shot_beam_request.fade = 0x1000 - wave_shot_beam_light * 256;
    wave_shot_beam_request.model = wave_shot_beam_model_1;
    DRAW_MODEL(&wave_shot_beam_request, wave_shot_packet_pointer);
    wave_shot_beam_request.model = wave_shot_beam_model_2;
    DRAW_MODEL(&wave_shot_beam_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        if (beam->frame > 6) {
            wave_shot_beam_light -= 2;
        }
        beam->frame++;
        if (beam->frame == 10) {
            beam->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B10F0 DrawWaveShotBall
 * WHAT IT DOES: Draws the ball of energy on its flight.
 * HOW: Its place is on the line to the target, one sixth further each frame. Three models lie in each other and a sprite over them. They lose
 *      their light from frame 3 on; the ball ends after 10 frames.
 * Entry: nothing; the running task holds the place it left from and the distance in valueD. Exit: the packet pointer moves on.
 */
void DrawWaveShotBall(void)
{
    MATRIX matrix;
    MATRIX view;
    s32 flag;
    MovingEffectTask *ball;

    ball = &effect_tasks[current_effect_task];
    wave_shot_ball_place.vx = 0;
    wave_shot_ball_place.vy = 0;
    wave_shot_ball_place.vz = ball->valueD * ball->frame / FLIGHT_FRAMES;
    wave_shot_matrix.t[0] = ball->place.vx;
    wave_shot_matrix.t[1] = ball->place.vy;
    wave_shot_matrix.t[2] = ball->place.vz;
    SetRotMatrix(&wave_shot_matrix);
    SetTransMatrix(&wave_shot_matrix);
    RotTransSV(&wave_shot_ball_place, &wave_shot_ball_place, &flag);
    RotMatrixYXZ(&wave_shot_ball_turn, &matrix);
    MulMatrix0(&wave_shot_matrix, &matrix, &matrix);
    ScaleMatrix(&matrix, &wave_shot_ball_scale);
    matrix.t[0] = wave_shot_ball_place.vx;
    matrix.t[1] = wave_shot_ball_place.vy;
    matrix.t[2] = wave_shot_ball_place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    wave_shot_ball_request.fade = wave_shot_ball_light << 4;
    wave_shot_ball_request.model = wave_shot_ball_model_1;
    DRAW_MODEL(&wave_shot_ball_request, wave_shot_packet_pointer);
    wave_shot_ball_request.model = wave_shot_ball_model_2;
    DRAW_MODEL(&wave_shot_ball_request, wave_shot_packet_pointer);
    wave_shot_ball_request.model = wave_shot_ball_model_3;
    DRAW_MODEL(&wave_shot_ball_request, wave_shot_packet_pointer);
    PlaceScaledBillboard(&wave_shot_ball_place, 0x3000, 0);
    wave_shot_ball_light_request.colour.r = wave_shot_ball_light_request.colour.g = wave_shot_ball_light_request.colour.b = wave_shot_ball_light * 20;
    wave_shot_ball_light_request.frame = ball->frame % 2;
    DRAW_SPRITE(&wave_shot_ball_light_request, wave_shot_packet_pointer);
    if (!battle_paused) {
        if (ball->frame > 2) {
            wave_shot_ball_light--;
        }
        ball->frame++;
        if (ball->frame == 10) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_hado 801B1850 StartWaveShotOnTarget
 * WHAT IT DOES: Starts the wave shot on one target.
 * HOW: Keeps the place the shot leaves from and the target's middle, and makes the matrix that points from one to the other. The stage goes dark
 *      and the attacker gives a sound.
 * Entry: target, attacker. Exit: one task more.
 */
void StartWaveShotOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    SVECTOR way;

    task = &effect_tasks[StartEffectTask(RunWaveShot)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart6, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    way.vx = task->step.vx - task->place.vx;
    way.vy = task->step.vy - task->place.vy;
    way.vz = task->step.vz - task->place.vz;
    BuildDirectionMatrix(&way, &wave_shot_matrix);
    task->target = target;
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
    PlayBattleSoundAtActor(250, attacker, 64);
}

/*
 * @routine m_hado 801B1990 StartWaveShot
 * WHAT IT DOES: Starts the wave shot.
 * HOW: Starts the task that changes the packet buffers, loads the textures and lets the shots at the targets follow each other, 4 frames apart.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartWaveShot(s32 targets, s32 attacker)
{
    StartEffectTask(WaveShotPacketBufferTask);
    EffectTexturesLoad(wave_shot_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartWaveShotOnTarget);
}
