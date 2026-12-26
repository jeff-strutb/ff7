# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_atomic 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x0, 0x20

# @data m_atomic 801B19F4 atomic_textures
.section .data.atomic_textures, "aw", @progbits
.globl atomic_textures
atomic_textures:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x19F4, 0x2046C
.globl atomic_ball_turning_model
atomic_ball_turning_model:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x21E60, 0x25B8
.globl atomic_dome_model_a
atomic_dome_model_a:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x24418, 0x2A4
.globl atomic_dome_model_b
atomic_dome_model_b:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x246BC, 0x1D4
.globl atomic_dome_model_c
atomic_dome_model_c:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x24890, 0x244
.globl atomic_ball_model_a
atomic_ball_model_a:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x24AD4, 0x7A4
.globl atomic_ball_model_b
atomic_ball_model_b:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x25278, 0x1608
.globl D_801D6880
D_801D6880:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26880, 0x4
.globl atomic_hit_animations
atomic_hit_animations:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26884, 0x1C
.globl D_801D68A0
D_801D68A0:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x268A0, 0x4
.globl atomic_beam_frames
atomic_beam_frames:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x268A4, 0x64
.globl D_801D6908
D_801D6908:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26908, 0x1
.globl D_801D6909
D_801D6909:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26909, 0x1
.globl D_801D690A
D_801D690A:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2690A, 0x6
.globl atomic_light_request
atomic_light_request:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26910, 0xC
.globl atomic_light_animations
atomic_light_animations:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2691C, 0xC
.globl D_801D6928
D_801D6928:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26928, 0x6
.globl D_801D692E
D_801D692E:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2692E, 0x6
.globl atomic_dome_glow_request
atomic_dome_glow_request:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26934, 0x14
.globl D_801D6948
D_801D6948:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26948, 0x4
.globl atomic_lightning_animations
atomic_lightning_animations:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2694C, 0x8
.globl atomic_lightning_frames
atomic_lightning_frames:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26954, 0x42
.globl D_801D6996
D_801D6996:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26996, 0x6
.globl atomic_ball_light
atomic_ball_light:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2699C, 0x2
.globl atomic_ball_picture
atomic_ball_picture:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x2699E, 0x2
.globl atomic_ball_scale
atomic_ball_scale:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269A0, 0x10
.globl atomic_ball_turning_scale
atomic_ball_turning_scale:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269B0, 0x1A
.globl D_801D69CA
D_801D69CA:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269CA, 0x10
.globl D_801D69DA
D_801D69DA:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269DA, 0x6
.globl atomic_ball_models
atomic_ball_models:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269E0, 0x14
.globl atomic_ball_pictures
atomic_ball_pictures:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x269F4, 0x42
.globl atomic_ground_light
atomic_ground_light:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A36, 0xC
.globl D_801D6A42
D_801D6A42:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A42, 0x6
.globl atomic_dome_light
atomic_dome_light:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A48, 0x4
.globl atomic_dome_scale
atomic_dome_scale:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A4C, 0x4
.globl D_801D6A50
D_801D6A50:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A50, 0x4
.globl D_801D6A54
D_801D6A54:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A54, 0x8
.globl atomic_smoke_scale
atomic_smoke_scale:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A5C, 0x4
.globl D_801D6A60
D_801D6A60:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A60, 0x4
.globl D_801D6A64
D_801D6A64:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A64, 0x8
.globl atomic_ground_scale
atomic_ground_scale:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A6C, 0x14
.globl atomic_beam_direction
atomic_beam_direction:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A80, 0x14
.globl D_801D6A94
D_801D6A94:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A94, 0x4
.globl D_801D6A98
D_801D6A98:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A98, 0x4
.globl D_801D6A9C
D_801D6A9C:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26A9C, 0x4
.globl atomic_ball_task
atomic_ball_task:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26AA0, 0x4
.globl atomic_packet_buffers
atomic_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x26AA4, 0x18000
.globl atomic_packet
atomic_packet:
    .incbin "orig/psx-jp/MAGIC/ATOMIC.BIN", 0x3EAA4, 0x4
