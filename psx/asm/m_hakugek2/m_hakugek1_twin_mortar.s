# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hakugek2 801B04C8 DrawSingleMortarMuzzle
# WHAT IT DOES: Draws the fire at a muzzle.
# HOW: The sprite is turned along the line of fire, tilted by an eighth of a turn and played frame by frame. Ends after its last frame.
# Entry: nothing; in the running task step is the turn. Exit: the packet pointer moves on.
.section .text.DrawSingleMortarMuzzle, "ax", @progbits
.globl DrawSingleMortarMuzzle
DrawSingleMortarMuzzle:
    addiu $sp, $sp, -0x68
    addu $a1, $zero, $zero
    addiu $a2, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s1, 0x5C($sp)
    sw $s0, 0x58($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B04F8:
    sll $v0, $a1, 16
    addiu $a0, $a1, 0x1
    addu $a1, $a0, $zero
    sra $v0, $v0, 16
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    addu $v1, $a2, $v1
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x3
    sh $zero, 0x4($v1)
    sh $zero, 0x2($v1)
    bne $a0, $zero, .L801B04F8
     sh $zero, 0x0($v1)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x24
    jal RotTrans
     addiu $a2, $sp, 0x50
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x3000
    sh $v0, 0x20($sp)
    sh $v0, 0x18($sp)
    jal MulMatrix
     sh $v0, 0x10($sp)
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    jal MulMatrix
     addu $a1, $s0, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D2924)
    addiu $v1, $v1, %lo(D_801D2924)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(single_mortar_packet_pointer)
    lw $a3, %lo(single_mortar_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(single_mortar_packet_pointer)
    sw $v0, %lo(single_mortar_packet_pointer)($at)
    bne $v1, $zero, .L801B0614
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(single_mortar_muzzle_frames)
    lw $v1, %lo(single_mortar_muzzle_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0614
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0614:
    lw $ra, 0x60($sp)
    lw $s1, 0x5C($sp)
    lw $s0, 0x58($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_hakugek2 801B062C DrawSingleMortarFragment
# WHAT IT DOES: Moves and draws one fragment of a shell.
# HOW: It faces the camera, spins by 512 a frame and falls, faster by 20 a frame. stepC picks one of nine pictures, three of each of three
#      sprites; the first two sprites are the same one. Fades from frame 13 on and ends at 20.
# Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawSingleMortarFragment, "ax", @progbits
.globl DrawSingleMortarFragment
DrawSingleMortarFragment:
    addiu $sp, $sp, -0x78
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    sw $s0, 0x68($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B0660:
    sll $v0, $a0, 16
    addiu $v1, $a0, 0x1
    addu $a0, $v1, $zero
    sra $v0, $v0, 15
    addu $v0, $v0, $a1
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    slti $v1, $v1, 0x3
    sh $zero, 0x2C($v0)
    sh $zero, 0x26($v0)
    bne $v1, $zero, .L801B0660
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B06B0
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0x14
    subu $s2, $v0, $v1
.L801B06B0:
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sh $zero, 0x52($sp)
    sh $zero, 0x50($sp)
    lhu $v0, 0x14($s1)
    addu $a0, $s0, $zero
    jal SetRotMatrix
     sh $v0, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x2000
    sh $v0, 0x40($sp)
    sh $v0, 0x38($sp)
    jal RotMatrixYXZ
     sh $v0, 0x30($sp)
    addiu $s0, $sp, 0x30
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a1, 0x5555
    lhu $v0, 0x16($s1)
    ori $a1, $a1, 0x5556
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    mult $a0, $a1
    lui $t1, %hi(D_801D2930)
    addiu $t1, $t1, %lo(D_801D2930)
    sra $v0, $v0, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $a0, $a0, $v0
    sh $a0, 0x0($t1)
    lhu $v1, 0x16($s1)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a1
    sll $t0, $s2, 4
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a0, $t1, -0x8
    sra $v1, $v1, 31
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 14
    lui $at, %hi(single_mortar_fragment_animations)
    addiu $at, $at, %lo(single_mortar_fragment_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801D292E)
    sb $t0, %lo(D_801D292E)($at)
    lui $at, %hi(D_801D292D)
    sb $t0, %lo(D_801D292D)($at)
    lui $at, %hi(D_801D292C)
    sb $t0, %lo(D_801D292C)($at)
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($t1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B085C
     nop
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xE($s1)
    lhu $a0, 0x10($s1)
    addiu $v1, $v1, 0x14
    sh $v1, 0xE($s1)
    lhu $v1, 0x14($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0x14
    bne $v0, $v1, .L801B085C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B085C:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_hakugek2 801B10A0 StartSingleMortarOnTarget
# WHAT IT DOES: Starts the task of the single mortar for one target and plays the sound of the shot.
# HOW: The task keeps the middle of the attacker, where other tasks hold their step the middle of the target, and both actors.
# Entry: the target, the attacker. Exit: nothing.
.section .text.StartSingleMortarOnTarget, "ax", @progbits
.globl StartSingleMortarOnTarget
StartSingleMortarOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunSingleMortar)
    addiu $a0, $a0, %lo(RunSingleMortar)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s2, $zero
    sll $v1, $s2, 1
    addu $v1, $v1, $s2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    ori $a0, $zero, 0x14
    addu $a1, $s1, $zero
    addu $a2, $zero, $zero
    sh $s2, 0x1C($s0)
    jal PlayBattleSoundAtActor
     sh $a1, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
