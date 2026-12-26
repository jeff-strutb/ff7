/* The tail laser of the Guard Scorpion: four turning beams from its tail to the targets, with smoke where they end. */
#include "../effect_more.h"

#define BEAMS 4
#define BEAM_MODEL_LENGTH 0xAF0         /* how long a beam is at the size 0x1500 */
#define HIT_FRAME 32
#define LAST_FRAME 40

/* The number of the part an actor shoots from. */
#define SHOOTING_PART(actor) (battleModels[actor].unk02C[8])

extern s16 actionTargets;
extern u8 scorpion_textures[];
extern s32 scorpion_wide_beam_model[];
extern s32 scorpion_thin_beam_model[];
extern s16 scorpion_beam_brightness;
extern ModelDrawRequest scorpion_beam_request;
extern SVECTOR scorpion_beam_way;
extern MATRIX scorpion_beam_space;
extern s16 scorpion_targets;
extern void *scorpion_packet_pointer;

extern MATRIX *MulMatrix(MATRIX *a, MATRIX *b);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 ratan2(s32 y, s32 x);
extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void GetTargetsAimCentre(s32 targets, SVECTOR *center);
extern void ScorpionLaserPacketBufferTask(void);
extern void DrawScorpionLaserHit(void);

/*
 * @routine m_scope 801B04D0 SetScorpionBillboardMatrix
 * WHAT IT DOES: Sets the view for something flat that faces the camera, turned and with a size. Nothing known reaches it.
 * HOW: Multiplies the size, the camera's matrix and the turn into one matrix. The camera's own place, set first, is replaced by 0 at
 *      the end. The first argument and 16 bytes of the stack are never used.
 * Entry: a number that is not used, the turn, the size with 0x1000 as 1. Exit: the matrix is loaded.
 */
void SetScorpionBillboardMatrix(s32 unused, SVECTOR *turn, s16 size)
{
    MATRIX matrix;
    MATRIX result = { { { 0 } } };
    VECTOR unusedPlace;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    result.m[0][0] = result.m[1][1] = result.m[2][2] = size;
    MulMatrix(&result, &battle_camera_matrix);
    RotMatrixYXZ(turn, &matrix);
    MulMatrix(&result, &matrix);
    SetRotMatrix(&result);
    SetTransMatrix(&result);
}

/*
 * @routine m_scope 801B06D0 DrawScorpionLaserBeam
 * WHAT IT DOES: Shows one of the four beams for 32 frames, and lets smoke rise at its end.
 * HOW: The beams swing a little round the way to the targets, two to each side. The even ones are thinner, have another model and start
 *      a puff of smoke in every frame. All share one counter for the brightness: it grows for 8 frames and falls again from frame 25.
 * Entry: nothing; the running task holds the place, the size and number of the beam and the distance. Exit: the packet pointer moves
 *        on. It is declared to return a number and returns none.
 */
s32 DrawScorpionLaserBeam(void)
{
    MATRIX matrix;
    MATRIX unused;
    SVECTOR turn;
    SVECTOR smokeTurn;
    SVECTOR end;
    VECTOR scale;
    s32 flag;
    ShownEffectTask *task;
    ShownEffectTask *smoke;
    s16 side;

    task = RUNNING_TASK;
    side = (task->stepC >> 1) * 2 - 1;
    turn.vx = rsin(task->frame * 256) / 40 * side;
    smokeTurn.vx = turn.vx;
    turn.vy = (rsin(task->frame * 128) >> 4) * side;
    smokeTurn.vy = turn.vy;
    turn.vz = 0;
    smokeTurn.vz = turn.vz;
    turn.vx -= 0x400;
    RotMatrixYXZ(&turn, &matrix);
    MulMatrix0(&scorpion_beam_space, &matrix, &matrix);
    scale.vy = task->valueC;
    scale.vx = scale.vz = !(task->stepC & 1) ? 0x3000 : 0x4000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    scorpion_beam_request.model = !(task->stepC & 1) ? scorpion_thin_beam_model : scorpion_wide_beam_model;
    scorpion_beam_request.fade = !(task->stepC & 1) ? 0x1000 - scorpion_beam_brightness * 32 : 0x1000 - scorpion_beam_brightness * 24;
    scorpion_packet_pointer = DrawEffectModel(&scorpion_beam_request, battle_frame->depths, 12, scorpion_packet_pointer);
    if (!battle_paused) {
        if (!(task->stepC & 1)) {
            smoke = START_TASK(DrawScorpionLaserHit);
            smoke->place.vx = task->place.vx;
            smoke->place.vy = task->place.vy;
            smoke->place.vz = task->place.vz;
            end.vx = 0;
            end.vy = 0;
            end.vz = task->valueD;
            RotMatrixYXZ(&smokeTurn, &matrix);
            MulMatrix0(&scorpion_beam_space, &matrix, &matrix);
            matrix.t[0] = smoke->place.vx;
            matrix.t[1] = smoke->place.vy;
            matrix.t[2] = smoke->place.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&end, &smoke->place, &flag);
            smoke->stepX = 0;
            smoke->stepY = task->stepY;
            smoke->stepZ = 0;
            smoke->stepD = 0;
        }
        if (task->frame < 8) {
            scorpion_beam_brightness++;
        }
        if (task->frame > 24) {
            scorpion_beam_brightness--;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_scope 801B0A48 RunScorpionLaser
 * WHAT IT DOES: Leads the attack: starts the beams, lets the targets react and lights the stage again.
 * HOW: The beams get the distance to the targets and the size that fits it. The hits are shown at frame 32, and the task ends at frame
 *      40. 48 bytes of its stack are never used.
 * Entry: nothing; the running task holds the place the beams come from and the one they go to. Exit: nothing.
 */
void RunScorpionLaser(void)
{
    s32 unused[12];
    ShownEffectTask *task;
    ShownEffectTask *beam;
    s16 length;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            scorpion_beam_way.vx = task->stepX - task->place.vx;
            scorpion_beam_way.vy = task->stepY - task->place.vy;
            scorpion_beam_way.vz = task->stepZ - task->place.vz;
            length = SquareRoot0(scorpion_beam_way.vx * scorpion_beam_way.vx + scorpion_beam_way.vy * scorpion_beam_way.vy + scorpion_beam_way.vz * scorpion_beam_way.vz);
            for (i = 0; i < BEAMS; i++) {
                beam = START_TASK((void (*)(void))DrawScorpionLaserBeam);
                beam->place.vx = task->place.vx;
                beam->place.vy = task->place.vy;
                beam->place.vz = task->place.vz;
                beam->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
                beam->valueC = length * 0x1500 / BEAM_MODEL_LENGTH;
                beam->stepC = i;
                beam->valueD = length;
            }
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < 10; i++) {
                if (actionTargets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == LAST_FRAME) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_scope 801B0C94 StartScorpionLaserEffect
 * WHAT IT DOES: Starts the attack. Nothing in this program calls it.
 * HOW: Loads the textures, starts the task for the packets and the one that leads the attack, finds the way from the tail to the middle
 *      of the targets, and darkens the stage with a sound.
 * Entry: the targets, a bit for each; the attacker. Exit: nothing.
 */
void StartScorpionLaserEffect(s32 targets, s32 attacker)
{
    SVECTOR way;
    ShownEffectTask *task;

    EffectTexturesLoad(scorpion_textures, 0, 0, 0);
    StartEffectTask(ScorpionLaserPacketBufferTask);
    scorpion_targets = targets;
    task = START_TASK(RunScorpionLaser);
    GetActorBonePosition(attacker, SHOOTING_PART(attacker), &task->place);
    GetTargetsAimCentre((s16)targets, (SVECTOR *)&task->stepX);
    way.vx = task->stepX - task->place.vx;
    way.vy = task->stepY - task->place.vy;
    way.vz = task->stepZ - task->place.vz;
    BuildDirectionMatrix(&way, &scorpion_beam_space);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x400, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
}
