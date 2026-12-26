# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_re_do 801B1B08 blue_energy_textures
.section .data.blue_energy_textures, "aw", @progbits
.globl blue_energy_textures
blue_energy_textures:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x1B08, 0x20100
.globl blue_energy_wave_model_1
blue_energy_wave_model_1:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x21C08, 0x604
.globl blue_energy_wave_model_2
blue_energy_wave_model_2:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2220C, 0x604
.globl blue_energy_ball_model_1
blue_energy_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x22810, 0xFA4
.globl blue_energy_ball_model_2
blue_energy_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x237B4, 0xFA4
.globl blue_energy_ball_model_3
blue_energy_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x24758, 0xB0C
.globl D_801D5264
D_801D5264:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25264, 0x238
.globl D_801D549C
D_801D549C:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2549C, 0x184
.globl blue_energy_screen_glow
blue_energy_screen_glow:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25620, 0xC
.globl D_801D562C
D_801D562C:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2562C, 0x8
.globl D_801D5634
D_801D5634:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25634, 0x1
.globl D_801D5635
D_801D5635:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25635, 0x1
.globl D_801D5636
D_801D5636:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25636, 0x1
.globl D_801D5637
D_801D5637:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25637, 0x1
.globl D_801D5638
D_801D5638:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25638, 0x4
.globl blue_energy_stone_scale
blue_energy_stone_scale:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2563C, 0x1A
.globl D_801D5656
D_801D5656:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25656, 0x6
.globl blue_energy_stone_models
blue_energy_stone_models:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2565C, 0x10
.globl blue_energy_charge_ring_turn
blue_energy_charge_ring_turn:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2566C, 0x12
.globl D_801D567E
D_801D567E:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2567E, 0x6
.globl blue_energy_shell_turn
blue_energy_shell_turn:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25684, 0x12
.globl D_801D5696
D_801D5696:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25696, 0xE
.globl D_801D56A4
D_801D56A4:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256A4, 0xC
.globl D_801D56B0
D_801D56B0:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256B0, 0x4
.globl blue_energy_wave_brightness
blue_energy_wave_brightness:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256B4, 0xE
.globl D_801D56C2
D_801D56C2:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256C2, 0x6
.globl blue_energy_wave_turn
blue_energy_wave_turn:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256C8, 0x8
.globl blue_energy_ball_brightness
blue_energy_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256D0, 0x4
.globl blue_energy_ball_scale
blue_energy_ball_scale:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256D4, 0x1A
.globl D_801D56EE
D_801D56EE:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256EE, 0xA
.globl D_801D56F8
D_801D56F8:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256F8, 0x1
.globl D_801D56F9
D_801D56F9:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256F9, 0x1
.globl D_801D56FA
D_801D56FA:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256FA, 0x2
.globl D_801D56FC
D_801D56FC:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x256FC, 0x4
.globl blue_energy_ball_turn
blue_energy_ball_turn:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25700, 0x8
.globl blue_energy_fragment_angle
blue_energy_fragment_angle:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25708, 0x4
.globl blue_energy_ball_matrix
blue_energy_ball_matrix:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2570C, 0x20
.globl blue_energy_targets
blue_energy_targets:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x2572C, 0x4
.globl blue_energy_middle
blue_energy_middle:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25730, 0x2
.globl D_801D5732
D_801D5732:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25732, 0x2
.globl D_801D5734
D_801D5734:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25734, 0x4
.globl blue_energy_packet_buffers
blue_energy_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x25738, 0x18000
.globl blue_energy_packets
blue_energy_packets:
    .incbin "orig/psx-jp/MAGIC/RE_DO.BIN", 0x3D738, 0x4
