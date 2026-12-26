/* The heat after Ifrit's blow: the finished picture waves from side to side and goes to red. */
#include "ifrit.h"

#define ROWS_LEFT 21
#define ROWS_RIGHT_TOP 11
#define ROWS_RIGHT_BOTTOM 10
#define ROWS (ROWS_LEFT + ROWS_RIGHT_TOP + ROWS_RIGHT_BOTTOM)
#define ROW_HEIGHT 8
#define VIEW_WIDTH 320
#define VIEW_HEIGHT 166
#define LEFT_WIDTH 255
#define RIGHT_WIDTH 65
#define RIGHT_TOP_HEIGHT 88             /* the right side is copied in two pieces, one beside the other */
#define COPY_X 768
#define COPY_PAGE 268

/* The parts of a strip that all strips have alike. */
#define START_STRIP(strip) \
    (strip)->tag = 0x09000000; \
    setColour0(strip, 0x2E8080FF); \
    (strip)->tpage = COPY_PAGE

#define SET_STRIP_U(strip, left, right) \
    (strip)->u0 = (strip)->u2 = (left); \
    (strip)->u1 = (strip)->u3 = (right)

#define SET_STRIP_V(strip, top, bottom) \
    (strip)->v0 = (strip)->v1 = (top); \
    (strip)->v2 = (strip)->v3 = (bottom)

#define SET_STRIP_Y(strip, top, bottom) \
    (strip)->y0 = (strip)->y1 = (top); \
    (strip)->y2 = (strip)->y3 = (bottom)

/* How far a line of the picture is moved to the side in this frame, up to four dots. */
#define WAVE(line) (rsin(((line) + task->frame * 8) * 64) + 512 >> 10)

/*
 * @routine m_ifleet 801B24C4 RunIfritScreenWave
 * WHAT IT DOES: Makes the finished picture wave like hot air, while it goes to red and back.
 * HOW: Each frame copies the picture that is on the screen to a free part of the picture memory, in three pieces, as one page of texture is
 *      only 256 dots wide. From the second frame on it is drawn again in strips of eight lines, each moved to the side by a sine. The first
 *      frame makes all packets ready for both sides, and writes the two black dots that the face over the whole picture takes its colour from. It
 *      takes 10 frames.
 * Entry: nothing; the running task counts the frames. Exit: packets behind everything of the picture.
 */
