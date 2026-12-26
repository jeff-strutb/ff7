/* The breath of the summon Neo Bahamut: lights that gather at its mouth, the glow there with blue rays round it, and the beam with its rings. */
#include "neo_bahamut.h"

#define RAY_RATE 128                    /* rays in each frame, in 256ths */
#define RING_RATE 0x200
#define BEAM_LENGTH 31500
#define BEAM_MODEL_LENGTH 9000
#define RING_GAP 3937                   /* an eighth of the beam's length */
#define LIGHT_COLOUR 0x2E808080

extern SpriteFrameRequest gathering_light_request;
extern CVECTOR gathering_light_colour;
extern TurnedWork *neo_bahamut_gathering_light_work;
extern ModelDrawRequest breath_glow_request;
extern StreakWork *blue_ray_work;
extern ModelDrawRequest breath_ring_request;
extern ScaledWork *breath_ring_work;
extern ModelDrawRequest breath_beam_request;
extern MATRIX breath_beam_matrix;
extern MATRIX *breath_beam_work;
extern s32 blue_ray_angle;

/*
 * @routine m_vahamut2 801B5238 RunNeoBahamutGatheringLight
 * WHAT IT DOES: Draws one light that flies to the summon's mouth.
 * HOW: Turned to the camera. It comes out of the dark in ten frames and arrives after ten more.
 * Entry: nothing; the running task holds the place, the step and the size (valueD). Exit: the packet pointer moves on.
 */
