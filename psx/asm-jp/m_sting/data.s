# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sting 801B485C ruby_tentacle_textures
.section .data.ruby_tentacle_textures, "aw", @progbits
.globl ruby_tentacle_textures
ruby_tentacle_textures:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x485C, 0x10120
.globl ruby_tentacle_ground_mesh
ruby_tentacle_ground_mesh:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1497C, 0x4
.globl D_801C4980
D_801C4980:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x14980, 0x7BCC
.globl D_801CC54C
D_801CC54C:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C54C, 0x184
.globl ruby_tentacle_space
ruby_tentacle_space:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C6D0, 0x20
.globl ruby_tentacle_space_turn
ruby_tentacle_space_turn:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C6F0, 0x8
.globl ruby_tentacle_ground_picture_request
ruby_tentacle_ground_picture_request:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C6F8, 0x1C
.globl D_801CC714
D_801CC714:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C714, 0x2
.globl D_801CC716
D_801CC716:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C716, 0x12
.globl D_801CC728
D_801CC728:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C728, 0xA
.globl D_801CC732
D_801CC732:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C732, 0x6
.globl D_801CC738
D_801CC738:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C738, 0x2
.globl D_801CC73A
D_801CC73A:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C73A, 0x6
.globl ruby_tentacle_camera_script
ruby_tentacle_camera_script:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C740, 0x54
.globl ruby_tentacle_sprite_matrix
ruby_tentacle_sprite_matrix:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C794, 0x8
.globl D_801CC79C
D_801CC79C:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C79C, 0x8
.globl D_801CC7A4
D_801CC7A4:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7A4, 0x8
.globl D_801CC7AC
D_801CC7AC:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7AC, 0x4
.globl D_801CC7B0
D_801CC7B0:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7B0, 0xC
.globl D_801CC7BC
D_801CC7BC:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7BC, 0x4
.globl ruby_tentacle_ground_view
ruby_tentacle_ground_view:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7C0, 0x20
.globl ruby_tentacle_ground_place
ruby_tentacle_ground_place:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C7E0, 0x20
.globl ruby_tentacle_ground_area
ruby_tentacle_ground_area:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C800, 0x8
.globl ruby_tentacle_ground_smoke
ruby_tentacle_ground_smoke:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C808, 0x4
.globl ruby_tentacle_ground_smoke_side
ruby_tentacle_ground_smoke_side:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C80C, 0x4
.globl ruby_tentacle_smoke_ground_turn
ruby_tentacle_smoke_ground_turn:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C810, 0x8
.globl ruby_tentacle_smoke_ground_scale
ruby_tentacle_smoke_ground_scale:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C818, 0x10
    .word ruby_tentacle_ground_mesh
.globl D_801CC82C
D_801CC82C:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C82C, 0x6
.globl D_801CC832
D_801CC832:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C832, 0xA
.globl ruby_tentacle_ground_shapes
ruby_tentacle_ground_shapes:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C83C, 0x1E
.globl D_801CC85A
D_801CC85A:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C85A, 0x6
.globl ruby_tentacle_ground_scale
ruby_tentacle_ground_scale:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C860, 0x14
.globl ruby_tentacle_rise_smoke
ruby_tentacle_rise_smoke:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C874, 0x4
.globl ruby_tentacle_sink_smoke
ruby_tentacle_sink_smoke:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C878, 0x4
.globl ruby_tentacle_smoke_before_rise
ruby_tentacle_smoke_before_rise:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C87C, 0x4
.globl ruby_tentacle_smoke_at_sink
ruby_tentacle_smoke_at_sink:
    .incbin "orig/psx-jp/MAGIC/STING.BIN", 0x1C880, 0xC
