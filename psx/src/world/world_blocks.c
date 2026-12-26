/* The world map's loading of map sections, its frame, and small switches of the map's main loop. */
#include "world_models.h"

/* A section of the map in memory. */
typedef struct Section {
    struct Section *next;
    s16 number;
    s16 pad;
} Section;

/* A section that is wanted and not in memory yet. */
typedef struct Wanted {
    struct Wanted *next;
    s32 number;
} Wanted;

/* A block in the list of blocks in view. */
typedef struct Block {
    struct Block *next;
    s32 unk04, unk08, unk0C;
    s16 x, z;
    s32 unk14;
} Block;

typedef struct {
    s32 unk00, unk04, unk08;
    SVECTOR *points;
} Mesh;

typedef struct {
    s32 sector;
    s32 size;
} DiscFile;

#define SECTION_BYTES 0xB800
#define SECTION_SECTORS 92

extern s32 chocobo_path_is_asked;
extern s32 world_ground_is_searched;
extern Mesh *world_player_mesh;
extern u8 *world_mesh_triangle;
extern s32 world_place_check;
extern s32 worldStepOutDistance;
extern s32 world_wide_tries;
extern Block *ready_meshes;
extern s32 world_loading_on;
extern s32 section_being_read;
extern s32 section_read_ticks;
extern s32 section_wait_frames;
extern s32 world_story_step;
extern Section *unread_sections;
extern Section *free_sections;
extern Section *ready_sections;
extern Wanted *wanted_sections;
extern Wanted *free_wanted_sections;
extern Section world_section_places[9];
extern u8 *worldBlockBuffer;
extern s32 world_near_depth;
extern s32 world_fog_start;
extern u8 world_sections_across[4];
extern u8 world_sections_down[4];
extern DiscFile world_first_section_files[4];

void ResetWorldBlockSlots(void);
void ResetWorldUnpackQueue(void);
void ResetWorldMeshes(void);
void DiscStop(void);
void ReportWorldError(s32);
void SelectPlayerEntity(void);
void GetPlayerEntityPosition(VECTOR *);
void GetPlayerEntityLastPosition(VECTOR *);
void RotateWorldOffset(SVECTOR *, s16);
void RequestWorldBlocksAround(VECTOR *);
void RequestWorldMeshesAround(VECTOR *, s16);
void GetWorldMeshPlace(VECTOR *, SVECTOR *, s16 *, s16 *);
void ReadNearestWorldBlock(s16, s16);
void FinishReadWorldBlock(void);
void UnpackWorldMeshes(void);
s16 CountPendingWorldBlocks(void);
void SetWorldLoadWait(s32);
s32 GetWorldDismountStep(void);
void StepOffVehicle(s32);
s32 GetWorldMapKind(void);
void DrawWorldGround(VECTOR *, VECTOR *, VECTOR *, s16);
s32 ShowsWorldPositionText(void);
void DiscRead(s32, s32, u8 *, s32);
s32 DiscStep(void);

/*
 * @routine world 800A7E7C GetWorldBridgeHold
 * WHAT IT DOES: Gives the number SetWorldBridgeHold keeps.
 * HOW: Reads world_wide_tries.
 * Entry: nothing. Exit: the number.
 */
s32 GetWorldBridgeHold(void)
{
    return world_wide_tries;
}

/*
 * @routine world 800A7E8C SetWorldBridgeHold
 * WHAT IT DOES: Keeps a number for the world map's main loop.
 * HOW: Writes world_wide_tries.
 * Entry: the number. Exit: nothing.
 */
void SetWorldBridgeHold(s32 number)
{
    world_wide_tries = number;
}

/*
 * @routine world 800A7E9C DrawWorldPositionText
 * WHAT IT DOES: Nothing. The frame calls it when ShowsWorldPositionText says so.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing.
 */
void DrawWorldPositionText(void)
{
}

