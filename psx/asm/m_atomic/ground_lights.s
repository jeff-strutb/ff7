# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_atomic 801B0654 DrawAtomicDome
# WHAT IT DOES: Draws the dome of light where a flash has struck the ground.
# HOW: Three models that grow and turn, and a sprite in their middle that flickers. After frame 19 the first two get darker and the
#      third, which has a shade of its own, goes to the far colour.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAtomicDome, "ax", @progbits
.globl DrawAtomicDome
DrawAtomicDome:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0x14
    bne $v0, $zero, .L801B069C
     ori $v0, $zero, 0x1C
    j .L801B06A0
     subu $v1, $v0, $v1
.L801B069C:
    ori $v1, $zero, 0x8
.L801B06A0:
    addiu $a0, $sp, 0x50
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x2($s2)
    addiu $a1, $sp, 0x10
    lui $at, %hi(atomic_dome_light)
    sw $v1, %lo(atomic_dome_light)($at)
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s2)
    lui $a1, %hi(atomic_dome_scale)
    addiu $a1, $a1, %lo(atomic_dome_scale)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    lui $at, %hi(D_801D6A54)
    sw $v0, %lo(D_801D6A54)($at)
    lui $at, %hi(D_801D6A50)
    sw $v0, %lo(D_801D6A50)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s2)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(D_801D6928)
    addiu $s0, $s0, %lo(D_801D6928)
    addiu $s1, $s0, -0x4
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $v0, $zero, 0x8
    sw $v0, 0x0($s0)
    lui $v0, %hi(atomic_dome_model_a)
    addiu $v0, $v0, %lo(atomic_dome_model_a)
    sw $v0, -0x4($s0)
    lui $v0, %hi(atomic_dome_light)
    lw $v0, %lo(atomic_dome_light)($v0)
    nop
    sll $v0, $v0, 4
    lui $at, %hi(D_801D692E)
    sh $v0, %lo(D_801D692E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v0, %hi(atomic_dome_model_b)
    addiu $v0, $v0, %lo(atomic_dome_model_b)
    lui $at, %hi(atomic_packet)
    sw $a3, %lo(atomic_packet)($at)
    sw $v0, -0x4($s0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addu $a0, $s1, $zero
    ori $a2, $zero, 0xC
    addu $a3, $v0, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(atomic_dome_light)
    lw $v1, %lo(atomic_dome_light)($v1)
    ori $v0, $zero, 0x88
    sw $v0, 0x0($s0)
    lui $v0, %hi(atomic_dome_model_c)
    addiu $v0, $v0, %lo(atomic_dome_model_c)
    sw $v0, -0x4($s0)
    ori $v0, $zero, 0x1000
    lui $at, %hi(atomic_packet)
    sw $a3, %lo(atomic_packet)($at)
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D692E)
    sh $v0, %lo(D_801D692E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    addiu $a0, $s2, 0x4
    lhu $v1, 0x2($s2)
    addu $a2, $zero, $zero
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    srl $v1, $v1, 31
    addu $v1, $a1, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $a1, $a1, $v1
    sll $a1, $a1, 16
    sra $a1, $a1, 6
    addiu $a1, $a1, 0x1000
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $a0, %hi(atomic_dome_glow_request)
    addiu $a0, $a0, %lo(atomic_dome_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B08C8
     ori $v1, $zero, 0x1C
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B08C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B08C8:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_atomic 801B08E4 DrawAtomicLightning
# WHAT IT DOES: Draws one flash of lightning.
# HOW: One of two sprites that face the camera; a table gives the picture for each of the 28 frames.
# Entry: nothing; the running task holds place and sprite. Exit: the packet pointer moves on.
.section .text.DrawAtomicLightning, "ax", @progbits
.globl DrawAtomicLightning
DrawAtomicLightning:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D6948)
    addiu $v1, $v1, %lo(D_801D6948)
    addiu $a0, $v1, -0x8
    lh $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    sll $v0, $v0, 1
    lui $at, %hi(atomic_lightning_frames)
    addiu $at, $at, %lo(atomic_lightning_frames)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x16($s0)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(atomic_lightning_animations)
    addiu $at, $at, %lo(atomic_lightning_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B09B4
     ori $v1, $zero, 0x1C
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B09B4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_atomic 801B09C8 DrawAtomicSmokeRing
# WHAT IT DOES: Draws one ring of smoke.
# HOW: In 20 frames the model turns, gets wider and lower, and gets darker.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAtomicSmokeRing, "ax", @progbits
.globl DrawAtomicSmokeRing
DrawAtomicSmokeRing:
    addiu $sp, $sp, -0x68
    addiu $a0, $sp, 0x50
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x58($sp)
    addiu $s0, $sp, 0x30
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sh $zero, 0x54($sp)
    sh $zero, 0x50($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sll $v0, $v0, 6
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    lh $v1, 0x2($s1)
    lui $a1, %hi(atomic_smoke_scale)
    addiu $a1, $a1, %lo(atomic_smoke_scale)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v0, $v0, 0x800
    lui $at, %hi(D_801D6A64)
    sw $v0, %lo(D_801D6A64)($at)
    sw $v0, 0x0($a1)
    lh $v1, 0x2($s1)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    ori $v1, $zero, 0x4000
    subu $v1, $v1, $v0
    lui $at, %hi(D_801D6A60)
    sw $v1, %lo(D_801D6A60)($at)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x44($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x48($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $t0, %hi(D_801D6996)
    addiu $t0, $t0, %lo(D_801D6996)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s1)
    lui $a3, %hi(atomic_packet)
    lw $a3, %lo(atomic_packet)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(atomic_packet)
    sw $v0, %lo(atomic_packet)($at)
    bne $v1, $zero, .L801B0B2C
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0B2C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0B2C:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop
