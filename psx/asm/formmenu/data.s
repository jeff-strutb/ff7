# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data formmenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x0, 0x198

# @data formmenu 801D1CF8 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x1CF8, 0x4
.globl phs_texts
phs_texts:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x1CFC, 0x98
.globl D_801D1D94
D_801D1D94:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x1D94, 0x246
.globl phs_equipment_words
phs_equipment_words:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x1FDA, 0x5A
.globl phs_step_before
phs_step_before:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2034, 0x4
.globl phs_step
phs_step:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2038, 0x3C
.globl phs_title_window
phs_title_window:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2074, 0x10
.globl phs_windows
phs_windows:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2084, 0xA
.globl D_801D208E
D_801D208E:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x208E, 0x6
.globl D_801D2094
D_801D2094:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2094, 0x2
.globl D_801D2096
D_801D2096:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2096, 0x6
.globl D_801D209C
D_801D209C:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x209C, 0x2
.globl D_801D209E
D_801D209E:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x209E, 0x5E
.globl phs_party_size
phs_party_size:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x20FC, 0x4
.globl phs_drawing_list
phs_drawing_list:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2100, 0x4
.globl phs_drawing_lists
phs_drawing_lists:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2104, 0x8
.globl phs_cursors
phs_cursors:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x210C, 0xA
.globl D_801D2116
D_801D2116:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2116, 0x1
.globl D_801D2117
D_801D2117:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2117, 0x11
.globl D_801D2128
D_801D2128:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2128, 0x1
.globl D_801D2129
D_801D2129:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2129, 0x1B
.globl phs_draw_envs
phs_draw_envs:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x2144, 0xB8
.globl phs_display_envs
phs_display_envs:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x21FC, 0x1228
.globl phs_reserve
phs_reserve:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3424, 0x8
.globl D_801D342C
D_801D342C:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x342C, 0x4
.globl phs_holding
phs_holding:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3430, 0x4
.globl phs_alone
phs_alone:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3434, 0x4
.globl phs_looked_at
phs_looked_at:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3438, 0x4
.globl phs_groups
phs_groups:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x343C, 0x4
.globl phs_first
phs_first:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3440, 0x4
.globl phs_first_place
phs_first_place:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3444, 0x4
.globl phs_second
phs_second:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3448, 0x4
.globl phs_second_place
phs_second_place:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x344C, 0x14
.globl phs_kept_palettes
phs_kept_palettes:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x3460, 0x5000
.globl phs_kept_pictures
phs_kept_pictures:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0x8460, 0x5A00
.globl phs_kept_party_palettes
phs_kept_party_palettes:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xDE60, 0xC00
.globl phs_first_step
phs_first_step:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xEA60, 0x4
.globl phs_picture
phs_picture:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xEA64, 0x4
.globl phs_state
phs_state:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xEA68, 0x4
.globl phs_first_column
phs_first_column:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xEA6C, 0x4
.globl phs_first_row
phs_first_row:
    .incbin "orig/psx/MENU/FORMMENU.MNU", 0xEA70, 0x4
