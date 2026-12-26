# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_wep4 801B3A98 aire_tam_textures
.section .data.aire_tam_textures, "aw", @progbits
.globl aire_tam_textures
aire_tam_textures:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3A98, 0x202D0
.globl aire_tam_blast_model
aire_tam_blast_model:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x23D68, 0x11B0
.globl aire_tam_rock_models
aire_tam_rock_models:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F18, 0xC
.globl aire_tam_minus_spark_request
aire_tam_minus_spark_request:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F24, 0x8
.globl D_801D4F2C
D_801D4F2C:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F2C, 0x4
.globl aire_tam_plus_spark_request
aire_tam_plus_spark_request:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F30, 0x8
.globl D_801D4F38
D_801D4F38:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F38, 0xC
.globl D_801D4F44
D_801D4F44:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F44, 0xC
.globl D_801D4F50
D_801D4F50:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F50, 0x4
.globl aire_tam_rock_model_sizes
aire_tam_rock_model_sizes:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F54, 0xC
.globl aire_tam_rock_sizes
aire_tam_rock_sizes:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F60, 0xC
.globl aire_tam_first_packet_buffer
aire_tam_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x24F6C, 0xC000
.globl aire_tam_second_packet_buffer
aire_tam_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x30F6C, 0xC000
.globl aire_tam_packet_pointer
aire_tam_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF6C, 0x4
.globl aire_tam_packet_task
aire_tam_packet_task:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF70, 0x4
.globl aire_tam_targets
aire_tam_targets:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF74, 0x4
.globl aire_tam_user
aire_tam_user:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF78, 0x4
.globl aire_tam_centre
aire_tam_centre:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF7C, 0x8
.globl aire_tam_user_place
aire_tam_user_place:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF84, 0x2
.globl D_801ECF86
D_801ECF86:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF86, 0x2
.globl D_801ECF88
D_801ECF88:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF88, 0x4
.globl aire_tam_particles
aire_tam_particles:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3CF8C, 0x2580
.globl aire_tam_target_list
aire_tam_target_list:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F50C, 0x28
.globl aire_tam_target_count
aire_tam_target_count:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F534, 0x4
.globl aire_tam_kept_places
aire_tam_kept_places:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F538, 0x2
.globl D_801EF53A
D_801EF53A:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F53A, 0x1
.globl D_801EF53B
D_801EF53B:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F53B, 0x1
.globl D_801EF53C
D_801EF53C:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F53C, 0x3
.globl D_801EF53F
D_801EF53F:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F53F, 0x49
.globl aire_tam_kept_turns
aire_tam_kept_turns:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F588, 0x3
.globl D_801EF58B
D_801EF58B:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F58B, 0x1
.globl D_801EF58C
D_801EF58C:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F58C, 0x3
.globl D_801EF58F
D_801EF58F:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F58F, 0x49
.globl aire_tam_kept_flags
aire_tam_kept_flags:
    .incbin "orig/psx-jp/MAGIC/WEP4.BIN", 0x3F5D8, 0xC
