# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_punch 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x0, 0x10

# @data m_punch 801B08E4 D_801B08E4
.section .data.D_801B08E4, "aw", @progbits
.globl D_801B08E4
D_801B08E4:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x8E4, 0xE88
.globl flying_fist_both
flying_fist_both:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x176C, 0x2
.globl flying_fist_flash_red
flying_fist_flash_red:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x176E, 0x2
.globl flying_fist_angles
flying_fist_angles:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x1770, 0xC
.globl D_801B177C
D_801B177C:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x177C, 0x6
.globl D_801B1782
D_801B1782:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x1782, 0x6
.globl flying_fist_models
flying_fist_models:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x1788, 0x8
.globl flying_fist_packet_buffers
flying_fist_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x1790, 0x18000
.globl flying_fist_packet_pointer
flying_fist_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x19790, 0x4
.globl flying_fist_frames
flying_fist_frames:
    .incbin "orig/psx-jp/MAGIC/PUNCH.BIN", 0x19794, 0x4
