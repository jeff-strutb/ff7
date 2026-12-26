# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_echoes 801B0474 echo_screen_textures
.section .data.echo_screen_textures, "aw", @progbits
.globl echo_screen_textures
echo_screen_textures:
    .incbin "orig/psx-jp/MAGIC/ECHOES.BIN", 0x474, 0x6044
.globl D_801B64B8
D_801B64B8:
    .incbin "orig/psx-jp/MAGIC/ECHOES.BIN", 0x64B8, 0x3C0
.globl D_801B6878
D_801B6878:
    .incbin "orig/psx-jp/MAGIC/ECHOES.BIN", 0x6878, 0x4
