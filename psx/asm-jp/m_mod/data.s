# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mod 801B13BC dragon_limit_textures
.section .data.dragon_limit_textures, "aw", @progbits
.globl dragon_limit_textures
dragon_limit_textures:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0x13BC, 0x7BEC
.globl dragon_limit_data
dragon_limit_data:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0x8FA8, 0x12B4
.globl dragon_limit_trail_head
dragon_limit_trail_head:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA25C, 0xC
.globl D_801BA268
D_801BA268:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA268, 0x4
.globl dragon_limit_puff_animations
dragon_limit_puff_animations:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA26C, 0x1E
.globl D_801BA28A
D_801BA28A:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA28A, 0x6
.globl dragon_limit_body_models
dragon_limit_body_models:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA290, 0x38
.globl dragon_limit_head_models
dragon_limit_head_models:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA2C8, 0x10
.globl dragon_limit_moving_head_models
dragon_limit_moving_head_models:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA2D8, 0xC
.globl dragon_limit_dragon_light
dragon_limit_dragon_light:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA2E4, 0x4
.globl dragon_limit_body_scales
dragon_limit_body_scales:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA2E8, 0x1C
.globl dragon_limit_glow_request
dragon_limit_glow_request:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA304, 0x10
.globl dragon_limit_glow_turn
dragon_limit_glow_turn:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA314, 0xC
.globl D_801BA320
D_801BA320:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA320, 0x1
.globl D_801BA321
D_801BA321:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA321, 0x1
.globl D_801BA322
D_801BA322:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA322, 0x2
.globl D_801BA324
D_801BA324:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA324, 0x4
.globl dragon_limit_orb_animations
dragon_limit_orb_animations:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA328, 0x8
.globl dragon_limit_trail
dragon_limit_trail:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA330, 0x2
.globl D_801BA332
D_801BA332:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA332, 0x2
.globl D_801BA334
D_801BA334:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA334, 0x7C
.globl dragon_limit_packet_buffers
dragon_limit_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0xA3B0, 0x18000
.globl dragon_limit_packet_pointer
dragon_limit_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MOD.BIN", 0x223B0, 0x4
