# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_seija 801B0DE8 doom_of_the_living_textures
.section .data.doom_of_the_living_textures, "aw", @progbits
.globl doom_of_the_living_textures
doom_of_the_living_textures:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0xDE8, 0x12120
.globl doom_of_the_living_ring_model_second
doom_of_the_living_ring_model_second:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x12F08, 0x5E4
.globl doom_of_the_living_ring_model_first
doom_of_the_living_ring_model_first:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x134EC, 0x73C
.globl doom_of_the_living_movements
doom_of_the_living_movements:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x13C28, 0x384C
.globl doom_of_the_living_rising_light_request
doom_of_the_living_rising_light_request:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17474, 0x4
.globl D_801C7478
D_801C7478:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17478, 0x1
.globl D_801C7479
D_801C7479:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17479, 0x1
.globl D_801C747A
D_801C747A:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1747A, 0x6
.globl doom_of_the_living_rising_light_animations
doom_of_the_living_rising_light_animations:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17480, 0x10
.globl doom_of_the_living_burst_request
doom_of_the_living_burst_request:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17490, 0x8
.globl D_801C7498
D_801C7498:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17498, 0x4
.globl doom_of_the_living_burst_animations
doom_of_the_living_burst_animations:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1749C, 0x10
.globl D_801C74AC
D_801C74AC:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174AC, 0x1
.globl D_801C74AD
D_801C74AD:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174AD, 0x1
.globl D_801C74AE
D_801C74AE:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174AE, 0x2
.globl D_801C74B0
D_801C74B0:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174B0, 0xE
.globl D_801C74BE
D_801C74BE:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174BE, 0x8
.globl D_801C74C6
D_801C74C6:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174C6, 0x6
.globl doom_of_the_living_blow_frames
doom_of_the_living_blow_frames:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174CC, 0x20
.globl doom_of_the_living_hit_frames
doom_of_the_living_hit_frames:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x174EC, 0x1E
.globl doom_of_the_living_blow
doom_of_the_living_blow:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1750A, 0x2
.globl doom_of_the_living_hit_countdown
doom_of_the_living_hit_countdown:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1750C, 0x4
.globl doom_of_the_living_work_place
doom_of_the_living_work_place:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17510, 0x2
.globl D_801C7512
D_801C7512:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17512, 0x6
.globl doom_of_the_living_strike_place
doom_of_the_living_strike_place:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17518, 0x2
.globl D_801C751A
D_801C751A:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1751A, 0x2
.globl D_801C751C
D_801C751C:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x1751C, 0x4
.globl doom_of_the_living_target
doom_of_the_living_target:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17520, 0x4
.globl doom_of_the_living_attacker
doom_of_the_living_attacker:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17524, 0x4
.globl doom_of_the_living_packet_buffers
doom_of_the_living_packet_buffers:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x17528, 0x10000
.globl doom_of_the_living_packet_pointer
doom_of_the_living_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x27528, 0x4
.globl doom_of_the_living_targets
doom_of_the_living_targets:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x2752C, 0x4
.globl doom_of_the_living_centre
doom_of_the_living_centre:
    .incbin "orig/psx-jp/MAGIC/SEIJA.BIN", 0x27530, 0x8
