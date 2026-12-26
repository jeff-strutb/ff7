# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_s_guard 801B0BFC planet_protector_textures
.section .data.planet_protector_textures, "aw", @progbits
.globl planet_protector_textures
planet_protector_textures:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0xBFC, 0x4E0
.globl planet_protector_movements
planet_protector_movements:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x10DC, 0x2138
.globl D_801B3214
D_801B3214:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x3214, 0x8
.globl planet_protector_spark_request
planet_protector_spark_request:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x321C, 0x4
.globl D_801B3220
D_801B3220:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x3220, 0x1
.globl D_801B3221
D_801B3221:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x3221, 0x1
.globl D_801B3222
D_801B3222:
    .incbin "orig/psx-jp/MAGIC/S_GUARD.BIN", 0x3222, 0x6
