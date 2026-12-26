# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_garyu 801B1400 UpdateFinishingTouchDust
# WHAT IT DOES: Runs the dust round the foot of the wind.
# HOW: Draws and moves up to 140 puffs; every second picture of the sprite is shown. For 65 frames nine new ones start each frame, just outside the
#      wind, and slide away from it, faster and larger the later it is. The task ends in frame 75. While the battle is paused the puffs stand still.
# Entry: nothing; the running drawing task counts the frames, the wind's place and radius are in a global. Exit: the packet pointer moves on.
.section .text.UpdateFinishingTouchDust, "ax", @progbits
.globl UpdateFinishingTouchDust
UpdateFinishingTouchDust:
    addiu $sp, $sp, -0x48
    sw $s7, 0x3C($sp)
    addu $s7, $zero, $zero
    lui $v0, %hi(D_801D90B4)
    addiu $v0, $v0, %lo(D_801D90B4)
    sw $s3, 0x2C($sp)
    addiu $s3, $v0, -0x2
    sw $s0, 0x20($sp)
    addiu $s0, $v0, -0x4
    sw $s2, 0x28($sp)
    addiu $s2, $s0, 0x10
    sw $s1, 0x24($sp)
    addiu $s1, $s0, 0xC
    sw $s5, 0x34($sp)
    addiu $s5, $s0, 0x8
    sw $s6, 0x38($sp)
    addu $s6, $v0, $zero
    sw $s4, 0x30($sp)
    addu $s4, $s6, $zero
    sw $fp, 0x40($sp)
    addu $fp, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x44($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sw $v0, 0x10($sp)
.L801B1478:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1584
     addu $a0, $s6, $zero
    lhu $v0, 0x0($s3)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(D_801D62BC)
    sh $v0, %lo(D_801D62BC)($at)
    lui $at, %hi(D_801D90C6)
    addiu $at, $at, %lo(D_801D90C6)
    addu $at, $at, $fp
    lhu $a2, 0x0($at)
    nop
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    lui $t0, %hi(D_801D62BC)
    addiu $t0, $t0, %lo(D_801D62BC)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    bne $v1, $zero, .L801B1584
     nop
    lhu $v0, 0x0($s4)
    lhu $v1, 0x0($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s4)
    lhu $v0, 0x0($s5)
    lhu $v1, 0x0($s2)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s5)
    lhu $v1, 0x0($s1)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x0($s1)
    lhu $v1, 0x0($s2)
    nop
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x0($s2)
    lh $v0, 0x0($s3)
    nop
    slti $v0, $v0, 0x7
    bne $v0, $zero, .L801B1574
     nop
    sh $zero, 0x0($s0)
.L801B1574:
    lhu $v0, 0x0($s3)
    lw $t0, 0x18($sp)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B1584:
    addiu $s3, $s3, 0x18
    addiu $s0, $s0, 0x18
    addiu $s2, $s2, 0x18
    addiu $s1, $s1, 0x18
    addiu $s5, $s5, 0x18
    addiu $s4, $s4, 0x18
    addiu $s6, $s6, 0x18
    addiu $fp, $fp, 0x18
    addiu $s7, $s7, 0x1
    lw $t0, 0x18($sp)
    slti $v0, $s7, 0x8C
    addiu $t0, $t0, 0x18
    bne $v0, $zero, .L801B1478
     sw $t0, 0x18($sp)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B18A8
     nop
    lw $t0, 0x10($sp)
    nop
    lh $v0, 0x2($t0)
    nop
    slti $v0, $v0, 0x4B
    bne $v0, $zero, .L801B15F4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($t0)
    lw $t0, 0x10($sp)
.L801B15F4:
    nop
    lh $v0, 0x2($t0)
    nop
    slti $v0, $v0, 0x41
    beq $v0, $zero, .L801B1890
     lui $a1, 0x5555
    lui $a0, %hi(D_801D9DD6)
    addiu $a0, $a0, %lo(D_801D9DD6)
    lhu $v0, 0x0($a0)
    ori $a1, $a1, 0x5556
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    mult $v1, $a1
    addu $s7, $zero, $zero
    addu $s3, $a0, $zero
    sra $v0, $v0, 31
    mfhi $t0
    subu $v0, $t0, $v0
    sll $v0, $v0, 16
    sra $s4, $v0, 12
    addu $v1, $zero, $zero
