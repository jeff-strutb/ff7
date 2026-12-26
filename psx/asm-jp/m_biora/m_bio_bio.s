# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_biora 801B0350 RunBio2Bubble
# WHAT IT DOES: Draws one bubble that bursts.
# HOW: It stays in its place and shows a new picture in each of its 6 frames. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.RunBio2Bubble, "ax", @progbits
.globl RunBio2Bubble
RunBio2Bubble:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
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
    lui $s0, %hi(D_801CCC68)
    addiu $s0, $s0, %lo(D_801CCC68)
    sh $v0, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio2_next_packet)
    lw $a3, %lo(bio2_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio2_next_packet)
    sw $v0, %lo(bio2_next_packet)($at)
    bne $v1, $zero, .L801B03F8
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B03F8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03F8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_biora 801B0410 RunBio2Fume
# WHAT IT DOES: Draws one cloud of fumes and lets it rise.
# HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 10 more and ends. While the battle is paused it is drawn
#      but does not move.
# Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
.section .text.RunBio2Fume, "ax", @progbits
.globl RunBio2Fume
RunBio2Fume:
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
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B0460
     lui $v0, 0x2C80
    ori $v0, $v0, 0x8080
    lui $at, %hi(D_801CCC70)
    sw $v0, %lo(D_801CCC70)($at)
    j .L801B04CC
     lui $v0, 0x9249
.L801B0460:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B04C0
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    subu $v1, $zero, $v1
    mult $v1, $v0
    ori $v0, $zero, 0x2E
    sra $v1, $v1, 31
    lui $at, %hi(D_801CCC73)
    sb $v0, %lo(D_801CCC73)($at)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801CCC72)
    sb $v0, %lo(D_801CCC72)($at)
    lui $at, %hi(D_801CCC71)
    sb $v0, %lo(D_801CCC71)($at)
    lui $at, %hi(D_801CCC70)
    sb $v0, %lo(D_801CCC70)($at)
    j .L801B04CC
     lui $v0, 0x9249
.L801B04C0:
    addiu $v0, $zero, -0x1
    j .L801B0570
     sh $v0, 0x0($s1)
.L801B04CC:
    lhu $v1, 0x2($s1)
    ori $v0, $v0, 0x2493
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $v0
    addiu $a0, $s1, 0x8
    lui $s0, %hi(D_801CCC74)
    addiu $s0, $s0, %lo(D_801CCC74)
    sra $v1, $v1, 31
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    subu $a1, $a1, $v1
    sh $a1, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addu $a2, $zero, $zero
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio2_next_packet)
    lw $a3, %lo(bio2_next_packet)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio2_next_packet)
    sw $v0, %lo(bio2_next_packet)($at)
    bne $v1, $zero, .L801B0570
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0xA($s1)
    lhu $a0, 0x12($s1)
    addiu $v0, $v0, 0x1
    subu $v1, $v1, $a0
    sh $v0, 0x2($s1)
    sh $v1, 0xA($s1)
.L801B0570:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
