# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_phoenix 801B18B8 RunPhoenixTrailSpark
# WHAT IT DOES: Draws one spark of the light's trail.
# HOW: Shows one picture of the sprite after the other and ends with the last.
# Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
.section .text.RunPhoenixTrailSpark, "ax", @progbits
.globl RunPhoenixTrailSpark
RunPhoenixTrailSpark:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal SetPhoenixSpriteMatrix
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801EC6DC)
    addiu $v1, $v1, %lo(D_801EC6DC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1964
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D9FA0)
    lbu $v1, %lo(D_801D9FA0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1964
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1964:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_phoenix 801B1978 RunPhoenixFallingLight
# WHAT IT DOES: Draws the falling light for 20 frames and leaves a trail of sparks behind it.
# HOW: Three sparks start in every four frames, each up to 200 away from the light on every axis.
# Entry: nothing; the running task has the place and the step. Exit: the packet pointer moves on.
.section .text.RunPhoenixFallingLight, "ax", @progbits
.globl RunPhoenixFallingLight
RunPhoenixFallingLight:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x400
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal SetPhoenixSpriteMatrix
     addiu $a0, $s1, 0x4
    lui $a0, %hi(phoenix_falling_light_request)
    addiu $a0, $a0, %lo(phoenix_falling_light_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1B54
     nop
    lh $v0, 0x2($s1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 6
    andi $v1, $v1, 0xFF
    addiu $s2, $v1, 0xC0
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B1B14
     nop
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B1A24:
    lui $a0, %hi(RunPhoenixTrailSpark)
    addiu $a0, $a0, %lo(RunPhoenixTrailSpark)
    jal StartEffectTask
     addiu $s2, $s2, -0x100
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x4($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x6($s1)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x6($s0)
    mult $v0, $s3
    lhu $a1, 0x8($s1)
    ori $v1, $zero, 0x1000
    sh $v1, 0x14($s0)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xC8
    slti $v0, $s2, 0x100
    beq $v0, $zero, .L801B1A24
     sh $a1, 0x8($s0)
.L801B1B14:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B1B40
     addiu $v0, $zero, -0x1
    j .L801B1B54
     sh $v0, 0x0($s1)
.L801B1B40:
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
.L801B1B54:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
