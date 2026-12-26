# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data mgicmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x14, 0x4

# @data mgicmenu 801D002C D_801D002C
.section .data.D_801D002C, "aw", @progbits
.globl D_801D002C
D_801D002C:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2C, 0x4

# @data mgicmenu 801D28CC magic_menu_step
.section .data.magic_menu_step, "aw", @progbits
.globl magic_menu_step
magic_menu_step:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x28CC, 0x4
.globl magic_menu_texts
magic_menu_texts:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x28D0, 0x3C
.globl D_801D290C
D_801D290C:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x290C, 0x14
.globl D_801D2920
D_801D2920:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2920, 0xA0
.globl D_801D29C0
D_801D29C0:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29C0, 0x14
.globl D_801D29D4
D_801D29D4:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29D4, 0x14
.globl magic_menu_windows
magic_menu_windows:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29E8, 0x2
.globl D_801D29EA
D_801D29EA:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29EA, 0x8
.globl D_801D29F2
D_801D29F2:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29F2, 0x6
.globl D_801D29F8
D_801D29F8:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29F8, 0x2
.globl D_801D29FA
D_801D29FA:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29FA, 0x4
.globl D_801D29FE
D_801D29FE:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x29FE, 0x2
.globl D_801D2A00
D_801D2A00:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A00, 0x8
.globl D_801D2A08
D_801D2A08:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A08, 0x2
.globl D_801D2A0A
D_801D2A0A:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A0A, 0x6
.globl D_801D2A10
D_801D2A10:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A10, 0x2
.globl D_801D2A12
D_801D2A12:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A12, 0x6
.globl magic_menu_cursors
magic_menu_cursors:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A18, 0xB
.globl D_801D2A23
D_801D2A23:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A23, 0x12
.globl D_801D2A35
D_801D2A35:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A35, 0x9
.globl D_801D2A3E
D_801D2A3E:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A3E, 0x6
.globl D_801D2A44
D_801D2A44:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A44, 0x2
.globl D_801D2A46
D_801D2A46:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A46, 0x1
.globl D_801D2A47
D_801D2A47:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A47, 0x4
.globl D_801D2A4B
D_801D2A4B:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A4B, 0x5
.globl D_801D2A50
D_801D2A50:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A50, 0x6
.globl D_801D2A56
D_801D2A56:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A56, 0x2
.globl D_801D2A58
D_801D2A58:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A58, 0x1
.globl D_801D2A59
D_801D2A59:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A59, 0x9
.globl D_801D2A62
D_801D2A62:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A62, 0x6
.globl D_801D2A68
D_801D2A68:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A68, 0x2
.globl D_801D2A6A
D_801D2A6A:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A6A, 0x1
.globl D_801D2A6B
D_801D2A6B:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A6B, 0x19
.globl magic_menu_member
magic_menu_member:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A84, 0x4
.globl magic_menu_to_all
magic_menu_to_all:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A88, 0x4
.globl magic_menu_scroll_bar
magic_menu_scroll_bar:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A8C, 0x2
.globl D_801D2A8E
D_801D2A8E:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A8E, 0x2
.globl D_801D2A90
D_801D2A90:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A90, 0x2
.globl D_801D2A92
D_801D2A92:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A92, 0x2
.globl D_801D2A94
D_801D2A94:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A94, 0x2
.globl D_801D2A96
D_801D2A96:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A96, 0x2
.globl D_801D2A98
D_801D2A98:
    .incbin "orig/psx-jp/MENU/MGICMENU.MNU", 0x2A98, 0x4
