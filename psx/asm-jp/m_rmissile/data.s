# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_rmissile 801B178C missile_volley_textures
.section .data.missile_volley_textures, "aw", @progbits
.globl missile_volley_textures
missile_volley_textures:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x178C, 0x20D98
.globl missile_volley_dome_model
missile_volley_dome_model:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x22524, 0x1DA4
.globl missile_volley_dome_shade_model
missile_volley_dome_shade_model:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x242C8, 0x1D8
.globl missile_volley_fire_frames
missile_volley_fire_frames:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x244A0, 0x198
.globl D_801D4638
D_801D4638:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24638, 0xC8
.globl missile_volley_unused_explosion_picture_count
missile_volley_unused_explosion_picture_count:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24700, 0xCC
.globl D_801D47CC
D_801D47CC:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247CC, 0xC
.globl D_801D47D8
D_801D47D8:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247D8, 0x8
.globl D_801D47E0
D_801D47E0:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E0, 0x1
.globl D_801D47E1
D_801D47E1:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E1, 0x1
.globl D_801D47E2
D_801D47E2:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E2, 0x1
.globl D_801D47E3
D_801D47E3:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E3, 0x1
.globl D_801D47E4
D_801D47E4:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E4, 0x4
.globl missile_volley_ring_turn
missile_volley_ring_turn:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247E8, 0x12
.globl D_801D47FA
D_801D47FA:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x247FA, 0x6
.globl missile_volley_dome_light
missile_volley_dome_light:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24800, 0x4
    .word missile_volley_dome_model
.globl D_801D4808
D_801D4808:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24808, 0x6
.globl D_801D480E
D_801D480E:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x2480E, 0x6
.globl volley_missile_scale
volley_missile_scale:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24814, 0x10
.globl volley_missile_request
volley_missile_request:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24824, 0x18
.globl D_801D483C
D_801D483C:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x2483C, 0xC
.globl D_801D4848
D_801D4848:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24848, 0x8
.globl missile_volley_packet_buffers
missile_volley_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x24850, 0x18000
.globl missile_volley_packets
missile_volley_packets:
    .incbin "orig/psx-jp/MAGIC/RMISSILE.BIN", 0x3C850, 0x4
