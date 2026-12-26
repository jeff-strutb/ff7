# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_almighty 801B0574 spark_picture
.section .data.spark_picture, "aw", @progbits
.globl spark_picture
spark_picture:
    .incbin "orig/psx-jp/MAGIC/ALMIGHTY.BIN", 0x574, 0x4
.globl D_801B0578
D_801B0578:
    .incbin "orig/psx-jp/MAGIC/ALMIGHTY.BIN", 0x578, 0xC
.globl spark_picture_columns
spark_picture_columns:
    .incbin "orig/psx-jp/MAGIC/ALMIGHTY.BIN", 0x584, 0x16
.globl D_801B059A
D_801B059A:
    .incbin "orig/psx-jp/MAGIC/ALMIGHTY.BIN", 0x59A, 0xE
