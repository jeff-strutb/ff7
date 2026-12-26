# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data eqipmenu 801D0044 D_801D0044
.section .data.D_801D0044, "aw", @progbits
.globl D_801D0044
D_801D0044:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x44, 0x4

# @data eqipmenu 801D0074 D_801D0074
.section .data.D_801D0074, "aw", @progbits
.globl D_801D0074
D_801D0074:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x74, 0x4

# @data eqipmenu 801D00A4 D_801D00A4
.section .data.D_801D00A4, "aw", @progbits
.globl D_801D00A4
D_801D00A4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xA4, 0x4

# @data eqipmenu 801D00CC D_801D00CC
.section .data.D_801D00CC, "aw", @progbits
.globl D_801D00CC
D_801D00CC:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xCC, 0x4

# @data eqipmenu 801D81D0 equipment_menu_texts
.section .data.equipment_menu_texts, "aw", @progbits
.globl equipment_menu_texts
equipment_menu_texts:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x81D0, 0x8C
.globl D_801D825C
D_801D825C:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x825C, 0x7E
.globl D_801D82DA
D_801D82DA:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x82DA, 0x52
.globl equipment_menu_windows
equipment_menu_windows:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x832C, 0xA
.globl D_801D8336
D_801D8336:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8336, 0x8
.globl D_801D833E
D_801D833E:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x833E, 0x8
.globl D_801D8346
D_801D8346:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8346, 0xE
.globl materia_trash_texts
materia_trash_texts:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8354, 0x30
.globl materia_locked_text
materia_locked_text:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8384, 0x10
.globl materia_menu_texts
materia_menu_texts:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8394, 0x70
.globl D_801D8404
D_801D8404:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8404, 0x10
.globl D_801D8414
D_801D8414:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8414, 0x20
.globl D_801D8434
D_801D8434:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8434, 0x50
.globl D_801D8484
D_801D8484:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8484, 0x10
.globl D_801D8494
D_801D8494:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8494, 0x10
.globl D_801D84A4
D_801D84A4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x84A4, 0x10
.globl D_801D84B4
D_801D84B4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x84B4, 0x20
.globl D_801D84D4
D_801D84D4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x84D4, 0x50
.globl D_801D8524
D_801D8524:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8524, 0x30
.globl D_801D8554
D_801D8554:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8554, 0x10
.globl D_801D8564
D_801D8564:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8564, 0xD0
.globl exchange_is_open
exchange_is_open:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8634, 0x4
.globl materia_menu_step
materia_menu_step:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8638, 0x4
.globl ability_windows
ability_windows:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x863C, 0x2
.globl D_801D863E
D_801D863E:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x863E, 0x4
.globl D_801D8642
D_801D8642:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8642, 0x2
.globl D_801D8644
D_801D8644:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8644, 0x2
.globl D_801D8646
D_801D8646:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8646, 0x2
.globl D_801D8648
D_801D8648:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8648, 0x2
.globl D_801D864A
D_801D864A:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x864A, 0x6
.globl D_801D8650
D_801D8650:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8650, 0x2
.globl D_801D8652
D_801D8652:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8652, 0x1E
.globl materia_menu_windows
materia_menu_windows:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8670, 0xA
.globl D_801D867A
D_801D867A:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x867A, 0x6
.globl D_801D8680
D_801D8680:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8680, 0x10
.globl D_801D8690
D_801D8690:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8690, 0x8
.globl D_801D8698
D_801D8698:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8698, 0x2
.globl D_801D869A
D_801D869A:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x869A, 0x6
.globl D_801D86A0
D_801D86A0:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86A0, 0x2
.globl D_801D86A2
D_801D86A2:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86A2, 0x6
.globl D_801D86A8
D_801D86A8:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86A8, 0x10
.globl D_801D86B8
D_801D86B8:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86B8, 0x2
.globl D_801D86BA
D_801D86BA:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86BA, 0x6
.globl D_801D86C0
D_801D86C0:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86C0, 0x8
.globl exchange_part
exchange_part:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86C8, 0x4
.globl exchange_row
exchange_row:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86CC, 0x4
.globl exchange_first
exchange_first:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86D0, 0x4
.globl exchange_slide_step
exchange_slide_step:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86D4, 0x4
.globl exchange_slide_way
exchange_slide_way:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86D8, 0x4
.globl exchange_holds
exchange_holds:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86DC, 0xC
.globl materia_model_angles
materia_model_angles:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86E8, 0xC
.globl D_801D86F4
D_801D86F4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x86F4, 0xC
.globl equipment_list
equipment_list:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8700, 0x1A8
.globl equipment_cursors
equipment_cursors:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88A8, 0xB
.globl D_801D88B3
D_801D88B3:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88B3, 0x9
.globl D_801D88BC
D_801D88BC:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88BC, 0x6
.globl D_801D88C2
D_801D88C2:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88C2, 0x3
.globl D_801D88C5
D_801D88C5:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88C5, 0x4
.globl D_801D88C9
D_801D88C9:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88C9, 0x27
.globl equipment_member
equipment_member:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88F0, 0x4
.globl equipment_step
equipment_step:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88F4, 0x4
.globl equipment_changed
equipment_changed:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88F8, 0x4
.globl equipment_scroll_bar
equipment_scroll_bar:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88FC, 0x2
.globl D_801D88FE
D_801D88FE:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x88FE, 0x2
.globl D_801D8900
D_801D8900:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8900, 0x2
.globl D_801D8902
D_801D8902:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8902, 0x2
.globl D_801D8904
D_801D8904:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8904, 0x2
.globl D_801D8906
D_801D8906:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8906, 0x2
.globl D_801D8908
D_801D8908:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8908, 0x4
.globl equipment_list_length
equipment_list_length:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x890C, 0x4
.globl materia_shown_info
materia_shown_info:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8910, 0x4
.globl materia_record_number
materia_record_number:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8914, 0x4
.globl materia_list_packets
materia_list_packets:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0x8918, 0x6A00
.globl materia_info_buffer
materia_info_buffer:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF318, 0x80
.globl materia_cursors
materia_cursors:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF398, 0x2
.globl D_801DF39A
D_801DF39A:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF39A, 0x6
.globl D_801DF3A0
D_801DF3A0:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3A0, 0x3
.globl D_801DF3A3
D_801DF3A3:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3A3, 0x4
.globl D_801DF3A7
D_801DF3A7:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3A7, 0xD
.globl D_801DF3B4
D_801DF3B4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3B4, 0x1
.globl D_801DF3B5
D_801DF3B5:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3B5, 0x1B
.globl D_801DF3D0
D_801DF3D0:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3D0, 0x6
.globl D_801DF3D6
D_801DF3D6:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3D6, 0x3
.globl D_801DF3D9
D_801DF3D9:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3D9, 0x11
.globl D_801DF3EA
D_801DF3EA:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3EA, 0x1
.globl D_801DF3EB
D_801DF3EB:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3EB, 0x7
.globl D_801DF3F2
D_801DF3F2:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3F2, 0x2
.globl D_801DF3F4
D_801DF3F4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3F4, 0x6
.globl D_801DF3FA
D_801DF3FA:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3FA, 0x2
.globl D_801DF3FC
D_801DF3FC:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3FC, 0x1
.globl D_801DF3FD
D_801DF3FD:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF3FD, 0x4
.globl D_801DF401
D_801DF401:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF401, 0x3
.globl D_801DF404
D_801DF404:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF404, 0x2
.globl D_801DF406
D_801DF406:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF406, 0x6
.globl D_801DF40C
D_801DF40C:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF40C, 0x2
.globl D_801DF40E
D_801DF40E:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF40E, 0x1
.globl D_801DF40F
D_801DF40F:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF40F, 0x4
.globl D_801DF413
D_801DF413:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF413, 0x3
.globl D_801DF416
D_801DF416:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF416, 0x2
.globl D_801DF418
D_801DF418:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF418, 0x6
.globl D_801DF41E
D_801DF41E:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF41E, 0x2
.globl D_801DF420
D_801DF420:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF420, 0x1
.globl D_801DF421
D_801DF421:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF421, 0x4
.globl D_801DF425
D_801DF425:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF425, 0xE
.globl D_801DF433
D_801DF433:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF433, 0x9
.globl D_801DF43C
D_801DF43C:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF43C, 0x6
.globl D_801DF442
D_801DF442:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF442, 0x3
.globl D_801DF445
D_801DF445:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF445, 0x12
.globl D_801DF457
D_801DF457:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF457, 0x7
.globl D_801DF45E
D_801DF45E:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF45E, 0x2
.globl D_801DF460
D_801DF460:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF460, 0x6
.globl D_801DF466
D_801DF466:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF466, 0x3
.globl D_801DF469
D_801DF469:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF469, 0x11
.globl D_801DF47A
D_801DF47A:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF47A, 0x1
.globl D_801DF47B
D_801DF47B:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF47B, 0x7
.globl D_801DF482
D_801DF482:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF482, 0xB
.globl D_801DF48D
D_801DF48D:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF48D, 0x2B
.globl materia_member
materia_member:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4B8, 0x8
.globl materia_under_cursor
materia_under_cursor:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4C0, 0x4
.globl materia_menu_picture
materia_menu_picture:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4C4, 0x4
.globl materia_menu_records
materia_menu_records:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4C8, 0x4
.globl materia_commands
materia_commands:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4CC, 0x4
.globl materia_scroll_bar
materia_scroll_bar:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4D0, 0x2
.globl D_801DF4D2
D_801DF4D2:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4D2, 0x2
.globl D_801DF4D4
D_801DF4D4:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4D4, 0x2
.globl D_801DF4D6
D_801DF4D6:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4D6, 0x2
.globl D_801DF4D8
D_801DF4D8:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4D8, 0x2
.globl D_801DF4DA
D_801DF4DA:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4DA, 0x2
.globl D_801DF4DC
D_801DF4DC:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4DC, 0x4
.globl exchange_held_part
exchange_held_part:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4E0, 0x4
.globl exchange_held_column
exchange_held_column:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4E4, 0x4
.globl exchange_held_row
exchange_held_row:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4E8, 0x4
.globl exchange_held_character
exchange_held_character:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4EC, 0x4
.globl exchange_character_count
exchange_character_count:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4F0, 0x4
.globl exchange_characters
exchange_characters:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4F4, 0x8
.globl D_801DF4FC
D_801DF4FC:
    .incbin "orig/psx-jp/MENU/EQIPMENU.MNU", 0xF4FC, 0x8098
