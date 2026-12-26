# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data shopmenu 801D0044 D_801D0044
.section .data.D_801D0044, "aw", @progbits
.globl D_801D0044
D_801D0044:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x44, 0x4

# @data shopmenu 801D0064 D_801D0064
.section .data.D_801D0064, "aw", @progbits
.globl D_801D0064
D_801D0064:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x64, 0x4

# @data shopmenu 801D42C8 shop_titles
.section .data.shop_titles, "aw", @progbits
.globl shop_titles
shop_titles:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x42C8, 0xB4
.globl shop_speeches
shop_speeches:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x437C, 0x2E
.globl D_801D43AA
D_801D43AA:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x43AA, 0x2E
.globl D_801D43D8
D_801D43D8:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x43D8, 0x2E
.globl D_801D4406
D_801D4406:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4406, 0x2E
.globl D_801D4434
D_801D4434:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4434, 0x2E0
.globl shops
shops:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4714, 0x1
.globl D_801D4715
D_801D4715:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4715, 0x1
.globl D_801D4716
D_801D4716:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4716, 0x2
.globl D_801D4718
D_801D4718:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x4718, 0x4
.globl D_801D471C
D_801D471C:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x471C, 0x1A38
.globl element_names
element_names:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6154, 0x18C
.globl D_801D62E0
D_801D62E0:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x62E0, 0x14
.globl D_801D62F4
D_801D62F4:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x62F4, 0x78
.globl D_801D636C
D_801D636C:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x636C, 0x14
.globl D_801D6380
D_801D6380:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6380, 0x14
.globl D_801D6394
D_801D6394:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6394, 0x14
.globl D_801D63A8
D_801D63A8:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x63A8, 0x28
.globl D_801D63D0
D_801D63D0:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x63D0, 0x64
.globl D_801D6434
D_801D6434:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6434, 0x3C
.globl D_801D6470
D_801D6470:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6470, 0x14
.globl D_801D6484
D_801D6484:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6484, 0x104
.globl fade_grey
fade_grey:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6588, 0x1A6
.globl shop_growth_texts
shop_growth_texts:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x672E, 0x5C
.globl D_801D678A
D_801D678A:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x678A, 0x2
.globl shop_labels
shop_labels:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x678C, 0x14
.globl D_801D67A0
D_801D67A0:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x67A0, 0x50
.globl D_801D67F0
D_801D67F0:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x67F0, 0x14
.globl D_801D6804
D_801D6804:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6804, 0x50
.globl shop_price_table
shop_price_table:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x6854, 0x804
.globl shop_step
shop_step:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7058, 0x4
.globl shop_windows
shop_windows:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x705C, 0x8
.globl D_801D7064
D_801D7064:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7064, 0x2
.globl D_801D7066
D_801D7066:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7066, 0x6
.globl D_801D706C
D_801D706C:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x706C, 0x2
.globl D_801D706E
D_801D706E:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x706E, 0x2
.globl D_801D7070
D_801D7070:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7070, 0x2
.globl D_801D7072
D_801D7072:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7072, 0x1A
.globl D_801D708C
D_801D708C:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x708C, 0x2
.globl D_801D708E
D_801D708E:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x708E, 0x6
.globl D_801D7094
D_801D7094:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7094, 0x2
.globl D_801D7096
D_801D7096:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7096, 0x10
.globl D_801D70A6
D_801D70A6:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70A6, 0x2
.globl D_801D70A8
D_801D70A8:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70A8, 0x2
.globl D_801D70AA
D_801D70AA:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70AA, 0x2
.globl D_801D70AC
D_801D70AC:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70AC, 0x2
.globl D_801D70AE
D_801D70AE:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70AE, 0x10
.globl D_801D70BE
D_801D70BE:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70BE, 0x16
.globl shop_title_window
shop_title_window:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70D4, 0x8
.globl shop_materia_info
shop_materia_info:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70DC, 0x4
.globl shop_prices
shop_prices:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70E0, 0x4
.globl shop_number
shop_number:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70E4, 0x4
.globl shop_title
shop_title:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70E8, 0x4
.globl shop_speech
shop_speech:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70EC, 0x4
.globl shop_unread
shop_unread:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70F0, 0x4
.globl shop_state
shop_state:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70F4, 0x4
.globl shop_picture
shop_picture:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70F8, 0x4
.globl shop_draw_list
shop_draw_list:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x70FC, 0x4
.globl shop_draw_lists
shop_draw_lists:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7100, 0x8
.globl shop_materia_facts
shop_materia_facts:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x7108, 0x2400
.globl shop_draw_environments
shop_draw_environments:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9508, 0x5C
.globl D_801D9564
D_801D9564:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9564, 0x5C
.globl shop_display_environments
shop_display_environments:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x95C0, 0x14
.globl D_801D95D4
D_801D95D4:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x95D4, 0x14
.globl shop_cursors
shop_cursors:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x95E8, 0xA
.globl D_801D95F2
D_801D95F2:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x95F2, 0xA
.globl D_801D95FC
D_801D95FC:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x95FC, 0x6
.globl D_801D9602
D_801D9602:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9602, 0x3
.globl D_801D9605
D_801D9605:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9605, 0x9
.globl D_801D960E
D_801D960E:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x960E, 0x6
.globl D_801D9614
D_801D9614:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9614, 0x2
.globl D_801D9616
D_801D9616:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9616, 0x1
.globl D_801D9617
D_801D9617:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9617, 0x4
.globl D_801D961B
D_801D961B:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x961B, 0x5
.globl D_801D9620
D_801D9620:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9620, 0x6
.globl D_801D9626
D_801D9626:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9626, 0x3
.globl D_801D9629
D_801D9629:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x9629, 0x35
.globl D_801D965E
D_801D965E:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x965E, 0x3E
.globl shop_scroll_bar
shop_scroll_bar:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x969C, 0x2
.globl D_801D969E
D_801D969E:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x969E, 0x2
.globl D_801D96A0
D_801D96A0:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96A0, 0x2
.globl D_801D96A2
D_801D96A2:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96A2, 0x2
.globl D_801D96A4
D_801D96A4:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96A4, 0x2
.globl D_801D96A6
D_801D96A6:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96A6, 0x2
.globl D_801D96A8
D_801D96A8:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96A8, 0x14
.globl shop_saved_palettes
shop_saved_palettes:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0x96BC, 0x2800
.globl shop_saved_texture
shop_saved_texture:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0xBEBC, 0x2D00
.globl shop_saved_portrait_palettes
shop_saved_portrait_palettes:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0xEBBC, 0x600
.globl shop_amount
shop_amount:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0xF1BC, 0x4
.globl shop_amount_slide
shop_amount_slide:
    .incbin "orig/psx/MENU/SHOPMENU.MNU", 0xF1C0, 0x4
