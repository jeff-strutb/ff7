# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data m_spark 801B228C livewire_textures
.section .data.livewire_textures, "aw", @progbits
.globl livewire_textures
livewire_textures:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x228C, 0x18B3C
.globl livewire_wave_model
livewire_wave_model:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1ADC8, 0x5BC
.globl livewire_flash_model
livewire_flash_model:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B384, 0x5BC
.globl livewire_bolt_axis
livewire_bolt_axis:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B940, 0x10
.globl livewire_view_axis
livewire_view_axis:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B950, 0x20
.globl livewire_flash_sizes
livewire_flash_sizes:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B970, 0x1C
.globl D_801CB98C
D_801CB98C:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B98C, 0xC
.globl D_801CB998
D_801CB998:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B998, 0x8
.globl D_801CB9A0
D_801CB9A0:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9A0, 0x1
.globl D_801CB9A1
D_801CB9A1:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9A1, 0x1
.globl D_801CB9A2
D_801CB9A2:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9A2, 0x2
.globl D_801CB9A4
D_801CB9A4:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9A4, 0x8
.globl D_801CB9AC
D_801CB9AC:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9AC, 0x1
.globl D_801CB9AD
D_801CB9AD:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9AD, 0x1
.globl D_801CB9AE
D_801CB9AE:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9AE, 0x2
.globl D_801CB9B0
D_801CB9B0:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9B0, 0x4
.globl livewire_first_packet_buffer
livewire_first_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x1B9B4, 0xC000
.globl livewire_second_packet_buffer
livewire_second_packet_buffer:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x279B4, 0xC000
.globl livewire_packet_pointer
livewire_packet_pointer:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339B4, 0x4
.globl livewire_packet_task
livewire_packet_task:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339B8, 0x4
.globl livewire_targets
livewire_targets:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339BC, 0x4
.globl livewire_attacker
livewire_attacker:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339C0, 0x4
.globl livewire_source
livewire_source:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339C4, 0x2
.globl D_801E39C6
D_801E39C6:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339C6, 0x2
.globl D_801E39C8
D_801E39C8:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339C8, 0x2
.globl D_801E39CA
D_801E39CA:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339CA, 0x2
.globl livewire_home_places
livewire_home_places:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x339CC, 0x50
.globl livewire_shakes
livewire_shakes:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x33A1C, 0x6
.globl D_801E3A22
D_801E3A22:
    .incbin "orig/psx-jp/MAGIC/SPARK.BIN", 0x33A22, 0x4A
