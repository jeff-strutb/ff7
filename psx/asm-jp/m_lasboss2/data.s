# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lasboss2 801B19FC super_nova_textures
.section .data.super_nova_textures, "aw", @progbits
.globl super_nova_textures
super_nova_textures:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x19FC, 0x1BBD4
.globl D_801CD5D0
D_801CD5D0:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5D0, 0x1
.globl D_801CD5D1
D_801CD5D1:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5D1, 0x1
.globl D_801CD5D2
D_801CD5D2:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5D2, 0x6
.globl super_nova_backdrop_turn
super_nova_backdrop_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5D8, 0x8
.globl super_nova_backdrop_animations
super_nova_backdrop_animations:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5E0, 0x8
.globl super_nova_first_shell_turn
super_nova_first_shell_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5E8, 0x12
.globl D_801CD5FA
D_801CD5FA:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D5FA, 0x6
.globl super_nova_pulse_shell_turn
super_nova_pulse_shell_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D600, 0x8
.globl super_nova_pulse_shell_request
super_nova_pulse_shell_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D608, 0x10
.globl super_nova_shrinking_light_request
super_nova_shrinking_light_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D618, 0xC
.globl super_nova_shrinking_light_turn
super_nova_shrinking_light_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D624, 0x8
.globl super_nova_shrinking_light_animations
super_nova_shrinking_light_animations:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D62C, 0x8
.globl super_nova_small_shell_turn
super_nova_small_shell_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D634, 0x12
.globl D_801CD646
D_801CD646:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D646, 0x6
.globl super_nova_staying_shell_turn
super_nova_staying_shell_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D64C, 0x8
.globl super_nova_staying_shell_request
super_nova_staying_shell_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D654, 0x10
.globl super_nova_white_shell_turn
super_nova_white_shell_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D664, 0x8
.globl super_nova_white_shell_request
super_nova_white_shell_request:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D66C, 0x14
.globl D_801CD680
D_801CD680:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D680, 0x1
.globl D_801CD681
D_801CD681:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D681, 0x1
.globl D_801CD682
D_801CD682:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D682, 0xA
.globl D_801CD68C
D_801CD68C:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D68C, 0x8
.globl D_801CD694
D_801CD694:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D694, 0x1
.globl D_801CD695
D_801CD695:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D695, 0x1
.globl D_801CD696
D_801CD696:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D696, 0x6
.globl super_nova_still_glow_turn
super_nova_still_glow_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D69C, 0xC
.globl D_801CD6A8
D_801CD6A8:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6A8, 0x1
.globl D_801CD6A9
D_801CD6A9:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6A9, 0x1
.globl D_801CD6AA
D_801CD6AA:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6AA, 0xA
.globl D_801CD6B4
D_801CD6B4:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6B4, 0x8
.globl D_801CD6BC
D_801CD6BC:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6BC, 0x1
.globl D_801CD6BD
D_801CD6BD:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6BD, 0x1
.globl D_801CD6BE
D_801CD6BE:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6BE, 0x6
.globl super_nova_bright_glow_turn
super_nova_bright_glow_turn:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6C4, 0x8
.globl super_nova_speck_matrix
super_nova_speck_matrix:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6CC, 0x20
.globl super_nova_shell_index
super_nova_shell_index:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6EC, 0x4
.globl super_nova_shell_row
super_nova_shell_row:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6F0, 0x8
.globl super_nova_picture_matrix
super_nova_picture_matrix:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D6F8, 0x14
.globl D_801CD70C
D_801CD70C:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D70C, 0x4
.globl D_801CD710
D_801CD710:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D710, 0x4
.globl D_801CD714
D_801CD714:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D714, 0x4
.globl super_nova_specks
super_nova_specks:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D718, 0x2
.globl D_801CD71A
D_801CD71A:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D71A, 0x2
.globl D_801CD71C
D_801CD71C:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D71C, 0x2
.globl D_801CD71E
D_801CD71E:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D71E, 0x2
.globl D_801CD720
D_801CD720:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1D720, 0x7C8
.globl super_nova_packet_buffers
super_nova_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x1DEE8, 0x18000
.globl super_nova_next_packet
super_nova_next_packet:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x35EE8, 0x4
.globl super_nova_display_flags
super_nova_display_flags:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x35EEC, 0x14
.globl super_nova_targets
super_nova_targets:
    .incbin "orig/psx-jp/MAGIC/LASBOSS2.BIN", 0x35F00, 0x4
