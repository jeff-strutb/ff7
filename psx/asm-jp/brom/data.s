# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data brom 800A06B4 chooserLabelText
.section .data.chooserLabelText, "aw", @progbits
.globl chooserLabelText
chooserLabelText:
    .incbin "orig/psx-jp/img/BROM.X", 0x6B4, 0x8
.globl chooserZeroText
chooserZeroText:
    .incbin "orig/psx-jp/img/BROM.X", 0x6BC, 0x8
.globl chooserBar
chooserBar:
    .incbin "orig/psx-jp/img/BROM.X", 0x6C4, 0x8
