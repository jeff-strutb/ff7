# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tail 801B0684 DrawTailLaserBeam
# WHAT IT DOES: Draws the beam as it was in one frame of the sweep.
# HOW: A model that starts at the tail, points at the beam's place on the ground and is as long as the way there. It gets darker for 4 frames and
#      ends.
# Entry: nothing; the running task holds the place on the ground in step. Exit: the packet pointer moves on.
.section .text.DrawTailLaserBeam, "ax", @progbits
.globl DrawTailLaserBeam
DrawTailLaserBeam:
    addiu $sp, $sp, -0x90
    lui $a0, %hi(tail_laser_beam_turn)
    addiu $a0, $a0, %lo(tail_laser_beam_turn)
    sw $s1, 0x7C($sp)
    addiu $s1, $sp, 0x30
    addu $a1, $s1, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s3, $v0, $v1
    lui $s2, %hi(tail_laser_origin)
    addiu $s2, $s2, %lo(tail_laser_origin)
    lhu $v1, 0xC($s3)
    lhu $v0, 0x0($s2)
    nop
    subu $v1, $v1, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x70($sp)
    lhu $v1, 0xE($s3)
    lui $v0, %hi(D_801EAC8A)
    lhu $v0, %lo(D_801EAC8A)($v0)
    nop
    subu $v1, $v1, $v0
    mflo $a1
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x72($sp)
    lhu $v1, 0x10($s3)
    lui $v0, %hi(D_801EAC8C)
    lhu $v0, %lo(D_801EAC8C)($v0)
    nop
    subu $v1, $v1, $v0
    mflo $a0
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    mult $v0, $v0
    sh $v1, 0x74($sp)
    addu $a1, $a1, $a0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    addiu $a0, $sp, 0x70
    addiu $a1, $sp, 0x10
    jal BuildDirectionMatrix
     addu $s0, $v0, $zero
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    jal MulMatrix0
     addu $a2, $s1, $zero
    lui $v0, 0x64D3
    ori $v0, $v0, 0x19FF
    sll $s0, $s0, 16
    sra $s0, $s0, 4
    mult $s0, $v0
    addu $a0, $s1, $zero
    lui $v1, %hi(D_801D2C2C)
    addiu $v1, $v1, %lo(D_801D2C2C)
    addiu $a1, $v1, -0x4
    sra $s0, $s0, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $s0
    jal ScaleMatrix
     sw $v0, 0x0($v1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s1, $zero
    addiu $s0, $sp, 0x50
    lh $v0, 0x0($s2)
    lui $v1, %hi(D_801EAC8A)
    lh $v1, %lo(D_801EAC8A)($v1)
    lui $a3, %hi(D_801EAC8C)
    lh $a3, %lo(D_801EAC8C)($a3)
    addu $a2, $s0, $zero
    sw $v0, 0x44($sp)
    sw $v1, 0x48($sp)
    jal CompMatrix
     sw $a3, 0x4C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D2C22)
    addiu $v1, $v1, %lo(D_801D2C22)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s3)
    lui $a3, %hi(tail_laser_packet_pointer)
    lw $a3, %lo(tail_laser_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 10
    jal DrawEffectModel
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tail_laser_packet_pointer)
    sw $v0, %lo(tail_laser_packet_pointer)($at)
    bne $v1, $zero, .L801B0874
     ori $v1, $zero, 0x4
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0874
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0874:
    lw $ra, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @routine m_tail 801B0894 DrawTailLaserBlast
