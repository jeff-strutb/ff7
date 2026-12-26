/* The streaks of light that fly out of Pandora's Box, and how the whole effect is set up. */
#include "pandora.h"
#include "gte.h"

#define SIDEWAYS 0xAAA

extern s16 model_faces_read;
extern s16 model_faces_drawn;
extern u8 pandoras_box_textures[];
extern s32 *pandoras_box_packet_task;
extern LightStreak pandoras_box_streaks[STREAK_ROOM];
extern s32 pandoras_box_started;
extern s32 pandoras_box_targets;

extern void PandorasBoxPacketBufferTask(void);

/*
 * @routine m_nanntoka 801B192C DrawPandorasBoxStreaks
 * WHAT IT DOES: Draws the streaks and moves them on.
 * HOW: Streaks younger than 10 frames only move. The others are taken through the geometry processor at their place and at a second point on the
 *      way to a fixed far point, and drawn as a half clear line that gets dark there. One that leaves the screen is switched off. They get longer
 *      and faster towards the player with the number of the frame. The battle's counts of faces go up too.
 * Entry: the working memory, the number of the frame. Exit: the packet pointer moves on.
 */
void DrawPandorasBoxStreaks(StreakWork *work, s32 frame)
{
    LINE_G2 *packet;
    s32 length;
    s32 i;

    work->matrix.m[0][0] = work->matrix.m[1][1] = work->matrix.m[2][2] = 0x1000;
    work->matrix.m[0][1] = work->matrix.m[0][2] = work->matrix.m[1][0] = work->matrix.m[1][2] = work->matrix.m[2][0] = work->matrix.m[2][1] = 0;
    work->matrix.t[0] = work->matrix.t[1] = work->matrix.t[2] = 0;
    work->farPoint.vx = 0;
    work->farPoint.vy = -1100;
    work->farPoint.vz = 20000;
    SetRotMatrix(&work->matrix);
    SetTransMatrix(&work->matrix);
    packet = pandoras_box_packet_pointer;
    for (i = 0; i < STREAKS; i++) {
        if (pandoras_box_streaks[i].age == 0) {
            continue;
        }
        model_faces_read++;
        if (pandoras_box_streaks[i].age < 10) {
            if (!battle_paused) {
                pandoras_box_streaks[i].x += pandoras_box_streaks[i].stepX;
                pandoras_box_streaks[i].y += pandoras_box_streaks[i].stepY;
                pandoras_box_streaks[i].z += pandoras_box_streaks[i].stepZ;
                pandoras_box_streaks[i].age++;
            }
            continue;
        }
        work->head = *(SVECTOR *)&pandoras_box_streaks[i];
        work->way.vx = work->farPoint.vx - work->head.vx;
        work->way.vy = work->farPoint.vy - work->head.vy;
        work->way.vz = work->farPoint.vz - work->head.vz;
        gte_ldv0(&work->head);
        gte_rtps();
        length = pandoras_box_streaks[i].length;
        work->tail.vx = work->head.vx + (length * work->way.vx >> 12);
        work->tail.vy = work->head.vy + (length * work->way.vy >> 12);
        work->tail.vz = work->head.vz + (length * work->way.vz >> 12);
        gte_stsxy(&packet->x0);
        gte_stflg(&work->flag);
        if ((u16)(packet->x0 + 40) > 400 || (u16)(packet->y0 + 40) > 240 || work->flag & TOO_FAR_OUT) {
            pandoras_box_streaks[i].age = 0;
            continue;
        }
        gte_ldv0(&work->tail);
        gte_rtps();
        setColour0(packet, *(u32 *)&pandoras_box_streaks[i].colour);
        setColour1(packet, 0x10304);
        if (!battle_paused) {
            pandoras_box_streaks[i].x += pandoras_box_streaks[i].stepX;
            pandoras_box_streaks[i].y += pandoras_box_streaks[i].stepY;
            pandoras_box_streaks[i].z += pandoras_box_streaks[i].stepZ;
            pandoras_box_streaks[i].stepZ += pandoras_box_streaks[i].stepZ >> 2;
            pandoras_box_streaks[i].stepZ -= frame >> 1;
            length += (length >> 5) + (frame >> 1);
        }
        pandoras_box_streaks[i].length = length;
        gte_stsxy(&packet->x1);
        setlen(packet, 4);
        setcode(packet, 0x52);
        addPrim(&battle_frame->depths[0xFFC], packet);
        model_faces_drawn++;
        packet++;
    }
    pandoras_box_packet_pointer = packet;
}