.L801B1648:
    addu $a0, $zero, $zero
.L801B164C:
    lui $at, %hi(finishing_touch_dust_puffs)
    addiu $at, $at, %lo(finishing_touch_dust_puffs)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B167C
     slti $v0, $v1, 0x8C
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x8C
    bne $v0, $zero, .L801B164C
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x8C
.L801B167C:
    beq $v0, $zero, .L801B1890
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $s2, $v0, 3
    ori $v0, $zero, 0x1
    lui $at, %hi(finishing_touch_dust_puffs)
    addiu $at, $at, %lo(finishing_touch_dust_puffs)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801D90B2)
    addiu $at, $at, %lo(D_801D90B2)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B16C8
     nop
    addiu $v0, $v1, 0xFFF
.L801B16C8:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042DA8
     subu $s1, $v1, $v0
    lhu $a1, 0x0($s3)
    nop
    sll $a1, $a1, 16
    sra $v1, $a1, 18
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B16F8
     nop
    break 7
.L801B16F8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1710
     lui $at, 0x8000
    bne $v0, $at, .L801B1710
     nop
    break 6
.L801B1710:
    mfhi $v1
    addu $a0, $s1, $zero
    sra $a1, $a1, 16
    jal rcos
     addu $s0, $a1, $v1
    mult $v0, $s0
    lhu $v1, -0x6($s3)
    lui $at, %hi(D_801D90B6)
    addiu $at, $at, %lo(D_801D90B6)
    addu $at, $at, $s2
    sh $zero, 0x0($at)
    mflo $t0
    sra $v0, $t0, 12
    addu $v1, $v1, $v0
    lui $at, %hi(D_801D90B4)
    addiu $at, $at, %lo(D_801D90B4)
    addu $at, $at, $s2
    sh $v1, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    lhu $v0, -0x2($s3)
    mflo $t0
    sra $v1, $t0, 12
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D90B8)
    addiu $at, $at, %lo(D_801D90B8)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     addiu $s7, $s7, 0x1
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $t0
    sra $a1, $t0, 4
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    lw $t0, 0x10($sp)
    sll $v1, $v1, 1
    lh $a1, 0x2($t0)
    subu $v0, $v0, $v1
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x3C
    jal rcos
     addu $s0, $v0, $a1
    mult $v0, $s0
    mflo $t0
    sra $v0, $t0, 12
    lui $at, %hi(D_801D90BC)
    addiu $at, $at, %lo(D_801D90BC)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal rsin
     addu $a0, $s1, $zero
    mult $v0, $s0
    mflo $t0
    sra $v0, $t0, 12
    subu $v0, $zero, $v0
    lui $at, %hi(D_801D90C0)
    addiu $at, $at, %lo(D_801D90C0)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    lw $t0, 0x10($sp)
    sll $v1, $v1, 9
    lh $a0, 0x2($t0)
    subu $v0, $v0, $v1
    sll $a0, $a0, 3
    addiu $a0, $a0, 0x800
    addu $s1, $v0, $a0
    mult $s4, $s1
    mflo $t0
    sra $v0, $t0, 12
    lui $at, %hi(D_801D90C6)
    addiu $at, $at, %lo(D_801D90C6)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    slti $v0, $s7, 0x9
    bne $v0, $zero, .L801B1648
     addu $v1, $zero, $zero
