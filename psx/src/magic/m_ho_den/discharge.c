/* The enemy attack whose program is called ho_den, discharge: shells of light close in on the attacker's weapon, bolts flicker there, and a
 * beam with a bright tip shoots at the target. The stage is dark all the while. */
#include "../m_heatbu/special_effects.h"

#define FIRE 20                         /* the frame the beam leaves in */
#define FLIGHT_FRAMES 10
#define START_SOUND 456
#define HIT_SOUND 250
#define FULL_TURN 0x1000

extern s32 ho_den_tip_model_1[];
extern s32 ho_den_tip_model_2[];
extern s32 ho_den_tip_model_3[];
extern TintedSpriteRequest ho_den_glow_request;
extern ModelDrawRequest ho_den_shell_request;
extern s16 ho_den_beam_brightness;
extern VECTOR ho_den_beam_scale;
extern ModelDrawRequest ho_den_beam_request;
extern SVECTOR ho_den_beam_turn;
extern s32 *ho_den_beam_models[7];
extern s16 ho_den_tip_brightness;
extern VECTOR ho_den_tip_scale;
extern ModelDrawRequest ho_den_tip_request;
extern TintedSpriteRequest ho_den_tip_light_request;
extern SVECTOR ho_den_tip_turn;
extern VECTOR ho_den_bolt_scale;
extern ModelDrawRequest ho_den_bolt_request;
extern s32 *ho_den_bolt_models[4];
extern VECTOR ho_den_shell_scale;
extern SVECTOR ho_den_tip_place;
extern MATRIX ho_den_aim_matrix;
extern void *ho_den_packet_pointer;

extern void DrawHoDenSpark(void);

/*
 * @routine m_ho_den 801B0148 DrawHoDenGlow
 * WHAT IT DOES: Draws the light at the attacker's weapon.
 * HOW: The light grows for 36 frames and gets darker in the last eight. Two pictures of its sprite take turns.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHoDenGlow(void)
{
    ShownEffectTask *task;
    s16 light;

    task = RUNNING_TASK;
    light = task->frame < 28 ? 8 : 36 - task->frame;
    PlaceScaledBillboard(&task->place, task->frame * 200 + 0x2000, 0);
    ho_den_glow_request.frame = task->frame % 2;
    ho_den_glow_request.colour.r = ho_den_glow_request.colour.g = ho_den_glow_request.colour.b = light << 4;
    ho_den_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ho_den_glow_request, battle_frame->depths, 12, ho_den_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 36) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B027C DrawHoDenShell
 * WHAT IT DOES: Draws a shell of light that closes in on the weapon.
 * HOW: The same model is drawn twice, in two sizes that turn against each other. Both shrink to nothing in 20 frames.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHoDenShell(void)
{
    ShownEffectTask *task;
    MATRIX shell;
    MATRIX seen;
    SVECTOR turn;

    task = RUNNING_TASK;
    turn.vx = task->frame << 6;
    turn.vy = task->frame << 7;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &shell);
    ho_den_shell_scale.vx = ho_den_shell_scale.vy = ho_den_shell_scale.vz = 0x2000 - task->frame * 409;
    ScaleMatrix(&shell, &ho_den_shell_scale);
    shell.t[0] = task->place.vx;
    shell.t[1] = task->place.vy;
    shell.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &shell, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    ho_den_shell_request.fade = task->frame * 6;
    ho_den_packet_pointer = DrawEffectModel(&ho_den_shell_request, battle_frame->depths, 12, ho_den_packet_pointer);
    turn.vx = task->frame << 6;
    turn.vy = -task->frame << 7;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &shell);
    ho_den_shell_scale.vx = ho_den_shell_scale.vy = ho_den_shell_scale.vz = 0x1800 - task->frame * 307;
    ScaleMatrix(&shell, &ho_den_shell_scale);
    shell.t[0] = task->place.vx;
    shell.t[1] = task->place.vy;
    shell.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &shell, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    ho_den_packet_pointer = DrawEffectModel(&ho_den_shell_request, battle_frame->depths, 12, ho_den_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B04E4 DrawHoDenBeam
 * WHAT IT DOES: Draws the beam.
 * HOW: The beam gets longer with each frame until it reaches the target, and goes on beyond him. Seven models take turns. Its light goes
 *      down from frame 9 on, and the task ends at 16.
 * Entry: nothing; the running task has the place the beam leaves from, and its full length in valueD. Exit: nothing.
 */
