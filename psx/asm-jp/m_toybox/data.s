# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_toybox 801B1638 toy_box_textures
.section .data.toy_box_textures, "aw", @progbits
.globl toy_box_textures
toy_box_textures:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x1638, 0x941C
.globl toy_box_hammer_model
toy_box_hammer_model:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0xAA54, 0x1364
.globl toy_box_question_model
toy_box_question_model:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0xBDB8, 0xCB4
.globl toy_box_chocobo_model
toy_box_chocobo_model:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0xCA6C, 0x3674
.globl toy_box_house_model
toy_box_house_model:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x100E0, 0x1924
.globl toy_box_hammer_axis
toy_box_hammer_axis:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x11A04, 0x14
.globl D_801C1A18
D_801C1A18:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x11A18, 0x14
.globl D_801C1A2C
D_801C1A2C:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x11A2C, 0x4
.globl toy_box_first_packet_buffer
toy_box_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x11A30, 0xC000
.globl toy_box_second_packet_buffer
toy_box_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x1DA30, 0xC000
.globl toy_box_packet
toy_box_packet:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A30, 0x4
.globl toy_box_buffer_task
toy_box_buffer_task:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A34, 0x4
.globl toy_box_targets
toy_box_targets:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A38, 0x4
.globl toy_box_attacker
toy_box_attacker:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A3C, 0x4
.globl toy_box_attacker_place
toy_box_attacker_place:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A40, 0x4
.globl D_801D9A44
D_801D9A44:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A44, 0x4
.globl toy_box_falling_model
toy_box_falling_model:
    .incbin "orig/psx-jp/MAGIC/TOYBOX.BIN", 0x29A48, 0x4
