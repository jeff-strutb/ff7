# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data limtmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x14, 0x4

# @data limtmenu 801D1320 D_801D1320
.section .data.D_801D1320, "aw", @progbits
.globl D_801D1320
D_801D1320:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x1320, 0x4
.globl limit_attacks
limit_attacks:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x1324, 0xE04
.globl limit_menu_texts
limit_menu_texts:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2128, 0x90
.globl D_801D21B8
D_801D21B8:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x21B8, 0x24
.globl D_801D21DC
D_801D21DC:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x21DC, 0x48
.globl D_801D2224
D_801D2224:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2224, 0xB4
.globl D_801D22D8
D_801D22D8:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x22D8, 0x24
.globl D_801D22FC
D_801D22FC:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x22FC, 0x24
.globl limit_menu_step
limit_menu_step:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2320, 0x4
.globl limit_menu_windows
limit_menu_windows:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2324, 0xA
.globl D_801D232E
D_801D232E:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x232E, 0x8
.globl D_801D2336
D_801D2336:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2336, 0x6
.globl D_801D233C
D_801D233C:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x233C, 0x2
.globl D_801D233E
D_801D233E:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x233E, 0x6
.globl limit_menu_gauge_colours
limit_menu_gauge_colours:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2344, 0x1
.globl D_801D2345
D_801D2345:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2345, 0x1
.globl D_801D2346
D_801D2346:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2346, 0x4
.globl D_801D234A
D_801D234A:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x234A, 0x1
.globl D_801D234B
D_801D234B:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x234B, 0x1
.globl D_801D234C
D_801D234C:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x234C, 0x10
.globl limit_menu_cursors
limit_menu_cursors:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x235C, 0xA
.globl D_801D2366
D_801D2366:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2366, 0x1
.globl D_801D2367
D_801D2367:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2367, 0x11
.globl D_801D2378
D_801D2378:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2378, 0x12
.globl D_801D238A
D_801D238A:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x238A, 0x1
.globl D_801D238B
D_801D238B:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x238B, 0x7
.globl D_801D2392
D_801D2392:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2392, 0xB
.globl D_801D239D
D_801D239D:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x239D, 0x12
.globl D_801D23AF
D_801D23AF:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x23AF, 0x61
.globl limit_menu_member
limit_menu_member:
    .incbin "orig/psx/MENU/LIMTMENU.MNU", 0x2410, 0x4