void DrawHoDenBeam(void)
{
    ShownEffectTask *task;
    MATRIX beam;
    MATRIX seen;

    task = RUNNING_TASK;
    RotMatrixYXZ(&ho_den_beam_turn, &beam);
    MulMatrix0(&ho_den_aim_matrix, &beam, &beam);
    ho_den_beam_scale.vy = task->valueD * task->frame / FLIGHT_FRAMES;
    ScaleMatrix(&beam, &ho_den_beam_scale);
    beam.t[0] = task->place.vx;
    beam.t[1] = task->place.vy;
    beam.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &beam, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    ho_den_beam_request.fade = ho_den_beam_brightness << 4;
    ho_den_beam_request.model = ho_den_beam_models[task->frame % 7];
    ho_den_packet_pointer = DrawEffectModel(&ho_den_beam_request, battle_frame->depths, 12, ho_den_packet_pointer);
    if (!battle_paused) {
        if (task->frame > 8) {
            ho_den_beam_brightness--;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B06C4 DrawHoDenTip
 * WHAT IT DOES: Draws the tip of the beam.
 * HOW: Works out where the tip is, and draws three models of a ball and a light there. The light goes down from frame 9 on, and the task ends
 *      at 16.
 * Entry: nothing; the running task has the place the beam leaves from, and the way to the target in valueD. Exit: nothing.
 */
void DrawHoDenTip(void)
{
    ShownEffectTask *task;
    MATRIX ball;
    MATRIX seen;
    s32 flag;

    task = RUNNING_TASK;
    ho_den_tip_place.vx = 0;
    ho_den_tip_place.vy = 0;
    ho_den_tip_place.vz = task->valueD * task->frame / FLIGHT_FRAMES;
    ho_den_aim_matrix.t[0] = task->place.vx;
    ho_den_aim_matrix.t[1] = task->place.vy;
    ho_den_aim_matrix.t[2] = task->place.vz;
    SetRotMatrix(&ho_den_aim_matrix);
    SetTransMatrix(&ho_den_aim_matrix);
    RotTransSV(&ho_den_tip_place, &ho_den_tip_place, &flag);
    RotMatrixYXZ(&ho_den_tip_turn, &ball);
    MulMatrix0(&ho_den_aim_matrix, &ball, &ball);
    ScaleMatrix(&ball, &ho_den_tip_scale);
    ball.t[0] = ho_den_tip_place.vx;
    ball.t[1] = ho_den_tip_place.vy;
    ball.t[2] = ho_den_tip_place.vz;
    CompMatrix(&battle_camera_matrix, &ball, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    ho_den_tip_request.fade = ho_den_tip_brightness << 4;
    ho_den_tip_request.model = ho_den_tip_model_1;
    ho_den_packet_pointer = DrawEffectModel(&ho_den_tip_request, battle_frame->depths, 12, ho_den_packet_pointer);
    ho_den_tip_request.model = ho_den_tip_model_2;
    ho_den_packet_pointer = DrawEffectModel(&ho_den_tip_request, battle_frame->depths, 12, ho_den_packet_pointer);
    ho_den_tip_request.model = ho_den_tip_model_3;
    ho_den_packet_pointer = DrawEffectModel(&ho_den_tip_request, battle_frame->depths, 12, ho_den_packet_pointer);
    PlaceScaledBillboard(&ho_den_tip_place, 0x3000, 0);
    ho_den_tip_light_request.colour.r = ho_den_tip_light_request.colour.g = ho_den_tip_light_request.colour.b = ho_den_tip_brightness * 20;
    ho_den_tip_light_request.frame = task->frame % 2;
    ho_den_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&ho_den_tip_light_request, battle_frame->depths, 12, ho_den_packet_pointer);
    if (!battle_paused) {
        if (task->frame > 8) {
            ho_den_tip_brightness--;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B09CC DrawHoDenBolt
 * WHAT IT DOES: Draws one bolt at the weapon.
 * HOW: The bolt is one of four models and shows for four frames.
 * Entry: nothing; the running task has the place, the turn where others have their step, and which model in stepC. Exit: nothing.
 */
void DrawHoDenBolt(void)
{
    ShownEffectTask *task;
    MATRIX bolt;
    MATRIX seen;

    task = RUNNING_TASK;
    RotMatrix((SVECTOR *)&task->stepX, &bolt);
    MulMatrix0(&ho_den_aim_matrix, &bolt, &bolt);
    ScaleMatrix(&bolt, &ho_den_bolt_scale);
    bolt.t[0] = task->place.vx;
    bolt.t[1] = task->place.vy;
    bolt.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &bolt, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    ho_den_bolt_request.fade = 128 - task->frame * 32;
    ho_den_bolt_request.model = ho_den_bolt_models[task->stepC];
    ho_den_packet_pointer = DrawEffectModel(&ho_den_bolt_request, battle_frame->depths, 12, ho_den_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 4) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B0B10 RunHoDen
 * WHAT IT DOES: Runs the attack on one target frame by frame.
 * HOW: Frame 0 starts the light, frames 0, 4 and 8 a shell each, frames 20 to 27 a bolt each, and frame 20 the beam and its tip. Explosions
 *      open at random places round the target in frames 28 to 42, two a frame. Frame 35 tells the battle of the hit. The task ends at 45
 *      and the stage gets light again.
 * Entry: nothing; the running task has the weapon's place, the target's middle where others have their step, and the target in valueE.
 * Exit: nothing.
 */
void RunHoDen(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    SVECTOR way;
    VECTOR unused;
    s16 distance;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = START_TASK(DrawHoDenGlow);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame < 12 && task->frame % 4 == 0) {
            piece = START_TASK(DrawHoDenShell);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame >= FIRE && task->frame < 28) {
            piece = START_TASK(DrawHoDenBolt);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->stepC = rand() % 4;
            piece->stepX = -0x400;
            piece->stepZ = 0;
            piece->stepY = rand() % FULL_TURN;
        }
        if (task->frame == FIRE) {
            piece = START_TASK(DrawHoDenBeam);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = task->stepX - piece->place.vx;
            way.vy = task->stepY - piece->place.vy;
            way.vz = task->stepZ - piece->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            piece->valueD = distance * 0x1200 / 3000;
            piece->stepD = 0;
            piece = START_TASK(DrawHoDenTip);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueD = distance;
            piece->stepD = 0;
        }
        if (task->frame > 27 && task->frame < 43) {
            for (i = 0; i < 2; i++) {
                piece = START_TASK(DrawHoDenSpark);
                piece->place.vx = task->stepX + rand() % 1200 - 600;
                piece->place.vy = task->stepY + rand() % 1200 - 600;
                piece->place.vz = task->stepZ + rand() % 1200 - 600;
            }
        }
        if (task->frame == 35) {
            ShowTargetHit(task->valueE);
            PlayBattleSoundAtActor(HIT_SOUND, task->valueE, SOUND_IN_THE_MIDDLE);
        }
        task->frame++;
        if (task->frame == 45) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_ho_den 801B0F70 StartHoDenOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: Finds the attacker's body part 9 and the target's middle, works out the turn from one to the other, and lets the stage go dark.
 * Entry: target: the actor that is hit. attacker: the actor who attacks. Exit: nothing.
 */
void StartHoDenOnTarget(s32 target, s32 attacker)
{
    ShownEffectTask *task;
    SVECTOR way;

    task = START_TASK(RunHoDen);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, (SVECTOR *)&task->stepX);
    way.vx = task->stepX - task->place.vx;
    way.vy = task->stepY - task->place.vy;
    way.vz = task->stepZ - task->place.vz;
    BuildDirectionMatrix(&way, &ho_den_aim_matrix);
    task->valueE = target;
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(STAGE_DARK, 20);
    PlayBattleSoundAtActor(START_SOUND, attacker, SOUND_IN_THE_MIDDLE);
}
