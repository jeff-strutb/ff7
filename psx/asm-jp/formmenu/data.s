# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data formmenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x0, 0x198

# @data formmenu 801D1C94 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1C94, 0x4
.globl phs_texts
phs_texts:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1C98, 0x50
.globl D_801D1CE8
D_801D1CE8:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1CE8, 0x181
.globl phs_equipment_words
phs_equipment_words:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1E69, 0xB7
.globl phs_step_before
phs_step_before:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F20, 0x4
.globl phs_step
phs_step:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F24, 0x3C
.globl phs_title_window
phs_title_window:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F60, 0x10
.globl phs_windows
phs_windows:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F70, 0xA
.globl D_801D1F7A
D_801D1F7A:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F7A, 0x6
.globl D_801D1F80
D_801D1F80:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F80, 0x2
.globl D_801D1F82
D_801D1F82:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F82, 0x6
.globl D_801D1F88
D_801D1F88:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F88, 0x2
.globl D_801D1F8A
D_801D1F8A:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1F8A, 0x5E
.globl phs_party_size
phs_party_size:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1FE8, 0x4
.globl phs_drawing_list
phs_drawing_list:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1FEC, 0x4
.globl phs_drawing_lists
phs_drawing_lists:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1FF0, 0x8
.globl phs_cursors
phs_cursors:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x1FF8, 0xA
.globl D_801D2002
D_801D2002:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x2002, 0x1
.globl D_801D2003
D_801D2003:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x2003, 0x11
.globl D_801D2014
D_801D2014:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x2014, 0x1
.globl D_801D2015
D_801D2015:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x2015, 0x1B
.globl phs_draw_envs
phs_draw_envs:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x2030, 0xB8
.globl phs_display_envs
phs_display_envs:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x20E8, 0x1228
.globl phs_reserve
phs_reserve:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3310, 0x8
.globl D_801D3318
D_801D3318:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3318, 0x4
.globl phs_holding
phs_holding:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x331C, 0x4
.globl phs_alone
phs_alone:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3320, 0x4
.globl phs_looked_at
phs_looked_at:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3324, 0x4
.globl phs_groups
phs_groups:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3328, 0x4
.globl phs_first
phs_first:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x332C, 0x4
.globl phs_first_place
phs_first_place:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3330, 0x4
.globl phs_second
phs_second:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3334, 0x4
.globl phs_second_place
phs_second_place:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x3338, 0x14
.globl phs_kept_palettes
phs_kept_palettes:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x334C, 0x5000
.globl phs_kept_pictures
phs_kept_pictures:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0x834C, 0x5A00
.globl phs_kept_party_palettes
phs_kept_party_palettes:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xDD4C, 0xC00
.globl phs_first_step
phs_first_step:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xE94C, 0x4
.globl phs_picture
phs_picture:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xE950, 0x4
.globl phs_state
phs_state:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xE954, 0x4
.globl phs_first_column
phs_first_column:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xE958, 0x4
.globl phs_first_row
phs_first_row:
    .incbin "orig/psx-jp/MENU/FORMMENU.MNU", 0xE95C, 0x4
