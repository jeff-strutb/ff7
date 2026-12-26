# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_rocket 801B1800 rocket_textures
.section .data.rocket_textures, "aw", @progbits
.globl rocket_textures
rocket_textures:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x1800, 0x20828
.globl rocket_dome_first_shape
rocket_dome_first_shape:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x22028, 0x1DA4
.globl rocket_dome_last_shape
rocket_dome_last_shape:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x23DCC, 0x1DA0
.globl rocket_dome_model
rocket_dome_model:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x25B6C, 0x1DA4
.globl rocket_dome_shell_model
rocket_dome_shell_model:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x27910, 0x144
.globl rocket_dome_shade_model
rocket_dome_shade_model:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x27A54, 0x72C
.globl rocket_black_smoke_picture_count
rocket_black_smoke_picture_count:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28180, 0x39C
.globl D_801D851C
D_801D851C:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2851C, 0x4
.globl rocket_smoke_animations
rocket_smoke_animations:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28520, 0x10
.globl rocket_smoke_sizes
rocket_smoke_sizes:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28530, 0xC
.globl D_801D853C
D_801D853C:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2853C, 0x1
.globl D_801D853D
D_801D853D:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2853D, 0x1
.globl D_801D853E
D_801D853E:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2853E, 0x2
.globl D_801D8540
D_801D8540:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28540, 0x4
.globl rocket_scale
rocket_scale:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28544, 0x10
.globl rocket_request
rocket_request:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28554, 0x10
.globl rocket_model_turn
rocket_model_turn:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28564, 0x10
.globl D_801D8574
D_801D8574:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28574, 0x8
.globl D_801D857C
D_801D857C:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2857C, 0x1
.globl D_801D857D
D_801D857D:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2857D, 0x1
.globl D_801D857E
D_801D857E:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2857E, 0x1
.globl D_801D857F
D_801D857F:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2857F, 0x1
.globl D_801D8580
D_801D8580:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28580, 0x4
.globl rocket_ring_turn
rocket_ring_turn:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28584, 0x12
.globl D_801D8596
D_801D8596:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x28596, 0x6
.globl rocket_dome_light
rocket_dome_light:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x2859C, 0x4
    .word rocket_dome_model
.globl D_801D85A4
D_801D85A4:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x285A4, 0x6
.globl D_801D85AA
D_801D85AA:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x285AA, 0xA
.globl rocket_packet_buffers
rocket_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x285B4, 0x18000
.globl rocket_packets
rocket_packets:
    .incbin "orig/psx-jp/MAGIC/ROCKET.BIN", 0x405B4, 0x4
