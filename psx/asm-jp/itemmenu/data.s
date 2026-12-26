# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data itemmenu 801D01CC D_801D01CC
.section .data.D_801D01CC, "aw", @progbits
.globl D_801D01CC
D_801D01CC:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x1CC, 0x4

# @data itemmenu 801D33D0 item_replies
.section .data.item_replies, "aw", @progbits
.globl item_replies
item_replies:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x33D0, 0x28
.globl D_801D33F8
D_801D33F8:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x33F8, 0x398
.globl D_801D3790
D_801D3790:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3790, 0x28
.globl item_name_order
item_name_order:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x37B8, 0x280
.globl materia_worths
materia_worths:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3A38, 0x5C
.globl item_menu_picture
item_menu_picture:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3A94, 0x444
.globl item_menu_words
item_menu_words:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3ED8, 0x18
.globl D_801D3EF0
D_801D3EF0:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3EF0, 0x1D
.globl D_801D3F0D
D_801D3F0D:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F0D, 0x37
.globl item_menu_windows
item_menu_windows:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F44, 0x18
.globl D_801D3F5C
D_801D3F5C:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F5C, 0x2
.globl D_801D3F5E
D_801D3F5E:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F5E, 0xE
.globl item_exchange_holding
item_exchange_holding:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F6C, 0x4
.globl item_exchange_column
item_exchange_column:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F70, 0x4
.globl item_exchange_place
item_exchange_place:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F74, 0x4
.globl key_item_list
key_item_list:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3F78, 0x4C
.globl item_menu_cursors
item_menu_cursors:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FC4, 0x2
.globl D_801D3FC6
D_801D3FC6:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FC6, 0x6
.globl D_801D3FCC
D_801D3FCC:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FCC, 0x2
.globl D_801D3FCE
D_801D3FCE:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FCE, 0x5
.globl D_801D3FD3
D_801D3FD3:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FD3, 0x5
.globl D_801D3FD8
D_801D3FD8:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FD8, 0x6
.globl D_801D3FDE
D_801D3FDE:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FDE, 0x2
.globl D_801D3FE0
D_801D3FE0:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FE0, 0x1
.globl D_801D3FE1
D_801D3FE1:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FE1, 0x12
.globl D_801D3FF3
D_801D3FF3:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FF3, 0x9
.globl D_801D3FFC
D_801D3FFC:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x3FFC, 0x8
.globl D_801D4004
D_801D4004:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4004, 0x1
.globl D_801D4005
D_801D4005:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4005, 0x4
.globl D_801D4009
D_801D4009:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4009, 0xE
.globl D_801D4017
D_801D4017:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4017, 0x9
.globl D_801D4020
D_801D4020:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4020, 0x8
.globl D_801D4028
D_801D4028:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4028, 0x1
.globl D_801D4029
D_801D4029:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4029, 0x4
.globl D_801D402D
D_801D402D:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x402D, 0x3
.globl item_menu_step
item_menu_step:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4030, 0x4
.globl item_scroll_bar
item_scroll_bar:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4034, 0x2
.globl D_801D4036
D_801D4036:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4036, 0x2
.globl D_801D4038
D_801D4038:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4038, 0x2
.globl D_801D403A
D_801D403A:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x403A, 0x2
.globl D_801D403C
D_801D403C:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x403C, 0x2
.globl D_801D403E
D_801D403E:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x403E, 0x2
.globl D_801D4040
D_801D4040:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4040, 0x4
.globl item_menu_wait
item_menu_wait:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4044, 0x4
.globl item_menu_message
item_menu_message:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4048, 0x100
.globl stolen_materia
stolen_materia:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4148, 0xBC
.globl D_801D4204
D_801D4204:
    .incbin "orig/psx-jp/MENU/ITEMMENU.MNU", 0x4204, 0x4
