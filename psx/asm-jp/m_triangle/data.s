# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_triangle 801B13BC triangle_attack_textures
.section .data.triangle_attack_textures, "aw", @progbits
.globl triangle_attack_textures
triangle_attack_textures:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x13BC, 0x21D08
.globl D_801D30C4
D_801D30C4:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230C4, 0x1
.globl D_801D30C5
D_801D30C5:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230C5, 0x1
.globl D_801D30C6
D_801D30C6:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230C6, 0x2
.globl D_801D30C8
D_801D30C8:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230C8, 0x4
.globl triangle_attack_burst_animations
triangle_attack_burst_animations:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230CC, 0x1E
.globl D_801D30EA
D_801D30EA:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230EA, 0x6
.globl triangle_attack_light_turn
triangle_attack_light_turn:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230F0, 0x8
.globl triangle_attack_pyramid_brightness
triangle_attack_pyramid_brightness:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x230F8, 0xE
.globl D_801D3106
D_801D3106:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23106, 0x10
.globl D_801D3116
D_801D3116:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23116, 0x6
.globl triangle_attack_pyramid_body_models
triangle_attack_pyramid_body_models:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x2311C, 0x22
.globl D_801D313E
D_801D313E:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x2313E, 0xE
.globl D_801D314C
D_801D314C:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x2314C, 0x4
.globl triangle_attack_bolt_animations
triangle_attack_bolt_animations:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23150, 0x8
.globl triangle_attack_ground_brightness
triangle_attack_ground_brightness:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23158, 0x4
.globl triangle_attack_ground_scale
triangle_attack_ground_scale:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x2315C, 0x1A
.globl D_801D3176
D_801D3176:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23176, 0x6
.globl triangle_attack_ground_models
triangle_attack_ground_models:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x2317C, 0x18
.globl D_801D3194
D_801D3194:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23194, 0x4
.globl triangle_attack_bolt_directions
triangle_attack_bolt_directions:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x23198, 0x28
.globl triangle_attack_packet_buffers
triangle_attack_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x231C0, 0x18000
.globl triangle_attack_packet_pointer
triangle_attack_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/TRIANGLE.BIN", 0x3B1C0, 0x4
