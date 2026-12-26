# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_pink 801B12EC pink_hearts_textures
.section .data.pink_hearts_textures, "aw", @progbits
.globl pink_hearts_textures
pink_hearts_textures:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x12EC, 0x1873C
.globl pink_hearts_splash_frames
pink_hearts_splash_frames:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19A28, 0x124
.globl pink_hearts_done
pink_hearts_done:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B4C, 0xC
.globl D_801C9B58
D_801C9B58:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B58, 0x8
.globl D_801C9B60
D_801C9B60:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B60, 0x8
.globl pink_swirl_light
pink_swirl_light:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B68, 0x8
.globl D_801C9B70
D_801C9B70:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B70, 0x4
.globl D_801C9B74
D_801C9B74:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B74, 0x12
.globl D_801C9B86
D_801C9B86:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B86, 0x6
.globl pink_particle_request
pink_particle_request:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B8C, 0xC
.globl pink_particle_animations
pink_particle_animations:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19B98, 0x12
.globl D_801C9BAA
D_801C9BAA:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19BAA, 0x6
.globl pink_target_light_turn
pink_target_light_turn:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19BB0, 0x8
.globl pink_screen_light
pink_screen_light:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19BB8, 0x18
.globl pink_hearts_packet_buffers
pink_hearts_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x19BD0, 0x18000
.globl pink_hearts_packet_pointer
pink_hearts_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BD0, 0x4
.globl pink_hearts_targets
pink_hearts_targets:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BD4, 0x4
.globl pink_rings
pink_rings:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BD8, 0x2
.globl D_801E1BDA
D_801E1BDA:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BDA, 0x2
.globl D_801E1BDC
D_801E1BDC:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BDC, 0x2
.globl D_801E1BDE
D_801E1BDE:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x31BDE, 0x63A
.globl pink_particles
pink_particles:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x32218, 0x12C0
.globl pink_particle_number
pink_particle_number:
    .incbin "orig/psx-jp/MAGIC/PINK.BIN", 0x334D8, 0x4
