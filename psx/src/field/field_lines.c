/* The lines on a field's ground: those scripts watch, the gateways, and those that switch layers. */
#include "ff7.h"
#include "field_models.h"

#define FROM_POINT ((VECTOR *)0x1F800000)
#define TO_POINT ((VECTOR *)0x1F800010)
#define NEAR_POINT ((VECTOR *)0x1F800020)

extern FieldState field_state;

void SoundPlayMenu(u16 sound);
void TakeFieldExit(Gateway *line);
u8 GetFieldDirection(VECTOR *from, VECTOR *to, s32 *distance);

/*
 * @routine field 800A9CE8 FindNearestPointOnFieldLine
 * WHAT IT DOES: Gives the point of a line that is nearest to a point.
 * HOW: Drops the point on the line, in 256ths of its length. Beyond the line's ends there is none.
 * Entry: the line, by its two ends; the point; where the nearest point goes.
 * Exit: the square of the distance, or -1.
 */
s32 FindNearestPointOnFieldLine(s16 *line, VECTOR *point, VECTOR *near)
{
    s32 t;

    t = -(((line[0] - point->vx) * (line[3] - line[0]) + (line[1] - point->vy) * (line[4] - line[1])
           + (line[2] - point->vz) * (line[5] - line[2])) * 256)
      / ((line[3] - line[0]) * (line[3] - line[0]) + (line[4] - line[1]) * (line[4] - line[1])
         + (line[5] - line[2]) * (line[5] - line[2]));
    near->vx = (t * (line[3] - line[0]) >> 8) + line[0];
    near->vy = (t * (line[4] - line[1]) >> 8) + line[1];
    near->vz = (t * (line[5] - line[2]) >> 8) + line[2];
    if (((line[0] - near->vx >= 0 && line[3] - near->vx <= 0) || (line[0] - near->vx <= 0 && line[3] - near->vx >= 0))
        && ((line[1] - near->vy >= 0 && line[4] - near->vy <= 0) || (line[1] - near->vy <= 0 && line[4] - near->vy >= 0))) {
        t = (near->vx - point->vx) * (near->vx - point->vx) + (near->vy - point->vy) * (near->vy - point->vy)
          + (near->vz - point->vz) * (near->vz - point->vz);
    } else {
        t = -1;
    }
    return t;
}

/*
 * @routine field 800A9EEC TouchFieldLines
 * WHAT IT DOES: Tells the lines that scripts watch what the player's step does to them.
 * HOW: Within the model's radius a line is entered; when the step's start and end lie on different sides it is
 *      crossed; when the player faces it, 64 steps to either side, it is walked against.
 * Entry: the player's model, the first of 32 lines, where the step ends. Exit: 1 when a line lets the player slide.
 */
u8 TouchFieldLines(FieldModel *model, WatchLine *line, VECTOR *next)
{
    VECTOR *from = FROM_POINT;
    VECTOR *to = TO_POINT;
    VECTOR *near = NEAR_POINT;
    s32 distance;
    s32 before, after;
    s32 i;
    u8 slides = 0;

    from->vx = model->x >> 12;
    from->vy = model->y >> 12;
    from->vz = model->z >> 12;
    to->vx = next->vx >> 12;
    to->vy = next->vy >> 12;
    to->vz = model->z >> 12;
    for (i = 0; i < 32; i++, line++) {
        if (line->on == 1) {
            line->toward_now = 0;
            distance = FindNearestPointOnFieldLine(&line->ax, from, near);
            if (distance != -1 && distance < model->radius * model->radius) {
                if (line->slides == 1) {
                    slides = 1;
                }
                if (line->inside == 0) {
                    line->entered = 1;
                }
                line->inside = 1;
                before = (line->bx - line->ax) * (from->vy - line->ay) - (from->vx - line->ax) * (line->by - line->ay);
                after = (line->bx - line->ax) * (to->vy - line->ay) - (to->vx - line->ax) * (line->by - line->ay);
                if ((before >= 0 && after < 0) || (after >= 0 && before < 0) || (before > 0 && after <= 0) || (after > 0 && before <= 0)) {
                    line->crossed = 1;
                }
                if (from->vx != near->vx || from->vy != near->vy) {
                    line->direction = GetFieldDirection(from, near, &distance);
                    if (((line->direction - model->direction + 64) & 0xFF) < 128) {
                        line->toward = 1;
                        line->toward_now = 1;
                    }
                } else {
                    line->toward = 1;
                    line->toward_now = 1;
                }
            } else {
                if (line->inside == 1) {
                    line->left = 1;
                }
                line->inside = 0;
            }
        }
    }
    return slides;
}

