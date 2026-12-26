# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_stop 801B0E54 stop_textures
.section .data.stop_textures, "aw", @progbits
.globl stop_textures
stop_textures:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0xE54, 0x2040
.globl stop_hand_model
stop_hand_model:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x2E94, 0x5C
.globl stop_clock_model
stop_clock_model:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x2EF0, 0x2A4
.globl stop_disc_model
stop_disc_model:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x3194, 0xDC
.globl stop_hand_copy_angles
stop_hand_copy_angles:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x3270, 0x8
.globl stop_hand_copy_fades
stop_hand_copy_fades:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x3278, 0x8
.globl stop_first_packet_buffer
stop_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x3280, 0xC000
.globl stop_second_packet_buffer
stop_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0xF280, 0xC000
.globl stop_packet_pointer
stop_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x1B280, 0x4
.globl stop_effect_task
stop_effect_task:
    .incbin "orig/psx-jp/MAGIC/STOP.BIN", 0x1B284, 0x4
