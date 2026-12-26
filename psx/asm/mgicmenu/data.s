# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data mgicmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x14, 0x4

# @data mgicmenu 801D002C D_801D002C
.section .data.D_801D002C, "aw", @progbits
.globl D_801D002C
D_801D002C:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2C, 0x4

# @data mgicmenu 801D2930 magic_menu_step
.section .data.magic_menu_step, "aw", @progbits
.globl magic_menu_step
magic_menu_step:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2930, 0x4
.globl magic_menu_texts
magic_menu_texts:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2934, 0x3C
.globl D_801D2970
D_801D2970:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2970, 0x14
.globl D_801D2984
D_801D2984:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2984, 0xA0
.globl D_801D2A24
D_801D2A24:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A24, 0x14
.globl D_801D2A38
D_801D2A38:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A38, 0x14
.globl magic_menu_windows
magic_menu_windows:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A4C, 0x2
.globl D_801D2A4E
D_801D2A4E:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A4E, 0x8
.globl D_801D2A56
D_801D2A56:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A56, 0x6
.globl D_801D2A5C
D_801D2A5C:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A5C, 0x2
.globl D_801D2A5E
D_801D2A5E:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A5E, 0x4
.globl D_801D2A62
D_801D2A62:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A62, 0x2
.globl D_801D2A64
D_801D2A64:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A64, 0x8
.globl D_801D2A6C
D_801D2A6C:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A6C, 0x2
.globl D_801D2A6E
D_801D2A6E:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A6E, 0x6
.globl D_801D2A74
D_801D2A74:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A74, 0x2
.globl D_801D2A76
D_801D2A76:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A76, 0x6
.globl magic_menu_cursors
magic_menu_cursors:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A7C, 0xB
.globl D_801D2A87
D_801D2A87:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A87, 0x12
.globl D_801D2A99
D_801D2A99:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2A99, 0x9
.globl D_801D2AA2
D_801D2AA2:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AA2, 0x6
.globl D_801D2AA8
D_801D2AA8:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AA8, 0x2
.globl D_801D2AAA
D_801D2AAA:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AAA, 0x1
.globl D_801D2AAB
D_801D2AAB:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AAB, 0x4
.globl D_801D2AAF
D_801D2AAF:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AAF, 0x5
.globl D_801D2AB4
D_801D2AB4:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AB4, 0x6
.globl D_801D2ABA
D_801D2ABA:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ABA, 0x2
.globl D_801D2ABC
D_801D2ABC:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ABC, 0x1
.globl D_801D2ABD
D_801D2ABD:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ABD, 0x9
.globl D_801D2AC6
D_801D2AC6:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AC6, 0x6
.globl D_801D2ACC
D_801D2ACC:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ACC, 0x2
.globl D_801D2ACE
D_801D2ACE:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ACE, 0x1
.globl D_801D2ACF
D_801D2ACF:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2ACF, 0x19
.globl magic_menu_member
magic_menu_member:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AE8, 0x4
.globl magic_menu_to_all
magic_menu_to_all:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AEC, 0x4
.globl magic_menu_scroll_bar
magic_menu_scroll_bar:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AF0, 0x2
.globl D_801D2AF2
D_801D2AF2:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AF2, 0x2
.globl D_801D2AF4
D_801D2AF4:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AF4, 0x2
.globl D_801D2AF6
D_801D2AF6:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AF6, 0x2
.globl D_801D2AF8
D_801D2AF8:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AF8, 0x2
.globl D_801D2AFA
D_801D2AFA:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AFA, 0x2
.globl D_801D2AFC
D_801D2AFC:
    .incbin "orig/psx/MENU/MGICMENU.MNU", 0x2AFC, 0x4
