# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_scope 801B0000 D_801B0000
.section .data.D_801B0000, "aw", @progbits
.globl D_801B0000
D_801B0000:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0x0, 0x20
.globl D_801B0020
D_801B0020:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0x20, 0x4
.globl D_801B0024
D_801B0024:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0x24, 0x4

# @data m_scope 801B0DD8 scorpion_textures
.section .data.scorpion_textures, "aw", @progbits
.globl scorpion_textures
scorpion_textures:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xDD8, 0xC060
.globl scorpion_wide_beam_model
scorpion_wide_beam_model:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xCE38, 0x3E4
.globl scorpion_thin_beam_model
scorpion_thin_beam_model:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD21C, 0x6F4
.globl scorpion_laser_hit_request
scorpion_laser_hit_request:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD910, 0x8
.globl D_801BD918
D_801BD918:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD918, 0x4
.globl scorpion_beam_brightness
scorpion_beam_brightness:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD91C, 0x4
.globl scorpion_beam_request
scorpion_beam_request:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD920, 0x18
.globl scorpion_beam_way
scorpion_beam_way:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD938, 0x2
.globl D_801BD93A
D_801BD93A:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD93A, 0x2
.globl D_801BD93C
D_801BD93C:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD93C, 0x4
.globl scorpion_beam_space
scorpion_beam_space:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD940, 0x20
.globl scorpion_targets
scorpion_targets:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD960, 0x4
.globl scorpion_laser_packet_buffers
scorpion_laser_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0xD964, 0x18000
.globl scorpion_packet_pointer
scorpion_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SCOPE.BIN", 0x25964, 0x4
