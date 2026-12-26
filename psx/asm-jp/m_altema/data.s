# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_altema 801B0F54 ultima_textures
.section .data.ultima_textures, "aw", @progbits
.globl ultima_textures
ultima_textures:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0xF54, 0x10120
.globl ultima_tunnel_model
ultima_tunnel_model:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11074, 0x79C
.globl ultima_light_model
ultima_light_model:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11810, 0x5DC
.globl ultima_spark_request
ultima_spark_request:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11DEC, 0x4
.globl D_801C1DF0
D_801C1DF0:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11DF0, 0xC
.globl ultima_spark_matrix
ultima_spark_matrix:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11DFC, 0x8
.globl D_801C1E04
D_801C1E04:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E04, 0xC
.globl D_801C1E10
D_801C1E10:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E10, 0x4
.globl D_801C1E14
D_801C1E14:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E14, 0x4
.globl D_801C1E18
D_801C1E18:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E18, 0x4
.globl ultima_stage_level
ultima_stage_level:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E1C, 0x4
.globl ultima_spark_steps_x
ultima_spark_steps_x:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E20, 0x30
.globl ultima_spark_steps_y
ultima_spark_steps_y:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E50, 0x30
.globl ultima_spark_steps_z
ultima_spark_steps_z:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11E80, 0x30
.globl ultima_first_packet_buffer
ultima_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x11EB0, 0xC000
.globl ultima_second_packet_buffer
ultima_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x1DEB0, 0xC000
.globl ultima_packet
ultima_packet:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x29EB0, 0x4
.globl ultima_buffer_task
ultima_buffer_task:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x29EB4, 0x4
.globl ultima_targets
ultima_targets:
    .incbin "orig/psx-jp/MAGIC/ALTEMA.BIN", 0x29EB8, 0x4
