# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_onpa 801B0600 D_801B0600
.section .data.D_801B0600, "aw", @progbits
.globl D_801B0600
D_801B0600:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0x600, 0x298
.globl D_801B0898
D_801B0898:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0x898, 0x268
.globl D_801B0B00
D_801B0B00:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0xB00, 0x4
.globl sound_wave_ring_request
sound_wave_ring_request:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0xB04, 0x10
.globl sound_wave_ring_turn
sound_wave_ring_turn:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0xB14, 0x8
.globl sound_wave_packet_buffers
sound_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0xB1C, 0x10000
.globl sound_wave_packets
sound_wave_packets:
    .incbin "orig/psx-jp/MAGIC/ONPA.BIN", 0x10B1C, 0x4
