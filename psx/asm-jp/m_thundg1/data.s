# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_thundg1 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x0, 0xC

# @data m_thundg1 801B0F80 bolt_3_textures
.section .data.bolt_3_textures, "aw", @progbits
.globl bolt_3_textures
bolt_3_textures:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0xF80, 0x2077C
.globl D_801D16FC
D_801D16FC:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x216FC, 0x24E4
.globl bolt_3_packet_pointer
bolt_3_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23BE0, 0x4
.globl bolt_3_stroke_matrix
bolt_3_stroke_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23BE4, 0x20
.globl bolt_3_stone_request
bolt_3_stone_request:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C04, 0x4
.globl D_801D3C08
D_801D3C08:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C08, 0x6
.globl D_801D3C0E
D_801D3C0E:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C0E, 0x10
.globl D_801D3C1E
D_801D3C1E:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C1E, 0x1A
.globl D_801D3C38
D_801D3C38:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C38, 0x4
.globl D_801D3C3C
D_801D3C3C:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C3C, 0x4
.globl D_801D3C40
D_801D3C40:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C40, 0xC
.globl D_801D3C4C
D_801D3C4C:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C4C, 0x4
.globl bolt_3_dome_request
bolt_3_dome_request:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C50, 0x8
.globl D_801D3C58
D_801D3C58:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C58, 0x2
.globl D_801D3C5A
D_801D3C5A:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C5A, 0x2
.globl D_801D3C5C
D_801D3C5C:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C5C, 0x4
.globl bolt_3_ring_request
bolt_3_ring_request:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C60, 0xA
.globl D_801D3C6A
D_801D3C6A:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C6A, 0x6
.globl bolt_3_ring_matrix
bolt_3_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C70, 0xA
.globl D_801D3C7A
D_801D3C7A:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C7A, 0x4
.globl D_801D3C7E
D_801D3C7E:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C7E, 0x6
.globl D_801D3C84
D_801D3C84:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C84, 0x4
.globl D_801D3C88
D_801D3C88:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C88, 0x4
.globl D_801D3C8C
D_801D3C8C:
    .incbin "orig/psx-jp/MAGIC/THUNDG1.BIN", 0x23C8C, 0x4
