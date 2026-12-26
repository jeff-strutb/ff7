/* The spell Demi3 on all enemies: lights gather to a point over them, a ball grows there with three rings of lights round it, a tunnel turns
 * behind it, and when the ball closes four waves go out. */
#include "../m_graviga1/demi.h"

extern u8 actionEffectWaiting;

extern u8 demi_3_all_textures[];
extern s32 demi_3_all_swirl_frames[];         /* the first word is how many pictures the ball's sprite has */
extern ModelDrawRequest demi_3_all_tunnel_request;
extern SVECTOR demi_3_all_tunnel_turn;
extern SpriteRectRequest demi_3_all_light_request;
extern CVECTOR demi_3_all_ring_colour;
extern ModelDrawRequest demi_3_all_ball_request;
extern TintedSpriteRequest demi_3_all_swirl_request;
extern VECTOR demi_3_all_swirl_scale_1;
extern VECTOR demi_3_all_swirl_scale_2;
extern ModelDrawRequest demi_3_all_wave_request;
extern void *demi_3_all_packet_pointer;
extern s32 demi_3_all_targets;
extern SVECTOR demi_3_all_center;
extern s32 demi_3_all_ball_nearness;

extern void *DrawDemi3AllModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void EndDemi3AllTask(void);

/*
 * @routine m_graviga2 801B09D0 DrawDemi3AllTunnel
 * WHAT IT DOES: Draws the tunnel behind the ball.
 * HOW: A model that points from the camera to the ball's place and is made five and a half times as large. It turns by 24 in every frame. It comes
 *      out of the far colour in 15 frames, stands for 30 and goes back in 10. The loop draws it once; it could draw several one behind the other.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawDemi3AllTunnel(void)
{
    MovingEffectTask *task;
    SVECTOR *place;
    MATRIX *matrix;
    MATRIX *turned;
    VECTOR *way;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    place = (SVECTOR *)FAST_RAM;
    matrix = (MATRIX *)(place + 1);
    turned = matrix + 1;
    way = (VECTOR *)(turned + 1);
    frame = task->frame;
    if (frame < 15) {
        demi_3_all_tunnel_request.fade = frame * -0x1000 / 15 + 0x1000;
    } else {
        frame -= 15;
        if (frame < 30) {
            demi_3_all_tunnel_request.fade = 0;
        } else {
            frame -= 30;
            if (frame < 10) {
                demi_3_all_tunnel_request.fade = frame * 0x1000 / 10;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    ApplyMatrixSV(&battle_camera_matrix, &task->place, place);
    place->vx += battle_camera_matrix.t[0];
    place->vy += battle_camera_matrix.t[1];
    place->vz += battle_camera_matrix.t[2];
    BuildDirectionMatrix(place, matrix);
    way->vx = way->vy = way->vz = 0x5800;
    ScaleMatrix(matrix, way);
    demi_3_all_tunnel_turn.vz = task->frame * 24;
    RotMatrixYXZ(&demi_3_all_tunnel_turn, turned);
    MulMatrix0(matrix, turned, matrix);
    matrix->t[0] = place->vx;
    matrix->t[1] = place->vy;
    matrix->t[2] = place->vz;
    SetRotMatrix(matrix);
    place->vx = 0;
    place->vy = 0;
    place->vz = -1000;
    ApplyRotMatrix(place, way);
    for (i = 0; i < 1; i++) {
        SetTransMatrix(matrix);
        DRAW_MODEL(&demi_3_all_tunnel_request, demi_3_all_packet_pointer);
        matrix->t[0] += way->vx;
        matrix->t[1] += way->vy;
        matrix->t[2] += way->vz;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_graviga2 801B0C78 DrawDemi3AllLight
 * WHAT IT DOES: Draws one light.
 * HOW: A part of a texture in the colour that is wanted.
 * Entry: its place, its colour, how much nearer to the camera it is drawn. Exit: the packet pointer moves on.
 */
void DrawDemi3AllLight(SVECTOR *place, CVECTOR *colour, s32 nearer)
{
    PlaceScaledBillboard(place, 0x900, nearer);
    demi_3_all_light_request.colour.r = colour->r;
    demi_3_all_light_request.colour.g = colour->g;
    demi_3_all_light_request.colour.b = colour->b;
    DRAW_RECT(&demi_3_all_light_request, demi_3_all_packet_pointer);
}

/*
 * @routine m_graviga2 801B0CF8 DrawDemi3AllGatherLight
 * WHAT IT DOES: Moves and draws one light that flies to the middle.
 * HOW: It comes up in 5 frames and is there after 10.
 * Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
 */
void DrawDemi3AllGatherLight(void)
{
    CVECTOR colour;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        colour.r = colour.g = colour.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 5) {
            colour.r = colour.g = colour.b = 128;
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
    DrawDemi3AllLight(&task->place, &colour, -14);
}

/*
 * @routine m_graviga2 801B0DE8 DrawDemi3AllBurstLight
 * WHAT IT DOES: Moves and draws one light that flies off a ring.
 * HOW: It stays bright for 10 frames and goes in 5.
 * Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
 */
