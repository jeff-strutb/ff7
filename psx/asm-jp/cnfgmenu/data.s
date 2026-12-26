# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data cnfgmenu 801D0014 D_801D0014
.section .data.D_801D0014, "aw", @progbits
.globl D_801D0014
D_801D0014:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x14, 0x4

# @data cnfgmenu 801D1A20 config_step
.section .data.config_step, "aw", @progbits
.globl config_step
config_step:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A20, 0x4
.globl button_pictures
button_pictures:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A24, 0x1
.globl D_801D1A25
D_801D1A25:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A25, 0x2E
.globl D_801D1A53
D_801D1A53:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A53, 0x1
.globl config_button_order
config_button_order:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A54, 0xC
.globl config_texts
config_texts:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1A60, 0x1F8
.globl D_801D1C58
D_801D1C58:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1C58, 0x38
.globl D_801D1C90
D_801D1C90:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1C90, 0x38
.globl D_801D1CC8
D_801D1CC8:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1CC8, 0x54
.globl D_801D1D1C
D_801D1D1C:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1D1C, 0x8C
.globl config_colour_letters
config_colour_letters:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1DA8, 0x1C
.globl D_801D1DC4
D_801D1DC4:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1DC4, 0x1C
.globl D_801D1DE0
D_801D1DE0:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1DE0, 0x1C
.globl D_801D1DFC
D_801D1DFC:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1DFC, 0x1C
.globl D_801D1E18
D_801D1E18:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1E18, 0x8C
.globl D_801D1EA4
D_801D1EA4:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1EA4, 0xFC
.globl D_801D1FA0
D_801D1FA0:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1FA0, 0x1C
.globl D_801D1FBC
D_801D1FBC:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1FBC, 0x38
.globl config_magic_orders
config_magic_orders:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x1FF4, 0x1C
.globl D_801D2010
D_801D2010:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2010, 0x2
.globl D_801D2012
D_801D2012:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2012, 0xE
.globl config_pad_held
config_pad_held:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2020, 0x2
.globl config_pad_before
config_pad_before:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2022, 0x2
.globl config_pad_pressed
config_pad_pressed:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2024, 0x4
.globl config_needed_uses
config_needed_uses:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2028, 0xC
.globl config_cursors
config_cursors:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2034, 0xB
.globl D_801D203F
D_801D203F:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x203F, 0x11
.globl D_801D2050
D_801D2050:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2050, 0x1
.globl D_801D2051
D_801D2051:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2051, 0x12
.globl D_801D2063
D_801D2063:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2063, 0x2D
.globl config_button_row
config_button_row:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2090, 0x4
.globl config_colours
config_colours:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2094, 0x1
.globl D_801D2095
D_801D2095:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2095, 0x1
.globl D_801D2096
D_801D2096:
    .incbin "orig/psx-jp/MENU/CNFGMENU.MNU", 0x2096, 0xA
