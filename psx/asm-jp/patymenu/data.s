# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data patymenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx-jp/MENU/PATYMENU.MNU", 0x0, 0x198

# @data patymenu 801D065C D_801D065C
.section .data.D_801D065C, "aw", @progbits
.globl D_801D065C
D_801D065C:
    .incbin "orig/psx-jp/MENU/PATYMENU.MNU", 0x65C, 0x38
.globl party_edit_row
party_edit_row:
    .incbin "orig/psx-jp/MENU/PATYMENU.MNU", 0x694, 0x1338
.globl party_edit_kept_palettes
party_edit_kept_palettes:
    .incbin "orig/psx-jp/MENU/PATYMENU.MNU", 0x19CC, 0x2800
.globl party_edit_kept_pictures
party_edit_kept_pictures:
    .incbin "orig/psx-jp/MENU/PATYMENU.MNU", 0x41CC, 0x3300