/*
 * @routine world 800A7EA4 ResetWorldBlocks
 * WHAT IT DOES: Sets the loading of the world map up.
 * HOW: Prepares the lists of sections, blocks and meshes, then clears the switches. Loading is on.
 * Entry: nothing. Exit: the globals of the loading are set.
 */
void ResetWorldBlocks(void)
{
    ResetWorldBlockSlots();
    ResetWorldUnpackQueue();
    ResetWorldMeshes();
    chocobo_path_is_asked = 0;
    world_ground_is_searched = 0;
    world_player_mesh = 0;
    world_mesh_triangle = 0;
    world_loading_on = 1;
    world_place_check = 0;
    worldStepOutDistance = 0;
    world_wide_tries = 0;
}

/*
 * @routine world 800A7F38 CancelWorldBlockLoad
 * WHAT IT DOES: Stops the loading of map sections and gives up the one that is being read.
 * HOW: Only when a read has lasted five ticks a frame: ends it, takes its section out of the list of
 *      sections that are read and puts it back with the free ones. Error 13 when it is not in the list.
 * Entry: nothing. Exit: loading is off; no section is being read.
 */
void CancelWorldBlockLoad(void)
{
    Section *last;
    Section *section;

    world_loading_on = 0;
    if (section_being_read >= 0 && section_read_ticks >= worldFrameStep * 5) {
        DiscStop();
        last = NULL;
        for (section = unread_sections; section && section != &world_section_places[section_being_read]; section = section->next) {
            last = section;
        }
        if (!section) {
            ReportWorldError(13);
        }
        if (last) {
            last->next = section->next;
        } else {
            unread_sections = section->next;
        }
        section->next = free_sections;
        free_sections = section;
        section_read_ticks = 0;
        section_being_read = -1;
    }
}

/*
 * @routine world 800A8048 AllowWorldBlockLoad
 * WHAT IT DOES: Lets the loading of map sections go on.
 * HOW: Sets the switch world_loading_on.
 * Entry: nothing. Exit: nothing.
 */
void AllowWorldBlockLoad(void)
{
    world_loading_on = 1;
}

/*
 * @routine world 800A805C IsWorldBlockLoadAllowed
 * WHAT IT DOES: Says whether map sections may be loaded. Nothing is known to call it.
 * HOW: Reads the switch world_loading_on.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsWorldBlockLoadAllowed(void)
{
    return world_loading_on;
}

/*
 * @routine world 800A806C UpdateWorldBlocks
 * WHAT IT DOES: Does one frame of the world map's ground: loads what is ahead, then draws.
 * HOW: Takes a point 0x2000 ahead of the player, in the map's ring, and has the sections and blocks round it
 *      loaded. When more than two sections wait for 300 frames it calls SetWorldLoadWait with 1, and with 4 when
 *      that is over. Then it sets the light's mode and draws. The Japanese release only counts the frames.
 * Entry: the view's turn, and whether to draw. Exit: nothing.
 */
