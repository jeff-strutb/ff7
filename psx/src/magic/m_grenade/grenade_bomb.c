/* Barret's limit Grenade Bomb: a wave over the ground, a fireball with a glow round it, splinters and smoke. */
#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000
#define SPEED_STOPPED 3                 /* a value of ActorLook.speedState */

/* How the battle shows one actor beside his body. */
typedef struct {
    u8 unk00[0x33];             /* 00 */
    u8 speedState;              /* 33 */
    u8 unk34[0x40];             /* 34 */
} ActorLook;

/* A splinter that flies and turns. */
typedef struct {
    s16 state;                  /* 00: which of the three splinters it is; -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    u8 turnX, turnY, turnZ;     /* 14: in 256ths of a full turn */
    u8 unk17;                   /* 17 */
    s8 turnStepX, turnStepY, turnStepZ; /* 18 */
    u8 unk1B;                   /* 1B */
    s16 size;                   /* 1C */
    s16 unk1E;                  /* 1E */
} SplinterTask;

extern ActorLook actorLooks[];

extern u8 grenade_bomb_textures[];
extern u8 grenade_smoke_frames[];         /* the first byte is how many pictures the smoke's sprite has */
extern ModelDrawRequest grenade_fireball_request_1;
extern ModelDrawRequest grenade_fireball_request_2;
extern ModelDrawRequest grenade_fireball_request_3;
extern VECTOR grenade_fireball_third_scale;
extern ModelDrawRequest grenade_glow_request;
extern MATRIX grenade_glow_matrix;
extern TintedSpriteRequest grenade_splinter_request;
extern TintedSpriteRequest grenade_smoke_request;
extern ModelDrawRequest grenade_wave_request;
extern MATRIX grenade_wave_matrix;
extern s32 grenade_targets;
extern void *grenade_packet_pointer;
extern s32 grenade_fireball_size;

extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);
extern void GrenadeBombPacketBufferTask(void);

/*
 * @routine m_grenade 801B0028 DrawGrenadeBombFireball
 * WHAT IT DOES: Draws the fireball.
 * HOW: Two models at one size and a third at a size of its own, all growing with the frames and turning. After 10 frames they go to
 *      black in 10. The size is kept for the smoke.
 * Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawGrenadeBombFireball(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(matrix + 1);
    frame = task->frame;
    if (frame < 10) {
        grenade_fireball_request_1.fade = grenade_fireball_request_2.fade = grenade_fireball_request_3.fade = 0;
    } else {
        frame -= 10;
        if (frame < 10) {
            grenade_fireball_request_1.fade = grenade_fireball_request_2.fade = grenade_fireball_request_3.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrix(&task->step, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    grenade_fireball_size = scale->vx = scale->vy = scale->vz = task->frame * 0x200 / 20;
    ScaleMatrix(matrix, scale);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    grenade_packet_pointer = DrawEffectModel(&grenade_fireball_request_1, battle_frame->depths, 12, grenade_packet_pointer);
    grenade_packet_pointer = DrawEffectModel(&grenade_fireball_request_2, battle_frame->depths, 12, grenade_packet_pointer);
    ScaleMatrix(matrix, &grenade_fireball_third_scale);
    SetRotMatrix(matrix);
    grenade_packet_pointer = DrawEffectModel(&grenade_fireball_request_3, battle_frame->depths, 12, grenade_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vy -= 64;
    }
}

/*
 * @routine m_grenade 801B0264 DrawGrenadeBombGlow
 * WHAT IT DOES: Draws the glow round the fireball.
 * HOW: A model that grows with the frames. It is half way to the far colour for 10 frames and goes there in 10 more.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawGrenadeBombGlow(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 10) {
        grenade_glow_request.fade = 0x800;
    } else {
        frame -= 10;
        if (frame < 10) {
            grenade_glow_request.fade = frame * 0x800 / 10 + 0x800;
        } else {
            task->state = -1;
            return;
        }
    }
    grenade_glow_matrix.m[0][0] = grenade_glow_matrix.m[1][1] = grenade_glow_matrix.m[2][2] = task->frame * 0x400 / 20;
    grenade_glow_matrix.t[0] = task->place.vx;
    grenade_glow_matrix.t[1] = task->place.vy;
    grenade_glow_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &grenade_glow_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    grenade_packet_pointer = DrawEffectModel(&grenade_glow_request, battle_frame->depths, 12, grenade_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_grenade 801B03EC DrawGrenadeBombSplinter
 * WHAT IT DOES: Moves, turns and draws one splinter.
 * HOW: A flat picture that turns about all three axes. It loses a sixteenth of its speed in every frame and falls. It is bright for 10 frames
 *      and goes in 5.
 * Entry: nothing; the running task is a SplinterTask. Exit: the packet pointer moves on.
 */
