# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mgbeam 801B0A30 D_801B0A30
.section .data.D_801B0A30, "aw", @progbits
.globl D_801B0A30
D_801B0A30:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0xA30, 0xE4
.globl mgbeam_textures_2
mgbeam_textures_2:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0xB14, 0x1044
.globl mgbeam_spark_frames
mgbeam_spark_frames:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1B58, 0xC4
.globl mgbeam_textures_1
mgbeam_textures_1:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1C1C, 0x2044
.globl D_801B3C60
D_801B3C60:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3C60, 0x6C
.globl D_801B3CCC
D_801B3CCC:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3CCC, 0x4
.globl mgbeam_flash_turn
mgbeam_flash_turn:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3CD0, 0x8
.globl mgbeam_flash_scale
mgbeam_flash_scale:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3CD8, 0x18
.globl D_801B3CF0
D_801B3CF0:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3CF0, 0x4
.globl mgbeam_ray_scale
mgbeam_ray_scale:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3CF4, 0x10
.globl mgbeam_ray_request
mgbeam_ray_request:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3D04, 0x10
.globl mgbeam_ray_turn
mgbeam_ray_turn:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3D14, 0xC
.globl mgbeam_packet_buffers
mgbeam_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x3D20, 0x18000
.globl mgbeam_packet_pointer
mgbeam_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1BD20, 0x4
.globl mgbeam_aim
mgbeam_aim:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1BD24, 0x14
.globl D_801CBD38
D_801CBD38:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1BD38, 0x4
.globl D_801CBD3C
D_801CBD3C:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1BD3C, 0x4
.globl D_801CBD40
D_801CBD40:
    .incbin "orig/psx-jp/MAGIC/MGBEAM.BIN", 0x1BD40, 0x4
