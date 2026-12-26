# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_elecball 801B0F18 electric_shock_textures
.section .data.electric_shock_textures, "aw", @progbits
.globl electric_shock_textures
electric_shock_textures:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0xF18, 0x20290
.globl D_801D11A8
D_801D11A8:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211A8, 0x4
.globl electric_shock_glow_request
electric_shock_glow_request:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211AC, 0x8
.globl D_801D11B4
D_801D11B4:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211B4, 0x1
.globl D_801D11B5
D_801D11B5:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211B5, 0x1
.globl D_801D11B6
D_801D11B6:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211B6, 0x6
.globl electric_shock_ring_request
electric_shock_ring_request:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211BC, 0x8
.globl D_801D11C4
D_801D11C4:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211C4, 0x1
.globl D_801D11C5
D_801D11C5:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211C5, 0x1
.globl D_801D11C6
D_801D11C6:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211C6, 0xA
.globl D_801D11D0
D_801D11D0:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211D0, 0x1
.globl D_801D11D1
D_801D11D1:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211D1, 0x1
.globl D_801D11D2
D_801D11D2:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211D2, 0x2
.globl D_801D11D4
D_801D11D4:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211D4, 0x8
.globl D_801D11DC
D_801D11DC:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211DC, 0x1
.globl D_801D11DD
D_801D11DD:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211DD, 0x1
.globl D_801D11DE
D_801D11DE:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211DE, 0x2
.globl D_801D11E0
D_801D11E0:
    .incbin "orig/psx-jp/MAGIC/ELECBALL.BIN", 0x211E0, 0x4
