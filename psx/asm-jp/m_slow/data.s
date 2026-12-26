# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_slow 801B0A28 slow_textures
.section .data.slow_textures, "aw", @progbits
.globl slow_textures
slow_textures:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA28, 0x4060
.globl slow_clock_working_model
slow_clock_working_model:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0x4A88, 0x4
.globl slow_clock_points
slow_clock_points:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0x4A8C, 0x21E0
.globl slow_clock_model
slow_clock_model:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0x6C6C, 0x2A74
.globl slow_clock_flat_shape
slow_clock_flat_shape:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0x96E0, 0x890
.globl slow_clock_melted_shape
slow_clock_melted_shape:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0x9F70, 0x8F4
.globl slow_clock_spin
slow_clock_spin:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA864, 0x2
.globl D_801BA866
D_801BA866:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA866, 0x2
.globl D_801BA868
D_801BA868:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA868, 0x4
    .word slow_clock_working_model
.globl D_801BA870
D_801BA870:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA870, 0x6
.globl D_801BA876
D_801BA876:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA876, 0xA
.globl D_801BA880
D_801BA880:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA880, 0x6
.globl D_801BA886
D_801BA886:
    .incbin "orig/psx-jp/MAGIC/SLOW.BIN", 0xA886, 0x6
