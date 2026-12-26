/* The effect's own memory for drawing commands, and a way to place a picture that nothing uses. */
#include "../m_altema/battle_calls.h"

typedef struct { u8 bytes[0xC000]; } PacketBuffer;

/* The task that changes between the two buffers. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 side;                   /* 02 */
    s16 unk04[14];              /* 04 */
} PacketBufferTask;

extern s16 effect_task_count;
extern PacketBuffer atomic_packet_buffers[];
extern PacketBuffer *atomic_packet;

extern VECTOR *RotTrans(SVECTOR *v, VECTOR *result, s32 *flag);

/*
 * @routine m_atomic 801B0020 AtomicPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are
 *      left. The matrix that DrawAtomicGround starts from lies in front of it.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void AtomicPacketBufferTask(void)
{
    PacketBufferTask *task;

    task = (PacketBufferTask *)&effect_tasks[current_effect_task];
    atomic_packet = &atomic_packet_buffers[task->side];
    task->side ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_atomic 801B008C SetAtomicPictureMatrix
 * WHAT IT DOES: Sets the matrix for a picture that has a turn and a size of its own but always faces the camera. Nothing in the program calls it.
 * HOW: Only the place goes through the camera's matrix. The turn is multiplied by a matrix that holds nothing but the size.
 * Entry: the place, the turn, the size. Exit: the geometry processor holds the matrix.
 */
void SetAtomicPictureMatrix(SVECTOR *place, SVECTOR *turn, s16 size)
{
    MATRIX own;
    MATRIX screen;
    VECTOR unused;
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = size;
    RotMatrixYXZ(turn, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
}