void DrawGrenadeBombSplinter(void)
{
    SplinterTask *task;
    SVECTOR *turn;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = (SplinterTask *)&effect_tasks[current_effect_task];
    turn = (SVECTOR *)FAST_RAM;
    matrix = (MATRIX *)(turn + 1);
    scale = (VECTOR *)(matrix + 1);
    frame = task->frame;
    if (frame < 10) {
        setSpriteColour(grenade_splinter_request, 0x2C808080);
    } else {
        frame -= 10;
        if (frame < 5) {
            grenade_splinter_request.colour.r = grenade_splinter_request.colour.g = grenade_splinter_request.colour.b = frame * -128 / 5 + 128;
            grenade_splinter_request.colour.cd = 0x2E;
        } else {
            task->state = -1;
            return;
        }
    }
    turn->vx = task->turnX * 16;
    turn->vy = task->turnY * 16;
    turn->vz = task->turnZ * 16;
    RotMatrixYXZ(turn, matrix);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    scale->vx = scale->vy = scale->vz = task->size;
    ScaleMatrix(matrix, scale);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    grenade_splinter_request.frame = task->state;
    grenade_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&grenade_splinter_request, battle_frame->depths, 12, grenade_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vx = task->step.vx * 0xF00 >> 12;
        task->step.vy = (task->step.vy * 0xF00 >> 12) + 50;
        task->step.vz = task->step.vz * 0xF00 >> 12;
        task->turnX += task->turnStepX;
        task->turnY += task->turnStepY;
        task->turnZ += task->turnStepZ;
    }
}

/*
 * @routine m_grenade 801B0664 StartGrenadeBombSplinters
 * WHAT IT DOES: Starts the splinters.
 * HOW: Seven in each of six frames. Each flies up at 500 to 999, tilted to a chance side by at most 67 degrees, and has its own turning, size and
 *      look.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void StartGrenadeBombSplinters(void)
{
    MovingEffectTask *task;
    SplinterTask *started;
    SVECTOR *turn;
    MATRIX *matrix;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        turn = (SVECTOR *)FAST_RAM;
        matrix = (MATRIX *)(turn + 1);
        for (i = 0; i < 7; i++) {
            started = (SplinterTask *)&effect_tasks[StartEffectTask(DrawGrenadeBombSplinter)];
            started->place = task->place;
            turn->vx = 0;
            turn->vy = rand() & 0xFFF;
            turn->vz = rand() % 0x600 - 0x300;
            RotMatrixYXZ(turn, matrix);
            turn->vx = 0;
            turn->vy = -(rand() % 500 + 500);
            turn->vz = 0;
            ApplyMatrixSV(matrix, turn, &started->step);
            started->turnX = started->turnY = started->turnZ = 0;
            started->turnStepX = rand() - 128;
            started->turnStepY = rand() - 128;
            started->turnStepZ = rand() - 128;
            started->size = rand() % 0x1000 + 0x1000;
            started->state = rand() % 3;
        }
        task->frame++;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_grenade 801B0880 DrawGrenadeBombSmoke
 * WHAT IT DOES: Draws one cloud of smoke.
 * HOW: It lies on the edge of the fireball, so the ball's size takes it outwards. It shows its pictures once.
 * Entry: nothing; the running task has the place, the way to the edge in step and the size in target. Exit: the packet pointer moves on.
 */
