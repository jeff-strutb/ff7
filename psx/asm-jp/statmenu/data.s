# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data statmenu 801D1668 status_page
.section .data.status_page, "aw", @progbits
.globl status_page
status_page:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1668, 0x4
.globl status_menu_texts
status_menu_texts:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x166C, 0x64
.globl D_801D16D0
D_801D16D0:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x16D0, 0x3C
.globl D_801D170C
D_801D170C:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x170C, 0x46
.globl D_801D1752
D_801D1752:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1752, 0x1E
.globl D_801D1770
D_801D1770:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1770, 0x5C
.globl status_menu_window
status_menu_window:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x17CC, 0x6
.globl D_801D17D2
D_801D17D2:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x17D2, 0x10
.globl D_801D17E2
D_801D17E2:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x17E2, 0x3A
.globl status_menu_gauge_colours
status_menu_gauge_colours:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x181C, 0x1
.globl D_801D181D
D_801D181D:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x181D, 0x1
.globl D_801D181E
D_801D181E:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x181E, 0x4
.globl D_801D1822
D_801D1822:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1822, 0x1
.globl D_801D1823
D_801D1823:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1823, 0x1
.globl D_801D1824
D_801D1824:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1824, 0x10
.globl status_menu_cursors
status_menu_cursors:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x1834, 0x38
.globl status_menu_member
status_menu_member:
    .incbin "orig/psx-jp/MENU/STATMENU.MNU", 0x186C, 0x4
