# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data limtmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x14, 0x4

# @data limtmenu 801D1344 D_801D1344
.section .data.D_801D1344, "aw", @progbits
.globl D_801D1344
D_801D1344:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x1344, 0x4
.globl limit_attacks
limit_attacks:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x1348, 0xE04
.globl limit_menu_texts
limit_menu_texts:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x214C, 0x64
.globl D_801D21B0
D_801D21B0:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x21B0, 0x19
.globl D_801D21C9
D_801D21C9:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x21C9, 0x32
.globl D_801D21FB
D_801D21FB:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x21FB, 0x7D
.globl D_801D2278
D_801D2278:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2278, 0x19
.globl D_801D2291
D_801D2291:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2291, 0x1B
.globl limit_menu_step
limit_menu_step:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22AC, 0x4
.globl limit_menu_windows
limit_menu_windows:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22B0, 0xA
.globl D_801D22BA
D_801D22BA:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22BA, 0x8
.globl D_801D22C2
D_801D22C2:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22C2, 0x6
.globl D_801D22C8
D_801D22C8:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22C8, 0x2
.globl D_801D22CA
D_801D22CA:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22CA, 0x6
.globl limit_menu_gauge_colours
limit_menu_gauge_colours:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D0, 0x1
.globl D_801D22D1
D_801D22D1:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D1, 0x1
.globl D_801D22D2
D_801D22D2:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D2, 0x4
.globl D_801D22D6
D_801D22D6:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D6, 0x1
.globl D_801D22D7
D_801D22D7:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D7, 0x1
.globl D_801D22D8
D_801D22D8:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22D8, 0x10
.globl limit_menu_cursors
limit_menu_cursors:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22E8, 0xA
.globl D_801D22F2
D_801D22F2:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22F2, 0x1
.globl D_801D22F3
D_801D22F3:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x22F3, 0x11
.globl D_801D2304
D_801D2304:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2304, 0x12
.globl D_801D2316
D_801D2316:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2316, 0x1
.globl D_801D2317
D_801D2317:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2317, 0x7
.globl D_801D231E
D_801D231E:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x231E, 0xB
.globl D_801D2329
D_801D2329:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x2329, 0x12
.globl D_801D233B
D_801D233B:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x233B, 0x61
.globl limit_menu_member
limit_menu_member:
    .incbin "orig/psx-jp/MENU/LIMTMENU.MNU", 0x239C, 0x4
