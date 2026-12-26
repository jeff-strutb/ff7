/* The limit break Satan Slam: its start and the two tasks that lead it, one for the ground and one for the whole. */
#include "satan_slam.h"

#define GROUND_HEIGHT 3510              /* how high the ground stands when it is up, 0x1000 is all */
#define GROUND_RISE 219                 /* how much it goes up in a frame */
#define ACTORS_FALL 109                 /* how much the actors come down in a frame when it breaks */
#define STAGE_DARK 0x800                /* how far the stage is faded in the middle of the effect */

/* How the stage is faded behind an effect. effect_more.h has its colour as three bytes. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 satan_textures[];
extern s16 satan_camera_script[];
extern RECT satan_picture_area;
extern u32 satan_palette;
extern RECT satan_palette_area;
extern u8 satan_packets_a[PACKET_BYTES];
extern u8 satan_packets_b[PACKET_BYTES];
extern ShownEffectTask *satan_packet_task;

extern void gteMIMefunc(SVECTOR *points, SVECTOR *moves, s32 count, s32 part);
extern void ImageQueueLoad(RECT *area, u32 *picture);

#define PLAY_SOUND(sound) PlayEffectSound(ATTACK_SOUND, GetTargetsSoundPan(satan_targets), sound)

/*
 * @routine m_satan 801B5ACC UpdateSatanSlamGround
 * WHAT IT DOES: Shows the ground of the effect from the moment it rises until it has broken.
 * HOW: It rises in 16 frames, the flashes come, and the task waits until the second part of the effect begins. Then the ground changes
 *      its shape, the ghosts come out and it breaks into pieces while the actors sink back. If the attacker is the only target it
 *      breaks right after the flashes. In each frame the mesh is drawn, stretched to its height, and the actors on it are put to the
 *      right height. 8 bytes of the stack are never used.
 * Entry: nothing; the running drawing task holds the step and its frames. Exit: the packet pointer moves on; a bit of the state tells
 *        when the ground is gone.
 */
