# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data savemenu 801D0000 D_801D0000
.section .data.D_801D0000, "aw", @progbits
.globl D_801D0000
D_801D0000:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x0, 0x8
.globl D_801D0008
D_801D0008:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x8, 0x8

# @data savemenu 801D0050 D_801D0050
.section .data.D_801D0050, "aw", @progbits
.globl D_801D0050
D_801D0050:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x50, 0x12C
.globl D_801D017C
D_801D017C:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x17C, 0x8
.globl D_801D0184
D_801D0184:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x184, 0x8
.globl D_801D018C
D_801D018C:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18C, 0x8
.globl D_801D0194
D_801D0194:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x194, 0x224
.globl D_801D03B8
D_801D03B8:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x3B8, 0x8
.globl D_801D03C0
D_801D03C0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x3C0, 0x8

# @data savemenu 801D4EC4 fade_grey
.section .data.fade_grey, "aw", @progbits
.globl fade_grey
fade_grey:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4EC4, 0x4
.globl save_slot_window
save_slot_window:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4EC8, 0x2
.globl D_801D4ECA
D_801D4ECA:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4ECA, 0x4
.globl D_801D4ECE
D_801D4ECE:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4ECE, 0x2
.globl save_question_window
save_question_window:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4ED0, 0x2
.globl D_801D4ED2
D_801D4ED2:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4ED2, 0xA
.globl save_list_packets
save_list_packets:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x4EDC, 0xA000
.globl save_screen_label
save_screen_label:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xEEDC, 0x18
.globl D_801DEEF4
D_801DEEF4:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xEEF4, 0x8
.globl D_801DEEFC
D_801DEEFC:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xEEFC, 0xC
.globl shift_jis_letters
shift_jis_letters:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xEF08, 0x1
.globl D_801DEF09
D_801DEF09:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xEF09, 0x217
.globl save_icons
save_icons:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0xF120, 0x3B58
.globl save_file_names
save_file_names:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12C78, 0x3C
.globl save_text_length
save_text_length:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12CB4, 0x4
.globl save_file_titles
save_file_titles:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12CB8, 0x3C
.globl load_fade_grey
load_fade_grey:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12CF4, 0x4
.globl load_step
load_step:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12CF8, 0x4
.globl save_texts
save_texts:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12CFC, 0x24
.globl D_801E2D20
D_801E2D20:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12D20, 0x24
.globl D_801E2D44
D_801E2D44:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12D44, 0x24
.globl D_801E2D68
D_801E2D68:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12D68, 0x6C
.globl D_801E2DD4
D_801E2DD4:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12DD4, 0x24
.globl D_801E2DF8
D_801E2DF8:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12DF8, 0x24
.globl D_801E2E1C
D_801E2E1C:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12E1C, 0x6C
.globl D_801E2E88
D_801E2E88:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12E88, 0x24
.globl D_801E2EAC
D_801E2EAC:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x12EAC, 0x240
.globl D_801E30EC
D_801E30EC:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x130EC, 0x6C
.globl D_801E3158
D_801E3158:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13158, 0x24
.globl D_801E317C
D_801E317C:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1317C, 0x24
.globl D_801E31A0
D_801E31A0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x131A0, 0x120
.globl D_801E32C0
D_801E32C0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x132C0, 0x30
.globl D_801E32F0
D_801E32F0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x132F0, 0x30
.globl D_801E3320
D_801E3320:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13320, 0x60
.globl D_801E3380
D_801E3380:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13380, 0x30
.globl D_801E33B0
D_801E33B0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x133B0, 0x90
.globl D_801E3440
D_801E3440:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13440, 0xF0
.globl D_801E3530
D_801E3530:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13530, 0x120
.globl load_frames
load_frames:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13650, 0x10
.globl D_801E3660
D_801E3660:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13660, 0x8
.globl D_801E3668
D_801E3668:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13668, 0x2
.globl D_801E366A
D_801E366A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1366A, 0x4
.globl D_801E366E
D_801E366E:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1366E, 0x16
.globl save_level_label
save_level_label:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13684, 0x8
.globl load_window_colours
load_window_colours:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1368C, 0xC
.globl new_game_chosen
new_game_chosen:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13698, 0x8
.globl save_unused_flag
save_unused_flag:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136A0, 0x4
.globl save_wait
save_wait:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136A4, 0x4
.globl save_files_unknown
save_files_unknown:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136A8, 0x4
.globl save_file_read
save_file_read:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136AC, 0x4
.globl save_screen_state
save_screen_state:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136B0, 0x4
.globl save_picture
save_picture:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136B4, 0x4
.globl save_separate
save_separate:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136B8, 0x4
.globl save_draw_envs
save_draw_envs:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x136BC, 0xB8
.globl save_disp_envs
save_disp_envs:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13774, 0x28
.globl save_cursors
save_cursors:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1379C, 0xB
.globl D_801E37A7
D_801E37A7:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x137A7, 0x9
.globl D_801E37B0
D_801E37B0:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x137B0, 0x6
.globl D_801E37B6
D_801E37B6:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x137B6, 0x3
.globl D_801E37B9
D_801E37B9:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x137B9, 0x4
.globl D_801E37BD
D_801E37BD:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x137BD, 0x4B
.globl D_801E3808
D_801E3808:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13808, 0xB
.globl D_801E3813
D_801E3813:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13813, 0x7
.globl D_801E381A
D_801E381A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x1381A, 0xB
.globl D_801E3825
D_801E3825:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13825, 0x2B
.globl save_step
save_step:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13850, 0x4
.globl save_draw_list
save_draw_list:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13854, 0x4
.globl save_draw_lists
save_draw_lists:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13858, 0x8
.globl save_card_wait
save_card_wait:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13860, 0x4
.globl save_previews
save_previews:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13864, 0x4EC
.globl save_file_number
save_file_number:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D50, 0x4
.globl load_screen_state
load_screen_state:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D54, 0x4
.globl load_picture
load_picture:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D58, 0x4
.globl load_draw_list
load_draw_list:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D5C, 0x4
.globl load_draw_lists
load_draw_lists:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D60, 0x20
.globl load_cursors
load_cursors:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D80, 0xB
.globl D_801E3D8B
D_801E3D8B:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D8B, 0x9
.globl D_801E3D94
D_801E3D94:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D94, 0x6
.globl D_801E3D9A
D_801E3D9A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D9A, 0x3
.globl D_801E3D9D
D_801E3D9D:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13D9D, 0x4
.globl D_801E3DA1
D_801E3DA1:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13DA1, 0x4B
.globl D_801E3DEC
D_801E3DEC:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13DEC, 0xB
.globl D_801E3DF7
D_801E3DF7:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13DF7, 0x7
.globl D_801E3DFE
D_801E3DFE:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13DFE, 0xB
.globl D_801E3E09
D_801E3E09:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13E09, 0x2B
.globl load_draw_envs
load_draw_envs:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13E34, 0x5C
.globl D_801E3E90
D_801E3E90:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13E90, 0x5C
.globl load_disp_envs
load_disp_envs:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13EEC, 0x14
.globl D_801E3F00
D_801E3F00:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F00, 0x14
.globl load_unused_flag
load_unused_flag:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F14, 0x4
.globl load_wait
load_wait:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F18, 0x4
.globl load_files_unknown
load_files_unknown:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F1C, 0x4
.globl load_file_read
load_file_read:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F20, 0xC
.globl load_palette_backup
load_palette_backup:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x13F2C, 0x60C
.globl save_text_backup
save_text_backup:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x14538, 0x2800
.globl save_header
save_header:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D38, 0x1
.globl D_801E6D39
D_801E6D39:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D39, 0x1
.globl D_801E6D3A
D_801E6D3A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D3A, 0x1
.globl D_801E6D3B
D_801E6D3B:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D3B, 0x17
.globl D_801E6D52
D_801E6D52:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D52, 0x1
.globl D_801E6D53
D_801E6D53:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D53, 0x1
.globl D_801E6D54
D_801E6D54:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D54, 0x1
.globl D_801E6D55
D_801E6D55:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D55, 0x3
.globl D_801E6D58
D_801E6D58:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D58, 0x1
.globl D_801E6D59
D_801E6D59:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D59, 0x1
.globl D_801E6D5A
D_801E6D5A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D5A, 0x1
.globl D_801E6D5B
D_801E6D5B:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D5B, 0x3D
.globl D_801E6D98
D_801E6D98:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16D98, 0x1A0
.globl save_buffer
save_buffer:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x16F38, 0x200
.globl D_801E7138
D_801E7138:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x17138, 0x1E00
.globl card_states
card_states:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F38, 0x1
.globl D_801E8F39
D_801E8F39:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F39, 0x1
.globl D_801E8F3A
D_801E8F3A:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F3A, 0x1
.globl D_801E8F3B
D_801E8F3B:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F3B, 0x5
.globl save_bytes_left
save_bytes_left:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F40, 0x4
.globl save_portrait_backup
save_portrait_backup:
    .incbin "orig/psx/MENU/SAVEMENU.MNU", 0x18F44, 0x2D00
