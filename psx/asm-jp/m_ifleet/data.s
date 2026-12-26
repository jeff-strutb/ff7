# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_ifleet 801B3CF0 ifrit_textures
.section .data.ifrit_textures, "aw", @progbits
.globl ifrit_textures
ifrit_textures:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x3CF0, 0x205A0
.globl D_801D4290
D_801D4290:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x24290, 0x55D0
.globl D_801D9860
D_801D9860:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x29860, 0x3928
.globl ifrit_data
ifrit_data:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x2D188, 0x12D3C
.globl ifrit_flame_steps
ifrit_flame_steps:
    .word ifrit_textures
.globl ifrit_summon_turn
ifrit_summon_turn:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x3FEC8, 0x2
.globl D_801EFECA
D_801EFECA:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x3FECA, 0x6
.globl ifrit_camera_script_one
ifrit_camera_script_one:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x3FED0, 0xE8
.globl ifrit_camera_script_other
ifrit_camera_script_other:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x3FFB8, 0xF0
.globl ifrit_billboard_matrix
ifrit_billboard_matrix:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400A8, 0x8
.globl D_801F00B0
D_801F00B0:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400B0, 0x8
.globl D_801F00B8
D_801F00B8:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400B8, 0x8
.globl D_801F00C0
D_801F00C0:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400C0, 0x4
.globl D_801F00C4
D_801F00C4:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400C4, 0x4
.globl ifrit_opening_flame_request
ifrit_opening_flame_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400C8, 0x10
.globl ifrit_backdrop_request
ifrit_backdrop_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400D8, 0x10
.globl ifrit_opening_flame_size
ifrit_opening_flame_size:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400E8, 0x8
.globl D_801F00F0
D_801F00F0:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400F0, 0x8
.globl D_801F00F8
D_801F00F8:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x400F8, 0x10
.globl ifrit_flame_shapes
ifrit_flame_shapes:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40108, 0x24
.globl ifrit_column_request
ifrit_column_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4012C, 0xA
.globl D_801F0136
D_801F0136:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40136, 0x6
.globl ifrit_column_matrix
ifrit_column_matrix:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4013C, 0x8
.globl D_801F0144
D_801F0144:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40144, 0x8
.globl D_801F014C
D_801F014C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4014C, 0x10
.globl ifrit_turning_flames_request
ifrit_turning_flames_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4015C, 0xA
.globl D_801F0166
D_801F0166:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40166, 0x8
.globl D_801F016E
D_801F016E:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4016E, 0x6
.globl ifrit_puff_request
ifrit_puff_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40174, 0xA
.globl D_801F017E
D_801F017E:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4017E, 0x6
.globl ifrit_puff_matrix
ifrit_puff_matrix:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40184, 0x8
.globl D_801F018C
D_801F018C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4018C, 0x8
.globl D_801F0194
D_801F0194:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40194, 0x4
.globl D_801F0198
D_801F0198:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40198, 0x4
.globl D_801F019C
D_801F019C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4019C, 0x4
.globl D_801F01A0
D_801F01A0:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401A0, 0x4
.globl ifrit_rush_request
ifrit_rush_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401A4, 0x20
.globl D_801F01C4
D_801F01C4:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401C4, 0x4
.globl D_801F01C8
D_801F01C8:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401C8, 0x4
.globl D_801F01CC
D_801F01CC:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401CC, 0x4
.globl D_801F01D0
D_801F01D0:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401D0, 0x4
.globl ifrit_pillar_request
ifrit_pillar_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401D4, 0xC
.globl ifrit_pillar_pictures
ifrit_pillar_pictures:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x401E0, 0x2C
.globl D_801F020C
D_801F020C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4020C, 0x4
.globl D_801F0210
D_801F0210:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40210, 0x8
.globl D_801F0218
D_801F0218:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40218, 0x4
.globl D_801F021C
D_801F021C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4021C, 0x4
.globl D_801F0220
D_801F0220:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40220, 0x4
.globl ifrit_wave_strips
ifrit_wave_strips:
    .word ifrit_textures
.globl ifrit_cover_dots_area
ifrit_cover_dots_area:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40228, 0x8
.globl ifrit_cover_dots
ifrit_cover_dots:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40230, 0x4
.globl ifrit_place
ifrit_place:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40234, 0x2
.globl D_801F0236
D_801F0236:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40236, 0x2
.globl D_801F0238
D_801F0238:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40238, 0x4
.globl ifrit_place_work
ifrit_place_work:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4023C, 0xE
.globl D_801F024A
D_801F024A:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4024A, 0x6
.globl ifrit_gathering_fire_turn
ifrit_gathering_fire_turn:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40250, 0x4
.globl D_801F0254
D_801F0254:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40254, 0x4
.globl ifrit_gathering_fire_scale
ifrit_gathering_fire_scale:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40258, 0x8
.globl D_801F0260
D_801F0260:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40260, 0x8
.globl ifrit_gathering_fire_matrix
ifrit_gathering_fire_matrix:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40268, 0x14
.globl D_801F027C
D_801F027C:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4027C, 0x4
.globl D_801F0280
D_801F0280:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40280, 0x4
.globl D_801F0284
D_801F0284:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40284, 0x4
.globl ifrit_gathering_fire_work
ifrit_gathering_fire_work:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40288, 0x4
.globl ifrit_ring_request
ifrit_ring_request:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x4028C, 0xA
.globl D_801F0296
D_801F0296:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x40296, 0x26
.globl ifrit_ring_work
ifrit_ring_work:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402BC, 0xC
.globl D_801F02C8
D_801F02C8:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402C8, 0x4
.globl ifrit_breath_work
ifrit_breath_work:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402CC, 0x4
.globl ifrit_breath_ways
ifrit_breath_ways:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402D0, 0x2
.globl D_801F02D2
D_801F02D2:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402D2, 0x2
.globl D_801F02D4
D_801F02D4:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402D4, 0xC
.globl ifrit_mouth_offset
ifrit_mouth_offset:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402E0, 0x8
.globl ifrit_mouth_work
ifrit_mouth_work:
    .incbin "orig/psx-jp/MAGIC/IFLEET.BIN", 0x402E8, 0x4