# WHAT IT DOES: Draws one blast that spreads over the ground at a target.
# HOW: A model that gets wider by a sine and fades by a cosine over 30 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawTailLaserBlast, "ax", @progbits
.globl DrawTailLaserBlast
DrawTailLaserBlast:
    addiu $sp, $sp, -0x60
    lui $a0, %hi(tail_laser_blast_turn)
    addiu $a0, $a0, %lo(tail_laser_blast_turn)
    sw $s0, 0x50($sp)
    addiu $s0, $sp, 0x30
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s1, 0x54($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rsin
     sll $a0, $a0, 1
    addu $a0, $s0, $zero
    lui $a1, %hi(tail_laser_blast_scale)
    addiu $a1, $a1, %lo(tail_laser_blast_scale)
    sll $v0, $v0, 13
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x2000
    lui $at, %hi(D_801D2C58)
    sw $v0, %lo(D_801D2C58)($at)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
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
    lh $v0, 0x2($s1)
    nop
    sll $a0, $v0, 4
    addu $a0, $a0, $v0
    jal rcos
     sll $a0, $a0, 1
    lui $v1, %hi(D_801D2C4A)
    addiu $v1, $v1, %lo(D_801D2C4A)
    addiu $a0, $v1, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tail_laser_packet_pointer)
    lw $a3, %lo(tail_laser_packet_pointer)($a3)
    srl $v0, $v0, 5
    sh $v0, 0x0($v1)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tail_laser_packet_pointer)
    sw $v0, %lo(tail_laser_packet_pointer)($at)
    bne $v1, $zero, .L801B09D0
     ori $v1, $zero, 0x1E
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B09D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09D0:
    lw $ra, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_tail 801B09E8 RunTailLaserHit
# WHAT IT DOES: Runs what happens at a target after the beam has passed it.
# HOW: Frame 0 throws 12 pieces out in a circle. Frames 0, 4 and 8 start a blast each on the edge of the target's body, a third of a turn apart.
#      Frames 0 to 5 start two puffs each, frames 19 to 29 two explosions each. The target is hit in frame 20. The task ends after
#      30 frames.
# Entry: nothing; the running task holds the target's middle in step and its number. Exit: nothing.
.section .text.RunTailLaserHit, "ax", @progbits
.globl RunTailLaserHit
RunTailLaserHit:
    addiu $sp, $sp, -0x60
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s5, 0x54($sp)
    sw $s4, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0F7C
     addu $s5, $v0, $v1
    lh $v0, 0x2($s5)
    nop
    bne $v0, $zero, .L801B0B20
     addu $s1, $zero, $zero
.L801B0A3C:
    lui $a0, %hi(DrawTailLaserSpark)
    addiu $a0, $a0, %lo(DrawTailLaserSpark)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0xC($s5)
    addu $s4, $v0, $v1
    sh $zero, 0x6($s4)
    sh $a0, 0x4($s4)
    lhu $v0, 0x10($s5)
    jal func_80042BE0
     sh $v0, 0x8($s4)
    subu $v1, $zero, $v0
    bgez $v1, .L801B0A84
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3FF
.L801B0A84:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    sll $s0, $v0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    jal rcos
     sh $v0, 0x14($s4)
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    jal rsin
     sh $v1, 0x38($sp)
    sll $a2, $s1, 16
    srl $a2, $a2, 8
    addiu $a0, $sp, 0x30
    addiu $a1, $sp, 0x10
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 7
    sh $v1, 0x3A($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x30($sp)
    sh $a2, 0x32($sp)
    jal RotMatrixYXZ
     sh $a2, 0x16($s4)
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x38
    jal ApplyMatrixSV
     addiu $a2, $s4, 0xC
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0A3C
     nop
.L801B0B20:
    lhu $v0, 0x2($s5)
    nop
    sll $s1, $v0, 16
    sra $v0, $s1, 16
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0C08
     nop
    lhu $v0, 0x2($s5)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B0C08
     nop
    lui $a0, %hi(DrawTailLaserBlast)
    addiu $a0, $a0, %lo(DrawTailLaserBlast)
    lh $a1, 0x1C($s5)
    nop
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $s2, 0x0($at)
    jal StartEffectTask
     sra $s1, $s1, 18
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s4, $v0, $v1
    sll $s0, $s1, 2
    addu $s0, $s0, $s1
    sll $s0, $s0, 2
    addu $s0, $s0, $s1
    sll $v0, $s0, 6
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    sll $s2, $s2, 16
    sra $s2, $s2, 16
    mult $v0, $s2
    lhu $v1, 0xC($s5)
    addu $a0, $s0, $zero
    sh $zero, 0x6($s4)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s4)
    mult $v0, $s2
    lhu $v1, 0x10($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s4)
