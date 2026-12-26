# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_chikasui 801B07D4 ground_water_textures
.section .data.ground_water_textures, "aw", @progbits
.globl ground_water_textures
ground_water_textures:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x7D4, 0x4E4
.globl D_801B0CB8
D_801B0CB8:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0xCB8, 0x8
.globl ground_water_place
ground_water_place:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0xCC0, 0x8
.globl ground_water_packet_buffers
ground_water_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0xCC8, 0x18000
.globl ground_water_packet
ground_water_packet:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x18CC8, 0x4
.globl ground_water_drops
ground_water_drops:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x18CCC, 0x2
.globl D_801C8CCE
D_801C8CCE:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x18CCE, 0x2
.globl D_801C8CD0
D_801C8CD0:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x18CD0, 0x4
.globl D_801C8CD4
D_801C8CD4:
    .incbin "orig/psx-jp/MAGIC/CHIKASUI.BIN", 0x18CD4, 0x1C18
