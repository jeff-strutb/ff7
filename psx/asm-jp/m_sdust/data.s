# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sdust 801B35D8 stardust_ray_textures
.section .data.stardust_ray_textures, "aw", @progbits
.globl stardust_ray_textures
stardust_ray_textures:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x35D8, 0x3D00
.globl stardust_ray_shooting_star_model
stardust_ray_shooting_star_model:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x72D8, 0x150
.globl stardust_ray_ring_model
stardust_ray_ring_model:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x7428, 0x5D8
.globl stardust_ray_battle_data
stardust_ray_battle_data:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x7A00, 0x17A0
.globl stardust_ray_shooting_star_way
stardust_ray_shooting_star_way:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x91A0, 0x10
.globl stardust_ray_random_numbers
stardust_ray_random_numbers:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x91B0, 0x408
.globl D_801B95B8
D_801B95B8:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95B8, 0x8
.globl D_801B95C0
D_801B95C0:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95C0, 0x8
.globl stardust_ray_steady_spinning_star_request
stardust_ray_steady_spinning_star_request:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95C8, 0x4
.globl D_801B95CC
D_801B95CC:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95CC, 0x8
.globl stardust_ray_spinning_star_request
stardust_ray_spinning_star_request:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95D4, 0x4
.globl D_801B95D8
D_801B95D8:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95D8, 0xC
.globl D_801B95E4
D_801B95E4:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95E4, 0xC
.globl D_801B95F0
D_801B95F0:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95F0, 0x8
.globl stardust_ray_first_packet_buffer
stardust_ray_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x95F8, 0x14000
.globl stardust_ray_second_packet_buffer
stardust_ray_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x1D5F8, 0x14000
.globl stardust_ray_packet_pointer
stardust_ray_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x315F8, 0x4
.globl stardust_ray_packet_buffer_task
stardust_ray_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x315FC, 0x4
.globl stardust_ray_targets
stardust_ray_targets:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31600, 0x4
.globl stardust_ray_flakes
stardust_ray_flakes:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31604, 0x2
.globl D_801E1606
D_801E1606:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31606, 0x2
.globl D_801E1608
D_801E1608:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31608, 0x2
.globl D_801E160A
D_801E160A:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3160A, 0x2
.globl D_801E160C
D_801E160C:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3160C, 0x4
.globl D_801E1610
D_801E1610:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31610, 0x2
.globl D_801E1612
D_801E1612:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31612, 0x2
.globl D_801E1614
D_801E1614:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31614, 0x2
.globl D_801E1616
D_801E1616:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31616, 0x2
.globl D_801E1618
D_801E1618:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x31618, 0x2
.globl D_801E161A
D_801E161A:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3161A, 0x10CA
.globl stardust_ray_spinning_stars
stardust_ray_spinning_stars:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326E4, 0x2
.globl D_801E26E6
D_801E26E6:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326E6, 0x2
.globl D_801E26E8
D_801E26E8:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326E8, 0x2
.globl D_801E26EA
D_801E26EA:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326EA, 0x2
.globl D_801E26EC
D_801E26EC:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326EC, 0x2
.globl D_801E26EE
D_801E26EE:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326EE, 0x2
.globl D_801E26F0
D_801E26F0:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326F0, 0x2
.globl D_801E26F2
D_801E26F2:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326F2, 0x2
.globl D_801E26F4
D_801E26F4:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326F4, 0x2
.globl D_801E26F6
D_801E26F6:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326F6, 0x2
.globl D_801E26F8
D_801E26F8:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326F8, 0x2
.globl D_801E26FA
D_801E26FA:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x326FA, 0xB2A
.globl stardust_ray_plain_stars
stardust_ray_plain_stars:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33224, 0x2
.globl D_801E3226
D_801E3226:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33226, 0x2
.globl D_801E3228
D_801E3228:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33228, 0x2
.globl D_801E322A
D_801E322A:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3322A, 0x2
.globl D_801E322C
D_801E322C:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3322C, 0x4
.globl D_801E3230
D_801E3230:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33230, 0x2
.globl D_801E3232
D_801E3232:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33232, 0x2
.globl D_801E3234
D_801E3234:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33234, 0x2
.globl D_801E3236
D_801E3236:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33236, 0x4
.globl D_801E323A
D_801E323A:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x3323A, 0xB2A
.globl stardust_ray_sky_stars
stardust_ray_sky_stars:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33D64, 0x2
.globl D_801E3D66
D_801E3D66:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33D66, 0x2
.globl D_801E3D68
D_801E3D68:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33D68, 0x2
.globl D_801E3D6A
D_801E3D6A:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x33D6A, 0x2CA
.globl stardust_ray_random_index
stardust_ray_random_index:
    .incbin "orig/psx-jp/MAGIC/SDUST.BIN", 0x34034, 0x4
