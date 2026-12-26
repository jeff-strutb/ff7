# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibasiri 801B008C DrawJibasiriExplosion
# WHAT IT DOES: Draws one explosion.
# HOW: One of two animated sprites that faces the camera, one picture for each frame.
# Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
.section .text.DrawJibasiriExplosion, "ax", @progbits
.globl DrawJibasiriExplosion
DrawJibasiriExplosion:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(jibasiri_explosion_request)
    addiu $a0, $a0, %lo(jibasiri_explosion_request)
    lh $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(jibasiri_explosion_animations)
    addiu $at, $at, %lo(jibasiri_explosion_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    ori $a2, $zero, 0xC
    sw $v0, 0x0($a0)
    lhu $v0, 0x2($s0)
    nop
    lui $at, %hi(D_801C1890)
    sh $v0, %lo(D_801C1890)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(jibasiri_explosion_animations)
    addiu $s1, $s1, %lo(jibasiri_explosion_animations)
    bne $v0, $zero, .L801B0168
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x16($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0168
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0168:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_jibasiri 801B0394 DrawJibasiriStone
# WHAT IT DOES: Draws one glowing piece that is thrown up and moves it on.
# HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made larger. The first four pictures are
#      smaller. It falls, bounces off the ground and gets darker in its last 8 frames. It ends after 15 frames.
# Entry: nothing; the running task holds the place, the way, the turn in valueC and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawJibasiriStone, "ax", @progbits
.globl DrawJibasiriStone
DrawJibasiriStone:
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
.L801B03C8:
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
    bne $v1, $zero, .L801B03C8
     sh $zero, 0x20($v0)
    lh $v0, 0x2($s1)
    nop
    addu $v1, $v0, $zero
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B0418
     ori $s2, $zero, 0x8
    ori $v0, $zero, 0xF
    subu $s2, $v0, $v1
.L801B0418:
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
    ori $v1, $zero, 0x2000
    lh $v0, 0x16($s1)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B046C
     addiu $s0, $sp, 0x30
    ori $v1, $zero, 0x1400
.L801B046C:
    addiu $a0, $sp, 0x50
    addiu $a1, $sp, 0x10
    sh $v1, 0x40($sp)
    sh $v1, 0x38($sp)
    jal RotMatrixYXZ
     sh $v1, 0x30($sp)
    addu $a0, $s0, $zero
    jal MulMatrix
     addiu $a1, $sp, 0x10
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lhu $v0, 0x16($s1)
    ori $v1, $zero, 0x8
    lui $at, %hi(D_801C18C0)
    sh $v0, %lo(D_801C18C0)($at)
    sll $v0, $s2, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B04C4
     ori $v0, $zero, 0x2E
    ori $v0, $zero, 0x2C
.L801B04C4:
    lui $at, %hi(D_801C18BF)
    sb $v0, %lo(D_801C18BF)($at)
    sll $v0, $s2, 4
    lui $v1, %hi(D_801C18BC)
    addiu $v1, $v1, %lo(D_801C18BC)
    addiu $a0, $v1, -0x4
    ori $a2, $zero, 0xC
    lui $at, %hi(D_801C18BE)
    sb $v0, %lo(D_801C18BE)($at)
    lui $at, %hi(D_801C18BD)
    sb $v0, %lo(D_801C18BD)($at)
    sb $v0, 0x0($v1)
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
    bne $v1, $zero, .L801B05A8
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
    lhu $v1, 0x10($s1)
    lh $a0, 0x6($s1)
    addu $v0, $v0, $v1
    blez $a0, .L801B056C
     sh $v0, 0x8($s1)
    lh $v0, 0xE($s1)
    sh $zero, 0x6($s1)
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
.L801B056C:
    lhu $v0, 0xE($s1)
    lhu $v1, 0x14($s1)
    addiu $v0, $v0, 0x14
    sh $v0, 0xE($s1)
    lhu $v0, 0x2($s1)
    addiu $v1, $v1, 0x200
    sh $v1, 0x14($s1)
    ori $v1, $zero, 0xF
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B05A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B05A8:
    lw $ra, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x78
    jr $ra
     nop

# @routine m_jibasiri 801B05C4 DrawJibasiriBurst
# WHAT IT DOES: Draws one flare of the wave.
# HOW: A model that points away from the attacker. The later in the wave, the larger it is. It gets darker for 4 frames and ends.
# Entry: nothing; the running task holds the place in step and its number in the wave in stepC. Exit: the packet pointer moves on.
.section .text.DrawJibasiriBurst, "ax", @progbits
.globl DrawJibasiriBurst
DrawJibasiriBurst:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0xC($s1)
    lui $v1, %hi(jibasiri_attacker_place)
    lhu $v1, %lo(jibasiri_attacker_place)($v1)
    addiu $a0, $sp, 0x70
    sh $zero, 0x72($sp)
    subu $v0, $v0, $v1
    sh $v0, 0x70($sp)
    lhu $v0, 0x10($s1)
    lui $v1, %hi(D_801D98F8)
    lhu $v1, %lo(D_801D98F8)($v1)
    addiu $a1, $sp, 0x10
    subu $v0, $v0, $v1
    jal BuildDirectionMatrix
     sh $v0, 0x74($sp)
    lui $a0, %hi(jibasiri_burst_turn)
    addiu $a0, $a0, %lo(jibasiri_burst_turn)
    addiu $s0, $sp, 0x30
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s0, $zero
    jal MulMatrix0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    lh $v1, 0x16($s1)
    addiu $a1, $sp, 0x78
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    addiu $v0, $v0, 0xE00
    sw $v0, 0x80($sp)
    sw $v0, 0x7C($sp)
    jal ScaleMatrix
     sw $v0, 0x78($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    lh $v0, 0xC($s1)
    addiu $s0, $sp, 0x50
    sw $zero, 0x48($sp)
    sw $v0, 0x44($sp)
    lh $v0, 0x10($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $t0, %hi(D_801C18D6)
    addiu $t0, $t0, %lo(D_801C18D6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(jibasiri_packet_pointer)
    lw $a3, %lo(jibasiri_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    ori $v0, $zero, 0x60
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(jibasiri_packet_pointer)
    sw $v0, %lo(jibasiri_packet_pointer)($at)
    bne $v1, $zero, .L801B0730
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0730
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0730:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_jibasiri 801B0748 MoveJibasiriShock
# WHAT IT DOES: Moves the wave over the ground to the target.
# HOW: Each frame leaves a flare at the wave's place, moves the place on, and starts one glowing piece and one burst of dust there. It ends after 12
#      frames.
# Entry: nothing; the running task holds the place and the step. Exit: nothing.
.section .text.MoveJibasiriShock, "ax", @progbits
.globl MoveJibasiriShock
MoveJibasiriShock:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0990
     addu $s2, $v0, $s3
    lui $a0, %hi(DrawJibasiriBurst)
    addiu $a0, $a0, %lo(DrawJibasiriBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0xC($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0xE($s1)
    sh $v0, 0x10($s1)
    lhu $v0, 0x2($s2)
    lui $a0, %hi(DrawJibasiriStone)
    addiu $a0, $a0, %lo(DrawJibasiriStone)
    sh $v0, 0x16($s1)
    lhu $v0, 0x4($s2)
    lhu $a1, 0xC($s2)
    lhu $v1, 0x8($s2)
    lhu $a2, 0x10($s2)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s2)
    jal StartEffectTask
     sh $v1, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s3
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s2)
    sh $zero, 0x6($s1)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    bgez $v0, .L801B0810
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B0810:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rcos
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rsin
     sh $v1, 0xC($s1)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042BE0
     sh $v1, 0x10($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0xE($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08BC
     lui $s0, 0x1B4E
    addiu $v0, $v1, 0xF
.L801B08BC:
    lui $a0, %hi(DrawJibasiriDust)
    addiu $a0, $a0, %lo(DrawJibasiriDust)
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    jal StartEffectTask
     sh $v0, 0x16($s1)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s1, $v0, $s3
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    lhu $v1, 0x4($s2)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x12C
    jal func_80042BE0
     sh $v1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s2)
    sra $a0, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x12C
    sh $a1, 0x8($s1)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0xC
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0990
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0990:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_jibasiri 801B0FD0 StartJibasiriOnTarget
# WHAT IT DOES: Starts the attack at one target.
# HOW: Starts the task that runs it, with the middle of the target. The attacker's middle, where the wave starts, goes into a global.
# Entry: target, attacker. Exit: nothing.
.section .text.StartJibasiriOnTarget, "ax", @progbits
.globl StartJibasiriOnTarget
StartJibasiriOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunJibasiri)
    addiu $a0, $a0, %lo(RunJibasiri)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    lui $a2, %hi(jibasiri_attacker_place)
    addiu $a2, $a2, %lo(jibasiri_attacker_place)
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
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $s0, $s0, $v0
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
