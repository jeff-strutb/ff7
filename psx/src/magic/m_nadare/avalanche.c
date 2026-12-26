/* The avalanche of an enemy: a wave of snow rolls over the targets with clouds before it, a block of ice stands round each of them, and its faces
 * fall off one after the other. */
#include "../m_mizu/effect_calls.h"

#define ICE_FACES 36
#define MOST_FACES 128

/* A face of the ice block's model. */
typedef struct {
    s16 corners[3];             /* 00: how far each lies behind the first one */
    s16 shade;                  /* 06 */
    u8 unk08[8];                /* 08 */
} IceFace;

/* What is known of a face while the ice melts. */
#define FACE_STANDS 0
#define FACE_FALLS 1

extern u8 nadare_textures[];
extern s32 nadare_ice_model;
extern u8 nadare_ice_corners[];
extern IceFace nadare_ice_faces_start[];
extern s32 nadare_cloud_frames;
extern s32 nadare_mist_frames;
extern s16 nadare_direction;
extern s16 nadare_next_ice_face;
extern SpriteFrameRequest nadare_mist_request;
extern SVECTOR nadare_ice_turn;
extern VECTOR nadare_ice_scale;
extern ModelDrawRequest nadare_ice_request;
extern SpriteFrameRequest nadare_cloud_request;
extern VECTOR nadare_wave_scale;
extern ModelDrawRequest nadare_wave_request;
extern void *nadare_packet_pointer;
extern s16 nadare_ice_face_order[MOST_FACES];
extern s16 nadare_ice_face_falls[MOST_FACES];
extern SVECTOR nadare_ice_face_shifts[MOST_FACES];
extern s16 nadare_targets;

extern void *DrawNadareIceFaces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *shifts, MATRIX *view, MATRIX *turned);
extern void NadarePacketBufferTask(void);
extern void DrawNadareSpark(void);

/*
 * @routine m_nadare 801B11C4 SortNadareIceFaces
 * WHAT IT DOES: Finds the order in which the faces of the ice block fall.
 * HOW: The lowest one goes first, by its first corner: each round looks for the lowest face that has no place yet. All faces start unmoved.
 * Entry: nothing. Exit: the table of the order; the faces' shifts and marks are cleared. It is declared to return a number but sets none.
 */
s32 SortNadareIceFaces(void)
{
    s16 j;
    s16 i;
    IceFace *faces;
    s16 lowest;
    u8 *corners;
    s16 found;
    SVECTOR *corner;

    for (i = 0; i < ICE_FACES; i++) {
        nadare_ice_face_falls[i] = FACE_STANDS;
        nadare_ice_face_shifts[i].vx = nadare_ice_face_shifts[i].vy = nadare_ice_face_shifts[i].vz = 0;
    }
    corners = nadare_ice_corners;
    faces = (IceFace *)(corners + nadare_ice_model);
    faces = (IceFace *)((s32 *)faces + 1);
    for (i = 0; i < ICE_FACES; i++) {
        lowest = -0x8000;
        for (j = 0; j < ICE_FACES; j++) {
            if (!nadare_ice_face_falls[j]) {
                corner = (SVECTOR *)(corners + faces[j].corners[0]);
                if (corner->vy > lowest) {
                    lowest = corner->vy;
                    found = j;
                }
            }
        }
        nadare_ice_face_order[i] = found;
        nadare_ice_face_falls[found] = 1;
    }
    for (i = 0; i < ICE_FACES; i++) {
        nadare_ice_face_falls[i] = FACE_STANDS;
    }
}

/*
 * @routine m_nadare 801B1350 MeltNadareIce
 * WHAT IT DOES: Lets the faces of the ice blocks fall.
 * HOW: From frame 30 on two more faces go in each frame, in the order found before. Each falls by 40 a frame and gets darker by 16. Frame 30 plays
 *      the sound. The task ends after 60 frames.
 * Entry: nothing. Exit: the faces' shifts and marks, and their shades in the model.
 */
