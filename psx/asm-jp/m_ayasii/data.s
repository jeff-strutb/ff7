# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_ayasii 801B0584 eerie_textures
.section .data.eerie_textures, "aw", @progbits
.globl eerie_textures
eerie_textures:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x584, 0x63FC
.globl eerie_picture_request
eerie_picture_request:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x6980, 0x8
.globl D_801B6988
D_801B6988:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x6988, 0x4
.globl eerie_first_packet_buffer
eerie_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x698C, 0xC000
.globl eerie_second_packet_buffer
eerie_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1298C, 0xC000
.globl eerie_packet
eerie_packet:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E98C, 0x4
.globl eerie_buffer_task
eerie_buffer_task:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E990, 0x4
.globl eerie_targets
eerie_targets:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E994, 0x4
.globl eerie_next_picture
eerie_next_picture:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E998, 0x4
.globl eerie_pictures
eerie_pictures:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E99C, 0x2
.globl D_801CE99E
D_801CE99E:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E99E, 0x2
.globl D_801CE9A0
D_801CE9A0:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E9A0, 0x4
.globl D_801CE9A4
D_801CE9A4:
    .incbin "orig/psx-jp/MAGIC/AYASII.BIN", 0x1E9A4, 0xDD8
