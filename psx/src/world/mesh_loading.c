/* The meshes of the world map: which ones round the player are needed, and their unpacking from the sections. */
#include "world_sections.h"

#define MESH_COUNT 32
#define REQUEST_COUNT 64
#define MESH_BYTES 0x1200
#define FRAMES_TO_WAIT 150
#define MOST_WAITING 16

/* A mesh that has its record and waits for its section. */
typedef struct Request {
    struct Request *next;
    WorldMesh *mesh;
} Request;

/* An unpacked mesh begins with its numbers. The triangles, the corners and the normals follow. */
typedef struct {
    s16 triangle_count;
    s16 vertex_count;
    WorldTriangle triangles[1];
} MeshData;

extern Request mesh_request_records[REQUEST_COUNT];
extern Request *mesh_requests;
extern Request *free_mesh_requests;
extern s32 first_meshes_are_done;
extern u8 unpacked_meshes[MESH_COUNT][MESH_BYTES];
extern WorldMesh world_mesh_records[MESH_COUNT];
extern WorldMesh *free_meshes;
extern WorldMesh *ready_meshes;
extern WorldMesh *waiting_meshes;

void OuterProduct12(VECTOR *, VECTOR *, VECTOR *);
void ForgetWorldMeshGround(s16, s16);

WorldMesh *TakeWorldMesh(void);

/*
 * @routine world 800A59A0 ResetWorldUnpackQueue
 * WHAT IT DOES: Sets the list of meshes that wait for their section up.
 * HOW: Chains the 64 records to the list of free ones.
 * Entry: nothing. Exit: the lists are ready.
 */
void ResetWorldUnpackQueue(void)
{
    s16 i;

    for (i = 0; i < REQUEST_COUNT - 1; i++) {
        mesh_request_records[i].next = &mesh_request_records[i + 1];
    }
    mesh_request_records[i].next = NULL;
    free_mesh_requests = &mesh_request_records[0];
    mesh_requests = NULL;
    first_meshes_are_done = 0;
}

/*
 * @routine world 800A5A20 FindLoadedWorldBlock
 * WHAT IT DOES: Finds a section among the ready ones.
 * HOW: The one found comes to the front of the list, so that its place is not soon taken for another.
 * Entry: the section's number. Exit: the section, or NULL.
 */
Section *FindLoadedWorldBlock(s16 number)
{
    Section *before;
    Section *section;

    before = NULL;
    for (section = ready_sections; section != NULL && section->number != number; section = section->next) {
        before = section;
    }
    if (section != NULL && before != NULL) {
        before->next = section->next;
        section->next = ready_sections;
        ready_sections = section;
    }
    return section;
}

/*
 * @routine world 800A5A94 IsWorldBlockPending
 * WHAT IT DOES: Tells whether a section already has a place and is still to be read.
 * HOW: Looks for its number in the list.
 * Entry: the section's number. Exit: 1 or 0.
 */
s32 IsWorldBlockPending(s16 number)
{
    Section *section;

    for (section = unread_sections; section != NULL && section->number != number; section = section->next) {
    }
    return section != NULL;
}

/*
 * @routine world 800A5AD8 QueueWorldMeshUnpack
 * WHAT IT DOES: Asks for a mesh to be unpacked.
 * HOW: Nothing happens when one for the same place is already asked for. Else a free record goes to the front of
 *      the list.
 * Entry: the mesh. Exit: nothing.
 */
void QueueWorldMeshUnpack(WorldMesh *mesh)
{
    Request *request;

    for (request = mesh_requests;
        request != NULL && (request->mesh->column != mesh->column || request->mesh->row != mesh->row);
        request = request->next) {
    }
    if (request == NULL) {
        if (free_mesh_requests == NULL) {
            ReportWorldError(22);
        }
        request = free_mesh_requests;
        free_mesh_requests = request->next;
        request->next = mesh_requests;
        mesh_requests = request;
        request->mesh = mesh;
    }
}

/*
 * @routine world 800A5B88 QueueWorldBlockMeshes
 * WHAT IT DOES: Asks for the waiting meshes of a section that has just been read.
 * HOW: Goes through the meshes that wait.
 * Entry: the section. Exit: nothing.
 */
void QueueWorldBlockMeshes(Section *section)
{
    WorldMesh *mesh;

    for (mesh = waiting_meshes; mesh != NULL; mesh = mesh->next) {
        if (SECTION_OF(mesh->column, mesh->row) == section->number) {
            QueueWorldMeshUnpack(mesh);
        }
    }
}

