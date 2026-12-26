# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_laser2 801B009C DrawBlueLaserLight
# WHAT IT DOES: A task that draws the light where the rays leave the attacker.
# HOW: A sprite one and a half times its size with the turn of the task, for eight frames. Its pictures begin again when there are fewer.
# Entry: nothing; the running task has the place and the turn. Exit: nothing.
.section .text.DrawBlueLaserLight, "ax", @progbits
.globl DrawBlueLaserLight
DrawBlueLaserLight:
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $s0, 0x40($sp)
    lui $a1, %hi(D_801B0000)
    addiu $a1, $a1, %lo(D_801B0000)
    lw $v0, 0x0($a1)
    lw $v1, 0x4($a1)
    lw $a0, 0x8($a1)
    sw $v0, 0x30($sp)
    sw $v1, 0x34($sp)
    sw $a0, 0x38($sp)
    lw $v0, 0xC($a1)
    nop
    sw $v0, 0x3C($sp)
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal RotMatrixYXZ
     addiu $a0, $s0, 0xC
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x30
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
    lui $v1, %hi(D_801B2F24)
    lw $v1, %lo(D_801B2F24)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0160
     nop
    break 7
.L801B0160:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0178
     lui $at, 0x8000
    bne $v0, $at, .L801B0178
     nop
    break 6
.L801B0178:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(blue_laser_next_packet)
    lw $a3, %lo(blue_laser_next_packet)($a3)
    lui $v0, %hi(D_801B305C)
    addiu $v0, $v0, %lo(D_801B305C)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(blue_laser_next_packet)
    sw $v0, %lo(blue_laser_next_packet)($at)
    bne $v1, $zero, .L801B01E4
     ori $v1, $zero, 0x8
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B01E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01E4:
    lw $ra, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_laser2 801B02B4 TakeBlueLaserPiece
# WHAT IT DOES: Takes a free piece for a ray's trail.
# HOW: Goes through the list from its start.
# Entry: nothing. Exit: the piece, with its age at 0, or 0 when all are in use.
.section .text.TakeBlueLaserPiece, "ax", @progbits
.globl TakeBlueLaserPiece
TakeBlueLaserPiece:
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    lui $a1, %hi(blue_laser_pieces)
    addiu $a1, $a1, %lo(blue_laser_pieces)
    sll $v0, $a0, 16
.L801B02C8:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B031C
     addiu $v0, $a0, 0x1
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $v1
    sh $a2, 0x0($at)
    lui $at, %hi(D_801B306E)
    addiu $at, $at, %lo(D_801B306E)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    j .L801B0338
     addu $v0, $v1, $a1
.L801B031C:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F4
    bne $v0, $zero, .L801B02C8
     sll $v0, $a0, 16
    addu $v0, $zero, $zero
.L801B0338:
    jr $ra
     nop

