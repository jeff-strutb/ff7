# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_brizag2 801B5938 ice3_all_textures
.section .data.ice3_all_textures, "aw", @progbits
.globl ice3_all_textures
ice3_all_textures:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x5938, 0x20520
.globl ice3_all_shard_model
ice3_all_shard_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x25E58, 0x144
.globl ice3_all_block_model
ice3_all_block_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x25F9C, 0x1424
.globl ice3_all_ground_model
ice3_all_ground_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x273C0, 0x13DC
.globl ice3_all_wave_model
ice3_all_wave_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x2879C, 0x694
.globl ice3_all_ribbon_colours
ice3_all_ribbon_colours:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28E30, 0x4
.globl D_801D8E34
D_801D8E34:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28E34, 0x4
.globl D_801D8E38
D_801D8E38:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28E38, 0x4
.globl D_801D8E3C
D_801D8E3C:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28E3C, 0x74
.globl ice3_all_ribbon_starts
ice3_all_ribbon_starts:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28EB0, 0x4
.globl D_801D8EB4
D_801D8EB4:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x28EB4, 0x23C
.globl ice3_all_light_pictures
ice3_all_light_pictures:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x290F0, 0x8
.globl D_801D90F8
D_801D90F8:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x290F8, 0x7C
.globl D_801D9174
D_801D9174:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29174, 0x74
.globl ice3_all_puff_up
ice3_all_puff_up:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x291E8, 0x10
.globl ice3_all_sinking_cloud_request
ice3_all_sinking_cloud_request:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x291F8, 0x8
.globl D_801D9200
D_801D9200:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29200, 0xC
.globl D_801D920C
D_801D920C:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x2920C, 0x4
.globl ice3_all_spreading_cloud_request
ice3_all_spreading_cloud_request:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29210, 0x8
.globl D_801D9218
D_801D9218:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29218, 0x4
.globl ice3_all_shard_turns_x
ice3_all_shard_turns_x:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x2921C, 0xC
.globl ice3_all_shard_turns_y
ice3_all_shard_turns_y:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29228, 0xC
.globl ice3_all_volley_frames
ice3_all_volley_frames:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29234, 0xC
.globl ice3_all_volley_flight_frames
ice3_all_volley_flight_frames:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29240, 0xC
.globl ice3_all_volley_turns_x
ice3_all_volley_turns_x:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x2924C, 0xC
.globl ice3_all_volley_turns_y
ice3_all_volley_turns_y:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29258, 0xC
.globl ice3_all_packet_buffer_first
ice3_all_packet_buffer_first:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x29264, 0x8800
.globl ice3_all_packet_buffer_second
ice3_all_packet_buffer_second:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x31A64, 0x8800
.globl ice3_all_next_packet
ice3_all_next_packet:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A264, 0x4
.globl ice3_all_packet_task
ice3_all_packet_task:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A268, 0x4
.globl ice3_all_targets
ice3_all_targets:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A26C, 0x4
.globl ice3_all_targets_middle
ice3_all_targets_middle:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A270, 0x4
.globl D_801EA274
D_801EA274:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A274, 0x4
.globl ice3_all_cleared_at_start
ice3_all_cleared_at_start:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A278, 0x4
.globl ice3_all_block_pieces
ice3_all_block_pieces:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3A27C, 0x2800
.globl ice3_all_ground_pieces
ice3_all_ground_pieces:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3CA7C, 0x1E00
.globl ice3_all_clouds
ice3_all_clouds:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3E87C, 0x6
.globl D_801EE882
D_801EE882:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3E882, 0x6
.globl D_801EE888
D_801EE888:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3E888, 0x2
.globl D_801EE88A
D_801EE88A:
    .incbin "orig/psx-jp/MAGIC/BRIZAG2.BIN", 0x3E88A, 0xDD2
