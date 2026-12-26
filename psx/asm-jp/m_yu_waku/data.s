# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_yu_waku 801B0E74 fascination_textures
.section .data.fascination_textures, "aw", @progbits
.globl fascination_textures
fascination_textures:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0xE74, 0x1C100
.globl fascination_halo_model
fascination_halo_model:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x1CF74, 0x3614
.globl fascination_hit_mark_frames
fascination_hit_mark_frames:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20588, 0x18C
.globl D_801D0714
D_801D0714:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20714, 0xC
.globl D_801D0720
D_801D0720:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20720, 0x4
.globl fascination_glitter_animations
fascination_glitter_animations:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20724, 0x18
.globl D_801D073C
D_801D073C:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x2073C, 0x4
.globl fascination_falling_glitter_animations
fascination_falling_glitter_animations:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20740, 0x14
.globl D_801D0754
D_801D0754:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20754, 0xC
.globl fascination_heart_models
fascination_heart_models:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20760, 0x1C
.globl fascination_unused_level
fascination_unused_level:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x2077C, 0x4
.globl fascination_glitter_angle
fascination_glitter_angle:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20780, 0x4
.globl fascination_packet_buffers
fascination_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x20784, 0x18000
.globl fascination_packet_pointer
fascination_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/YU_WAKU.BIN", 0x38784, 0x4
