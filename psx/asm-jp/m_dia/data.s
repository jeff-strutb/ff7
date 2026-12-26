# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dia 801B243C diamond_flash_textures
.section .data.diamond_flash_textures, "aw", @progbits
.globl diamond_flash_textures
diamond_flash_textures:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x243C, 0x211A0
.globl diamond_flash_ball_model
diamond_flash_ball_model:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x235DC, 0xFA4
.globl diamond_flash_ball_model_2
diamond_flash_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x24580, 0xFA4
.globl diamond_flash_ball_model_3
diamond_flash_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x25524, 0x144
.globl diamond_flash_wave_model
diamond_flash_wave_model:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x25668, 0x604
.globl diamond_flash_wave_model_2
diamond_flash_wave_model_2:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x25C6C, 0xAEC
.globl D_801D6758
D_801D6758:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26758, 0x2B4
.globl diamond_flash_smoke_parts
diamond_flash_smoke_parts:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A0C, 0xE
.globl D_801D6A1A
D_801D6A1A:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A1A, 0x6
.globl diamond_flash_burst_turn
diamond_flash_burst_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A20, 0x12
.globl D_801D6A32
D_801D6A32:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A32, 0xE
.globl diamond_flash_spark_request
diamond_flash_spark_request:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A40, 0x10
.globl diamond_flash_spark_turn
diamond_flash_spark_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A50, 0x8
.globl diamond_flash_line_scale
diamond_flash_line_scale:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A58, 0x1A
.globl D_801D6A72
D_801D6A72:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A72, 0x6
.globl diamond_flash_line_turn
diamond_flash_line_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A78, 0x8
.globl diamond_flash_smoke_request
diamond_flash_smoke_request:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A80, 0x4
.globl D_801D6A84
D_801D6A84:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A84, 0x1
.globl D_801D6A85
D_801D6A85:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A85, 0x1
.globl D_801D6A86
D_801D6A86:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A86, 0x2
.globl D_801D6A88
D_801D6A88:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A88, 0x4
.globl diamond_flash_smoke_animations
diamond_flash_smoke_animations:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A8C, 0x10
.globl D_801D6A9C
D_801D6A9C:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26A9C, 0x8
.globl diamond_flash_shot_request
diamond_flash_shot_request:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AA4, 0x10
.globl diamond_flash_shot_models
diamond_flash_shot_models:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AB4, 0x20
.globl D_801D6AD4
D_801D6AD4:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AD4, 0x2
.globl D_801D6AD6
D_801D6AD6:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AD6, 0x2
.globl diamond_flash_ring_turn
diamond_flash_ring_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AD8, 0x12
.globl D_801D6AEA
D_801D6AEA:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AEA, 0x10
.globl D_801D6AFA
D_801D6AFA:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26AFA, 0x6
.globl diamond_flash_wave_turn
diamond_flash_wave_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B00, 0x8
.globl diamond_flash_ball_scale
diamond_flash_ball_scale:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B08, 0x1A
.globl D_801D6B22
D_801D6B22:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B22, 0xA
.globl D_801D6B2C
D_801D6B2C:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B2C, 0x1
.globl D_801D6B2D
D_801D6B2D:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B2D, 0x1
.globl D_801D6B2E
D_801D6B2E:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B2E, 0x2
.globl D_801D6B30
D_801D6B30:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B30, 0x4
.globl diamond_flash_ball_turn
diamond_flash_ball_turn:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B34, 0x8
.globl diamond_flash_line_place
diamond_flash_line_place:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B3C, 0x2
.globl D_801D6B3E
D_801D6B3E:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B3E, 0x2
.globl D_801D6B40
D_801D6B40:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B40, 0x4
.globl diamond_flash_smoke_push
diamond_flash_smoke_push:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B44, 0x2
.globl D_801D6B46
D_801D6B46:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B46, 0x2
.globl D_801D6B48
D_801D6B48:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B48, 0x4
.globl diamond_flash_smoke_distance
diamond_flash_smoke_distance:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B4C, 0x8
.globl diamond_flash_packet_buffers
diamond_flash_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x26B54, 0x18000
.globl diamond_flash_packet_pointer
diamond_flash_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB54, 0x4
.globl diamond_flash_targets
diamond_flash_targets:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB58, 0x4
.globl diamond_flash_attacker
diamond_flash_attacker:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB5C, 0x4
.globl diamond_flash_source
diamond_flash_source:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB60, 0x2
.globl D_801EEB62
D_801EEB62:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB62, 0x2
.globl D_801EEB64
D_801EEB64:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB64, 0x4
.globl diamond_flash_smoke_middle
diamond_flash_smoke_middle:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB68, 0x2
.globl D_801EEB6A
D_801EEB6A:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB6A, 0x2
.globl D_801EEB6C
D_801EEB6C:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB6C, 0x24
.globl diamond_flash_direction
diamond_flash_direction:
    .incbin "orig/psx-jp/MAGIC/DIA.BIN", 0x3EB90, 0x20
