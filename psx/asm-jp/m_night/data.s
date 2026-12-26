# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_night 801B25F4 nightmare_textures
.section .data.nightmare_textures, "aw", @progbits
.globl nightmare_textures
nightmare_textures:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x25F4, 0x10328
.globl nightmare_ghost_model
nightmare_ghost_model:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x1291C, 0xA34
.globl nightmare_whirl_model
nightmare_whirl_model:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13350, 0x614
.globl nightmare_streak_model
nightmare_streak_model:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13964, 0x554
.globl nightmare_ghost_front
nightmare_ghost_front:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13EB8, 0x14
.globl D_801C3ECC
D_801C3ECC:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13ECC, 0x1
.globl D_801C3ECD
D_801C3ECD:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13ECD, 0x1
.globl D_801C3ECE
D_801C3ECE:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13ECE, 0xE
.globl D_801C3EDC
D_801C3EDC:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13EDC, 0x2
.globl D_801C3EDE
D_801C3EDE:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13EDE, 0x2
.globl nightmare_first_packet_buffer
nightmare_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x13EE0, 0xC000
.globl nightmare_second_packet_buffer
nightmare_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x1FEE0, 0xC000
.globl nightmare_packet_pointer
nightmare_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEE0, 0x4
.globl nightmare_packet_buffer_task
nightmare_packet_buffer_task:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEE4, 0x4
.globl nightmare_targets
nightmare_targets:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEE8, 0x4
.globl nightmare_target
nightmare_target:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEEC, 0x4
.globl nightmare_attacker
nightmare_attacker:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEF0, 0x4
.globl nightmare_ghost_trails
nightmare_ghost_trails:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BEF4, 0xC
.globl D_801DBF00
D_801DBF00:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BF00, 0x4
.globl D_801DBF04
D_801DBF04:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2BF04, 0x330
.globl nightmare_ghost_places
nightmare_ghost_places:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C234, 0x500
.globl nightmare_upper_faces
nightmare_upper_faces:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C734, 0x2
.globl D_801DC736
D_801DC736:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C736, 0x1
.globl D_801DC737
D_801DC737:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C737, 0x5D
.globl nightmare_lower_faces
nightmare_lower_faces:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C794, 0x2
.globl D_801DC796
D_801DC796:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C796, 0x1
.globl D_801DC797
D_801DC797:
    .incbin "orig/psx-jp/MAGIC/NIGHT.BIN", 0x2C797, 0x5D
