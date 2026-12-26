# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_pink 801B0884 DrawPinkParticle
# WHAT IT DOES: Draws one heart and moves it, for 30 frames.
# HOW: The second kind is twice as large. It gets darker in the last eight frames. It is thrown up and falls again.
# Entry: nothing; a global says which heart. Exit: the program's packet pointer moves on.
.section .text.DrawPinkParticle, "ax", @progbits
.globl DrawPinkParticle
DrawPinkParticle:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(pink_particle_number)
    lh $v0, %lo(pink_particle_number)($v0)
    lui $v1, %hi(pink_particles)
    addiu $v1, $v1, %lo(pink_particles)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x16($s0)
    addiu $a0, $s0, 0x4
    sll $a1, $a1, 11
    addiu $a1, $a1, 0x800
    sll $a1, $a1, 16
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lui $v1, %hi(pink_particle_request)
    addiu $v1, $v1, %lo(pink_particle_request)
    lh $v0, 0x16($s0)
    addiu $t0, $v1, 0x4
    sll $v0, $v0, 2
    lui $at, %hi(pink_particle_animations)
    addiu $at, $at, %lo(pink_particle_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a3, $v1, 0x5
    sw $v0, 0x0($v1)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x16
    bne $v0, $zero, .L801B091C
     addiu $a1, $v1, 0x6
    lbu $v1, 0x2($s0)
    ori $v0, $zero, 0x1E
    subu $v0, $v0, $v1
    j .L801B0920
     sll $v0, $v0, 4
.L801B091C:
    ori $v0, $zero, 0x80
.L801B0920:
    lui $a0, %hi(pink_particle_request)
    addiu $a0, $a0, %lo(pink_particle_request)
    ori $a2, $zero, 0xC
    sb $v0, 0x0($a1)
    sb $v0, 0x0($a3)
    sb $v0, 0x0($t0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(pink_hearts_packet_pointer)
    lw $a3, %lo(pink_hearts_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pink_hearts_packet_pointer)
    sw $v0, %lo(pink_hearts_packet_pointer)($at)
    bne $v1, $zero, .L801B09C8
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, 0xA
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0xE($s0)
    ori $v1, $zero, 0x1E
    bne $v0, $v1, .L801B09C8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B09C8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_pink 801B09DC DrawPinkTargetLight
# WHAT IT DOES: Draws the light at a target for 40 frames and throws a heart up in each of the first twenty.
# HOW: The model always faces the camera. It grows and goes to black. A heart starts at the ground or a little above it, goes out in any
#      direction and is of one kind or the other.
# Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on.
.section .text.DrawPinkTargetLight, "ax", @progbits
.globl DrawPinkTargetLight
DrawPinkTargetLight:
    addiu $sp, $sp, -0x70
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s3, 0x64($sp)
    sw $s2, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
.L801B0A14:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0xC($v0)
    sh $zero, 0x6($v0)
    bne $v1, $zero, .L801B0A14
     sh $zero, 0x0($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s2, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    lui $a0, %hi(pink_target_light_turn)
    addiu $a0, $a0, %lo(pink_target_light_turn)
    addiu $s0, $sp, 0x30
    lh $v1, 0x2($s2)
    addu $a1, $s0, $zero
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    addiu $v0, $v0, 0x800
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal RotMatrixYXZ
     sh $v0, 0x10($sp)
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801C9BAA)
    addiu $t0, $t0, %lo(D_801C9BAA)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v1, 0x2($s2)
    lui $a3, %hi(pink_hearts_packet_pointer)
    lw $a3, %lo(pink_hearts_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(pink_hearts_packet_pointer)
    sw $v0, %lo(pink_hearts_packet_pointer)($at)
    bne $v1, $zero, .L801B0C74
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B0C50
     nop
    jal TakePinkParticle
     lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
    sll $v0, $v0, 16
    sra $v0, $v0, 11
    lui $v1, %hi(pink_particles)
    addiu $v1, $v1, %lo(pink_particles)
    lhu $a0, 0x4($s2)
    addu $s1, $v0, $v1
    jal func_80042DA8
     sh $a0, 0x4($s1)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    jal func_80042DA8
     sh $v0, 0x8($s1)
    bgez $v0, .L801B0BB4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0BB4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0xC($s1)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s1)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v1, $zero, -0x96
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0xE($s1)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s1)
.L801B0C50:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0C74
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0C74:
    lw $ra, 0x68($sp)
    lw $s3, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
