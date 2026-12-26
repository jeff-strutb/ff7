/* The enemy attack that searches its target with four beams: they twist from the attacker to the target, and lights shine where two of them end. */
#include "../m_raise/spell_calls.h"

#define BEAMS 4
#define BEAM_FRAMES 32
#define BEAM_MODEL_LENGTH 0xAF0         /* how long a beam is at the size 0x1500 */
#define FRAME_HIT 16
#define FRAME_END 40

extern u8 search_beam_textures[];
extern s32 search_wide_beam_model[];
extern s32 search_thin_beam_model[];
extern s16 search_beam_brightness;
extern ModelDrawRequest search_beam_request;
extern SVECTOR search_beam_way;
extern MATRIX search_beam_space;
extern void *search_packet_pointer;

extern s32 ratan2(s32 y, s32 x);
extern void SearchBeamPacketBufferTask(void);
extern void DrawSearchBeamSpark(void);

/*
 * @routine m_search 801B022C DrawSearchBeam
 * WHAT IT DOES: Draws one of the four beams.
 * HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 are thinner, have another model and
 *      leave a light at their far end in every frame. All share one counter for the brightness: it rises for 8 frames and falls from frame 25 on.
 * Entry: nothing; the running task holds the place, the beam's size in valueC, its number in stepC and the distance in valueE. Exit: the packet
 *        pointer moves on. It is declared to return a number, but returns none.
 */
s32 DrawSearchBeam(void)
{
    MATRIX matrix;
    MATRIX unused;              /* never used; the original keeps room for it */
    SVECTOR turn;
    SVECTOR lightTurn;
    SVECTOR end;
    VECTOR scale;
    s32 flag;
    ShownEffectTask *task;
    ShownEffectTask *light;
    s16 side;

    task = RUNNING_TASK;
    side = (task->stepC >> 1) * 2 - 1;
    lightTurn.vx = turn.vx = rsin(task->frame << 8) / 40 * side;
    lightTurn.vy = turn.vy = (rsin(task->frame << 7) >> 5) * side;
    lightTurn.vz = turn.vz = 0;
    turn.vx -= 0x400;
    RotMatrixYXZ(&turn, &matrix);
    MulMatrix0(&search_beam_space, &matrix, &matrix);
    scale.vy = task->valueC;
    scale.vx = scale.vz = !(task->stepC & 1) ? 0x1400 : 0x1E00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    search_beam_request.model = !(task->stepC & 1) ? search_thin_beam_model : search_wide_beam_model;
    search_beam_request.fade = !(task->stepC & 1) ? 0x1000 - search_beam_brightness * 32 : 0x1000 - search_beam_brightness * 24;
    DRAW_MODEL(&search_beam_request, search_packet_pointer);
    if (!battle_paused) {
        if (!(task->stepC & 1)) {
            light = START_TASK(DrawSearchBeamSpark);
            light->place.vx = task->place.vx;
            light->place.vy = task->place.vy;
            light->place.vz = task->place.vz;
            end.vx = 0;
            end.vy = 0;
            end.vz = task->valueE;
            RotMatrixYXZ(&lightTurn, &matrix);
            MulMatrix0(&search_beam_space, &matrix, &matrix);
            matrix.t[0] = light->place.vx;
            matrix.t[1] = light->place.vy;
            matrix.t[2] = light->place.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&end, &light->place, &flag);
            light->stepX = 0;
            light->stepY = task->stepY;
            light->stepZ = 0;
        }
        if (task->frame < 8) {
            search_beam_brightness++;
        }
        if (task->frame >= 25) {
            search_beam_brightness--;
        }
        task->frame++;
        if (task->frame == BEAM_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_search 801B05A0 RunSearchBeams
 * WHAT IT DOES: Runs the attack at one target frame by frame.
 * HOW: Frame 0 starts the four beams, with a size that fits the distance. Frame 16 lets the target react. Frame 40 brings the stage's light back and
 *      ends it. 48 bytes of its stack are never used.
 * Entry: nothing; the running task holds the place of the attacker, the target's place in stepX to stepZ and the target in valueD. Exit: nothing.
 */
void RunSearchBeams(void)
{
    s32 unused[12];
    ShownEffectTask *task;
    ShownEffectTask *beam;
    s16 distance;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 0) {
            search_beam_way.vx = task->stepX - task->place.vx;
            search_beam_way.vy = task->stepY - task->place.vy;
            search_beam_way.vz = task->stepZ - task->place.vz;
            distance = SquareRoot0(search_beam_way.vx * search_beam_way.vx + search_beam_way.vy * search_beam_way.vy + search_beam_way.vz * search_beam_way.vz);
            for (i = 0; i < BEAMS; i++) {
                beam = START_TASK((void (*)(void))DrawSearchBeam);
                beam->place.vx = task->place.vx;
                beam->place.vy = task->place.vy;
                beam->place.vz = task->place.vz;
                beam->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
                beam->valueC = distance * 0x1500 / BEAM_MODEL_LENGTH;
                beam->stepC = i;
                beam->valueE = distance;
            }
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(task->valueD);
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_search 801B07B0 StartSearchBeamOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: Notes the places of the attacker's part the beams come from and of the target's middle, and makes the matrix that points from one to
 *      the other.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartSearchBeamOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    ShownEffectTask *task;

    task = START_TASK(RunSearchBeams);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, (SVECTOR *)&task->stepX);
    way.vx = task->stepX - task->place.vx;
    way.vy = task->stepY - task->place.vy;
    way.vz = task->stepZ - task->place.vz;
    BuildDirectionMatrix(&way, &search_beam_space);
    task->valueD = target;
}

/*
 * @routine m_search 801B08B4 StartSearchBeamEffect
 * WHAT IT DOES: Starts the whole effect. Nothing in this program calls it.
 * HOW: The buffer for drawing commands, the textures, the beams at each target 4 frames after the last, a darker stage and the sound.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartSearchBeamEffect(s32 targets, s32 attacker)
{
    StartEffectTask(SearchBeamPacketBufferTask);
    EffectTexturesLoad(search_beam_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartSearchBeamOnTarget);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x400, 10);
    PlayBattleSoundAtActor(98, attacker, 64);
}
