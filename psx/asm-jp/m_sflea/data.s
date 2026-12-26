# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_sflea 801B1E10 shadow_flare_textures
.section .data.shadow_flare_textures, "aw", @progbits
.globl shadow_flare_textures
shadow_flare_textures:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x1E10, 0x209C0
.globl shadow_flare_model
shadow_flare_model:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x227D0, 0x1224
.globl shadow_flare_second_model
shadow_flare_second_model:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x239F4, 0x254
.globl shadow_flare_flicker_pictures
shadow_flare_flicker_pictures:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C48, 0x1C
.globl D_801D3C64
D_801D3C64:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C64, 0x1
.globl D_801D3C65
D_801D3C65:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C65, 0x1
.globl D_801D3C66
D_801D3C66:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C66, 0x2
.globl D_801D3C68
D_801D3C68:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C68, 0x8
.globl D_801D3C70
D_801D3C70:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C70, 0x1
.globl D_801D3C71
D_801D3C71:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C71, 0x1
.globl D_801D3C72
D_801D3C72:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C72, 0x2
.globl D_801D3C74
D_801D3C74:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C74, 0xC
.globl D_801D3C80
D_801D3C80:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C80, 0x4
.globl shadow_flare_light_request
shadow_flare_light_request:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C84, 0x4
.globl D_801D3C88
D_801D3C88:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C88, 0x1
.globl D_801D3C89
D_801D3C89:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C89, 0x1
.globl D_801D3C8A
D_801D3C8A:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C8A, 0x2
.globl D_801D3C8C
D_801D3C8C:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C8C, 0x4
.globl shadow_flare_orb_angles
shadow_flare_orb_angles:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23C90, 0x60
.globl shadow_flare_orb_second_angles
shadow_flare_orb_second_angles:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23CF0, 0x60
.globl shadow_flare_first_packet_buffer
shadow_flare_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x23D50, 0xC000
.globl shadow_flare_second_packet_buffer
shadow_flare_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x2FD50, 0xC000
.globl shadow_flare_packets
shadow_flare_packets:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD50, 0x4
.globl shadow_flare_buffer_task
shadow_flare_buffer_task:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD54, 0x4
.globl shadow_flare_target
shadow_flare_target:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD58, 0x4
.globl shadow_flare_flash
shadow_flare_flash:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD5C, 0x1
.globl D_801EBD5D
D_801EBD5D:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD5D, 0x1
.globl D_801EBD5E
D_801EBD5E:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD5E, 0x1
.globl D_801EBD5F
D_801EBD5F:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD5F, 0x1
.globl D_801EBD60
D_801EBD60:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD60, 0x4
.globl shadow_flare_saved_colours
shadow_flare_saved_colours:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD64, 0x2
.globl D_801EBD66
D_801EBD66:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD66, 0x2
.globl D_801EBD68
D_801EBD68:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD68, 0x1
.globl D_801EBD69
D_801EBD69:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD69, 0x1
.globl D_801EBD6A
D_801EBD6A:
    .incbin "orig/psx-jp/MAGIC/SFLEA.BIN", 0x3BD6A, 0x4A
