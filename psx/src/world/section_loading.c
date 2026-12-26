/* The sections of the world map: which are needed, which of the places in memory they get, and their reading from the disc. */
#include "world_sections.h"

#define SECTION_MEMORY ((u8 *)0x80156000)
#define WANTED_COUNT 20

/* How many ticks a read may take before the game waits for its end. */
#define READ_TICKS (worldFrameStep * 5)

extern Wanted wanted_section_records[WANTED_COUNT];
extern Wanted *wanted_sections;
extern s32 section_read_ticks;
extern s32 section_wait_frames;
extern s32 section_file_number;
extern s32 section_being_read;
extern s32 world_story_step;
extern DiscFile world_section_files[];

s32 DiscRead(s32, s32, u8 *, void (*)(void));
s32 DiscStep(void);
s32 ClaimWorldLoader(s32);
void ReleaseWorldLoader(s32);

Section *TakeWorldBlockSlot(void);
void ReadWorldBlock(Wanted *);
void MarkWorldBlockRead(void);

/*
 * @routine world 800A4DDC ResetWorldBlockSlots
 * WHAT IT DOES: Sets the loading of map sections up.
 * HOW: Chains the eight places for sections and the twenty records for wanted ones to their lists of free ones. The
 *      other lists are empty and nothing is being read.
 * Entry: nothing. Exit: the lists are ready.
 */
void ResetWorldBlockSlots(void)
{
    s16 i;

    worldBlockBuffer = SECTION_MEMORY;
    for (i = 0; i < SECTION_COUNT; i++) {
        world_section_places[i].next = &world_section_places[i + 1];
    }
    world_section_places[i].next = NULL;
    free_sections = &world_section_places[0];
    ready_sections = unread_sections = NULL;
    for (i = 0; i < WANTED_COUNT - 1; i++) {
        wanted_section_records[i].next = &wanted_section_records[i + 1];
    }
    wanted_section_records[i].next = NULL;
    free_wanted_sections = &wanted_section_records[0];
    wanted_sections = NULL;
    section_read_ticks = 0;
    section_wait_frames = 0;
    section_file_number = 0;
    section_being_read = -1;
    world_story_step = 0;
}

/*
 * @routine world 800A4F08 GetWorldBlockNumber
 * WHAT IT DOES: Gives the number of the section at a column and row.
 * HOW: The map is 9 by 7 sections and has no edge, so a place outside comes in again on the other side.
 * Entry: the column and the row. Exit: the number.
 */
s16 GetWorldBlockNumber(s16 column, s16 row)
{
    if (column < 0) {
        column += SECTION_COLUMNS;
    }
    if (column >= SECTION_COLUMNS) {
        column -= SECTION_COLUMNS;
    }
    if (row < 0) {
        row += SECTION_ROWS;
    }
    if (row >= SECTION_ROWS) {
        row -= SECTION_ROWS;
    }
    return column + row * SECTION_COLUMNS;
}

/*
 * @routine world 800A4F78 RequestWorldBlocksAround
 * WHAT IT DOES: Asks for the sections round a place that are not in memory.
 * HOW: Makes a list of the sections within half a section of the place. Those that are ready are taken off it and
 *      come to the front of the ready ones, so that they are kept longest. Those already being read are taken
 *      off too. What is left gets a place in memory.
 * Entry: the place, in front of the player. Exit: nothing.
 */
void RequestWorldBlocksAround(VECTOR *place)
{
    s32 west;
    s32 north;
    s32 east;
    s32 south;
    s32 row;
    s32 column;
    Wanted *needed;
    Wanted *wanted;
    Wanted *before;
    Section *last;
    Section *section;

    west = (place->vx - 0x4000) / SECTION_SIZE;
    north = (place->vz - 0x4000) / SECTION_SIZE;
    east = (place->vx + 0x4000) / SECTION_SIZE;
    south = (place->vz + 0x4000) / SECTION_SIZE;
    needed = NULL;
    for (row = north; row <= south; row++) {
        for (column = west; column <= east; column++) {
            wanted = free_wanted_sections;
            if (wanted == NULL) {
                ReportWorldError(10);
            }
            free_wanted_sections = wanted->next;
            wanted->next = needed;
            needed = wanted;
            wanted->number = GetWorldBlockNumber(column, row);
        }
    }
    last = NULL;
    section = ready_sections;
    while (section != NULL) {
        before = NULL;
        for (wanted = needed; wanted != NULL && wanted->number != section->number; wanted = wanted->next) {
            before = wanted;
        }
        if (wanted != NULL) {
            if (before != NULL) {
                before->next = wanted->next;
            } else {
                needed = wanted->next;
            }
            wanted->next = free_wanted_sections;
            free_wanted_sections = wanted;
            if (last != NULL) {
                last->next = section->next;
                section->next = ready_sections;
                ready_sections = section;
                section = last->next;
            } else {
                last = section;
                section = section->next;
            }
        } else {
            last = section;
            section = section->next;
        }
    }
    for (section = unread_sections; section != NULL; section = section->next) {
        before = NULL;
        for (wanted = needed; wanted != NULL && wanted->number != section->number; wanted = wanted->next) {
            before = wanted;
        }
        if (wanted != NULL) {
            if (before != NULL) {
                before->next = wanted->next;
            } else {
                needed = wanted->next;
            }
            wanted->next = free_wanted_sections;
            free_wanted_sections = wanted;
        }
    }
    for (wanted = needed; wanted != NULL; wanted = QueueWorldBlockRequest(wanted)) {
    }
}

