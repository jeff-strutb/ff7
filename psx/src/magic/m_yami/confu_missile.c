/* Confu Missile, an attack of the Rocket Launcher: a missile drifts, changes its form, flies at the target and bursts. */
#include "../effect_more.h"

#define EXPLOSIONS 16
#define HIT_MARKS 3
#define DOTS 10
#define PUFFS 12
#define SOUND_IN_THE_MIDDLE 64

extern s32 confu_missile_jet_frames;
extern s32 confu_missile_explosion_frames;
extern SpriteFrameRequest confu_missile_explosion_request;
extern VECTOR confu_missile_scale;
extern ModelDrawRequest confu_missile_model_request;
extern SpriteFrameRequest confu_missile_jet_request;
extern SpriteFrameRequest confu_missile_smoke_request;
extern s32 *confu_missile_models[];
extern void *confu_missile_packet_pointer;

extern s32 ratan2(s32 y, s32 x);
extern void RotTransSV(SVECTOR *v, SVECTOR *result, s32 *flag);
extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);
extern void SetTile1(TILE_1 *tile);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void ChangeTexturePage(u32 *order, s32 texturePage);

extern void DrawConfuMissileHitMark(void);

/*
 * @routine m_yami 801B0144 DrawConfuMissileExplosion
 * WHAT IT DOES: Draws one explosion that flies off the target.
 * HOW: A sprite that faces the camera at four times its size, drawn only while it is in front of the camera. The change of the texture page is given
 *      what stands in the order list at that depth, not the entry's address. It moves by its speed and ends after its last picture. Nothing moves
 *      while the battle is paused.
 * Entry: nothing; the running task is the explosion. Exit: the packet pointer moves on.
 */
void DrawConfuMissileExplosion(void)
{
    MovingEffectTask *explosion;
    MATRIX *matrix;

    explosion = &effect_tasks[current_effect_task];
    matrix = PlaceScaledBillboard(&explosion->place, 0x4000, 0);
    confu_missile_explosion_request.frame = explosion->frame;
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], 32);
        confu_missile_packet_pointer = DrawEffectSpriteFrame(&confu_missile_explosion_request, battle_frame->depths, 12, confu_missile_packet_pointer);
    }
    if (!battle_paused) {
        explosion->place.vx += explosion->step.vx;
        explosion->place.vy += explosion->step.vy;
        explosion->place.vz += explosion->step.vz;
        explosion->frame++;
        if (explosion->frame == confu_missile_explosion_frames) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_yami 801B0264 RunFlyingConfuMissile
 * WHAT IT DOES: Moves and draws the missile with its jet, its smoke and its sparks.
 * HOW: For 20 frames it drifts at an eighth of its speed while it sinks, ever more slowly. From frame 10 on it takes a new form in each frame until
 *      the last of ten. Then it flies at full speed, 10 units a frame higher, and ends on frame 33. The jet is drawn 100 units behind it. In the
 *      fast flight twelve puffs of smoke stand in a row behind it, twice as far apart in every other frame. Ten dots a frame are strewn around the
 *      jet. Nothing moves while the battle is paused, and the dots are left out.
 * Entry: nothing; the running task is the missile, valueC is its turn and stepD how fast it sinks. Exit: the packet pointer moves on.
 */
void RunFlyingConfuMissile(void)
{
    MATRIX matrix;
    MATRIX viewMatrix;
    SVECTOR turn;
    SVECTOR jetPlace;
    SVECTOR place;
    SVECTOR puffStep;
    s32 flag;
    s32 cue;
    MovingEffectTask *missile;
    TILE_1 *dot;
    s32 depth;
    s16 form;
    s16 i;

    missile = &effect_tasks[current_effect_task];
    turn.vx = -0x400;
    turn.vy = -0x400;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    RotMatrixY(missile->valueC, &matrix);
    ScaleMatrix(&matrix, &confu_missile_scale);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    if (missile->frame < 10) {
        form = 0;
    } else if (missile->frame >= 19) {
        form = 9;
    } else {
        form = missile->frame - 10;
    }
    confu_missile_model_request.model = confu_missile_models[form];
    SetFarColor(0, 0, 0);
    confu_missile_packet_pointer = DrawEffectModel(&confu_missile_model_request, battle_frame->depths, 12, confu_missile_packet_pointer);
    turn.vy = missile->valueC;
    turn.vx = turn.vz = 0;
    jetPlace.vx = jetPlace.vy = 0;
    jetPlace.vz = -100;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&jetPlace, &jetPlace, &flag);
    PlaceScaledBillboard(&jetPlace, 0x2000, 0);
    confu_missile_jet_request.frame = missile->frame % confu_missile_jet_frames;
    confu_missile_packet_pointer = DrawEffectSpriteFrame(&confu_missile_jet_request, battle_frame->depths, 12, confu_missile_packet_pointer);
    if (missile->frame >= 20) {
        place.vx = jetPlace.vx;
        place.vy = jetPlace.vy;
        place.vz = jetPlace.vz;
        puffStep.vx = -rsin(missile->valueC) * (missile->frame % 2 * 100 + 100) >> 12;
        puffStep.vz = -rcos(missile->valueC) * (missile->frame % 2 * 100 + 100) >> 12;
        for (i = 0; i < PUFFS; i++) {
            PlaceScaledBillboard(&place, 0x2000, 0);
            confu_missile_smoke_request.frame = i >> 1;
            confu_missile_packet_pointer = DrawEffectSpriteFrame(&confu_missile_smoke_request, battle_frame->depths, 12, confu_missile_packet_pointer);
            place.vx += puffStep.vx;
            place.vz += puffStep.vz;
        }
    }
    if (!battle_paused) {
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        for (i = 0; i < DOTS; i++) {
            place.vx = jetPlace.vx + rand() % 400 - 200;
            place.vy = jetPlace.vy + rand() % 400 - 200;
            place.vz = jetPlace.vz + rand() % 400 - 200;
            dot = confu_missile_packet_pointer;
            SetTile1(dot);
            setcode(dot, 0x6A);
            depth = RotTransPers(&place, (u32 *)&dot->x0, &cue, &flag);
            if (depth > 0) {
                dot->r0 = 128;
                dot->g0 = 64;
                dot->b0 = 32;
                AddPrim(&battle_frame->depths[depth >> 2], dot);
                confu_missile_packet_pointer = dot + 1;
            }
        }
        if (missile->frame < 20) {
            missile->place.vx += missile->step.vx >> 3;
            missile->place.vy += (missile->step.vy >> 3) + missile->stepD;
            missile->place.vz += missile->step.vz >> 3;
            missile->stepD--;
        }
        if (missile->frame >= 20) {
            missile->place.vx += missile->step.vx;
            missile->place.vy += missile->step.vy - 10;
            missile->place.vz += missile->step.vz;
        }
        missile->frame++;
        if (missile->frame == 33) {
            missile->state = -1;
        }
    }
}

