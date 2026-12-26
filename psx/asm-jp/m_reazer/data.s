# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_reazer 801B001C D_801B001C
.section .data.D_801B001C, "aw", @progbits
.globl D_801B001C
D_801B001C:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x1C, 0x18

# @data m_reazer 801B2090 laser_skill_textures
.section .data.laser_skill_textures, "aw", @progbits
.globl laser_skill_textures
laser_skill_textures:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x2090, 0x85D4
.globl laser_skill_forward
laser_skill_forward:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0xA664, 0x18
.globl D_801BA67C
D_801BA67C:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0xA67C, 0x4
.globl laser_skill_packet_buffer_0
laser_skill_packet_buffer_0:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0xA680, 0xC000
.globl laser_skill_packet_buffer_1
laser_skill_packet_buffer_1:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x16680, 0xC000
.globl laser_skill_packets
laser_skill_packets:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22680, 0x4
.globl laser_skill_packet_task
laser_skill_packet_task:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22684, 0x4
.globl laser_skill_target
laser_skill_target:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22688, 0x4
.globl laser_skill_attacker
laser_skill_attacker:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x2268C, 0x4
.globl laser_skill_end_timer
laser_skill_end_timer:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22690, 0x4
.globl laser_skill_start
laser_skill_start:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22694, 0x2
.globl D_801D2696
D_801D2696:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22696, 0x2
.globl D_801D2698
D_801D2698:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22698, 0x4
.globl laser_skill_start_radius
laser_skill_start_radius:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x2269C, 0x8
.globl laser_skill_arrivals
laser_skill_arrivals:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226A4, 0x4
.globl laser_skill_extra_passes
laser_skill_extra_passes:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226A8, 0x4
.globl laser_skill_beams
laser_skill_beams:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226AC, 0x24
.globl D_801D26D0
D_801D26D0:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226D0, 0x8
.globl D_801D26D8
D_801D26D8:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226D8, 0x2
.globl D_801D26DA
D_801D26DA:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226DA, 0x2
.globl D_801D26DC
D_801D26DC:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226DC, 0x2
.globl D_801D26DE
D_801D26DE:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226DE, 0x1A
.globl D_801D26F8
D_801D26F8:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x226F8, 0x20
.globl D_801D2718
D_801D2718:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22718, 0x4
.globl D_801D271C
D_801D271C:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x2271C, 0x4
.globl D_801D2720
D_801D2720:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x22720, 0xA
.globl D_801D272A
D_801D272A:
    .incbin "orig/psx-jp/MAGIC/REAZER.BIN", 0x2272A, 0x1122
