# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_southern 801B0F28 southern_cross_textures
.section .data.southern_cross_textures, "aw", @progbits
.globl southern_cross_textures
southern_cross_textures:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0xF28, 0x1A6C4
.globl southern_cross_burst_second_model
southern_cross_burst_second_model:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1B5EC, 0xFC
.globl southern_cross_burst_first_model
southern_cross_burst_first_model:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1B6E8, 0xB50
.globl D_801CC238
D_801CC238:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C238, 0x4
.globl southern_cross_hit_animations
southern_cross_hit_animations:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C23C, 0x1C
.globl D_801CC258
D_801CC258:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C258, 0x6
.globl D_801CC25E
D_801CC25E:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C25E, 0xA
.globl D_801CC268
D_801CC268:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C268, 0x1
.globl D_801CC269
D_801CC269:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C269, 0x1
.globl D_801CC26A
D_801CC26A:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C26A, 0x6
.globl southern_cross_big_star_request
southern_cross_big_star_request:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C270, 0x10
.globl southern_cross_burst_scale
southern_cross_burst_scale:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C280, 0x4
.globl D_801CC284
D_801CC284:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C284, 0x4
.globl D_801CC288
D_801CC288:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C288, 0xC
.globl southern_cross_packet_buffers
southern_cross_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x1C294, 0x18000
.globl southern_cross_packet_pointer
southern_cross_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x34294, 0x4
.globl southern_cross_centre
southern_cross_centre:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x34298, 0x4
.globl D_801E429C
D_801E429C:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x3429C, 0x4
.globl southern_cross_targets
southern_cross_targets:
    .incbin "orig/psx-jp/MAGIC/SOUTHERN.BIN", 0x342A0, 0x4
