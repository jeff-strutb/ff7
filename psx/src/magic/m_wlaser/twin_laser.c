/* The effect of W-Laser and Hidden Artillery: two beams at each target. */
#include "../effect.h"

#define BEAM_LENGTH 2000                /* of the sprite as it is made */
#define FIRST_MUZZLE 6
#define END_MUZZLE 8
#define END_FRAME 35

/* The numbers of an actor's parts, as they lie in its record: the centre, then the places it attacks from. */
typedef struct {
    u8 parts[0xB9C];
} ActorPartNumbers;

extern MATRIX battle_camera_matrix;
extern ActorPartNumbers actor_part_numbers[];
extern MovingEffectTask drawTasks[];

extern s32 twin_laser_textures[];
extern s32 twin_laser_beam_frames;
extern SpriteFrameRequest twin_laser_beam_request;
extern SVECTOR twin_laser_beam_turn;

extern s32 SquareRoot0(s32 n);
extern MATRIX *MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *result);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern s32 StartDrawTask(void (*task)(void));
extern void EffectTexturesLoad(s32 *textures, s32 slot, s32 x, s32 y);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *m);
extern void ForEachTarget(s32 targets, s32 actor, s32 pause, void (*start)());
extern void ShowTargetHit(s32 target);

extern void TwinLaserPacketBufferTask(void);
extern void DrawTwinLaserPicture(void);
extern void TwinLaserTargetFire();

/*
 * @routine m_wlaser 801B0180 DrawTwinLaserBeam
 * WHAT IT DOES: Draws one beam from the attacker to the target.
 * HOW: The sprite is laid along the way and stretched to its length; its width is four times the normal one. It ends after its last picture. While
 *      the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the beam, from place to step. Exit: the packet pointer moves on.
 */
void DrawTwinLaserBeam(void)
{
    MATRIX facing;
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;
    VECTOR scale;
    MovingEffectTask *beam;
    s16 length;

    beam = &effect_tasks[current_effect_task];
    way.vx = beam->step.vx - beam->place.vx;
    way.vy = beam->step.vy - beam->place.vy;
    way.vz = beam->step.vz - beam->place.vz;
    length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
    BuildDirectionMatrix(&way, &facing);
    RotMatrix(&twin_laser_beam_turn, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    scale.vx = (length << 12) / BEAM_LENGTH;
    scale.vy = scale.vz = 0x4000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = beam->place.vx;
    matrix.t[1] = beam->place.vy;
    matrix.t[2] = beam->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    twin_laser_beam_request.frame = beam->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&twin_laser_beam_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        if (++beam->frame == twin_laser_beam_frames) {
            beam->state = -1;
        }
    }
}

/*
 * @routine m_wlaser 801B0364 RunTwinLaser
 * WHAT IT DOES: Runs the two beams at one target and the hit.
 * HOW: On the first frame one beam leaves the seventh and one the eighth attach part of the attacker. From frame 4 to 7 one short picture a frame
 *      shows within 400 units of the target, and from frame 8 to 15 two of other kinds a frame within 600. On frame 10 the target shows its hit with
 *      its sound. It halts while the battle is paused.
 * Entry: nothing; the running task holds the target's place in step, the target and the attacker. Exit: nothing.
 */
void RunTwinLaser(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *shot;
    MovingEffectTask *part;
    s16 muzzle;

    shot = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (shot->frame == 0) {
            for (muzzle = FIRST_MUZZLE; muzzle < END_MUZZLE; muzzle++) {
                part = &effect_tasks[StartEffectTask(DrawTwinLaserBeam)];
                GetActorBonePosition(shot->otherActor, actor_part_numbers[shot->otherActor].parts[muzzle], &part->place);
                part->step.vx = shot->step.vx;
                part->step.vy = shot->step.vy;
                part->step.vz = shot->step.vz;
            }
        }
        if (shot->frame >= 4 && shot->frame < 8) {
            part = &drawTasks[StartDrawTask(DrawTwinLaserPicture)];
            part->place.vx = shot->step.vx + rand() % 800 - 400;
            part->place.vy = shot->step.vy + rand() % 800 - 400;
            part->place.vz = shot->step.vz + rand() % 800 - 400;
            part->stepC = 0;
        }
        if (shot->frame >= 8 && shot->frame < 16) {
            part = &drawTasks[StartDrawTask(DrawTwinLaserPicture)];
            part->place.vx = shot->step.vx + rand() % 1200 - 600;
            part->place.vy = shot->step.vy + rand() % 1200 - 600;
            part->place.vz = shot->step.vz + rand() % 1200 - 600;
            part->stepC = 1;
            part = &drawTasks[StartDrawTask(DrawTwinLaserPicture)];
            part->place.vx = shot->step.vx + rand() % 1200 - 600;
            part->place.vy = shot->step.vy + rand() % 1200 - 600;
            part->place.vz = shot->step.vz + rand() % 1200 - 600;
            part->stepC = 2;
        }
        if (shot->frame == 10) {
            ShowTargetHit(shot->target);
            PlayBattleSoundAtActor(250, shot->target, 0);
        }
        if (++shot->frame == END_FRAME) {
            shot->state = -1;
        }
    }
}

/*
 * @routine m_wlaser 801B083C StartTwinLaserOnTargets
 * WHAT IT DOES: Starts the task for the packet buffer, loads the textures and fires at each target with the sound.
 * HOW: The targets follow each other after four frames. The sound comes from the attacker.
 * Entry: the mask of the targets, the actor that attacks. Exit: nothing.
 */
void StartTwinLaserOnTargets(s32 targets, s32 user)
{
    StartEffectTask(TwinLaserPacketBufferTask);
    EffectTexturesLoad(twin_laser_textures, 0, 0, 0);
    ForEachTarget(targets, user, 4, TwinLaserTargetFire);
    PlayBattleSoundAtActor(58, user, 0);
}
