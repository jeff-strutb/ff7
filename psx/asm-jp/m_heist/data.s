# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_heist 801B1208 haste_textures
.section .data.haste_textures, "aw", @progbits
.globl haste_textures
haste_textures:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x1208, 0x8080
.globl haste_second_model
haste_second_model:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x9288, 0x4C
.globl haste_clock_mesh
haste_clock_mesh:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x92D4, 0x4
.globl D_801B92D8
D_801B92D8:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x92D8, 0x10A0
.globl haste_shape_1
haste_shape_1:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0xA378, 0x410
.globl haste_shape_2
haste_shape_2:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0xA788, 0x410
.globl haste_shape_3
haste_shape_3:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0xAB98, 0x410
.globl haste_first_packet_buffer
haste_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0xAFA8, 0xC000
.globl haste_second_packet_buffer
haste_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x16FA8, 0xC000
.globl haste_packet_pointer
haste_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x22FA8, 0x4
.globl haste_packet_task
haste_packet_task:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x22FAC, 0x4
.globl haste_targets
haste_targets:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x22FB0, 0x4
.globl haste_shape_steps
haste_shape_steps:
    .incbin "orig/psx-jp/MAGIC/HEIST.BIN", 0x22FB4, 0x410