.L801B0C08:
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x6
    beq $v0, $zero, .L801B0D20
     nop
    addu $s1, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B0C28:
    lui $a0, %hi(DrawTailLaserSmoke)
    addiu $a0, $a0, %lo(DrawTailLaserSmoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s4, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0xC($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042BE0
     sh $a0, 0x4($s4)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x6($s4)
    mult $v0, $s0
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x10($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    bne $a1, $zero, .L801B0C28
     sh $a0, 0x8($s4)
.L801B0D20:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, -0x13
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B0F3C
     nop
    lui $s1, %hi(DrawTailLaserPicture)
    addiu $s1, $s1, %lo(DrawTailLaserPicture)
    jal StartDrawTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(drawTasks)
    addiu $s2, $s2, %lo(drawTasks)
    jal func_80042BE0
     addu $s4, $v0, $s2
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    lui $s3, 0x1062
    ori $s3, $s3, 0x4DD3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s4)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0xE($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x6($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x8($s4)
    addu $a0, $s1, $zero
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2
    jal StartDrawTask
     sh $v0, 0x16($s4)
    sll $v0, $v0, 5
    jal func_80042BE0
     addu $s4, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x4($s4)
    subu $v0, $zero, $v0
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0xE($s5)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x6($s4)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s5)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042BE0
     sh $v1, 0x8($s4)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    sh $v0, 0x16($s4)
.L801B0F3C:
    lh $v1, 0x2($s5)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B0F58
     nop
    lh $a0, 0x1C($s5)
    jal ShowTargetHit
     nop
.L801B0F58:
    lhu $v0, 0x2($s5)
    ori $v1, $zero, 0x1E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0F7C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B0F7C:
    lw $ra, 0x58($sp)
    lw $s5, 0x54($sp)
    lw $s4, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_tail 801B0FA4 SweepTailLaser
# WHAT IT DOES: Sweeps the beam over the ground past the targets.
# HOW: Draws the light at the tail, a sprite and a model. Each frame leaves one beam at the present place, moves the place on, throws up a glowing
#      piece in every second frame and starts a small explosion. A target closer than 600 along the x axis is hit: its own task starts,
#      its bit is taken out and a sound is played. It ends after 15 frames.
# Entry: nothing; the running task holds the place on the ground and the step. Exit: the packet pointer moves on.
.section .text.SweepTailLaser, "ax", @progbits
.globl SweepTailLaser
SweepTailLaser:
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    lui $s0, %hi(tail_laser_origin)
    addiu $s0, $s0, %lo(tail_laser_origin)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x3000
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addu $a2, $zero, $zero
    sw $s2, 0x20($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    jal PlaceScaledBillboard
     addu $s4, $v0, $s2
    lh $v0, 0x2($s4)
    lui $v1, %hi(D_801D22B4)
    lw $v1, %lo(D_801D22B4)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1010
     nop
    break 7
.L801B1010:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1028
     lui $at, 0x8000
    bne $v0, $at, .L801B1028
     nop
    break 6
.L801B1028:
    mfhi $v1
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tail_laser_packet_pointer)
    lw $a3, %lo(tail_laser_packet_pointer)($a3)
    lui $v0, %hi(D_801D2C70)
    addiu $v0, $v0, %lo(D_801D2C70)
    addiu $a0, $v0, -0x8
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v1, 0x0($v0)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x1000
    lui $at, %hi(tail_laser_packet_pointer)
    sw $v0, %lo(tail_laser_packet_pointer)($at)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(tail_laser_glow_request)
    addiu $a0, $a0, %lo(tail_laser_glow_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(tail_laser_packet_pointer)
    lw $a3, %lo(tail_laser_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(tail_laser_packet_pointer)
    sw $v0, %lo(tail_laser_packet_pointer)($at)
    bne $v1, $zero, .L801B1428
     nop
    lui $a0, %hi(DrawTailLaserBeam)
    addiu $a0, $a0, %lo(DrawTailLaserBeam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s4)
    addu $s1, $v0, $s2
    sh $v1, 0xC($s1)
    lhu $v0, 0x8($s4)
    sh $zero, 0xE($s1)
    sh $v0, 0x10($s1)
    lhu $v0, 0x2($s4)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    addiu $v1, $v1, 0x3
    sh $v1, 0x16($s1)
    lhu $v0, 0x4($s4)
    lhu $a0, 0xC($s4)
    lhu $v1, 0x2($s4)
    addu $v0, $v0, $a0
    andi $v1, $v1, 0x1
    bne $v1, $zero, .L801B122C
     sh $v0, 0x4($s4)
    lui $a0, %hi(DrawTailLaserFragment)
    addiu $a0, $a0, %lo(DrawTailLaserFragment)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s4)
    addu $s1, $v0, $s2
    sh $v1, 0x4($s1)
    lhu $v0, 0x8($s4)
    sh $zero, 0x6($s1)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    bgez $v0, .L801B116C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B116C:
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
    bgez $v1, .L801B121C
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801B121C:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4
    sh $v0, 0x16($s1)
.L801B122C:
    lui $a0, %hi(DrawTailLaserPicture)
    addiu $a0, $a0, %lo(DrawTailLaserPicture)
    jal StartDrawTask
     lui $s0, 0x51EB
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    ori $s0, $s0, 0x851F
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x64
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    addu $s3, $zero, $zero
    lhu $a1, 0x8($s4)
    ori $v1, $zero, 0x5
    sh $v1, 0x16($s1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s1)
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x64
    sh $a1, 0x8($s1)
.L801B12E0:
    lui $v1, %hi(tail_laser_targets)
    lh $v1, %lo(tail_laser_targets)($v1)
    sll $v0, $s3, 16
    sra $s0, $v0, 16
    srav $v1, $v1, $s0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B13EC
     addiu $v0, $s3, 0x1
    addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $s2, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v1, 0x10($sp)
    lh $v0, 0x4($s4)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B1354
     nop
    subu $v0, $zero, $v0
.L801B1354:
    slti $v0, $v0, 0x258
    beq $v0, $zero, .L801B13EC
     addiu $v0, $s3, 0x1
    lui $a0, %hi(RunTailLaserHit)
    addiu $a0, $a0, %lo(RunTailLaserHit)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0xC
    ori $v0, $zero, 0x29
    sh $s3, 0x1C($s1)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x176
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x1
    lui $v1, %hi(tail_laser_targets)
    lhu $v1, %lo(tail_laser_targets)($v1)
    sllv $v0, $v0, $s0
    xor $v1, $v1, $v0
    lui $at, %hi(tail_laser_targets)
    sh $v1, %lo(tail_laser_targets)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $s3, 0x1
.L801B13EC:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B12E0
     ori $v1, $zero, 0xF
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1428
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1428:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_tail 801B144C RunTailLaser
# WHAT IT DOES: Runs Tail Laser.
# HOW: The first frame starts the sweep beside the targets' middle, plays the sound and darkens the stage. After 45 frames the stage gets its light
#      back and the task ends.
# Entry: nothing; the running task holds the targets' middle. Exit: nothing.
.section .text.RunTailLaser, "ax", @progbits
.globl RunTailLaser
RunTailLaser:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s1, 0x44($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1550
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B1520
     nop
    lui $a0, %hi(SweepTailLaser)
    addiu $a0, $a0, %lo(SweepTailLaser)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s0)
    addu $v0, $v0, $s1
    sh $zero, 0x6($v0)
    addiu $v1, $v1, 0x1000
    sh $v1, 0x4($v0)
    lhu $a0, 0x8($s0)
    addiu $v1, $zero, -0x222
    sh $v1, 0xC($v0)
    sh $zero, 0x10($v0)
    sh $zero, 0xE($v0)
    sh $a0, 0x8($v0)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x173
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $a0, $zero, 0xC00
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B1520:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x2D
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1550
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B1550:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_tail 801B1568 AimTailLaser
# WHAT IT DOES: Starts the attack Tail Laser.
# HOW: Starts the task for the packet buffers, keeps the targets, sends the pictures to the texture memory and starts the task that runs the attack.
#      It finds the tail's place, where the beam comes from, and the middle of all targets.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.AimTailLaser, "ax", @progbits
.globl AimTailLaser
AimTailLaser:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(TailLaserPacketBufferTask)
    addiu $a0, $a0, %lo(TailLaserPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a0, %hi(tail_laser_textures)
    addiu $a0, $a0, %lo(tail_laser_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(tail_laser_targets)
    sh $s1, %lo(tail_laser_targets)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(RunTailLaser)
    addiu $a0, $a0, %lo(RunTailLaser)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    sh $a0, 0x1E($s0)
    lui $at, %hi(D_80151D1A)
    addiu $at, $at, %lo(D_80151D1A)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(tail_laser_origin)
    addiu $a2, $a2, %lo(tail_laser_origin)
    jal GetActorBonePosition
     nop
    addu $a0, $s1, $zero
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
