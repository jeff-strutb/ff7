# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data eqipmenu 801D0044 D_801D0044
.section .data.D_801D0044, "aw", @progbits
.globl D_801D0044
D_801D0044:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x44, 0x4

# @data eqipmenu 801D0074 D_801D0074
.section .data.D_801D0074, "aw", @progbits
.globl D_801D0074
D_801D0074:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x74, 0x4

# @data eqipmenu 801D00A4 D_801D00A4
.section .data.D_801D00A4, "aw", @progbits
.globl D_801D00A4
D_801D00A4:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xA4, 0x4

# @data eqipmenu 801D00CC D_801D00CC
.section .data.D_801D00CC, "aw", @progbits
.globl D_801D00CC
D_801D00CC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xCC, 0x4

# @data eqipmenu 801D82A4 equipment_menu_texts
.section .data.equipment_menu_texts, "aw", @progbits
.globl equipment_menu_texts
equipment_menu_texts:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x82A4, 0x78
.globl D_801D831C
D_801D831C:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x831C, 0x54
.globl D_801D8370
D_801D8370:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8370, 0x18
.globl D_801D8388
D_801D8388:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8388, 0x48
.globl equipment_menu_windows
equipment_menu_windows:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x83D0, 0xA
.globl D_801D83DA
D_801D83DA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x83DA, 0x8
.globl D_801D83E2
D_801D83E2:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x83E2, 0x8
.globl D_801D83EA
D_801D83EA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x83EA, 0xE
.globl element_names
element_names:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x83F8, 0x5C
.globl materia_trash_texts
materia_trash_texts:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8454, 0x6C
.globl materia_locked_text
materia_locked_text:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x84C0, 0x24
.globl materia_menu_texts
materia_menu_texts:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x84E4, 0xA0
.globl D_801D8584
D_801D8584:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8584, 0x14
.globl D_801D8598
D_801D8598:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8598, 0x14
.globl D_801D85AC
D_801D85AC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x85AC, 0x64
.globl D_801D8610
D_801D8610:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8610, 0x14
.globl D_801D8624
D_801D8624:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8624, 0x14
.globl D_801D8638
D_801D8638:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8638, 0x14
.globl D_801D864C
D_801D864C:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x864C, 0x28
.globl D_801D8674
D_801D8674:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8674, 0x64
.globl D_801D86D8
D_801D86D8:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x86D8, 0x3C
.globl D_801D8714
D_801D8714:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8714, 0x14
.globl D_801D8728
D_801D8728:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8728, 0x104
.globl exchange_is_open
exchange_is_open:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x882C, 0x4
.globl materia_menu_step
materia_menu_step:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8830, 0x4
.globl ability_windows
ability_windows:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8834, 0x2
.globl D_801D8836
D_801D8836:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8836, 0x4
.globl D_801D883A
D_801D883A:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x883A, 0x2
.globl D_801D883C
D_801D883C:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x883C, 0x2
.globl D_801D883E
D_801D883E:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x883E, 0x2
.globl D_801D8840
D_801D8840:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8840, 0x2
.globl D_801D8842
D_801D8842:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8842, 0x6
.globl D_801D8848
D_801D8848:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8848, 0x2
.globl D_801D884A
D_801D884A:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x884A, 0x1E
.globl materia_menu_windows
materia_menu_windows:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8868, 0xA
.globl D_801D8872
D_801D8872:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8872, 0x6
.globl D_801D8878
D_801D8878:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8878, 0x10
.globl D_801D8888
D_801D8888:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8888, 0x8
.globl D_801D8890
D_801D8890:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8890, 0x2
.globl D_801D8892
D_801D8892:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8892, 0x6
.globl D_801D8898
D_801D8898:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8898, 0x2
.globl D_801D889A
D_801D889A:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x889A, 0x6
.globl D_801D88A0
D_801D88A0:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88A0, 0x10
.globl D_801D88B0
D_801D88B0:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88B0, 0x2
.globl D_801D88B2
D_801D88B2:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88B2, 0x6
.globl D_801D88B8
D_801D88B8:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88B8, 0x8
.globl exchange_part
exchange_part:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88C0, 0x4
.globl exchange_row
exchange_row:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88C4, 0x4
.globl exchange_first
exchange_first:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88C8, 0x4
.globl exchange_slide_step
exchange_slide_step:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88CC, 0x4
.globl exchange_slide_way
exchange_slide_way:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88D0, 0x4
.globl exchange_holds
exchange_holds:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88D4, 0xC
.globl materia_model_angles
materia_model_angles:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88E0, 0xC
.globl D_801D88EC
D_801D88EC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88EC, 0xC
.globl equipment_list
equipment_list:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x88F8, 0x1A8
.globl equipment_cursors
equipment_cursors:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AA0, 0xB
.globl D_801D8AAB
D_801D8AAB:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AAB, 0x9
.globl D_801D8AB4
D_801D8AB4:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AB4, 0x6
.globl D_801D8ABA
D_801D8ABA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8ABA, 0x3
.globl D_801D8ABD
D_801D8ABD:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8ABD, 0x4
.globl D_801D8AC1
D_801D8AC1:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AC1, 0x27
.globl equipment_member
equipment_member:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AE8, 0x4
.globl equipment_step
equipment_step:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AEC, 0x4
.globl equipment_changed
equipment_changed:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AF0, 0x4
.globl equipment_scroll_bar
equipment_scroll_bar:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AF4, 0x2
.globl D_801D8AF6
D_801D8AF6:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AF6, 0x2
.globl D_801D8AF8
D_801D8AF8:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AF8, 0x2
.globl D_801D8AFA
D_801D8AFA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AFA, 0x2
.globl D_801D8AFC
D_801D8AFC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AFC, 0x2
.globl D_801D8AFE
D_801D8AFE:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8AFE, 0x2
.globl D_801D8B00
D_801D8B00:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8B00, 0x4
.globl equipment_list_length
equipment_list_length:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8B04, 0x4
.globl materia_shown_info
materia_shown_info:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8B08, 0x4
.globl materia_record_number
materia_record_number:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8B0C, 0x4
.globl materia_list_packets
materia_list_packets:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0x8B10, 0x6A00
.globl materia_info_buffer
materia_info_buffer:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF510, 0x80
.globl materia_cursors
materia_cursors:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF590, 0x2
.globl D_801DF592
D_801DF592:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF592, 0x6
.globl D_801DF598
D_801DF598:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF598, 0x3
.globl D_801DF59B
D_801DF59B:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF59B, 0x4
.globl D_801DF59F
D_801DF59F:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF59F, 0xD
.globl D_801DF5AC
D_801DF5AC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5AC, 0x1
.globl D_801DF5AD
D_801DF5AD:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5AD, 0x1B
.globl D_801DF5C8
D_801DF5C8:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5C8, 0x6
.globl D_801DF5CE
D_801DF5CE:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5CE, 0x3
.globl D_801DF5D1
D_801DF5D1:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5D1, 0x11
.globl D_801DF5E2
D_801DF5E2:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5E2, 0x1
.globl D_801DF5E3
D_801DF5E3:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5E3, 0x7
.globl D_801DF5EA
D_801DF5EA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5EA, 0x2
.globl D_801DF5EC
D_801DF5EC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5EC, 0x6
.globl D_801DF5F2
D_801DF5F2:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5F2, 0x2
.globl D_801DF5F4
D_801DF5F4:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5F4, 0x1
.globl D_801DF5F5
D_801DF5F5:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5F5, 0x4
.globl D_801DF5F9
D_801DF5F9:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5F9, 0x3
.globl D_801DF5FC
D_801DF5FC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5FC, 0x2
.globl D_801DF5FE
D_801DF5FE:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF5FE, 0x6
.globl D_801DF604
D_801DF604:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF604, 0x2
.globl D_801DF606
D_801DF606:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF606, 0x1
.globl D_801DF607
D_801DF607:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF607, 0x4
.globl D_801DF60B
D_801DF60B:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF60B, 0x3
.globl D_801DF60E
D_801DF60E:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF60E, 0x2
.globl D_801DF610
D_801DF610:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF610, 0x6
.globl D_801DF616
D_801DF616:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF616, 0x2
.globl D_801DF618
D_801DF618:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF618, 0x1
.globl D_801DF619
D_801DF619:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF619, 0x4
.globl D_801DF61D
D_801DF61D:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF61D, 0xE
.globl D_801DF62B
D_801DF62B:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF62B, 0x9
.globl D_801DF634
D_801DF634:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF634, 0x6
.globl D_801DF63A
D_801DF63A:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF63A, 0x3
.globl D_801DF63D
D_801DF63D:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF63D, 0x12
.globl D_801DF64F
D_801DF64F:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF64F, 0x7
.globl D_801DF656
D_801DF656:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF656, 0x2
.globl D_801DF658
D_801DF658:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF658, 0x6
.globl D_801DF65E
D_801DF65E:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF65E, 0x3
.globl D_801DF661
D_801DF661:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF661, 0x11
.globl D_801DF672
D_801DF672:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF672, 0x1
.globl D_801DF673
D_801DF673:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF673, 0x7
.globl D_801DF67A
D_801DF67A:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF67A, 0xB
.globl D_801DF685
D_801DF685:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF685, 0x2B
.globl materia_member
materia_member:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6B0, 0x8
.globl materia_under_cursor
materia_under_cursor:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6B8, 0x4
.globl materia_menu_picture
materia_menu_picture:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6BC, 0x4
.globl materia_menu_records
materia_menu_records:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6C0, 0x4
.globl materia_commands
materia_commands:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6C4, 0x4
.globl materia_scroll_bar
materia_scroll_bar:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6C8, 0x2
.globl D_801DF6CA
D_801DF6CA:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6CA, 0x2
.globl D_801DF6CC
D_801DF6CC:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6CC, 0x2
.globl D_801DF6CE
D_801DF6CE:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6CE, 0x2
.globl D_801DF6D0
D_801DF6D0:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6D0, 0x2
.globl D_801DF6D2
D_801DF6D2:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6D2, 0x2
.globl D_801DF6D4
D_801DF6D4:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6D4, 0x4
.globl exchange_held_part
exchange_held_part:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6D8, 0x4
.globl exchange_held_column
exchange_held_column:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6DC, 0x4
.globl exchange_held_row
exchange_held_row:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6E0, 0x4
.globl exchange_held_character
exchange_held_character:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6E4, 0x4
.globl exchange_character_count
exchange_character_count:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6E8, 0x4
.globl exchange_characters
exchange_characters:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6EC, 0x8
.globl D_801DF6F4
D_801DF6F4:
    .incbin "orig/psx/MENU/EQIPMENU.MNU", 0xF6F4, 0x8098
