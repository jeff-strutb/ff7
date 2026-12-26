/* The light at the sword in Finishing Touch, and how the place of the sword's tip is found. */
#include "finishing_touch.h"

#define SWORD_TIP (-555)

extern s32 finishing_touch_flash_model[];
extern s32 finishing_touch_glint_model[];
extern s32 finishing_touch_flash_sizes[];

extern MATRIX *TransposeMatrix(MATRIX *m, MATRIX *result);

/* Draws a model without textures that keeps its own colours. */
#define DRAW_LIGHT(shape) \
    request = (ModelDrawRequest *)0x1F800000; \
    request->model = (shape); \
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR; \
    request->textureScroll = 0; \
    request->fade = 0; \
    request->texturePage = 0; \
    request->palette = 0; \
    DRAW_MODEL(request, finishing_touch_packets)

/*
 * @routine m_garyu 801B12FC GetPointOnBone
 * WHAT IT DOES: Gives the place in the battle of a point on a weapon.
 * HOW: The weapon's matrix is the one the camera sees. The camera's place and turn are taken out of it with the camera's matrix turned round.
 * Entry: the weapon's matrix, the point on it, where the place goes. Exit: the place.
 */
void GetPointOnBone(MATRIX *part, SVECTOR *offset, SVECTOR *place)
{
    SVECTOR way;
    MATRIX back;
    MATRIX turned;

    way.vx = part->t[0] - battle_camera_matrix.t[0];
    way.vy = part->t[1] - battle_camera_matrix.t[1];
    way.vz = part->t[2] - battle_camera_matrix.t[2];
    TransposeMatrix(&battle_camera_matrix, &back);
    ApplyMatrixSV(&back, &way, &way);
    MulMatrix0(&back, part, &turned);
    ApplyMatrixSV(&turned, offset, place);
    place->vx += way.vx;
    place->vy += way.vy;
    place->vz += way.vz;
}

/*
 * @routine m_garyu 801B27B0 UpdateFinishingTouchFlash
 * WHAT IT DOES: Draws the flash at the sword's tip.
 * HOW: A flat model turned to the camera and an eighth of its size nearer to it. Its size in each of the frames comes from a table. It ends in frame
 *      3.
 * Entry: nothing; the running task holds the place and, in valueC, the size. Exit: the packet pointer moves on.
 */
void UpdateFinishingTouchFlash(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *flash;
    ModelDrawRequest *request;

    flash = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = flash->valueC * finishing_touch_flash_sizes[flash->frame] >> 12;
    ScaleMatrix(&matrix, &scale);
    PlaceBillboard(&flash->place, -(flash->valueC >> 3), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_LIGHT(finishing_touch_flash_model);
    if (flash->frame >= 3) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->frame++;
    }
}

/*
 * @routine m_garyu 801B2918 UpdateFinishingTouchGlint
 * WHAT IT DOES: Draws the glint that follows the sword's tip.
 * HOW: A flat model that turns before the camera. It grows for five frames, gets smaller from the sixth on and ends in frame 12.
 * Entry: nothing; the running task holds the turn in step.vx, its step in step.vy, the size in valueC and what it gains and loses in stepC and stepD.
 * Exit: the packet pointer moves on.
 */
void UpdateFinishingTouchGlint(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR tip;
    MovingEffectTask *glint;
    ModelDrawRequest *request;

    glint = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = glint->step.vx;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = glint->valueC;
    ScaleMatrix(&matrix, &scale);
    tip.vx = 0;
    tip.vy = 0;
    tip.vz = SWORD_TIP;
    GetPointOnBone(&actor_weapons[finishing_touch_attacker].matrix, &tip, &glint->place);
    PlaceBillboard(&glint->place, -(glint->valueC >> 3), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_LIGHT(finishing_touch_glint_model);
    if (glint->frame >= 12) {
        glint->state = -1;
    }
    if (!battle_paused) {
        glint->step.vx += glint->step.vy;
        if (glint->frame < 5) {
            glint->valueC += glint->stepC;
        }
        if (glint->frame >= 6) {
            glint->valueC -= glint->stepD;
        }
        glint->frame++;
    }
}
