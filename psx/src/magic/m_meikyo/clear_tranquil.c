/* The limit break Clear Tranquil: lines of light gather over every target, a disc of light grows there and breaks up into drops. */
#include "../m_raise/spell_calls.h"

#define PARTICLES 300

/* Particle.kind */
#define PARTICLE_FREE 0
#define PARTICLE_STREAK 1
#define PARTICLE_DROP 2

#define STREAK_FRAMES 10
#define DROP_FRAMES 16

typedef struct {
    s16 kind;                   /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C: of a drop; for a streak its turn */
} Particle;

/* A corner as one word. */
#define SCREEN_POINT(x) (*(u32 *)&(x))

extern u8 clear_tranquil_textures[];
extern s32 clear_tranquil_disc_model_1[];
extern s32 clear_tranquil_disc_model_2[];
extern TintedSpriteRequest clear_tranquil_drop_request;
extern ModelDrawRequest clear_tranquil_disc_request;
extern SVECTOR clear_tranquil_disc_turn;
extern void *clear_tranquil_packet_pointer;
extern Particle clear_tranquil_particles[];
extern s16 clear_tranquil_targets;

extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern void SetLineG2(LINE_G2 *line);
extern void SetSemiTrans(void *packet, s32 on);

extern void ClearTranquilPacketBufferTask(void);

/*
 * @routine m_meikyo 801B0094 UpdateClearTranquilDrop
 * WHAT IT DOES: Draws one drop and moves it.
 * HOW: It goes to black over its 16 frames. While the battle is paused it is drawn but does not move.
 * Entry: the drop. Exit: the packet pointer moves on; the drop is free after its last frame.
 */
void UpdateClearTranquilDrop(Particle *drop)
{
    PlaceScaledBillboard(&drop->place, 0x800, 0);
    clear_tranquil_drop_request.colour.r = clear_tranquil_drop_request.colour.g = clear_tranquil_drop_request.colour.b = 128 - drop->frame * 8;
    DRAW_SPRITE(&clear_tranquil_drop_request, clear_tranquil_packet_pointer);
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->frame++;
        if (drop->frame == DROP_FRAMES) {
            drop->kind = PARTICLE_FREE;
        }
    }
}

/*
 * @routine m_meikyo 801B0180 UpdateClearTranquilStreak
 * WHAT IT DOES: Draws one streak of light that runs to its place.
 * HOW: It lies along its own turn, from 600 to 200 for every frame that is left, so it gets nearer and shorter. It is a half clear line that is black
 *      at its far end. It is not drawn when that end is behind the camera. While the battle is paused it is drawn but does not go on.
 * Entry: the streak. Exit: the packet pointer moves on; the streak is free after 10 frames.
 */
void UpdateClearTranquilStreak(Particle *streak)
{
    MATRIX matrix;
    SVECTOR farEnd;
    SVECTOR nearEnd;
    s32 flag;
    s32 cue;
    LINE_G2 *line;
    s32 depth;

    RotMatrixYXZ(&streak->step, &matrix);
    matrix.t[0] = streak->place.vx;
    matrix.t[1] = streak->place.vy;
    matrix.t[2] = streak->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    farEnd.vz = (STREAK_FRAMES - streak->frame) * 600;
    farEnd.vx = farEnd.vy = 0;
    RotTransSV(&farEnd, &farEnd, &flag);
    nearEnd.vz = (STREAK_FRAMES - streak->frame) * 200;
    nearEnd.vx = nearEnd.vy = 0;
    RotTransSV(&nearEnd, &nearEnd, &flag);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    line = clear_tranquil_packet_pointer;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    depth = RotTransPers(&farEnd, &SCREEN_POINT(line->x0), &cue, &flag);
    if (depth > 0) {
        line->r0 = line->g0 = line->b0 = 0;
        line->r1 = 0;
        line->g1 = line->b1 = 128;
        RotTransPers(&nearEnd, &SCREEN_POINT(line->x1), &cue, &flag);
        AddPrim(&battle_frame->depths[depth >> 2], line);
        clear_tranquil_packet_pointer = line + 1;
    }
    if (!battle_paused) {
        streak->frame++;
        if (streak->frame == STREAK_FRAMES) {
            streak->kind = PARTICLE_FREE;
        }
    }
}

/*
 * @routine m_meikyo 801B0378 DrawClearTranquilParticles
 * WHAT IT DOES: Draws and moves all particles.
 * HOW: Each by its kind; free ones are left out.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawClearTranquilParticles(void)
{
    Particle *particle;
    s16 i;

    i = 0;
    for (particle = clear_tranquil_particles; i < PARTICLES; i++, particle++) {
        switch (particle->kind) {
        case PARTICLE_STREAK:
            UpdateClearTranquilStreak(particle);
            break;
        case PARTICLE_DROP:
            UpdateClearTranquilDrop(particle);
        }
    }
}

/*
 * @routine m_meikyo 801B0418 TakeClearTranquilParticle
 * WHAT IT DOES: Finds a free particle and gives it a kind.
 * HOW: Goes through the table from the front.
 * Entry: the kind. Exit: the particle at its first frame, or NULL when all are in use.
 */
