# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_barrier 801B0B68 D_801B0B68
.section .data.D_801B0B68, "aw", @progbits
.globl D_801B0B68
D_801B0B68:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xB68, 0x128
.globl barrier_shape_a_offset
barrier_shape_a_offset:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xC90, 0xC
.globl D_801B0C9C
D_801B0C9C:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xC9C, 0x6
.globl D_801B0CA2
D_801B0CA2:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xCA2, 0x6
.globl barrier_shape_b_offset
barrier_shape_b_offset:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xCA8, 0xC
.globl D_801B0CB4
D_801B0CB4:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xCB4, 0x6
.globl D_801B0CBA
D_801B0CBA:
    .incbin "orig/psx-jp/MAGIC/BARRIER.BIN", 0xCBA, 0x6
