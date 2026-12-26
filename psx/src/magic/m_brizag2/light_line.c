/* The lights that lie in a line between the middle of the ice and the camera, as in a lens. */
#include "ice3_all.h"

#define LIGHTS 10

/* The numbers of one light in the table. */
#define PICTURE 0
#define PART 1                          /* how far it is along the line, 0x1000 is the end */
#define SIZE 2
#define LIGHT_NUMBERS 3

#define setColourWord0(p, w) (*(u32 *)&(p)->r0 = (w))
#define setColourWord1(p, w) (*(u32 *)&(p)->r1 = (w))

extern SpriteRectRequest ice3_all_light_pictures[];
extern s32 ice3_all_lights[LIGHTS * LIGHT_NUMBERS];

extern s32 RotTransPers(SVECTOR *place, u32 *screen, s32 *cue, s32 *flag);

/*
 * @routine m_brizag2 801B2FCC DrawIce3AllLine
 * WHAT IT DOES: Draws a straight half clear line between two places in one colour. Nothing here is known to call it.
 * HOW: Projects both ends with the camera's matrix. The depth of the first gives the place in the order.
 * Entry: the two places, the colour as a word. Exit: the packet pointer moves on.
 */
void DrawIce3AllLine(SVECTOR *from, SVECTOR *to, u32 colour)
{
    s32 cue;
    s32 flag;
    s32 depth;
    LINE_G2 *packet;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    packet = ice3_all_next_packet;
    depth = RotTransPers(from, (u32 *)&packet->x0, &cue, &flag);
    RotTransPers(to, (u32 *)&packet->x1, &cue, &flag);
    setlen(packet, 4);
    setColourWord0(packet, colour);
    setColourWord1(packet, colour);
    setcode(packet, 0x52);
    addPrim(&battle_frame->depths[depth >> 2], packet);
    packet++;
    ice3_all_next_packet = packet;
}

/*
 * @routine m_brizag2 801B30D0 DrawIce3AllLightLine
 * WHAT IT DOES: Draws the ten lights along a line.
 * HOW: A table gives for each light its picture, how far along the line it is, and its size. All have the same brightness.
 * Entry: where the line starts and ends, the brightness. Exit: the packet pointer moves on.
 */
void DrawIce3AllLightLine(SVECTOR *from, SVECTOR *to, u8 brightness)
{
    SVECTOR place;
    VECTOR way;
    s32 length;
    s32 i;
    s32 value;

    way.vx = to->vx - from->vx;
    way.vy = to->vy - from->vy;
    way.vz = to->vz - from->vz;
    length = VectorNormal(&way, &way);
    length = SquareRoot0(length);
    for (i = 0; i < LIGHTS * LIGHT_NUMBERS; i += LIGHT_NUMBERS) {
        value = length * ice3_all_lights[i + PART] >> 12;
        place.vx = from->vx + (value * way.vx >> 12);
        place.vy = from->vy + (value * way.vy >> 12);
        place.vz = from->vz + (value * way.vz >> 12);
        ice3_all_light_pictures[ice3_all_lights[i + PICTURE]].colour.r = ice3_all_light_pictures[ice3_all_lights[i + PICTURE]].colour.g =
            ice3_all_light_pictures[ice3_all_lights[i + PICTURE]].colour.b = brightness;
        value = ice3_all_lights[i + SIZE];
        PlaceScaledBillboard(&place, value, -(value >> 4));
        ice3_all_next_packet = DrawEffectSprite(&ice3_all_light_pictures[ice3_all_lights[i + PICTURE]], battle_frame->depths, 12, ice3_all_next_packet);
    }
}

/*
 * @routine m_brizag2 801B3294 RunIce3AllLightLine
 * WHAT IT DOES: Runs the line of lights.
 * HOW: The line starts in the middle of the targets and goes two thirds of the way to the camera. Its end turns round the middle and rises a little
 *      with each frame. The lights come in within six frames and go out from frame 10 on. Ends at 18.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void RunIce3AllLightLine(void)
{
    SVECTOR turn;
    SVECTOR end;
    MATRIX matrix;
    VECTOR way;
    Ice3Task *task;
    s32 length;
    u8 brightness;

    task = RUNNING(Ice3Task);
    way.vx = camera_eye.vx - task->place.vx;
    way.vy = 0;
    way.vz = camera_eye.vz - task->place.vz;
    length = VectorNormal(&way, &way);
    length = SquareRoot0(length) / 3 * 2;
    turn.vx = 0;
    turn.vy = -(task->frame << 2) - 20;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &way, &way);
    end.vx = task->place.vx + (length * way.vx >> 12);
    end.vy = task->place.vy + 224 - task->frame * 18;
    end.vz = task->place.vz + (length * way.vz >> 12);
    if (task->frame < 6) {
        brightness = task->frame * 21;
    } else if (task->frame >= 10) {
        brightness = 128 - (task->frame - 10) * 16;
    } else {
        brightness = 128;
    }
    DrawIce3AllLightLine(&task->place, &end, brightness);
    if (task->frame >= 18) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}