void UpdateWorldBlocks(s16 turn, s32 draw)
{
    VECTOR pos;
    VECTOR now;
    VECTOR before;
    SVECTOR ahead;
    VECTOR place;
    s16 x, z;
#ifndef JAPAN
    s32 waited;
#endif

    SelectPlayerEntity();
    GetPlayerEntityPosition(&pos);
    GetPlayerEntityLastPosition(&before);
    if (world_loading_on) {
        ahead.vx = ahead.vy = 0;
        ahead.vz = -0x2000;
        RotateWorldOffset(&ahead, -turn);
        place.vx = pos.vx + ahead.vx;
        place.vy = pos.vy;
        place.vz = pos.vz + ahead.vz;
        if (place.vx < 0) {
            place.vx += MAP_WIDTH;
        } else if (place.vx >= MAP_WIDTH) {
            place.vx -= MAP_WIDTH;
        }
        if (place.vz < 0) {
            place.vz += MAP_DEPTH;
        } else if (place.vz >= MAP_DEPTH) {
            place.vz -= MAP_DEPTH;
        }
        RequestWorldBlocksAround(&place);
        RequestWorldMeshesAround(&pos, turn);
        GetWorldMeshPlace(&place, NULL, &x, &z);
        ReadNearestWorldBlock(x, z);
        FinishReadWorldBlock();
        UnpackWorldMeshes();
#ifndef JAPAN
        waited = section_wait_frames;
#endif
        section_wait_frames = CountPendingWorldBlocks() > 2 ? section_wait_frames + 1 : 0;
#ifndef JAPAN
        if (waited < 300 && section_wait_frames >= 300) {
            SetWorldLoadWait(1);
        } else if (waited >= 300 && !section_wait_frames) {
            SetWorldLoadWait(4);
        }
#endif
    }
    if (GetWorldDismountStep() == 2) {
        StepOffVehicle(0);
    } else if (world_place_check == 1) {
        StepOffVehicle(worldStepOutDistance);
    }
    GetPlayerEntityPosition(&now);
    world_near_depth = 5500;
    world_fog_start = GetWorldMapKind() == 2 ? 16000 : 0;
    if (draw) {
        DrawWorldGround(&before, &pos, &now, turn);
    }
    if (ShowsWorldPositionText()) {
        DrawWorldPositionText();
    }
}

/*
 * @routine world 800A82DC RequestChocoboPath
 * WHAT IT DOES: Sets a switch of the world map's loading.
 * HOW: Writes 1 to chocobo_path_is_asked. A script and the change of the model the player has use it.
 * Entry: nothing. Exit: nothing.
 */
void RequestChocoboPath(void)
{
    chocobo_path_is_asked = 1;
}

/*
 * @routine world 800A82F0 IsWorldGroundFound
 * WHAT IT DOES: Gives a switch of the world map's loading.
 * HOW: Reads world_ground_is_searched.
 * Entry: nothing. Exit: the switch.
 */
s32 IsWorldGroundFound(void)
{
    return world_ground_is_searched;
}

/*
 * @routine world 800A8300 IsWorldMeshLoaded
 * WHAT IT DOES: Says whether a block of the map is in view.
 * HOW: Looks for it in the list at ready_meshes.
 * Entry: the block's column and row. Exit: 1 or 0.
 */
s32 IsWorldMeshLoaded(s16 x, s16 z)
{
    Block *block;

    for (block = ready_meshes; block && (block->x != x || block->z != z); block = block->next) {
    }
    return block != NULL;
}

/*
 * @routine world 800A835C LoadFirstWorldBlocks
 * WHAT IT DOES: Loads the four map sections round the player before the map appears.
 * HOW: Finds the section up and to the left. The part of the main map the story has changed stands in the file
 *      behind the 63 others and replaces them. Reads four sections at once and waits for the end. The
 *      sections follow each other in the file so that any two by two neighbours are given their numbers here.
 * Entry: nothing. Exit: the four sections are in memory and in the list of those that are ready.
 */
void LoadFirstWorldBlocks(void)
{
    VECTOR pos;
    s32 map;
    s32 x, z;
    s32 number;
    s32 i, j;

    GetPlayerEntityPosition(&pos);
    x = (pos.vx - 0x4000) >> 15;
    z = (pos.vz - 0x4000) >> 15;
    map = GetWorldMapKind();
    if (map == 2) {
        x -= 3;
        z -= 2;
    }
    if (x < 0) {
        x += world_sections_across[map];
    }
    if (z < 0) {
        z += world_sections_down[map];
    }
    number = world_sections_across[map] * z + x;
    if (map == 0) {
        if (world_story_step > 0 && x >= 4 && x <= 5 && z >= 4 && z <= 5) {
            number = (z - 4) * 2 + x - 4 + 63;
        }
        if (world_story_step > 1 && x >= 4 && x <= 6 && z >= 3 && z <= 4) {
            number = (z - 3) * 3 + x - 4 + 67;
        }
        if (world_story_step > 2 && x >= 5 && x <= 6 && z >= 5) {
            number = z * 2 + x + 58;
        }
        if (world_story_step > 3 && x >= 1 && x <= 3 && z >= 4 && z <= 5) {
            number = (z - 4) * 3 + x - 1 + 77;
        }
    }
    DiscRead(world_first_section_files[map].sector + number * SECTION_SECTORS, SECTION_BYTES * 4, worldBlockBuffer, 0);
    while (DiscStep()) {
    }
    free_sections = &world_section_places[4];
    ready_sections = &world_section_places[0];
    world_section_places[3].next = NULL;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            world_section_places[i * 2 + j].number = map == 2 ? ((z + i) % 4 + 2) * 9 + (x + j) % 3 + 3
                : map == 3 ? ((z + i) & 1) * 9 + ((x + j) & 1) : (z + i) % 7 * 9 + (x + j) % 9;
        }
    }
}

