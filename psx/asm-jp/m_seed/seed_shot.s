# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seed 801B0128 RunShotSeed
# WHAT IT DOES: Draws one seed and moves it on.
# HOW: One of two models. After 8 frames it has reached the target and flies off a random way with random turns, falling faster and faster. When it
#      reaches the ground it jumps back with half its speed. It ends after 30 frames.
# Entry: nothing; the running task holds place, step, which model in valueC, the turn about y in valueD and about x in stepD. Exit: the packet
#        pointer moves on.
.section .text.RunShotSeed, "ax", @progbits
.globl RunShotSeed
RunShotSeed:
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
    lhu $v0, 0x1A($s2)
    addiu $a0, $sp, 0x50
    sh $v0, 0x50($sp)
    lhu $v0, 0x18($s2)
    addiu $a1, $sp, 0x10
    sh $zero, 0x54($sp)
    jal RotMatrixYXZ
     sh $v0, 0x52($sp)
    lui $a1, %hi(seed_shot_seed_scale)
    addiu $a1, $a1, %lo(seed_shot_seed_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x10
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
    lui $a0, %hi(D_801B3E7A)
    addiu $a0, $a0, %lo(D_801B3E7A)
    ori $v0, $zero, 0x80
    sh $zero, 0x0($a0)
    lui $at, %hi(D_801B3E76)
    sh $v0, %lo(D_801B3E76)($at)
    lh $v0, 0x14($s2)
    nop
    bne $v0, $zero, .L801B01F4
     addiu $a0, $a0, -0xE
    lui $a0, %hi(seed_shot_seed_request_first)
    addiu $a0, $a0, %lo(seed_shot_seed_request_first)
.L801B01F4:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(seed_shot_packet_pointer)
    lw $a3, %lo(seed_shot_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $at, %hi(seed_shot_packet_pointer)
    sw $v0, %lo(seed_shot_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0370
     ori $v0, $zero, 0x8
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B02D0
     nop
    jal func_80042BE0
     nop
    jal func_80042BE0
     andi $s1, $v0, 0xFFF
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    jal rcos
     subu $s0, $s0, $v0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 8
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s0
    addiu $v0, $zero, -0x100
    sh $v0, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 8
    jal func_80042BE0
     sh $v0, 0x10($s2)
    andi $v0, $v0, 0xFFF
    jal func_80042BE0
     sh $v0, 0x1A($s2)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x18($s2)
.L801B02D0:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x9
    bne $v0, $zero, .L801B02FC
     nop
    lhu $v0, 0x1A($s2)
    lhu $v1, 0xE($s2)
    addiu $v0, $v0, 0x80
    addiu $v1, $v1, 0x34
    sh $v0, 0x1A($s2)
    sh $v1, 0xE($s2)
.L801B02FC:
    lhu $v0, 0x4($s2)
    lhu $a0, 0xC($s2)
    lhu $v1, 0x6($s2)
    lhu $a1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s2)
    lhu $v0, 0x8($s2)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s2)
    lhu $v1, 0x10($s2)
    lh $a0, 0x6($s2)
    addu $v0, $v0, $v1
    blez $a0, .L801B034C
     sh $v0, 0x8($s2)
    lhu $v0, 0xE($s2)
    sh $zero, 0x6($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    subu $v0, $zero, $v0
    sh $v0, 0xE($s2)
.L801B034C:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0370
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0370:
    lw $ra, 0x64($sp)
    lw $s2, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_seed 801B038C RunSeedShot
# WHAT IT DOES: Runs the shot at one target frame by frame.
# HOW: For 15 frames two seeds leave in each, from random places round the attacker's part, and all fly the same way. From frame 9 to 27 a spark a
#      frame flies at a random place near the target. Frame 15 lets the target react, frame 40 ends it.
# Entry: nothing; the running task holds the place the seeds come from, the target's middle in step and the target. Exit: nothing.
.section .text.RunSeedShot, "ax", @progbits
.globl RunSeedShot
RunSeedShot:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s3, 0x5C($sp)
    sw $s2, 0x58($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B07F0
     addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B0628
     nop
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x28
    addu $a1, $s0, $zero
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal RotMatrixYXZ
     sh $zero, 0x10($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x44($sp)
    sw $zero, 0x40($sp)
    jal SetRotMatrix
     sw $zero, 0x3C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B044C
     nop
    addiu $v0, $v0, 0x7
.L801B044C:
    sra $v0, $v0, 3
    sh $v0, 0x20($sp)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0470
     nop
    addiu $v0, $v0, 0x7
.L801B0470:
    sra $v0, $v0, 3
    sh $v0, 0x22($sp)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0494
     addu $s3, $zero, $zero
    addiu $v0, $v0, 0x7
.L801B0494:
    sra $v0, $v0, 3
    sh $v0, 0x24($sp)
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
.L801B04A4:
    lui $a0, %hi(RunShotSeed)
    addiu $a0, $a0, %lo(RunShotSeed)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x96
    jal func_80042BE0
     sh $v0, 0x18($sp)
    mult $v0, $s0
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x96
    jal func_80042BE0
     sh $v0, 0x1A($sp)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addiu $a0, $sp, 0x18
    addu $a1, $a0, $zero
    addiu $a2, $sp, 0x48
    sra $v1, $v0, 31
    mfhi $a3
    sra $a3, $a3, 5
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x32
    jal RotTransSV
     sh $v0, 0x1C($sp)
    lhu $v0, 0x4($s2)
    lhu $v1, 0x18($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x1A($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x1C($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lhu $v0, 0x20($sp)
    nop
    sh $v0, 0xC($s1)
    lhu $v0, 0x22($sp)
    nop
    sh $v0, 0xE($s1)
    lhu $v0, 0x24($sp)
    nop
    sh $v0, 0x10($s1)
    lhu $v1, 0x12($sp)
    addiu $v0, $zero, -0x400
    sh $v0, 0x1A($s1)
    jal func_80042BE0
     sh $v1, 0x18($s1)
    addiu $a0, $s3, 0x1
    addu $s3, $a0, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x2
    bne $a0, $zero, .L801B04A4
     sh $v0, 0x14($s1)
.L801B0628:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0644
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0644:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x9
    sltiu $v0, $v0, 0x13
    beq $v0, $zero, .L801B07CC
     nop
    lui $a0, %hi(DrawSeedShotHitMark)
    addiu $a0, $a0, %lo(DrawSeedShotHitMark)
    jal StartEffectTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $a2, $s1, 0x4
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     ori $s0, $s0, 0x851F
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    ori $v1, $zero, 0x3000
    sh $v1, 0x14($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x190
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    lui $a0, %hi(singleTargetActor)
    lbu $a0, %lo(singleTargetActor)($a0)
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x16($s1)
.L801B07CC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B07F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B07F0:
    lw $ra, 0x60($sp)
    lw $s3, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_seed 801B0810 StartSeedShotOnTarget
# WHAT IT DOES: Starts the shot at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartSeedShotOnTarget, "ax", @progbits
.globl StartSeedShotOnTarget
StartSeedShotOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunSeedShot)
    addiu $a0, $a0, %lo(RunSeedShot)
    sw $ra, 0x18($sp)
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
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_seed 801B08D0 StartSeedShotEffect
# WHAT IT DOES: Starts the whole effect. Nothing in this program calls it.
# HOW: The buffer for drawing commands, three sets of textures, the shot at each target 4 frames after the last, and the sound.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartSeedShotEffect, "ax", @progbits
.globl StartSeedShotEffect
StartSeedShotEffect:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(SeedShotPacketBufferTask)
    addiu $a0, $a0, %lo(SeedShotPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(seed_shot_textures_first)
    addiu $a0, $a0, %lo(seed_shot_textures_first)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(seed_shot_textures_second)
    addiu $a0, $a0, %lo(seed_shot_textures_second)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(seed_shot_textures_third)
    addiu $a0, $a0, %lo(seed_shot_textures_third)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    lui $a3, %hi(StartSeedShotOnTarget)
    addiu $a3, $a3, %lo(StartSeedShotOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x64
    addu $a1, $s0, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
