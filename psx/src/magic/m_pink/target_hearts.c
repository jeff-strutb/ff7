/* What is seen at a target: a light that grows, and the hearts that rise from it. */
#include "pink_hearts.h"

#define HEART_FRAMES 30
#define LIGHT_FRAMES 40

extern TintedSpriteRequest pink_particle_request;
extern SpriteAnimation *pink_particle_animations[2];
extern ModelDrawRequest pink_target_light_request;
extern SVECTOR pink_target_light_turn;
extern s16 pink_particle_number;

extern MATRIX *MulMatrix(MATRIX *m, MATRIX *by);

extern s16 TakePinkParticle(void);

/*
 * @routine m_pink 801B0884 DrawPinkParticle
 * WHAT IT DOES: Draws one heart and moves it, for 30 frames.
 * HOW: The second kind is twice as large. It gets darker in the last eight frames. It is thrown up and falls again.
 * Entry: nothing; a global says which heart. Exit: the program's packet pointer moves on.
 */
void DrawPinkParticle(void)
{
    PinkParticle *particle;

    particle = &pink_particles[pink_particle_number];
    PlaceScaledBillboard(&particle->place, particle->kind * 0x800 + 0x800, 0);
    pink_particle_request.animation = pink_particle_animations[particle->kind];
    pink_particle_request.colour.r = pink_particle_request.colour.g = pink_particle_request.colour.b = (particle->frame < 22 ? 8 : 30 - particle->frame) << 4;
    pink_hearts_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pink_particle_request, battle_frame->depths, 12, pink_hearts_packet_pointer);
    if (!battle_paused) {
        particle->place.vx += particle->step.vx;
        particle->place.vy += particle->step.vy;
        particle->place.vz += particle->step.vz;
        particle->step.vy += 10;
        particle->frame++;
        if (particle->frame == HEART_FRAMES) {
            particle->state = -1;
        }
    }
}

/*
 * @routine m_pink 801B09DC DrawPinkTargetLight
 * WHAT IT DOES: Draws the light at a target for 40 frames and throws a heart up in each of the first twenty.
 * HOW: The model always faces the camera. It grows and goes to black. A heart starts at the ground or a little above it, goes out in any
 *      direction and is of one kind or the other.
 * Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
 */
void DrawPinkTargetLight(void)
{
    MovingEffectTask *task;
    PinkParticle *particle;
    MATRIX size;
    MATRIX turn;
    s32 flag;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = task->frame * 240 + 0x800;
    RotMatrixYXZ(&pink_target_light_turn, &turn);
    MulMatrix(&size, &turn);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    pink_target_light_request.fade = task->frame * 100;
    pink_hearts_packet_pointer = DrawEffectModel(&pink_target_light_request, battle_frame->depths, 12, pink_hearts_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 20) {
            particle = &pink_particles[TakePinkParticle()];
            particle->place.vx = task->place.vx;
            particle->place.vy = -rand() % 100;
            particle->place.vz = task->place.vz;
            angle = rand() % 0x1000;
            particle->step.vx = rsin(angle) * 60 >> 12;
            particle->step.vz = rcos(angle) * 60 >> 12;
            particle->step.vy = -150 - rand() % 50;
            particle->kind = rand() % 2;
        }
        task->frame++;
        if (task->frame == LIGHT_FRAMES) {
            task->state = -1;
        }
    }
}
