# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_northern 801B0F08 northern_cross_textures
.section .data.northern_cross_textures, "aw", @progbits
.globl northern_cross_textures
northern_cross_textures:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0xF08, 0x1A6C4
.globl northern_cross_burst_second_model
northern_cross_burst_second_model:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1B5CC, 0xFC
.globl northern_cross_burst_first_model
northern_cross_burst_first_model:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1B6C8, 0xB50
.globl D_801CC218
D_801CC218:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C218, 0x4
.globl northern_cross_hit_animations
northern_cross_hit_animations:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C21C, 0x1C
.globl D_801CC238
D_801CC238:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C238, 0x6
.globl D_801CC23E
D_801CC23E:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C23E, 0xA
.globl D_801CC248
D_801CC248:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C248, 0x1
.globl D_801CC249
D_801CC249:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C249, 0x1
.globl D_801CC24A
D_801CC24A:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C24A, 0x6
.globl northern_cross_big_star_request
northern_cross_big_star_request:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C250, 0x10
.globl northern_cross_burst_scale
northern_cross_burst_scale:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C260, 0x4
.globl D_801CC264
D_801CC264:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C264, 0x4
.globl D_801CC268
D_801CC268:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C268, 0xC
.globl northern_cross_packet_buffers
northern_cross_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x1C274, 0x18000
.globl northern_cross_packet_pointer
northern_cross_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x34274, 0x4
.globl northern_cross_centre
northern_cross_centre:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x34278, 0x4
.globl D_801E427C
D_801E427C:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x3427C, 0x4
.globl northern_cross_targets
northern_cross_targets:
    .incbin "orig/psx-jp/MAGIC/NORTHERN.BIN", 0x34280, 0x4
