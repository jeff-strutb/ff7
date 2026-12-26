# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_quasar 801B1540 kueisa_textures
.section .data.kueisa_textures, "aw", @progbits
.globl kueisa_textures
kueisa_textures:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x1540, 0x20140
.globl kueisa_core_dark_model
kueisa_core_dark_model:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x21680, 0x482C
.globl kueisa_core_flicker_model
kueisa_core_flicker_model:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x25EAC, 0x1244
.globl kueisa_ray_animation_a
kueisa_ray_animation_a:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x270F0, 0x188
.globl kueisa_ray_animation_b
kueisa_ray_animation_b:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27278, 0xCC
.globl kueisa_explosion_pictures
kueisa_explosion_pictures:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27344, 0xCC
.globl D_801D7410
D_801D7410:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27410, 0x4
.globl kueisa_ray_request
kueisa_ray_request:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27414, 0x4
.globl D_801D7418
D_801D7418:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27418, 0x1
.globl D_801D7419
D_801D7419:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27419, 0x1
.globl D_801D741A
D_801D741A:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2741A, 0x2
.globl D_801D741C
D_801D741C:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2741C, 0x8
.globl D_801D7424
D_801D7424:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27424, 0x4
.globl D_801D7428
D_801D7428:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27428, 0x48
.globl kueisa_ray_frames
kueisa_ray_frames:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27470, 0xC
.globl D_801D747C
D_801D747C:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2747C, 0x1
.globl D_801D747D
D_801D747D:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2747D, 0x1
.globl D_801D747E
D_801D747E:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2747E, 0x10
.globl D_801D748E
D_801D748E:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2748E, 0x6
.globl kueisa_rock_request
kueisa_rock_request:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27494, 0xA
.globl D_801D749E
D_801D749E:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2749E, 0x6
.globl kueisa_rock_models
kueisa_rock_models:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274A4, 0x18
.globl kueisa_core_brightness
kueisa_core_brightness:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274BC, 0x8
.globl D_801D74C4
D_801D74C4:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274C4, 0x6
.globl D_801D74CA
D_801D74CA:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274CA, 0x6
.globl kueisa_core_models
kueisa_core_models:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274D0, 0x2C
.globl D_801D74FC
D_801D74FC:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274FC, 0x1
.globl D_801D74FD
D_801D74FD:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274FD, 0x1
.globl D_801D74FE
D_801D74FE:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x274FE, 0x6
.globl kueisa_ring_brightness
kueisa_ring_brightness:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27504, 0x8
.globl D_801D750C
D_801D750C:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2750C, 0x1
.globl D_801D750D
D_801D750D:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2750D, 0x1
.globl D_801D750E
D_801D750E:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2750E, 0x2
.globl D_801D7510
D_801D7510:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27510, 0x4
.globl kueisa_ball_picture
kueisa_ball_picture:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27514, 0x2
.globl kueisa_ball_brightness
kueisa_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27516, 0x2
.globl kueisa_burst_scale
kueisa_burst_scale:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27518, 0x4
.globl D_801D751C
D_801D751C:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2751C, 0x4
.globl D_801D7520
D_801D7520:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27520, 0x8
.globl kueisa_rock_scale
kueisa_rock_scale:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27528, 0x4
.globl D_801D752C
D_801D752C:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2752C, 0x4
.globl D_801D7530
D_801D7530:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27530, 0x8
.globl kueisa_core_scale
kueisa_core_scale:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x27538, 0x14
.globl kueisa_packet_buffers
kueisa_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x2754C, 0x18000
.globl kueisa_packet_pointer
kueisa_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F54C, 0x4
.globl kueisa_targets
kueisa_targets:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F550, 0x4
.globl kueisa_aim
kueisa_aim:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F554, 0x2
.globl D_801EF556
D_801EF556:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F556, 0x2
.globl D_801EF558
D_801EF558:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F558, 0x4
.globl kueisa_matrix
kueisa_matrix:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F55C, 0x20
.globl kueisa_distance
kueisa_distance:
    .incbin "orig/psx-jp/MAGIC/QUASAR.BIN", 0x3F57C, 0x4
