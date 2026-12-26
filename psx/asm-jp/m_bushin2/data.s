# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_bushin2 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x0, 0x8

# @data m_bushin2 801B378C omnislash_textures
.section .data.omnislash_textures, "aw", @progbits
.globl omnislash_textures
omnislash_textures:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x378C, 0x24F9C
.globl omnislash_spark_frame_count
omnislash_spark_frame_count:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x28728, 0xC8
.globl omnislash_dust_frame_count
omnislash_dust_frame_count:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x287F0, 0x210
.globl omnislash_battle_data
omnislash_battle_data:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x28A00, 0x2654
.globl omnislash_over
omnislash_over:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B054, 0x4
.globl omnislash_packet_buffers
omnislash_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B058, 0x4
    .word omnislash_textures
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B060, 0xA
.globl D_801DB06A
D_801DB06A:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B06A, 0x10
.globl D_801DB07A
D_801DB07A:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B07A, 0x6
.globl omnislash_streak_request
omnislash_streak_request:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B080, 0x18
.globl D_801DB098
D_801DB098:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B098, 0x10
.globl omnislash_glow_ray_request
omnislash_glow_ray_request:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0A8, 0x10
.globl omnislash_glow_ray_scale
omnislash_glow_ray_scale:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0B8, 0x14
.globl D_801DB0CC
D_801DB0CC:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0CC, 0xE
.globl D_801DB0DA
D_801DB0DA:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0DA, 0x6
.globl omnislash_leap_ray_scale
omnislash_leap_ray_scale:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0E0, 0x4
.globl D_801DB0E4
D_801DB0E4:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0E4, 0x10
.globl D_801DB0F4
D_801DB0F4:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0F4, 0x4
.globl omnislash_rush_streak_request
omnislash_rush_streak_request:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B0F8, 0x14
.globl D_801DB10C
D_801DB10C:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B10C, 0xC
.globl omnislash_backdrop_light
omnislash_backdrop_light:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B118, 0x8
.globl D_801DB120
D_801DB120:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B120, 0x1
.globl D_801DB121
D_801DB121:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B121, 0x1
.globl D_801DB122
D_801DB122:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B122, 0x6
.globl omnislash_glow_request
omnislash_glow_request:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B128, 0x10
.globl omnislash_glow_count
omnislash_glow_count:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B138, 0xE
.globl D_801DB146
D_801DB146:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B146, 0xE
.globl D_801DB154
D_801DB154:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B154, 0xC
.globl D_801DB160
D_801DB160:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B160, 0x16
.globl D_801DB176
D_801DB176:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B176, 0x6
.globl omnislash_aura_scale
omnislash_aura_scale:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B17C, 0x4
.globl D_801DB180
D_801DB180:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B180, 0x4
.globl D_801DB184
D_801DB184:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B184, 0x8
.globl omnislash_aura_light
omnislash_aura_light:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B18C, 0xE
.globl D_801DB19A
D_801DB19A:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B19A, 0x8
.globl D_801DB1A2
D_801DB1A2:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1A2, 0x6
.globl omnislash_leap_ring_scale
omnislash_leap_ring_scale:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1A8, 0x8
.globl D_801DB1B0
D_801DB1B0:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1B0, 0x12
.globl D_801DB1C2
D_801DB1C2:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1C2, 0x8
.globl D_801DB1CA
D_801DB1CA:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1CA, 0x6
.globl omnislash_target_ring_scale
omnislash_target_ring_scale:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1D0, 0x8
.globl D_801DB1D8
D_801DB1D8:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1D8, 0x12
.globl D_801DB1EA
D_801DB1EA:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1EA, 0x6
.globl omnislash_leap_glow_fade
omnislash_leap_glow_fade:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1F0, 0x2
.globl omnislash_flash_light
omnislash_flash_light:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1F2, 0x2
.globl omnislash_blow_starts
omnislash_blow_starts:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B1F4, 0x20
.globl omnislash_blow_lands
omnislash_blow_lands:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B214, 0x20
.globl omnislash_cut_sizes
omnislash_cut_sizes:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B234, 0x1C
.globl D_801DB250
D_801DB250:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B250, 0x4
.globl omnislash_cut_turns
omnislash_cut_turns:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B254, 0x20
.globl omnislash_spark_sizes
omnislash_spark_sizes:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B274, 0x20
.globl omnislash_spark_times
omnislash_spark_times:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B294, 0x20
.globl omnislash_streak_counts
omnislash_streak_counts:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2B4, 0x1C
.globl D_801DB2D0
D_801DB2D0:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2D0, 0x4
.globl omnislash_ring_sizes
omnislash_ring_sizes:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2D4, 0x20
.globl omnislash_stage_colours
omnislash_stage_colours:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2F4, 0x2
.globl D_801DB2F6
D_801DB2F6:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2F6, 0x2
.globl D_801DB2F8
D_801DB2F8:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B2F8, 0x56
.globl omnislash_blow_number
omnislash_blow_number:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B34E, 0x2
.globl omnislash_frames_to_hit
omnislash_frames_to_hit:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B350, 0x4
.globl omnislash_backdrop_matrix
omnislash_backdrop_matrix:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B354, 0x14
.globl D_801DB368
D_801DB368:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B368, 0x4
.globl D_801DB36C
D_801DB36C:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B36C, 0x4
.globl D_801DB370
D_801DB370:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B370, 0x4
.globl omnislash_target_place
omnislash_target_place:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B374, 0x2
.globl D_801DB376
D_801DB376:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B376, 0x2
.globl D_801DB378
D_801DB378:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B378, 0x4
.globl omnislash_stand_place
omnislash_stand_place:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B37C, 0x2
.globl D_801DB37E
D_801DB37E:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B37E, 0x2
.globl D_801DB380
D_801DB380:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B380, 0x4
.globl omnislash_actor_turn
omnislash_actor_turn:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B384, 0x4
.globl omnislash_target
omnislash_target:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x2B388, 0x18004
.globl omnislash_packet_pointer
omnislash_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x4338C, 0x4
.globl omnislash_target_mask
omnislash_target_mask:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x43390, 0x4
.globl omnislash_actor
omnislash_actor:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x43394, 0x4
.globl omnislash_targets_center
omnislash_targets_center:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x43398, 0x8
.globl omnislash_rush_streaks
omnislash_rush_streaks:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x433A0, 0x1900
.globl omnislash_rush_streak_index
omnislash_rush_streak_index:
    .incbin "orig/psx-jp/MAGIC/BUSHIN2.BIN", 0x44CA0, 0x4