.L801B1890:
    lw $t0, 0x10($sp)
    nop
    lhu $v0, 0x2($t0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($t0)
.L801B18A8:
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @routine m_garyu 801B18DC UpdateFinishingTouchLanding
# WHAT IT DOES: Runs the dust where a target lands.
# HOW: Each target has a list of 48 puffs. New ones start round the body in the first frames and slide away from it. The task ends in frame 20. While
#      the battle is paused the puffs stand still.
# Entry: nothing; the running task holds the place, the target and the measures. Exit: the packet pointer moves on.
.section .text.UpdateFinishingTouchLanding, "ax", @progbits
.globl UpdateFinishingTouchLanding
UpdateFinishingTouchLanding:
    addiu $sp, $sp, -0x38
    sw $s4, 0x28($sp)
    addu $s4, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x1C($s3)
    lui $s1, %hi(D_801D62C8)
    addiu $s1, $s1, %lo(D_801D62C8)
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 7
    lui $v1, %hi(finishing_touch_landing_puffs)
    addiu $v1, $v1, %lo(finishing_touch_landing_puffs)
    addu $s5, $v0, $v1
    addu $s0, $s5, $zero
.L801B1944:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B1A1C
     nop
    lhu $v0, 0x2($s0)
    nop
    sh $v0, 0x0($s1)
    lhu $a2, 0x16($s0)
    addiu $a0, $s0, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s1, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    bne $v1, $zero, .L801B1A1C
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0x10($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lh $v1, 0x2($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    subu $a0, $a0, $v0
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B1A0C
     sh $a0, 0x10($s0)
    sh $zero, 0x0($s0)
.L801B1A0C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1A1C:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x30
    bne $v0, $zero, .L801B1944
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1C70
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B1A58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1A58:
    lh $v0, 0x2($s3)
    lh $v1, 0x18($s3)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B1C60
     nop
    addu $s4, $zero, $zero
    lh $v0, 0x10($s3)
    lh $v1, 0x1A($s3)
    nop
    blez $v1, .L801B1C60
     sll $s6, $v0, 4
    addu $v1, $zero, $zero
.L801B1A8C:
    addu $a0, $s5, $zero
.L801B1A90:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B1AB4
     slti $v0, $v1, 0x30
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x30
    bne $v0, $zero, .L801B1A90
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x30
.L801B1AB4:
    beq $v0, $zero, .L801B1C60
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s2, $v0, $s5
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s2)
    jal func_80042DA8
     sh $zero, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1AE8
     nop
    addiu $v0, $v1, 0xFFF
.L801B1AE8:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lh $v1, 0x16($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1B10
     nop
    break 7
.L801B1B10:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1B28
     lui $at, 0x8000
    bne $v0, $at, .L801B1B28
     nop
    break 6
.L801B1B28:
    mfhi $v1
    lh $v0, 0x14($s3)
    addu $a0, $s0, $zero
    jal rcos
     addu $s1, $v0, $v1
    mult $v0, $s1
    lhu $v0, 0x4($s3)
    mflo $t0
    sra $v1, $t0, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s2)
    lhu $v0, 0x6($s3)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x6($s2)
    mult $v0, $s1
    lhu $v0, 0x8($s3)
    mflo $t0
    sra $v1, $t0, 12
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s2)
    lh $v1, 0xE($s3)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B1B98
     nop
    break 7
.L801B1B98:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B1BB0
     lui $at, 0x8000
    bne $v0, $at, .L801B1BB0
     nop
    break 6
.L801B1BB0:
    mfhi $a1
    addu $a0, $s0, $zero
    lhu $v0, 0x14($s3)
    lh $v1, 0xC($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    addu $v1, $v1, $a1
    jal rcos
     addu $s1, $v1, $v0
    mult $v0, $s1
    addu $a0, $s0, $zero
    mflo $t0
    sra $v0, $t0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s1
    mflo $t0
    sra $v0, $t0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $t0
    sra $a0, $t0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0x600
    mult $s6, $s0
    mflo $t0
    sra $v0, $t0, 12
    sh $v0, 0x16($s2)
    lh $v0, 0x1A($s3)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B1A8C
     addu $v1, $zero, $zero
.L801B1C60:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1C70:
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

# @routine m_garyu 801B2654 FinishingTouchPuffUnused
# WHAT IT DOES: Draws one puff of the dust that is never used, and moves it on.
# HOW: An animated sprite that slides over the ground and gets slower. It gets darker from frame 7 on and ends in frame 15.
# Entry: nothing; the running task holds the place, the step and, in target, the size. Exit: the packet pointer moves on.
.section .text.FinishingTouchPuffUnused, "ax", @progbits
.globl FinishingTouchPuffUnused
FinishingTouchPuffUnused:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    lui $at, %hi(D_801D62D4)
    sh $v0, %lo(D_801D62D4)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x7
    bne $v0, $zero, .L801B26B8
     addiu $v0, $v1, -0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x60
    j .L801B26BC
     subu $v0, $v0, $v1
.L801B26B8:
    ori $v0, $zero, 0x60
.L801B26BC:
    lui $s0, %hi(D_801D62D0)
    addiu $s0, $s0, %lo(D_801D62D0)
    lui $at, %hi(D_801D62D2)
    sb $v0, %lo(D_801D62D2)($at)
    lui $at, %hi(D_801D62D1)
    sb $v0, %lo(D_801D62D1)($at)
    sb $v0, 0x0($s0)
    lhu $a2, 0x1C($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(finishing_touch_packets)
    lw $a3, %lo(finishing_touch_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(finishing_touch_packets)
    sw $v0, %lo(finishing_touch_packets)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B2730
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B2730:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B2798
     nop
    lhu $v0, 0x4($s1)
    lhu $a1, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s1)
    subu $a0, $a0, $v0
    sh $a0, 0xC($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x10($s1)
.L801B2798:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_garyu 801B2AF4 FinishingTouchPuffsUnused
# WHAT IT DOES: Sends out puffs of dust from round a place, one task for each. Nothing is known to start it.
# HOW: The number of puffs in a frame, their nearest place, their speed and the number of frames come from the task, as in the dust of a landing, but
#      the size does not.
# Entry: nothing; the running task holds the place and the measures. Exit: nothing.
.section .text.FinishingTouchPuffsUnused, "ax", @progbits
.globl FinishingTouchPuffsUnused
FinishingTouchPuffsUnused:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x38
    sw $ra, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    bne $v0, $zero, .L801B2D0C
     sw $s0, 0x18($sp)
    addu $s4, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $v0, 0x1A($s2)
    nop
    blez $v0, .L801B2CE0
     ori $s5, $zero, 0xDC0
.L801B2B4C:
    lui $a0, %hi(FinishingTouchPuffUnused)
    addiu $a0, $a0, %lo(FinishingTouchPuffUnused)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B2B80
     nop
    addiu $v0, $v1, 0xFFF
.L801B2B80:
    sra $s0, $v0, 12
    sll $v0, $s0, 12
    jal func_80042DA8
     subu $s0, $v1, $v0
    lh $v1, 0x16($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2BA8
     nop
    break 7
.L801B2BA8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2BC0
     lui $at, 0x8000
    bne $v0, $at, .L801B2BC0
     nop
    break 6
.L801B2BC0:
    mfhi $v1
    lh $v0, 0x14($s2)
    addu $a0, $s0, $zero
    jal rcos
     addu $s1, $v0, $v1
    mult $v0, $s1
    lhu $v0, 0x4($s2)
    mflo $a1
    sra $v1, $a1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x4($s3)
    lhu $v0, 0x6($s2)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x6($s3)
    mult $v0, $s1
    lhu $v0, 0x8($s2)
    mflo $a1
    sra $v1, $a1, 12
    addu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x8($s3)
    lh $v1, 0xE($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B2C30
     nop
    break 7
.L801B2C30:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B2C48
     lui $at, 0x8000
    bne $v0, $at, .L801B2C48
     nop
    break 6
.L801B2C48:
    mfhi $v1
    lh $v0, 0xC($s2)
    addu $a0, $s0, $zero
    jal rcos
     addu $s1, $v0, $v1
    mult $v0, $s1
    addu $a0, $s0, $zero
    sh $zero, 0xE($s3)
    mflo $a1
    sra $v0, $a1, 12
    jal rsin
     sh $v0, 0xC($s3)
    mult $v0, $s1
    mflo $a1
    sra $v0, $a1, 12
    jal func_80042DA8
     sh $v0, 0x10($s3)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a1
    sra $a0, $a1, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0x800
    mult $s5, $s0
    mflo $a1
    sra $v0, $a1, 12
    sh $v0, 0x1C($s3)
    lh $v0, 0x1A($s2)
    addiu $s4, $s4, 0x1
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B2B4C
     nop
.L801B2CE0:
    lh $v0, 0x2($s2)
    lh $v1, 0x18($s2)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B2CFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2CFC:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B2D0C:
    lw $ra, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
