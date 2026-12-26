# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpyu 801B265C four_point_shuriken_model
.section .data.four_point_shuriken_model, "aw", @progbits
.globl four_point_shuriken_model
four_point_shuriken_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x265C, 0x7E4
.globl boomerang_model
boomerang_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x2E40, 0x934
.globl pinwheel_model
pinwheel_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x3774, 0xA04
.globl razor_ring_model
razor_ring_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x4178, 0xA14
.globl hawkeye_model
hawkeye_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x4B8C, 0x894
.globl crystal_cross_model
crystal_cross_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x5420, 0xD14
.globl wind_slash_model
wind_slash_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x6134, 0x9FC
.globl twin_viper_model
twin_viper_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x6B30, 0xA24
.globl spiral_shuriken_model
spiral_shuriken_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x7554, 0xAE4
.globl superball_model
superball_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x8038, 0x6E4
.globl magic_shuriken_model
magic_shuriken_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x871C, 0xB6C
.globl rising_sun_model
rising_sun_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x9288, 0xB54
.globl oritsuru_model
oritsuru_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x9DDC, 0x634
.globl conformer_model
conformer_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0xA410, 0xF80
.globl coin_model
coin_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0xB390, 0x814
.globl yuffie_throw_model_axis
yuffie_throw_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0xBBA4, 0x10
.globl yuffie_first_packet_buffer
yuffie_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0xBBB4, 0xC000
.globl yuffie_second_packet_buffer
yuffie_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x17BB4, 0xC000
.globl yuffie_packet_pointer
yuffie_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BB4, 0x4
.globl yuffie_packet_task
yuffie_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BB8, 0x4
.globl coin_throw_target_count
coin_throw_target_count:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BBC, 0x4
.globl yuffie_throw_target_mask
yuffie_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BC0, 0x4
.globl yuffie_throw_target
yuffie_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BC4, 0x4
.globl yuffie_throw_thrower
yuffie_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BC8, 0x4
.globl yuffie_throw_target_place
yuffie_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BCC, 0x2
.globl D_801D3BCE
D_801D3BCE:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BCE, 0x2
.globl D_801D3BD0
D_801D3BD0:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BD0, 0x4
.globl yuffie_throw_start_place
yuffie_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BD4, 0x2
.globl D_801D3BD6
D_801D3BD6:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BD6, 0x2
.globl D_801D3BD8
D_801D3BD8:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BD8, 0x2
.globl D_801D3BDA
D_801D3BDA:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BDA, 0x2
.globl yuffie_throw_facing
yuffie_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BDC, 0x10
.globl yuffie_throw_direction
yuffie_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BEC, 0x4
.globl D_801D3BF0
D_801D3BF0:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BF0, 0x4
.globl D_801D3BF4
D_801D3BF4:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BF4, 0x8
.globl yuffie_throw_model
yuffie_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23BFC, 0x4
.globl yuffie_throw_motion
yuffie_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C00, 0x4
.globl coin_throw_targets
coin_throw_targets:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C04, 0x4
.globl D_801D3C08
D_801D3C08:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C08, 0x6
.globl D_801D3C0E
D_801D3C0E:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C0E, 0x2
.globl D_801D3C10
D_801D3C10:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C10, 0x6C
.globl coin_throw_order
coin_throw_order:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C7C, 0x4
.globl D_801D3C80
D_801D3C80:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C80, 0x14
.globl coin_throw_turn
coin_throw_turn:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C94, 0x4
.globl coin_throw_step
coin_throw_step:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C98, 0x4
.globl coin_throw_share
coin_throw_share:
    .incbin "orig/psx-jp/MAGIC/WPYU.BIN", 0x23C9C, 0x4
