# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_saikyo 801B118C sonic_blast_textures
.section .data.sonic_blast_textures, "aw", @progbits
.globl sonic_blast_textures
sonic_blast_textures:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x118C, 0x20160
.globl sonic_blast_upper_ring_model
sonic_blast_upper_ring_model:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x212EC, 0x1F4
.globl sonic_blast_ground_ring_model
sonic_blast_ground_ring_model:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x214E0, 0x1F4
.globl sonic_blast_ball_shell_model
sonic_blast_ball_shell_model:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x216D4, 0x46D0
.globl sonic_blast_dust_frames
sonic_blast_dust_frames:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x25DA4, 0x264
.globl sonic_blast_wave_request
sonic_blast_wave_request:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26008, 0x4
.globl D_801D600C
D_801D600C:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2600C, 0x1
.globl D_801D600D
D_801D600D:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2600D, 0x1
.globl D_801D600E
D_801D600E:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2600E, 0x6
.globl sonic_blast_wave_animations
sonic_blast_wave_animations:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26014, 0x1C
.globl sonic_blast_screen_light
sonic_blast_screen_light:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26030, 0x4
.globl sonic_blast_ball_request
sonic_blast_ball_request:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26034, 0x4
.globl D_801D6038
D_801D6038:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26038, 0x6
.globl D_801D603E
D_801D603E:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2603E, 0x6
.globl sonic_blast_ball_models
sonic_blast_ball_models:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26044, 0x24
.globl D_801D6068
D_801D6068:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26068, 0x1
.globl D_801D6069
D_801D6069:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26069, 0x1
.globl D_801D606A
D_801D606A:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2606A, 0x6
.globl sonic_blast_ball_light
sonic_blast_ball_light:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26070, 0xC
.globl D_801D607C
D_801D607C:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2607C, 0xE
.globl D_801D608A
D_801D608A:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x2608A, 0x6
.globl sonic_blast_stone_models
sonic_blast_stone_models:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x26090, 0x14
.globl D_801D60A4
D_801D60A4:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260A4, 0x1
.globl D_801D60A5
D_801D60A5:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260A5, 0x1
.globl D_801D60A6
D_801D60A6:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260A6, 0x2
.globl D_801D60A8
D_801D60A8:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260A8, 0x4
    .word sonic_blast_upper_ring_model
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260B0, 0x6
.globl D_801D60B6
D_801D60B6:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260B6, 0x6
.globl sonic_blast_ring_turn
sonic_blast_ring_turn:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260BC, 0x2
.globl D_801D60BE
D_801D60BE:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260BE, 0x2
.globl D_801D60C0
D_801D60C0:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260C0, 0x4
.globl sonic_blast_ball_scale
sonic_blast_ball_scale:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260C4, 0x4
.globl D_801D60C8
D_801D60C8:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260C8, 0x4
.globl D_801D60CC
D_801D60CC:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260CC, 0x8
.globl sonic_blast_stone_scale
sonic_blast_stone_scale:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260D4, 0x4
.globl D_801D60D8
D_801D60D8:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260D8, 0x4
.globl D_801D60DC
D_801D60DC:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260DC, 0x8
.globl sonic_blast_ring_scale
sonic_blast_ring_scale:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260E4, 0x4
.globl D_801D60E8
D_801D60E8:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260E8, 0x4
.globl D_801D60EC
D_801D60EC:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260EC, 0x8
.globl sonic_blast_packet_buffers
sonic_blast_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x260F4, 0x18000
.globl sonic_blast_packets
sonic_blast_packets:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x3E0F4, 0x4
.globl sonic_blast_targets
sonic_blast_targets:
    .incbin "orig/psx-jp/MAGIC/SAIKYO.BIN", 0x3E0F8, 0x4
