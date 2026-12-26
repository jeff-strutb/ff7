# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B25E8 AddShivaGlitter
# WHAT IT DOES: Starts a piece of glitter.
# HOW: Takes the first free place, gives it the routine and sets its state and frame to 0.
# Entry: the routine that draws it. Exit: the piece, or 0 when the list is full.
.section .text.AddShivaGlitter, "ax", @progbits
.globl AddShivaGlitter
AddShivaGlitter:
    addu $a2, $zero, $zero
    lui $a3, %hi(shiva_glitters)
    addiu $a3, $a3, %lo(shiva_glitters)
    addu $a1, $zero, $zero
    lui $v1, %hi(shiva_glitter_routines)
    addiu $v1, $v1, %lo(shiva_glitter_routines)
.L801B2600:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B2634
     addu $v0, $a3, $zero
    sw $a0, 0x0($v1)
    lui $at, %hi(shiva_glitters)
    addu $at, $at, $a1
    sh $zero, %lo(shiva_glitters)($at)
    lui $at, %hi(D_801F267A)
    addu $at, $at, $a1
    sh $zero, %lo(D_801F267A)($at)
    j .L801B2650
     nop
.L801B2634:
    addiu $a3, $a3, 0xC
    addiu $a1, $a1, 0xC
    addiu $a2, $a2, 0x1
    slti $v0, $a2, 0x1F4
    bne $v0, $zero, .L801B2600
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B2650:
    jr $ra
     nop

# @routine m_siva 801B2658 RunShivaGlitterTask
# WHAT IT DOES: Runs all the glitter, once in each frame.
# HOW: A piece whose state has become -1 is taken out. The task ends when no piece is left and no other task runs.
# Entry: the running task. Exit: nothing.
.section .text.RunShivaGlitterTask, "ax", @progbits
.globl RunShivaGlitterTask
RunShivaGlitterTask:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(shiva_glitter_routines)
    addiu $s0, $s0, %lo(shiva_glitter_routines)
    sw $s2, 0x18($sp)
    lui $s2, %hi(shiva_glitters)
    addiu $s2, $s2, %lo(shiva_glitters)
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s5, 0x24($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
.L801B26AC:
    lw $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B26E8
     nop
    jalr $v0
     addu $a0, $s2, $zero
    lui $at, %hi(shiva_glitters)
    addu $at, $at, $s1
    lh $v1, %lo(shiva_glitters)($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B26E4
     nop
    j .L801B26E8
     sw $zero, 0x0($s0)
.L801B26E4:
    addiu $s4, $s4, 0x1
.L801B26E8:
    addiu $s0, $s0, 0x4
    addiu $s2, $s2, 0xC
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x1F4
    bne $v0, $zero, .L801B26AC
     addiu $s1, $s1, 0xC
    bne $s4, $zero, .L801B2724
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B2724
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B2724:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
