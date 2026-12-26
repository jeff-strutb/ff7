# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_rollfire 801B0230 UpdateFourFlames
# WHAT IT DOES: Draws all the bits of fire in each frame.
# HOW: Goes through the list. The task ends when no bit is left and fewer than three effects' tasks are.
# Entry: nothing. Exit: nothing.
.section .text.UpdateFourFlames, "ax", @progbits
.globl UpdateFourFlames
UpdateFourFlames:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    addiu $s4, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(four_flames_bits)
    addiu $s1, $s1, %lo(four_flames_bits)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s3, 0x1C($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
.L801B0278:
    lui $at, %hi(four_flames_bits)
    addiu $at, $at, %lo(four_flames_bits)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v0, $s4, .L801B02A0
     addiu $s0, $s0, 0x20
    jal DrawFourFlamesBit
     addu $a0, $s1, $zero
    addiu $s2, $s2, 0x1
.L801B02A0:
    slti $v0, $s0, 0x1900
    bne $v0, $zero, .L801B0278
     addiu $s1, $s1, 0x20
    bne $s2, $zero, .L801B02D0
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x3
    beq $v0, $zero, .L801B02D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B02D0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_rollfire 801B02F4 ClearFourFlames
# WHAT IT DOES: Makes all bits of fire free.
# HOW: Sets the state of each to -1.
# Entry: nothing. Exit: the list is empty.
.section .text.ClearFourFlames, "ax", @progbits
.globl ClearFourFlames
ClearFourFlames:
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x18E0
.L801B02FC:
    lui $at, %hi(four_flames_bits)
    addiu $at, $at, %lo(four_flames_bits)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    addiu $v0, $v0, -0x20
    bgez $v0, .L801B02FC
     nop
    jr $ra
     nop

# @routine m_rollfire 801B0320 TakeFourFlamesBit
# WHAT IT DOES: Takes a free bit of fire.
# HOW: The first one in the list whose state is -1.
# Entry: nothing. Exit: the bit, or 0 when all are in use.
.section .text.TakeFourFlamesBit, "ax", @progbits
.globl TakeFourFlamesBit
TakeFourFlamesBit:
    addiu $a3, $zero, -0x1
    lui $a0, %hi(four_flames_bits)
    addiu $a0, $a0, %lo(four_flames_bits)
    addu $v1, $a0, $zero
    addu $a1, $zero, $zero
    addiu $a2, $v1, 0x1900
.L801B0338:
    lh $v0, 0x0($v1)
    nop
    bne $v0, $a3, .L801B0364
     addu $v0, $a0, $zero
    sh $zero, 0x0($v1)
    lui $at, %hi(D_801DCE6E)
    addiu $at, $at, %lo(D_801DCE6E)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
    j .L801B037C
     nop
.L801B0364:
    addiu $a0, $a0, 0x20
    addiu $v1, $v1, 0x20
    slt $v0, $v1, $a2
    bne $v0, $zero, .L801B0338
     addiu $a1, $a1, 0x20
    addu $v0, $zero, $zero
.L801B037C:
    jr $ra
     nop
