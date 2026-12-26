/* The pictures of the club beam: stones and their bursts, two kinds of rays, explosions, and the three models that turn at its source. */
#include "club_beam.h"

#define RAY_LIFE 48
#define RAY_FADE_FRAME 36
#define RAY_LENGTH 1920                 /* of the picture as it is stored */
#define SOURCE_LIFE 54
#define SOURCE_FADE_FRAME 46

/*
 * @routine m_club2 801B0F9C DrawClubBeamBurst
 * WHAT IT DOES: Draws the burst a stone makes where it comes down.
 * HOW: It turns, slower all the time, gets wider and lower by an eighth each frame and fades. It ends in frame 10.
 * Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
 */
void DrawClubBeamBurst(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    BurstTask *task;
    ModelDrawRequest *request;

    task = (BurstTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->turn;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vz = task->width;
    scale.vy = task->height;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_beam_burst_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES;
    request->textureScroll = 0;
    request->fade = 128 - task->frame * 12;
    request->texturePage = 0x20;
    request->palette = 0;
    club_beam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= 10) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turn += task->turnStep;
        task->turnStep -= task->turnStep >> 3;
        task->width += task->width >> 3;
        task->height -= task->height >> 3;
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1164 DrawClubBeamStone
 * WHAT IT DOES: Draws one stone on its way to the target and moves it on.
 * HOW: One of six models. It turns, gets slower and larger. When it is near the ground, or four frames after it should be there, it ends and leaves
 *      a burst in its place.
 * Entry: nothing; the running task is the stone. Exit: the packet pointer moves on.
 */
void DrawClubBeamStone(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    StoneTask *task;
    BurstTask *burst;
    ModelDrawRequest *request;

    task = (StoneTask *)&effect_tasks[current_effect_task];
    turn.vx = task->turnX;
    turn.vy = 0;
    turn.vz = task->turnZ;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_beam_stone_models[task->step.pad];
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    club_beam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= task->place.pad + 4 || task->place.vy >= -120) {
        burst = (BurstTask *)&effect_tasks[StartEffectTask(DrawClubBeamBurst)];
        burst->place = task->place;
        burst->place.vy = 0;
        burst->turn = task->turnX;
        burst->turnStep = rand() % 68 + 78;
        burst->width = task->size + (rand() % 512 + 256);
        burst->height = task->size << 1;
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vx -= task->step.vx >> 6;
        task->step.vy -= task->step.vy >> 6;
        task->step.vz -= task->step.vz >> 6;
        task->turnX += task->turnStepX;
        task->turnZ += task->turnStepZ;
        task->size += task->sizeStep;
        task->sizeStep += task->sizeStep >> 6;
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1468 DrawClubBeamRay
 * WHAT IT DOES: Draws one broad ray from the source to the ground at the target.
 * HOW: A flat picture that is turned towards the camera, then along the way, and drawn out to its length. The first twelve pictures come once, the
 *      last four again and again. It gets darker from frame 36 on and ends in frame 48.
 * Entry: nothing; the running task has both ends. Exit: the packet pointer moves on.
 */
void DrawClubBeamRay(void)
{
    SVECTOR turn;
    MATRIX world;
    MATRIX aim;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;
    RayTask *task;
    s32 length;
    s32 angle;
    u8 shade;

    task = (RayTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->from.vx;
    world.t[1] = task->from.vy;
    world.t[2] = task->from.vz;
    MulMatrix2(&club_beam_ray_matrix, &world);
    way.vx = task->to.vx - task->from.vx;
    way.vy = task->to.vy - task->from.vy;
    way.vz = task->to.vz - task->from.vz;
    length = VectorNormal(&way, &way);
    length = SquareRoot0(length);
    angle = AngleBetweenVectors(&club_beam_ray_axis, &way, &axis);
    BuildAxisAngleMatrix(angle, &aim, &axis);
    MulMatrix2(&aim, &world);
    scale.vx = scale.vz = 0x2000;
    scale.vy = (length << 12) / RAY_LENGTH;
    if (scale.vy > 0x7FFF) {
        scale.vy = 0x7FFF;
    }
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    if (task->frame < 12) {
        club_beam_ray_request.frame = task->frame;
    } else {
        club_beam_ray_request.frame = (task->frame - 12) % 4 + 12;
    }
    if (task->frame >= RAY_FADE_FRAME) {
        shade = 128 - (task->frame - RAY_FADE_FRAME) * 10;
    } else {
        shade = 128;
    }
    club_beam_ray_request.colour.r = club_beam_ray_request.colour.g = club_beam_ray_request.colour.b = shade;
    club_beam_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&club_beam_ray_request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= RAY_LIFE) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_club2 801B16F8 DrawClubBeamThinRay
 * WHAT IT DOES: Draws one thin ray from the source to the ground at the target.
 * HOW: Like the broad ray with another sprite, of which the first four pictures come once and the next four again and again.
 * Entry: nothing; the running task has both ends. Exit: the packet pointer moves on.
 */
void DrawClubBeamThinRay(void)
{
    SVECTOR turn;
    MATRIX world;
    MATRIX aim;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;
    RayTask *task;
    s32 length;
    s32 angle;
    u8 shade;

    task = (RayTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->from.vx;
    world.t[1] = task->from.vy;
    world.t[2] = task->from.vz;
    MulMatrix2(&club_beam_ray_matrix, &world);
    way.vx = task->to.vx - task->from.vx;
    way.vy = task->to.vy - task->from.vy;
    way.vz = task->to.vz - task->from.vz;
    length = VectorNormal(&way, &way);
    length = SquareRoot0(length);
    angle = AngleBetweenVectors(&club_beam_ray_axis, &way, &axis);
    BuildAxisAngleMatrix(angle, &aim, &axis);
    MulMatrix2(&aim, &world);
    scale.vx = scale.vz = 0x2000;
    scale.vy = (length << 12) / RAY_LENGTH;
    if (scale.vy > 0x7FFF) {
        scale.vy = 0x7FFF;
    }
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    if (task->frame < 4) {
        club_beam_thin_ray_request.frame = task->frame;
    } else {
        club_beam_thin_ray_request.frame = (task->frame - 4) % 4 + 4;
    }
    if (task->frame >= RAY_FADE_FRAME) {
        shade = 128 - (task->frame - RAY_FADE_FRAME) * 10;
    } else {
        shade = 128;
    }
    club_beam_thin_ray_request.colour.r = club_beam_thin_ray_request.colour.g = club_beam_thin_ray_request.colour.b = shade;
    club_beam_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&club_beam_thin_ray_request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= RAY_LIFE) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1988 DrawClubBeamExplosion
 * WHAT IT DOES: Draws one small explosion at the target.
 * HOW: It stays in its place, is drawn nearer to the camera by a sixteenth of its size and ends after four frames.
 * Entry: nothing; the running task has the place and the size in target. Exit: the packet pointer moves on.
 */
void DrawClubBeamExplosion(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    club_beam_explosion_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, task->target, -(task->target >> 4));
    club_beam_packet_pointer = DrawEffectSpriteFrame(&club_beam_explosion_request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= 3) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1A54 DrawClubBeamBall
 * WHAT IT DOES: Draws the ball at the source of the beam.
 * HOW: It turns about two axes, comes out of the black in eight frames and goes back into it from frame 46 on. It ends in frame 54.
 * Entry: nothing; the running task is the ball. Exit: the packet pointer moves on.
 */
void DrawClubBeamBall(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    SourceTask *task;
    ModelDrawRequest *request;

    task = (SourceTask *)&effect_tasks[current_effect_task];
    turn.vx = task->turnA;
    turn.vy = task->turnB;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_beam_ball_model;
    request->flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = 0x1000 - task->frame * 512;
    } else if (task->frame >= SOURCE_FADE_FRAME) {
        request->fade = (task->frame - SOURCE_FADE_FRAME) * 512;
    } else {
        request->fade = 0;
    }
    SetFarColor(0, 0, 0);
    club_beam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= SOURCE_LIFE) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turnA += task->turnStepA;
        task->turnB += task->turnStepB;
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1C2C DrawClubBeamGlow
 * WHAT IT DOES: Draws the glow round the ball.
 * HOW: Ten models follow each other. It turns about two axes, gets brighter for eight frames and darker from frame 46 on. It ends in frame 54.
 * Entry: nothing; the running task is the glow. Exit: the packet pointer moves on.
 */
void DrawClubBeamGlow(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    SourceTask *task;
    ModelDrawRequest *request;
    s32 picture;

    task = (SourceTask *)&effect_tasks[current_effect_task];
    turn.vx = task->turnA;
    turn.vy = 0;
    turn.vz = task->turnB;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    picture = task->frame % 10;
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_beam_glow_models[picture];
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES;
    request->textureScroll = 0;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame < 8) {
        request->fade = task->frame * 24;
    } else if (task->frame >= SOURCE_FADE_FRAME) {
        request->fade = 192 - (task->frame - SOURCE_FADE_FRAME) * 24;
    } else {
        request->fade = 192;
    }
    club_beam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= SOURCE_LIFE) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turnA += task->turnStepA;
        task->turnB += task->turnStepB;
        task->frame++;
    }
}

/*
 * @routine m_club2 801B1E38 DrawClubBeamLightning
 * WHAT IT DOES: Draws the lightning round the ball.
 * HOW: It turns about two axes and gets brighter and darker within every six frames. It ends in frame 54.
 * Entry: nothing; the running task is the lightning. Exit: the packet pointer moves on.
 */
void DrawClubBeamLightning(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    SourceTask *task;
    ModelDrawRequest *request;
    s32 beat;

    task = (SourceTask *)&effect_tasks[current_effect_task];
    turn.vx = task->turnA;
    turn.vy = 0;
    turn.vz = task->turnB;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = club_beam_lightning_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    beat = task->frame % 6;
    if (beat < 3) {
        request->fade = beat * 42;
    } else {
        request->fade = 128 - (beat - 3) * 42;
    }
    club_beam_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, club_beam_packet_pointer);
    if (task->frame >= SOURCE_LIFE) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->turnA += task->turnStepA;
        task->turnB += task->turnStepB;
        task->frame++;
    }
}
