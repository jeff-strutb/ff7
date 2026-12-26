# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_beat 801B0E70 pulse_of_life_textures
.section .data.pulse_of_life_textures, "aw", @progbits
.globl pulse_of_life_textures
pulse_of_life_textures:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xE70, 0xA5A8
.globl D_801BB418
D_801BB418:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xB418, 0x15C
.globl pulse_of_life_twinkle_animation
pulse_of_life_twinkle_animation:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xB574, 0xF8
.globl pulse_of_life_second_twinkle_animation
pulse_of_life_second_twinkle_animation:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xB66C, 0xF8
.globl pulse_of_life_battle_data
pulse_of_life_battle_data:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xB764, 0x1DA0
.globl pulse_of_life_glow_request
pulse_of_life_glow_request:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD504, 0xA
.globl D_801BD50E
D_801BD50E:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD50E, 0x6
.globl pulse_of_life_flake_request
pulse_of_life_flake_request:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD514, 0x4
.globl D_801BD518
D_801BD518:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD518, 0x1
.globl D_801BD519
D_801BD519:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD519, 0x1
.globl D_801BD51A
D_801BD51A:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD51A, 0x6
.globl pulse_of_life_flake_work
pulse_of_life_flake_work:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD520, 0xC
.globl D_801BD52C
D_801BD52C:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD52C, 0x4
.globl pulse_of_life_twinkle_request
pulse_of_life_twinkle_request:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD530, 0x8
.globl D_801BD538
D_801BD538:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD538, 0x4
.globl pulse_of_life_spark_work
pulse_of_life_spark_work:
    .incbin "orig/psx-jp/MAGIC/BEAT.BIN", 0xD53C, 0x4
