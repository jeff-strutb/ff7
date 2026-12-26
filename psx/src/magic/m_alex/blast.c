/* The blast that ends the summon Alexander: a flash, spokes of light, a growing dome, cracks in the ground and a last
 * animated sprite. */
#include "alexander.h"

#define CRACKS 100

typedef struct {
    MATRIX matrix;              /* 00 */
    u8 unk20[0xC];              /* 20 */
    VECTOR scale;               /* 2C */
} SpokeWork;

typedef struct {
    s32 fade;                   /* 00 */
    s32 flag;                   /* 04 */
} CrackWork;

typedef struct {
    SVECTOR corners[3];
} GroundCrack;

extern ModelDrawRequest blast_flash_request;
extern ModelDrawRequest blast_spoke_request;
extern SpokeWork *blast_spoke_work;
extern ModelDrawRequest blast_dome_request;
extern MATRIX blast_dome_matrix;
extern MATRIX *blast_dome_work;
extern SpriteAnimation *blast_sprite_frames[12];
extern SpriteFrameRequest blast_sprite_request;
extern MATRIX blast_sprite_matrix;
extern CrackWork *ground_crack_work;
extern GroundCrack ground_cracks[CRACKS];

/*
 * @routine m_alex 801B5084 RunAlexanderFlash
 * WHAT IT DOES: Draws the flash of the blast for five frames.
 * HOW: One flat model that is turned to the camera and grows, drawn before everything else. The part that would fade it out has a
 *      length of 0 frames: its test never holds, and behind it stands a division by zero.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void RunAlexanderFlash(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        blast_flash_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 0) {
            done = (frame << 12) / 0;
            blast_flash_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 5;
    SetAlexanderSpriteMatrix(&task->place, (done * 0x5B00 >> 12) + 0x500, 0);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_alex 801B51EC RunAlexanderBeam
 * WHAT IT DOES: Draws one spoke of light.
 * HOW: Grows to its full length in five frames and fades out in five more.
 * Entry: nothing; the running task holds its place, its turn (step) and its length (valueD). Exit: the packet pointer moves
 *        on.
 */
void RunAlexanderBeam(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    blast_spoke_work->scale.vy = blast_spoke_work->scale.vz = 0x1000;
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        blast_spoke_work->scale.vx = task->valueD * done >> 12;
        blast_spoke_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            done = (frame << 12) / 5;
            blast_spoke_work->scale.vx = task->valueD;
            blast_spoke_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &blast_spoke_work->matrix);
    blast_spoke_work->matrix.t[0] = task->place.vx;
    blast_spoke_work->matrix.t[1] = task->place.vy;
    blast_spoke_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&blast_spoke_work->matrix, &blast_spoke_work->scale);
    CompMatrix(&summon_view, &blast_spoke_work->matrix, &blast_spoke_work->matrix);
    SetRotMatrix(&blast_spoke_work->matrix);
    SetTransMatrix(&blast_spoke_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_spoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_alex 801B53B0 StartAlexanderBeams
 * WHAT IT DOES: Starts the spokes of light: three in each of three frames.
 * HOW: The three are spread over most of a circle with a random part each; they stand on a circle of 1000 and point outwards and up.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartAlexanderBeams(void)
{
    MovingEffectTask *task;
    MovingEffectTask *spoke;
    s32 angle;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            spoke = &effect_tasks[StartEffectTask(RunAlexanderBeam)];
            angle = i * 0xE00 / 3 - 256 + rand() % 1194;
            spoke->place.vx = rsin(angle) * 1000 >> 12;
            spoke->place.vy = 0;
            spoke->place.vz = (rcos(angle) * 1000 >> 12) + 5000;
            spoke->step.vx = -(rand() % 256 + 512);
            spoke->step.vy = angle;
            spoke->step.vz = 0;
            spoke->valueD = rand() % 0x1000 + 0x1000;
        }
        task->frame++;
        if (task->frame >= 3) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_alex 801B5584 RunAlexanderBlast
 * WHAT IT DOES: Draws the dome of the blast.
 * HOW: Its width is fixed. Its height grows for 25 frames, partly evenly and partly along a sine taken four times over, so
 *      it shoots up at first. From frame 15 on it fades out.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunAlexanderBlast(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 soft;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 15) {
        blast_dome_request.fade = 0;
    } else {
        frame -= 15;
        if (frame < 10) {
            blast_dome_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    done = (task->frame << 12) / 25;
    soft = done;
    for (i = 0; i < 4; i++) {
        soft = rsin(soft / 4);
    }
    done = (soft * 0x600 >> 12) + (done * 0xA00 >> 12);
    blast_dome_matrix.m[0][0] = blast_dome_matrix.m[2][2] = 0x2500;
    blast_dome_matrix.m[1][1] = done * 0x3500 >> 12;
    CompMatrix(&summon_view, &blast_dome_matrix, blast_dome_work);
    SetRotMatrix(blast_dome_work);
    SetTransMatrix(blast_dome_work);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&blast_dome_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_alex 801B5770 RunAlexanderExplosionPicture
 * WHAT IT DOES: Shows the last animated sprite, over twelve frames.
 * HOW: Each frame is an animation of its own from a table. It is drawn before everything else.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunAlexanderExplosionPicture(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame >= 12) {
        task->state = -1;
    } else {
        SetRotMatrix(&blast_sprite_matrix);
        SetTransMatrix(&blast_sprite_matrix);
        blast_sprite_request.animation = blast_sprite_frames[frame];
        battle_packet_pointer = DrawEffectSpriteFrame(&blast_sprite_request, &battle_frame->behind, 0, battle_packet_pointer);
        if (!battle_paused) {
            task->frame++;
        }
    }
}

/*
 * @routine m_alex 801B5A90 DrawAlexanderDarkTriangles
 * WHAT IT DOES: Draws the hundred cracks in the ground for 41 frames.
 * HOW: Each is a black triangle at the farthest depth.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawAlexanderDarkTriangles(void)
{
    MovingEffectTask *task;
    PsxFlatTriangle *packet;
    s32 i;

    task = &effect_tasks[current_effect_task];
    packet = battle_packet_pointer;
    SetRotMatrix(&summon_view);
    SetTransMatrix(&summon_view);
    for (i = 0; i < CRACKS; i++) {
        RotTransPers3(&ground_cracks[i].corners[0], &ground_cracks[i].corners[1], &ground_cracks[i].corners[2],
            &packet->point0, &packet->point1, &packet->point2, &ground_crack_work->fade, &ground_crack_work->flag);
        if (!(ground_crack_work->flag & TOO_FAR_OUT)) {
            packet->tag = 0x04000000;
            packet->colour = 0x20000000;
            AddPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
            packet++;
        }
    }
    battle_packet_pointer = packet;
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 41) {
            task->state = -1;
        }
    }
}