/*
 * @routine world 800A86C4 FreeWorldBlockSlotsFrom
 * WHAT IT DOES: Gives the memory of the last map sections to something else.
 * HOW: Loading must be off, or it is error 14. Empties the lists of what is wanted and of what is read, and
 *      takes every section from the given one on out of the list of those that are ready.
 * Entry: the first section that is given up. Exit: the address of its memory.
 */
u8 *FreeWorldBlockSlotsFrom(s16 first)
{
    Wanted *last_wanted;
    Wanted *wanted;
    Section *last;
    Section *section;

    if (world_loading_on) {
        ReportWorldError(14);
    }
    last_wanted = NULL;
    for (wanted = wanted_sections; wanted; wanted = wanted->next) {
        last_wanted = wanted;
    }
    if (last_wanted) {
        last_wanted->next = free_wanted_sections;
        free_wanted_sections = wanted_sections;
        wanted_sections = NULL;
    }
    last = NULL;
    for (section = unread_sections; section; section = section->next) {
        last = section;
    }
    if (last) {
        last->next = free_sections;
        free_sections = unread_sections;
        unread_sections = NULL;
    }
    last = NULL;
    section = ready_sections;
    while (section) {
        if (section >= &world_section_places[first]) {
            if (last) {
                last->next = section->next;
            } else {
                ready_sections = section->next;
            }
            section->next = free_sections;
            free_sections = section;
            section = last ? last->next : ready_sections;
        } else {
            last = section;
            section = section->next;
        }
    }
    return worldBlockBuffer + first * SECTION_BYTES;
}

/*
 * @routine world 800A886C SetWorldStepOut
 * WHAT IT DOES: Sets the state world_place_check to 2 and keeps a number with it.
 * HOW: The frame uses the number only while the state is 1.
 * Entry: the number. Exit: nothing.
 */
void SetWorldStepOut(s32 number)
{
    world_place_check = 2;
    worldStepOutDistance = number;
}

/*
 * @routine world 800A8888 SetWorldChangeStage
 * WHAT IT DOES: Says how far the story has changed the main map.
 * HOW: Writes world_story_step. Each step of 1 to 4 replaces some sections by others.
 * Entry: the step. Exit: nothing.
 */
void SetWorldChangeStage(s32 step)
{
    world_story_step = step;
}

/*
 * @routine world 800A8898 GetPlayerGroundNormal
 * WHAT IT DOES: Gives the slope of the ground below the player.
 * HOW: Adds the three vectors the found triangle names. world_player_mesh is its mesh.
 * Entry: where to put the sum. Exit: nothing.
 */
void GetPlayerGroundNormal(VECTOR *slope)
{
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;

    a = &world_player_mesh->points[world_mesh_triangle[0]];
    b = &world_player_mesh->points[world_mesh_triangle[1]];
    c = &world_player_mesh->points[world_mesh_triangle[2]];
    slope->vx = a->vx + b->vx + c->vx;
    slope->vy = a->vy + b->vy + c->vy;
    slope->vz = a->vz + b->vz + c->vz;
}