Particle *TakeClearTranquilParticle(s32 kind)
{
    s16 i;

    for (i = 0; i < PARTICLES; i++) {
        if (!clear_tranquil_particles[i].kind) {
            clear_tranquil_particles[i].kind = kind;
            clear_tranquil_particles[i].frame = 0;
            return &clear_tranquil_particles[i];
        }
    }
    return NULL;
}

/*
 * @routine m_meikyo 801B04A0 UpdateClearTranquilBall
 * WHAT IT DOES: Draws the disc of light under one target and starts the particles.
 * HOW: Two models lie on each other on the ground. They grow by the target's size in every frame and fade. In the first 20 frames streaks start, six
 *      and then fewer, each with a random turn. Frame 35 throws 32 drops outwards, evenly round, half of them tilted to one side and half to the
 *      other. The task ends at 40. While the battle is paused the disc is drawn but does not go on.
 * Entry: nothing; the running task holds the place and in valueD how much the disc grows. Exit: the packet pointer moves on.
 */
void UpdateClearTranquilBall(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR step;
    SVECTOR tilt;
    s32 flag;
    MovingEffectTask *task;
    Particle *particle;
    s16 i;
    s16 j;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&clear_tranquil_disc_turn, &matrix);
    scale.vx = scale.vy = scale.vz = task->valueD * task->frame;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    clear_tranquil_disc_request.fade = task->frame * 100;
    clear_tranquil_disc_request.model = clear_tranquil_disc_model_1;
    DRAW_MODEL(&clear_tranquil_disc_request, clear_tranquil_packet_pointer);
    RotMatrix(&clear_tranquil_disc_turn, &matrix);
    scale.vx = scale.vy = scale.vz = task->valueD * task->frame;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    clear_tranquil_disc_request.model = clear_tranquil_disc_model_2;
    DRAW_MODEL(&clear_tranquil_disc_request, clear_tranquil_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 20) {
            for (i = 0; i < (20 - task->frame) / 4 + 1; i++) {
                particle = TakeClearTranquilParticle(PARTICLE_STREAK);
                particle->place.vx = task->place.vx;
                particle->place.vy = task->place.vy;
                particle->place.vz = task->place.vz;
                particle->step.vx = rand() % 0x1000;
                particle->step.vy = rand() % 0x1000;
                particle->step.vz = 0;
            }
        }
        if (task->frame == 35) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 16; j++) {
                    particle = TakeClearTranquilParticle(PARTICLE_DROP);
                    if (particle) {
                        particle->place.vx = task->place.vx;
                        particle->place.vy = task->place.vy;
                        particle->place.vz = task->place.vz;
                        step.vx = rsin(j * 256) * 200 >> 12;
                        step.vy = 0;
                        step.vz = rcos(j * 256) * 200 >> 12;
                        tilt.vx = tilt.vy = 0;
                        tilt.vz = i * 0x400 - 0x200;
                        RotMatrixZYX(&tilt, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&step, &particle->step, &flag);
                    }
                }
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_meikyo 801B089C RunClearTranquil
 * WHAT IT DOES: The timetable of Clear Tranquil.
 * HOW: Every frame draws the particles. Frame 60 starts a disc for every target, with half the target's size up to 800, and plays the sound. Frame
 *      100 hits the targets with another sound, and the task ends at 110. While the battle is paused only the drawing goes on.
 * Entry: nothing; the targets are in a global. Exit: the packet pointer moves on.
 */
void RunClearTranquil(void)
{
    MATRIX spareMatrix;         /* never used; the original keeps room for it */
    VECTOR spareScale;          /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *ball;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawClearTranquilParticles();
    if (!battle_paused) {
        if (task->frame == 60) {
            for (i = 0; i < ACTORS; i++) {
                if (clear_tranquil_targets >> i & 1) {
                    ball = &effect_tasks[StartEffectTask(UpdateClearTranquilBall)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &ball->place);
                    ball->valueD = battleModels[i].bodyRadius / 2;
                    if (ball->valueD > 800) {
                        ball->valueD = 800;
                    }
                }
            }
            PlayBattleSoundAtActor(304, -1, 64);
        }
        if (task->frame == 100) {
            for (i = 0; i < ACTORS; i++) {
                if (clear_tranquil_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(108, -1, 64);
        }
        task->frame++;
        if (task->frame == 110) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_meikyo 801B0A80 StartClearTranquilTask
 * WHAT IT DOES: Begins Clear Tranquil.
 * HOW: Starts the task for the drawing memory, loads the textures, starts the timetable and frees all particles.
 * Entry: the targets as bits. Exit: the targets in a global.
 */
void StartClearTranquilTask(s32 targets)
{
    s16 i;

    StartEffectTask(ClearTranquilPacketBufferTask);
    clear_tranquil_targets = targets;
    EffectTexturesLoad(clear_tranquil_textures, 0, 0, 0);
    StartEffectTask(RunClearTranquil);
    for (i = 0; i < PARTICLES; i++) {
        clear_tranquil_particles[i].kind = PARTICLE_FREE;
    }
}
