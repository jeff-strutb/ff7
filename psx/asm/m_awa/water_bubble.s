# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_awa 801B008C DrawFoamSplash
# WHAT IT DOES: Draws one splash.
# HOW: A sprite that faces the camera, one picture for each frame; it ends after the last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawFoamSplash, "ax", @progbits
.globl DrawFoamSplash
DrawFoamSplash:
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
    lui $v1, %hi(D_801C9830)
    addiu $v1, $v1, %lo(D_801C9830)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(foam_packet)
    lw $a3, %lo(foam_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(foam_packet)
    sw $v0, %lo(foam_packet)($at)
    bne $v1, $zero, .L801B0134
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(foam_splash_length)
    lw $v1, %lo(foam_splash_length)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0134
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0134:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_awa 801B0148 DrawFoamWaterBubble
# WHAT IT DOES: Draws the bubble of water, a picture whose rows move from side to side.
# HOW: 32 textured strips, one below the other. The left and right of each strip's upper and lower edge are moved by a sine; the angle
#      grows from row to row. The matrix must be set before.
# Entry: how far the rows move, the angle of the first row, the angle between two rows, the light. Exit: the packet pointer moves on.
.section .text.DrawFoamWaterBubble, "ax", @progbits
.globl DrawFoamWaterBubble
DrawFoamWaterBubble:
    addiu $sp, $sp, -0xA0
    sw $s2, 0x80($sp)
    addu $s2, $a0, $zero
    sw $s0, 0x78($sp)
    addu $s0, $a1, $zero
    sw $s1, 0x7C($sp)
    addu $s1, $a2, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x340
    sll $t1, $a3, 16
    addu $a3, $zero, $zero
    sra $t1, $t1, 16
    sll $t0, $t1, 16
    sll $v0, $t1, 8
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    or $t0, $t0, $v0
    or $t0, $t0, $t1
    sw $ra, 0x9C($sp)
    sw $fp, 0x98($sp)
    sw $s7, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    jal GetTPage
     sw $t0, 0x60($sp)
    ori $a0, $zero, 0x80
    ori $a1, $zero, 0x1E4
    jal GetClut
     sh $v0, 0x58($sp)
    addu $s7, $zero, $zero
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    sll $s2, $s2, 16
    lui $s4, %hi(foam_packet)
    lw $s4, %lo(foam_packet)($s4)
    sra $fp, $s2, 16
    sh $v0, 0x50($sp)
    sw $s0, 0x68($sp)
    sw $s1, 0x70($sp)
    addiu $s3, $s4, 0xE
.L801B01FC:
    sll $s0, $s7, 16
    lw $t4, 0x70($sp)
    sra $s0, $s0, 16
    mult $s0, $t4
    lw $t4, 0x68($sp)
    mflo $a0
    jal rsin
     addu $a0, $t4, $a0
    mult $v0, $fp
    mflo $s1
    lw $t4, 0x70($sp)
    addiu $s2, $s0, 0x1
    mult $s2, $t4
    sra $s1, $s1, 12
    lw $t4, 0x68($sp)
    mflo $a0
    jal rsin
     addu $a0, $t4, $a0
    mult $v0, $fp
    sll $v0, $s0, 4
    subu $v0, $v0, $s0
    sll $s5, $v0, 4
    addu $a0, $s5, $zero
    addiu $t3, $s1, -0x78
    addiu $s1, $s1, 0x78
    sh $t3, 0x28($sp)
    sh $s1, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 12
    addiu $t1, $v0, -0x78
    addiu $t2, $v0, 0x78
    sh $t1, 0x38($sp)
    bgez $s5, .L801B0288
     sh $t2, 0x40($sp)
    addiu $a0, $s5, 0x1F
.L801B0288:
    sll $v0, $s2, 4
    subu $v0, $v0, $s2
    sll $s0, $v0, 4
    addu $v1, $s0, $zero
    sra $s6, $a0, 5
    addiu $t0, $s6, -0x78
    addu $v0, $t0, $zero
    sh $v0, 0x32($sp)
    bgez $s0, .L801B02B4
     sh $v0, 0x2A($sp)
    addiu $v1, $s0, 0x1F
.L801B02B4:
    addiu $a0, $sp, 0x28
    addiu $a1, $sp, 0x30
    addiu $a2, $sp, 0x38
    addiu $a3, $sp, 0x40
    sra $s2, $v1, 5
    addiu $v1, $s2, -0x78
    addu $v0, $v1, $zero
    sh $v0, 0x42($sp)
    sh $v0, 0x3A($sp)
    sll $v0, $t3, 3
    sh $v0, 0x28($sp)
    sll $v0, $s1, 3
    sh $v0, 0x30($sp)
    sll $v0, $t1, 3
    sh $v0, 0x38($sp)
    sll $v0, $t2, 3
    sh $v0, 0x40($sp)
    sll $v0, $t0, 3
    sll $v1, $v1, 3
    sh $v0, 0x2A($sp)
    sh $v0, 0x32($sp)
    addiu $v0, $s4, 0x8
    sh $v1, 0x3A($sp)
    sh $v1, 0x42($sp)
    sh $zero, 0x44($sp)
    sh $zero, 0x3C($sp)
    sh $zero, 0x34($sp)
    sh $zero, 0x2C($sp)
    sw $v0, 0x10($sp)
    addiu $v0, $s4, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s4, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s4, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $sp, 0x48
    sw $v0, 0x20($sp)
    addiu $v0, $sp, 0x4C
    jal RotTransPers4
     sw $v0, 0x24($sp)
    addu $a0, $v0, $zero
    blez $a0, .L801B0404
     addiu $v0, $s7, 0x1
    lui $v0, 0x900
    sw $v0, 0x0($s4)
    lw $t4, 0x60($sp)
    ori $v0, $zero, 0xF0
    sb $zero, 0xE($s3)
    sb $zero, -0x2($s3)
    sb $v0, 0x16($s3)
    sb $v0, 0x6($s3)
    sw $t4, -0xA($s3)
    addu $v0, $s6, $zero
    sb $v0, 0x7($s3)
    sb $v0, -0x1($s3)
    lui $a1, 0xFF
    ori $a1, $a1, 0xFFFF
    addu $v0, $s2, $zero
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    sb $v0, 0x17($s3)
    sb $v0, 0xF($s3)
    lhu $t4, 0x58($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $a2, 0xFF00
    sh $t4, 0x8($s3)
    lhu $t4, 0x50($sp)
    addu $a0, $a0, $v0
    sh $t4, 0x0($s3)
    addiu $s3, $s3, 0x28
    lw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    and $v1, $v1, $a2
    and $v0, $v0, $a1
    or $v1, $v1, $v0
    and $a1, $s4, $a1
    sw $v1, 0x0($s4)
    lw $v0, 0x70($a0)
    addiu $s4, $s4, 0x28
    and $v0, $v0, $a2
    or $v0, $v0, $a1
    sw $v0, 0x70($a0)
    addiu $v0, $s7, 0x1
.L801B0404:
    addu $s7, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x20
    bne $v0, $zero, .L801B01FC
     nop
    lui $at, %hi(foam_packet)
    sw $s4, %lo(foam_packet)($at)
    lw $ra, 0x9C($sp)
    lw $fp, 0x98($sp)
    lw $s7, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_awa 801B0458 RunFoamWaterBubble
# WHAT IT DOES: Shows the bubble of water for 40 frames.
# HOW: It gets lighter in the first 15 frames and gets smaller and darker from frame 33 on. Its rows move all the time.
# Entry: nothing; the running task holds the place and, in stepC, the angle. Exit: the packet pointer moves on.
.section .text.RunFoamWaterBubble, "ax", @progbits
.globl RunFoamWaterBubble
RunFoamWaterBubble:
    addiu $sp, $sp, -0x18
    addiu $a2, $zero, -0x3E8
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a1, %hi(foam_water_size)
    lh $a1, %lo(foam_water_size)($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x8
    lh $a1, 0x16($s0)
    lui $a3, %hi(foam_water_light)
    lh $a3, %lo(foam_water_light)($a3)
    jal DrawFoamWaterBubble
     ori $a2, $zero, 0x100
    lhu $v0, 0x16($s0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $v0, $v0, 0x100
    bne $v1, $zero, .L801B054C
     sh $v0, 0x16($s0)
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B04EC
     nop
    lui $v0, %hi(foam_water_light)
    lhu $v0, %lo(foam_water_light)($v0)
    nop
    addiu $v0, $v0, 0x10
    lui $at, %hi(foam_water_light)
    sh $v0, %lo(foam_water_light)($at)
.L801B04EC:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x21
    bne $v0, $zero, .L801B0528
     nop
    lui $v0, %hi(foam_water_size)
    lhu $v0, %lo(foam_water_size)($v0)
    lui $v1, %hi(foam_water_light)
    lhu $v1, %lo(foam_water_light)($v1)
    addiu $v0, $v0, -0x12C
    addiu $v1, $v1, -0x1E
    lui $at, %hi(foam_water_size)
    sh $v0, %lo(foam_water_size)($at)
    lui $at, %hi(foam_water_light)
    sh $v1, %lo(foam_water_light)($at)
.L801B0528:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B054C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B054C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
