# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_queig 801B3430 quake3_textures
.section .data.quake3_textures, "aw", @progbits
.globl quake3_textures
quake3_textures:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x3430, 0x18030
.globl quake3_sine_less_three_quarters
quake3_sine_less_three_quarters:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1B460, 0x3E0
.globl quake3_rock_model
quake3_rock_model:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1B840, 0x4
.globl quake3_rock_points
quake3_rock_points:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1B844, 0x41C
.globl quake3_sine_less_half
quake3_sine_less_half:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1BC60, 0x65C
.globl quake3_rock_first_shape
quake3_rock_first_shape:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1C2BC, 0x1A4
.globl quake3_sine_less_quarter
quake3_sine_less_quarter:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1C460, 0x164
.globl quake3_rock_second_shape
quake3_rock_second_shape:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1C5C4, 0x308
.globl quake3_dust_model
quake3_dust_model:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1C8CC, 0x394
.globl quake3_quarter_sine
quake3_quarter_sine:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1CC60, 0x808
.globl D_801CD468
D_801CD468:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D468, 0x4
.globl D_801CD46C
D_801CD46C:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D46C, 0x8
.globl quake3_stone_matrix
quake3_stone_matrix:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D474, 0x8
.globl D_801CD47C
D_801CD47C:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D47C, 0x18
.globl quake3_light_models
quake3_light_models:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D494, 0x10
.globl quake3_light_frames_many
quake3_light_frames_many:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D4A4, 0x18
.globl quake3_light_turns_many
quake3_light_turns_many:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D4BC, 0x18
.globl quake3_light_sizes_many
quake3_light_sizes_many:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D4D4, 0x18
.globl quake3_flash_frames
quake3_flash_frames:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D4EC, 0x10
.globl quake3_flash_x
quake3_flash_x:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D4FC, 0x10
.globl quake3_flash_z
quake3_flash_z:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D50C, 0x10
.globl quake3_light_frames_one
quake3_light_frames_one:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D51C, 0x10
.globl quake3_light_turns_one
quake3_light_turns_one:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D52C, 0x10
.globl quake3_light_sizes_one
quake3_light_sizes_one:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D53C, 0x10
.globl quake3_first_packet_buffer
quake3_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x1D54C, 0xC000
.globl quake3_second_packet_buffer
quake3_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x2954C, 0xC000
.globl quake3_packet
quake3_packet:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x3554C, 0x4
.globl quake3_packet_buffer_task
quake3_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35550, 0x4
.globl quake3_targets
quake3_targets:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35554, 0x4
.globl quake3_rock_shape_steps
quake3_rock_shape_steps:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35558, 0x308
.globl quake3_pieces
quake3_pieces:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35860, 0x2
.globl D_801E5862
D_801E5862:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35862, 0x2
.globl D_801E5864
D_801E5864:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35864, 0x2
.globl D_801E5866
D_801E5866:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35866, 0x2
.globl D_801E5868
D_801E5868:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35868, 0x4
.globl D_801E586C
D_801E586C:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x3586C, 0x2
.globl D_801E586E
D_801E586E:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x3586E, 0x2
.globl D_801E5870
D_801E5870:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35870, 0x2
.globl D_801E5872
D_801E5872:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35872, 0x2
.globl D_801E5874
D_801E5874:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35874, 0x2
.globl D_801E5876
D_801E5876:
    .incbin "orig/psx-jp/MAGIC/QUEIG.BIN", 0x35876, 0x8EA
