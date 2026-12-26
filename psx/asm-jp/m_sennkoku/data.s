# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sennkoku 801B0930 roulette_textures
.section .data.roulette_textures, "aw", @progbits
.globl roulette_textures
roulette_textures:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x930, 0x140
.globl roulette_battle_data
roulette_battle_data:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0xA70, 0x4A6C
.globl roulette_waits
roulette_waits:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x54DC, 0xBC
.globl D_801B5598
D_801B5598:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x5598, 0x4
.globl roulette_first_packet_buffer
roulette_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x559C, 0xC000
.globl roulette_second_packet_buffer
roulette_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1159C, 0xC000
.globl roulette_packet_pointer
roulette_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D59C, 0x4
.globl roulette_packet_buffer_task
roulette_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5A0, 0x4
.globl roulette_choosable
roulette_choosable:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5A4, 0x4
.globl roulette_targets
roulette_targets:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5A8, 0x4
.globl roulette_target
roulette_target:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5AC, 0x4
.globl roulette_with_marker
roulette_with_marker:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5B0, 0x4
.globl roulette_fighters
roulette_fighters:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5B4, 0x28
.globl roulette_position
roulette_position:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5DC, 0x4
.globl roulette_fighter_count
roulette_fighter_count:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5E0, 0x4
.globl roulette_steps
roulette_steps:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5E4, 0x4
.globl roulette_wait
roulette_wait:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5E8, 0x4
.globl roulette_stopped_frames
roulette_stopped_frames:
    .incbin "orig/psx-jp/MAGIC/SENNKOKU.BIN", 0x1D5EC, 0x4