/*
 * @routine world 800A5208 QueueWorldBlockRequest
 * WHAT IT DOES: Gives a wanted section its place in memory.
 * HOW: With a place it goes into the list of those to be read. Without one its record is free again.
 * Entry: the wanted section. Exit: the one that followed it.
 */
Wanted *QueueWorldBlockRequest(Wanted *wanted)
{
    Wanted *next;
    Section *section;

    section = TakeWorldBlockSlot();
    if (section != NULL) {
        wanted->slot = section - world_section_places;
        world_section_places[wanted->slot].number = wanted->number;
        next = wanted->next;
        wanted->next = wanted_sections;
        wanted_sections = wanted;
    } else {
        next = wanted->next;
        wanted->next = free_wanted_sections;
        free_wanted_sections = wanted;
    }
    return next;
}

/*
 * @routine world 800A52A4 TakeWorldBlockSlot
 * WHAT IT DOES: Finds a place in memory for a section.
 * HOW: Takes a free one, else the last of the ready ones, which was not needed for the longest time. The only
 *      ready one is never taken. The place goes into the list of those being read.
 * Entry: nothing. Exit: the place, or NULL.
 */
Section *TakeWorldBlockSlot(void)
{
    Section *before;
    Section *section;

    if (free_sections != NULL) {
        section = free_sections;
        free_sections = section->next;
    } else {
        section = ready_sections;
        if (section != NULL) {
            before = NULL;
            while (section->next != NULL) {
                before = section;
                section = section->next;
            }
            if (before != NULL) {
                before->next = NULL;
            } else {
                section = NULL;
            }
        }
    }
    if (section != NULL) {
        section->next = unread_sections;
        unread_sections = section;
    }
    return section;
}

/*
 * @routine world 800A5348 TakeWorldBlockRequest
 * WHAT IT DOES: Starts the reading of a wanted section.
 * HOW: Takes its record out of the list, starts the read and frees the record.
 * Entry: the record, and the one before it or NULL. Exit: nothing.
 */
void TakeWorldBlockRequest(Wanted *wanted, Wanted *before)
{
    if (before != NULL) {
        before->next = wanted->next;
    } else {
        wanted_sections = wanted->next;
    }
    ReadWorldBlock(wanted);
    wanted->next = free_wanted_sections;
    free_wanted_sections = wanted;
}

/*
 * @routine world 800A53A8 ReadNearestWorldBlock
 * WHAT IT DOES: Chooses the next section to read.
 * HOW: When nothing is being read and the disc is free, the wanted section nearest to a place is taken. The map
 *      has no edge, so the shorter way round counts. The number is split by 4 and not by 9, and the column
 *      and row it is compared with are those of a mesh, so the choice is not really the nearest.
 * Entry: the column and row of the mesh in front of the player. Exit: nothing.
 */
void ReadNearestWorldBlock(s16 column, s16 row)
{
    Wanted *best_before;
    Wanted *best;
    Wanted *before;
    Wanted *wanted;
    s32 nearest;
    s32 x;
    s32 z;
    s32 away_x;
    s32 away_z;
    s32 away;

    if (section_read_ticks == 0 && wanted_sections != NULL && ClaimWorldLoader(0)) {
        best = best_before = NULL;
        nearest = 0x7FFF;
        before = NULL;
        for (wanted = wanted_sections; wanted != NULL; wanted = wanted->next) {
            z = wanted->number / 4;
            x = wanted->number - z * 4;
            away_x = ABS(x - column);
            if (away_x > MESH_COLUMNS / 2) {
                away_x = MESH_COLUMNS - away_x;
            }
            away_z = ABS(z - row);
            if (away_z > MESH_ROWS / 2) {
                away_z = MESH_ROWS - away_z;
            }
            away = away_x + away_z;
            if (away < nearest) {
                nearest = away;
                best = wanted;
                best_before = before;
            }
            before = wanted;
        }
        if (best == NULL) {
            ReportWorldError(34);
        }
        TakeWorldBlockRequest(best, best_before);
    }
}

