# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut2 801B286C RunNeoBahamutShake
# WHAT IT DOES: Shakes the screen up and down.
# HOW: The height grows, stays and dies away over the task's three spans of frames. Odd frames go one way, even ones the other.
# Entry: nothing; the running task holds the height and the spans. Exit: the battle's shake.
.section .text.RunNeoBahamutShake, "ax", @progbits
.globl RunNeoBahamutShake
RunNeoBahamutShake:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B29A0
     addu $a1, $v0, $v1
    lh $v1, 0x2($a1)
    lh $a0, 0x6($a1)
    nop
    slt $v0, $v1, $a0
    beq $v0, $zero, .L801B28E0
     sll $v0, $v1, 12
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B28B8
     nop
    break 7
.L801B28B8:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B28D0
     lui $at, 0x8000
    bne $v0, $at, .L801B28D0
     nop
    break 6
.L801B28D0:
    mflo $a0
    lh $v0, 0x4($a1)
    j .L801B2968
     mult $v0, $a0
.L801B28E0:
    lh $a2, 0x8($a1)
    subu $v1, $v1, $a0
    slt $v0, $v1, $a2
    beq $v0, $zero, .L801B2900
     subu $v1, $v1, $a2
    lh $v1, 0x4($a1)
    j .L801B2970
     nop
.L801B2900:
    lh $a0, 0xA($a1)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L801B292C
     sll $v0, $v1, 12
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
    lui $at, %hi(cameraShakeZ)
    sh $zero, %lo(cameraShakeZ)($at)
    j .L801B29A0
     nop
.L801B292C:
    div $zero, $v0, $a0
    bne $a0, $zero, .L801B293C
     nop
    break 7
.L801B293C:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L801B2954
     lui $at, 0x8000
    bne $v0, $at, .L801B2954
     nop
    break 6
.L801B2954:
    mflo $a0
    lh $v1, 0x4($a1)
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $a0
    mult $v1, $v0
.L801B2968:
    mflo $v0
    sra $v1, $v0, 12
.L801B2970:
    lhu $v0, 0x2($a1)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B2988
     addu $a0, $v1, $zero
    subu $a0, $zero, $v1
.L801B2988:
    lui $at, %hi(cameraShakeZ)
    sh $a0, %lo(cameraShakeZ)($at)
    lhu $v0, 0x2($a1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a1)
.L801B29A0:
    jr $ra
     nop

# @routine m_vahamut2 801B29A8 StartNeoBahamutShake
# WHAT IT DOES: Starts a shake of the screen.
# HOW: Takes a free task and gives it the height and the three spans.
# Entry: the height, the frames in which it grows, stays and dies away. Exit: nothing.
.section .text.StartNeoBahamutShake, "ax", @progbits
.globl StartNeoBahamutShake
StartNeoBahamutShake:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    lui $a0, %hi(RunNeoBahamutShake)
    addiu $a0, $a0, %lo(RunNeoBahamutShake)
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