void RunNeoBahamutGatheringLight(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        done = (frame << 12) / 10;
        SetFarColor(0, 0, 0);
        DpqColor(&gathering_light_colour, 0x1000 - done, (CVECTOR *)&gathering_light_request.colour);
    } else {
        frame -= 10;
        if (frame < 10) {
            gathering_light_request.colour = LIGHT_COLOUR;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceNeoBahamutBillboard(&task->place, task->valueD, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&gathering_light_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_vahamut2 801B5390 StartNeoBahamutGatheringLights
 * WHAT IT DOES: Lets lights gather at the summon's mouth for 22 frames.
 * HOW: Three in each frame, from random sides and from 3000 to 4999 away.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartNeoBahamutGatheringLights(void)
{
    MovingEffectTask *task;
    MovingEffectTask *light;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            light = &effect_tasks[StartEffectTask(RunNeoBahamutGatheringLight)];
            neo_bahamut_gathering_light_work->turn.vx = rand() & 0xFFF;
            neo_bahamut_gathering_light_work->turn.vy = -0x400;
            neo_bahamut_gathering_light_work->turn.vz = rand() % 768;
            RotMatrixYXZ(&neo_bahamut_gathering_light_work->turn, &neo_bahamut_gathering_light_work->matrix);
            neo_bahamut_gathering_light_work->turn.vx = rand() % 2000 + 3000;
            neo_bahamut_gathering_light_work->turn.vy = 0;
            neo_bahamut_gathering_light_work->turn.vz = 0;
            ApplyMatrixSV(&neo_bahamut_gathering_light_work->matrix, &neo_bahamut_gathering_light_work->turn, &neo_bahamut_gathering_light_work->turn);
            light->place.vx = neo_bahamut_mouth.vx + neo_bahamut_gathering_light_work->turn.vx;
            light->place.vy = neo_bahamut_mouth.vy + neo_bahamut_gathering_light_work->turn.vy;
            light->place.vz = neo_bahamut_mouth.vz + neo_bahamut_gathering_light_work->turn.vz;
            light->step.vx = -neo_bahamut_gathering_light_work->turn.vx / 20;
            light->step.vy = -neo_bahamut_gathering_light_work->turn.vy / 20;
            light->step.vz = -neo_bahamut_gathering_light_work->turn.vz / 20;
            light->valueD = rand() % 768 + 768;
        }
        task->frame++;
        if (task->frame >= 22) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B5604 RunNeoBahamutBreathGlow
 * WHAT IT DOES: Draws the glow at the summon's mouth.
 * HOW: Turned to the camera, before everything else. It grows slowly for 37 frames, swells to four times that size in ten and shrinks back in 15.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutBreathGlow(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 37) {
        done = (frame << 12) / 37;
        size = done * 0x800 >> 12;
    } else {
        frame -= 37;
        if (frame < 10) {
            done = (frame << 12) / 10;
            size = (done * 0x1800 >> 12) + 0x800;
        } else {
            frame -= 10;
            if (frame < 15) {
                done = (frame << 12) / 15;
                size = (done * -0x1800 >> 12) + 0x2000;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceNeoBahamutBillboard(&neo_bahamut_mouth, size, 0);
    battle_packet_pointer = DrawEffectModel(&breath_glow_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut2 801B57F4 RunNeoBahamutBlueRay
 * WHAT IT DOES: Draws one blue ray that turns round the glow at the summon's mouth.
 * HOW: The place it begins at is projected first, then the ray is laid flat on the screen round that point. It gets longer for five frames, stays for
 *      five and gets shorter for five.
 * Entry: nothing; the running task holds the place, the turn (step), the length (valueD) and how far it turns in a frame (stepD).
 * Exit: the packet pointer moves on.
 */
void RunNeoBahamutBlueRay(void)
{
    MovingEffectTask *task;
    POLY_G3 *triangle;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        blue_ray_work->scale.vx = task->valueD * done >> 12;
    } else {
        frame -= 5;
        if (frame < 5) {
            blue_ray_work->scale.vx = task->valueD;
        } else {
            frame -= 5;
            if (frame < 5) {
                done = (frame << 12) / 5;
                blue_ray_work->scale.vx = task->valueD * (0x1000 - done) >> 12;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    SetRotMatrix(&neo_bahamut_view);
    SetTransMatrix(&neo_bahamut_view);
    blue_ray_work->depth = RotTransPers(&task->place, &blue_ray_work->screen, &blue_ray_work->cue, &blue_ray_work->flag);
    RotMatrixYXZ(&task->step, &blue_ray_work->matrix);
    ReadGeomOffset(&blue_ray_work->centerX, &blue_ray_work->centerY);
    blue_ray_work->matrix.t[0] = blue_ray_work->screen.vx - blue_ray_work->centerX;
    blue_ray_work->matrix.t[1] = blue_ray_work->screen.vy - blue_ray_work->centerY;
    blue_ray_work->matrix.t[2] = ReadGeomScreen();
    blue_ray_work->scale.vy = blue_ray_work->scale.vz = 0x1000;
    ScaleMatrix(&blue_ray_work->matrix, &blue_ray_work->scale);
    SetRotMatrix(&blue_ray_work->matrix);
    SetTransMatrix(&blue_ray_work->matrix);
    triangle = ProjectNeoBahamutRay();
    setColour0(triangle, 0x32808080);
    setColour1(triangle, setColour2(triangle, 0x32808040));
    AddPrim(&battle_frame->depths[(blue_ray_work->depth >> 2) - 32], triangle);
    if (!battle_paused) {
        task->frame++;
        task->step.vz += task->stepD;
    }
}

/*
 * @routine m_vahamut2 801B5A48 StartNeoBahamutBlueRays
 * WHAT IT DOES: Sends out blue rays from the glow at the summon's mouth for 27 frames.
 * HOW: One in every other frame. Each starts at a random angle beyond the one before it, with a random length, and turns either way.
 * Entry: nothing; the running task counts the frames. Exit: blue_ray_angle holds the last angle.
 */
void StartNeoBahamutBlueRays(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ray;
    s32 due;
    s32 turn;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        due = (task->frame * RAY_RATE & 0xFF) + RAY_RATE;
        while (due >= 256) {
            ray = &effect_tasks[StartEffectTask(RunNeoBahamutBlueRay)];
            ray->state = task->frame;
            ray->place = neo_bahamut_mouth;
            ray->step.vx = ray->step.vy = 0;
            turn = (rand() & 0x7FF) + 0x400;
            ray->step.vz = blue_ray_angle += turn;
            ray->stepD = rand() % 32 + 32;
            if (rand() & 0x800) {
                ray->stepD = -ray->stepD;
            }
            ray->valueD = rand() % 0x1000 + 0x800;
            due -= 256;
        }
        task->frame++;
        if (task->frame >= 27) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut2 801B5BD8 RunNeoBahamutBreathRing
 * WHAT IT DOES: Draws one ring round the beam.
 * HOW: It hangs in the beam's space, turns, grows to twice its size and fades out in ten frames.
 * Entry: nothing; the running task holds the place and the turn (step). Exit: the packet pointer moves on.
 */
void RunNeoBahamutBreathRing(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        done = (frame << 12) / 10;
        done = EaseNeoBahamutValue(done, 511);
        breath_ring_work->scale.vx = breath_ring_work->scale.vy = breath_ring_work->scale.vz = (done * 0x400 >> 12) + 0x400;
        breath_ring_request.fade = done;
    } else {
        task->state = -1;
        return;
    }
    RotMatrixYXZ(&task->step, &breath_ring_work->matrix);
    breath_ring_work->matrix.t[0] = task->place.vx;
    breath_ring_work->matrix.t[1] = task->place.vy;
    breath_ring_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&breath_ring_work->matrix, &breath_ring_work->scale);
    CompMatrix(&breath_space, &breath_ring_work->matrix, &breath_ring_work->matrix);
    CompMatrix(&neo_bahamut_view, &breath_ring_work->matrix, &breath_ring_work->matrix);
    SetRotMatrix(&breath_ring_work->matrix);
    SetTransMatrix(&breath_ring_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&breath_ring_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->step.vz += 128;
    }
}

/*
 * @routine m_vahamut2 801B5D80 RunNeoBahamutBreath
 * WHAT IT DOES: Draws the beam from the summon's mouth to the piece of ground.
 * HOW: It gets longer for four frames and leaves two rings behind in each of them. It stays thin for 35 frames, then grows wide for 40 and stays wide
 *      for 30; from there on it is drawn before nearly everything else.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutBreath(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ring;
    s32 frame;
    s32 done;
    s32 length;
    s32 due;
    s32 place;
    s32 gap;
    u32 *order;
    s32 shift;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 4) {
        done = (frame << 12) / 4;
        length = done * BEAM_LENGTH >> 12;
        breath_beam_matrix.m[2][2] = -(length << 12) / BEAM_MODEL_LENGTH;
        if (!battle_paused) {
            due = (frame * RING_RATE & 0xFF) + RING_RATE;
            place = length - 500;
            gap = RING_GAP;
            while (due >= 256) {
                ring = &effect_tasks[StartEffectTask(RunNeoBahamutBreathRing)];
                ring->place.vx = 0;
                ring->place.vy = 0;
                ring->place.vz = place;
                ring->step.vx = 0;
                ring->step.vy = 0;
                ring->step.vz = rand() & 0xFFF;
                place -= gap;
                due -= 256;
            }
        }
        order = battle_frame->depths;
        shift = 12;
    } else {
        frame -= 4;
        if (frame < 35) {
            order = battle_frame->depths;
            shift = 12;
        } else {
            frame -= 35;
            if (frame < 40) {
                done = (frame << 12) / 40;
                done = EaseNeoBahamutValue(done, 384);
                breath_beam_matrix.m[1][1] = (done * 0x2B00 >> 12) + 0x500;
                breath_beam_matrix.m[0][0] = -breath_beam_matrix.m[1][1];
                order = &battle_frame->depths[2];
                shift = 0;
            } else {
                frame -= 40;
                if (frame < 30) {
                    order = &battle_frame->depths[2];
                    shift = 0;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    CompMatrix(&breath_space, &breath_beam_matrix, breath_beam_work);
    breath_beam_work->t[0] += neo_bahamut_mouth.vx;
    breath_beam_work->t[1] += neo_bahamut_mouth.vy + 1500;
    breath_beam_work->t[2] += neo_bahamut_mouth.vz + 7500;
    CompMatrix(&neo_bahamut_view, breath_beam_work, breath_beam_work);
    SetRotMatrix(breath_beam_work);
    SetTransMatrix(breath_beam_work);
    battle_packet_pointer = DrawEffectModel(&breath_beam_request, order, shift, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}
