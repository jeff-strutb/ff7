# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss 801B1288 FlashLasboss1Screen
# WHAT IT DOES: A task that flashes the whole picture, white at first, then red.
# HOW: Red goes down over 60 frames, green and blue over 20.
# Entry: nothing. Exit: nothing.
.section .text.FlashLasboss1Screen, "ax", @progbits
.globl FlashLasboss1Screen
FlashLasboss1Screen:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $s1, $zero, 0x3C
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $s1, $v0
    sll $a1, $v0, 2
    sll $v0, $v0, 18
    bgez $v0, .L801B12D8
     subu $a0, $s1, $v1
    addu $a1, $zero, $zero
.L801B12D8:
    sll $a0, $a0, 18
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sra $a0, $a0, 16
    jal AddScreenColour
     addu $a2, $a1, $zero
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B132C
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s1, .L801B132C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B132C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lasboss 801B1344 DrawLasboss1OrbSpark
# WHAT IT DOES: A task that draws and moves one spark that flies into the orb.
# HOW: Straight on for ten frames, always with the same picture.
# Entry: nothing; the running task has the place and the step. Exit: nothing.
.section .text.DrawLasboss1OrbSpark, "ax", @progbits
.globl DrawLasboss1OrbSpark
DrawLasboss1OrbSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1000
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
    lui $a0, %hi(lasboss1_orb_spark_request)
    addiu $a0, $a0, %lo(lasboss1_orb_spark_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B1408
     nop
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
    sra $v0, $v0, 16
    sh $v1, 0x8($s0)
    ori $v1, $zero, 0xA
    bne $v0, $v1, .L801B1408
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1408:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_lasboss 801B14D4 DrawLasboss1Bolt
# WHAT IT DOES: A task that draws one bolt.
# HOW: Three times as large as its picture and with the turn of the task before the camera. It runs through its animation once.
# Entry: nothing; the running task has the place and the turn. Exit: nothing.
.section .text.DrawLasboss1Bolt, "ax", @progbits
.globl DrawLasboss1Bolt
DrawLasboss1Bolt:
    addiu $sp, $sp, -0x70
    addu $a0, $zero, $zero
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
.L801B1504:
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
    bne $v1, $zero, .L801B1504
     sh $zero, 0x20($v0)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    addiu $a1, $sp, 0x44
    jal RotTrans
     addiu $a2, $sp, 0x58
    addiu $a0, $s1, 0xC
    addiu $a1, $sp, 0x10
    ori $v0, $zero, 0x3000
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
    lui $v1, %hi(D_801D6AD8)
    addiu $v1, $v1, %lo(D_801D6AD8)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B1608
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(lasboss1_bolt_frames)
    lw $v1, %lo(lasboss1_bolt_frames)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1608
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1608:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_lasboss 801B1620 DrawLasboss1Orb
# WHAT IT DOES: A task that draws the orb and starts the sparks and bolts around it.
# HOW: It grows for 70 frames and shrinks for 40. In the first 60, two sparks in each frame begin ten steps away and fly into the middle; and
#      one time in four a bolt with a hit picture stands somewhere on its edge.
# Entry: nothing; the running task has the place and the size. Exit: the tasks it starts.
.section .text.DrawLasboss1Orb, "ax", @progbits
.globl DrawLasboss1Orb
DrawLasboss1Orb:
    addiu $sp, $sp, -0x68
    addiu $a2, $zero, -0x190
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $a1, 0x18($s2)
    jal PlaceScaledBillboard
     addiu $a0, $s2, 0x4
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $a0, %hi(lasboss1_orb_request)
    addiu $a0, $a0, %lo(lasboss1_orb_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B19F4
     nop
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3C
    beq $v0, $zero, .L801B19A0
     addiu $s1, $sp, 0x20
    addu $s3, $zero, $zero
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
.L801B16D4:
    lui $a0, %hi(DrawLasboss1OrbSpark)
    addiu $a0, $a0, %lo(DrawLasboss1OrbSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s5, %hi(effect_tasks)
    addiu $s5, $s5, %lo(effect_tasks)
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s5
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x320
    jal func_80042DA8
     sh $v0, 0x10($sp)
    mult $v0, $s4
    addiu $a0, $sp, 0x10
    addu $a1, $s1, $zero
    sra $v1, $v0, 31
    sh $zero, 0x14($sp)
    mfhi $a2
    sra $a2, $a2, 9
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x320
    jal RotMatrixZYX
     sh $v0, 0x12($sp)
    addu $a0, $s1, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $a0, %hi(lasboss1_orb_spark_step)
    addiu $a0, $a0, %lo(lasboss1_orb_spark_step)
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    lh $v0, 0xC($s0)
    lh $a0, 0xE($s0)
    subu $v0, $zero, $v0
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    lhu $v0, 0x4($s0)
    subu $a0, $zero, $a0
    addu $v0, $v0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lh $a0, 0x10($s0)
    addu $v0, $v0, $v1
    subu $a0, $zero, $a0
    sh $v0, 0x6($s0)
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    lhu $v1, 0x8($s0)
    sll $v0, $v0, 1
    addu $v1, $v1, $v0
    bne $a1, $zero, .L801B16D4
     sh $v1, 0x8($s0)
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B19A0
     nop
    jal func_80042DA8
     nop
    addu $a1, $v0, $zero
    bgez $a1, .L801B1864
     addu $s1, $a1, $zero
    addiu $s1, $a1, 0xFFF
.L801B1864:
    lui $a0, 0x6666
    lhu $v1, 0x18($s2)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $s1, $s1, 12
    sll $s1, $s1, 12
    subu $s1, $a1, $s1
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    addu $a0, $s1, $zero
    sra $v1, $v1, 31
    mfhi $s0
    sra $s0, $s0, 1
    subu $s0, $s0, $v1
    jal rcos
     addiu $s0, $s0, 0xC8
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    addu $a0, $s1, $zero
    lhu $v1, 0x4($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x18($sp)
    mult $v0, $s0
    lhu $v1, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x1A($sp)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawLasboss1Bolt)
    addiu $a0, $a0, %lo(DrawLasboss1Bolt)
    jal StartEffectTask
     sh $v0, 0x1C($sp)
    sll $v0, $v0, 5
    lhu $v1, 0x18($sp)
    addu $s0, $v0, $s5
    sh $v1, 0x4($s0)
    lhu $v0, 0x1A($sp)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x1C($sp)
    sh $zero, 0xC($s0)
    sh $zero, 0xE($s0)
    jal func_80042DA8
     sh $v0, 0x8($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    lui $a0, %hi(DrawLasboss1HitPicture)
    addiu $a0, $a0, %lo(DrawLasboss1HitPicture)
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x670
    jal StartEffectTask
     sh $v0, 0x10($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x18($sp)
    addu $s0, $v0, $s5
    sh $v1, 0x4($s0)
    lhu $v0, 0x1A($sp)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x1C($sp)
    nop
    sh $v0, 0x8($s0)
.L801B19A0:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x46
    beq $v0, $zero, .L801B19C0
     nop
    lhu $v0, 0x18($s2)
    j .L801B19CC
     addiu $v0, $v0, 0x50
.L801B19C0:
    lhu $v0, 0x18($s2)
    nop
    addiu $v0, $v0, -0x28
.L801B19CC:
    sh $v0, 0x18($s2)
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x6E
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B19F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B19F4:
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

# @routine m_lasboss 801B1A1C DrawLasboss1Dust
# WHAT IT DOES: A task that draws one puff of dust that circles around a place and rises.
# HOW: The circle gets wider and the puff rises faster in every frame. It runs through its animation once.
# Entry: nothing; the running task has the middle, the angle, the distance and the size. Exit: nothing.
.section .text.DrawLasboss1Dust, "ax", @progbits
.globl DrawLasboss1Dust
DrawLasboss1Dust:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a0, 0x14($s0)
    jal rsin
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    lh $a0, 0x14($s0)
    jal rcos
     nop
    lh $v1, 0x18($s0)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    lhu $v0, 0x6($s0)
    addiu $a0, $sp, 0x10
    sh $v0, 0x12($sp)
    lh $a1, 0x1A($s0)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801D6AFC)
    addiu $v1, $v1, %lo(D_801D6AFC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lasboss1_next_packet)
    lw $a3, %lo(lasboss1_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lasboss1_next_packet)
    sw $v0, %lo(lasboss1_next_packet)($at)
    bne $v1, $zero, .L801B1B58
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0xE($s0)
    nop
    addu $v0, $v0, $v1
    lhu $v1, 0x18($s0)
    sh $v0, 0x6($s0)
    lhu $v0, 0x14($s0)
    addiu $v1, $v1, 0x28
    sh $v1, 0x18($s0)
    lhu $v1, 0xE($s0)
    addiu $v0, $v0, -0x40
    sh $v0, 0x14($s0)
    lhu $v0, 0x2($s0)
    addiu $v1, $v1, -0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0xE($s0)
    lui $v1, %hi(D_801D6100)
    lw $v1, %lo(D_801D6100)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1B58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1B58:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
