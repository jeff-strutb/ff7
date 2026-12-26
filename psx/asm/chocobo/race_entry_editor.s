# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine chocobo 800A9A94 EditRaceEntry
# WHAT IT DOES: shows the 64 bytes from the race's entry on as numbers and lets the pad change them. Nothing is known to
#      reach it.
# HOW: four columns of sixteen. Left and right choose a byte, two buttons count it up and down, SELECT ends it.
# Entry: nothing. Exit: nothing.
.section .text.EditRaceEntry, "ax", @progbits
.globl EditRaceEntry
EditRaceEntry:
    addiu $sp, $sp, -0x48
    sw $s1, 0x24($sp)
    addu $s1, $zero, $zero
    sw $s7, 0x3C($sp)
    lui $s7, %hi(race_frame)
    addiu $s7, $s7, %lo(race_frame)
    sw $s5, 0x34($sp)
    lui $s5, %hi(race_entry)
    addiu $s5, $s5, %lo(race_entry)
    sw $s6, 0x38($sp)
    lui $s6, %hi(race_buttons)
    addiu $s6, $s6, %lo(race_buttons)
    sw $ra, 0x40($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
.L800A9AD8:
    lui $a0, %hi(race_frame_buffers)
    addiu $a0, $a0, %lo(race_frame_buffers)
    addiu $a1, $zero, 0x1
    jal ClearOTagR
     sw $a0, 0x0($s7)
    jal VSync
     addiu $a0, $zero, 0x3
    addiu $a0, $sp, 0x18
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    addiu $v0, $zero, 0x140
    sh $v0, 0x1C($sp)
    addiu $v0, $zero, 0x1E0
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    jal ClearImage
     sh $v0, 0x1E($sp)
    addu $s0, $zero, $zero
    addu $s4, $s1, $s5
    lw $a0, 0x0($s7)
    jal DrawListSet
     addu $s2, $s5, $zero
    lui $a0, %hi(window_packet_buffers)
    addiu $a0, $a0, %lo(window_packet_buffers)
    jal PacketPlaceSet
     nop
    andi $v1, $s1, 0xF
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s3, $v0, 2
.L800A9B54:
    bne $s1, $s0, .L800A9B84
     nop
    bgez $s1, .L800A9B68
     addu $a0, $s1, $zero
    addiu $a0, $s1, 0xF
.L800A9B68:
    sra $a0, $a0, 4
    sll $a0, $a0, 5
    addiu $a1, $s3, 0x10
    addiu $a3, $zero, 0x4
    lbu $a2, 0x0($s4)
    j .L800A9BB8
     addiu $v0, $zero, 0x2
.L800A9B84:
    bgez $s0, .L800A9B90
     addu $a0, $s0, $zero
    addiu $a0, $s0, 0xF
.L800A9B90:
    sra $a0, $a0, 4
    sll $a0, $a0, 5
    andi $v0, $s0, 0xF
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x10
    addiu $a3, $zero, 0x4
    lbu $a2, 0x0($s2)
    addiu $v0, $zero, 0x7
.L800A9BB8:
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x1
    bne $s1, $v0, .L800A9BF4
     nop
    bgez $s1, .L800A9BD8
     addu $a0, $s1, $zero
    addiu $a0, $s0, 0x10
.L800A9BD8:
    sra $a0, $a0, 4
    sll $a0, $a0, 5
    addiu $a1, $s3, 0x10
    addiu $a3, $zero, 0x4
    lbu $a2, 0x0($s4)
    j .L800A9C28
     addiu $v0, $zero, 0x2
.L800A9BF4:
    bgez $v0, .L800A9C00
     addu $a0, $v0, $zero
    addiu $a0, $s0, 0x10
.L800A9C00:
    sra $a0, $a0, 4
    sll $a0, $a0, 5
    andi $v0, $v0, 0xF
    sll $a1, $v0, 1
    addu $a1, $a1, $v0
    sll $a1, $a1, 2
    addiu $a1, $a1, 0x10
    addiu $a3, $zero, 0x4
    lbu $a2, 0x1($s2)
    addiu $v0, $zero, 0x7
.L800A9C28:
    jal DrawNumberLow
     sw $v0, 0x10($sp)
    addiu $s0, $s0, 0x2
    slti $v0, $s0, 0x40
    bne $v0, $zero, .L800A9B54
     addiu $s2, $s2, 0x2
    jal PadReadBoth
     nop
    lui $v1, %hi(race_buttons_before)
    lw $v1, %lo(race_buttons_before)($v1)
    lui $at, %hi(race_buttons)
    sw $v0, %lo(race_buttons)($at)
    beq $v0, $v1, .L800A9D00
     andi $v0, $v0, 0x8000
    beq $v0, $zero, .L800A9C78
     nop
    addiu $s1, $s1, -0x1
    bgez $s1, .L800A9C78
     nop
    addiu $s1, $zero, 0x3F
.L800A9C78:
    lui $v0, %hi(race_buttons)
    lw $v0, %lo(race_buttons)($v0)
    nop
    andi $v0, $v0, 0x2000
    beq $v0, $zero, .L800A9CA4
     nop
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x40
    bne $v0, $zero, .L800A9CA4
     nop
    addu $s1, $zero, $zero
.L800A9CA4:
    lw $v0, 0x0($s6)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800A9CC8
     addu $v1, $s1, $s5
    lbu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($v1)
.L800A9CC8:
    lw $v0, 0x0($s6)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800A9CEC
     addu $v1, $s1, $s5
    lbu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x0($v1)
.L800A9CEC:
    lw $v0, 0x0($s6)
    nop
    andi $v0, $v0, 0x100
    bne $v0, $zero, .L800A9D64
     nop
.L800A9D00:
    addu $a0, $zero, $zero
    addiu $a1, $zero, 0x1
    addiu $a2, $zero, 0x3C0
    lui $v1, %hi(race_buttons)
    lw $v1, %lo(race_buttons)($v1)
    addiu $v0, $zero, 0x100
    sh $zero, 0x18($sp)
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    sh $v0, 0x1E($sp)
    lui $at, %hi(race_buttons_before)
    sw $v1, %lo(race_buttons_before)($at)
    jal GetTPage
     addiu $a3, $zero, 0x100
    addu $a0, $zero, $zero
    addiu $a1, $zero, 0x1
    andi $a2, $v0, 0xFFFF
    jal DrawModeAdd
     addiu $a3, $sp, 0x18
    lui $a0, %hi(race_frame)
    lw $a0, %lo(race_frame)($a0)
    jal DrawOTag
     nop
    j .L800A9AD8
     nop
.L800A9D64:
    lw $ra, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
