# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_debucho 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x24, 0x4

# @data m_debucho 801B1E80 fat_chocobo_textures
.section .data.fat_chocobo_textures, "aw", @progbits
.globl fat_chocobo_textures
fat_chocobo_textures:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x1E80, 0x8DD4
.globl fat_chocobo_data
fat_chocobo_data:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0xAC54, 0x93DC
.globl fat_chocobo_space
fat_chocobo_space:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14030, 0x1C
.globl D_801C404C
D_801C404C:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x1404C, 0x4
.globl fat_chocobo_turn
fat_chocobo_turn:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14050, 0x2
.globl D_801C4052
D_801C4052:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14052, 0x6
.globl fat_chocobo_billboard_matrix
fat_chocobo_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14058, 0x8
.globl D_801C4060
D_801C4060:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14060, 0x8
.globl D_801C4068
D_801C4068:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14068, 0x8
.globl D_801C4070
D_801C4070:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14070, 0x4
.globl D_801C4074
D_801C4074:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14074, 0x4
.globl fat_chocobo_camera_script_a
fat_chocobo_camera_script_a:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14078, 0x7C
.globl fat_chocobo_camera_script_b
fat_chocobo_camera_script_b:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x140F4, 0x7C
.globl fat_chocobo_shadow_request
fat_chocobo_shadow_request:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14170, 0xA
.globl D_801C417A
D_801C417A:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x1417A, 0x6
.globl fat_chocobo_shadow_matrix
fat_chocobo_shadow_matrix:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14180, 0x10
.globl D_801C4190
D_801C4190:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14190, 0x10
.globl fat_chocobo_shadow_view
fat_chocobo_shadow_view:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141A0, 0x4
.globl fat_chocobo_ring_request
fat_chocobo_ring_request:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141A4, 0xA
.globl D_801C41AE
D_801C41AE:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141AE, 0x6
.globl fat_chocobo_ring_matrix
fat_chocobo_ring_matrix:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141B4, 0x8
.globl D_801C41BC
D_801C41BC:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141BC, 0x8
.globl D_801C41C4
D_801C41C4:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141C4, 0x10
.globl fat_chocobo_ring_view
fat_chocobo_ring_view:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141D4, 0x4
.globl fat_chocobo_smoke_pictures
fat_chocobo_smoke_pictures:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x141D8, 0x40
.globl fat_chocobo_smoke_request
fat_chocobo_smoke_request:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14218, 0xC
.globl fat_chocobo_sky_tiles
fat_chocobo_sky_tiles:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14224, 0x20
.globl fat_chocobo_sky_side
fat_chocobo_sky_side:
    .incbin "orig/psx-jp/MAGIC/DEBUCHO.BIN", 0x14244, 0x4
