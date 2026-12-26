# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_shaku 801B1B38 wave_artillery_textures
.section .data.wave_artillery_textures, "aw", @progbits
.globl wave_artillery_textures
wave_artillery_textures:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x1B38, 0x20100
.globl wave_artillery_wave_model_1
wave_artillery_wave_model_1:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x21C38, 0x604
.globl wave_artillery_wave_model_2
wave_artillery_wave_model_2:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2223C, 0x604
.globl wave_artillery_ball_model_1
wave_artillery_ball_model_1:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x22840, 0xFA4
.globl wave_artillery_ball_model_2
wave_artillery_ball_model_2:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x237E4, 0xFA4
.globl wave_artillery_ball_model_3
wave_artillery_ball_model_3:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x24788, 0xB0C
.globl D_801D5294
D_801D5294:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25294, 0x238
.globl D_801D54CC
D_801D54CC:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x254CC, 0x184
.globl wave_artillery_flash_level
wave_artillery_flash_level:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25650, 0xC
.globl D_801D565C
D_801D565C:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2565C, 0x8
.globl D_801D5664
D_801D5664:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25664, 0x1
.globl D_801D5665
D_801D5665:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25665, 0x1
.globl D_801D5666
D_801D5666:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25666, 0x1
.globl D_801D5667
D_801D5667:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25667, 0x1
.globl D_801D5668
D_801D5668:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25668, 0x4
.globl wave_artillery_rock_scale
wave_artillery_rock_scale:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2566C, 0x1A
.globl D_801D5686
D_801D5686:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25686, 0x6
.globl wave_artillery_rock_models
wave_artillery_rock_models:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2568C, 0x10
.globl wave_artillery_muzzle_flash_turn
wave_artillery_muzzle_flash_turn:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2569C, 0x12
.globl D_801D56AE
D_801D56AE:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256AE, 0x6
.globl wave_artillery_trail_ring_turn
wave_artillery_trail_ring_turn:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256B4, 0x12
.globl D_801D56C6
D_801D56C6:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256C6, 0xE
.globl D_801D56D4
D_801D56D4:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256D4, 0xC
.globl D_801D56E0
D_801D56E0:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256E0, 0x4
.globl wave_artillery_wave_brightness
wave_artillery_wave_brightness:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256E4, 0xE
.globl D_801D56F2
D_801D56F2:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256F2, 0x6
.globl wave_artillery_wave_turn
wave_artillery_wave_turn:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x256F8, 0x8
.globl wave_artillery_ball_brightness
wave_artillery_ball_brightness:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25700, 0x4
.globl wave_artillery_ball_scale
wave_artillery_ball_scale:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25704, 0x1A
.globl D_801D571E
D_801D571E:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2571E, 0xA
.globl D_801D5728
D_801D5728:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25728, 0x1
.globl D_801D5729
D_801D5729:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25729, 0x1
.globl D_801D572A
D_801D572A:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2572A, 0x2
.globl D_801D572C
D_801D572C:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2572C, 0x4
.globl wave_artillery_ball_turn
wave_artillery_ball_turn:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25730, 0x8
.globl wave_artillery_fragment_angle
wave_artillery_fragment_angle:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25738, 0x4
.globl wave_artillery_way_matrix
wave_artillery_way_matrix:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2573C, 0x20
.globl wave_artillery_targets
wave_artillery_targets:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x2575C, 0x4
.globl wave_artillery_target_center
wave_artillery_target_center:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25760, 0x2
.globl D_801D5762
D_801D5762:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25762, 0x2
.globl D_801D5764
D_801D5764:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25764, 0x4
.globl wave_artillery_packet_buffers
wave_artillery_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x25768, 0x18000
.globl wave_artillery_packet_pointer
wave_artillery_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SHAKU.BIN", 0x3D768, 0x4
