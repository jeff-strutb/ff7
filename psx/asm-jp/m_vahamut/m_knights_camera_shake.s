# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut 801B1348 ShakeBahamutCamera
# WHAT IT DOES: Shakes the screen up and down.
# HOW: The height grows, stays and dies away over the task's three spans of frames. Odd frames go one way, even ones the other.
# Entry: nothing; the running task holds the height and the spans. Exit: the battle's shake.
.section .text.ShakeBahamutCamera, "ax", @progbits
.globl ShakeBahamutCamera
ShakeBahamutCamera:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B147C
     addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    lh $a0, 0x6($a1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801B13BC
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B1394
     nop
    break 7
.L801B1394:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B13AC
     lui $at, 0x8000
    bne $v0, $at, .L801B13AC
     nop
    break 6
.L801B13AC:
    mflo $a0
    lh $v0, 0x4($a1)
    j .L801B1444
     mult $v0, $a0
.L801B13BC:
    lh $a2, 0x8($a1)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a2
    beq $v0, $zero, .L801B13DC
     subu $v1, $v1, $a2
    lh $v1, 0x4($a1)
    j .L801B144C
     nop
.L801B13DC:
    lh $a0, 0xA($a1)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L801B1408
     sll $v0, $v1, 12
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    j .L801B147C
     nop
.L801B1408:
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B1418
     nop
    break 7
.L801B1418:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B1430
     lui $at, 0x8000
    bne $v0, $at, .L801B1430
     nop
    break 6
.L801B1430:
    mflo $a0
    lh $v1, 0x4($a1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    mult $v1, $v0
.L801B1444:
    mflo $v0
    sra $v1, $v0, 12
.L801B144C:
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B1464
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L801B1464:
    lui $at, %hi(cameraShakeY)
    sh $a0, %lo(cameraShakeY)($at)
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B147C:
    jr $ra
     nop

# @routine m_vahamut 801B1484 StartBahamutCameraShake
# WHAT IT DOES: Starts a shake of the screen.
# HOW: Takes a free task and gives it the height and the three spans.
# Entry: the height, the frames in which it grows, stays and dies away. Exit: nothing.
.section .text.StartBahamutCameraShake, "ax", @progbits
.globl StartBahamutCameraShake
StartBahamutCameraShake:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    lui $a0, %hi(ShakeBahamutCamera)
    addiu $a0, $a0, %lo(ShakeBahamutCamera)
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
