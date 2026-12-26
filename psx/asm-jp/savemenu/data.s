# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data savemenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x0, 0x8
.globl D_801D0008
D_801D0008:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x8, 0x8

# @data savemenu 801D0050 D_801D0050
.section .data.D_801D0050, "aw", @progbits
.globl D_801D0050
D_801D0050:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x50, 0x258
.globl D_801D02A8
D_801D02A8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x2A8, 0x8
.globl D_801D02B0
D_801D02B0:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x2B0, 0x8
.globl D_801D02B8
D_801D02B8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x2B8, 0x8
.globl D_801D02C0
D_801D02C0:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x2C0, 0x224
.globl D_801D04E4
D_801D04E4:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x4E4, 0x8
.globl D_801D04EC
D_801D04EC:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x4EC, 0x8

# @data savemenu 801D5058 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x5058, 0x4
.globl save_slot_window
save_slot_window:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x505C, 0x2
.globl D_801D505E
D_801D505E:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x505E, 0x6
.globl save_question_window
save_question_window:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x5064, 0x2
.globl D_801D5066
D_801D5066:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x5066, 0x2
.globl D_801D5068
D_801D5068:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x5068, 0x2
.globl D_801D506A
D_801D506A:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x506A, 0x6
.globl save_list_packets
save_list_packets:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x5070, 0xA000
.globl save_screen_label
save_screen_label:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF070, 0x18
.globl D_801DF088
D_801DF088:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF088, 0x8
.globl D_801DF090
D_801DF090:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF090, 0xC
.globl shift_jis_letters
shift_jis_letters:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF09C, 0x1
.globl D_801DF09D
D_801DF09D:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF09D, 0x1E3
.globl save_icons
save_icons:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0xF280, 0x3B58
.globl first_release_file_names
first_release_file_names:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12DD8, 0x3C
.globl save_file_names
save_file_names:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E14, 0x3C
.globl save_text_length
save_text_length:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E50, 0x4
.globl save_file_titles
save_file_titles:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E54, 0x3C
.globl load_fade_grey
load_fade_grey:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E90, 0x4
.globl load_step
load_step:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E94, 0x4
.globl save_texts
save_texts:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12E98, 0x22
.globl D_801E2EBA
D_801E2EBA:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12EBA, 0x22
.globl D_801E2EDC
D_801E2EDC:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12EDC, 0x88
.globl D_801E2F64
D_801E2F64:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12F64, 0x22
.globl D_801E2F86
D_801E2F86:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12F86, 0x22
.globl D_801E2FA8
D_801E2FA8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x12FA8, 0x66
.globl D_801E300E
D_801E300E:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1300E, 0x22
.globl D_801E3030
D_801E3030:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13030, 0x220
.globl D_801E3250
D_801E3250:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13250, 0x66
.globl D_801E32B6
D_801E32B6:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x132B6, 0x22
.globl D_801E32D8
D_801E32D8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x132D8, 0x22
.globl D_801E32FA
D_801E32FA:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x132FA, 0x22
.globl D_801E331C
D_801E331C:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1331C, 0xE2
.globl D_801E33FE
D_801E33FE:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x133FE, 0x1E
.globl D_801E341C
D_801E341C:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1341C, 0x1E
.globl D_801E343A
D_801E343A:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1343A, 0x3C
.globl D_801E3476
D_801E3476:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13476, 0x1E
.globl D_801E3494
D_801E3494:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13494, 0x5A
.globl D_801E34EE
D_801E34EE:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x134EE, 0x96
.globl D_801E3584
D_801E3584:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13584, 0x98
.globl load_frames
load_frames:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1361C, 0x10
.globl D_801E362C
D_801E362C:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1362C, 0x8
.globl D_801E3634
D_801E3634:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13634, 0x2
.globl D_801E3636
D_801E3636:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13636, 0x5A
.globl D_801E3690
D_801E3690:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13690, 0x60
.globl load_window_colours
load_window_colours:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x136F0, 0xC
.globl new_game_chosen
new_game_chosen:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x136FC, 0x8
.globl save_unused_flag
save_unused_flag:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13704, 0x4
.globl save_wait
save_wait:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13708, 0x4
.globl save_files_unknown
save_files_unknown:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1370C, 0x4
.globl save_file_read
save_file_read:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13710, 0x4
.globl save_screen_state
save_screen_state:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13714, 0x4
.globl save_picture
save_picture:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13718, 0x4
.globl save_separate
save_separate:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1371C, 0x4
.globl save_draw_envs
save_draw_envs:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13720, 0xB8
.globl save_disp_envs
save_disp_envs:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x137D8, 0x28
.globl save_cursors
save_cursors:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13800, 0xB
.globl D_801E380B
D_801E380B:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1380B, 0x9
.globl D_801E3814
D_801E3814:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13814, 0x6
.globl D_801E381A
D_801E381A:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1381A, 0x3
.globl D_801E381D
D_801E381D:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1381D, 0x4
.globl D_801E3821
D_801E3821:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13821, 0x4B
.globl D_801E386C
D_801E386C:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1386C, 0xB
.globl D_801E3877
D_801E3877:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13877, 0x7
.globl D_801E387E
D_801E387E:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1387E, 0xB
.globl D_801E3889
D_801E3889:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13889, 0x2B
.globl save_step
save_step:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x138B4, 0x4
.globl save_draw_list
save_draw_list:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x138B8, 0x4
.globl save_draw_lists
save_draw_lists:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x138BC, 0x8
.globl save_card_wait
save_card_wait:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x138C4, 0x4
.globl save_previews
save_previews:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x138C8, 0x4EC
.globl save_file_number
save_file_number:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DB4, 0x4
.globl load_screen_state
load_screen_state:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DB8, 0x4
.globl load_picture
load_picture:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DBC, 0x4
.globl load_draw_list
load_draw_list:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DC0, 0x4
.globl load_draw_lists
load_draw_lists:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DC4, 0x20
.globl load_cursors
load_cursors:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DE4, 0xB
.globl D_801E3DEF
D_801E3DEF:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DEF, 0x9
.globl D_801E3DF8
D_801E3DF8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DF8, 0x6
.globl D_801E3DFE
D_801E3DFE:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13DFE, 0x3
.globl D_801E3E01
D_801E3E01:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E01, 0x4
.globl D_801E3E05
D_801E3E05:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E05, 0x4B
.globl D_801E3E50
D_801E3E50:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E50, 0xB
.globl D_801E3E5B
D_801E3E5B:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E5B, 0x7
.globl D_801E3E62
D_801E3E62:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E62, 0xB
.globl D_801E3E6D
D_801E3E6D:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E6D, 0x2B
.globl load_draw_envs
load_draw_envs:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13E98, 0x5C
.globl D_801E3EF4
D_801E3EF4:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13EF4, 0x5C
.globl load_disp_envs
load_disp_envs:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F50, 0x14
.globl D_801E3F64
D_801E3F64:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F64, 0x14
.globl load_unused_flag
load_unused_flag:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F78, 0x4
.globl load_wait
load_wait:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F7C, 0x4
.globl load_files_unknown
load_files_unknown:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F80, 0x4
.globl load_file_read
load_file_read:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F84, 0xC
.globl load_palette_backup
load_palette_backup:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x13F90, 0x60C
.globl save_text_backup
save_text_backup:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1459C, 0x2800
.globl save_header
save_header:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16D9C, 0x1
.globl D_801E6D9D
D_801E6D9D:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16D9D, 0x1
.globl D_801E6D9E
D_801E6D9E:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16D9E, 0x1
.globl D_801E6D9F
D_801E6D9F:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16D9F, 0x17
.globl D_801E6DB6
D_801E6DB6:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DB6, 0x1
.globl D_801E6DB7
D_801E6DB7:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DB7, 0x1
.globl D_801E6DB8
D_801E6DB8:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DB8, 0x1
.globl D_801E6DB9
D_801E6DB9:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DB9, 0x3
.globl D_801E6DBC
D_801E6DBC:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DBC, 0x1
.globl D_801E6DBD
D_801E6DBD:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DBD, 0x1
.globl D_801E6DBE
D_801E6DBE:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DBE, 0x1
.globl D_801E6DBF
D_801E6DBF:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DBF, 0x3D
.globl D_801E6DFC
D_801E6DFC:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16DFC, 0x1A0
.globl save_buffer
save_buffer:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x16F9C, 0x200
.globl D_801E719C
D_801E719C:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x1719C, 0x1E00
.globl card_states
card_states:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18F9C, 0x1
.globl D_801E8F9D
D_801E8F9D:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18F9D, 0x1
.globl D_801E8F9E
D_801E8F9E:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18F9E, 0x1
.globl D_801E8F9F
D_801E8F9F:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18F9F, 0x5
.globl save_bytes_left
save_bytes_left:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18FA4, 0x4
.globl save_portrait_backup
save_portrait_backup:
    .incbin "orig/psx-jp/MENU/SAVEMENU.MNU", 0x18FA8, 0x2D00
