/* The ray that turns its target to stone: four beams twist from the attacker to the target, dust and glimmer hide it, and a block of stone grows
 * round it and falls apart. */
#include "../m_raise/spell_calls.h"

#define RAYS 4
#define RAY_FRAMES 32
#define RAY_MODEL_LENGTH 0xAF0          /* how long a beam is at the size 0x1500 */
#define PIECES 128
#define SMOKES 24
#define STONE_BREAKS 30
#define STONE_END 45
#define FRAME_GLIMMER_FIRST 45
#define FRAME_GLIMMER_END 57
#define FRAME_STONE 55
#define FRAME_HIT 85
#define FRAME_END 100

extern u8 petrify_ray_textures[];
extern s32 petrify_ray_model_odd[];
extern s32 petrify_ray_model_even[];
extern s32 petrify_dust_frames;
extern SpriteFrameRequest petrify_glimmer_request;
extern LongAnimation *petrify_glimmer_animations[];
extern SpriteFrameRequest petrify_dust_request;
extern SpriteFrameRequest petrify_smoke_request;
extern SVECTOR petrify_stone_turn;
extern VECTOR petrify_stone_scale;
extern ModelDrawRequest petrify_stone_request;
extern s32 *petrify_stone_models[];
extern s16 petrify_ray_level;
extern ModelDrawRequest petrify_ray_request;
extern SVECTOR petrify_ray_way;
extern MATRIX petrify_ray_space;
extern void *petrify_ray_packet_pointer;
extern SVECTOR petrify_piece_places[];
extern SVECTOR petrify_piece_ways[];

extern s32 ratan2(s32 y, s32 x);
extern MATRIX *RotMatrixX(s32 angle, MATRIX *m);
extern void *DrawPetrifyStonePieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *places, MATRIX *view, MATRIX *own);
extern void PetrifyRayPacketBufferTask(void);
extern void DrawPetrifyRayHit(void);
extern void DrawPetrifyLight(void);
extern void MovePetrifyPieces(void);

/*
 * @routine m_sekika 801B12E8 DrawPetrifyGlimmer
 * WHAT IT DOES: Draws one glimmer near the target.
 * HOW: One of three animations. It goes straight on and ends after its last picture.
 * Entry: nothing; the running task holds the place, the step and, in stepD, which animation. Exit: the packet pointer moves on.
 */
