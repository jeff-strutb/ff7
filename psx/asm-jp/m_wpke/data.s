# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wpke 801B0EB8 yellow_m_phone_model
.section .data.yellow_m_phone_model, "aw", @progbits
.globl yellow_m_phone_model
yellow_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0xEB8, 0x1A4
.globl green_m_phone_model
green_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x105C, 0x1A4
.globl blue_m_phone_model
blue_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1200, 0x1A4
.globl red_m_phone_model
red_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x13A4, 0x1A4
.globl crystal_m_phone_model
crystal_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1548, 0x1A4
.globl white_m_phone_model
white_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x16EC, 0x1A4
.globl black_m_phone_model
black_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1890, 0x1A4
.globl silver_m_phone_model
silver_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1A34, 0x1A4
.globl trumpet_shell_model
trumpet_shell_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1BD8, 0x9C4
.globl gold_m_phone_model
gold_m_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x259C, 0x1A4
.globl battle_trumpet_model
battle_trumpet_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x2740, 0xA44
.globl starlight_phone_model
starlight_phone_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x3184, 0xB84
.globl hp_shout_model
hp_shout_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x3D08, 0xCE4
.globl cait_sith_model_axis
cait_sith_model_axis:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x49EC, 0x10
.globl cait_sith_first_packet_buffer
cait_sith_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x49FC, 0xC000
.globl cait_sith_second_packet_buffer
cait_sith_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x109FC, 0xC000
.globl cait_sith_packet_pointer
cait_sith_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1C9FC, 0x4
.globl cait_sith_packet_task
cait_sith_packet_task:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA00, 0x4
.globl cait_sith_throw_target_mask
cait_sith_throw_target_mask:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA04, 0x4
.globl cait_sith_throw_target
cait_sith_throw_target:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA08, 0x4
.globl cait_sith_throw_thrower
cait_sith_throw_thrower:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA0C, 0x4
.globl cait_sith_throw_target_place
cait_sith_throw_target_place:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA10, 0x2
.globl D_801CCA12
D_801CCA12:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA12, 0x2
.globl D_801CCA14
D_801CCA14:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA14, 0x4
.globl cait_sith_throw_start_place
cait_sith_throw_start_place:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA18, 0x2
.globl D_801CCA1A
D_801CCA1A:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA1A, 0x2
.globl D_801CCA1C
D_801CCA1C:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA1C, 0x2
.globl D_801CCA1E
D_801CCA1E:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA1E, 0x2
.globl cait_sith_throw_facing
cait_sith_throw_facing:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA20, 0x10
.globl cait_sith_throw_direction
cait_sith_throw_direction:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA30, 0x4
.globl D_801CCA34
D_801CCA34:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA34, 0x4
.globl D_801CCA38
D_801CCA38:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA38, 0x8
.globl cait_sith_throw_model
cait_sith_throw_model:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA40, 0x4
.globl cait_sith_throw_motion
cait_sith_throw_motion:
    .incbin "orig/psx-jp/MAGIC/WPKE.BIN", 0x1CA44, 0x4
