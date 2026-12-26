/* The tunnel the camera flies through between two knights. */
#include "knights.h"

#define SECTION_LENGTH 0x99E
#define TURNED_OVER 0x200               /* every second section has its texture the other way round */
#define TUNNEL_POINTS 288
#define TUNNEL_OF_QUADS 2               /* this kind of tunnel is drawn by the summon's own routine */

/* One tunnel: how it looks, turns and moves. */
typedef struct {
    CVECTOR colour;             /* 00: what the distance fades to */
    SVECTOR turn;               /* 04 */
    SVECTOR turnStep;           /* 0C */
    VECTOR scale;               /* 14 */
    s16 framesIn;               /* 24 */
    s16 framesFull;             /* 26 */
    s16 framesOut;              /* 28 */
    s16 speed;                  /* 2A */
    s16 offset;                 /* 2C: added to the distance of the nearest section */
    s16 sections;               /* 2E */
    s16 kind;                   /* 30 */
    s16 start;                  /* 32: how far along the tunnel it begins */
} Tunnel;

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    Tunnel *tunnel;             /* 04 */
    u8 unk08[24];
} TunnelTask;

typedef struct {
    CVECTOR colour;             /* 00 */
    u8 unk04[8];
    MATRIX matrix;              /* 0C */
    s32 centerX, centerY;       /* 2C: the middle of the screen before */
} TunnelFrameWork;

extern MATRIX tunnel_place;
extern TunnelDrawRequest tunnel_request_a;
extern TunnelDrawRequest tunnel_request_b;
extern TunnelDrawRequest tunnel_request_c;
extern TunnelFrameWork *tunnel_frame_work;
extern void *tunnel_packet_pointer;
extern s32 tunnel_sections_drawn;
extern SVECTOR tunnel_section_places[TUNNEL_POINTS];

extern s32 ReadGeomScreen(void);
extern void SetGeomScreen(s32 distance);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

/*
 * @routine m_knights 801BAF80 DrawKnightsTunnel
 * WHAT IT DOES: Draws the tunnel as it is seen from a distance along it.
 * HOW: The tunnel is one section again and again, every second one with its texture turned over. Only the distance within two sections matters. The
 *      drawing routine adds the same place to each point of a section, so moving on by a section changes nothing but that list. The first two
 *      sections of a frame go to the packet buffer of the summon's own, the rest to the battle's. The screen's distance is 256 meanwhile.
 * Entry: the tunnel's matrix, how far along it the camera is, what is added to the distance, how many sections, which of the three models.
 * Exit: the packet pointers move on.
 */
void DrawKnightsTunnel(MATRIX *matrix, s32 distance, s32 offset, s32 sections, s32 kind)
{
    TunnelDrawRequest *request;
    MATRIX placed;
    s32 screen;
    s32 place;
    s32 within;
    s32 i;
    s32 j;

    switch (kind) {
    case 0:
        request = &tunnel_request_a;
        break;
    case 1:
        request = &tunnel_request_b;
        break;
    default:
        request = &tunnel_request_c;
        break;
    }
    within = distance % (2 * SECTION_LENGTH);
    if (within < SECTION_LENGTH) {
        request->model.flags &= ~TURNED_OVER;
        request->model.textureScroll = request->model.textureScroll & 0xFF;
    } else {
        within -= SECTION_LENGTH;
        request->model.flags |= TURNED_OVER;
        request->model.textureScroll = (request->model.textureScroll & 0xFF) | TURNED_OVER;
    }
    tunnel_place.t[0] = tunnel_place.t[1] = 0;
    tunnel_place.t[2] = within + offset;
    place = 0;
    screen = ReadGeomScreen();
    SetGeomScreen(256);
    CompMatrix(matrix, &tunnel_place, &placed);
    SetRotMatrix(&placed);
    SetTransMatrix(&placed);
    for (i = 0; i < TUNNEL_POINTS; i++) {
        tunnel_section_places[i].vx = tunnel_section_places[i].vy = tunnel_section_places[i].vz = 0;
    }
    for (i = 0; i < sections; i++) {
        if (kind < TUNNEL_OF_QUADS) {
            if (tunnel_sections_drawn >= 2) {
                battle_packet_pointer = DrawScatteredModel(&request->model, &battle_frame->depths[0xFFE], 0, battle_packet_pointer);
            } else {
                tunnel_packet_pointer = DrawScatteredModel(&request->model, &battle_frame->depths[0xFFE], 0, tunnel_packet_pointer);
            }
        } else {
            if (tunnel_sections_drawn >= 2) {
                battle_packet_pointer = DrawKnightsTunnelSection(request, &battle_frame->depths[0xFFE], 0, battle_packet_pointer);
            } else {
                tunnel_packet_pointer = DrawKnightsTunnelSection(request, &battle_frame->depths[0xFFE], 0, tunnel_packet_pointer);
            }
        }
        place += SECTION_LENGTH;
        request->model.flags ^= TURNED_OVER;
        request->model.textureScroll ^= TURNED_OVER;
        for (j = 0; j < TUNNEL_POINTS; j++) {
            tunnel_section_places[j].vz = place;
        }
        tunnel_sections_drawn++;
    }
    SetGeomScreen(screen);
}

