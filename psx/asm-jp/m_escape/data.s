# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_escape 801B0EB8 escape_buffer
.section .data.escape_buffer, "aw", @progbits
.globl escape_buffer
escape_buffer:
    .incbin "orig/psx-jp/MAGIC/ESCAPE.BIN", 0xEB8, 0x4
.globl escape_wave_strength
escape_wave_strength:
    .incbin "orig/psx-jp/MAGIC/ESCAPE.BIN", 0xEBC, 0x4
.globl escape_tile_scale
escape_tile_scale:
    .incbin "orig/psx-jp/MAGIC/ESCAPE.BIN", 0xEC0, 0x14
