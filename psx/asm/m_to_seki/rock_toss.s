# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_to_seki 801B1158 PrepareRockTossPieces
# WHAT IT DOES: Gives the 20 pieces of the rock their start and a random way to fly.
# HOW: Every piece starts in the middle. Its step is 600 long, turned about two axes by random angles.
# Entry: nothing. Exit: the tables of places and steps.
.section .text.PrepareRockTossPieces, "ax", @progbits
.globl PrepareRockTossPieces
PrepareRockTossPieces:
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x48($sp)
    sw $s0, 0x40($sp)
    sll $s0, $s1, 16
.L801B1170:
    sra $s0, $s0, 13
    lui $v0, %hi(rock_toss_piece_places)
    addiu $v0, $v0, %lo(rock_toss_piece_places)
    addu $v0, $s0, $v0
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    ori $v0, $zero, 0x258
    lui $at, %hi(rock_toss_piece_places)
    addiu $at, $at, %lo(rock_toss_piece_places)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    jal func_80042DA8
     sh $v0, 0x3C($sp)
    jal func_80042DA8
     sh $v0, 0x30($sp)
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x10
    sh $v0, 0x32($sp)
    jal RotMatrixYXZ
     sh $zero, 0x34($sp)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x38
    lui $a2, %hi(rock_toss_piece_steps)
    addiu $a2, $a2, %lo(rock_toss_piece_steps)
    jal ApplyMatrixSV
     addu $a2, $s0, $a2
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B1170
     sll $s0, $s1, 16
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_to_seki 801B1214 MoveRockTossPieces
# WHAT IT DOES: Moves the 20 pieces of the broken rock on by one frame.
# HOW: Adds its step to the place of each.
# Entry: nothing. Exit: the table of places.
.section .text.MoveRockTossPieces, "ax", @progbits
.globl MoveRockTossPieces
MoveRockTossPieces:
    addu $t0, $zero, $zero
.L801B1218:
    sll $v0, $t0, 16
    sra $v0, $v0, 13
    addiu $a1, $t0, 0x1
    addu $t0, $a1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x14
    lui $at, %hi(rock_toss_piece_places)
    addiu $at, $at, %lo(rock_toss_piece_places)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(rock_toss_piece_steps)
    addiu $at, $at, %lo(rock_toss_piece_steps)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801B9E96)
    addiu $at, $at, %lo(D_801B9E96)
    addu $at, $at, $v0
    lhu $a2, 0x0($at)
    lui $at, %hi(D_801B9E98)
    addiu $at, $at, %lo(D_801B9E98)
    addu $at, $at, $v0
    lhu $a3, 0x0($at)
    addu $v1, $v1, $a0
    lui $at, %hi(rock_toss_piece_places)
    addiu $at, $at, %lo(rock_toss_piece_places)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801B9DF6)
    addiu $at, $at, %lo(D_801B9DF6)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801B9DF8)
    addiu $at, $at, %lo(D_801B9DF8)
    addu $at, $at, $v0
    lhu $a0, 0x0($at)
    addu $v1, $v1, $a2
    addu $a0, $a0, $a3
    lui $at, %hi(D_801B9DF6)
    addiu $at, $at, %lo(D_801B9DF6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801B9DF8)
    addiu $at, $at, %lo(D_801B9DF8)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    bne $a1, $zero, .L801B1218
     nop
    jr $ra
     nop

# @routine m_to_seki 801B12E0 RockTossPacketBufferTask
# WHAT IT DOES: Gives Rock Toss the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers. It ends when fewer than two effects' tasks are left.
# Entry: nothing. Exit: the packet pointer of the effect.
.section .text.RockTossPacketBufferTask, "ax", @progbits
.globl RockTossPacketBufferTask
RockTossPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(rock_toss_packet_buffers)
    addiu $v1, $v1, %lo(rock_toss_packet_buffers)
    sll $v0, $v0, 14
    addu $v0, $v0, $v1
    lui $at, %hi(rock_toss_packet_pointer)
    sw $v0, %lo(rock_toss_packet_pointer)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1338
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B1338:
    jr $ra
     nop

