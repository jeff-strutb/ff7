# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lunatic 801B007C UpdateLunaticHighDust
# WHAT IT DOES: Draws and moves the dust around one target.
# HOW: Every piece goes outwards, slower and slower, and upwards, and lives for 15 frames. In the first 19 frames five new ones start at random
#      places of a circle around the target, as long as there is a free one. The task ends after frame 35. While the battle is paused the dust is
#      drawn but does not move.
# Entry: nothing; the running task holds the place, the circle's size in step.vx and the target in valueC. Exit: the packet pointer moves on.
.section .text.UpdateLunaticHighDust, "ax", @progbits
.globl UpdateLunaticHighDust
UpdateLunaticHighDust:
    addiu $sp, $sp, -0x30
    sw $s4, 0x20($sp)
    addu $s4, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x14($s3)
    lui $s1, %hi(D_801CA3C8)
    addiu $s1, $s1, %lo(D_801CA3C8)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 5
    lui $v0, %hi(lunatic_high_dust)
    addiu $v0, $v0, %lo(lunatic_high_dust)
    addu $s5, $v1, $v0
    addu $s0, $s5, $zero
.L801B00EC:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B01D4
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
    lui $a3, %hi(lunatic_high_packet_pointer)
    lw $a3, %lo(lunatic_high_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(lunatic_high_packet_pointer)
    sw $v0, %lo(lunatic_high_packet_pointer)($at)
    bne $v1, $zero, .L801B01D4
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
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
    bne $v1, $zero, .L801B01C4
     sh $a0, 0x10($s0)
    sh $zero, 0x0($s0)
.L801B01C4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B01D4:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x64
    bne $v0, $zero, .L801B00EC
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0458
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B0210
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0210:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x13
    beq $v0, $zero, .L801B0448
     addu $v1, $zero, $zero
    ori $s6, $zero, 0xDC0
    addu $s4, $zero, $zero
.L801B022C:
    addu $a0, $s5, $zero
.L801B0230:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B0254
     slti $v0, $v1, 0x64
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x64
    bne $v0, $zero, .L801B0230
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x64
.L801B0254:
    beq $v0, $zero, .L801B0448
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s2, $v0, $s5
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s2)
    jal func_80042BE0
     sh $zero, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0288
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B0288:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042BE0
     subu $s1, $v1, $v0
    lui $a0, 0x5555
    lhu $a1, 0xC($s3)
    ori $a0, $a0, 0x5556
    sll $a1, $a1, 16
    sra $v1, $a1, 16
    mult $v1, $a0
    mfhi $a2
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $a1, 31
    subu $a2, $a2, $a1
    sll $a2, $a2, 16
    sra $a2, $a2, 15
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    jal rcos
     addu $s0, $a2, $v0
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    addu $a0, $s1, $zero
    jal rsin
     sh $v0, 0x6($s2)
    mult $v0, $s0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    lui $v1, 0xB60B
    ori $v1, $v1, 0x60B7
    mult $v0, $v1
    addu $a0, $s1, $zero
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
    jal rcos
     addiu $s0, $v0, 0x5A
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0xC($s2)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x14
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s2)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042BE0
     sh $v0, 0x10($s2)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0xE00
    mult $s6, $s1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s2)
    slti $v0, $s4, 0x5
    bne $v0, $zero, .L801B022C
     addu $v1, $zero, $zero
.L801B0448:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0458:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_lunatic 801B0484 UpdateLunaticHighLoneDust
# WHAT IT DOES: Draws and moves a single piece of dust that has a task of its own. Nothing is known to start it.
# HOW: One picture for each frame. From frame 7 on it goes to black. It moves outwards, slower and slower. It ends after frame 15. While the battle
#      is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place, the step and the size in valueC. Exit: the packet pointer moves on.
.section .text.UpdateLunaticHighLoneDust, "ax", @progbits
.globl UpdateLunaticHighLoneDust
UpdateLunaticHighLoneDust:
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
    lui $at, %hi(D_801CA3D4)
    sh $v0, %lo(D_801CA3D4)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x7
    bne $v0, $zero, .L801B04E8
     addiu $v0, $v1, -0x7
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    ori $v0, $zero, 0x60
    j .L801B04EC
     subu $v0, $v0, $v1
.L801B04E8:
    ori $v0, $zero, 0x60
