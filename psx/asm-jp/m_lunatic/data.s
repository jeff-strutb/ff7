# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_lunatic 801B0E10 lunatic_high_textures
.section .data.lunatic_high_textures, "aw", @progbits
.globl lunatic_high_textures
lunatic_high_textures:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0xE10, 0x181E8
.globl lunatic_high_outer_ring_model
lunatic_high_outer_ring_model:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x18FF8, 0x374
.globl lunatic_high_inner_ring_model
lunatic_high_inner_ring_model:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1936C, 0x374
.globl lunatic_high_data
lunatic_high_data:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x196E0, 0xCE8
.globl D_801CA3C8
D_801CA3C8:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3C8, 0x8
.globl D_801CA3D0
D_801CA3D0:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3D0, 0x1
.globl D_801CA3D1
D_801CA3D1:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3D1, 0x1
.globl D_801CA3D2
D_801CA3D2:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3D2, 0x2
.globl D_801CA3D4
D_801CA3D4:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3D4, 0x4
.globl lunatic_high_first_packet_buffer
lunatic_high_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x1A3D8, 0xC000
.globl lunatic_high_second_packet_buffer
lunatic_high_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x263D8, 0xC000
.globl lunatic_high_packet_pointer
lunatic_high_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323D8, 0x4
.globl lunatic_high_packet_task
lunatic_high_packet_task:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323DC, 0x4
.globl lunatic_high_targets
lunatic_high_targets:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323E0, 0x4
.globl lunatic_high_target
lunatic_high_target:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323E4, 0x4
.globl lunatic_high_attacker
lunatic_high_attacker:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323E8, 0x4
.globl lunatic_high_dust
lunatic_high_dust:
    .incbin "orig/psx-jp/MAGIC/LUNATIC.BIN", 0x323EC, 0x5DC0
