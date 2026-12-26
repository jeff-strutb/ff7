# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_thunder 801B073C D_801B073C
.section .data.D_801B073C, "aw", @progbits
.globl D_801B073C
D_801B073C:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x73C, 0x670
.globl bolt_textures
bolt_textures:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0xDAC, 0x10080
.globl bolt_ring_matrix
bolt_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E2C, 0xA
.globl D_801C0E36
D_801C0E36:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E36, 0x4
.globl D_801C0E3A
D_801C0E3A:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E3A, 0x6
.globl D_801C0E40
D_801C0E40:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E40, 0x4
.globl D_801C0E44
D_801C0E44:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E44, 0x4
.globl D_801C0E48
D_801C0E48:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E48, 0x4
.globl bolt_ring_request
bolt_ring_request:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E4C, 0xA
.globl D_801C0E56
D_801C0E56:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E56, 0xE
.globl D_801C0E64
D_801C0E64:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E64, 0xC
.globl D_801C0E70
D_801C0E70:
    .incbin "orig/psx-jp/MAGIC/THUNDER.BIN", 0x10E70, 0x4
