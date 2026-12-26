# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_titan 801B2BE8 ShakeTitanCameraTask
# WHAT IT DOES: Shakes the camera up and down.
# HOW: Odd frames lower both the camera and the place it looks at by the task's strength, even ones raise them. The strength falls by the same
#      amount in every frame, down to 0.
# Entry: nothing; the running task holds the strength and its fall. Exit: the battle's camera.
.section .text.ShakeTitanCameraTask, "ax", @progbits
.globl ShakeTitanCameraTask
ShakeTitanCameraTask:
    addiu $sp, $sp, -0x8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v1, 0x0($a1)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801B2CD4
     addu $a0, $v1, $zero
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B2C58
     nop
    lui $v1, %hi(D_80158D02)
    addiu $v1, $v1, %lo(D_80158D02)
    lhu $v0, 0x0($v1)
    nop
    addu $v0, $v0, $a0
    lui $a0, %hi(D_801031EA)
    addiu $a0, $a0, %lo(D_801031EA)
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    j .L801B2C88
     addu $v0, $v0, $v1
.L801B2C58:
    lui $v1, %hi(D_80158D02)
    addiu $v1, $v1, %lo(D_80158D02)
    lhu $v0, 0x0($v1)
    nop
    subu $v0, $v0, $a0
    lui $a0, %hi(D_801031EA)
    addiu $a0, $a0, %lo(D_801031EA)
    sh $v0, 0x0($v1)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
.L801B2C88:
    sh $v0, 0x0($a0)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2CD4
     nop
    lhu $v0, 0x0($a1)
    lhu $v1, 0x16($a1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    sll $v0, $v0, 16
    bgez $v0, .L801B2CC4
     nop
    sh $zero, 0x0($a1)
.L801B2CC4:
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B2CD4:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_titan 801B2CE0 ShakeTitanCamera
# WHAT IT DOES: Starts, changes or ends the shaking.
# HOW: One task serves for the whole show; it is taken with the first strength and given up with a strength of 0.
# Entry: the strength, or 0; how much it falls in each frame. Exit: nothing.
.section .text.ShakeTitanCamera, "ax", @progbits
.globl ShakeTitanCamera
ShakeTitanCamera:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    beq $s0, $zero, .L801B2D50
     sw $ra, 0x18($sp)
    lui $v0, %hi(titan_shake_task)
    lw $v0, %lo(titan_shake_task)($v0)
    nop
    bne $v0, $zero, .L801B2D40
     nop
    lui $a0, %hi(ShakeTitanCameraTask)
    addiu $a0, $a0, %lo(ShakeTitanCameraTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(titan_shake_task)
    sw $v0, %lo(titan_shake_task)($at)
    lui $v0, %hi(titan_shake_task)
    lw $v0, %lo(titan_shake_task)($v0)
.L801B2D40:
    nop
    sh $s0, 0x0($v0)
    j .L801B2D70
     sh $s1, 0x16($v0)
.L801B2D50:
    lui $v1, %hi(titan_shake_task)
    lw $v1, %lo(titan_shake_task)($v1)
    nop
    beq $v1, $zero, .L801B2D70
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
    lui $at, %hi(titan_shake_task)
    sw $zero, %lo(titan_shake_task)($at)
.L801B2D70:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
