# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B3000 CountMaskBits
# WHAT IT DOES: Counts the bits set in a mask of 16 bits.
# HOW: Shifts the mask down until nothing is left.
# Entry: the mask. Exit: the number of bits.
.section .text.CountMaskBits, "ax", @progbits
.globl CountMaskBits
CountMaskBits:
    andi $v0, $a0, 0xFFFF
    beq $v0, $zero, .L800B3028
     addu $v1, $zero, $zero
.L800B300C:
    andi $v0, $a0, 0x1
    beq $v0, $zero, .L800B301C
     andi $v0, $a0, 0xFFFF
    addiu $v1, $v1, 0x1
.L800B301C:
    srl $a0, $v0, 1
    bne $a0, $zero, .L800B300C
     nop
.L800B3028:
    jr $ra
     addu $v0, $v1, $zero

# @routine battle 800B3030 PickRandomMaskBit
# WHAT IT DOES: Keeps one bit of a mask, chosen at random.
# HOW: Takes a random byte modulo the number of bits and walks up to that bit.
# Entry: the mask. Exit: the mask with one bit, or 0 when the mask is empty.
.section .text.PickRandomMaskBit, "ax", @progbits
.globl PickRandomMaskBit
PickRandomMaskBit:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    andi $a0, $s2, 0xFFFF
    sw $ra, 0x1C($sp)
    jal CountMaskBits
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    beq $s0, $zero, .L800B30C8
     andi $v0, $s1, 0xFFFF
    jal AiRandomByte
     ori $s1, $zero, 0x1
    andi $v0, $v0, 0xFF
    div $zero, $v0, $s0
    bne $s0, $zero, .L800B307C
     nop
    break 7
.L800B307C:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800B3094
     lui $at, 0x8000
    bne $v0, $at, .L800B3094
     nop
    break 6
.L800B3094:
    mfhi $s0
    and $v0, $s2, $s1
.L800B309C:
    andi $v0, $v0, 0xFFFF
    beq $v0, $zero, .L800B30B4
     nop
    addiu $s0, $s0, -0x1
    bltz $s0, .L800B30C8
     andi $v0, $s1, 0xFFFF
.L800B30B4:
    sll $s1, $s1, 1
    andi $v0, $s1, 0xFFFF
    bne $v0, $zero, .L800B309C
     and $v0, $s2, $s1
    andi $v0, $s1, 0xFFFF
.L800B30C8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
