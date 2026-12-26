# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_erave 801B0494 EarthRaveLavaTask
# WHAT IT DOES: Throws up the lava of one blow and draws it.
# HOW: Each blow has 100 drops of its own. In the first two frames 12 drops start, faster and larger when the blow did harm. A drop gets
#      darker and smaller; it falls faster and faster and is gone when it comes to the ground or after 15 frames. The task ends after 20.
# Entry: nothing; the running task holds the place, the blow in valueD and the harm in stepD. Exit: the packet pointer moves on.
.section .text.EarthRaveLavaTask, "ax", @progbits
.globl EarthRaveLavaTask
EarthRaveLavaTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x18($s3)
    lui $s1, %hi(D_801D1374)
    addiu $s1, $s1, %lo(D_801D1374)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $v0, %hi(earth_rave_lava_drops)
    addiu $v0, $v0, %lo(earth_rave_lava_drops)
    addu $s4, $v1, $v0
    addu $s0, $s4, $zero
.L801B0504:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B0614
     addiu $v0, $zero, -0x80
    lbu $v1, 0x2($s0)
    nop
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    sb $v0, 0x2($s1)
    sb $v0, 0x1($s1)
    sb $v0, 0x0($s1)
    lhu $a2, 0x16($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s1, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(earth_rave_packets)
    lw $a3, %lo(earth_rave_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(earth_rave_packets)
    sw $v0, %lo(earth_rave_packets)($at)
    bne $v1, $zero, .L801B0614
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0xE($s0)
    lhu $a0, 0x12($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x12($s0)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $v0
    lhu $v0, 0x16($s0)
    sh $v1, 0x12($s0)
    lh $v1, 0x6($s0)
    addiu $v0, $v0, -0x40
    bgtz $v1, .L801B0600
     sh $v0, 0x16($s0)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0604
     nop
.L801B0600:
    sh $zero, 0x0($s0)
.L801B0604:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0614:
    addiu $s0, $s0, 0x18
    addiu $v0, $s4, 0x960
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B0504
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A80
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B0654
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0654:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0A70
     addu $v1, $zero, $zero
    ori $s7, $zero, 0x1800
    addu $s6, $zero, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
.L801B0678:
    addu $a0, $s4, $zero
.L801B067C:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B06A0
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B067C
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B06A0:
    beq $v0, $zero, .L801B0A70
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s1, $v0, $s4
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s1)
    jal func_80042DA8
     sh $zero, 0x2($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x64
    jal func_80042DA8
     sh $a0, 0x4($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x6($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x64
    jal func_80042DA8
     sh $a0, 0x6($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x8($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x64
    sh $a0, 0x8($s1)
    lh $v0, 0x1A($s3)
    nop
    blez $v0, .L801B08EC
     nop
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B07A8
     nop
    addiu $v0, $v1, 0xFFF
.L801B07A8:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lui $v1, 0xAC76
    ori $v1, $v1, 0x9185
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rsin
     addiu $s2, $v0, 0x8C
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0xF2B9
    ori $v1, $v1, 0xD649
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 4
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x78
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xE($s1)
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x10
    jal func_80042DA8
     sh $v0, 0x12($s1)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    lh $a0, 0x2($s3)
    subu $v0, $v0, $v1
    sll $a0, $a0, 9
    addiu $a0, $a0, -0x600
    j .L801B0A50
     subu $s0, $v0, $a0
.L801B08EC:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0904
     nop
    addiu $v0, $v1, 0xFFF
.L801B0904:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 6
    subu $v1, $v1, $a1
    sll $a1, $v1, 1
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    jal rsin
     addiu $s2, $v0, 0x46
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    mult $v0, $v1
    addu $a0, $s0, $zero
    sra $v1, $v0, 31
    mfhi $a1
    addu $a1, $a1, $v0
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3C
    subu $v0, $zero, $v0
    jal rcos
     sh $v0, 0xE($s1)
    mult $v0, $s2
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 2
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x8
    jal func_80042DA8
     sh $v0, 0x12($s1)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    lh $a1, 0x2($s3)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 10
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 8
    subu $v0, $v0, $a0
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 7
    addiu $v1, $v1, -0x400
    subu $s0, $v0, $v1
.L801B0A50:
    mult $s7, $s0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s1)
    addiu $s6, $s6, 0x1
    slti $v0, $s6, 0xC
    bne $v0, $zero, .L801B0678
     addu $v1, $zero, $zero
.L801B0A70:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0A80:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_erave 801B0AB0 DrawEarthRaveSmokeTask
# WHAT IT DOES: Draws one cloud of smoke that a blow drives out.
# HOW: The sprite is turned from straight up into the way it flies. It gets slower and longer and ends after 15 frames.
# Entry: nothing; the running task holds the place, the way and the size. Exit: the packet pointer moves on.
.section .text.DrawEarthRaveSmokeTask, "ax", @progbits
.globl DrawEarthRaveSmokeTask
DrawEarthRaveSmokeTask:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(earth_rave_smoke_up)
    addiu $a0, $a0, %lo(earth_rave_smoke_up)
    addiu $a1, $sp, 0x40
    sw $s0, 0x60($sp)
    addiu $s0, $sp, 0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lw $v0, 0xC($s1)
    lw $v1, 0x10($s1)
    lw $a3, 0x14($s1)
    lw $t0, 0x18($s1)
    sw $v0, 0x40($sp)
    sw $v1, 0x44($sp)
    sw $a3, 0x48($sp)
    sw $t0, 0x4C($sp)
    jal AngleBetweenVectors
     addu $a2, $s0, $zero
    addu $a0, $v0, $zero
    addiu $a1, $sp, 0x10
    jal BuildAxisAngleMatrix
     addu $a2, $s0, $zero
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x1C($s1)
    addiu $a0, $sp, 0x10
    sw $v0, 0x38($sp)
    sw $v0, 0x30($sp)
    lh $v0, 0x1E($s1)
    addiu $a1, $sp, 0x30
    jal ScaleMatrix
     sw $v0, 0x34($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    lui $v1, %hi(D_801D1384)
    addiu $v1, $v1, %lo(D_801D1384)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(earth_rave_packets)
    lw $a3, %lo(earth_rave_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $v1, 0x2($s1)
    lui $at, %hi(earth_rave_packets)
    sw $v0, %lo(earth_rave_packets)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B0BD4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0BD4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0C84
     nop
    lh $v1, 0xA($s1)
    lw $v0, 0x40($sp)
    nop
    mult $v1, $v0
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lh $v1, 0xA($s1)
    lw $v0, 0x44($sp)
    nop
    mult $v1, $v0
    lhu $a1, 0x2($s1)
    lh $a0, 0xA($s1)
    addiu $a1, $a1, 0x1
    lhu $v1, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s1)
    lw $v0, 0x48($sp)
    lhu $v1, 0xA($s1)
    mult $a0, $v0
    sh $a1, 0x2($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lhu $a0, 0x1E($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xA($s1)
    lhu $v1, 0x8($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 20
    addu $a0, $a0, $v0
    sh $a0, 0x1E($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s1)
.L801B0C84:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_erave 801B0C9C DrawEarthRaveWhirlTask
# WHAT IT DOES: Draws the whirl on the ground of a strong blow.
# HOW: A half clear model that spins, a little slower each frame, and gets smaller. It ends after 8 frames or when nothing is left of it.
# Entry: nothing; the running task holds the place, the turn in stepX and the size in stepZ. Exit: the packet pointer moves on.
.section .text.DrawEarthRaveWhirlTask, "ax", @progbits
.globl DrawEarthRaveWhirlTask
DrawEarthRaveWhirlTask:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x10($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(earth_rave_packets)
    lw $a3, %lo(earth_rave_packets)($a3)
    lui $v0, %hi(earth_rave_whirl_model)
    addiu $v0, $v0, %lo(earth_rave_whirl_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(earth_rave_packets)
    sw $v0, %lo(earth_rave_packets)($at)
    slti $v1, $v1, 0x8
    bne $v1, $zero, .L801B0DC4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0DC4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E40
     nop
    lhu $v0, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $v1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 21
    subu $v1, $v1, $v0
    lhu $v0, 0x10($s1)
    lhu $a0, 0x12($s1)
    sh $v1, 0xE($s1)
    lhu $v1, 0x12($s1)
    subu $v0, $v0, $a0
    sh $v0, 0x10($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lh $a0, 0x10($s1)
    subu $v1, $v1, $v0
    bgez $a0, .L801B0E30
     sh $v1, 0x12($s1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0E30:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0E40:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_erave 801B0E58 DrawEarthRaveRockTask
# WHAT IT DOES: Draws one rock that a strong blow breaks out of the ground.
# HOW: One of four models that tumbles and rises faster and faster. From frame 10 on it is half clear and gets darker; it ends after 16.
# Entry: nothing; the running task holds the place, the turn, the size and which model. Exit: the packet pointer moves on.
.section .text.DrawEarthRaveRockTask, "ax", @progbits
.globl DrawEarthRaveRockTask
DrawEarthRaveRockTask:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x14($s1)
    addiu $s0, $sp, 0x18
    sh $zero, 0x12($sp)
    sh $v0, 0x10($sp)
    lhu $v0, 0x18($s1)
    addu $a1, $s0, $zero
    jal RotMatrix
     sh $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x1C($s1)
    addiu $a1, $sp, 0x38
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x1E($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(earth_rave_rock_models)
    addiu $at, $at, %lo(earth_rave_rock_models)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lui $at, %hi(D_1F800000)
    sw $v1, %lo(D_1F800000)($at)
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B0FA4
     lui $a0, 0x1F80
    ori $v0, $zero, 0x8
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lh $v1, 0x2($s1)
    nop
    addiu $v1, $v1, -0xA
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    ori $v1, $zero, 0x80
    subu $v1, $v1, $v0
    lui $at, %hi(D_1F80000A)
    sh $v1, %lo(D_1F80000A)($at)
.L801B0FA4:
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(earth_rave_packets)
    lw $a3, %lo(earth_rave_packets)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(earth_rave_packets)
    sw $v0, %lo(earth_rave_packets)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B0FDC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0FDC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B105C
     lui $a0, 0x9249
    ori $a0, $a0, 0x2493
    lhu $a3, 0x2($s1)
    lhu $t0, 0xE($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0xE($s1)
    lhu $a1, 0x1A($s1)
    addiu $a3, $a3, 0x1
    sll $a2, $t0, 16
    sra $t1, $a2, 16
    mult $t1, $a0
    addu $v0, $v0, $v1
    sh $v0, 0x6($s1)
    lhu $v0, 0x14($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x18($s1)
    sra $a2, $a2, 31
    sh $a3, 0x2($s1)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x14($s1)
    sh $v1, 0x18($s1)
    mfhi $v0
    addu $v0, $v0, $t1
    sra $v0, $v0, 2
    subu $v0, $v0, $a2
    addu $t0, $t0, $v0
    sh $t0, 0xE($s1)
.L801B105C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_erave 801B1074 EarthRaveBurstTask
# WHAT IT DOES: Runs what shows of one blow.
# HOW: Lava comes with every blow. A blow that misses has nothing else. From the third blow on 12 clouds of smoke fly out one frame later, and
#      from the fourth on a whirl and rocks come with the lava and the camera shakes for 3 frames. Later blows have more and larger rocks.
# Entry: nothing; the running task holds the place, the blow in valueD and the harm in stepD. Exit: the tasks of the parts run.
.section .text.EarthRaveBurstTask, "ax", @progbits
.globl EarthRaveBurstTask
EarthRaveBurstTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1758
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B112C
     nop
    lui $a0, %hi(EarthRaveLavaTask)
    addiu $a0, $a0, %lo(EarthRaveLavaTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s0, $v0, $s0
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lhu $v0, 0x18($s2)
    nop
    sh $v0, 0x18($s0)
    lh $v0, 0x18($s2)
    nop
    beq $v0, $zero, .L801B1124
     addiu $v0, $zero, -0x1
    lhu $v0, 0x1A($s2)
.L801B1124:
    nop
    sh $v0, 0x1A($s0)
.L801B112C:
    lh $v0, 0x1A($s2)
    nop
    bgez $v0, .L801B1148
     ori $v0, $zero, 0x1
    addiu $v0, $zero, -0x1
    j .L801B1758
     sh $v0, 0x0($s2)
.L801B1148:
    lh $v1, 0x2($s2)
    nop
    bne $v1, $v0, .L801B12D4
     nop
    lh $v0, 0x18($s2)
    nop
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B12D4
     nop
    addu $s3, $zero, $zero
.L801B1170:
    lui $a0, %hi(DrawEarthRaveSmokeTask)
    addiu $a0, $a0, %lo(DrawEarthRaveSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     nop
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x44
    jal func_80042DA8
     sh $v0, 0xA($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1210
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1210:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0xC($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1238
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1238:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x10($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B125C
     addiu $a0, $s0, 0xC
    addiu $v0, $v1, 0xFFF
.L801B125C:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x14($s0)
    jal func_80042DA8
     ori $s1, $zero, 0x2580
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA00
    mult $v0, $s1
    addiu $s3, $s3, 0x1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x1C($s0)
    sh $v0, 0x1E($s0)
    slti $v0, $s3, 0xC
    bne $v0, $zero, .L801B1170
     nop
.L801B12D4:
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B16D8
     nop
    lh $v0, 0x18($s2)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1410
     nop
    lui $a0, %hi(DrawEarthRaveWhirlTask)
    addiu $a0, $a0, %lo(DrawEarthRaveWhirlTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     sh $zero, 0x6($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1354
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B1354:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    lui $a1, 0x1062
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xF0
    sh $v0, 0xE($s0)
    lh $v1, 0x18($s2)
    ori $a1, $a1, 0x4DD3
    addiu $v1, $v1, -0x2
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x514
    sll $v0, $v0, 12
    mult $v0, $a1
    lui $a2, 0x9249
    ori $a2, $a2, 0x2493
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $a0, $v1, 16
    sra $a1, $a0, 16
    mult $a1, $a2
    sra $a0, $a0, 31
    sh $v1, 0x10($s0)
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    sh $v0, 0x12($s0)
.L801B1410:
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B16D8
     nop
    lh $v1, 0x18($s2)
    nop
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L801B16D8
     sll $v0, $v1, 4
    addiu $a0, $v0, 0xC8
    addiu $v0, $v1, 0x8
    blez $v0, .L801B16D8
     addu $s3, $zero, $zero
    lui $s4, 0x91A2
    ori $s4, $s4, 0xB3C5
    sll $s5, $a0, 12
    sra $s6, $s5, 31
.L801B1454:
    lui $a0, %hi(DrawEarthRaveRockTask)
    addiu $a0, $a0, %lo(DrawEarthRaveRockTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x384
    jal func_80042DA8
     sh $a0, 0x4($s0)
    lui $v1, 0xA80A
    ori $v1, $v1, 0x80A9
    mult $v0, $v1
    lh $a1, 0x18($s2)
    sra $a0, $v0, 31
    addiu $a1, $a1, -0x2
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 9
    subu $v1, $v1, $a0
    sll $a0, $v1, 1
    addu $a0, $a0, $v1
    sll $v1, $a0, 6
    addu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    addiu $v1, $v1, 0x46
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x6($s0)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x384
    jal func_80042DA8
     sh $a0, 0x8($s0)
    lui $v1, 0x5397
    ori $v1, $v1, 0x829D
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    lh $a0, 0x18($s2)
    subu $v0, $v0, $v1
    addiu $a0, $a0, -0x2
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    addiu $v1, $v1, 0x10
    addu $v0, $v0, $v1
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B15D0
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B15D0:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x18($s0)
    jal func_80042DA8
     sh $v0, 0x14($s0)
    lui $v1, 0x38E3
    ori $v1, $v1, 0x8E39
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x60
    jal func_80042DA8
     sh $v0, 0x16($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B162C
     addu $a0, $v1, $zero
    addiu $a0, $v1, 0x7F
.L801B162C:
    lui $v0, 0x1B4E
    ori $v0, $v0, 0x81B5
    mult $s5, $v0
    sra $v0, $a0, 7
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x4A
    sh $v0, 0x1A($s0)
    mfhi $v0
    sra $v0, $v0, 6
    jal func_80042DA8
     subu $s1, $v0, $s6
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x500
    mult $s1, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x1C($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801B16B0
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0x3
.L801B16B0:
    sra $v0, $v0, 2
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x1E($s0)
    lh $v0, 0x18($s2)
    nop
    addiu $v0, $v0, 0x8
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801B1454
     nop
.L801B16D8:
    lhu $v1, 0x2($s2)
    nop
    sltiu $v0, $v1, 0x3
    beq $v0, $zero, .L801B1728
     nop
    lh $v0, 0x18($s2)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1728
     sll $v1, $v1, 16
    sra $v1, $v1, 16
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0x1
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(cameraShakeY)
    sh $v0, %lo(cameraShakeY)($at)
.L801B1728:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801B1748
     addiu $v0, $zero, -0x1
    lui $at, %hi(cameraShakeY)
    sh $zero, %lo(cameraShakeY)($at)
    sh $v0, 0x0($s2)
.L801B1748:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B1758:
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
