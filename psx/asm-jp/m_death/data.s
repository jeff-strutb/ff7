# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_death 801B3248 death_textures
.section .data.death_textures, "aw", @progbits
.globl death_textures
death_textures:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x3248, 0x6410
.globl death_battle_data
death_battle_data:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x9658, 0x4FBC
.globl death_blade_inner_point
death_blade_inner_point:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE614, 0x8
.globl death_blade_outer_point
death_blade_outer_point:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE61C, 0x8
.globl death_straight_way
death_straight_way:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE624, 0x10
.globl death_spreading_request
death_spreading_request:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE634, 0x8
.globl D_801BE63C
D_801BE63C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE63C, 0x8
.globl D_801BE644
D_801BE644:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE644, 0x1
.globl D_801BE645
D_801BE645:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE645, 0x1
.globl D_801BE646
D_801BE646:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE646, 0x2
.globl D_801BE648
D_801BE648:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE648, 0x4
.globl death_gathering_request
death_gathering_request:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE64C, 0x8
.globl D_801BE654
D_801BE654:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE654, 0x4
.globl death_packet_buffer_a
death_packet_buffer_a:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0xE658, 0xC000
.globl death_packet_buffer_b
death_packet_buffer_b:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x1A658, 0xC000
.globl death_packet_pointer
death_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26658, 0x4
.globl death_buffer_task
death_buffer_task:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2665C, 0x4
.globl death_targets
death_targets:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26660, 0x4
.globl death_actor
death_actor:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26664, 0x4
.globl death_reaper_place
death_reaper_place:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26668, 0x2
.globl D_801D666A
D_801D666A:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2666A, 0x2
.globl D_801D666C
D_801D666C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2666C, 0x4
.globl death_trail_newest
death_trail_newest:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26670, 0x4
.globl death_trail_oldest
death_trail_oldest:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26674, 0x4
.globl death_trail_count
death_trail_count:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26678, 0x4
.globl death_trail
death_trail:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2667C, 0x4
.globl D_801D6680
D_801D6680:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26680, 0x4
.globl D_801D6684
D_801D6684:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26684, 0x4
.globl D_801D6688
D_801D6688:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26688, 0x2
.globl D_801D668A
D_801D668A:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2668A, 0x2
.globl D_801D668C
D_801D668C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2668C, 0x1F0
.globl death_next_puff
death_next_puff:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2687C, 0x4
.globl death_puffs
death_puffs:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26880, 0x2
.globl D_801D6882
D_801D6882:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26882, 0x2
.globl D_801D6884
D_801D6884:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26884, 0x2
.globl D_801D6886
D_801D6886:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26886, 0x47A
.globl death_way
death_way:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D00, 0x4
.globl D_801D6D04
D_801D6D04:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D04, 0x4
.globl D_801D6D08
D_801D6D08:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D08, 0x8
.globl death_targets_middle
death_targets_middle:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D10, 0x4
.globl D_801D6D14
D_801D6D14:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D14, 0x4
.globl death_sweep_edges
death_sweep_edges:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D18, 0x2
.globl D_801D6D1A
D_801D6D1A:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D1A, 0x2
.globl D_801D6D1C
D_801D6D1C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D1C, 0x4
.globl D_801D6D20
D_801D6D20:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D20, 0x4
.globl D_801D6D24
D_801D6D24:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x26D24, 0x7F4
.globl death_edge_points
death_edge_points:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27518, 0x2
.globl D_801D751A
D_801D751A:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2751A, 0x2
.globl D_801D751C
D_801D751C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2751C, 0x4
.globl D_801D7520
D_801D7520:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27520, 0x4
.globl D_801D7524
D_801D7524:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27524, 0x4
.globl D_801D7528
D_801D7528:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27528, 0x4
.globl D_801D752C
D_801D752C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2752C, 0x4
.globl D_801D7530
D_801D7530:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27530, 0x4
.globl D_801D7534
D_801D7534:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27534, 0x4
.globl D_801D7538
D_801D7538:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27538, 0x4
.globl D_801D753C
D_801D753C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2753C, 0x4
.globl D_801D7540
D_801D7540:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27540, 0x4
.globl D_801D7544
D_801D7544:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27544, 0x4
.globl D_801D7548
D_801D7548:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27548, 0x4
.globl D_801D754C
D_801D754C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2754C, 0x4
.globl D_801D7550
D_801D7550:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27550, 0x4
.globl D_801D7554
D_801D7554:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27554, 0x4
.globl D_801D7558
D_801D7558:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x27558, 0x4
.globl D_801D755C
D_801D755C:
    .incbin "orig/psx-jp/MAGIC/DEATH.BIN", 0x2755C, 0x3C
