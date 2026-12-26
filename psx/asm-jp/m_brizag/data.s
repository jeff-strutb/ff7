# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_brizag 801B32C8 ice3_textures
.section .data.ice3_textures, "aw", @progbits
.globl ice3_textures
ice3_textures:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x32C8, 0xC0C0
.globl ice3_shard_model
ice3_shard_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0xF388, 0x144
.globl ice3_block_model
ice3_block_model:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0xF4CC, 0xE4
.globl ice3_sine_less_three_quarters
ice3_sine_less_three_quarters:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0xF5B0, 0x800
.globl ice3_sine_less_half
ice3_sine_less_half:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0xFDB0, 0x800
.globl ice3_sine_less_quarter
ice3_sine_less_quarter:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x105B0, 0x540
.globl ice3_ribbon_colours
ice3_ribbon_colours:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10AF0, 0x4
.globl D_801C0AF4
D_801C0AF4:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10AF4, 0x4
.globl D_801C0AF8
D_801C0AF8:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10AF8, 0x4
.globl D_801C0AFC
D_801C0AFC:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10AFC, 0x74
.globl ice3_ribbon_starts
ice3_ribbon_starts:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10B70, 0x4
.globl D_801C0B74
D_801C0B74:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10B74, 0x23C
.globl ice3_quarter_sine
ice3_quarter_sine:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x10DB0, 0x804
.globl ice3_shard_turns_x
ice3_shard_turns_x:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115B4, 0xC
.globl ice3_shard_turns_y
ice3_shard_turns_y:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115C0, 0xC
.globl ice3_volley_frames
ice3_volley_frames:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115CC, 0xC
.globl ice3_volley_flight_frames
ice3_volley_flight_frames:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115D8, 0xC
.globl ice3_volley_turns_x
ice3_volley_turns_x:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115E4, 0xC
.globl ice3_volley_turns_y
ice3_volley_turns_y:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115F0, 0xC
.globl ice3_first_packet_buffer
ice3_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x115FC, 0xC000
.globl ice3_second_packet_buffer
ice3_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x1D5FC, 0xC000
.globl ice3_next_packet
ice3_next_packet:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x295FC, 0x4
.globl ice3_packet_task
ice3_packet_task:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29600, 0x4
.globl ice3_targets
ice3_targets:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29604, 0x4
.globl ice3_targets_middle
ice3_targets_middle:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29608, 0x4
.globl D_801D960C
D_801D960C:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x2960C, 0x4
.globl ice3_pieces
ice3_pieces:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29610, 0x2
.globl D_801D9612
D_801D9612:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29612, 0x2
.globl D_801D9614
D_801D9614:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29614, 0x2
.globl D_801D9616
D_801D9616:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29616, 0x2
.globl D_801D9618
D_801D9618:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29618, 0x2
.globl D_801D961A
D_801D961A:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x2961A, 0x2
.globl D_801D961C
D_801D961C:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x2961C, 0x2
.globl D_801D961E
D_801D961E:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x2961E, 0x2
.globl D_801D9620
D_801D9620:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29620, 0x2
.globl D_801D9622
D_801D9622:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29622, 0x2
.globl D_801D9624
D_801D9624:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29624, 0x2
.globl D_801D9626
D_801D9626:
    .incbin "orig/psx-jp/MAGIC/BRIZAG.BIN", 0x29626, 0x17EA
