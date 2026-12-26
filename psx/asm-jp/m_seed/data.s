# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_seed 801B097C D_801B097C
.section .data.D_801B097C, "aw", @progbits
.globl D_801B097C
D_801B097C:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x97C, 0x348
.globl seed_shot_textures_first
seed_shot_textures_first:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0xCC4, 0x1040
.globl seed_shot_textures_second
seed_shot_textures_second:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x1D04, 0x1040
.globl seed_shot_textures_third
seed_shot_textures_third:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x2D44, 0x1044
.globl seed_shot_hit_mark_frames
seed_shot_hit_mark_frames:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3D88, 0xCC
.globl D_801B3E54
D_801B3E54:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E54, 0x8
.globl seed_shot_seed_scale
seed_shot_seed_scale:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E5C, 0x1A
.globl D_801B3E76
D_801B3E76:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E76, 0x4
.globl D_801B3E7A
D_801B3E7A:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E7A, 0x2
.globl seed_shot_seed_request_first
seed_shot_seed_request_first:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E7C, 0x10
.globl seed_shot_packet_buffers
seed_shot_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x3E8C, 0x18000
.globl seed_shot_packet_pointer
seed_shot_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SEED.BIN", 0x1BE8C, 0x4