# @routine m_laser2 801B0340 DrawBlueLaserPieces
# WHAT IT DOES: Draws all pieces of the trails.
# HOW: Each is a half clear upright band, 40 high, between its two ends. Blue goes down with the age and green is half of it.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawBlueLaserPieces, "ax", @progbits
.globl DrawBlueLaserPieces
DrawBlueLaserPieces:
    addiu $sp, $sp, -0x60
    sw $s0, 0x50($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x5C($sp)
    sw $s2, 0x58($sp)
    jal SetRotMatrix
     sw $s1, 0x54($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $s2, $zero, $zero
    sll $v0, $s2, 16
.L801B0374:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s1, $v1, 2
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0524
     addiu $v0, $s2, 0x1
    lui $v1, %hi(blue_laser_pieces)
    addiu $v1, $v1, %lo(blue_laser_pieces)
    addu $v1, $s1, $v1
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x28($sp)
    lhu $v0, 0x6($v1)
    nop
    addiu $v0, $v0, 0x14
    sh $v0, 0x2A($sp)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x2C($sp)
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x38($sp)
    lhu $v0, 0x6($v1)
    nop
    addiu $v0, $v0, -0x14
    sh $v0, 0x3A($sp)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x3C($sp)
    lhu $v0, 0xC($v1)
    nop
    sh $v0, 0x30($sp)
    lhu $v0, 0xE($v1)
    addiu $a0, $sp, 0x28
    addiu $v0, $v0, 0x14
    sh $v0, 0x32($sp)
    lhu $v0, 0x10($v1)
    addiu $a1, $sp, 0x30
    sh $v0, 0x34($sp)
    lhu $v0, 0xC($v1)
    addiu $a2, $sp, 0x38
    sh $v0, 0x40($sp)
    lhu $v0, 0xE($v1)
    lui $s0, %hi(blue_laser_next_packet)
    lw $s0, %lo(blue_laser_next_packet)($s0)
    addiu $v0, $v0, -0x14
    sh $v0, 0x42($sp)
    lhu $v0, 0x10($v1)
    addiu $a3, $sp, 0x40
    sh $v0, 0x44($sp)
    addiu $v0, $s0, 0x8
    sw $v0, 0x10($sp)
    addiu $v0, $s0, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s0, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s0, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotAverage4
     sw $v0, 0x24($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B0524
     addiu $v0, $s2, 0x1
    ori $v0, $zero, 0x3A
    sb $v0, 0x7($s0)
    lui $v0, 0x800
    addu $a1, $s0, $zero
    ori $v1, $zero, 0x80
    sra $a0, $a0, 2
    sw $v0, 0x0($s0)
    lui $at, %hi(D_801B306E)
    addiu $at, $at, %lo(D_801B306E)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    sll $a0, $a0, 2
    sb $zero, 0x1C($s0)
    sb $zero, 0x14($s0)
    sb $zero, 0xC($s0)
    sb $zero, 0x4($s0)
    sll $v0, $v0, 4
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    srl $v0, $v0, 17
    sb $v0, 0x1D($s0)
    sb $v0, 0x15($s0)
    sb $v0, 0xD($s0)
    sb $v0, 0x5($s0)
    sb $v1, 0x1E($s0)
    sb $v1, 0x16($s0)
    sb $v1, 0xE($s0)
    sb $v1, 0x6($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x24
    lui $at, %hi(blue_laser_next_packet)
    sw $v0, %lo(blue_laser_next_packet)($at)
    addiu $v0, $s2, 0x1
.L801B0524:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F4
    bne $v0, $zero, .L801B0374
     sll $v0, $s2, 16
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_laser2 801B0558 RunBlueLaserPieces
# WHAT IT DOES: Draws the trails for 30 frames and lets their pieces get old.
# HOW: A piece lasts 8 frames.
# Entry: nothing; the running task counts the frames. Exit: pieces are free again.
.section .text.RunBlueLaserPieces, "ax", @progbits
.globl RunBlueLaserPieces
RunBlueLaserPieces:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal DrawBlueLaserPieces
     addu $s0, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0648
     addu $a1, $zero, $zero
    lui $a3, %hi(blue_laser_pieces)
    addiu $a3, $a3, %lo(blue_laser_pieces)
    ori $a2, $zero, 0x8
    sll $v0, $a1, 16
.L801B05A4:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B060C
     addiu $v0, $a1, 0x1
    lui $at, %hi(D_801B306E)
    addiu $at, $at, %lo(D_801B306E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a3
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a2, .L801B060C
     addiu $v0, $a1, 0x1
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B060C:
    addu $a1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F4
    bne $v0, $zero, .L801B05A4
     sll $v0, $a1, 16
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0648
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0648:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_laser2 801B06EC MoveBlueLaserRay
# WHAT IT DOES: Moves one ray and leaves a piece of its trail behind.
# HOW: For 10 frames it flies to the target and swings out from its way by a sine. Then it goes round the target in a circle that gets narrower.
#      The piece goes from the ray's place before the move to the one after it.
# Entry: nothing; the running task is the ray. Exit: one more piece is in use, if one was free.
.section .text.MoveBlueLaserRay, "ax", @progbits
.globl MoveBlueLaserRay
MoveBlueLaserRay:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0814
     addu $s0, $v0, $v1
    jal TakeBlueLaserPiece
     nop
    addu $s1, $v0, $zero
    beq $s1, $zero, .L801B073C
     addu $a0, $s0, $zero
    jal GetBlueLaserRayPlace
     addiu $a1, $s1, 0x4
.L801B073C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B07B4
     nop
    lh $v0, 0x2($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0xE($s0)
    lhu $a2, 0x10($s0)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    addu $a0, $a0, $v0
    lhu $v0, 0x4($s0)
    sll $a0, $a0, 3
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x6($s0)
    jal rsin
     sh $v1, 0x8($s0)
    lh $v1, 0x1A($s0)
    nop
    mult $v0, $v1
    mflo $v0
    j .L801B07DC
     sra $v0, $v0, 12
.L801B07B4:
    lhu $v0, 0x14($s0)
    lhu $v1, 0x16($s0)
    lh $a0, 0x18($s0)
    addu $v0, $v0, $v1
    addu $v1, $a0, $zero
    bgez $a0, .L801B07D4
     sh $v0, 0x14($s0)
    addiu $a0, $a0, 0xF
.L801B07D4:
    sra $v0, $a0, 4
    subu $v0, $v1, $v0
.L801B07DC:
    beq $s1, $zero, .L801B07F0
     sh $v0, 0x18($s0)
    addu $a0, $s0, $zero
    jal GetBlueLaserRayPlace
     addiu $a1, $s1, 0xC
.L801B07F0:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x10
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0814
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0814:
    lw $ra, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_laser2 801B082C RunBlueLaserEffect
# WHAT IT DOES: Runs the effect on one target.
# HOW: The first frame starts the light, 400 before the attacker, and ten rays that reach the target after 10 frames, one above the other. Every
#      second one goes round the other way. In frame 10 the target is hit, and in the four after that sparks fly around it.
# Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
.section .text.RunBlueLaserEffect, "ax", @progbits
.globl RunBlueLaserEffect
RunBlueLaserEffect:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x68
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0D08
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0B88
     nop
    lui $a0, %hi(DrawBlueLaserLight)
    addiu $a0, $a0, %lo(DrawBlueLaserLight)
    jal StartEffectTask
     lui $s3, 0x6666
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    sh $zero, 0x10($s1)
    sh $zero, 0xC($s1)
    lh $v1, 0xC($s2)
    lh $a0, 0x4($s2)
    lh $v0, 0x10($s2)
    lh $a1, 0x8($s2)
    subu $a0, $v1, $a0
    jal ratan2
     subu $a1, $v0, $a1
    addiu $a0, $s1, 0xC
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    sh $v0, 0xE($s1)
    ori $v0, $zero, 0x190
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    jal RotMatrixYXZ
     sh $v0, 0x14($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    jal RotTransSV
     addiu $a2, $sp, 0x40
    lhu $v0, 0x4($s2)
    lhu $v1, 0x10($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x12($sp)
    addu $s0, $zero, $zero
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v1, 0x8($s2)
    lhu $v0, 0xE($s1)
    lhu $a0, 0x14($sp)
    addiu $v0, $v0, -0x400
    addu $v1, $v1, $a0
    sh $v0, 0xE($s1)
    sh $v1, 0x8($s1)
    lh $a0, 0x1C($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x18
    lhu $v0, 0x1A($sp)
    ori $s3, $s3, 0x6667
    addiu $v0, $v0, -0xC8
    sll $s4, $v0, 16
    sra $s5, $s4, 31
.L801B09A0:
    lui $a0, %hi(MoveBlueLaserRay)
    addiu $a0, $a0, %lo(MoveBlueLaserRay)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a1, %hi(effect_tasks)
    addiu $a1, $a1, %lo(effect_tasks)
    lhu $v1, 0x4($s2)
    lhu $a0, 0x10($sp)
    addu $s1, $v0, $a1
    addu $v1, $v1, $a0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lhu $v1, 0x14($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    lh $a0, 0xC($s2)
    lh $v0, 0x4($s1)
    nop
    subu $a0, $a0, $v0
    mult $a0, $s3
    mfhi $a1
    sra $v0, $s4, 16
    mult $v0, $s3
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $s5
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    mult $v1, $v0
    lh $v0, 0x6($s1)
    mflo $v1
    subu $v1, $v1, $v0
    mult $v1, $s3
    sra $a0, $a0, 31
    sra $a1, $a1, 2
    subu $a1, $a1, $a0
    sh $a1, 0xC($s1)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $s3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    andi $v0, $s0, 0x1
    bne $v0, $zero, .L801B0AE4
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0AB8
     nop
    addiu $v0, $v1, 0x1FF
.L801B0AB8:
    sra $v0, $v0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    lui $v1, %hi(blue_laser_winding_side)
    lh $v1, %lo(blue_laser_winding_side)($v1)
    addiu $v0, $v0, -0x100
    sh $v0, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    j .L801B0B28
     sll $v0, $v0, 7
.L801B0AE4:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0B00
     sra $v0, $v0, 9
    addiu $v0, $v1, 0x1FF
    sra $v0, $v0, 9
.L801B0B00:
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    lui $v1, %hi(blue_laser_winding_side)
    lh $v1, %lo(blue_laser_winding_side)($v1)
    addiu $v0, $v0, 0x700
    sh $v0, 0x14($s1)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    subu $v0, $zero, $v0
.L801B0B28:
    sh $v0, 0x16($s1)
    sll $v0, $s0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal rsin
     sh $zero, 0x18($s1)
    addiu $a0, $s0, 0x1
    addu $s0, $a0, $zero
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    addiu $v1, $v1, 0x12C
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0xA
    bne $a0, $zero, .L801B09A0
     sh $v1, 0x1A($s1)
.L801B0B88:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801B0BA4
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B0BA4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xB
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0CE4
     nop
    lui $a0, %hi(DrawBlueLaserSpark)
    addiu $a0, $a0, %lo(DrawBlueLaserSpark)
    jal StartEffectTask
     lui $s0, 0x1062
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
     ori $s0, $s0, 0x4DD3
    jal func_80042DA8
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    sh $a1, 0x8($s1)
.L801B0CE4:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0D08
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0D08:
    lw $ra, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_laser2 801B0E20 StartBlueLaserOnTargets
# WHAT IT DOES: Starts the effect: its packets, its textures, its sound, and one task for each target, four frames apart.
# HOW: All pieces are free at first.
# Entry: the targets, one bit for each actor; the attacker. Exit: the running tasks.
.section .text.StartBlueLaserOnTargets, "ax", @progbits
.globl StartBlueLaserOnTargets
StartBlueLaserOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(BlueLaserPacketBufferTask)
    addiu $a0, $a0, %lo(BlueLaserPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(blue_laser_textures)
    addiu $a0, $a0, %lo(blue_laser_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartBlueLaserOnTarget)
    addiu $a3, $a3, %lo(StartBlueLaserOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x6C
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    addu $a0, $zero, $zero
    sll $v1, $a0, 16
.L801B0E8C:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(blue_laser_pieces)
    addiu $at, $at, %lo(blue_laser_pieces)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $a0, 0x1
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F4
    bne $v0, $zero, .L801B0E8C
     sll $v1, $a0, 16
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
