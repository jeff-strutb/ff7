# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_faira 801B03A4 fire2_textures
.section .data.fire2_textures, "aw", @progbits
.globl fire2_textures
fire2_textures:
    .incbin "orig/psx-jp/MAGIC/FAIRA.BIN", 0x3A4, 0xD040
.globl fire2_flames_model
fire2_flames_model:
    .incbin "orig/psx-jp/MAGIC/FAIRA.BIN", 0xD3E4, 0x3D4
.globl fire2_flames_turn
fire2_flames_turn:
    .incbin "orig/psx-jp/MAGIC/FAIRA.BIN", 0xD7B8, 0x8
.globl fire2_texture_scrolls
fire2_texture_scrolls:
    .incbin "orig/psx-jp/MAGIC/FAIRA.BIN", 0xD7C0, 0x8