/*
 * @routine world 800A54F0 ReadWorldBlock
 * WHAT IT DOES: Reads a section of the map from the disc.
 * HOW: On the overworld six sections have other versions behind the 63 of the map, by how far the story is. The
 *      file under water has only 3 by 4 sections and the snowfield's 2 by 2, so column and row are brought
 *      down to those. The read ends in MarkWorldBlockRead.
 * Entry: the wanted section with its place. Exit: section_being_read names the place while the read lasts.
 */
void ReadWorldBlock(Wanted *wanted)
{
    s32 map;
    s32 place;
    s32 row;
    s32 column;

    map = GetWorldMapKind();
    section_file_number = map == MAP_OVERWORLD
        ? world_story_step > 0 && wanted->number == 50 ? 63
            : world_story_step > 1 && wanted->number == 41 ? 64
            : world_story_step > 1 && wanted->number == 42 ? 65
            : world_story_step > 2 && wanted->number == 60 ? 66
            : world_story_step > 3 && wanted->number == 47 ? 67
            : world_story_step > 3 && wanted->number == 48 ? 68
            : wanted->number
        : wanted->number;
    place = section_file_number;
    if (map == MAP_UNDERWATER) {
        row = section_file_number / SECTION_COLUMNS - 2;
        if (row < 0) {
            row += 4;
        } else if (row > 3) {
            row -= 4;
        }
        column = section_file_number % SECTION_COLUMNS - 3;
        if (column < 0) {
            column += 3;
        } else if (column > 2) {
            column -= 3;
        }
        place = row * 3 + column;
    } else if (map == MAP_SNOWFIELD) {
        row = section_file_number / SECTION_COLUMNS;
        if (row >= 3) {
            row -= 7;
        }
        if (row < 0) {
            row += 2;
        } else if (row > 1) {
            row -= 2;
        }
        column = section_file_number % SECTION_COLUMNS;
        if (column >= 4) {
            column -= 9;
        }
        if (column < 0) {
            column += 2;
        } else if (column > 1) {
            column -= 2;
        }
        place = row * 2 + column;
    }
    DiscRead(world_section_files[map].sector + place * SECTION_SECTORS, SECTION_BYTES,
        worldBlockBuffer + wanted->slot * SECTION_BYTES, MarkWorldBlockRead);
    DiscStep();
    section_read_ticks = READ_TICKS;
    section_being_read = wanted->slot;
}

/*
 * @routine world 800A57C8 FinishReadWorldBlock
 * WHAT IT DOES: Looks after the read of a section, once a frame.
 * HOW: While the read lasts the disc's routine gets its turn. When it is done the section goes to the ready ones,
 *      and the meshes that wait for it are asked for. Then the count of ticks runs down to 0, which lets
 *      the next read start.
 * Entry: nothing. Exit: nothing.
 */
void FinishReadWorldBlock(void)
{
    Section *before;
    Section *section;

    if (section_read_ticks >= READ_TICKS) {
        DiscStep();
    }
    if (section_read_ticks < READ_TICKS && section_being_read >= 0) {
        before = NULL;
        for (section = unread_sections; section != NULL && section != &world_section_places[section_being_read]; section = section->next) {
            before = section;
        }
        if (section == NULL) {
            ReportWorldError(11);
        }
        if (before != NULL) {
            before->next = section->next;
        } else {
            unread_sections = section->next;
        }
        section->next = ready_sections;
        ready_sections = section;
        QueueWorldBlockMeshes(section);
        section_being_read = -1;
    }
    section_read_ticks -= section_read_ticks && section_read_ticks < READ_TICKS;
}

/*
 * @routine world 800A5924 MarkWorldBlockRead
 * WHAT IT DOES: Marks the read of a section as done. The disc's routine calls it.
 * HOW: Takes one from the count of ticks, which is the sign of the end, and gives the disc back.
 * Entry: nothing. Exit: nothing.
 */
void MarkWorldBlockRead(void)
{
    if (section_being_read >= 0) {
        section_read_ticks = READ_TICKS - 1;
        ReleaseWorldLoader(0);
    }
}

/*
 * @routine world 800A5970 CountPendingWorldBlocks
 * WHAT IT DOES: Counts the sections that have a place and are not read yet.
 * HOW: Goes through the list.
 * Entry: nothing. Exit: how many.
 */
s16 CountPendingWorldBlocks(void)
{
    s32 count;
    Section *section;

    count = 0;
    for (section = unread_sections; section != NULL; section = section->next) {
        count++;
    }
    return count;
}