void RunIfritScreenWave(void)
{
    ShownEffectTask *task;
    s32 i;                      /* a side while the packets are made, then a strip */
    s32 row;
    s32 top;
    s32 bottom;
    s32 frame;
    u8 red;

    task = RUNNING_TASK;
    if (!task->frame) {
        ImageQueueLoad(&ifrit_cover_dots_area, ifrit_cover_dots);
        for (i = 0; i < 2; i++) {
            ifrit_next_strip = &ifrit_wave_strips[i * ROWS];
            for (row = 0; row < ROWS_LEFT; row++) {
                top = row * ROW_HEIGHT;
                bottom = row < ROWS_LEFT - 1 ? (row + 1) * ROW_HEIGHT : VIEW_HEIGHT;
                START_STRIP(ifrit_next_strip);
                SET_STRIP_U(ifrit_next_strip, 0, LEFT_WIDTH);
                SET_STRIP_V(ifrit_next_strip, top, bottom);
                SET_STRIP_Y(ifrit_next_strip, top, bottom);
                ifrit_next_strip++;
            }
            for (row = 0; row < ROWS_RIGHT_TOP; row++) {
                top = row * ROW_HEIGHT;
                bottom = (row + 1) * ROW_HEIGHT;
                START_STRIP(ifrit_next_strip);
                SET_STRIP_U(ifrit_next_strip, 0, RIGHT_WIDTH);
                SET_STRIP_V(ifrit_next_strip, top + VIEW_HEIGHT, bottom + VIEW_HEIGHT);
                SET_STRIP_Y(ifrit_next_strip, top, bottom);
                ifrit_next_strip++;
            }
            for (row = 0; row < ROWS_RIGHT_BOTTOM; row++) {
                top = row * ROW_HEIGHT;
                bottom = row < ROWS_RIGHT_BOTTOM - 1 ? (row + 1) * ROW_HEIGHT : VIEW_HEIGHT - RIGHT_TOP_HEIGHT;
                START_STRIP(ifrit_next_strip);
                SET_STRIP_U(ifrit_next_strip, RIGHT_WIDTH, 2 * RIGHT_WIDTH);
                SET_STRIP_V(ifrit_next_strip, top + VIEW_HEIGHT, bottom + VIEW_HEIGHT);
                SET_STRIP_Y(ifrit_next_strip, top + RIGHT_TOP_HEIGHT, bottom + RIGHT_TOP_HEIGHT);
                ifrit_next_strip++;
            }
            ifrit_screen_copies[i].left.toX = COPY_X;
            ifrit_screen_copies[i].left.toY = 0;
            ifrit_screen_copies[i].left.width = 256;
            ifrit_screen_copies[i].left.height = VIEW_HEIGHT;
            ifrit_screen_copies[i].rightTop.toX = COPY_X;
            ifrit_screen_copies[i].rightTop.toY = VIEW_HEIGHT;
            ifrit_screen_copies[i].rightTop.width = RIGHT_WIDTH;
            ifrit_screen_copies[i].rightTop.height = RIGHT_TOP_HEIGHT;
            ifrit_screen_copies[i].rightTop.fromX = LEFT_WIDTH;
            ifrit_screen_copies[i].rightBottom.toX = COPY_X + RIGHT_WIDTH;
            ifrit_screen_copies[i].rightBottom.toY = VIEW_HEIGHT;
            ifrit_screen_copies[i].rightBottom.width = RIGHT_WIDTH;
            ifrit_screen_copies[i].rightBottom.height = VIEW_HEIGHT - RIGHT_TOP_HEIGHT;
            ifrit_screen_copies[i].rightBottom.fromX = LEFT_WIDTH;
            ifrit_screen_covers[i].tag = 0x09000000;
            setColour0(&ifrit_screen_covers[i], 0x2E000000);
            ifrit_screen_covers[i].tpage = 300;
            ifrit_screen_covers[i].u0 = ifrit_screen_covers[i].u1 = ifrit_screen_covers[i].u2 = ifrit_screen_covers[i].u3 = 255;
            ifrit_screen_covers[i].v0 = ifrit_screen_covers[i].v1 = ifrit_screen_covers[i].v2 = ifrit_screen_covers[i].v3 = 255;
            ifrit_screen_covers[i].x0 = ifrit_screen_covers[i].x2 = 0;
            ifrit_screen_covers[i].x1 = ifrit_screen_covers[i].x3 = VIEW_WIDTH;
            ifrit_screen_covers[i].y0 = ifrit_screen_covers[i].y1 = 0;
            ifrit_screen_covers[i].y2 = ifrit_screen_covers[i].y3 = VIEW_HEIGHT;
        }
    }
    frame = task->frame;
    if (frame < 5) {
        red = frame * 127 / 5 + 128;
    } else {
        frame -= 5;
        if (frame < 5) {
            red = frame * -127 / 5 + 255;
        } else {
            task->state = -1;
            return;
        }
    }
    SetPictureMove(&ifrit_screen_copies[battle_frame_side].left);
    ifrit_screen_copies[battle_frame_side].left.fromX = 0;
    ifrit_screen_copies[battle_frame_side].left.fromY = (battle_frame_side ^ 1) * 240;
    AddPrim(&battle_frame->behind, &ifrit_screen_copies[battle_frame_side].left);
    SetPictureMove(&ifrit_screen_copies[battle_frame_side].rightTop);
    ifrit_screen_copies[battle_frame_side].rightTop.fromY = (battle_frame_side ^ 1) * 240;
    AddPrim(&battle_frame->behind, &ifrit_screen_copies[battle_frame_side].rightTop);
    SetPictureMove(&ifrit_screen_copies[battle_frame_side].rightBottom);
    ifrit_screen_copies[battle_frame_side].rightBottom.fromY = (battle_frame_side ^ 1) * 240 + RIGHT_TOP_HEIGHT;
    AddPrim(&battle_frame->behind, &ifrit_screen_copies[battle_frame_side].rightBottom);
    AddPrim(&battle_frame->behind, &ifrit_screen_covers[battle_frame_side]);
    if (task->frame) {
        ifrit_next_strip = &ifrit_wave_strips[battle_frame_side * ROWS];
        for (i = 0; i < ROWS_LEFT; i++) {
            top = i * ROW_HEIGHT;
            bottom = i < ROWS_LEFT - 1 ? (i + 1) * ROW_HEIGHT : VIEW_HEIGHT;
            ifrit_next_strip->r0 = red;
            ifrit_next_strip->x0 = WAVE(top);
            ifrit_next_strip->x1 = ifrit_next_strip->x0 + LEFT_WIDTH;
            ifrit_next_strip->x2 = WAVE(bottom);
            ifrit_next_strip->x3 = ifrit_next_strip->x2 + LEFT_WIDTH;
            AddPrim(&battle_frame->behind, ifrit_next_strip);
            ifrit_next_strip++;
        }
        for (i = 0; i < ROWS_RIGHT_TOP; i++) {
            top = i * ROW_HEIGHT;
            bottom = (i + 1) * ROW_HEIGHT;
            ifrit_next_strip->r0 = red;
            ifrit_next_strip->x0 = WAVE(top) + LEFT_WIDTH;
            ifrit_next_strip->x1 = ifrit_next_strip->x0 + RIGHT_WIDTH;
            ifrit_next_strip->x2 = WAVE(bottom) + LEFT_WIDTH;
            ifrit_next_strip->x3 = ifrit_next_strip->x2 + RIGHT_WIDTH;
            AddPrim(&battle_frame->behind, ifrit_next_strip);
            ifrit_next_strip++;
        }
        for (i = 0; i < ROWS_RIGHT_BOTTOM; i++) {
            top = i * ROW_HEIGHT + RIGHT_TOP_HEIGHT;
            bottom = i < ROWS_RIGHT_BOTTOM - 1 ? (i + 1) * ROW_HEIGHT + RIGHT_TOP_HEIGHT : VIEW_HEIGHT;
            ifrit_next_strip->r0 = red;
            ifrit_next_strip->x0 = WAVE(top) + LEFT_WIDTH;
            ifrit_next_strip->x1 = ifrit_next_strip->x0 + RIGHT_WIDTH;
            ifrit_next_strip->x2 = WAVE(bottom) + LEFT_WIDTH;
            ifrit_next_strip->x3 = ifrit_next_strip->x2 + RIGHT_WIDTH;
            AddPrim(&battle_frame->behind, ifrit_next_strip);
            ifrit_next_strip++;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}
