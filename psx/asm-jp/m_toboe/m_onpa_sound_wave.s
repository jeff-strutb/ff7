# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toboe 801B0194 DrawWarCryWave
# WHAT IT DOES: Draws one ring of sound on its way to the target, for 20 frames.
# HOW: The ring's model is turned into the direction it goes and gets larger in every frame.
# Entry: nothing; the running task has the place, the step and the size in valueC, and counts the frames. Exit: the effect's packet pointer moves
#        on.
.section .text.DrawWarCryWave, "ax", @progbits
.globl DrawWarCryWave
DrawWarCryWave:
    addiu $sp, $sp, -0x90
    sw $s0, 0x80($sp)
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s1, 0x84($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    jal BuildDirectionMatrix
     addiu $a0, $s1, 0xC
    lui $a0, %hi(war_cry_wave_turn)
    addiu $a0, $a0, %lo(war_cry_wave_turn)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addu $a0, $s0, $zero
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    addiu $a0, $sp, 0x10
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x70
    sw $v0, 0x78($sp)
    sw $v0, 0x74($sp)
    jal ScaleMatrix
     sw $v0, 0x70($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(war_cry_wave_request)
    addiu $a0, $a0, %lo(war_cry_wave_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(war_cry_packet)
    lw $a3, %lo(war_cry_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(war_cry_packet)
    sw $v0, %lo(war_cry_packet)($at)
    bne $v1, $zero, .L801B02F4
     nop
    lhu $v0, 0x4($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x14($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x190
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B02F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B02F4:
    lw $ra, 0x88($sp)
    lw $s1, 0x84($sp)
    lw $s0, 0x80($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_toboe 801B0760 StartWarCryAtTarget
# WHAT IT DOES: Starts the attack on one target.
# HOW: The task gets the part of the attacker that the wave comes from and the middle of the target.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartWarCryAtTarget, "ax", @progbits
.globl StartWarCryAtTarget
StartWarCryAtTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunWarCry)
    addiu $a0, $a0, %lo(RunWarCry)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x18($s0)
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
