# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_reito 801B1350 DrawFreezeMuzzleLight
# WHAT IT DOES: Draws the shine where the ray leaves the attacker.
# HOW: The sprite is laid along the line of fire and plays over and over. Ends at 20.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFreezeMuzzleLight, "ax", @progbits
.globl DrawFreezeMuzzleLight
DrawFreezeMuzzleLight:
    addiu $sp, $sp, -0x38
    lui $a0, %hi(freeze_muzzle_light_turn)
    addiu $a0, $a0, %lo(freeze_muzzle_light_turn)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s0, 0x30($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s0, $v0, $v1
    lui $a0, %hi(freeze_ray_matrix)
    addiu $a0, $a0, %lo(freeze_ray_matrix)
    addiu $a1, $sp, 0x10
    jal MulMatrix0
     addu $a2, $a1, $zero
    lui $a1, %hi(freeze_muzzle_light_scale)
    addiu $a1, $a1, %lo(freeze_muzzle_light_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x4($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lh $v0, 0x2($s0)
    lui $v1, %hi(D_801D4A6C)
    lw $v1, %lo(D_801D4A6C)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1404
     nop
    break 7
.L801B1404:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B141C
     lui $at, 0x8000
    bne $v0, $at, .L801B141C
     nop
    break 6
.L801B141C:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(freeze_ray_packets)
    lw $a3, %lo(freeze_ray_packets)($a3)
    lui $v0, %hi(D_801D4AD8)
    addiu $v0, $v0, %lo(D_801D4AD8)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(freeze_ray_packets)
    sw $v0, %lo(freeze_ray_packets)($at)
    bne $v1, $zero, .L801B1488
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1488
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1488:
    lw $ra, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_reito 801B221C StartFreezeRayOnTarget
# WHAT IT DOES: Starts Freeze Ray at one target and finds the way there.
# HOW: The task keeps where the ray starts and, where other tasks hold their step, the middle of the target. The turn from one to the other goes to
#      a matrix all targets share.
# Entry: the target, the attacker. Exit: the matrix.
.section .text.StartFreezeRayOnTarget, "ax", @progbits
.globl StartFreezeRayOnTarget
StartFreezeRayOnTarget:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $a0, %hi(RunFreezeRayEffect)
    addiu $a0, $a0, %lo(RunFreezeRayEffect)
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
    sll $v0, $v0, 5
    lui $at, %hi(D_80151D11)
    addiu $at, $at, %lo(D_80151D11)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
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
    lh $v1, 0xC($s0)
    lh $v0, 0x4($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B22DC
     sh $s1, 0x1C($s0)
    addiu $v0, $v0, 0x7
.L801B22DC:
    sra $v0, $v0, 3
    sh $v0, 0x10($sp)
    lh $v1, 0xE($s0)
    lh $v0, 0x6($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B2300
     nop
    addiu $v0, $v0, 0x7
.L801B2300:
    sra $v0, $v0, 3
    sh $v0, 0x12($sp)
    lh $v1, 0x10($s0)
    lh $v0, 0x8($s0)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B2324
     nop
    addiu $v0, $v0, 0x7
.L801B2324:
    sra $v0, $v0, 3
    sh $v0, 0x14($sp)
    lui $a1, %hi(freeze_ray_matrix)
    addiu $a1, $a1, %lo(freeze_ray_matrix)
    jal BuildDirectionMatrix
     addiu $a0, $sp, 0x10
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
