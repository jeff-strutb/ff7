# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dynamite 801B1484 dynamite_textures
.section .data.dynamite_textures, "aw", @progbits
.globl dynamite_textures
dynamite_textures:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x1484, 0x111C4
.globl dynamite_movements
dynamite_movements:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x12648, 0x2210
.globl dynamite_fuse_end
dynamite_fuse_end:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14858, 0x8
.globl dynamite_spark_reach
dynamite_spark_reach:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14860, 0x4
.globl D_801C4864
D_801C4864:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14864, 0x4
.globl dynamite_thrown_scale
dynamite_thrown_scale:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14868, 0x10
.globl dynamite_thrown_request
dynamite_thrown_request:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14878, 0x12
.globl D_801C488A
D_801C488A:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x1488A, 0x2
.globl D_801C488C
D_801C488C:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x1488C, 0x4
.globl dynamite_held_scale
dynamite_held_scale:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x14890, 0x10
.globl dynamite_held_request
dynamite_held_request:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148A0, 0x14
.globl D_801C48B4
D_801C48B4:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148B4, 0x1
.globl D_801C48B5
D_801C48B5:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148B5, 0x1
.globl D_801C48B6
D_801C48B6:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148B6, 0x1
.globl D_801C48B7
D_801C48B7:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148B7, 0x1
.globl D_801C48B8
D_801C48B8:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148B8, 0x12
.globl D_801C48CA
D_801C48CA:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148CA, 0x6
.globl dynamite_packet_buffers
dynamite_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x148D0, 0x18000
.globl dynamite_packets
dynamite_packets:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x2C8D0, 0x4
.globl dynamite_targets
dynamite_targets:
    .incbin "orig/psx-jp/MAGIC/DYNAMITE.BIN", 0x2C8D4, 0x4
