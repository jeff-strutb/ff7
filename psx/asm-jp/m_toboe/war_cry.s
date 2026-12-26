# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toboe 801B008C DrawWarCryRipple
# WHAT IT DOES: Draws one ripple that flies off the target.
# HOW: An animated sprite that faces the camera, moves by its step and gets darker with each of its twelve frames.
# Entry: nothing; the running task holds the place, the step and the size. Exit: the packet pointer moves on.
.section .text.DrawWarCryRipple, "ax", @progbits
.globl DrawWarCryRipple
DrawWarCryRipple:
    addiu $sp, $sp, -0x18
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $a1, 0x14($s0)
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $t0, %hi(D_801B1568)
    addiu $t0, $t0, %lo(D_801B1568)
    addiu $a0, $t0, -0x4
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(war_cry_packet)
    lw $a3, %lo(war_cry_packet)($a3)
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addiu $v1, $zero, -0x80
    subu $v1, $v1, $v0
    addiu $a1, $a1, 0x70
    lui $at, %hi(D_801B156A)
    sb $v1, %lo(D_801B156A)($at)
    lui $at, %hi(D_801B1569)
    sb $v1, %lo(D_801B1569)($at)
    jal DrawEffectSpriteFrame
     sb $v1, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(war_cry_packet)
    sw $v0, %lo(war_cry_packet)($at)
    bne $v1, $zero, .L801B0180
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
    ori $v1, $zero, 0xC
    bne $v0, $v1, .L801B0180
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0180:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_toboe 801B0484 RunWarCry
# WHAT IT DOES: Leads the attack on one target.
# HOW: In each of the first ten frames a wave leaves the attacker, and takes 20 frames for its way. In frame 20 a light opens at the
#      target, and for eight frames two ripples a frame fly off it in random directions. In frame 40 the battle is told that the target is hit.
# Entry: nothing; the running task holds the attacker's place, the target's place where a step stands otherwise, and the target. Exit: nothing.
.section .text.RunWarCry, "ax", @progbits
.globl RunWarCry
RunWarCry:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s2, 0x58($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s1, 0x54($sp)
    sw $s0, 0x50($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0744
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xA
    beq $v0, $zero, .L801B0588
     nop
    lui $a0, %hi(DrawWarCryWave)
    addiu $a0, $a0, %lo(DrawWarCryWave)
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
    ori $v0, $zero, 0x800
    sra $v1, $v1, 31
    sh $v0, 0x14($s0)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
.L801B0588:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B05D0
     nop
    lui $a0, %hi(DrawWarCryLight)
    addiu $a0, $a0, %lo(DrawWarCryLight)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0xC($s1)
    addu $s0, $v0, $s2
    sh $v1, 0x4($s0)
    lhu $v0, 0xE($s1)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x10($s1)
    nop
    sh $v0, 0x8($s0)
.L801B05D0:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x8
    beq $v0, $zero, .L801B0708
     nop
    addu $s2, $zero, $zero
.L801B05EC:
    lui $a0, %hi(DrawWarCryRipple)
    addiu $a0, $a0, %lo(DrawWarCryRipple)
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
    ori $v0, $zero, 0xA0
    sh $zero, 0x40($sp)
    sh $zero, 0x42($sp)
    jal func_80042BE0
     sh $v0, 0x44($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0654
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B0654:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x38($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0674
     addiu $a0, $sp, 0x38
    addiu $v0, $v1, 0xFFF
.L801B0674:
    addiu $a1, $sp, 0x10
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x3A($sp)
    jal RotMatrixYXZ
     sh $zero, 0x3C($sp)
    addiu $a0, $sp, 0x10
    sw $zero, 0x2C($sp)
    sw $zero, 0x28($sp)
    jal SetRotMatrix
     sw $zero, 0x24($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $sp, 0x40
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x48
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B06D8
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B06D8:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sll $v0, $v0, 10
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x2
    bne $v0, $zero, .L801B05EC
     nop
.L801B0708:
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0744
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x4
    lhu $v1, 0x18($s1)
    nop
    sh $v1, 0x0($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0744:
    lw $ra, 0x5C($sp)
    lw $s2, 0x58($sp)
    lw $s1, 0x54($sp)
    lw $s0, 0x50($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_toboe 801B0820 StartWarCryOnTargets
# WHAT IT DOES: Starts the attack.
# HOW: Starts the task that gives the effect its packets, loads the textures, and lets the attack start on each target, four frames apart. The
#      attacker roars.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartWarCryOnTargets, "ax", @progbits
.globl StartWarCryOnTargets
StartWarCryOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(WarCryPacketBufferTask)
    addiu $a0, $a0, %lo(WarCryPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(war_cry_textures)
    addiu $a0, $a0, %lo(war_cry_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartWarCryAtTarget)
    addiu $a3, $a3, %lo(StartWarCryAtTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x60
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
