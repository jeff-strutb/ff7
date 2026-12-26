# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data bginmenu 801D07F0 begin_menu_step
.section .data.begin_menu_step, "aw", @progbits
.globl begin_menu_step
begin_menu_step:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x7F0, 0x4
.globl begin_menu_windows
begin_menu_windows:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x7F4, 0xA
.globl D_801D07FE
D_801D07FE:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x7FE, 0x6
.globl begin_menu_text
begin_menu_text:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x804, 0x28
.globl magic_materia_set
magic_materia_set:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x82C, 0x18
.globl summon_materia_set
summon_materia_set:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x844, 0x10
.globl command_materia_set
command_materia_set:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x854, 0x8
.globl bahamut_materia_set
bahamut_materia_set:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x85C, 0x4
.globl begin_menu_cursors
begin_menu_cursors:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x860, 0xB
.globl D_801D086B
D_801D086B:
    .incbin "orig/psx-jp/MENU/BGINMENU.MNU", 0x86B, 0x2D
