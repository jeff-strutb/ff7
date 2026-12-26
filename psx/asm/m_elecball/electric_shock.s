# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_elecball 801B0020 DrawElectricShockBoltSpark
# WHAT IT DOES: Draws one spark that the flying bolt leaves behind.
# HOW: Only while it is in front of the camera. It ends after 5 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawElectricShockBoltSpark, "ax", @progbits
.globl DrawElectricShockBoltSpark
DrawElectricShockBoltSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0xD00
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
     addiu $a0, $s0, 0x8
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B0098
     ori $a2, $zero, 0xC
    lui $v1, %hi(D_801D11A8)
    addiu $v1, $v1, %lo(D_801D11A8)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_shock_packets)
    lw $a3, %lo(electric_shock_packets)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $at, %hi(electric_shock_packets)
    sw $v0, %lo(electric_shock_packets)($at)
.L801B0098:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B00D4
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B00D4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B00D4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_elecball 801B00E8 RunElectricShockBolt
# WHAT IT DOES: Moves the bolt to the target.
# HOW: It is not drawn itself; it leaves a spark at each place it comes to. It ends after 8 frames, at the target.
# Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
.section .text.RunElectricShockBolt, "ax", @progbits
.globl RunElectricShockBolt
RunElectricShockBolt:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01A8
     addu $s0, $v0, $s1
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $a0, %hi(DrawElectricShockBoltSpark)
    addiu $a0, $a0, %lo(DrawElectricShockBoltSpark)
    sh $v0, 0xA($s0)
    jal StartEffectTask
     sh $v1, 0xC($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    lwl $a0, 0xF($s0)
    lwr $a0, 0xC($s0)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B01A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elecball 801B01C0 DrawElectricShockGlow
# WHAT IT DOES: Draws the glow on the target.
# HOW: It gets brighter for 20 frames and keeps its light for 20 more, while its size goes down to nothing. Then it ends.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawElectricShockGlow, "ax", @progbits
.globl DrawElectricShockGlow
DrawElectricShockGlow:
    addiu $sp, $sp, -0x18
    lui $a3, 0x6666
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a2, 0x2($s0)
    ori $a3, $a3, 0x6667
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $v0, $v0, 12
    subu $v0, $zero, $v0
    mult $v0, $a3
    addu $a0, $a2, $zero
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $v0
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0240
     addiu $a1, $v1, 0x3000
    sll $v1, $a0, 7
    mult $v1, $a3
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    j .L801B0250
     subu $v0, $v0, $v1
.L801B0240:
    addiu $a0, $a2, -0x14
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B0270
     ori $v0, $zero, 0x80
.L801B0250:
    lui $at, %hi(D_801D11B6)
    sb $v0, %lo(D_801D11B6)($at)
    lui $at, %hi(D_801D11B5)
    sb $v0, %lo(D_801D11B5)($at)
    lui $at, %hi(D_801D11B4)
    sb $v0, %lo(D_801D11B4)($at)
    j .L801B027C
     addiu $a0, $s0, 0x8
.L801B0270:
    addiu $v0, $zero, -0x1
    j .L801B02E8
     sh $v0, 0x0($s0)
.L801B027C:
    sll $a1, $a1, 16
    lh $a2, 0x18($s0)
    jal PlaceScaledBillboard
     sra $a1, $a1, 16
    lw $v0, 0x1C($v0)
    nop
    blez $v0, .L801B02C4
     ori $a2, $zero, 0xC
    lui $a0, %hi(electric_shock_glow_request)
    addiu $a0, $a0, %lo(electric_shock_glow_request)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_shock_packets)
    lw $a3, %lo(electric_shock_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(electric_shock_packets)
    sw $v0, %lo(electric_shock_packets)($at)
.L801B02C4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B02E8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B02E8:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_elecball 801B02FC DrawElectricShockSparkRing
# WHAT IT DOES: Draws a ring of 16 sparks that turns round the target.
# HOW: The sparks lie on a circle of 500 units that turns about all three axes. The ring gets brighter for 5 frames, keeps its light for 15 and
#      goes dark in 5.
# Entry: nothing; the running task holds the place and, where others have their step, the turn. Exit: the packet pointer moves on.
.section .text.DrawElectricShockSparkRing, "ax", @progbits
.globl DrawElectricShockSparkRing
DrawElectricShockSparkRing:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s3, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0360
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B03B0
     subu $v0, $v0, $v1
.L801B0360:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xF
    bne $v0, $zero, .L801B03B0
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xF
    slti $v0, $v1, 0x5
    bne $v0, $zero, .L801B038C
     lui $v0, 0x6666
    addiu $v0, $zero, -0x1
    j .L801B04F8
     sh $v0, 0x0($s1)
.L801B038C:
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B03B0:
    lui $at, %hi(D_801D11C6)
    sb $v0, %lo(D_801D11C6)($at)
    lui $at, %hi(D_801D11C5)
    sb $v0, %lo(D_801D11C5)($at)
    lui $at, %hi(D_801D11C4)
    sb $v0, %lo(D_801D11C4)($at)
    addu $s2, $zero, $zero
    addiu $s3, $sp, 0x20
.L801B03D0:
    sll $s0, $s2, 8
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0x10($sp)
    addiu $a0, $s1, 0x10
    addu $a1, $s3, $zero
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sh $v1, 0x12($sp)
    jal RotMatrixYXZ
     sh $zero, 0x14($sp)
    addu $a0, $s3, $zero
    addiu $a1, $sp, 0x10
    jal ApplyMatrixSV
     addu $a2, $a1, $zero
    lhu $v0, 0x10($sp)
    lhu $v1, 0x8($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x10($sp)
    lhu $v0, 0x12($sp)
    lhu $v1, 0xA($s1)
    addiu $a0, $sp, 0x10
    addu $v0, $v0, $v1
    sh $v0, 0x12($sp)
    lhu $v0, 0x14($sp)
    lhu $v1, 0xC($s1)
    ori $a1, $zero, 0x600
    addu $v0, $v0, $v1
    sh $v0, 0x14($sp)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     addiu $s2, $s2, 0x1
    lui $a0, %hi(electric_shock_ring_request)
    addiu $a0, $a0, %lo(electric_shock_ring_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_shock_packets)
    lw $a3, %lo(electric_shock_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lui $at, %hi(electric_shock_packets)
    sw $v0, %lo(electric_shock_packets)($at)
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B03D0
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B04F8
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x10($s1)
    lhu $v1, 0x14($s1)
    addiu $a0, $a0, 0x1
    addiu $v0, $v0, 0x50
    sh $v0, 0x10($s1)
    lhu $v0, 0x12($s1)
    addiu $v1, $v1, 0x50
    sh $v1, 0x14($s1)
    sh $a0, 0x2($s1)
    addiu $v0, $v0, 0x40
    sh $v0, 0x12($s1)
.L801B04F8:
    lw $ra, 0x50($sp)
    lw $s3, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_elecball 801B0518 DrawElectricShockCrackle
# WHAT IT DOES: Draws the electricity that crackles on the target.
# HOW: An animated sprite of 12 pictures that starts again. It gets brighter for 5 frames, keeps its light for 35 and goes dark in 5.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawElectricShockCrackle, "ax", @progbits
.globl DrawElectricShockCrackle
DrawElectricShockCrackle:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0574
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B05B8
     subu $v0, $v0, $v1
.L801B0574:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0x23
    bne $v0, $zero, .L801B05B8
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0x23
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B05D8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B05B8:
    lui $at, %hi(D_801D11D2)
    sb $v0, %lo(D_801D11D2)($at)
    lui $at, %hi(D_801D11D1)
    sb $v0, %lo(D_801D11D1)($at)
    lui $at, %hi(D_801D11D0)
    sb $v0, %lo(D_801D11D0)($at)
    j .L801B05E4
     lui $v1, 0x2AAA
.L801B05D8:
    addiu $v0, $zero, -0x1
    j .L801B067C
     sh $v0, 0x0($s1)
.L801B05E4:
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $v1
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801D11D4)
    addiu $s0, $s0, %lo(D_801D11D4)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a1, $a1, $v0
    sh $a1, 0x0($s0)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x2000
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_shock_packets)
    lw $a3, %lo(electric_shock_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_shock_packets)
    sw $v0, %lo(electric_shock_packets)($at)
    bne $v1, $zero, .L801B067C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B067C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elecball 801B0694 RunElectricShockOnTarget
# WHAT IT DOES: Runs the attack on one target frame by frame.
# HOW: Frame 0 sends the bolt from the attacker with a sound. At frame 8 it arrives: the glow, two rings of sparks, one of them turned a quarter,
#      the crackle and a second sound start, the battle is told of the hit, and the task ends.
# Entry: nothing; the running task holds the target and the attacker. Exit: nothing.
.section .text.RunElectricShockOnTarget, "ax", @progbits
.globl RunElectricShockOnTarget
RunElectricShockOnTarget:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x20($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0AE8
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B07FC
     nop
    lui $a0, %hi(RunElectricShockBolt)
    addiu $a0, $a0, %lo(RunElectricShockBolt)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s1, $v0, $s0
    lh $a0, 0x6($s2)
    addiu $s0, $s1, 0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lh $v1, 0x10($sp)
    lh $v0, 0x8($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B0794
     nop
    addiu $v0, $v0, 0x7
.L801B0794:
    sra $v0, $v0, 3
    sh $v0, 0x10($s1)
    lh $v1, 0x12($sp)
    lh $v0, 0xA($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B07B8
     nop
    addiu $v0, $v0, 0x7
.L801B07B8:
    sra $v0, $v0, 3
    sh $v0, 0x12($s1)
    lh $v1, 0x14($sp)
    lh $v0, 0xC($s1)
    nop
    subu $v0, $v1, $v0
    bgez $v0, .L801B07DC
     nop
    addiu $v0, $v0, 0x7
.L801B07DC:
    sra $v0, $v0, 3
    sh $v0, 0x14($s1)
    jal GetSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x50
.L801B07FC:
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x8
    bne $s3, $v0, .L801B0AC0
     nop
    lui $a0, %hi(DrawElectricShockGlow)
    addiu $a0, $a0, %lo(DrawElectricShockGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $s4, %hi(effect_tasks)
    addiu $s4, $s4, %lo(effect_tasks)
    addu $s1, $v0, $s4
    lh $a0, 0x4($s2)
    addiu $s0, $s1, 0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s0, $zero
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x18($s1)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x4B
    lh $s5, 0x2($s2)
    nop
    bne $s5, $s3, .L801B0AC0
     nop
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lui $s0, %hi(DrawElectricShockSparkRing)
    addiu $s0, $s0, %lo(DrawElectricShockSparkRing)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s0, $zero
    sh $zero, 0x14($s1)
    sh $zero, 0x12($s1)
    sh $zero, 0x10($s1)
    subu $v0, $zero, $v0
    jal StartEffectTask
     sh $v0, 0x18($s1)
    sll $v0, $v0, 5
    addu $s1, $v0, $s4
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0xB($s1)
    swr $v0, 0x8($s1)
    swl $v1, 0xF($s1)
    swr $v1, 0xC($s1)
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x400
    sh $zero, 0x10($s1)
    sh $v0, 0x12($s1)
    sh $zero, 0x14($s1)
    subu $v1, $zero, $v1
    sh $v1, 0x18($s1)
    lh $s0, 0x2($s2)
    nop
    bne $s0, $s5, .L801B0AC0
     nop
    lui $a0, %hi(DrawElectricShockCrackle)
    addiu $a0, $a0, %lo(DrawElectricShockCrackle)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a0, 0x4($s2)
    addu $s1, $v0, $s4
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x8
    lh $a0, 0x4($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    subu $v0, $zero, $v0
    sh $v0, 0x18($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B0ACC
     slti $v0, $v0, 0x8
    lh $a0, 0x4($s2)
    jal ShowTargetHit
     nop
.L801B0AC0:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x8
.L801B0ACC:
    bne $v0, $zero, .L801B0AD8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0AD8:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0AE8:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_elecball 801B0BD0 DrawElectricShockCharge
# WHAT IT DOES: Draws the charge that gathers on the attacker.
# HOW: An animated sprite of 12 pictures. It gets brighter for 5 frames, keeps its light for 10 and goes dark in 5.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawElectricShockCharge, "ax", @progbits
.globl DrawElectricShockCharge
DrawElectricShockCharge:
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
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0C2C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    j .L801B0C70
     subu $v0, $v0, $v1
.L801B0C2C:
    addiu $v1, $v1, -0x5
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0C70
     ori $v0, $zero, 0x80
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B0C90
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
.L801B0C70:
    lui $at, %hi(D_801D11DE)
    sb $v0, %lo(D_801D11DE)($at)
    lui $at, %hi(D_801D11DD)
    sb $v0, %lo(D_801D11DD)($at)
    lui $at, %hi(D_801D11DC)
    sb $v0, %lo(D_801D11DC)($at)
    j .L801B0C9C
     lui $v1, 0x2AAA
.L801B0C90:
    addiu $v0, $zero, -0x1
    j .L801B0D34
     sh $v0, 0x0($s1)
.L801B0C9C:
    lhu $v0, 0x2($s1)
    ori $v1, $v1, 0xAAAB
    sll $v0, $v0, 16
    sra $a1, $v0, 16
    mult $a1, $v1
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801D11E0)
    addiu $s0, $s0, %lo(D_801D11E0)
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a1, $a1, $v0
    sh $a1, 0x0($s0)
    lh $a2, 0x18($s1)
    jal PlaceScaledBillboard
     ori $a1, $zero, 0x1000
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_shock_packets)
    lw $a3, %lo(electric_shock_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_shock_packets)
    sw $v0, %lo(electric_shock_packets)($at)
    bne $v1, $zero, .L801B0D34
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0D34:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elecball 801B0D4C RunElectricShock
# WHAT IT DOES: Runs Electric Shock frame by frame.
# HOW: Frame 0 starts the charge on the attacker with a sound. Frame 15 starts the attack on all targets at once and ends the task.
# Entry: nothing; the running task holds the targets and the attacker. Exit: nothing.
.section .text.RunElectricShock, "ax", @progbits
.globl RunElectricShock
RunElectricShock:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0E7C
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0E3C
     nop
    lui $a0, %hi(DrawElectricShockCharge)
    addiu $a0, $a0, %lo(DrawElectricShockCharge)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    addu $s0, $s0, $s1
    lh $a0, 0x6($s2)
    addiu $s1, $s0, 0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151917)
    addiu $at, $at, %lo(D_80151917)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $zero
    lh $a0, 0x6($s2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    addu $a0, $s1, $zero
    subu $v0, $zero, $v0
    jal GetSoundPan
     sh $v0, 0x18($s0)
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x13F
.L801B0E3C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B0E6C
     nop
    lh $a0, 0x4($s2)
    lh $a1, 0x6($s2)
    lui $a3, %hi(StartElectricShockOnTarget)
    addiu $a3, $a3, %lo(StartElectricShockOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0E6C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B0E7C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_elecball 801B0E98 StartElectricShock
# WHAT IT DOES: Starts the attack Electric Shock.
# HOW: Loads the textures and starts the task that changes the packet buffers and the timetable.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartElectricShock, "ax", @progbits
.globl StartElectricShock
StartElectricShock:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(electric_shock_textures)
    addiu $a0, $a0, %lo(electric_shock_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(ElectricShockPacketBufferTask)
    addiu $a0, $a0, %lo(ElectricShockPacketBufferTask)
    jal StartEffectTask
     nop
    lui $a0, %hi(RunElectricShock)
    addiu $a0, $a0, %lo(RunElectricShock)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