/*
 * @routine m_nanntoka 801B1D48 RunPandorasBoxStreaks
 * WHAT IT DOES: Runs the streaks and starts new ones.
 * HOW: New ones come from frame 30 to 215, first 7 a frame and in the end 18, longer and faster the later. They start at the far point and fly
 *      towards the player in a random direction, which gives them their colour too. It ends after 225 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunPandorasBoxStreaks(void)
{
    ShownEffectTask *task;
    StreakWork *work;
    s32 count;
    s32 length;
    s32 i;
    s32 j;
    s32 place;
    s32 most;
    s32 range;
    s32 speed;

    task = RUNNING_TASK;
    work = (StreakWork *)0x1F800000;
    DrawPandorasBoxStreaks(work, task->frame);
    if (!battle_paused) {
        if (task->frame >= 30 && task->frame <= 215) {
            if (task->frame < 100) {
                count = 7;
                length = task->frame;
            } else if (task->frame < 140) {
                count = 10;
                length = task->frame * 4;
            } else if (task->frame < 160) {
                count = 14;
                length = task->frame * 8;
            } else {
                count = 18;
                length = task->frame * 16 + task->frame;
            }
            for (i = 0; i < count; i++) {
                j = 0;
                for (place = -1; j < STREAKS; j++) {
                    if (pandoras_box_streaks[j].age == 0) {
                        place = j;
                        break;
                    }
                }
                if (place < 0) {
                    break;
                }
                pandoras_box_streaks[place].x = 0;
                pandoras_box_streaks[place].y = -1100;
                pandoras_box_streaks[place].z = 20000;
                pandoras_box_streaks[place].age = 1;
                most = SIDEWAYS;
                range = most * 2;
                work->way.vx = rand() % range - most;
                work->way.vy = rand() % range - most;
                work->way.vz = -(rand() % 0x1000);
                VectorNormal(&work->way, &work->way);
                speed = task->frame + (task->frame >> 1) + 100 + rand() % 170;
                pandoras_box_streaks[place].stepX = speed * work->way.vx >> 12;
                pandoras_box_streaks[place].stepY = speed * work->way.vy >> 12;
                pandoras_box_streaks[place].stepZ = speed * work->way.vz >> 12;
                pandoras_box_streaks[place].length = length;
                pandoras_box_streaks[place].colour.r = (work->way.vx & 0x3F) + 72;
                pandoras_box_streaks[place].colour.g = (work->way.vy & 0x3F) + 74;
                pandoras_box_streaks[place].colour.b = (work->way.vz & 0x3F) + 68;
            }
        }
        if (task->frame >= 225) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_nanntoka 801B20EC ClearPandorasBoxStreaks
 * WHAT IT DOES: Switches all streaks off.
 * HOW: There is room for 100 more than are ever drawn; it clears these too.
 * Entry: nothing. Exit: the list of streaks is empty.
 */
void ClearPandorasBoxStreaks(void)
{
    s32 i;

    for (i = 0; i < STREAK_ROOM; i++) {
        pandoras_box_streaks[i].age = 0;
    }
}

/*
 * @routine m_nanntoka 801B2114 SetUpPandorasBox
 * WHAT IT DOES: Sets Pandora's Box up, one frame after its start.
 * HOW: Ends its own task and starts those of the show and of the streaks, then cuts the picture into tiles.
 * Entry: nothing. Exit: two tasks more, the tiles are ready, the list of streaks is empty.
 */
void SetUpPandorasBox(void)
{
    SVECTOR unused;             /* never used; the original keeps room for it */

    effect_tasks[current_effect_task].state = -1;
    effect_tasks[StartEffectTask(RunPandorasBox)].target = 0;
    StartEffectTask(RunPandorasBoxStreaks);
    CutPandorasBoxTiles();
    ClearPandorasBoxStreaks();
}

/*
 * @routine m_nanntoka 801B2190 BeginPandorasBox
 * WHAT IT DOES: Starts Pandora's Box.
 * HOW: Starts the task that changes the packet buffers, loads the textures and starts the task that sets the rest up. Two sounds play.
 * Entry: the targets. Exit: two tasks more; the targets are kept.
 */
void BeginPandorasBox(s32 targets)
{
    pandoras_box_packet_task = (s32 *)&effect_tasks[StartEffectTask(PandorasBoxPacketBufferTask)];
    EffectTexturesLoad(pandoras_box_textures, 0, 0, 0);
    StartEffectTask(SetUpPandorasBox);
    pandoras_box_targets = targets;
    pandoras_box_tiles_wait = 1;
    pandoras_box_started = 1;
    PlayEffectSound(33, 64, 295, 296);
}
