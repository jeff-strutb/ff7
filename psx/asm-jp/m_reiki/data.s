# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_reiki 801B0E34 cold_wave_textures
.section .data.cold_wave_textures, "aw", @progbits
.globl cold_wave_textures
cold_wave_textures:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0xE34, 0x202A4
.globl cold_wave_ball_shell_model
cold_wave_ball_shell_model:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x210D8, 0x4FAC
.globl cold_wave_dust_picture_count
cold_wave_dust_picture_count:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26084, 0x140
.globl cold_wave_blue
cold_wave_blue:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x261C4, 0x4
.globl cold_wave_ball_request
cold_wave_ball_request:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x261C8, 0x4
.globl D_801D61CC
D_801D61CC:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x261CC, 0x6
.globl D_801D61D2
D_801D61D2:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x261D2, 0x6
.globl cold_wave_ball_models
cold_wave_ball_models:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x261D8, 0x2C
.globl D_801D6204
D_801D6204:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26204, 0x1
.globl D_801D6205
D_801D6205:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26205, 0x1
.globl D_801D6206
D_801D6206:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26206, 0x6
.globl cold_wave_ball_light
cold_wave_ball_light:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2620C, 0xC
.globl D_801D6218
D_801D6218:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26218, 0xE
.globl D_801D6226
D_801D6226:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26226, 0x6
.globl cold_wave_stone_models
cold_wave_stone_models:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2622C, 0x14
.globl D_801D6240
D_801D6240:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26240, 0x1
.globl D_801D6241
D_801D6241:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26241, 0x1
.globl D_801D6242
D_801D6242:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26242, 0x2
.globl D_801D6244
D_801D6244:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26244, 0xE
.globl D_801D6252
D_801D6252:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26252, 0xA
.globl D_801D625C
D_801D625C:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2625C, 0x1
.globl D_801D625D
D_801D625D:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2625D, 0x1
.globl D_801D625E
D_801D625E:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2625E, 0x6
.globl cold_wave_ball_scale
cold_wave_ball_scale:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26264, 0x4
.globl D_801D6268
D_801D6268:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26268, 0x4
.globl D_801D626C
D_801D626C:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2626C, 0x8
.globl cold_wave_stone_scale
cold_wave_stone_scale:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26274, 0x4
.globl D_801D6278
D_801D6278:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26278, 0x4
.globl D_801D627C
D_801D627C:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2627C, 0x8
.globl cold_wave_ring_scale
cold_wave_ring_scale:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26284, 0x4
.globl D_801D6288
D_801D6288:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26288, 0x4
.globl D_801D628C
D_801D628C:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x2628C, 0x8
.globl cold_wave_packet_buffers
cold_wave_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x26294, 0x18000
.globl cold_wave_packets
cold_wave_packets:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x3E294, 0x4
.globl cold_wave_targets
cold_wave_targets:
    .incbin "orig/psx-jp/MAGIC/REIKI.BIN", 0x3E298, 0x4