/*
 * @routine world 800A5C08 UnpackWorldMesh
 * WHAT IT DOES: Unpacks data.
 * HOW: The packed data begins with its length. A byte of flags follows for each eight parts, lowest bit first.
 *      1 is a byte as it stands. 0 is a copy of 3 to 18 bytes from the last 4096 written; what lies
 *      before the start counts as 0.
 * Entry: the packed data and where it goes. Exit: nothing.
 */
void UnpackWorldMesh(u8 *from, u8 *to)
{
    s32 bits;
    s32 flags;
    u8 *end;
    u8 *start;
    s32 back;
    s32 length;
    s32 written;
    u8 *stop;
    u8 *copy;

    bits = 0;
    end = from + *(s32 *)from + 3;
    from += 4;
    start = to;
    while (1) {
        if (bits == 0) {
            bits = 8;
            if (from >= end) {
                break;
            }
            flags = *from++;
        }
        if (flags & 1) {
            if (from >= end) {
                break;
            }
            *to++ = *from++;
        } else {
            if (from >= end) {
                break;
            }
            back = *from++;
            length = *from++;
            back |= (length & 0xF0) << 4;
            stop = to + (length & 0xF) + 3;
            written = to - start + 0xFEE;
            copy = to - ((written - back) & 0xFFF);
            while (copy < start) {
                *to++ = 0;
                copy++;
            }
            while (to < stop) {
                *to++ = *copy++;
            }
        }
        flags >>= 1;
        bits--;
    }
}

/*
 * @routine world 800A5D00 PrepareWorldMesh
 * WHAT IT DOES: Unpacks a mesh from its section.
 * HOW: A section begins with the offsets of its 16 meshes. Each mesh has its own memory of 0x1200 bytes, by the
 *      place of its record. The record gets the addresses of the triangles, the corners and the normals.
 * Entry: the mesh and the section. Exit: the mesh can be drawn.
 */
void PrepareWorldMesh(WorldMesh *mesh, Section *section)
{
    u32 *packed;
    MeshData *data;

    packed = (u32 *)(worldBlockBuffer + (section - world_section_places) * SECTION_BYTES);
    data = (MeshData *)unpacked_meshes[mesh - world_mesh_records];
    packed += packed[(mesh->row & 3) * 4 | mesh->column & 3] >> 2;
    UnpackWorldMesh((u8 *)packed, (u8 *)data);
    mesh->triangles = data->triangles;
    mesh->triangleCount = data->triangle_count;
    mesh->vertices = (SVECTOR *)(mesh->triangles + mesh->triangleCount);
    mesh->normals = mesh->vertices + data->vertex_count;
}

/*
 * @routine world 800A5E28 UnpackWorldMeshes
 * WHAT IT DOES: Unpacks the meshes asked for whose section is ready.
 * HOW: The mesh goes to the ready ones and its request is free again. The first time all are done in one call,
 *      after that one in each frame.
 * Entry: nothing. Exit: nothing.
 */
void UnpackWorldMeshes(void)
{
    Request *request;
    Section *section;
    WorldMesh *before;
    WorldMesh *mesh;
    s32 number;
    s32 is_done;

    for (is_done = 0; mesh_requests != NULL && !is_done; is_done = first_meshes_are_done) {
        request = mesh_requests;
        if (request->mesh == NULL) {
            ReportWorldError(12);
        }
        number = SECTION_OF(request->mesh->column, request->mesh->row);
        for (section = ready_sections; section != NULL && section->number != number; section = section->next) {
        }
        if (section != NULL) {
            PrepareWorldMesh(request->mesh, section);
            before = NULL;
            for (mesh = waiting_meshes; mesh != NULL && mesh != request->mesh; mesh = mesh->next) {
                before = mesh;
            }
            if (mesh == NULL) {
                ReportWorldError(23);
            }
            if (before != NULL) {
                before->next = mesh->next;
            } else {
                waiting_meshes = mesh->next;
            }
            mesh->next = ready_meshes;
            ready_meshes = mesh;
            mesh_requests = request->next;
            request->next = free_mesh_requests;
            free_mesh_requests = request;
        }
    }
    first_meshes_are_done = 1;
}

