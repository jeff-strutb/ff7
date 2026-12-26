# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_choco0 801B2074 chocobo_mog_textures
.section .data.chocobo_mog_textures, "aw", @progbits
.globl chocobo_mog_textures
chocobo_mog_textures:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x2074, 0x20500
.globl chocobo_smoke_pictures
chocobo_smoke_pictures:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x22574, 0x108
.globl chocobo_mog_battle_data
chocobo_mog_battle_data:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x2267C, 0x130D8
.globl chocobo_mog_turn
chocobo_mog_turn:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35754, 0x2
.globl D_801E5756
D_801E5756:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35756, 0x6
.globl chocobo_mog_place
chocobo_mog_place:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x3575C, 0x4
.globl D_801E5760
D_801E5760:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35760, 0x4
.globl chocobo_mog_camera_script_a
chocobo_mog_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35764, 0xA0
.globl chocobo_mog_camera_script_b
chocobo_mog_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35804, 0x94
.globl chocobo_billboard_matrix
chocobo_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35898, 0x8
.globl D_801E58A0
D_801E58A0:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358A0, 0x8
.globl D_801E58A8
D_801E58A8:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358A8, 0x8
.globl D_801E58B0
D_801E58B0:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358B0, 0x4
.globl D_801E58B4
D_801E58B4:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358B4, 0x4
.globl chocobo_run_smoke_request
chocobo_run_smoke_request:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358B8, 0xC
.globl chocobo_crash_picture_request
chocobo_crash_picture_request:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358C4, 0x10
.globl chocobo_crash_picture_matrix
chocobo_crash_picture_matrix:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358D4, 0x8
.globl D_801E58DC
D_801E58DC:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358DC, 0x14
.globl D_801E58F0
D_801E58F0:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358F0, 0x4
.globl chocobo_work
chocobo_work:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358F4, 0x4
.globl chocobo_star_request
chocobo_star_request:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x358F8, 0xC
.globl chocobo_star_place
chocobo_star_place:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35904, 0x4
.globl chocobo_crash_smoke_request
chocobo_crash_smoke_request:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35908, 0xC
.globl chocobo_eye_place_a
chocobo_eye_place_a:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35914, 0x8
.globl chocobo_eye_place_b
chocobo_eye_place_b:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x3591C, 0x1C
.globl D_801E5938
D_801E5938:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35938, 0x20
.globl D_801E5958
D_801E5958:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35958, 0x14
.globl D_801E596C
D_801E596C:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x3596C, 0x4
.globl chocobo_cleared_area
chocobo_cleared_area:
    .incbin "orig/psx-jp/MAGIC/CHOCO0.BIN", 0x35970, 0x8
