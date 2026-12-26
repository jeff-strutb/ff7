# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_carel 801B111C heal_sparkle_columns
.section .data.heal_sparkle_columns, "aw", @progbits
.globl heal_sparkle_columns
heal_sparkle_columns:
    .incbin "orig/psx-jp/MAGIC/CAREL.BIN", 0x111C, 0xC
.globl cure3_sparkle_palettes
cure3_sparkle_palettes:
    .incbin "orig/psx-jp/MAGIC/CAREL.BIN", 0x1128, 0xA
