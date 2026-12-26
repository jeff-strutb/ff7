# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data statmenu 801D1968 status_page
.section .data.status_page, "aw", @progbits
.globl status_page
status_page:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1968, 0x4
.globl status_element_names
status_element_names:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x196C, 0x5C
.globl status_names
status_names:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x19C8, 0x21C
.globl status_menu_texts
status_menu_texts:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1BE4, 0xF
.globl D_801D1BF3
D_801D1BF3:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1BF3, 0x87
.globl D_801D1C7A
D_801D1C7A:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1C7A, 0x5A
.globl D_801D1CD4
D_801D1CD4:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1CD4, 0x69
.globl D_801D1D3D
D_801D1D3D:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1D3D, 0x2D
.globl D_801D1D6A
D_801D1D6A:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1D6A, 0x12
.globl status_menu_window
status_menu_window:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1D7C, 0x6
.globl D_801D1D82
D_801D1D82:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1D82, 0x10
.globl D_801D1D92
D_801D1D92:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1D92, 0x3A
.globl status_menu_gauge_colours
status_menu_gauge_colours:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DCC, 0x1
.globl D_801D1DCD
D_801D1DCD:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DCD, 0x1
.globl D_801D1DCE
D_801D1DCE:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DCE, 0x4
.globl D_801D1DD2
D_801D1DD2:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DD2, 0x1
.globl D_801D1DD3
D_801D1DD3:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DD3, 0x1
.globl D_801D1DD4
D_801D1DD4:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DD4, 0x10
.globl status_menu_cursors
status_menu_cursors:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1DE4, 0x38
.globl status_menu_member
status_menu_member:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1E1C, 0x4
.globl status_menu_packets
status_menu_packets:
    .incbin "orig/psx/MENU/STATMENU.MNU", 0x1E20, 0x4000
