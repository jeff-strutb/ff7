# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_dia1 801B1F24 diamond_coin_textures
.section .data.diamond_coin_textures, "aw", @progbits
.globl diamond_coin_textures
diamond_coin_textures:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x1F24, 0x14C80
.globl diamond_coin_card_model
diamond_coin_card_model:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16BA4, 0x174
.globl diamond_coin_model
diamond_coin_model:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16D18, 0x244
.globl diamond_coin_forward_axis
diamond_coin_forward_axis:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F5C, 0x10
.globl diamond_coin_swing_axis
diamond_coin_swing_axis:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F6C, 0x10
.globl diamond_coin_light_request
diamond_coin_light_request:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F7C, 0x8
.globl D_801C6F84
D_801C6F84:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F84, 0x4
.globl diamond_coin_spark_request
diamond_coin_spark_request:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F88, 0x8
.globl D_801C6F90
D_801C6F90:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F90, 0x4
.globl diamond_coin_first_packet_buffer
diamond_coin_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x16F94, 0xC000
.globl diamond_coin_second_packet_buffer
diamond_coin_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x22F94, 0xC000
.globl diamond_coin_packet_pointer
diamond_coin_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EF94, 0x4
.globl diamond_coin_buffer_task
diamond_coin_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EF98, 0x4
.globl diamond_coin_targets
diamond_coin_targets:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EF9C, 0x4
.globl diamond_coin_target
diamond_coin_target:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFA0, 0x4
.globl diamond_coin_attacker
diamond_coin_attacker:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFA4, 0x4
.globl diamond_coin_next_glitter
diamond_coin_next_glitter:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFA8, 0x4
.globl diamond_coin_glitters
diamond_coin_glitters:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFAC, 0x2
.globl D_801DEFAE
D_801DEFAE:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFAE, 0x2
.globl D_801DEFB0
D_801DEFB0:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFB0, 0x2
.globl D_801DEFB2
D_801DEFB2:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2EFB2, 0x63A
.globl diamond_coin_card_place
diamond_coin_card_place:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2F5EC, 0x2
.globl D_801DF5EE
D_801DF5EE:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2F5EE, 0x4
.globl D_801DF5F2
D_801DF5F2:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2F5F2, 0x2
.globl diamond_coin_turned_forward
diamond_coin_turned_forward:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2F5F4, 0x10
.globl diamond_coin_turned_swing
diamond_coin_turned_swing:
    .incbin "orig/psx-jp/MAGIC/DIA1.BIN", 0x2F604, 0x10
