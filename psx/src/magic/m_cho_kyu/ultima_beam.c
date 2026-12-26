/* Ultima Beam, an attack of an enemy: light gathers at the muzzle, then a ball of energy with waves behind it tears along the ground through all
 * targets. */
#include "../m_hado/attack_effects.h"

#define FIRE_FRAME 20                   /* the ball leaves the muzzle */
#define HIT_FRAME 40
#define SPARKS_A_FRAME 4
#define SPARK_SPEED 2000
#define BALL_SPEED 600
#define EXPLOSION_SPEED 100
#define MUZZLE_PART(actor) (battleModels[actor].unk038[2])

extern u8 ultima_beam_textures[];
extern s32 ultima_beam_wave_model_1[];
extern s32 ultima_beam_wave_model_2[];
extern s32 ultima_beam_ball_model_1[];
extern s32 ultima_beam_ball_model_2[];
extern s32 ultima_beam_ball_model_3[];
extern s32 ultima_beam_muzzle_model_1[];
extern s32 ultima_beam_muzzle_model_2[];
extern LongAnimation ultima_beam_burst_animation;
extern LongAnimation ultima_beam_explosion_animation;
extern s16 ultima_beam_screen_glow;
extern SpriteFrameRequest ultima_beam_burst_request;
extern ModelDrawRequest ultima_beam_flash_request;
extern SVECTOR ultima_beam_flash_turn;
extern TintedSpriteRequest ultima_beam_piece_request;
extern VECTOR ultima_beam_rock_scale;
extern ModelDrawRequest ultima_beam_rock_request;
extern s32 *ultima_beam_rock_models[4];
extern SVECTOR ultima_beam_ring_turn;
extern ModelDrawRequest ultima_beam_ring_request;
extern SpriteFrameRequest ultima_beam_explosion_request;
extern SpriteFrameRequest ultima_beam_muzzle_sprite_request;
extern ModelDrawRequest ultima_beam_muzzle_model_request;
extern SVECTOR ultima_beam_muzzle_turn;
extern s16 ultima_beam_wave_brightness;
extern ModelDrawRequest ultima_beam_wave_request;
extern SVECTOR ultima_beam_wave_turn;
extern s16 ultima_beam_ball_brightness;
extern VECTOR ultima_beam_ball_scale;
extern ModelDrawRequest ultima_beam_ball_request;
extern TintedSpriteRequest ultima_beam_ball_light_request;
extern SVECTOR ultima_beam_ball_turn;
extern SpriteFrameRequest ultima_beam_spark_request;
extern VECTOR ultima_beam_muzzle_scale;
extern s16 ultima_beam_random_angle;
extern MATRIX ultima_beam_aim_matrix;
extern s16 ultima_beam_targets;
extern SVECTOR ultima_beam_target_center;
extern void *ultima_beam_packet_pointer;

extern void StartHitMarkAt(SVECTOR *place, s32 kind, s32 unk);
extern void GetTargetsAimCentre(s16 targets, SVECTOR *center);
extern void UltimaBeamPacketBufferTask(void);
extern void DrawUltimaBeamMuzzleFlash(void);

/*
 * @routine m_cho_kyu 801B04C8 RunUltimaBeamScreenFlash
 * WHAT IT DOES: Lets the whole screen glow blue while the beam fires.
 * HOW: The glow gets stronger by 15 a frame for 16 frames, stays, gets weaker again from frame 35 on and ends at 50.
 * Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
 */
void RunUltimaBeamScreenFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(0, 0, ultima_beam_screen_glow);
    if (!battle_paused) {
        if (task->frame < 16) {
            ultima_beam_screen_glow += 15;
        }
        if (task->frame > 34) {
            ultima_beam_screen_glow -= 15;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B05A8 DrawUltimaBeamBurst
 * WHAT IT DOES: Draws a burst that stays in its place.
 * HOW: Runs as a draw task and ends after the last picture of the sprite. Nothing in this program starts it.
 * Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
 */
void DrawUltimaBeamBurst(void)
{
    MovingEffectTask *task;
    s32 frames;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x2800, 0);
    ultima_beam_burst_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&ultima_beam_burst_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        frames = ultima_beam_burst_animation.frames;
        task->frame++;
        if (task->frame >= frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B0664 DrawUltimaBeamMuzzleGlow
 * WHAT IT DOES: Draws the flash that opens at the muzzle.
 * HOW: A model that faces the camera. It grows by 800 a frame and fades, and ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawUltimaBeamMuzzleGlow(void)
{
    MATRIX screen;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = task->frame * 800 + 0x1000;
    RotMatrixYXZ(&ultima_beam_flash_turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    ultima_beam_flash_request.fade = task->frame * 256;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_flash_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B07DC DrawUltimaBeamFragment
 * WHAT IT DOES: Draws one glowing piece that the ball throws up from the ground and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 20 frames.
 * Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the battle's packet pointer
 *        moves on.
 */
void DrawUltimaBeamFragment(void)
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
    light = piece->frame < 12 ? 8 : 20 - piece->frame;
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
    ultima_beam_piece_request.frame = piece->stepC;
    ultima_beam_piece_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    ultima_beam_piece_request.colour.r = ultima_beam_piece_request.colour.g = ultima_beam_piece_request.colour.b = light << 4;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultima_beam_piece_request, battle_frame->depths, 12, battle_packet_pointer);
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
        if (piece->frame == 20) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B09F8 DrawUltimaBeamRock
 * WHAT IT DOES: Draws one rock that the ball tears out of the ground.
 * HOW: One of four models. It rises by 200 a frame and turns, and ends at 20.
 * Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
 */
void DrawUltimaBeamRock(void)
{
    MATRIX world;
    MATRIX screen;
    SVECTOR turn;
    MovingEffectTask *rock;

    turn.vx = turn.vy = 0;
    rock = &effect_tasks[current_effect_task];
    turn.vz = rock->valueC;
    RotMatrix(&turn, &world);
    ScaleMatrix(&world, &ultima_beam_rock_scale);
    world.t[0] = rock->place.vx;
    world.t[1] = rock->place.vy;
    world.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ultima_beam_rock_request.fade = 128 - rock->frame * 6;
    ultima_beam_rock_request.model = ultima_beam_rock_models[rock->stepC];
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_rock_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        rock->place.vy -= 200;
        rock->valueC += 0x100;
        rock->frame++;
        if (rock->frame == 20) {
            rock->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B0CB4 DrawUltimaBeamTrailRing
 * WHAT IT DOES: Draws a ring that the ball leaves behind.
 * HOW: Shows from frame 3 on, turned the way the beam points. Shrinks by 400 a frame and fades. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawUltimaBeamTrailRing(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame > 2) {
        RotMatrixYXZ(&ultima_beam_ring_turn, &world);
        MulMatrix0(&ultima_beam_aim_matrix, &world, &world);
        scale.vx = scale.vy = scale.vz = 0x4000 - task->frame * 400;
        ScaleMatrix(&world, &scale);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        CompMatrix(&battle_camera_matrix, &world, &screen);
        SetRotMatrix(&screen);
        SetTransMatrix(&screen);
        ultima_beam_ring_request.fade = task->frame * 200;
        SetFarColor(0, 0, 0);
        ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_ring_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B0E38 DrawUltimaBeamExplosion
 * WHAT IT DOES: Moves and draws an explosion of the beam at a target.
 * HOW: Runs as a draw task and ends after the last picture of the sprite.
 * Entry: nothing; the running draw task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawUltimaBeamExplosion(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&task->place, 0x6000, 0);
    ultima_beam_explosion_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&ultima_beam_explosion_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= ultima_beam_explosion_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B0F24 DrawUltimaBeamMuzzleLight
 * WHAT IT DOES: Draws the light at the muzzle where the power gathers.
 * HOW: A sprite that flickers between two pictures and two models that turn against each other. All swell and sink with half a sine wave. Ends
 *      at 40.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawUltimaBeamMuzzleLight(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;
    s16 swell;

    task = &effect_tasks[current_effect_task];
    swell = rsin(task->frame * 51) * 128 >> 12;
    PlaceScaledBillboard(&task->place, swell * 128 + 0x1000, 0);
    ultima_beam_muzzle_sprite_request.frame = task->frame % 2;
    ultima_beam_packet_pointer = DrawEffectSpriteFrame(&ultima_beam_muzzle_sprite_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    ultima_beam_muzzle_scale.vx = ultima_beam_muzzle_scale.vy = ultima_beam_muzzle_scale.vz = swell * 128 + 0x1000;
    ultima_beam_muzzle_turn.vz = task->frame * 256;
    RotMatrixYXZ(&ultima_beam_muzzle_turn, &world);
    MulMatrix0(&ultima_beam_aim_matrix, &world, &world);
    ScaleMatrix(&world, &ultima_beam_muzzle_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ultima_beam_muzzle_model_request.model = ultima_beam_muzzle_model_1;
    SetFarColor(0, 0, 0);
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_muzzle_model_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    ultima_beam_muzzle_turn.vz = -task->frame * 256;
    RotMatrixYXZ(&ultima_beam_muzzle_turn, &world);
    MulMatrix0(&ultima_beam_aim_matrix, &world, &world);
    ScaleMatrix(&world, &ultima_beam_muzzle_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ultima_beam_muzzle_model_request.model = ultima_beam_muzzle_model_2;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_muzzle_model_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B11F4 DrawUltimaBeamWave
 * WHAT IT DOES: Draws the wave that shoots out of the muzzle when the beam fires.
 * HOW: Two models, turned the way the beam points. They get longer by 900 a frame and thinner by 300. They fade from frame 13 on and end at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawUltimaBeamWave(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&ultima_beam_wave_turn, &world);
    MulMatrix0(&ultima_beam_aim_matrix, &world, &world);
    scale.vx = scale.vz = 0x4000 - task->frame * 300;
    scale.vy = task->frame * 900;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    ultima_beam_wave_request.fade = 0x1000 - ultima_beam_wave_brightness * 256;
    ultima_beam_wave_request.model = ultima_beam_wave_model_1;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_wave_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    ultima_beam_wave_request.model = ultima_beam_wave_model_2;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_wave_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        if (task->frame > 12) {
            ultima_beam_wave_brightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B13E8 RunUltimaBeamBall
 * WHAT IT DOES: Moves and draws the ball of the beam and tears up the ground on its way.
 * HOW: Three models and a light that flickers. In every frame it sets a mark at a random point round it, every other frame it leaves a ring
 *      behind. As long as it is over the ground it throws up a piece each frame and a rock every third. Fades from frame 13 on and ends at 20.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on; the aim matrix has the ball's place.
 */
void RunUltimaBeamBall(void)
{
    MATRIX world;
    MATRIX screen;
    SVECTOR mark;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&ultima_beam_ball_turn, &world);
    MulMatrix0(&ultima_beam_aim_matrix, &world, &world);
    ScaleMatrix(&world, &ultima_beam_ball_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    ultima_beam_ball_request.fade = ultima_beam_ball_brightness << 4;
    ultima_beam_ball_request.model = ultima_beam_ball_model_1;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_ball_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    ultima_beam_ball_request.model = ultima_beam_ball_model_2;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_ball_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    ultima_beam_ball_request.model = ultima_beam_ball_model_3;
    ultima_beam_packet_pointer = DrawEffectModel(&ultima_beam_ball_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    PlaceScaledBillboard(&task->place, 0x4000, 0);
    ultima_beam_ball_light_request.colour.r = ultima_beam_ball_light_request.colour.g = ultima_beam_ball_light_request.colour.b = ultima_beam_ball_brightness * 20;
    ultima_beam_ball_light_request.frame = task->frame % 2;
    ultima_beam_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ultima_beam_ball_light_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        ultima_beam_aim_matrix.t[0] = task->place.vx;
        ultima_beam_aim_matrix.t[1] = task->place.vy;
        ultima_beam_aim_matrix.t[2] = task->place.vz;
        SetRotMatrix(&ultima_beam_aim_matrix);
        SetTransMatrix(&ultima_beam_aim_matrix);
        ultima_beam_random_angle = rand() % 0x1000;
        mark.vx = rcos(ultima_beam_random_angle) * 1200 >> 12;
        mark.vy = rsin(ultima_beam_random_angle) * 1200 >> 12;
        mark.vz = 0;
        RotTransSV(&mark, &mark, &flag);
        StartHitMarkAt(&mark, 68, 0);
        if (!(task->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamTrailRing)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->place.vy < 0) {
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamFragment)];
            piece->place.vx = task->place.vx;
            piece->place.vz = task->place.vz;
            piece->place.vy = 0;
            ultima_beam_random_angle = rand() % 0x1000;
            piece->step.vx = rcos(ultima_beam_random_angle) * 120 >> 12;
            piece->step.vz = rsin(ultima_beam_random_angle) * 120 >> 12;
            piece->step.vy = -rand() % 300 - 50;
            piece->stepC = rand() % 7;
            if (!(task->frame % 3)) {
                piece = &effect_tasks[StartEffectTask(DrawUltimaBeamRock)];
                piece->place.vx = task->place.vx + rand() % 4000 - 2000;
                piece->place.vz = task->place.vz + rand() % 4000 - 2000;
                piece->place.vy = 0;
                piece->stepC = rand() % 4;
            }
        }
        if (task->frame > 12) {
            ultima_beam_ball_brightness--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B19C4 DrawUltimaBeamSpark
 * WHAT IT DOES: Draws one spark that is drawn into the muzzle and moves it on.
 * HOW: The way of the task is its place as seen from the muzzle. It comes in from the side by a quarter of the rest in each frame and falls back
 *      by 200 along the beam. Ends at 10.
 * Entry: nothing; the running task holds the muzzle's place, and the spark's own in step. Exit: the packet pointer moves on; the aim matrix has
 *        the muzzle's place.
 */
void DrawUltimaBeamSpark(void)
{
    SVECTOR place;
    s32 flag;
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    ultima_beam_aim_matrix.t[0] = spark->place.vx;
    ultima_beam_aim_matrix.t[1] = spark->place.vy;
    ultima_beam_aim_matrix.t[2] = spark->place.vz;
    SetRotMatrix(&ultima_beam_aim_matrix);
    SetTransMatrix(&ultima_beam_aim_matrix);
    RotTransSV(&spark->step, &place, &flag);
    PlaceScaledBillboard(&place, 0x2000, 0);
    ultima_beam_spark_request.frame = spark->frame % 2;
    ultima_beam_packet_pointer = DrawEffectSpriteFrame(&ultima_beam_spark_request, battle_frame->depths, 12, ultima_beam_packet_pointer);
    if (!battle_paused) {
        spark->step.vx += -spark->step.vx / 4;
        spark->step.vy += -spark->step.vy / 4;
        spark->step.vz -= 200;
        spark->frame++;
        if (spark->frame == 10) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B1B3C RunUltimaBeam
 * WHAT IT DOES: Runs Ultima Beam frame by frame.
 * HOW: Frame 0 starts three lights at the muzzle, and each of the first 16 frames four sparks that fly into it. Frame 20 fires: wave, ball and a
 *      glow over the screen; from then on the camera jumps up and down. In frames 37 to 43 an explosion a frame flies off in a random direction
 *      at every target. Frame 40 tells the battle of the hits. The stage gets light from frame 54 on; the task ends at 70.
 * Entry: nothing; the running task holds place and step of the ball. Exit: nothing.
 */
void RunUltimaBeam(void)
{
    SVECTOR speed;
    SVECTOR turn;
    MATRIX direction;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamMuzzleFlash)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamMuzzleLight)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamMuzzleGlow)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            PlayBattleSoundAtActor(395, task->otherActor, 64);
        }
        if (task->frame < 16) {
            for (i = 0; i < SPARKS_A_FRAME; i++) {
                piece = &effect_tasks[StartEffectTask(DrawUltimaBeamSpark)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                angle = rand() % 0x1000;
                piece->step.vx = rcos(angle) * SPARK_SPEED >> 12;
                piece->step.vy = rsin(angle) * SPARK_SPEED >> 12;
                piece->step.vz = SPARK_SPEED;
            }
        }
        if (task->frame == FIRE_FRAME) {
            piece = &effect_tasks[StartEffectTask(DrawUltimaBeamWave)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece = &effect_tasks[StartEffectTask(RunUltimaBeamBall)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->step.vx = task->step.vx;
            piece->step.vy = task->step.vy;
            piece->step.vz = task->step.vz;
            PlayBattleSoundAtActor(374, task->otherActor, 64);
        }
        if (task->frame == FIRE_FRAME) {
            StartEffectTask(RunUltimaBeamScreenFlash);
        }
        if (task->frame == 54) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame > 36 && task->frame < 44) {
            for (i = 0; i < ACTORS; i++) {
                if (ultima_beam_targets & 1 << i) {
                    piece = &drawTasks[StartDrawTask(DrawUltimaBeamExplosion)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    speed.vy = EXPLOSION_SPEED;
                    speed.vx = speed.vz = 0;
                    turn.vx = rand() % 0x1000;
                    turn.vz = rand() % 0x1000;
                    turn.vy = 0;
                    RotMatrixYXZ(&turn, &direction);
                    direction.t[0] = direction.t[1] = direction.t[2] = 0;
                    SetRotMatrix(&direction);
                    SetTransMatrix(&direction);
                    RotTransSV(&speed, &piece->step, &flag);
                }
            }
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (ultima_beam_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame > FIRE_FRAME) {
            camera_target.vy += 16 - task->frame % 2 * 32;
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_cho_kyu 801B2028 AimUltimaBeam
 * WHAT IT DOES: Starts Ultima Beam.
 * HOW: Aims from the attacker's muzzle at the middle of the targets: the way there gives the matrix the models are turned with and the ball's
 *      step of 600 a frame. Loads the textures and lets the stage get dark.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void AimUltimaBeam(s32 targets, s32 attacker)
{
    VECTOR unit;
    SVECTOR way;
    MovingEffectTask *task;

    StartEffectTask(UltimaBeamPacketBufferTask);
    ultima_beam_targets = targets;
    task = &effect_tasks[StartEffectTask(RunUltimaBeam)];
    GetActorBonePosition(attacker, MUZZLE_PART(attacker), &task->place);
    GetTargetsAimCentre(targets, &ultima_beam_target_center);
    unit.vx = way.vx = ultima_beam_target_center.vx - task->place.vx;
    unit.vy = way.vy = ultima_beam_target_center.vy - task->place.vy;
    unit.vz = way.vz = ultima_beam_target_center.vz - task->place.vz;
    BuildDirectionMatrix(&way, &ultima_beam_aim_matrix);
    VectorNormal(&unit, &unit);
    task->step.vx = unit.vx * BALL_SPEED >> 12;
    task->step.vy = unit.vy * BALL_SPEED >> 12;
    task->step.vz = unit.vz * BALL_SPEED >> 12;
    task->otherActor = attacker;
    EffectTexturesLoad(ultima_beam_textures, 0, 0, 0);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
}