void DrawGrenadeBombSmoke(void)
{
    MovingEffectTask *task;
    SVECTOR *place;

    task = &effect_tasks[current_effect_task];
    place = (SVECTOR *)FAST_RAM;
    place->vx = task->place.vx + (task->step.vx * grenade_fireball_size >> 12);
    place->vy = task->place.vy;
    place->vz = task->place.vz + (task->step.vz * grenade_fireball_size >> 12);
    PlaceScaledBillboard(place, task->target, 0);
    grenade_smoke_request.frame = task->frame;
    grenade_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&grenade_smoke_request, battle_frame->depths, 12, grenade_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= grenade_smoke_frames[0]) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_grenade 801B09A0 StartGrenadeBombSmoke
 * WHAT IT DOES: Starts the clouds of smoke.
 * HOW: Four at chance places on the fireball's edge in each of 15 frames, each with a size of its own.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void StartGrenadeBombSmoke(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 4; i++) {
            started = &effect_tasks[StartEffectTask(DrawGrenadeBombSmoke)];
            started->place = task->place;
            angle = rand() & 0xFFF;
            started->step.vx = rsin(angle) * 18000 >> 12;
            started->step.vy = 0;
            started->step.vz = rcos(angle) * 18000 >> 12;
            started->target = rand() % 0x800 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_grenade 801B0AFC DrawGrenadeBombWave
 * WHAT IT DOES: Draws the wave that goes out over the ground.
 * HOW: A model that grows to twice its size in 10 frames and goes to black meanwhile.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawGrenadeBombWave(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    grenade_wave_request.fade = (task->frame << 12) / 10;
    grenade_wave_matrix.m[0][0] = grenade_wave_matrix.m[1][1] = grenade_wave_matrix.m[2][2] = (task->frame << 13) / 10;
    grenade_wave_matrix.t[0] = task->place.vx;
    grenade_wave_matrix.t[1] = task->place.vy;
    grenade_wave_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &grenade_wave_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    grenade_packet_pointer = DrawEffectModel(&grenade_wave_request, battle_frame->depths, 12, grenade_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 10) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_grenade 801B0C64 RunGrenadeBomb
 * WHAT IT DOES: Runs Grenade Bomb frame by frame.
 * HOW: Waits 40 frames for the attacker, then makes the screen white for one frame with the sound and the wave. Frame 43 brings the fireball, its
 *      glow, the splinters and the smoke. Frame 65 tells the battle of the hit on each target, stops its movement and ends the task.
 * Entry: nothing; the running task has the middle of the targets. Exit: nothing.
 */
void RunGrenadeBomb(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 40) {
            FadeScreenToWhite(1);
            PlayEffectSound(0x20, GetSoundPan(&task->place), 250);
        }
        if (task->frame == 41) {
            FadeScreenFromWhite(3);
        }
        if (task->frame == 40) {
            started = &effect_tasks[StartEffectTask(DrawGrenadeBombWave)];
            started->place = task->place;
        }
        if (task->frame == 43) {
            started = &effect_tasks[StartEffectTask(DrawGrenadeBombFireball)];
            started->place = task->place;
            started->step.vx = 0;
            started->step.vy = 0;
            started->step.vz = 0;
        }
        if (task->frame == 43) {
            started = &effect_tasks[StartEffectTask(DrawGrenadeBombGlow)];
            started->place = task->place;
        }
        if (task->frame == 43) {
            started = &effect_tasks[StartEffectTask(StartGrenadeBombSplinters)];
            started->place = task->place;
        }
        if (task->frame == 43) {
            started = &effect_tasks[StartEffectTask(StartGrenadeBombSmoke)];
            started->place = task->place;
        }
        if (task->frame == 65) {
            for (i = 0; i < ACTORS; i++) {
                if (grenade_targets >> i & 1) {
                    ShowTargetHit(i);
                    actorLooks[i].speedState = SPEED_STOPPED;
                }
            }
        }
        if (task->frame == 65) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_grenade 801B0F60 StartGrenadeBomb
 * WHAT IT DOES: Starts Grenade Bomb.
 * HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers and the timetable, which gets the middle of the
 *      targets.
 * Entry: the targets as bits. Exit: nothing.
 */
void StartGrenadeBomb(s32 targets)
{
    MovingEffectTask *started;

    EffectTexturesLoad(grenade_bomb_textures, 0, 0, 0);
    StartEffectTask(GrenadeBombPacketBufferTask);
    started = &effect_tasks[StartEffectTask(RunGrenadeBomb)];
    grenade_targets = targets;
    GetTargetsCentre(targets, &started->place);
}