/*
 * @routine field 800AA180 UpdateFieldLines
 * WHAT IT DOES: Tells the lines that scripts watch whether the player stands in them and presses the button there.
 * HOW: The nearest point of each line counts. The button must be newly pressed, and the player must face the line
 *      by 32 steps to either side. Nothing is done while a script moves the model.
 * Entry: the player's model, the first of 32 lines. Exit: nothing.
 */
void UpdateFieldLines(FieldModel *model, WatchLine *line)
{
    VECTOR *from = FROM_POINT;
    VECTOR *near = TO_POINT;
    s32 distance;
    s32 i;

    from->vx = model->x >> 12;
    from->vy = model->y >> 12;
    from->vz = model->z >> 12;
    for (i = 0; i < 32; i++, line++) {
        if (line->on == 1 && model->scripted == 0) {
            distance = FindNearestPointOnFieldLine(&line->ax, from, near);
            if (distance != -1 && distance < model->radius * model->radius) {
                if (line->inside == 0) {
                    line->entered = 1;
                }
                line->inside = 1;
            } else {
                if (line->inside == 1) {
                    line->left = 1;
                }
                line->inside = 0;
            }
            if (line->toward_now == 1 && ((line->direction - model->direction + 32) & 0xFF) < 64
                && field_state.keys & 0x20 && !(field_state.keys_before & 0x20)) {
                line->pressed = 1;
            }
        }
    }
}

/*
 * @routine field 800AA32C ClearFieldLineFacing
 * WHAT IT DOES: Forgets for every line that the player is walking against it.
 * HOW: Clears one flag in each of the 32.
 * Entry: the first line. Exit: nothing.
 */
void ClearFieldLineFacing(WatchLine *line)
{
    s32 i;

    for (i = 0; i < 32; i++, line++) {
        line->toward_now = 0;
    }
}

/*
 * @routine field 800AA348 TouchFieldExits
 * WHAT IT DOES: Starts the change of field when the player's step crosses a gateway.
 * HOW: The gateway must be within the model's radius, and the step's start and end on different sides of it.
 * Entry: the player's model, the first of 12 gateways, where the step ends. Exit: nothing.
 */
void TouchFieldExits(FieldModel *model, Gateway *line, VECTOR *next)
{
    VECTOR *from = FROM_POINT;
    VECTOR *to = TO_POINT;
    VECTOR *near = NEAR_POINT;
    s32 distance;
    s32 before, after;
    s32 i;

    from->vx = model->x >> 12;
    from->vy = model->y >> 12;
    from->vz = model->z >> 12;
    to->vx = next->vx >> 12;
    to->vy = next->vy >> 12;
    to->vz = model->z >> 12;
    for (i = 0; i < 12; i++, line++) {
        if (line->field != 0x7FFF) {
            distance = FindNearestPointOnFieldLine(&line->ax, from, near);
            if (distance != -1 && distance < model->radius * model->radius) {
                before = (line->bx - line->ax) * (from->vy - line->ay) - (from->vx - line->ax) * (line->by - line->ay);
                after = (line->bx - line->ax) * (to->vy - line->ay) - (to->vx - line->ax) * (line->by - line->ay);
                if ((before >= 0 && after < 0) || (after >= 0 && before < 0) || (before > 0 && after <= 0) || (after > 0 && before <= 0)) {
                    TakeFieldExit(line);
                }
            }
        }
    }
}

