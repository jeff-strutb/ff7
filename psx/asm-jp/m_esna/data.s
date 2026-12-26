# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_esna 801B05F4 esuna_textures
.section .data.esuna_textures, "aw", @progbits
.globl esuna_textures
esuna_textures:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x5F4, 0x4220
.globl esuna_spark_request
esuna_spark_request:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x4814, 0x8
.globl D_801B481C
D_801B481C:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x481C, 0x1
.globl D_801B481D
D_801B481D:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x481D, 0x1
.globl D_801B481E
D_801B481E:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x481E, 0x8
.globl D_801B4826
D_801B4826:
    .incbin "orig/psx-jp/MAGIC/ESNA.BIN", 0x4826, 0xE
