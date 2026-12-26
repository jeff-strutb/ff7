# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_brizara 801B07A4 ice2_textures
.section .data.ice2_textures, "aw", @progbits
.globl ice2_textures
ice2_textures:
    .incbin "orig/psx-jp/MAGIC/BRIZARA.BIN", 0x7A4, 0x87D4
.globl ice2_gathering_request
ice2_gathering_request:
    .incbin "orig/psx-jp/MAGIC/BRIZARA.BIN", 0x8F78, 0xA
.globl D_801B8F82
D_801B8F82:
    .incbin "orig/psx-jp/MAGIC/BRIZARA.BIN", 0x8F82, 0x6
.globl ice2_crystal_request
ice2_crystal_request:
    .incbin "orig/psx-jp/MAGIC/BRIZARA.BIN", 0x8F88, 0xA
.globl D_801B8F92
D_801B8F92:
    .incbin "orig/psx-jp/MAGIC/BRIZARA.BIN", 0x8F92, 0x6