.L801B04EC:
    lui $s0, %hi(D_801CA3D0)
    addiu $s0, $s0, %lo(D_801CA3D0)
    lui $at, %hi(D_801CA3D2)
    sb $v0, %lo(D_801CA3D2)($at)
    lui $at, %hi(D_801CA3D1)
    sb $v0, %lo(D_801CA3D1)($at)
    sb $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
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
    lui $a3, %hi(lunatic_high_packet_pointer)
    lw $a3, %lo(lunatic_high_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(lunatic_high_packet_pointer)
    sw $v0, %lo(lunatic_high_packet_pointer)($at)
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B0560
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0560:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B05D8
     nop
    lhu $a2, 0x2($s1)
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
    lhu $a0, 0xC($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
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
.L801B05D8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lunatic 801B05F0 DrawLunaticHighOuterRing
# WHAT IT DOES: Draws the outer ring of light around a target.
# HOW: The texture has four pictures: two beside each other in each of two pages. The ring comes up over 8 frames and goes from frame 22 on. It ends
#      after frame 30. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawLunaticHighOuterRing, "ax", @progbits
.globl DrawLunaticHighOuterRing
DrawLunaticHighOuterRing:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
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
    lui $a0, %hi(D_1F800000)
    lhu $v1, 0x2($s1)
    lui $v0, %hi(lunatic_high_outer_ring_model)
    addiu $v0, $v0, %lo(lunatic_high_outer_ring_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    andi $v1, $v1, 0x3
    andi $v0, $v1, 0x1
    sll $v0, $v0, 7
    srl $v1, $v1, 1
    ori $v1, $v1, 0x20
    lui $at, %hi(D_1F800008)
    sh $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v1, %lo(D_1F80000C)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B071C
     sll $v0, $v1, 4
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B0728
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x16
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
.L801B071C:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $a2, $zero, 0xC
.L801B0728:
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lunatic_high_packet_pointer)
    lw $a3, %lo(lunatic_high_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(lunatic_high_packet_pointer)
    sw $v0, %lo(lunatic_high_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B075C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B075C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0780
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0780:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_lunatic 801B0798 DrawLunaticHighInnerRing
# WHAT IT DOES: Draws the inner ring of light around a target.
# HOW: As the outer one, with another model and its pictures two frames ahead.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawLunaticHighInnerRing, "ax", @progbits
.globl DrawLunaticHighInnerRing
DrawLunaticHighInnerRing:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    addu $a0, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0xC($s1)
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
    lui $a0, %hi(D_1F800000)
    lh $v1, 0x2($s1)
    lui $v0, %hi(lunatic_high_inner_ring_model)
    addiu $v0, $v0, %lo(lunatic_high_inner_ring_model)
    sw $v0, %lo(D_1F800000)($a0)
    ori $v0, $zero, 0x28
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    addiu $v1, $v1, 0x2
    andi $v0, $v1, 0x1
    sll $v0, $v0, 7
    andi $v1, $v1, 0x2
    sra $v1, $v1, 1
    ori $v1, $v1, 0x20
    lui $at, %hi(D_1F800008)
    sh $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000C)
    sh $v1, %lo(D_1F80000C)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B08C8
     sll $v0, $v1, 4
    slti $v0, $v1, 0x16
    bne $v0, $zero, .L801B08D4
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x16
    sll $v1, $v1, 4
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
.L801B08C8:
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    ori $a2, $zero, 0xC
.L801B08D4:
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(lunatic_high_packet_pointer)
    lw $a3, %lo(lunatic_high_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(lunatic_high_packet_pointer)
    sw $v0, %lo(lunatic_high_packet_pointer)($at)
    slti $v1, $v1, 0x1E
    bne $v1, $zero, .L801B0908
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0908:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B092C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B092C:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_lunatic 801B0944 RunLunaticHighAura
# WHAT IT DOES: Starts what is seen around one target.
# HOW: Frame 1 starts the two rings, each with the size that makes its model as wide as the target, and the dust with all its pieces free. The task
#      ends after frame 40. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the place, the target's size in step.vx and its number in valueC. Exit: nothing.
.section .text.RunLunaticHighAura, "ax", @progbits
.globl RunLunaticHighAura
RunLunaticHighAura:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0B0C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lh $s2, 0x2($s0)
    ori $v0, $zero, 0x1
    bne $s2, $v0, .L801B0AE4
     nop
    lui $a0, %hi(DrawLunaticHighOuterRing)
    addiu $a0, $a0, %lo(DrawLunaticHighOuterRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x576
    lh $v1, 0xC($s0)
    ori $v0, $v0, 0x19F1
    sll $v1, $v1, 13
    mult $v1, $v0
    lui $a0, %hi(DrawLunaticHighInnerRing)
    addiu $a0, $a0, %lo(DrawLunaticHighInnerRing)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 4
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0xC($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $v0, 0x5D9F
    lh $v1, 0xC($s0)
    ori $v0, $v0, 0x7391
    sll $v1, $v1, 13
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sh $v0, 0xC($a2)
    lh $v0, 0x2($s0)
    nop
    bne $v0, $s2, .L801B0AF0
     slti $v0, $v0, 0x28
    lui $a0, %hi(UpdateLunaticHighDust)
    addiu $a0, $a0, %lo(UpdateLunaticHighDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lhu $v0, 0xC($s0)
    addu $a1, $zero, $zero
    sh $v0, 0xC($a2)
    lhu $v0, 0x14($s0)
    addu $a0, $zero, $zero
    sh $v0, 0x14($a2)
.L801B0AA8:
    lh $v0, 0x14($s0)
    addiu $a1, $a1, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $a0, $v0
    lui $at, %hi(lunatic_high_dust)
    addiu $at, $at, %lo(lunatic_high_dust)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    slti $v0, $a1, 0x64
    bne $v0, $zero, .L801B0AA8
     addiu $a0, $a0, 0x18
.L801B0AE4:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x28
.L801B0AF0:
    bne $v0, $zero, .L801B0AFC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0AFC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0B0C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lunatic 801B0B28 RunLunaticHigh
# WHAT IT DOES: The timetable of Lunatic High.
# HOW: Frame 0 starts the light around every target, at its feet, and plays the sound. The stage goes to a dark yellow over 8 frames and comes back
#      from frame 32 on. Frame 35 hits the targets. After frame 40 the stage has its colours again and the task ends. Nothing happens while the
#      battle is paused.
# Entry: nothing; the targets are in a global. Exit: the stage's colour and how much of it is mixed in.
.section .text.RunLunaticHigh, "ax", @progbits
.globl RunLunaticHigh
RunLunaticHigh:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B0D24
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B0C24
     nop
    addu $s1, $zero, $zero
    addu $s2, $zero, $zero
.L801B0B7C:
    ori $v0, $zero, 0x1
    lui $v1, %hi(lunatic_high_targets)
    lw $v1, %lo(lunatic_high_targets)($v1)
    sllv $v0, $v0, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0BF4
     nop
    lui $a0, %hi(RunLunaticHighAura)
    addiu $a0, $a0, %lo(RunLunaticHighAura)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s2
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    sh $zero, 0x6($s0)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    sh $s1, 0x14($s0)
    addiu $v0, $v0, 0x12C
    sh $v0, 0xC($s0)
.L801B0BF4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0B7C
     addiu $s2, $s2, 0xB9C
    lui $a0, %hi(lunatic_high_targets)
    lw $a0, %lo(lunatic_high_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x182
.L801B0C24:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B0C60
     ori $v0, $zero, 0x48
    lui $at, %hi(stage_colour_red)
    sb $v0, %lo(stage_colour_red)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $v0, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lh $v0, 0x2($s3)
    j .L801B0C7C
     sll $s0, $v0, 8
.L801B0C60:
    slti $v0, $v1, 0x20
    bne $v0, $zero, .L801B0C7C
     ori $s0, $zero, 0x800
    addiu $v0, $v1, -0x20
    sll $v0, $v0, 8
    ori $v1, $zero, 0x800
    subu $s0, $v1, $v0
.L801B0C7C:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x23
    bne $v1, $v0, .L801B0CC4
     nop
    addu $s1, $zero, $zero
    ori $s2, $zero, 0x1
.L801B0C94:
    lui $v1, %hi(lunatic_high_targets)
    lw $v1, %lo(lunatic_high_targets)($v1)
    sllv $v0, $s2, $s1
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B0CB4
     nop
    jal ShowTargetHit
     addu $a0, $s1, $zero
.L801B0CB4:
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0C94
     nop
.L801B0CC4:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x28
    bne $v0, $zero, .L801B0D0C
     addiu $v0, $zero, -0x1
    addu $s0, $zero, $zero
    lui $a0, %hi(lunatic_high_targets)
    lw $a0, %lo(lunatic_high_targets)($a0)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal GetTargetsSoundPan
     sh $v0, 0x0($s3)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     addu $a2, $zero, $zero
.L801B0D0C:
    lui $at, %hi(stage_fade_level)
    sh $s0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B0D24:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
