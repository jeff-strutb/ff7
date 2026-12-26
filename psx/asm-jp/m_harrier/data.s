# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_harrier 801B0DD4 harrier_bullet_model_1
.section .data.harrier_bullet_model_1, "aw", @progbits
.globl harrier_bullet_model_1
harrier_bullet_model_1:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0xDD4, 0xE4
.globl harrier_bullet_model_2
harrier_bullet_model_2:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0xEB8, 0xE4
.globl harrier_textures
harrier_textures:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0xF9C, 0x1839C
.globl D_801C9338
D_801C9338:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x19338, 0x6C
.globl D_801C93A4
D_801C93A4:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193A4, 0x4
.globl harrier_flame_turn
harrier_flame_turn:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193A8, 0x8
.globl harrier_flame_scale
harrier_flame_scale:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193B0, 0x10
.globl harrier_hit_request
harrier_hit_request:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193C0, 0x8
.globl D_801C93C8
D_801C93C8:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193C8, 0x4
.globl harrier_hit_animations
harrier_hit_animations:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193CC, 0xC
.globl harrier_hit_sizes
harrier_hit_sizes:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193D8, 0x8
.globl harrier_bullet_scale
harrier_bullet_scale:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193E0, 0x10
.globl harrier_bullet_request
harrier_bullet_request:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x193F0, 0x10
.globl harrier_bullet_turn
harrier_bullet_turn:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x19400, 0x8
.globl harrier_explosion_angle
harrier_explosion_angle:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x19408, 0x4
.globl harrier_packet_buffers
harrier_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x1940C, 0x18000
.globl harrier_packet_pointer
harrier_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x3140C, 0x4
.globl harrier_aim_matrix
harrier_aim_matrix:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x31410, 0x14
.globl D_801E1424
D_801E1424:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x31424, 0x4
.globl D_801E1428
D_801E1428:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x31428, 0x4
.globl D_801E142C
D_801E142C:
    .incbin "orig/psx-jp/MAGIC/HARRIER.BIN", 0x3142C, 0x4
