/* The field's files on the disc: those of the field that begins, and the pictures of the next one, read ahead. */
#include "ff7.h"
#include "field_loop.h"

#define FILE_PLACE ((void *)0x80114FE4)
#define PICTURE_PLACE ((void *)0x80128000)
#define NEXT_PLACE ((void *)0x801B0000)

extern s16 preloadState;
extern s16 field_number;
extern s32 field_file_places[];        /* sector and size of three files for each field */
extern s32 field_picture_places[];
extern s32 other_picture_sector;
extern s32 other_picture_size;
extern FieldTriggers **trigger_section;
extern s16 **encounter_section;
extern ModelList **model_section;
extern FieldTriggers *field_lines;
extern s16 *encounter_tables;
extern ModelList *model_list;
extern ModelEntry *model_entries;
extern s16 kept_field;
extern s16 preloadField;
extern FieldState field_state;
extern volatile s16 movieInUse;

s32 DiscRead(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscReadPacked(s32 sector, s32 size, void *to, void (*done)(void));
s32 DiscStep(void);
void FileUnpack(void *from, void *to);
void DiscStop(void);

/*
 * @routine field 800A1368 FieldFilesRead
 * WHAT IT DOES: Reads the pictures and the file of the field that begins, and points at the file's parts.
 * HOW: Pictures that were read ahead lie packed at 801B0000 and are only unpacked; the others are read and unpacked
 *      from the disc. Then comes the field's file itself.
 * Entry: field_number, the field; preloadState, not 0 when its pictures were read ahead.
 * Exit: field_lines, encounter_tables, model_list and model_entries point into the file.
 */
void FieldFilesRead(void)
{
    if (preloadState == 0) {
        DiscReadPacked(field_picture_places[field_number * 6], field_picture_places[field_number * 6 + 1], PICTURE_PLACE, 0);
        while (DiscStep() != 0) {
        }
    } else {
        while (DiscStep() != 0) {
        }
        FileUnpack(NEXT_PLACE, PICTURE_PLACE);
    }
    DiscReadPacked(field_file_places[field_number * 6], field_file_places[field_number * 6 + 1], FILE_PLACE, 0);
    while (DiscStep() != 0) {
    }
    field_lines = *trigger_section;
    encounter_tables = *encounter_section;
    model_list = *model_section;
    model_entries = model_list->entries;
}

/*
 * @routine field 800A1498 NextFieldDrop
 * WHAT IT DOES: Drops the pictures that are read ahead for the next field.
 * HOW: Stops the disc when they are still on their way.
 * Entry: nothing. Exit: preloadState and kept_field are 0.
 */
void NextFieldDrop(void)
{
    if (preloadState == 1) {
        DiscStop();
    }
    kept_field = 0;
    preloadState = 0;
}

/*
 * @routine field 800A14D8 NextFieldRead
 * WHAT IT DOES: Reads the pictures of the field ahead that the nearest exit leads to.
 * HOW: Compares squares of distances to the first end of the 12 exits. Pictures of 0x4E000 bytes and more are too
 *      large for the place and are left. Field 64 and those below it are parts of the world map or other games; for
 *      them one and the same file is read. While another field is asked for, what was read ahead is dropped.
 * Entry: the player's model, the exits. Exit: preloadField the field, kept_field the one that is read, preloadState 1.
 */
void NextFieldRead(FieldModelState *model, Gateway *gateways)
{
    VECTOR *place = (VECTOR *)0x1F800000;
    s32 nearest = 0x7FFFFFFF;
    s32 distance;
    s32 i;

    place->vx = model->x >> 12;
    place->vy = model->y >> 12;
    place->vz = model->z >> 12;
    if (field_state.playerLocked == 0) {
        for (i = 0; i < 12; i++, gateways++) {
            if (gateways->field != 0x7FFF) {
                distance = (gateways->startX - place->vx) * (gateways->startX - place->vx)
                         + (gateways->startY - place->vy) * (gateways->startY - place->vy);
                if (distance < nearest) {
                    nearest = distance;
                    preloadField = gateways->field;
                }
            }
        }
    }
    if (field_state.request == 3 || movieInUse == 1 || field_state.request == 2) {
        NextFieldDrop();
    } else if (kept_field != preloadField) {
        if ((u32)field_picture_places[preloadField * 6 + 1] < 0x4E000) {
            NextFieldDrop();
            kept_field = preloadField;
            if (kept_field > 64) {
                DiscRead(field_picture_places[kept_field * 6], field_picture_places[kept_field * 6 + 1], NEXT_PLACE, 0);
            } else {
                DiscRead(other_picture_sector, other_picture_size, NEXT_PLACE, 0);
            }
            preloadState = 1;
        }
    }
}