void DrawDemi3AllBurstLight(void)
{
    CVECTOR colour;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 10) {
        colour.r = colour.g = colour.b = 128;
    } else {
        frame -= 10;
        if (frame < 5) {
            colour.r = colour.g = colour.b = frame * -128 / 5 + 128;
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
    DrawDemi3AllLight(&task->place, &colour, -14);
}

/*
 * @routine m_graviga2 801B0EDC DrawDemi3AllRing
 * WHAT IT DOES: Draws a ring of twelve lights round the ball and breaks it up at the end.
 * HOW: It grows to its size in 5 frames and stands for 20, turning about all three axes. Then a task of its own sends each light off outwards at a
 *      chance speed.
 * Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawDemi3AllRing(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    SVECTOR *place;
    MATRIX *matrix;
    s32 frame;
    s32 radius;
    s32 speed;
    s32 i;

    task = &effect_tasks[current_effect_task];
    place = (SVECTOR *)FAST_RAM;
    matrix = (MATRIX *)(place + 1);
    frame = task->frame;
    if (frame < 5) {
        radius = frame * 1000 / 5;
    } else {
        frame -= 5;
        if (frame < 20) {
            radius = 1000;
        } else {
            RotMatrixYXZ(&task->step, matrix);
            for (i = 0; i < 12; i++) {
                started = &effect_tasks[StartEffectTask(DrawDemi3AllBurstLight)];
                place->vx = rsin((i << 12) / 12) * 1000 >> 12;
                place->vy = 0;
                place->vz = rcos((i << 12) / 12) * 1000 >> 12;
                ApplyMatrixSV(matrix, place, place);
                started->place.vx = place->vx + task->place.vx;
                started->place.vy = place->vy + task->place.vy;
                started->place.vz = place->vz + task->place.vz;
                speed = rand() % 0x700 + 0x500;
                started->step.vx = place->vx * speed >> 12;
                started->step.vy = place->vy * speed >> 12;
                started->step.vz = place->vz * speed >> 12;
            }
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, matrix);
    for (i = 0; i < 12; i++) {
        place->vx = radius * rsin((i << 12) / 12) >> 12;
        place->vy = 0;
        place->vz = radius * rcos((i << 12) / 12) >> 12;
        ApplyMatrixSV(matrix, place, place);
        place->vx += task->place.vx;
        place->vy += task->place.vy;
        place->vz += task->place.vz;
        DrawDemi3AllLight(place, &demi_3_all_ring_colour, demi_3_all_ball_nearness - 14);
    }
    if (!battle_paused) {
        task->frame++;
        task->step.vx += 8;
        task->step.vy += 128;
        task->step.vz += 32;
    }
}

/*
 * @routine m_graviga2 801B1220 StartDemi3AllLights
 * WHAT IT DOES: Starts the lights that gather, and later the rings.
 * HOW: In the first 15 frames two lights a frame set off from a chance place 3000 to 5999 away. Ten frames later three rings start,
 *      each turned in another way, and the task ends.
 * Entry: nothing. Exit: nothing.
 */
void StartDemi3AllLights(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    SVECTOR *place;
    SVECTOR *turn;
    MATRIX *matrix;
    s32 frame;
    s32 i;

    task = &effect_tasks[current_effect_task];
    place = (SVECTOR *)FAST_RAM;
    turn = place + 1;
    matrix = (MATRIX *)(turn + 1);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 15) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawDemi3AllGatherLight)];
                place->vx = rand() % 3000 + 3000;
                place->vy = 0;
                place->vz = 0;
                turn->vx = 0;
                turn->vy = rand() & 0xFFF;
                turn->vz = rand() % 0xA00 - 0x100;
                RotMatrixYXZ(turn, matrix);
                ApplyMatrixSV(matrix, place, place);
                started->place.vx = demi_3_all_center.vx + place->vx;
                started->place.vy = demi_3_all_center.vy + place->vy;
                started->place.vz = demi_3_all_center.vz + place->vz;
                started->step.vx = -place->vx / 10;
                started->step.vy = -place->vy / 10;
                started->step.vz = -place->vz / 10;
            }
        } else {
            frame -= 15;
            if (frame >= 10) {
                for (i = 0; i < 3; i++) {
                    started = &effect_tasks[StartEffectTask(DrawDemi3AllRing)];
                    started->place = demi_3_all_center;
                    started->step.vx = i * 0x200 / 3;
                    started->step.vy = 0;
                    started->step.vz = i * 0x800 / 3;
                }
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_graviga2 801B1520 DrawDemi3AllBall
 * WHAT IT DOES: Draws the ball.
 * HOW: It grows to three times its size in 15 frames, stands for 35 and closes in 15. Two pictures of a moving sprite lie over each other, each
 *      stretched in its own way and five pictures apart, one depth in front of the half clear mesh of the ball. The rings' lights are brought
 *      as far forward as the ball is.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawDemi3AllBall(void)
{
    MovingEffectTask *task;
    MATRIX *stretched;
    MATRIX *matrix;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    stretched = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 15) {
        size = frame * 0x3000 / 15;
    } else {
        frame -= 15;
        if (frame < 35) {
            size = 0x3000;
        } else {
            frame -= 35;
            if (frame < 15) {
                size = frame * -0x3000 / 15 + 0x3000;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    demi_3_all_ball_nearness = size * -500 >> 12;
    matrix = PlaceScaledBillboard(&task->place, size, demi_3_all_ball_nearness);
    *stretched = *matrix;
    ScaleMatrix(stretched, &demi_3_all_swirl_scale_1);
    SetRotMatrix(stretched);
    demi_3_all_swirl_request.frame = task->frame % demi_3_all_swirl_frames[0];
    demi_3_all_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi_3_all_swirl_request, battle_frame->depths - 1, 12, demi_3_all_packet_pointer);
    *stretched = *matrix;
    ScaleMatrix(stretched, &demi_3_all_swirl_scale_2);
    SetRotMatrix(stretched);
    demi_3_all_swirl_request.frame = (task->frame + 5) % demi_3_all_swirl_frames[0];
    demi_3_all_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&demi_3_all_swirl_request, battle_frame->depths - 1, 12, demi_3_all_packet_pointer);
    SetRotMatrix(matrix);
    demi_3_all_packet_pointer = DrawDemi3AllModel(&demi_3_all_ball_request, battle_frame->depths, 12, demi_3_all_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_graviga2 801B183C DrawDemi3AllWave
 * WHAT IT DOES: Draws one of the waves that go out when the ball closes.
 * HOW: A half clear mesh that grows by the same step in every frame. After its first frame it goes to black in 15.
 * Entry: nothing; the running task has the place and the turn in step. Exit: the packet pointer moves on.
 */
void DrawDemi3AllWave(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    matrix = (MATRIX *)FAST_RAM;
    scale = (VECTOR *)(matrix + 1);
    frame = task->frame;
    if (frame < 1) {
        demi_3_all_wave_request.fade = 0;
    } else {
        frame--;
        if (frame < 15) {
            demi_3_all_wave_request.fade = (frame << 12) / 15;
        } else {
            task->state = -1;
            return;
        }
    }
    scale->vx = scale->vy = scale->vz = task->frame * 0x6000 / 16;
    RotMatrixYXZ(&task->step, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    demi_3_all_packet_pointer = DrawDemi3AllModel(&demi_3_all_wave_request, battle_frame->depths, 12, demi_3_all_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_graviga2 801B19C0 StartDemi3AllWaves
 * WHAT IT DOES: Starts the four waves.
 * HOW: One in every fourth frame, tilted a little by chance.
 * Entry: nothing. Exit: nothing.
 */
void StartDemi3AllWaves(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!(task->frame % 4)) {
            started = &effect_tasks[StartEffectTask(DrawDemi3AllWave)];
            started->place = demi_3_all_center;
            started->step.vx = (rand() & 0x3FF) - 0x200;
            started->step.vy = 0;
            started->step.vz = (rand() & 0x3FF) - 0x200;
        }
        task->frame++;
        if (task->frame >= 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_graviga2 801B1AB8 RunDemi3All
 * WHAT IT DOES: Runs Demi3 on all enemies frame by frame.
 * HOW: Darkens the stage at once, starts the lights and the ball in frame 4, the tunnel in frame 10 and the waves in frame 54. In frame 69 it tells
 *      the battle of the hit on each target and ends.
 * Entry: nothing. Exit: nothing.
 */
void RunDemi3All(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            FadeStageBrightness(0x800, 4);
            stage_colour_red = 128;
            stage_colour_green = 128;
            stage_colour_blue = 128;
        }
        if (task->frame == 4) {
            StartEffectTask(StartDemi3AllLights);
        }
        if (task->frame == 4) {
            started = &effect_tasks[StartEffectTask(DrawDemi3AllBall)];
            started->place = demi_3_all_center;
        }
        if (task->frame == 10) {
            started = &effect_tasks[StartEffectTask(DrawDemi3AllTunnel)];
            started->place = demi_3_all_center;
        }
        if (task->frame == 54) {
            StartEffectTask(StartDemi3AllWaves);
        }
        if (task->frame == 69) {
            for (i = 0; i < ACTORS; i++) {
                if (demi_3_all_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame == 69) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_graviga2 801B1D44 StartDemi3OnAllTargets
 * WHAT IT DOES: Starts the spell Demi3 when it goes at all enemies.
 * HOW: Brings its textures to the video memory unless another action's effect waits for its turn, starts the task that hands out the packet
 *      buffers, keeps the targets and a place 1000 over their middle, starts the timetable and plays the sound.
 * Entry: the targets as bits. Exit: nothing.
 */
void StartDemi3OnAllTargets(s32 targets)
{
    if (!actionEffectWaiting) {
        EffectTexturesLoad(demi_3_all_textures, 0, 0, 0);
    }
    StartEffectTask(EndDemi3AllTask);
    demi_3_all_targets = targets;
    GetTargetsCentre(targets, &demi_3_all_center);
    demi_3_all_center.vy -= 1000;
    StartEffectTask(RunDemi3All);
    PlayEffectSound(0x20, GetTargetsSoundPan(targets), 147);
}
