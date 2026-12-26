# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_beast 801B1488 beast_flare_textures
.section .data.beast_flare_textures, "aw", @progbits
.globl beast_flare_textures
beast_flare_textures:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x1488, 0x10120
.globl beast_flare_ball_model
beast_flare_ball_model:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x115A8, 0x1924
.globl beast_flare_flash_model
beast_flare_flash_model:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x12ECC, 0x5BC
.globl beast_flare_forward
beast_flare_forward:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x13488, 0x10
.globl beast_flare_flash_sizes
beast_flare_flash_sizes:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x13498, 0x18
.globl beast_flare_first_packet_buffer
beast_flare_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x134B0, 0xC000
.globl beast_flare_second_packet_buffer
beast_flare_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x1F4B0, 0xC000
.globl beast_flare_packet_pointer
beast_flare_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4B0, 0x4
.globl beast_flare_packet_task
beast_flare_packet_task:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4B4, 0x4
.globl beast_flare_targets
beast_flare_targets:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4B8, 0x4
.globl beast_flare_attacker
beast_flare_attacker:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4BC, 0x4
.globl beast_flare_attacker_place
beast_flare_attacker_place:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4C0, 0x8
.globl beast_flare_ball_count
beast_flare_ball_count:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4C8, 0x4
.globl beast_flare_tilts
beast_flare_tilts:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4CC, 0x4
.globl D_801DB4D0
D_801DB4D0:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B4D0, 0x7C
.globl beast_flare_burst_heard
beast_flare_burst_heard:
    .incbin "orig/psx-jp/MAGIC/BEAST.BIN", 0x2B54C, 0x4
