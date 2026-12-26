# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_refrec 801B0584 D_801B0584
.section .data.D_801B0584, "aw", @progbits
.globl D_801B0584
D_801B0584:
    .incbin "orig/psx-jp/MAGIC/REFREC.BIN", 0x584, 0x686
.globl D_801B0C0A
D_801B0C0A:
    .incbin "orig/psx-jp/MAGIC/REFREC.BIN", 0xC0A, 0x6