/*
 * @routine field 800AA514 SwitchBackgroundTrigger
 * WHAT IT DOES: Shows or hides a state of a background layer.
 * HOW: Each state is one bit. The even ways set it, the odd ones clear it.
 * Entry: the line that names layer and state, the way. Exit: 1 when that changed something, else 0.
 */
s16 SwitchBackgroundTrigger(LayerLine *line, u8 how)
{
    s16 changed = 0;
    u8 mask;

    switch (how) {
    case 0:
    case 2:
    case 4:
        mask = 1 << line->state;
        if (!(field_state.layers[line->layer] & mask)) {
            changed = 1;
        }
        field_state.layers[line->layer] |= mask;
        break;
    case 1:
    case 3:
    case 5:
        mask = ~(1 << line->state);
        if ((u8)(field_state.layers[line->layer] | mask) == 255) {
            changed = 1;
        }
        field_state.layers[line->layer] &= mask;
        break;
    }
    return changed;
}

/*
 * @routine field 800AA5E4 TouchBackgroundTriggers
 * WHAT IT DOES: Switches the background's layers at the lines the player walks into, with a sound.
 * HOW: Near a line that the player faces, its layer is switched its own way. Away from it, ways 2 to 5 switch it
 *      back; ways 4 and 5 only on the one side of the line.
 * Entry: the player's model, the first of 12 lines, where the step ends (not used). Exit: nothing.
 */
void TouchBackgroundTriggers(FieldModel *model, LayerLine *line, VECTOR *next)
{
    VECTOR *near = NEAR_POINT;
    s16 sounds[4] = { 0, 54, 122, 298 };
    VECTOR *from = FROM_POINT;
    s32 distance;
    s32 i;
    u8 direction;

    from->vx = model->x >> 12;
    from->vy = model->y >> 12;
    from->vz = model->z >> 12;
    for (i = 0; i < 12; i++, line++) {
        if (line->layer != 255) {
            distance = FindNearestPointOnFieldLine(&line->ax, from, near);
            if (distance != -1 && distance < model->radius * model->radius) {
                if (from->vx == near->vx && from->vy == near->vy) {
                    if (SwitchBackgroundTrigger(line, line->how) == 1) {
                        SoundPlayMenu(sounds[line->sound]);
                    }
                } else {
                    direction = GetFieldDirection(from, near, &distance);
                    if (((direction - model->direction + 64) & 0xFF) < 128) {
                        if (SwitchBackgroundTrigger(line, line->how) == 1) {
                            SoundPlayMenu(sounds[line->sound]);
                        }
                    }
                }
            } else {
                if (line->how > 3 && (line->bx - line->ax) * (from->vy - line->ay) - (line->by - line->ay) * (from->vx - line->ax) > 0) {
                    continue;
                }
                if ((line->how == 2 || line->how == 4) && SwitchBackgroundTrigger(line, 1) == 1) {
                    SoundPlayMenu(sounds[line->sound]);
                }
                if ((line->how == 3 || line->how == 5) && SwitchBackgroundTrigger(line, 0) == 1) {
                    SoundPlayMenu(sounds[line->sound]);
                }
            }
        }
    }
}

/*
 * @routine field 800AA870 ResetBackgroundTriggers
 * WHAT IT DOES: Puts the layers that lines switch in their first state, when a field begins.
 * HOW: Does the opposite of each line's own way.
 * Entry: the first of 12 lines. Exit: nothing.
 */
void ResetBackgroundTriggers(LayerLine *line)
{
    s32 i;

    for (i = 0; i < 12; i++, line++) {
        if (line->layer != 255) {
            switch (line->how) {
            case 0:
            case 2:
            case 4:
                SwitchBackgroundTrigger(line, 1);
                break;
            case 1:
            case 3:
            case 5:
                SwitchBackgroundTrigger(line, 0);
                break;
            }
        }
    }
}