void DrawPetrifyGlimmer(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    petrify_glimmer_request.frame = task->frame;
    petrify_glimmer_request.animation = (SpriteAnimation *)petrify_glimmer_animations[task->stepD];
    DRAW_SPRITE(&petrify_glimmer_request, petrify_ray_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == petrify_glimmer_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B1408 DrawPetrifyDust
 * WHAT IT DOES: Draws one puff of the dust that circles the target.
 * HOW: It goes round the task's place and rises by 50 in each frame. It ends after its last picture.
 * Entry: nothing; the running task holds the place, the angle in stepC and the distance in valueD. Exit: the packet pointer moves on.
 */
void DrawPetrifyDust(void)
{
    SVECTOR place;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    place.vx = task->place.vx + (rcos(task->stepC) * task->valueD >> 12);
    place.vz = task->place.vz + (rsin(task->stepC) * task->valueD >> 12);
    place.vy = task->place.vy;
    PlaceScaledBillboard(&place, 0x2000, 0);
    petrify_dust_request.frame = task->frame;
    DRAW_SPRITE(&petrify_dust_request, petrify_ray_packet_pointer);
    if (!battle_paused) {
        task->place.vy -= 50;
        task->stepC += 0x100;
        task->frame++;
        if (task->frame == petrify_dust_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B1538 DrawPetrifySmoke
 * WHAT IT DOES: Draws one puff of the smoke that comes out of the breaking stone.
 * HOW: It flies on and falls faster and faster. It ends after its last picture.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawPetrifySmoke(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    petrify_smoke_request.frame = task->frame;
    DRAW_SPRITE(&petrify_smoke_request, petrify_ray_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 20;
        task->frame++;
        if (task->frame == petrify_dust_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B17A4 RunPetrifyDust
 * WHAT IT DOES: Leaves dust round the target from its top to its feet.
 * HOW: Goes down by 190 in each of 15 frames and starts three puffs at random angles. The circle is narrow at both ends and wide between.
 * Entry: nothing; the running task holds the place. Exit: nothing.
 */
void RunPetrifyDust(void)
{
    MovingEffectTask *task;
    MovingEffectTask *dust;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vy += 190;
        for (i = 0; i < 3; i++) {
            dust = &effect_tasks[StartEffectTask(DrawPetrifyDust)];
            dust->place.vx = task->place.vx;
            dust->place.vy = task->place.vy;
            dust->place.vz = task->place.vz;
            dust->stepC = rand() % 0x1000;
            dust->valueD = (rsin(task->frame * 128) * 800 + 400) >> 12;
        }
        task->frame++;
        if (task->frame == 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B18D0 ResetPetrifyPieces
 * WHAT IT DOES: Gets the pieces of the stone ready.
 * HOW: All stand where the model has them. Each gets a random way out, up to 179 to the side and 100 to 199 upwards.
 * Entry: nothing. Exit: the pieces' places and ways in the globals.
 */
void ResetPetrifyPieces(void)
{
    s16 i;
    s16 speed;
    s16 angle;

    for (i = 0; i < PIECES; i++) {
        speed = rand() % 180;
        angle = rand() % 0x1000;
        petrify_piece_places[i].vx = petrify_piece_places[i].vy = petrify_piece_places[i].vz = 0;
        petrify_piece_ways[i].vx = rcos(angle) * speed >> 12;
        petrify_piece_ways[i].vz = rsin(angle) * speed >> 12;
        petrify_piece_ways[i].vy = -rand() % 100 - 100;
    }
}

/*
 * @routine m_sekika 801B1B98 DrawPetrifyStone
 * WHAT IT DOES: Draws the stone round the target and lets it break.
 * HOW: For 30 frames the stone grows through eight models. Then its triangles fly apart one by one, all turning about x and getting darker, and 24
 *      puffs of smoke start. It ends after 45 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawPetrifyStone(void)
{
    MATRIX matrix;
    MATRIX turned;
    MovingEffectTask *task;
    MovingEffectTask *smoke;
    s16 i;
    s16 speed;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&petrify_stone_turn, &matrix);
    ScaleMatrix(&matrix, &petrify_stone_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    if (task->frame < STONE_BREAKS) {
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        petrify_stone_request.model = petrify_stone_models[task->frame < 16 ? task->frame >> 1 : 7];
        DRAW_MODEL(&petrify_stone_request, petrify_ray_packet_pointer);
    } else {
        petrify_stone_request.fade = 128 - (task->frame - STONE_BREAKS) * 8;
        RotMatrixYXZ(&petrify_stone_turn, &turned);
        RotMatrixX((task->frame - STONE_BREAKS) * 256, &turned);
        petrify_ray_packet_pointer = DrawPetrifyStonePieces(&petrify_stone_request, battle_frame->depths, 12, petrify_ray_packet_pointer, petrify_piece_places, &matrix, &turned);
    }
    if (!battle_paused) {
        if (task->frame == STONE_BREAKS) {
            for (i = 0; i < SMOKES; i++) {
                smoke = &effect_tasks[StartEffectTask(DrawPetrifySmoke)];
                smoke->place.vx = task->place.vx;
                smoke->place.vy = task->place.vy;
                smoke->place.vz = task->place.vz;
                angle = rand() % 0x1000;
                speed = rand() % 400;
                smoke->step.vx = rcos(angle) * speed >> 12;
                smoke->step.vz = rsin(angle) * speed >> 12;
                smoke->step.vy = -rand() % 400;
            }
        }
        if (task->frame >= STONE_BREAKS) {
            MovePetrifyPieces();
        }
        task->frame++;
        if (task->frame == STONE_END) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B1EE0 DrawPetrifyRay
 * WHAT IT DOES: Draws one of the four beams.
 * HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 have another model and leave a spark
 *      at their far end in every frame. All share one counter for the brightness: it rises for 8 frames and falls from frame 25 on.
 * Entry: nothing; the running task holds the place, the beam's size in valueC, the distance in valueD and its number in stepD. Exit: the packet
 *        pointer moves on. It is declared to return a number, but returns none.
 */
s32 DrawPetrifyRay(void)
{
    MATRIX matrix;
    MATRIX unused;              /* never used; the original keeps room for it */
    SVECTOR turn;
    SVECTOR sparkTurn;
    SVECTOR end;
    VECTOR scale;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s16 side;

    task = &effect_tasks[current_effect_task];
    side = (task->stepD >> 1) * 2 - 1;
    sparkTurn.vx = turn.vx = rsin(task->frame << 8) / 40 * side;
    sparkTurn.vy = turn.vy = (rsin(task->frame << 7) >> 5) * side;
    sparkTurn.vz = turn.vz = 0;
    turn.vx -= 0x400;
    RotMatrixYXZ(&turn, &matrix);
    MulMatrix0(&petrify_ray_space, &matrix, &matrix);
    scale.vy = task->valueC;
    scale.vx = scale.vz = 0x3000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    petrify_ray_request.model = !(task->stepD & 1) ? petrify_ray_model_even : petrify_ray_model_odd;
    petrify_ray_request.fade = !(task->stepD & 1) ? 0x1000 - petrify_ray_level * 32 : 0x1000 - petrify_ray_level * 24;
    DRAW_MODEL(&petrify_ray_request, petrify_ray_packet_pointer);
    if (!battle_paused) {
        if (!(task->stepD & 1)) {
            spark = &effect_tasks[StartEffectTask(DrawPetrifyRayHit)];
            spark->place.vx = task->place.vx;
            spark->place.vy = task->place.vy;
            spark->place.vz = task->place.vz;
            end.vx = 0;
            end.vy = 0;
            end.vz = task->valueD;
            RotMatrixYXZ(&sparkTurn, &matrix);
            MulMatrix0(&petrify_ray_space, &matrix, &matrix);
            matrix.t[0] = spark->place.vx;
            matrix.t[1] = spark->place.vy;
            matrix.t[2] = spark->place.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&end, &spark->place, &flag);
            spark->step.vx = 0;
            spark->step.vy = task->step.vy;
            spark->step.vz = 0;
            spark->stepD = 0;
        }
        if (task->frame < 8) {
            petrify_ray_level++;
        }
        if (task->frame >= 25) {
            petrify_ray_level--;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_sekika 801B2240 RunPetrifyRayEffect
 * WHAT IT DOES: Runs the ray at one target frame by frame.
 * HOW: Frame 0 starts the four beams. In frame 45 the wave of light starts, and until 56 one glimmer a frame at a random place near the target, which
 *      flies away level. Frame 55 starts the stone and the dust above it, 85 lets the target react, 100 brings the stage's light back and ends it.
 * Entry: nothing; the running task holds the place of the ray, the target's place in step and the target. Exit: nothing.
 */
void RunPetrifyRayEffect(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 distance;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            petrify_ray_way.vx = task->step.vx - task->place.vx;
            petrify_ray_way.vy = task->step.vy - task->place.vy;
            petrify_ray_way.vz = task->step.vz - task->place.vz;
            distance = SquareRoot0(petrify_ray_way.vx * petrify_ray_way.vx + petrify_ray_way.vy * petrify_ray_way.vy + petrify_ray_way.vz * petrify_ray_way.vz);
            for (i = 0; i < RAYS; i++) {
                made = &effect_tasks[StartEffectTask((void (*)(void))DrawPetrifyRay)];
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                made->step.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
                made->valueC = distance * 0x1500 / RAY_MODEL_LENGTH;
                made->stepD = i;
                made->valueD = distance;
            }
        }
        if (task->frame == FRAME_GLIMMER_FIRST) {
            made = &effect_tasks[StartEffectTask(DrawPetrifyLight)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
            PlayBattleSoundAtActor(392, task->target, 0);
        }
        if (task->frame >= FRAME_GLIMMER_FIRST && task->frame < FRAME_GLIMMER_END) {
            made = &effect_tasks[StartEffectTask(DrawPetrifyGlimmer)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
            made->place.vx += rand() % 1200 - 600;
            made->place.vy += rand() % 1200 - 600;
            made->place.vz += rand() % 1200 - 600;
            made->stepD = rand() % 3;
            made->valueC = rand() % 3 * 0x800 + 0x1000;
            angle = rand() % 0x1000;
            way.vx = rcos(angle) * 60 >> 12;
            way.vy = rsin(angle) * 60 >> 12;
            way.vz = 0;
            turn.vx = turn.vz = 0;
            turn.vy = rand() % 0x1000;
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&way, &made->step, &flag);
        }
        if (task->frame == FRAME_STONE) {
            made = &effect_tasks[StartEffectTask(DrawPetrifyStone)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
            made = &effect_tasks[StartEffectTask(RunPetrifyDust)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
            made->place.vy -= 1400;
            PlayBattleSoundAtActor(316, task->target, 0);
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(393, task->target, 0);
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_sekika 801B27FC StartPetrifyRayOnTarget
 * WHAT IT DOES: Starts the ray at one target.
 * HOW: Notes the places of the attacker's part the ray comes from and of the target's middle, makes the matrix that points from one to the
 *      other, and plays the ray's sound.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartPetrifyRayOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunPetrifyRayEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    way.vx = task->step.vx - task->place.vx;
    way.vy = task->step.vy - task->place.vy;
    way.vz = task->step.vz - task->place.vz;
    BuildDirectionMatrix(&way, &petrify_ray_space);
    PlayBattleSoundAtActor(98, attacker, 0);
}

/*
 * @routine m_sekika 801B2914 StartPetrifyRayOnTargets
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The buffer for drawing commands, the textures, the ray at each target 4 frames after the last, a dark stage, a sound and the
 *      pieces of the stone.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartPetrifyRayOnTargets(s32 targets, s32 attacker)
{
    SVECTOR unused;             /* never used; the original keeps room for it */

    StartEffectTask(PetrifyRayPacketBufferTask);
    EffectTexturesLoad(petrify_ray_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartPetrifyRayOnTarget);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
    ResetPetrifyPieces();
}
