# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sting 801B330C ShakeRubyTentacleCameraTask
# WHAT IT DOES: Shakes the screen up and down.
# HOW: The height grows, stays and dies away over the task's three spans of frames. Odd frames go one way, even ones the other.
# Entry: nothing; the running task holds the height and the spans. Exit: the battle's shake.
.section .text.ShakeRubyTentacleCameraTask, "ax", @progbits
.globl ShakeRubyTentacleCameraTask
ShakeRubyTentacleCameraTask:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3440
     addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    lh $a0, 0x6($a1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801B3380
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B3358
     nop
    break 7
.L801B3358:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B3370
     lui $at, 0x8000
    bne $v0, $at, .L801B3370
     nop
    break 6
.L801B3370:
    mflo $a0
    lh $v0, 0x4($a1)
    j .L801B3408
     mult $v0, $a0
.L801B3380:
    lh $a2, 0x8($a1)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a2
    beq $v0, $zero, .L801B33A0
     subu $v1, $v1, $a2
    lh $v1, 0x4($a1)
    j .L801B3410
     nop
.L801B33A0:
    lh $a0, 0xA($a1)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L801B33CC
     sll $v0, $v1, 12
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    j .L801B3440
     nop
.L801B33CC:
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B33DC
     nop
    break 7
.L801B33DC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B33F4
     lui $at, 0x8000
    bne $v0, $at, .L801B33F4
     nop
    break 6
.L801B33F4:
    mflo $a0
    lh $v1, 0x4($a1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    mult $v1, $v0
.L801B3408:
    mflo $v0
    sra $v1, $v0, 12
.L801B3410:
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B3428
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L801B3428:
    lui $at, %hi(cameraShakeY)
    sh $a0, %lo(cameraShakeY)($at)
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B3440:
    jr $ra
     nop

# @routine m_sting 801B3448 ShakeRubyTentacleCamera
# WHAT IT DOES: Starts a shake of the screen.
# HOW: Takes a free task and gives it the height and the three spans.
# Entry: the height, the frames in which it grows, stays and dies away. Exit: nothing.
.section .text.ShakeRubyTentacleCamera, "ax", @progbits
.globl ShakeRubyTentacleCamera
ShakeRubyTentacleCamera:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    lui $a0, %hi(ShakeRubyTentacleCameraTask)
    addiu $a0, $a0, %lo(ShakeRubyTentacleCameraTask)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s3, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    sh $s2, 0x8($v0)
    sh $s3, 0xA($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
