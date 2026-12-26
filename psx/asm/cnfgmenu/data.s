# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data cnfgmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x14, 0x4

# @data cnfgmenu 801D1AA8 config_step
.section .data.config_step, "aw", @progbits
.globl config_step
config_step:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1AA8, 0x4
.globl button_pictures
button_pictures:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1AAC, 0x1
.globl D_801D1AAD
D_801D1AAD:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1AAD, 0x2E
.globl D_801D1ADB
D_801D1ADB:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1ADB, 0x1
.globl config_button_order
config_button_order:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1ADC, 0xC
.globl config_texts
config_texts:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1AE8, 0x360
.globl D_801D1E48
D_801D1E48:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1E48, 0x60
.globl D_801D1EA8
D_801D1EA8:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1EA8, 0x60
.globl D_801D1F08
D_801D1F08:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x1F08, 0x210
.globl D_801D2118
D_801D2118:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2118, 0x30
.globl D_801D2148
D_801D2148:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2148, 0xF0
.globl D_801D2238
D_801D2238:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2238, 0x1B0
.globl D_801D23E8
D_801D23E8:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x23E8, 0x30
.globl D_801D2418
D_801D2418:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2418, 0x60
.globl config_colour_letters
config_colour_letters:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2478, 0x6
.globl D_801D247E
D_801D247E:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x247E, 0x6
.globl D_801D2484
D_801D2484:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2484, 0x8
.globl config_magic_orders
config_magic_orders:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x248C, 0x1C
.globl D_801D24A8
D_801D24A8:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24A8, 0x2
.globl D_801D24AA
D_801D24AA:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24AA, 0xE
.globl config_pad_held
config_pad_held:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24B8, 0x2
.globl config_pad_before
config_pad_before:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24BA, 0x2
.globl config_pad_pressed
config_pad_pressed:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24BC, 0x4
.globl config_needed_uses
config_needed_uses:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24C0, 0xC
.globl config_cursors
config_cursors:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24CC, 0xB
.globl D_801D24D7
D_801D24D7:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24D7, 0x11
.globl D_801D24E8
D_801D24E8:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24E8, 0x1
.globl D_801D24E9
D_801D24E9:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24E9, 0x12
.globl D_801D24FB
D_801D24FB:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x24FB, 0x2D
.globl config_button_row
config_button_row:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x2528, 0x4
.globl config_colours
config_colours:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x252C, 0x1
.globl D_801D252D
D_801D252D:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x252D, 0x1
.globl D_801D252E
D_801D252E:
    .incbin "orig/psx/MENU/CNFGMENU.MNU", 0x252E, 0xA
