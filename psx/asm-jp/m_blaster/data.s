# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_blaster 801B1A58 blaster_textures
.section .data.blaster_textures, "aw", @progbits
.globl blaster_textures
blaster_textures:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x1A58, 0x20618
.globl blaster_charge_model
blaster_charge_model:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x22070, 0x7A4
.globl blaster_charge_turning_model
blaster_charge_turning_model:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x22814, 0x7A4
.globl blaster_shot_model_first
blaster_shot_model_first:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x22FB8, 0xFA4
.globl blaster_shot_model_second
blaster_shot_model_second:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x23F5C, 0xFA4
.globl blaster_shot_model_third
blaster_shot_model_third:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x24F00, 0x3A8
.globl blaster_fireball_model
blaster_fireball_model:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x252A8, 0x3E38
.globl blaster_flash_model
blaster_flash_model:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x290E0, 0x7C8
.globl D_801D98A8
D_801D98A8:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298A8, 0x4
.globl blaster_explosion_animations
blaster_explosion_animations:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298AC, 0xC
.globl blaster_ring_turn
blaster_ring_turn:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298B8, 0x12
.globl D_801D98CA
D_801D98CA:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298CA, 0x6
.globl blaster_charge_brightness
blaster_charge_brightness:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298D0, 0xE
.globl D_801D98DE
D_801D98DE:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298DE, 0xA
.globl D_801D98E8
D_801D98E8:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298E8, 0x1
.globl D_801D98E9
D_801D98E9:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298E9, 0x1
.globl D_801D98EA
D_801D98EA:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298EA, 0x2
.globl D_801D98EC
D_801D98EC:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298EC, 0x4
.globl blaster_flash_request
blaster_flash_request:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x298F0, 0x10
.globl blaster_trail_ring_turn
blaster_trail_ring_turn:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29900, 0x12
.globl D_801D9912
D_801D9912:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29912, 0x6
.globl blaster_beam_brightness
blaster_beam_brightness:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29918, 0xE
.globl D_801D9926
D_801D9926:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29926, 0x6
.globl blaster_beam_turn
blaster_beam_turn:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2992C, 0x8
.globl blaster_shot_brightness
blaster_shot_brightness:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29934, 0x4
.globl blaster_shot_size
blaster_shot_size:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29938, 0x1A
.globl D_801D9952
D_801D9952:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29952, 0xA
.globl D_801D995C
D_801D995C:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2995C, 0x1
.globl D_801D995D
D_801D995D:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2995D, 0x1
.globl D_801D995E
D_801D995E:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2995E, 0x2
.globl D_801D9960
D_801D9960:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29960, 0x4
.globl blaster_shot_turn
blaster_shot_turn:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29964, 0x8
.globl blaster_fireball_request
blaster_fireball_request:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2996C, 0x10
.globl blaster_fireball_shapes
blaster_fireball_shapes:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x2997C, 0x28
.globl D_801D99A4
D_801D99A4:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299A4, 0x4
.globl blaster_muzzle_flash_turn
blaster_muzzle_flash_turn:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299A8, 0x12
.globl D_801D99BA
D_801D99BA:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299BA, 0x6
.globl blaster_ring_size
blaster_ring_size:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299C0, 0x4
.globl D_801D99C4
D_801D99C4:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299C4, 0x4
.globl D_801D99C8
D_801D99C8:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299C8, 0x8
.globl blaster_charge_size
blaster_charge_size:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299D0, 0x4
.globl D_801D99D4
D_801D99D4:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299D4, 0x4
.globl D_801D99D8
D_801D99D8:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299D8, 0x8
.globl blaster_shot_place
blaster_shot_place:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299E0, 0x2
.globl D_801D99E2
D_801D99E2:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299E2, 0x2
.globl D_801D99E4
D_801D99E4:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299E4, 0x4
.globl blaster_explosion_angle
blaster_explosion_angle:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299E8, 0x4
.globl blaster_way_matrix
blaster_way_matrix:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x299EC, 0x14
.globl D_801D9A00
D_801D9A00:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29A00, 0x4
.globl D_801D9A04
D_801D9A04:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29A04, 0x4
.globl D_801D9A08
D_801D9A08:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29A08, 0x4
.globl blaster_packet_buffers
blaster_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x29A0C, 0x10000
.globl blaster_next_packet
blaster_next_packet:
    .incbin "orig/psx-jp/MAGIC/BLASTER.BIN", 0x39A0C, 0x4
