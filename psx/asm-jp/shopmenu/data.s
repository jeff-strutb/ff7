# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data shopmenu 801D0044 D_801D0044
.section .data.D_801D0044, "aw", @progbits
.globl D_801D0044
D_801D0044:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x44, 0x4

# @data shopmenu 801D0064 D_801D0064
.section .data.D_801D0064, "aw", @progbits
.globl D_801D0064
D_801D0064:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x64, 0x4

# @data shopmenu 801D40D8 shop_titles
.section .data.shop_titles, "aw", @progbits
.globl shop_titles
shop_titles:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x40D8, 0xB4
.globl shop_speeches
shop_speeches:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x418C, 0x14
.globl D_801D41A0
D_801D41A0:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x41A0, 0x14
.globl D_801D41B4
D_801D41B4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x41B4, 0x14
.globl D_801D41C8
D_801D41C8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x41C8, 0x14
.globl D_801D41DC
D_801D41DC:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x41DC, 0x398
.globl shops
shops:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x4574, 0x1
.globl D_801D4575
D_801D4575:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x4575, 0x1
.globl D_801D4576
D_801D4576:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x4576, 0x2
.globl D_801D4578
D_801D4578:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x4578, 0x4
.globl D_801D457C
D_801D457C:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x457C, 0x1AE8
.globl D_801D6064
D_801D6064:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6064, 0x10
.globl D_801D6074
D_801D6074:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6074, 0x70
.globl D_801D60E4
D_801D60E4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x60E4, 0x10
.globl D_801D60F4
D_801D60F4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x60F4, 0x10
.globl D_801D6104
D_801D6104:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6104, 0x10
.globl D_801D6114
D_801D6114:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6114, 0x20
.globl D_801D6134
D_801D6134:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6134, 0x50
.globl D_801D6184
D_801D6184:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6184, 0x30
.globl D_801D61B4
D_801D61B4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x61B4, 0x10
.globl D_801D61C4
D_801D61C4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x61C4, 0xD0
.globl fade_grey
fade_grey:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6294, 0x10E
.globl shop_growth_texts
shop_growth_texts:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x63A2, 0x56
.globl shop_labels
shop_labels:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x63F8, 0x10
.globl D_801D6408
D_801D6408:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6408, 0x40
.globl D_801D6448
D_801D6448:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6448, 0x10
.globl D_801D6458
D_801D6458:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6458, 0x10
.globl D_801D6468
D_801D6468:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6468, 0x30
.globl shop_price_table
shop_price_table:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6498, 0x804
.globl shop_step
shop_step:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6C9C, 0x4
.globl shop_figure_letters
shop_figure_letters:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CA0, 0x8
.globl D_801D6CA8
D_801D6CA8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CA8, 0x8
.globl shop_windows
shop_windows:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CB0, 0x8
.globl D_801D6CB8
D_801D6CB8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CB8, 0x2
.globl D_801D6CBA
D_801D6CBA:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CBA, 0x6
.globl D_801D6CC0
D_801D6CC0:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CC0, 0x2
.globl D_801D6CC2
D_801D6CC2:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CC2, 0x2
.globl D_801D6CC4
D_801D6CC4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CC4, 0x2
.globl D_801D6CC6
D_801D6CC6:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CC6, 0x1A
.globl D_801D6CE0
D_801D6CE0:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CE0, 0x2
.globl D_801D6CE2
D_801D6CE2:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CE2, 0x6
.globl D_801D6CE8
D_801D6CE8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CE8, 0x2
.globl D_801D6CEA
D_801D6CEA:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CEA, 0x10
.globl D_801D6CFA
D_801D6CFA:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CFA, 0x2
.globl D_801D6CFC
D_801D6CFC:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CFC, 0x2
.globl D_801D6CFE
D_801D6CFE:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6CFE, 0x2
.globl D_801D6D00
D_801D6D00:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D00, 0x2
.globl D_801D6D02
D_801D6D02:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D02, 0x10
.globl D_801D6D12
D_801D6D12:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D12, 0x16
.globl shop_title_window
shop_title_window:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D28, 0x8
.globl shop_materia_info
shop_materia_info:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D30, 0x4
.globl shop_prices
shop_prices:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D34, 0x4
.globl shop_number
shop_number:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D38, 0x4
.globl shop_title
shop_title:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D3C, 0x4
.globl shop_speech
shop_speech:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D40, 0x4
.globl shop_unread
shop_unread:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D44, 0x4
.globl shop_state
shop_state:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D48, 0x4
.globl shop_picture
shop_picture:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D4C, 0x4
.globl shop_draw_list
shop_draw_list:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D50, 0x4
.globl shop_draw_lists
shop_draw_lists:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D54, 0x8
.globl shop_materia_facts
shop_materia_facts:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x6D5C, 0x2400
.globl shop_draw_environments
shop_draw_environments:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x915C, 0x5C
.globl D_801D91B8
D_801D91B8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x91B8, 0x5C
.globl shop_display_environments
shop_display_environments:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9214, 0x14
.globl D_801D9228
D_801D9228:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9228, 0x14
.globl shop_cursors
shop_cursors:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x923C, 0xA
.globl D_801D9246
D_801D9246:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9246, 0xA
.globl D_801D9250
D_801D9250:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9250, 0x6
.globl D_801D9256
D_801D9256:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9256, 0x3
.globl D_801D9259
D_801D9259:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9259, 0x9
.globl D_801D9262
D_801D9262:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9262, 0x6
.globl D_801D9268
D_801D9268:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9268, 0x2
.globl D_801D926A
D_801D926A:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x926A, 0x1
.globl D_801D926B
D_801D926B:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x926B, 0x4
.globl D_801D926F
D_801D926F:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x926F, 0x5
.globl D_801D9274
D_801D9274:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9274, 0x6
.globl D_801D927A
D_801D927A:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x927A, 0x3
.globl D_801D927D
D_801D927D:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x927D, 0x35
.globl D_801D92B2
D_801D92B2:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92B2, 0x3E
.globl shop_scroll_bar
shop_scroll_bar:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92F0, 0x2
.globl D_801D92F2
D_801D92F2:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92F2, 0x2
.globl D_801D92F4
D_801D92F4:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92F4, 0x2
.globl D_801D92F6
D_801D92F6:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92F6, 0x2
.globl D_801D92F8
D_801D92F8:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92F8, 0x2
.globl D_801D92FA
D_801D92FA:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92FA, 0x2
.globl D_801D92FC
D_801D92FC:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x92FC, 0x14
.globl shop_saved_palettes
shop_saved_palettes:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0x9310, 0x2800
.globl shop_saved_texture
shop_saved_texture:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0xBB10, 0x2D00
.globl shop_saved_portrait_palettes
shop_saved_portrait_palettes:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0xE810, 0x600
.globl shop_amount
shop_amount:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0xEE10, 0x4
.globl shop_amount_slide
shop_amount_slide:
    .incbin "orig/psx-jp/MENU/SHOPMENU.MNU", 0xEE14, 0x4
