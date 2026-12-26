# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800ACAE4 ClearSnowPuffs
# WHAT IT DOES: Takes all puffs of snow away.
# HOW: Clears the mark of use of all eight puffs. The search for a free one begins at the first again.
# Entry: nothing. Exit: nothing.
.section .text.ClearSnowPuffs, "ax", @progbits
.globl ClearSnowPuffs
ClearSnowPuffs:
    lui $at, %hi(next_snow_puff)
    sh $zero, %lo(next_snow_puff)($at)
    lui $v1, %hi(snow_puffs)
    addiu $v1, $v1, %lo(snow_puffs)
    ori $v0, $zero, 0x7
    addiu $a0, $zero, -0x1
.L800ACAFC:
    sw $zero, 0x0($v1)
    addiu $v0, $v0, -0x1
    bne $v0, $a0, .L800ACAFC
     addiu $v1, $v1, 0x20
    jr $ra
     nop

# @routine snobo2 800ACB14 AddSnowPuff
# WHAT IT DOES: Makes a new puff of snow behind the rider, when he is not too slow.
# HOW: Takes the next free one, or the last looked at when none is free. A rider who falls hard makes a brighter and
#      higher one, a fast one a wider one that flies up quickly.
# Entry: the rider. Exit: snow_puffs, next_snow_puff.
.section .text.AddSnowPuff, "ax", @progbits
.globl AddSnowPuff
AddSnowPuff:
    addu $a2, $a0, $zero
    lh $v0, 0x14($a2)
    nop
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L800ACC6C
     nop
    lui $a0, %hi(next_snow_puff)
    lh $a0, %lo(next_snow_puff)($a0)
    nop
    sll $v0, $a0, 5
    lui $at, %hi(snow_puffs)
    addu $at, $at, $v0
    lw $v0, %lo(snow_puffs)($at)
    nop
    beq $v0, $zero, .L800ACB80
     ori $v1, $zero, 0x8
    addiu $v1, $v1, -0x1
.L800ACB58:
    beq $v1, $zero, .L800ACB80
     addiu $v0, $a0, 0x1
    andi $a0, $v0, 0x7
    sll $v0, $a0, 5
    lui $at, %hi(snow_puffs)
    addu $at, $at, $v0
    lw $v0, %lo(snow_puffs)($at)
    nop
    bne $v0, $zero, .L800ACB58
     addiu $v1, $v1, -0x1
.L800ACB80:
    sll $v1, $a0, 5
    lui $v0, %hi(snow_puffs)
    addiu $v0, $v0, %lo(snow_puffs)
    addu $a1, $v1, $v0
    ori $v0, $zero, 0x1
    sw $v0, 0x0($a1)
    addiu $v0, $a0, 0x1
    lw $v1, 0x40($a2)
    andi $v0, $v0, 0x7
    lui $at, %hi(next_snow_puff)
    sh $v0, %lo(next_snow_puff)($at)
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x80
    slti $v0, $v1, 0xF1
    bne $v0, $zero, .L800ACBC4
     nop
    ori $v1, $zero, 0xF0
.L800ACBC4:
    sh $v1, 0x14($a1)
    ori $v1, $zero, 0x10
    sh $v1, 0x16($a1)
    sh $v1, 0x18($a1)
    lhu $v0, 0x14($a2)
    lh $a0, 0x42($a2)
    sh $v1, 0x1C($a1)
    sll $v0, $v0, 16
    sra $v0, $v0, 24
    addu $v0, $v0, $a0
    sh $v0, 0x1A($a1)
    lhu $v0, 0x14($a2)
    lh $v1, 0x42($a2)
    sll $v0, $v0, 16
    sra $v0, $v0, 23
    addu $v0, $v0, $v1
    sh $v0, 0x1E($a1)
    lw $v0, 0x34($a2)
    nop
    sra $v0, $v0, 14
    subu $v0, $zero, $v0
    sh $v0, 0xC($a1)
    lhu $v0, 0x14($a2)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 23
    subu $v0, $zero, $v0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sh $v1, 0xE($a1)
    lw $v1, 0x3C($a2)
    ori $v0, $zero, 0x8
    sh $zero, 0x4($a1)
    sh $zero, 0x6($a1)
    sh $zero, 0x8($a1)
    sh $v0, 0xA($a1)
    sra $v1, $v1, 14
    subu $v1, $zero, $v1
    sh $v1, 0x10($a1)
.L800ACC6C:
    jr $ra
     nop
