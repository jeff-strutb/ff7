/* Making a model see-through. */
#include "ff7.h"
#include "model_polygons.h"

/* All packets of one kind. */
#define SET_KIND(count, PACKET) \
    number = count; \
    for (j = 0; j < number; packet += sizeof(PACKET), j++) { \
        setSemiTrans(packet, on); \
        setShadeTex(packet, on); \
    }

/*
 * @routine field 800B2A00 ModelSeeThroughSet
 * WHAT IT DOES: Effect 1: makes a model see-through, or solid again.
 * HOW: Sets or clears two bits in the code of every packet, in both buffers: the one that mixes the polygon with
 *      what is behind it, and the one that draws its texture without the light.
 * Entry: the model, one byte: 1 for see-through, 0 for solid. Exit: 1.
 */
s32 ModelSeeThroughSet(Model *model, u8 *data)
{
    ModelPart *part;
    u8 *packet;
    u32 i, j, buffer, number;
    s32 on;

    part = (ModelPart *)(model->data + model->parts_at);
    on = data[0];
    for (i = 0; i < model->parts; i++) {
        for (buffer = 0; buffer < 2; buffer++) {
            packet = part[i].packets;
            if (buffer != 0) {
                packet += part[i].packets_size;
            }
            SET_KIND(part[i].quads_gt, PacketGT4);
            SET_KIND(part[i].tris_gt, PacketGT3);
            SET_KIND(part[i].quads_ft, PacketFT4);
            SET_KIND(part[i].tris_ft, PacketFT3);
            SET_KIND(part[i].tris_f, PacketF3);
            SET_KIND(part[i].quads_f, PacketF4);
            SET_KIND(part[i].tris_g, PacketG3);
            SET_KIND(part[i].quads_g, PacketG4);
        }
    }
    return 1;
}