/*
 * @routine world 800A5FB4 DropOldWorldMeshes
 * WHAT IT DOES: Counts the meshes that wait for their section, and gives up those that wait too long.
 * HOW: Each gets one frame older. After 150 frames its record and its request are free again.
 * Entry: nothing. Exit: how many still wait.
 */
s32 DropOldWorldMeshes(void)
{
    s32 count;
    WorldMesh *before;
    WorldMesh *mesh;
    Request *last;
    Request *request;

    count = 0;
    before = NULL;
    mesh = waiting_meshes;
    while (mesh != NULL) {
        if (mesh->age++ >= FRAMES_TO_WAIT) {
            if (before != NULL) {
                before->next = mesh->next;
            } else {
                waiting_meshes = mesh->next;
            }
            mesh->next = free_meshes;
            free_meshes = mesh;
            last = NULL;
            for (request = mesh_requests; request != NULL && request->mesh != mesh; request = request->next) {
                last = request;
            }
            if (request != NULL) {
                if (last != NULL) {
                    last->next = request->next;
                } else {
                    mesh_requests = request->next;
                }
                request->next = free_mesh_requests;
                free_mesh_requests = request;
            }
            mesh = before != NULL ? before->next : waiting_meshes;
        } else {
            before = mesh;
            mesh = mesh->next;
            count++;
        }
    }
    return count;
}

/*
 * @routine world 800A60D8 ResetWorldMeshes
 * WHAT IT DOES: Sets the lists of meshes up.
 * HOW: Chains the 32 records to the list of free ones. None is ready and none waits.
 * Entry: nothing. Exit: the lists are ready.
 */
void ResetWorldMeshes(void)
{
    s16 i;

    for (i = 0; i < MESH_COUNT - 1; i++) {
        world_mesh_records[i].next = &world_mesh_records[i + 1];
    }
    world_mesh_records[i].next = NULL;
    free_meshes = &world_mesh_records[0];
    ready_meshes = waiting_meshes = NULL;
}

/*
 * @routine world 800A6168 FindVisibleWorldMeshes
 * WHAT IT DOES: Finds which of the 25 meshes round a place the view can see.
 * HOW: The nine nearest always count. Of the others, those between two lines count that go out from the place, 79
 *      degrees to the left and to the right of the view. The sign of the cross product tells the side.
 * Entry: the place, the angle of the view, and the table to fill, rows first. Exit: 1 for each mesh in view.
 */
void FindVisibleWorldMeshes(VECTOR *place, s16 turn, s32 (*in_view)[5])
{
    MATRIX view;
    SVECTOR ahead = {0, 0, -0x1000, 0};
    SVECTOR angles = {0, 0, 0, 0};
    VECTOR middle;
    VECTOR corner;
    VECTOR from_right;
    VECTOR from_left;
    VECTOR right;
    VECTOR left;
    VECTOR nothing = {0, 0, 0, 0};
    s32 flag;
    s16 x;
    s16 z;

    TransMatrix(&view, &nothing);
    SetTransMatrix(&view);
    angles.vy = -turn + 896;
    RotMatrix(&angles, &view);
    SetRotMatrix(&view);
    RotTrans(&ahead, &right, &flag);
    angles.vy = -turn - 896;
    RotMatrix(&angles, &view);
    SetRotMatrix(&view);
    RotTrans(&ahead, &left, &flag);
    middle.vx = (place->vx & (MESH_SIZE - 1)) - MESH_SIZE / 2;
    middle.vy = 0;
    middle.vz = (place->vz & (MESH_SIZE - 1)) - MESH_SIZE / 2;
    corner.vy = 0;
    for (z = -2; z <= 2; z++) {
        for (x = -2; x <= 2; x++) {
            if (ABS(x) <= 1 && ABS(z) <= 1) {
                in_view[z + 2][x + 2] = 1;
            } else {
                corner.vx = (x << 13) - middle.vx;
                corner.vz = (z << 13) - middle.vz;
                OuterProduct12(&right, &corner, &from_right);
                OuterProduct12(&left, &corner, &from_left);
                in_view[z + 2][x + 2] = from_right.vy < 0 && from_left.vy > 0;
            }
        }
    }
}

/*
 * @routine world 800A63FC GetWorldMeshOffset
 * WHAT IT DOES: Gives how far a mesh lies from a column and row, and whether that is within two.
 * HOW: The map has no edge, so the shorter way round counts.
 * Entry: the mesh, the column and row, and where the two distances go. Exit: 1 when both are at most 2.
 */