void MeltNadareIce(void)
{
    MovingEffectTask *task;
    IceFace *faces;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 30) {
            PlayBattleSoundAtActor(394, -1, SOUND_IN_THE_MIDDLE);
        }
        if (task->frame >= 30) {
            if (nadare_next_ice_face != ICE_FACES) {
                for (i = 0; i < 2; i++, nadare_next_ice_face++) {
                    nadare_ice_face_falls[nadare_ice_face_order[nadare_next_ice_face]] = FACE_FALLS;
                }
            }
            faces = nadare_ice_faces_start;
            faces = (IceFace *)((u8 *)faces + nadare_ice_model);
            for (i = 0; i < ICE_FACES; i++) {
                if (nadare_ice_face_falls[i] == FACE_FALLS) {
                    nadare_ice_face_shifts[i].vy += 40;
                    if (faces[i].shade) {
                        faces[i].shade -= 16;
                    }
                }
            }
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B1500 DrawNadareMist
 * WHAT IT DOES: Draws one wisp of mist that sinks from the ice and moves it on.
 * HOW: An animated sprite that faces the camera, one picture for each frame. It sinks by 80 a frame and ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawNadareMist(void)
{
    MovingEffectTask *mist;

    mist = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&mist->place, 0x2000, 0);
    nadare_mist_request.frame = mist->frame;
    DRAW_SPRITE(&nadare_mist_request, nadare_packet_pointer);
    if (!battle_paused) {
        mist->place.vy += 80;
        mist->frame++;
        if (mist->frame >= nadare_mist_frames) {
            mist->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B15C8 DrawNadareIce
 * WHAT IT DOES: Draws the block of ice round one target.
 * HOW: The model is drawn by a routine of its own, as each face has a shift. In frames 30 to 47 a wisp of mist starts at a random place on a circle,
 *      higher with each frame. The task ends after 60 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawNadareIce(void)
{
    MATRIX matrix;
    MATRIX turned;
    MovingEffectTask *ice;
    MovingEffectTask *mist;
    s16 angle;
    s16 since;

    ice = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&nadare_ice_turn, &matrix);
    ScaleMatrix(&matrix, &nadare_ice_scale);
    matrix.t[0] = ice->place.vx;
    matrix.t[1] = ice->place.vy;
    matrix.t[2] = ice->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    RotMatrixYXZ(&nadare_ice_turn, &turned);
    SetFarColor(0, 0, 0);
    nadare_packet_pointer = DrawNadareIceFaces(&nadare_ice_request, battle_frame->depths, 12, nadare_packet_pointer, nadare_ice_face_shifts, &matrix, &turned);
    if (!battle_paused) {
        if (ice->frame >= 30 && ice->frame < 48) {
            since = ice->frame - 30;
            mist = &effect_tasks[StartEffectTask(DrawNadareMist)];
            angle = rand() % 0x1000;
            mist->place.vx = ice->place.vx + (rsin(angle) * 700 >> 12);
            mist->place.vz = ice->place.vz + (rcos(angle) * 700 >> 12);
            mist->place.vy = -since * 90 + rand() % 400 - 200;
        }
        ice->frame++;
        if (ice->frame == 60) {
            ice->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B1820 DrawNadareCloud
 * WHAT IT DOES: Draws one cloud of snow before the wave and moves it on.
 * HOW: An animated sprite, three times as large as life, one picture for each frame. It rises by 100 and goes 900 the avalanche's way in each
 *      frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawNadareCloud(void)
{
    MovingEffectTask *cloud;

    cloud = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&cloud->place, 0x3000, 0);
    nadare_cloud_request.frame = cloud->frame;
    DRAW_SPRITE(&nadare_cloud_request, nadare_packet_pointer);
    if (!battle_paused) {
        cloud->place.vy -= 100;
        cloud->place.vz += nadare_direction * 900;
        cloud->frame++;
        if (cloud->frame >= nadare_cloud_frames) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B19CC DrawNadareWave
 * WHAT IT DOES: Draws the wave of snow and moves it on.
 * HOW: The model gets wider and higher in each frame and goes forward a little slower. In the first 15 frames it starts six clouds each before it.
 *      The camera shakes up and down. It gets clear in its last eight frames and ends after 50.
 * Entry: nothing; the running task holds the place and the step in z. Exit: the packet pointer moves on; the wave's size and the camera's target
 *        change.
 */
void DrawNadareWave(void)
{
    MATRIX matrix;
    MATRIX spareMatrix;         /* never used, like the next; the original keeps room for them */
    SVECTOR sparePlace;
    SVECTOR turn;
    MovingEffectTask *wave;
    MovingEffectTask *cloud;
    s16 i;

    wave = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = nadare_direction * -0x400;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &nadare_wave_scale);
    matrix.t[0] = wave->place.vx;
    matrix.t[1] = wave->place.vy;
    matrix.t[2] = wave->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    nadare_wave_request.fade = wave->frame < 42 ? 128 : 50 - wave->frame << 4;
    nadare_wave_request.flags = nadare_wave_request.fade != 128 ? DRAW_HALF_CLEAR : 0;
    DRAW_MODEL(&nadare_wave_request, nadare_packet_pointer);
    if (!battle_paused) {
        nadare_wave_scale.vx += 300;
        nadare_wave_scale.vy += 400;
        if (wave->frame < 15) {
            for (i = 0; i < 6; i++) {
                cloud = &effect_tasks[StartEffectTask(DrawNadareCloud)];
                cloud->place.vx = rand() % 0x4000 - 0x2000;
                cloud->place.vz = wave->place.vz;
                cloud->place.vy = 0;
            }
        }
        wave->place.vz += wave->step.vz;
        wave->step.vz -= nadare_direction * 15;
        camera_target.vy += 64 - wave->frame % 2 * 128;
        wave->frame++;
        if (wave->frame == 50) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B1C54 RunNadare
 * WHAT IT DOES: Runs the avalanche.
 * HOW: Frame 0 starts the wave 0x2000 before the middle of the scene. Frame 40 puts a block of ice round each target and plays the sound. Frames 87
 *      to 93 start one burst at each target, and frame 90 tells the battle of the hits. The task ends after 100 frames and the stage gets light
 *      again. It stands still while the battle is paused.
 * Entry: nothing; the targets are in the program's global. Exit: nothing.
 */
void RunNadare(void)
{
    MATRIX spare[2];            /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawNadareWave)];
            piece->place.vx = 0;
            piece->place.vz = nadare_direction * -0x2000;
            piece->place.vy = 0;
            piece->step.vz = nadare_direction * 1000;
        }
        if (task->frame > 86 && task->frame < 94) {
            for (i = 0; i < ACTORS; i++) {
                if (nadare_targets & 1 << i) {
                    piece = &effect_tasks[StartEffectTask(DrawNadareSpark)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    piece->place.vx += rand() % 600 - 300;
                    piece->place.vy += rand() % 600 - 300;
                    piece->place.vz += rand() % 600 - 300;
                }
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (nadare_targets & 1 << i) {
                    piece = &effect_tasks[StartEffectTask(DrawNadareIce)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                }
            }
            StartEffectTask(MeltNadareIce);
            PlayBattleSoundAtActor(393, -1, SOUND_IN_THE_MIDDLE);
        }
        if (task->frame == 90) {
            for (i = 0; i < ACTORS; i++) {
                if (nadare_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 100) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_nadare 801B1FDC StartNadareTask
 * WHAT IT DOES: Starts the avalanche.
 * HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that runs it. The avalanche goes the other way when
 *      the attacker stands on that side of the targets. The stage gets dark blue over 30 frames.
 * Entry: the targets as bits, the attacker's number. Exit: the targets and the way in the program's globals.
 */
void StartNadareTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(NadarePacketBufferTask);
    EffectTexturesLoad(nadare_textures, 0, 0, 0);
    task = &effect_tasks[StartEffectTask(RunNadare)];
    task->target = attacker;
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    if (task->place.vz > task->step.vz) {
        nadare_direction *= -1;
    }
    nadare_targets = targets;
    SortNadareIceFaces();
    PlayBattleSoundAtActor(395, attacker, SOUND_IN_THE_MIDDLE);
    stage_colour_red = stage_colour_green = 0;
    stage_colour_blue = 64;
    FadeStageBrightness(0xE00, 30);
}
