# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data chngmenu 801D01C4 begin_menu_step
.section .data.begin_menu_step, "aw", @progbits
.globl begin_menu_step
begin_menu_step:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1C4, 0x4
.globl begin_menu_windows
begin_menu_windows:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1C8, 0xA
.globl D_801D01D2
D_801D01D2:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1D2, 0x6
.globl begin_menu_text
begin_menu_text:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1D8, 0x8
.globl begin_menu_cursors
begin_menu_cursors:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1E0, 0xB
.globl D_801D01EB
D_801D01EB:
    .incbin "orig/psx-jp/MENU/CHNGMENU.MNU", 0x1EB, 0x2D
