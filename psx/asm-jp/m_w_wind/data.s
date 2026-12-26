# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_w_wind 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/W_WIND.BIN", 0x0, 0x10

# @data m_w_wind 801B061C white_wind_textures
.section .data.white_wind_textures, "aw", @progbits
.globl white_wind_textures
white_wind_textures:
    .incbin "orig/psx-jp/MAGIC/W_WIND.BIN", 0x61C, 0x4222
.globl D_801B483E
D_801B483E:
    .incbin "orig/psx-jp/MAGIC/W_WIND.BIN", 0x483E, 0xE
