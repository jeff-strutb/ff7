# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_mytyg 801B0ADC big_guard_textures
.section .data.big_guard_textures, "aw", @progbits
.globl big_guard_textures
big_guard_textures:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0xADC, 0x10120
.globl big_guard_shield_model
big_guard_shield_model:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x10BFC, 0x67C
.globl big_guard_light_model
big_guard_light_model:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x11278, 0x6E8
.globl D_801C1960
D_801C1960:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x11960, 0xC
.globl big_guard_first_packet_buffer
big_guard_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x1196C, 0xC000
.globl big_guard_second_packet_buffer
big_guard_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x1D96C, 0xC000
.globl big_guard_packet_pointer
big_guard_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x2996C, 0x4
.globl big_guard_packet_task
big_guard_packet_task:
    .incbin "orig/psx-jp/MAGIC/MYTYG.BIN", 0x29970, 0x4