void UpdateSatanSlamGround(void)
{
    SVECTOR unused;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ShownEffectTask *flash;
    GroundWork *work;
    s32 height;
    s32 lift;
    s32 fade;
    s32 part;

    task = RUNNING_DRAW_TASK;
    work = GROUND_WORK;
    switch (task->valueC) {
    case 0:
        height = task->stepC * GROUND_RISE;
        lift = (task->stepC + 1) * GROUND_RISE;
        fade = task->stepC * 256;
        if (battle_paused) {
            break;
        }
        if (!task->stepC) {
            PLAY_SOUND(332);
        }
        if (task->stepC < 16) {
            break;
        }
        task->valueC = 1;
        task->stepC = 0;
    case 1:
        height = lift = GROUND_HEIGHT;
        fade = 0x1000;
        if (battle_paused) {
            break;
        }
        if (task->stepC == 4) {
            flash = START_TASK(UpdateSatanSlamFlashes);
            flash->stepX = 0;
            flash->stepY = 3657;
            PLAY_SOUND(393);
        }
        if (task->stepC == 21) {
            satan_state |= WAITS_FOR_SECOND_PART | FIRST_PART_OVER;
            task->stepC += 1;
        }
        if (task->stepC < 32) {
            break;
        }
        if (satan_state & KILLS_ITSELF) {
            task->valueC = 4;
        } else {
            task->valueC = 2;
        }
        task->stepC = 0;
        break;
    case 2:
        height = lift = GROUND_HEIGHT;
        fade = 0x1000;
        if (battle_paused) {
            break;
        }
        if (task->stepC == 1) {
            PLAY_SOUND(331);
        }
        part = task->stepC * 256;
        ResetSatanSlamPoints(satan_second_shape.points);
        gteMIMefunc(satan_ground_mesh.points, satan_point_moves, GROUND_POINTS, part);
        if (task->stepC < 16) {
            break;
        }
        task->valueC = 3;
        task->stepC = 0;
    case 3:
        height = lift = GROUND_HEIGHT;
        fade = 0x1000;
        if (battle_paused) {
            break;
        }
        if (!task->stepC) {
            PLAY_SOUND(421);
        }
        if (task->stepC == 6) {
            StartEffectTask(StartSatanSlamGhosts);
        }
        if (task->stepC < 70) {
            break;
        }
        task->valueC = 4;
        task->stepC = 0;
        break;
    case 4:
        height = GROUND_HEIGHT;
        lift = GROUND_HEIGHT - (task->stepC + 1) * ACTORS_FALL;
        if (lift < 0) {
            lift = 0;
        }
        if (battle_paused) {
            break;
        }
        if (task->stepC == 1) {
            PLAY_SOUND(338);
        }
        if (task->stepC <= 32) {
            break;
        }
        task->valueC = 5;
        task->stepC = 0;
        break;
    case 5:
        height = lift = fade = 0;
        if (battle_paused) {
            break;
        }
        if (task->stepC < 2) {
            break;
        }
        task->valueC = 6;
        task->stepC = 0;
    case 6:
        height = lift = fade = 0;
        task->state = -1;
        satan_state |= GROUND_GONE;
    }
    matrix = satan_ground_space;
    scale.vx = scale.vz = 0x1000;
    scale.vy = height;
    ScaleMatrix(&matrix, &scale);
    work->model = (s32 *)&satan_ground_mesh;
    work->order = battle_frame->depths;
    work->shift = 12;
    work->packet = satan_packet_pointer;
    if (task->valueC < 4) {
        CompMatrix(&battle_camera_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        work->options = DRAW_FAR_COLOUR_FROM_FACE;
        work->colour = 0x80808080;
        satan_packet_pointer = DrawSatanSlamGround(work, fade);
    } else {
        CompMatrix(&battle_camera_matrix, &matrix, &work->view);
        SetFarColor(0, 0, 0);
        satan_packet_pointer = DrawSatanSlamPieces(work, task->stepC + 4);
    }
    LiftActorsOnSatanSlamGround(work, lift);
    if (!(satan_state & WAITS_FOR_SECOND_PART) && !battle_paused) {
        task->frame++;
        task->stepC++;
    }
}

/*
 * @routine m_satan 801B6060 RunSatanSlam
 * WHAT IT DOES: Leads the effect: starts the ground, darkens the stage, lets the targets react and puts everything back at the end.
 * HOW: The ground starts at frame 15 and the stage grows dark from frame 16. The hits are shown at frame 41, and again at frame 97
 *      unless the attacker is the only target. When the ground is gone the stage grows light again. Eight frames later the actors get
 *      their heights and shadows back, and bits of the state end the other tasks. It stands still while the effect waits for its second
 *      part.
 * Entry: nothing; the running drawing task. Exit: the fade of the stage.
 */
void RunSatanSlam(void)
{
    ShownEffectTask *task;
    ShownEffectTask *ground;
    s16 level;
    s32 i;

    if (satan_state & WAITS_FOR_SECOND_PART) {
        return;
    }
    if (!battle_paused) {
        task = RUNNING_DRAW_TASK;
        switch (task->valueC) {
        case 0:
            if (task->frame < 15) {
                break;
            }
            task->valueC = 1;
        case 1:
            ground = START_DRAW_TASK(UpdateSatanSlamGround);
            ground->place = task->place;
            ground->stepC = 0;
            ground->valueC = 0;
            task->valueC = 2;
            break;
        case 2:
            break;
        }
        if (satan_state & GROUND_GONE) {
            satan_state &= ~GROUND_GONE;
            task->stepC = task->frame;
        }
        if (task->frame < 16) {
            level = 0;
        } else if (task->frame >= 16 && task->frame < 32) {
            STAGE_FADE->red = STAGE_FADE->green = STAGE_FADE->blue = 0;
            level = (task->frame - 16) * 128;
        } else if (task->frame >= task->stepC) {
            level = STAGE_DARK - (task->frame - task->stepC) * 256;
        } else {
            level = STAGE_DARK;
        }
        if (task->frame == 41) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & satan_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == 97 && !(satan_state & KILLS_ITSELF)) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & satan_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= task->stepC + 8) {
            if (!(satan_state & KILLS_ITSELF)) {
                for (i = 0; i < ACTORS; i++) {
                    battleModels[i].root.place.vy = satan_actor_places[i].vy;
                    if (!(satan_actor_flags[i] & ACTOR_NO_SHADOW)) {
                        battleModels[i].displayFlags &= ~ACTOR_NO_SHADOW;
                    }
                }
            }
            level = 0;
            task->state = -1;
            satan_state |= EFFECT_OVER | SECOND_PART_OVER | FIRST_PART_OVER;
            cinematicEffectActive = 0;
        }
        STAGE_FADE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_satan 801B639C SetUpSatanSlam
 * WHAT IT DOES: Makes the effect ready, in the one frame it runs.
 * HOW: Finds the middle of the targets and turns the ground the way the attacker looks. It copies the stage's ground into the texture
 *      memory and keeps the actors' places and display flags. Then it prepares the lists of faces, the change of shape, the ghosts, the
 *      pieces and the camera. As loaded, the two sets of points for the change of shape are the same, so its ways are 0 and the
 *      ground takes the new shape at once.
 * Entry: nothing. Exit: nothing.
 */
void SetUpSatanSlam(void)
{
    SVECTOR turn;
    ShownEffectTask *task;
    GroundWork *work;
    s32 n;

    RUNNING_TASK->state = -1;
    task = START_DRAW_TASK(RunSatanSlam);
    GetTargetsCentre(satan_targets, &task->place);
    task->place.vy = 0;
    task->valueC = 0;
    task->stepC = 362;
    n = battleModels[satan_attacker].root.turn.vy;
    if (n >= 0x400 && n < 0xC00) {
        satan_turned_round = 0;
    } else {
        satan_turned_round = 1;
    }
    turn.vx = 0;
    turn.vy = satan_turned_round * 0x800;
    turn.vz = 0;
    RotMatrix(&turn, &satan_ground_space);
    satan_ground_space.t[0] = task->place.vx;
    satan_ground_space.t[1] = 0;
    satan_ground_space.t[2] = task->place.vz;
    CopyStageForSatanSlam(&satan_picture_area);
    for (n = 0; n < ACTORS; n++) {
        satan_actor_places[n] = battleModels[n].root.place;
        satan_actor_flags[n] = battleModels[n].displayFlags;
    }
    work = GROUND_WORK;
    work->model = (s32 *)&satan_ground_mesh;
    BuildSatanSlamGrid(work);
    FindSatanSlamPointMoves(satan_ground_mesh.points, satan_loaded_shape.points, satan_point_moves);
    ClearSatanSlamGhosts();
    ClearSatanSlamTrails();
    work->order = satan_loaded_shape.points;
    PrepareSatanSlamPieces(work);
    StartSatanSlamCamera(satan_camera_script, &satan_ground_space, satan_attacker);
}

/*
 * @routine m_satan 801B65BC WaitForSatanSlamPart
 * WHAT IT DOES: Waits until a part of the effect is over.
 * HOW: Ends itself as soon as the bit it holds is set in the effect's state.
 * Entry: nothing; the running task holds the bit. Exit: nothing.
 */
void WaitForSatanSlamPart(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (task->valueC & satan_state) {
        task->state = -1;
    }
}

/*
 * @routine m_satan 801B65FC ChooseSatanSlamPackets
 * WHAT IT DOES: Chooses in each frame where the effect's packets go.
 * HOW: There are two rooms, one for each of the two pictures. Ends itself when the effect is over.
 * Entry: nothing. Exit: the packet pointer.
 */
void ChooseSatanSlamPackets(void)
{
    u8 *packets;

    packets = satan_packets_b;
    if (!battle_frame_side) {
        packets = satan_packets_a;
    }
    satan_packet_pointer = packets;
    if (satan_state < 0) {
        *(s32 *)satan_packet_task = -1;
    }
}

/*
 * @routine m_satan 801B664C StartSatanSlamTasks
 * WHAT IT DOES: Starts the effect.
 * HOW: Starts the task for the packets, loads the textures and one palette, and starts a task that waits for the end of the first part
 *      and the one that makes the rest ready.
 * Entry: the targets, a bit for each; the attacker. Exit: nothing.
 */
void StartSatanSlamTasks(s32 targets, s32 attacker)
{
    satan_packet_task = START_DRAW_TASK(ChooseSatanSlamPackets);
    EffectTexturesLoad(satan_textures, 3, 128, 0);
    ImageQueueLoad(&satan_palette_area, &satan_palette);
    START_TASK(WaitForSatanSlamPart)->valueC = FIRST_PART_OVER;
    StartEffectTask(SetUpSatanSlam);
    satan_targets = targets;
    satan_attacker = attacker;
    satan_state = 0;
    cinematicEffectActive = 1;
}
