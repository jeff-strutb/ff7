# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_kakusan 801B1324 kakusan_textures
.section .data.kakusan_textures, "aw", @progbits
.globl kakusan_textures
kakusan_textures:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x1324, 0x2001C
.globl kakusan_flash_animation
kakusan_flash_animation:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21340, 0x1AC
.globl kakusan_ray_animation_a
kakusan_ray_animation_a:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x214EC, 0x188
.globl kakusan_ray_animation_b
kakusan_ray_animation_b:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21674, 0xCC
.globl kakusan_spark_frames
kakusan_spark_frames:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21740, 0xCC
.globl D_801D180C
D_801D180C:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2180C, 0x8
.globl D_801D1814
D_801D1814:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21814, 0x1
.globl D_801D1815
D_801D1815:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21815, 0x1
.globl D_801D1816
D_801D1816:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21816, 0x2
.globl D_801D1818
D_801D1818:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21818, 0x4
.globl kakusan_disc_light
kakusan_disc_light:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2181C, 0x4
.globl kakusan_ray_request
kakusan_ray_request:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21820, 0x4
.globl D_801D1824
D_801D1824:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21824, 0x1
.globl D_801D1825
D_801D1825:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21825, 0x1
.globl D_801D1826
D_801D1826:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21826, 0x2
.globl D_801D1828
D_801D1828:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21828, 0x8
.globl D_801D1830
D_801D1830:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21830, 0x4
.globl D_801D1834
D_801D1834:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21834, 0x48
.globl kakusan_ray_picture_lists
kakusan_ray_picture_lists:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2187C, 0xC
.globl D_801D1888
D_801D1888:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21888, 0x1
.globl D_801D1889
D_801D1889:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x21889, 0x1
.globl D_801D188A
D_801D188A:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2188A, 0x2
.globl D_801D188C
D_801D188C:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2188C, 0xE
.globl D_801D189A
D_801D189A:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x2189A, 0x6
.globl kakusan_ball_models
kakusan_ball_models:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218A0, 0x10
.globl kakusan_ball_light
kakusan_ball_light:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218B0, 0x4
.globl kakusan_ball_turn
kakusan_ball_turn:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218B4, 0x8
.globl kakusan_ball_scale
kakusan_ball_scale:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218BC, 0x18
.globl D_801D18D4
D_801D18D4:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218D4, 0x4
.globl kakusan_flash_turn
kakusan_flash_turn:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218D8, 0xC
.globl kakusan_packet_buffers
kakusan_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x218E4, 0x18000
.globl kakusan_packet_pointer
kakusan_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398E4, 0x4
.globl kakusan_targets
kakusan_targets:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398E8, 0x4
.globl kakusan_targets_center
kakusan_targets_center:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398EC, 0x2
.globl D_801E98EE
D_801E98EE:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398EE, 0x2
.globl D_801E98F0
D_801E98F0:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398F0, 0x4
.globl kakusan_way_matrix
kakusan_way_matrix:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x398F4, 0x20
.globl kakusan_distance
kakusan_distance:
    .incbin "orig/psx-jp/MAGIC/KAKUSAN.BIN", 0x39914, 0x4
