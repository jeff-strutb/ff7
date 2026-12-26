# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data itemmenu 801D01CC D_801D01CC
.section .data.D_801D01CC, "aw", @progbits
.globl D_801D01CC
D_801D01CC:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x1CC, 0x4

# @data itemmenu 801D3260 item_replies
.section .data.item_replies, "aw", @progbits
.globl item_replies
item_replies:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3260, 0x22
.globl D_801D3282
D_801D3282:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3282, 0x30E
.globl D_801D3590
D_801D3590:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3590, 0x24
.globl item_name_order
item_name_order:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x35B4, 0x280
.globl materia_worths
materia_worths:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3834, 0x5C
.globl item_menu_picture
item_menu_picture:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3890, 0x444
.globl item_menu_words
item_menu_words:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3CD4, 0x24
.globl D_801D3CF8
D_801D3CF8:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3CF8, 0x2D
.globl D_801D3D25
D_801D3D25:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D25, 0x37
.globl item_menu_windows
item_menu_windows:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D5C, 0x18
.globl D_801D3D74
D_801D3D74:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D74, 0x2
.globl D_801D3D76
D_801D3D76:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D76, 0xE
.globl item_exchange_holding
item_exchange_holding:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D84, 0x4
.globl item_exchange_column
item_exchange_column:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D88, 0x4
.globl item_exchange_place
item_exchange_place:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D8C, 0x4
.globl key_item_list
key_item_list:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3D90, 0x4C
.globl item_menu_cursors
item_menu_cursors:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DDC, 0x2
.globl D_801D3DDE
D_801D3DDE:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DDE, 0x6
.globl D_801D3DE4
D_801D3DE4:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DE4, 0x2
.globl D_801D3DE6
D_801D3DE6:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DE6, 0x5
.globl D_801D3DEB
D_801D3DEB:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DEB, 0x5
.globl D_801D3DF0
D_801D3DF0:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DF0, 0x6
.globl D_801D3DF6
D_801D3DF6:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DF6, 0x3
.globl D_801D3DF9
D_801D3DF9:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3DF9, 0x12
.globl D_801D3E0B
D_801D3E0B:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E0B, 0x9
.globl D_801D3E14
D_801D3E14:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E14, 0x8
.globl D_801D3E1C
D_801D3E1C:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E1C, 0x1
.globl D_801D3E1D
D_801D3E1D:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E1D, 0x4
.globl D_801D3E21
D_801D3E21:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E21, 0xE
.globl D_801D3E2F
D_801D3E2F:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E2F, 0x9
.globl D_801D3E38
D_801D3E38:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E38, 0x8
.globl D_801D3E40
D_801D3E40:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E40, 0x1
.globl D_801D3E41
D_801D3E41:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E41, 0x4
.globl D_801D3E45
D_801D3E45:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E45, 0x3
.globl item_menu_step
item_menu_step:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E48, 0x4
.globl item_scroll_bar
item_scroll_bar:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E4C, 0x2
.globl D_801D3E4E
D_801D3E4E:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E4E, 0x2
.globl D_801D3E50
D_801D3E50:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E50, 0x2
.globl D_801D3E52
D_801D3E52:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E52, 0x2
.globl D_801D3E54
D_801D3E54:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E54, 0x2
.globl D_801D3E56
D_801D3E56:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E56, 0x2
.globl D_801D3E58
D_801D3E58:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E58, 0x4
.globl item_menu_wait
item_menu_wait:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E5C, 0x4
.globl item_menu_message
item_menu_message:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3E60, 0x100
.globl stolen_materia
stolen_materia:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x3F60, 0xBC
.globl D_801D401C
D_801D401C:
    .incbin "orig/psx/MENU/ITEMMENU.MNU", 0x401C, 0x4
