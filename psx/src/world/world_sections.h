/* The lists of the sections of the map in memory. A section is a square of four by four meshes, 0x8000 on a side. */
#ifndef WORLD_SECTIONS_H
#define WORLD_SECTIONS_H

#include "world_map.h"

#define SECTION_BYTES 0xB800
#define SECTION_SECTORS 23
#define SECTION_COUNT 8
#define SECTION_COLUMNS 9
#define SECTION_ROWS 7
#define SECTION_SIZE 0x8000

/* A place in memory for one section. */
typedef struct Section {
    struct Section *next;
    s16 number;                 /* 04: its row on the map times 9, and its column */
    s16 unk06;
} Section;

/* A section that is needed. */
typedef struct Wanted {
    struct Wanted *next;
    s16 number;                 /* 04 */
    s16 slot;                   /* 06: which of the places it is read into */
} Wanted;

extern u8 *worldBlockBuffer;
extern Section world_section_places[SECTION_COUNT + 1];
extern Section *free_sections;
extern Section *ready_sections;
extern Section *unread_sections;
extern Wanted *free_wanted_sections;

/* The section a mesh lies in. */
#define SECTION_OF(column, row) (((row) >> 2) * SECTION_COLUMNS + ((column) >> 2))

Wanted *QueueWorldBlockRequest(Wanted *);
void QueueWorldBlockMeshes(Section *);

#endif