/*
 * @routine m_knights 801BB270 RunKnightsTunnel
 * WHAT IT DOES: Runs a flight through the tunnel.
 * HOW: The colour the distance fades to grows out of black, stays, and falls back to black. The tunnel turns by the same step in each frame, and
 *      the way along it is the frame times the speed. The middle of the picture lies at 160, 83 while it is drawn.
 * Entry: nothing; the running task holds the tunnel. Exit: the packet pointers move on.
 */
void RunKnightsTunnel(void)
{
    TunnelTask *task;
    Tunnel *tunnel;
    s32 frame;
    s32 part;

    task = (TunnelTask *)&effect_tasks[current_effect_task];
    tunnel = task->tunnel;
    RotMatrixYXZ(&tunnel->turn, &tunnel_frame_work->matrix);
    ScaleMatrix(&tunnel_frame_work->matrix, &tunnel->scale);
    frame = task->frame;
    if (frame < tunnel->framesIn) {
        part = (frame << 12) / tunnel->framesIn;
        SetFarColor(0, 0, 0);
        DpqColor(&tunnel->colour, 0x1000 - part, &tunnel_frame_work->colour);
    } else {
        frame -= tunnel->framesIn;
        if (frame < tunnel->framesFull) {
            tunnel_frame_work->colour = tunnel->colour;
        } else {
            frame -= tunnel->framesFull;
            if (frame < tunnel->framesOut) {
                part = (frame << 12) / tunnel->framesOut;
                SetFarColor(0, 0, 0);
                DpqColor(&tunnel->colour, part, &tunnel_frame_work->colour);
            } else {
                task->state = -1;
                return;
            }
        }
    }
    tunnel_frame_work->matrix.t[0] = 0;
    tunnel_frame_work->matrix.t[1] = 0;
    tunnel_frame_work->matrix.t[2] = 256;
    SetFarColor(tunnel_frame_work->colour.r, tunnel_frame_work->colour.g, tunnel_frame_work->colour.b);
    ReadGeomOffset(&tunnel_frame_work->centerX, &tunnel_frame_work->centerY);
    SetGeomOffset(160, 83);
    DrawKnightsTunnel(&tunnel_frame_work->matrix, task->frame * tunnel->speed + tunnel->start, tunnel->offset, tunnel->sections, tunnel->kind);
    SetGeomOffset(tunnel_frame_work->centerX, tunnel_frame_work->centerY);
    if (!battle_paused) {
        tunnel->turn.vx += tunnel->turnStep.vx;
        tunnel->turn.vy += tunnel->turnStep.vy;
        tunnel->turn.vz += tunnel->turnStep.vz;
        task->frame++;
    }
}

/*
 * @routine m_knights 801BB500 StartKnightsTunnel
 * WHAT IT DOES: Starts a flight through the tunnel.
 * HOW: Takes a free task and gives it the tunnel, whose turn the task then changes in place.
 * Entry: the tunnel. Exit: nothing.
 */
void StartKnightsTunnel(Tunnel *tunnel)
{
    ((TunnelTask *)&effect_tasks[StartEffectTask(RunKnightsTunnel)])->tunnel = tunnel;
}