# @routine m_to_seki 801B1340 DrawRockTossPuff
# WHAT IT DOES: Draws one puff of dust and moves it on.
# HOW: A sprite that faces the camera. Its step shrinks to three quarters in each frame. It ends after the sprite's last picture.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.DrawRockTossPuff, "ax", @progbits
.globl DrawRockTossPuff
DrawRockTossPuff:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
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
    lui $v1, %hi(D_801B9DC0)
    addiu $v1, $v1, %lo(D_801B9DC0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(rock_toss_packet_pointer)
    lw $a3, %lo(rock_toss_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(rock_toss_packet_pointer)
    sw $v0, %lo(rock_toss_packet_pointer)($at)
    bne $v1, $zero, .L801B1484
     nop
    lh $v1, 0xC($s0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    bgez $v0, .L801B13DC
     nop
    addiu $v0, $v0, 0xFF
.L801B13DC:
    lh $v1, 0xE($s0)
    sra $v0, $v0, 8
    sh $v0, 0xC($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    bgez $v0, .L801B1400
     nop
    addiu $v0, $v0, 0xFF
.L801B1400:
    lh $v1, 0x10($s0)
    sra $v0, $v0, 8
    sh $v0, 0xE($s0)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    bgez $v0, .L801B1424
     nop
    addiu $v0, $v0, 0xFF
.L801B1424:
    sra $v0, $v0, 8
    sh $v0, 0x10($s0)
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801B9CF4)
    lw $v1, %lo(D_801B9CF4)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1484
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1484:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_to_seki 801B1498 RunTossedRock
# WHAT IT DOES: Draws the thrown rock and moves it on; at the target it breaks.
# HOW: For 20 frames the rock turns and flies in an arc, which is a sine added to the straight way. Then its triangles are drawn as loose
#      pieces that fly apart, half clear and darker by 16 each frame. The task ends after frame 28.
# Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
.section .text.RunTossedRock, "ax", @progbits
.globl RunTossedRock
RunTossedRock:
    addiu $sp, $sp, -0xA0
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x9C($sp)
    sw $s4, 0x98($sp)
    sw $s3, 0x94($sp)
    sw $s2, 0x90($sp)
    sw $s1, 0x8C($sp)
    sw $s0, 0x88($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x14
    beq $v0, $zero, .L801B15B8
     addu $s0, $v1, $zero
    lui $a0, %hi(rock_toss_rock_turn)
    addiu $a0, $a0, %lo(rock_toss_rock_turn)
    addiu $a1, $sp, 0x20
    subu $v0, $zero, $v1
    sll $v0, $v0, 7
    jal RotMatrixYXZ
     sh $v0, 0x0($a0)
    lui $a1, %hi(rock_toss_rock_scale)
    addiu $a1, $a1, %lo(rock_toss_rock_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lh $v0, 0x4($s4)
    nop
    sw $v0, 0x34($sp)
    lh $v0, 0x2($s4)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x20
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    lh $v0, 0x6($s4)
    addiu $s0, $sp, 0x60
    subu $v0, $v0, $v1
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(rock_toss_rock_request)
    addiu $a0, $a0, %lo(rock_toss_rock_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(rock_toss_packet_pointer)
    lw $a3, %lo(rock_toss_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    j .L801B1688
     nop
.L801B15B8:
    lui $a0, %hi(rock_toss_rock_turn)
    addiu $a0, $a0, %lo(rock_toss_rock_turn)
    lui $s3, %hi(D_801B9DC8)
    addiu $s3, $s3, %lo(D_801B9DC8)
    ori $v0, $zero, 0x8
    addiu $s0, $s0, -0x14
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $v1, $s0, 4
    sw $v0, 0x0($s3)
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    lui $at, %hi(D_801B9DCE)
    sh $v0, %lo(D_801B9DCE)($at)
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x20
    lui $a1, %hi(rock_toss_rock_scale)
    addiu $a1, $a1, %lo(rock_toss_rock_scale)
    jal ScaleMatrix
     addiu $a0, $sp, 0x20
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s4)
    addiu $a1, $sp, 0x20
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s4)
    addiu $s2, $sp, 0x60
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s4)
    addu $a2, $s2, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(rock_toss_piece_turn)
    addiu $a0, $a0, %lo(rock_toss_piece_turn)
    addiu $s1, $sp, 0x40
    addu $a1, $s1, $zero
    sll $s0, $s0, 8
    jal RotMatrixYXZ
     sh $s0, 0x0($a0)
    addiu $a0, $s3, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(rock_toss_packet_pointer)
    lw $a3, %lo(rock_toss_packet_pointer)($a3)
    lui $v0, %hi(rock_toss_piece_places)
    addiu $v0, $v0, %lo(rock_toss_piece_places)
    sw $v0, 0x10($sp)
    sw $s2, 0x14($sp)
    sw $s1, 0x18($sp)
    jal DrawBrokenRockModel
     addiu $a1, $a1, 0x70
.L801B1688:
    lui $at, %hi(rock_toss_packet_pointer)
    sw $v0, %lo(rock_toss_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1718
     nop
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B16EC
     nop
    lhu $v0, 0x4($s4)
    lhu $v1, 0xC($s4)
    lhu $a0, 0xE($s4)
    lhu $a1, 0x10($s4)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s4)
    lhu $v0, 0x6($s4)
    lhu $v1, 0x8($s4)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s4)
    j .L801B16F4
     sh $v1, 0x8($s4)
.L801B16EC:
    jal MoveRockTossPieces
     nop
.L801B16F4:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x1C
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1718
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1718:
    lw $ra, 0x9C($sp)
    lw $s4, 0x98($sp)
    lw $s3, 0x94($sp)
    lw $s2, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_to_seki 801B173C RunRockToss
# WHAT IT DOES: Runs Rock Toss at one target.
# HOW: Frame 0 throws the rock, which takes 20 frames to the target, and leaves a puff at the attacker. In frame 20 ten puffs fly off the
#      target in random directions, the battle is told of the hit and a sound is played. The task ends after 30 frames.
# Entry: nothing; the running task holds where the rock starts in place, the target's place in step, and the target. Exit: nothing.
.section .text.RunRockToss, "ax", @progbits
.globl RunRockToss
RunRockToss:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x58
    sw $s2, 0x48($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B196C
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B1878
     nop
    lui $a0, %hi(RunTossedRock)
    addiu $a0, $a0, %lo(RunTossedRock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s1)
    lui $a0, 0x6666
    sh $v0, 0x8($s0)
    lh $v1, 0xC($s1)
    lh $v0, 0x4($s1)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    lh $v1, 0xE($s1)
    lh $v0, 0x6($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    lh $v1, 0x10($s1)
    lh $v0, 0x8($s1)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    lui $a0, %hi(DrawRockTossPuff)
    addiu $a0, $a0, %lo(DrawRockTossPuff)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v1, 0x8($s1)
    addiu $v0, $zero, -0x50
    sh $zero, 0xC($s0)
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    sh $v1, 0x8($s0)
.L801B1878:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B1948
     nop
    addu $s3, $zero, $zero
    addiu $s2, $sp, 0x20
.L801B1890:
    lui $a0, %hi(DrawRockTossPuff)
    addiu $a0, $a0, %lo(DrawRockTossPuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s1)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x8($s0)
    ori $v0, $zero, 0x190
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    jal func_80042DA8
     sh $v0, 0x14($sp)
    jal func_80042DA8
     sh $v0, 0x18($sp)
    addiu $a0, $sp, 0x18
    addu $a1, $s2, $zero
    sh $v0, 0x1A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1C($sp)
    addu $a0, $s2, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addiu $a2, $s0, 0xC
    addiu $v0, $s3, 0x1
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1890
     nop
    lh $a0, 0x1C($s1)
    jal ShowTargetHit
     nop
    ori $a0, $zero, 0x14
    lh $a1, 0x1C($s1)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B1948:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B196C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B196C:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_to_seki 801B198C TossRockAtTarget
# WHAT IT DOES: Starts the rock at one target.
# HOW: Starts the task that runs the throw, with the places of a part of the attacker and a part of the target.
# Entry: target, attacker. Exit: nothing.
.section .text.TossRockAtTarget, "ax", @progbits
.globl TossRockAtTarget
TossRockAtTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunRockToss)
    addiu $a0, $a0, %lo(RunRockToss)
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
    lui $at, %hi(D_8015191E)
    addiu $at, $at, %lo(D_8015191E)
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
    lui $at, %hi(D_80151919)
    addiu $at, $at, %lo(D_80151919)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1E($s0)
    sh $s2, 0x1C($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_to_seki 801B1A58 StartRockTossOnTargets
# WHAT IT DOES: Starts Rock Toss at all targets.
# HOW: Starts the task that changes the packet buffer, loads the textures, throws at one target after the other, plays the sound and
#      prepares the pieces.
# Entry: targets, attacker. Exit: nothing.
.section .text.StartRockTossOnTargets, "ax", @progbits
.globl StartRockTossOnTargets
StartRockTossOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RockTossPacketBufferTask)
    addiu $a0, $a0, %lo(RockTossPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(rock_toss_textures)
    addiu $a0, $a0, %lo(rock_toss_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(TossRockAtTarget)
    addiu $a3, $a3, %lo(TossRockAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x163
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    jal PrepareRockTossPieces
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
