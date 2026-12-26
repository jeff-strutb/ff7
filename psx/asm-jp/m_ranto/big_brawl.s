# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_ranto 801B0088 DrawBigBrawlDust
# WHAT IT DOES: Draws one cloud of dust and moves it on.
# HOW: A sprite that faces the camera, one picture for each frame. It ends with its animation.
# Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
.section .text.DrawBigBrawlDust, "ax", @progbits
.globl DrawBigBrawlDust
DrawBigBrawlDust:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x4000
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
    lui $v1, %hi(D_801B9650)
    addiu $v1, $v1, %lo(D_801B9650)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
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
    bne $v1, $zero, .L801B015C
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
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801B6874)
    lw $v1, %lo(D_801B6874)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B015C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B015C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_ranto 801B0170 DirectBigBrawlTask
# WHAT IT DOES: Directs Big Brawl frame by frame.
# HOW: In the frames of a table the attacker is put at a random side of the next target, 1500 from its body, and turned to it; the battle is told of
#      the blow, and the sound plays. In frames 31 to 70 two clouds of dust a frame start at the attacker and two at random places round the middle
#      of the targets. The task ends after 80 frames.
# Entry: nothing; the running task holds the attacker in otherActor. Exit: the attacker's place and turn, the number of blows.
.section .text.DirectBigBrawlTask, "ax", @progbits
.globl DirectBigBrawlTask
DirectBigBrawlTask:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B0770
     addu $s3, $v0, $v1
    lui $a0, %hi(big_brawl_blow)
    lh $a0, %lo(big_brawl_blow)($a0)
    nop
    slti $v0, $a0, 0x8
    beq $v0, $zero, .L801B0428
     sll $v0, $a0, 1
    lh $v1, 0x2($s3)
    lui $at, %hi(big_brawl_blow_frames)
    addiu $at, $at, %lo(big_brawl_blow_frames)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B0428
     nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $a0
    lbu $s6, 0x0($at)
    lui $s5, %hi(D_80151E48)
    addiu $s5, $s5, %lo(D_80151E48)
    addu $s4, $s6, $zero
    sll $v1, $s4, 1
    addu $v1, $v1, $s4
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s4
    sll $s0, $v0, 2
    addu $v1, $s0, $s5
    lhu $v0, 0x0($v1)
    nop
    sh $v0, 0x10($sp)
    lhu $v0, 0x2($v1)
    nop
    sh $v0, 0x12($sp)
    lhu $v0, 0x4($v1)
    jal func_80042BE0
     sh $v0, 0x14($sp)
    bgez $v0, .L801B025C
     addu $s2, $v0, $zero
    addiu $s2, $v0, 0xFFF
.L801B025C:
    sra $s2, $s2, 12
    sll $s2, $s2, 12
    subu $s2, $v0, $s2
    sll $s1, $s2, 16
    sra $s1, $s1, 16
    addu $a0, $s1, $zero
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $s0, 0x0($at)
    jal rsin
     addiu $s0, $s0, 0x5DC
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    mult $v0, $s0
    lhu $v1, 0x10($sp)
    addu $a0, $s1, $zero
    sh $zero, 0x1A($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x10($sp)
    jal rcos
     sh $v1, 0x18($sp)
    mult $v0, $s0
    lhu $v1, 0x14($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x14($sp)
    sh $v1, 0x1C($sp)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x18($sp)
    addu $v0, $v0, $s5
    sh $v1, 0x0($v0)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x1A($sp)
    addu $v0, $v0, $s5
    sh $v1, 0x2($v0)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lhu $v1, 0x1C($sp)
    addu $v0, $v0, $s5
    sh $v1, 0x4($v0)
    lh $a0, 0x1E($s3)
    addiu $a2, $s5, -0x8
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x0($v0)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $s2, 0x2($v0)
    lh $a1, 0x1E($s3)
    ori $a0, $zero, 0xA
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    jal NewEffectMessage
     sh $zero, 0x4($v0)
    ori $a0, $zero, 0x15A
    addu $a1, $s4, $zero
    lui $v1, %hi(big_brawl_blow)
    lhu $v1, %lo(big_brawl_blow)($v1)
    addu $a2, $zero, $zero
    sh $s6, 0x0($v0)
    jal PlayBattleSoundAtActor
     sh $v1, 0x10($v0)
    lui $v0, %hi(big_brawl_blow)
    lhu $v0, %lo(big_brawl_blow)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(big_brawl_blow)
    sh $v0, %lo(big_brawl_blow)($at)
.L801B0428:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, -0x1F
    sltiu $v0, $v0, 0x28
    beq $v0, $zero, .L801B074C
     nop
    addu $s4, $zero, $zero
    lui $s1, %hi(D_80151E48)
    addiu $s1, $s1, %lo(D_80151E48)
.L801B044C:
    lui $a0, %hi(DrawBigBrawlDust)
    addiu $a0, $a0, %lo(DrawBigBrawlDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lh $a1, 0x1E($s3)
    lui $a2, %hi(effect_tasks)
    addiu $a2, $a2, %lo(effect_tasks)
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    lhu $v1, 0x0($v1)
    addu $s2, $v0, $a2
    sh $v1, 0x4($s2)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lhu $v0, 0x2($v0)
    nop
    sh $v0, 0x6($s2)
    lh $a0, 0x1E($s3)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    lhu $v0, 0x4($v0)
    jal func_80042BE0
     sh $v0, 0x8($s2)
    bgez $v0, .L801B050C
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B050C:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042BE0
     sh $v1, 0xC($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addu $a0, $s0, $zero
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
     sh $v0, 0xE($s2)
    addiu $a0, $s4, 0x1
    addu $s4, $a0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x2
    bne $a0, $zero, .L801B044C
     sh $v1, 0x10($s2)
    addu $s4, $zero, $zero
    lui $s5, %hi(big_brawl_middle)
    addiu $s5, $s5, %lo(big_brawl_middle)
.L801B05C4:
    lui $a0, %hi(DrawBigBrawlDust)
    addiu $a0, $a0, %lo(DrawBigBrawlDust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042BE0
     addu $s2, $v0, $v1
    bgez $v0, .L801B05F4
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B05F4:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal func_80042BE0
     subu $s0, $v0, $s0
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    addu $s1, $v0, $zero
    mult $s1, $v1
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    sra $v0, $s1, 31
    mfhi $v1
    sra $v1, $v1, 8
    subu $v1, $v1, $v0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    jal rsin
     subu $s1, $s1, $v0
    sll $s1, $s1, 16
    sra $s1, $s1, 16
    mult $v0, $s1
    lhu $v1, 0x0($s5)
    addu $a0, $s0, $zero
    sh $zero, 0x6($s2)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal rcos
     sh $v1, 0x4($s2)
    mult $v0, $s1
    lhu $v1, 0x4($s5)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042BE0
     sh $v1, 0x8($s2)
    bgez $v0, .L801B06A0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B06A0:
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    subu $s0, $v0, $s0
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    jal rsin
     addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042BE0
     sh $v1, 0xC($s2)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    subu $v0, $zero, $v0
    mult $v0, $v1
    addu $a0, $s0, $zero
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
     sh $v0, 0xE($s2)
    addiu $a0, $s4, 0x1
    addu $s4, $a0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 10
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    slti $a0, $a0, 0x2
    bne $a0, $zero, .L801B05C4
     sh $v1, 0x10($s2)
.L801B074C:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0770
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B0770:
    lw $ra, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
