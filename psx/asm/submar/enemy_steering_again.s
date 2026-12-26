# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800A9914 GetTorpedoAngle
# WHAT IT DOES: Gives the angle of a slope.
# HOW: A table of 1024 values covers an eighth of the circle; the rest follows by turning the slope over.
# Entry: the height and the length. Exit: the angle, 4096 to a full turn, from -2048 to 2048.
.section .text.GetTorpedoAngle, "ax", @progbits
.globl GetTorpedoAngle
GetTorpedoAngle:
    bgez $a0, .L800A9920
     addu $a2, $a0, $zero
    subu $a2, $zero, $a0
.L800A9920:
    bgez $a1, .L800A992C
     addu $v1, $a1, $zero
    subu $v1, $zero, $a1
.L800A992C:
    bne $v1, $zero, .L800A9944
     slt $v0, $a2, $v1
    bne $a2, $zero, .L800A99B0
     ori $v1, $zero, 0x400
    j .L800A99CC
     addu $v0, $zero, $zero
.L800A9944:
    bne $v0, $zero, .L800A995C
     addu $a3, $zero, $zero
    addu $a3, $v1, $zero
    addu $v1, $a2, $zero
    addu $a2, $a3, $zero
    ori $a3, $zero, 0x1
.L800A995C:
    lui $v0, 0x1F
    ori $v0, $v0, 0xFFFF
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800A9978
     nop
    j .L800A997C
     sll $a2, $a2, 10
.L800A9978:
    sra $v1, $v1, 10
.L800A997C:
    div $zero, $a2, $v1
    nop
    mflo $v1
    andi $v1, $v1, 0x3FF
    sll $v0, $v1, 1
    lui $at, %hi(arctangents)
    addiu $at, $at, %lo(arctangents)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $a3, $v0, .L800A99B0
     ori $v0, $zero, 0x400
    subu $v1, $v0, $v1
.L800A99B0:
    bgez $a1, .L800A99BC
     ori $v0, $zero, 0x800
    subu $v1, $v0, $v1
.L800A99BC:
    bgez $a0, .L800A99CC
     addu $v0, $v1, $zero
    subu $v1, $zero, $v1
    addu $v0, $v1, $zero
.L800A99CC:
    jr $ra
     nop

# @routine submar 800A99D4 MakeTorpedoUnitVector
# WHAT IT DOES: Makes a direction 4096 long.
# HOW: The sum of the squares is brought to eight bits, and two tables give its root and the inverse of the root.
# Entry: the direction, up to 0x7FFF each way. Exit: the direction; its length before is returned.
.section .text.MakeTorpedoUnitVector, "ax", @progbits
.globl MakeTorpedoUnitVector
MakeTorpedoUnitVector:
    addu $t0, $a0, $zero
    lw $a0, 0x0($t0)
    lw $a1, 0x4($t0)
    lw $a2, 0x8($t0)
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    nop
    nop
    .word 0x4AA00428         # cop2 0x0A00428
    mfc2 $a3, $25
    mfc2 $v0, $26
    mfc2 $v1, $27
    addu $a3, $a3, $v0
    addu $a3, $a3, $v1
    mtc2 $a3, $30
    mtc2 $a0, $9
    mtc2 $a1, $10
    mtc2 $a2, $11
    mfc2 $a0, $31
    nop
    sra $v0, $a0, 1
    sll $a0, $v0, 1
    ori $v0, $zero, 0x1F
    subu $v0, $v0, $a0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $a1, $v0, 1
    ori $v0, $zero, 0x20
    bne $a0, $v0, .L800A9A54
     slti $v0, $a0, 0x18
    addu $a3, $zero, $zero
.L800A9A54:
    beq $v0, $zero, .L800A9A68
     ori $v0, $zero, 0x18
    subu $v0, $v0, $a0
    j .L800A9A70
     srav $a3, $a3, $v0
.L800A9A68:
    addiu $v0, $a0, -0x18
    sllv $a3, $a3, $v0
.L800A9A70:
    sll $v1, $a3, 1
    lui $at, %hi(D_800AD58C)
    addiu $at, $at, %lo(D_800AD58C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    mtc2 $v0, $8
    lui $at, %hi(sub_view_length)
    addiu $at, $at, %lo(sub_view_length)
    addu $at, $at, $v1
    lhu $a3, 0x0($at)
    .word 0x4B90003D         # cop2 0x190003D
    sllv $v0, $a3, $a1
    sra $a3, $v0, 12
    mfc2 $v0, $25
    mfc2 $v1, $26
    mfc2 $a0, $27
    srav $v0, $v0, $a1
    srav $v1, $v1, $a1
    srav $a0, $a0, $a1
    sw $v0, 0x0($t0)
    addu $v0, $a3, $zero
    sw $v1, 0x4($t0)
    jr $ra
     sw $a0, 0x8($t0)