s32 GetWorldMeshOffset(WorldMesh *mesh, s16 column, s16 row, s16 *x, s16 *z)
{
    *x = mesh->column - column;
    if (*x > MESH_COLUMNS / 2) {
        *x -= MESH_COLUMNS;
    } else if (*x < -MESH_COLUMNS / 2) {
        *x += MESH_COLUMNS;
    }
    *z = mesh->row - row;
    if (*z > MESH_ROWS / 2) {
        *z -= MESH_ROWS;
    } else if (*z < -MESH_ROWS / 2) {
        *z += MESH_ROWS;
    }
    return ABS(*x) <= 2 && ABS(*z) <= 2;
}

/*
 * @routine world 800A64AC RequestWorldMeshesAround
 * WHAT IT DOES: Asks for the meshes round a place that the view can see and that are not there.
 * HOW: Not while 16 or more wait. The meshes in view that are ready or already wait are struck out. Each of the others
 *      gets a record. When its section is ready it is asked for at once. Else the section is asked for,
 *      unless it is already on its way.
 * Entry: the place and the angle of the view. Exit: nothing.
 */
void RequestWorldMeshesAround(VECTOR *place, s16 turn)
{
    s32 in_view[5][5];
    s16 home_column;
    s16 home_row;
    s16 x;
    s16 z;
    s16 column;
    s16 row;
    s16 number;
    WorldMesh *mesh;
    Wanted *wanted;

    if (DropOldWorldMeshes() < MOST_WAITING) {
        GetWorldMeshPlace(place, NULL, &home_column, &home_row);
        FindVisibleWorldMeshes(place, turn, in_view);
        for (mesh = ready_meshes; mesh != NULL; mesh = mesh->next) {
            if (GetWorldMeshOffset(mesh, home_column, home_row, &x, &z)) {
                in_view[z + 2][x + 2] = 0;
            }
        }
        for (mesh = waiting_meshes; mesh != NULL; mesh = mesh->next) {
            if (GetWorldMeshOffset(mesh, home_column, home_row, &x, &z)) {
                in_view[z + 2][x + 2] = 0;
            }
        }
        for (z = 0; z < 5; z++) {
            for (x = 0; x < 5; x++) {
                if (in_view[z][x]) {
                    column = x + home_column - 2;
                    if (column < 0) {
                        column += MESH_COLUMNS;
                    } else if (column >= MESH_COLUMNS) {
                        column -= MESH_COLUMNS;
                    }
                    row = z + home_row - 2;
                    if (row < 0) {
                        row += MESH_ROWS;
                    } else if (row >= MESH_ROWS) {
                        row -= MESH_ROWS;
                    }
                    mesh = TakeWorldMesh();
                    if (mesh != NULL) {
                        mesh->column = column;
                        mesh->row = row;
                        number = SECTION_OF(column, row);
                        if (FindLoadedWorldBlock(number)) {
                            QueueWorldMeshUnpack(mesh);
                        } else if (!IsWorldBlockPending(number)) {
                            if (free_wanted_sections == NULL) {
                                ReportWorldError(15);
                            }
                            wanted = free_wanted_sections;
                            free_wanted_sections = wanted->next;
                            wanted->number = number;
                            QueueWorldBlockRequest(wanted);
                        }
                    }
                }
            }
        }
    }
}

/*
 * @routine world 800A67A8 TakeWorldMesh
 * WHAT IT DOES: Finds a record for a mesh.
 * HOW: Takes a free one, else the last of the ready ones, which was not drawn for the longest time. The models
 *      forget the ground of a mesh that is given up. The record goes to those that wait.
 * Entry: nothing. Exit: the record, or NULL.
 */
WorldMesh *TakeWorldMesh(void)
{
    WorldMesh *before;
    WorldMesh *mesh;

    mesh = NULL;
    if (free_meshes != NULL) {
        mesh = free_meshes;
        free_meshes = mesh->next;
    } else if (ready_meshes != NULL) {
        before = NULL;
        for (mesh = ready_meshes; mesh->next != NULL; mesh = mesh->next) {
            before = mesh;
        }
        if (before != NULL) {
            before->next = NULL;
        } else {
            ready_meshes = NULL;
        }
        ForgetWorldMeshGround(mesh->column, mesh->row);
    }
    if (mesh != NULL) {
        mesh->next = waiting_meshes;
        waiting_meshes = mesh;
        mesh->age = 0;
    }
    return mesh;
}
