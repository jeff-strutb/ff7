# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_rollfire 801B093C four_flames_textures
.section .data.four_flames_textures, "aw", @progbits
.globl four_flames_textures
four_flames_textures:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0x93C, 0xC4F8
.globl D_801BCE34
D_801BCE34:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0xCE34, 0x4
.globl four_flames_place_work
four_flames_place_work:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0xCE38, 0x4
.globl four_flames_corners
four_flames_corners:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0xCE3C, 0x2
.globl D_801BCE3E
D_801BCE3E:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0xCE3E, 0x1E
.globl four_flames_stream_work
four_flames_stream_work:
    .incbin "orig/psx-jp/MAGIC/ROLLFIRE.BIN", 0xCE5C, 0x4
