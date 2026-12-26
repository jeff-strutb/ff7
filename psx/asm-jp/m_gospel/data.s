# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_gospel 801B0024 D_801B0024
.section .data.D_801B0024, "aw", @progbits
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x24, 0x4

# @data m_gospel 801B0040 D_801B0040
.section .data.D_801B0040, "aw", @progbits
.globl D_801B0040
D_801B0040:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x40, 0x8

# @data m_gospel 801B3A84 gospel_textures
.section .data.gospel_textures, "aw", @progbits
.globl gospel_textures
gospel_textures:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3A84, 0x20064
.globl gospel_figure_points
gospel_figure_points:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x23AE8, 0xA0A0
.globl gospel_sparkle_frames
gospel_sparkle_frames:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x2DB88, 0xC8
.globl gospel_splash_frames
gospel_splash_frames:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x2DC50, 0x94
.globl gospel_movements
gospel_movements:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x2DCE4, 0x291C
.globl gospel_scene_matrix
gospel_scene_matrix:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30600, 0x14
.globl D_801E0614
D_801E0614:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30614, 0x8
.globl D_801E061C
D_801E061C:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3061C, 0x6
.globl D_801E0622
D_801E0622:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30622, 0x6
.globl gospel_billboard_matrix
gospel_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30628, 0x8
.globl D_801E0630
D_801E0630:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30630, 0x8
.globl D_801E0638
D_801E0638:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30638, 0x8
.globl D_801E0640
D_801E0640:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30640, 0x4
.globl D_801E0644
D_801E0644:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30644, 0x4
.globl gospel_camera_script_1
gospel_camera_script_1:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30648, 0xB0
.globl gospel_camera_script_2
gospel_camera_script_2:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x306F8, 0xB0
.globl gospel_unused_disc_amount
gospel_unused_disc_amount:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307A8, 0xC
.globl D_801E07B4
D_801E07B4:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307B4, 0x18
.globl D_801E07CC
D_801E07CC:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307CC, 0x8
.globl D_801E07D4
D_801E07D4:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307D4, 0x4
.globl gospel_splash_work
gospel_splash_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307D8, 0x4
.globl gospel_drop_work
gospel_drop_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307DC, 0x4
.globl gospel_ring_place
gospel_ring_place:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x307E0, 0x20
.globl gospel_ring_work
gospel_ring_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30800, 0x4
.globl gospel_sky_light_request
gospel_sky_light_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30804, 0x8
.globl D_801E080C
D_801E080C:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3080C, 0x8
.globl gospel_sky_light_matrix
gospel_sky_light_matrix:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30814, 0x20
.globl gospel_sky_light_work
gospel_sky_light_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30834, 0x4
.globl gospel_turning_light_request
gospel_turning_light_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30838, 0x10
.globl gospel_turning_light_matrix
gospel_turning_light_matrix:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30848, 0x20
.globl gospel_turning_light_work
gospel_turning_light_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30868, 0x4
.globl gospel_figure_request
gospel_figure_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3086C, 0x10
.globl gospel_figure_shapes
gospel_figure_shapes:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3087C, 0x28
.globl gospel_figure_work
gospel_figure_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308A4, 0x4
.globl gospel_thin_beam_request
gospel_thin_beam_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308A8, 0xA
.globl D_801E08B2
D_801E08B2:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308B2, 0x6
.globl gospel_thin_beam_work
gospel_thin_beam_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308B8, 0x4
.globl gospel_lens_spot_request
gospel_lens_spot_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308BC, 0xA
.globl D_801E08C6
D_801E08C6:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308C6, 0x6
.globl gospel_lens_spot_matrix
gospel_lens_spot_matrix:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308CC, 0x8
.globl D_801E08D4
D_801E08D4:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308D4, 0x8
.globl D_801E08DC
D_801E08DC:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308DC, 0x4
.globl D_801E08E0
D_801E08E0:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308E0, 0x4
.globl D_801E08E4
D_801E08E4:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308E4, 0x4
.globl D_801E08E8
D_801E08E8:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308E8, 0x4
.globl gospel_thick_beam_request
gospel_thick_beam_request:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308EC, 0xA
.globl D_801E08F6
D_801E08F6:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308F6, 0x6
.globl gospel_thick_beam_work
gospel_thick_beam_work:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x308FC, 0xB
.globl D_801E0907
D_801E0907:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30907, 0x1
.globl D_801E0908
D_801E0908:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30908, 0x4
.globl gospel_sparkle_first_colour
gospel_sparkle_first_colour:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x3090C, 0x4
.globl gospel_sparkle_last_colours
gospel_sparkle_last_colours:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30910, 0x1
.globl D_801E0911
D_801E0911:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30911, 0x1
.globl D_801E0912
D_801E0912:
    .incbin "orig/psx-jp/MAGIC/GOSPEL.BIN", 0x30912, 0xA
