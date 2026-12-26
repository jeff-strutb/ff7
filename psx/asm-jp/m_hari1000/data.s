# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_hari1000 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x0, 0x20
.globl needle_request_start
needle_request_start:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x20, 0x10

# @data m_hari1000 801B1070 D_801B1070
.section .data.D_801B1070, "aw", @progbits
.globl D_801B1070
D_801B1070:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x1070, 0x12C
.globl needle_textures_2
needle_textures_2:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x119C, 0x1040
.globl needle_textures_1
needle_textures_1:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x21DC, 0x1040
.globl needle_textures_3
needle_textures_3:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x321C, 0x1044
.globl D_801B4260
D_801B4260:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4260, 0x1E8
.globl needle_splash_frames
needle_splash_frames:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4448, 0xCC
.globl D_801B4514
D_801B4514:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4514, 0x8
.globl D_801B451C
D_801B451C:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x451C, 0xC
.globl D_801B4528
D_801B4528:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4528, 0x8
.globl needle_scale
needle_scale:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4530, 0x10
.globl needle_packet_buffers
needle_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x4540, 0x18000
.globl needle_packet_pointer
needle_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HARI1000.BIN", 0x1C540, 0x4