/*
 * @routine m_yami 801B0878 RunConfuMissile
 * WHAT IT DOES: Runs the attack on one target: the missile, the explosions and the hit.
 * HOW: On the first frame the missile starts. It points at the target and is given a fifteenth of the way for a frame. On frame 33 three hit marks
 *      appear within 500 units of the target. On frame 35 sixteen explosions fly off it all around, 60 units a frame, and the target shows its hit
 *      with its sound. Ends on frame 45. Halts while the battle is paused.
 * Entry: nothing; the running task has the start in place, the middle of the target in step and its number in target. Exit: nothing.
 */
void RunConfuMissile(void)
{
    SVECTOR spare;              /* never used; the original keeps room for it */
    SVECTOR outward;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *shot;
    MovingEffectTask *started;
    s16 angle;
    s16 i;

    shot = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (shot->frame == 0) {
            started = &effect_tasks[StartEffectTask(RunFlyingConfuMissile)];
            started->place.vx = shot->place.vx;
            started->place.vy = shot->place.vy;
            started->place.vz = shot->place.vz;
            started->valueC = ratan2(shot->step.vx - shot->place.vx, shot->step.vz - shot->place.vz);
            started->step.vx = (shot->step.vx - shot->place.vx) / 15;
            started->step.vy = (shot->step.vy - shot->place.vy) / 15;
            started->step.vz = (shot->step.vz - shot->place.vz) / 15;
            started->stepD = 20;
        }
        if (shot->frame == 35) {
            for (i = 0; i < EXPLOSIONS; i++) {
                started = &effect_tasks[StartEffectTask(DrawConfuMissileExplosion)];
                started->place.vx = shot->step.vx;
                started->place.vy = shot->step.vy;
                started->place.vz = shot->step.vz;
                angle = rand() % 0x1000;
                outward.vx = rcos(angle) * 60 >> 12;
                outward.vy = rsin(angle) * 60 >> 12;
                outward.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = i << 8;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&outward, &started->step, &flag);
                started->valueD = rand() % 0x1000;
            }
            ShowTargetHit(shot->target);
            PlayBattleSoundAtActor(250, shot->target, SOUND_IN_THE_MIDDLE);
        }
        if (shot->frame == 33) {
            for (i = 0; i < HIT_MARKS; i++) {
                started = &effect_tasks[StartEffectTask(DrawConfuMissileHitMark)];
                GetActorBonePosition(shot->target, battleModels[shot->target].centerPart, &started->place);
                started->place.vx += rand() % 1000 - 500;
                started->place.vy += rand() % 1000 - 500;
                started->place.vz += rand() % 1000 - 500;
            }
        }
        shot->frame++;
        if (shot->frame == 45) {
            shot->state = -1;
        }
    }
}

/*
 * @routine m_yami 801B0C9C FireConfuMissileAtTarget
 * WHAT IT DOES: Starts the missile at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void FireConfuMissileAtTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunConfuMissile)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}
