/* The packets of the world map's models: making them see-through, and the memory they take. */
#include "map_records.h"

/* Goes over the packets of one kind. */
#define SET_ALL(type, number) \
    count = part->number; \
    for (i = 0; i < count; i++, packet += sizeof(type)) { \
        setSemiTrans(packet, on); \
        setShadeTex(packet, on); \
    }

/*
 * @routine world 800C3DB0 SetModelPartBlend
 * WHAT IT DOES: Makes a part of a model see-through and drawn in its texture's own colours, or takes that back.
 * HOW: Changes two bits of the code in every packet, for the eight kinds one after another, in both picture buffers.
 * Entry: the part, 1 or 0. Exit: nothing.
 */
void SetModelPartBlend(ModelPart *part, s32 on)
{
    u8 *packet;
    u32 buffer;
    u32 i;
    u32 count;

    for (buffer = 0; buffer < 2; buffer++) {
        packet = part->packets;
        if (buffer != 0) {
            packet += part->packetsSize;
        }
        SET_ALL(POLY_GT4, quadsGt)
        SET_ALL(POLY_GT3, trisGt)
        SET_ALL(POLY_FT4, quadsFt)
        SET_ALL(POLY_FT3, trisFt)
        SET_ALL(POLY_F3, trisF)
        SET_ALL(POLY_F4, quadsF)
        SET_ALL(POLY_G3, trisG)
        SET_ALL(POLY_G4, quadsG)
    }
}

/*
 * @routine world 800C6598 GetWorldModelSize
 * WHAT IT DOES: Gives how much memory a model takes for its matrices and packets.
 * HOW: 32 bytes for each bone, and the packets of each part twice.
 * Entry: the model. Exit: the size in bytes.
 */
s32 GetWorldModelSize(WorldModelSlot *model)
{
    ModelPart *part;
    s32 size;
    u32 count;
    u32 i;

    size = model->bones * 32;
    part = (ModelPart *)(model->data + model->partsAt);
    count = model->parts;
    for (i = 0; i < count; i++) {
        size += part->packetsSize * 2;
        part++;
    }
    return size;
}
