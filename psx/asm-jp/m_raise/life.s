# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_raise 801B0054 StartLifeEffect
# WHAT IT DOES: Starts Life.
# HOW: The first form of the first effect.
# Entry: targets, caster. Exit: the program's data for the battle.
.section .text.StartLifeEffect, "ax", @progbits
.globl StartLifeEffect
StartLifeEffect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(revive_second_form)
    sw $zero, %lo(revive_second_form)($at)
    jal StartLifeScene
     nop
    lui $v0, %hi(life_battle_data)
    addiu $v0, $v0, %lo(life_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B0084 StartLife2Effect
# WHAT IT DOES: Starts Life 2.
# HOW: The first form of the second effect.
# Entry: targets, caster. Exit: the program's data for the battle.
.section .text.StartLife2Effect, "ax", @progbits
.globl StartLife2Effect
StartLife2Effect:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(revive_second_form)
    sw $zero, %lo(revive_second_form)($at)
    jal StartLife2Scene
     nop
    lui $v0, %hi(life_battle_data)
    addiu $v0, $v0, %lo(life_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B00B4 StartAngelWhisperEffect
# WHAT IT DOES: Starts Angel Whisper.
# HOW: The second form of the second effect; with one target its light comes from above.
# Entry: targets, caster. Exit: the program's data for the battle.
.section .text.StartAngelWhisperEffect, "ax", @progbits
.globl StartAngelWhisperEffect
StartAngelWhisperEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(revive_second_form)
    sw $v0, %lo(revive_second_form)($at)
    jal StartLife2Scene
     nop
    lui $v0, %hi(life_battle_data)
    addiu $v0, $v0, %lo(life_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B00E8 StartEnemyReviveEffect
# WHAT IT DOES: Starts the reviving that an enemy uses.
# HOW: The second form of the first effect, which has other colours.
# Entry: targets, caster. Exit: the program's data for the battle.
.section .text.StartEnemyReviveEffect, "ax", @progbits
.globl StartEnemyReviveEffect
StartEnemyReviveEffect:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x1
    sw $ra, 0x10($sp)
    lui $at, %hi(revive_second_form)
    sw $v0, %lo(revive_second_form)($at)
    jal StartLifeScene
     nop
    lui $v0, %hi(life_battle_data)
    addiu $v0, $v0, %lo(life_battle_data)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_raise 801B011C RunLifeSpark
# WHAT IT DOES: Draws one spark of the ring and moves it on.
# HOW: A new picture every second frame. It is thrown up and falls faster and faster; it ends after 14 frames or at the ground.
# Entry: nothing; the running task holds place, step, the size in valueC and the pull down in valueD. Exit: the packet pointer moves on.
.section .text.RunLifeSpark, "ax", @progbits
.globl RunLifeSpark
RunLifeSpark:
    lui $v0, %hi(revive_second_form)
    lw $v0, %lo(revive_second_form)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L801B0144
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x7947
    lui $at, %hi(D_801C3CEA)
    sh $v0, %lo(D_801C3CEA)($at)
.L801B0144:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C3CE0)
    addiu $s0, $s0, %lo(D_801C3CE0)
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(revive_packets)
    lw $a3, %lo(revive_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(revive_packets)
    sw $v0, %lo(revive_packets)($at)
    slti $v1, $v1, 0xE
    bne $v1, $zero, .L801B01D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01D0:
    lh $v0, 0x6($s1)
    nop
    blez $v0, .L801B01E4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01E4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0258
     nop
    lhu $v0, 0x4($s1)
    lhu $a2, 0x2($s1)
    lhu $v1, 0xC($s1)
    lhu $a0, 0xE($s1)
    lhu $a1, 0x10($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x8($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    lhu $v0, 0xE($s1)
    lhu $a0, 0x18($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s1)
    lhu $v1, 0x18($s1)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    subu $v1, $v1, $v0
    sh $v1, 0x18($s1)
.L801B0258:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_raise 801B0270 RunLifeGlint
# WHAT IT DOES: Draws one falling glint and moves it on.
# HOW: Eight pictures, one for each frame. It falls more and more slowly and ends after 10 frames.
# Entry: nothing; the running task holds the place, the size in stepY and the way down in valueB. Exit: the packet pointer moves on.
.section .text.RunLifeGlint, "ax", @progbits
.globl RunLifeGlint
RunLifeGlint:
    lui $v0, %hi(revive_second_form)
    lw $v0, %lo(revive_second_form)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    beq $v0, $zero, .L801B0298
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x7947
    lui $at, %hi(D_801C3CFA)
    sh $v0, %lo(D_801C3CFA)($at)
.L801B0298:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801C3CF0)
    addiu $s0, $s0, %lo(D_801C3CF0)
    andi $v0, $v0, 0x7
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lhu $a2, 0xE($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 20
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(revive_packets)
    lw $a3, %lo(revive_packets)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(revive_packets)
    sw $v0, %lo(revive_packets)($at)
    slti $v1, $v1, 0xA
    bne $v1, $zero, .L801B0320
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0320:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0364
     nop
    lhu $a1, 0x2($s1)
    lhu $v0, 0x6($s1)
    lhu $a0, 0x12($s1)
    lhu $v1, 0x12($s1)
    addiu $a1, $a1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0x6($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x12($s1)
    sh $a1, 0x2($s1)
.L801B0364:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_raise 801B037C RunLifeCreature
# WHAT IT DOES: Runs the creature of Life.
# HOW: Frame 1 tells the battle to show it, frame 32 to take it away. It goes one way for 15 frames and back again later. The targets are treated as
#      hit in frame 40; the task ends after frame 45.
# Entry: nothing; the running task holds the place, the turn in step.vx and the creature's step in valueC. Exit: nothing.
.section .text.RunLifeCreature, "ax", @progbits
.globl RunLifeCreature
RunLifeCreature:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B03EC
     ori $v0, $zero, 0x20
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s1)
    lwr $v1, 0x4($s1)
    lwl $a0, 0xB($s1)
    lwr $a0, 0x8($s1)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s1)
    j .L801B03FC
     sh $v1, 0x10($v0)
.L801B03EC:
    bne $v1, $v0, .L801B03FC
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
.L801B03FC:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x2
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0430
     nop
    lui $v0, %hi(D_8015411E)
    addiu $v0, $v0, %lo(D_8015411E)
    lhu $v1, 0x0($v0)
    lhu $a0, 0x14($s1)
    nop
    addu $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B0430:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x21
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B0464
     nop
    lui $v0, %hi(D_8015411E)
    addiu $v0, $v0, %lo(D_8015411E)
    lhu $v1, 0x0($v0)
    lhu $a0, 0x14($s1)
    nop
    subu $v1, $v1, $a0
    sh $v1, 0x0($v0)
.L801B0464:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B04AC
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B047C:
    lui $v1, %hi(revive_targets)
    lw $v1, %lo(revive_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B049C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B049C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B047C
     nop
.L801B04AC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B04C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B04C4:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_raise 801B04F0 RunLifeSparkRing
# WHAT IT DOES: Throws the sparks out in a ring.
# HOW: 16 sparks a frame in frames 18 to 21. Each gets a random direction on the ground and a distance it covers in 16 frames, a throw upwards, and a
#      pull down that grows with the height.
# Entry: nothing; the running task holds the middle of the ring and its size in step.vy. Exit: nothing.
.section .text.RunLifeSparkRing, "ax", @progbits
.globl RunLifeSparkRing
RunLifeSparkRing:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x12
    sltiu $v0, $v0, 0x4
    beq $v0, $zero, .L801B0758
     nop
    ori $s4, $zero, 0x22AA
    addu $s2, $zero, $zero
    lui $s3, 0x2AAA
    ori $s3, $s3, 0xAAAB
.L801B054C:
    lui $a0, %hi(RunLifeSpark)
    addiu $a0, $a0, %lo(RunLifeSpark)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B05A8
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B05A8:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    sw $v0, 0x10($sp)
    jal func_80042BE0
     sw $zero, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B05D0
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B05D0:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_80039EC4
     sw $v0, 0x18($sp)
    jal func_80042BE0
     nop
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 8
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 6
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    lw $a0, 0x10($sp)
    addu $a1, $v1, $v0
    mult $a1, $a0
    sh $zero, 0xE($s0)
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lw $v0, 0x18($sp)
    nop
    mult $a1, $v0
    lh $v1, 0xC($s0)
    lh $v0, 0x4($s0)
    nop
    subu $a0, $v1, $v0
    lhu $v1, 0x8($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    bgez $a0, .L801B0684
     sh $v1, 0x10($s0)
    addiu $a0, $a0, 0xF
.L801B0684:
    sra $v0, $a0, 4
    jal func_80042BE0
     sh $v0, 0xC($s0)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    lh $a0, 0x10($s0)
    lh $v1, 0x8($s0)
    nop
    subu $a1, $a0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 2
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0xFA
    subu $v0, $zero, $v0
    bgez $a1, .L801B06E4
     sh $v0, 0xE($s0)
    addiu $a1, $a1, 0xF
.L801B06E4:
    sra $v0, $a1, 4
    jal func_80042BE0
     sh $v0, 0x10($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $a1, $v0, 0xA00
    mult $s4, $a1
    lh $v1, 0x6($s0)
    mflo $v0
    subu $v1, $zero, $v1
    mult $v1, $s3
    addiu $s2, $s2, 0x1
    sra $v0, $v0, 12
    sra $v1, $v1, 31
    sh $v0, 0x14($s0)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x18($s0)
    slti $v0, $s2, 0x10
    bne $v0, $zero, .L801B054C
     nop
.L801B0758:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B0770
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0770:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_raise 801B07A4 RunLifeGlintShower
# WHAT IT DOES: Lets glints fall over one target.
# HOW: Two a frame in frames 18 to 28, each at a random place in a square round the target, above it, with a size and a speed of its own.
# Entry: nothing; the running task holds the place, half the square's side in stepY and the whole side in stepZ. Exit: nothing.
.section .text.RunLifeGlintShower, "ax", @progbits
.globl RunLifeGlintShower
RunLifeGlintShower:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x12
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B09A8
     nop
    ori $s6, $zero, 0x22AA
    addu $s3, $zero, $zero
    lui $s5, 0x2AAA
    ori $s5, $s5, 0xAAAB
    lui $s4, 0x51EB
    ori $s4, $s4, 0x851F
.L801B0810:
    lui $a0, %hi(RunLifeGlint)
    addiu $a0, $a0, %lo(RunLifeGlint)
    jal StartEffectTask
     addiu $s3, $s3, 0x1
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042BE0
     addu $s1, $s1, $v0
    addu $s0, $v0, $zero
    mult $s0, $s5
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 9
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 10
    subu $s0, $s0, $v0
    jal func_80042BE0
     addiu $s0, $s0, 0xA00
    lh $v1, 0x10($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B087C
     nop
    break 7
.L801B087C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0894
     lui $at, 0x8000
    bne $v0, $at, .L801B0894
     nop
    break 6
.L801B0894:
    mfhi $a0
    lhu $v0, 0x4($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    subu $v0, $v0, $v1
    jal func_80042BE0
     sh $v0, 0x4($s1)
    mult $v0, $s4
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x12C
    jal func_80042BE0
     sh $a0, 0x6($s1)
    lh $v1, 0x10($s2)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B0908
     nop
    break 7
.L801B0908:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B0920
     lui $at, 0x8000
    bne $v0, $at, .L801B0920
     nop
    break 6
.L801B0920:
    mfhi $a1
    mult $s6, $s0
    lhu $a0, 0xE($s2)
    lhu $v1, 0x8($s2)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0xE($s1)
    addu $v1, $v1, $a1
    subu $v1, $v1, $a0
    jal func_80042BE0
     sh $v1, 0x8($s1)
    lhu $a0, 0xE($s2)
    nop
    sll $a0, $a0, 16
    sra $v1, $a0, 16
    mult $v1, $s5
    mfhi $a1
    mult $v0, $s4
    sra $a0, $a0, 31
    sra $v1, $v0, 31
    subu $a1, $a1, $a0
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    slti $v0, $s3, 0x2
    bne $v0, $zero, .L801B0810
     sh $a1, 0x12($s1)
.L801B09A8:
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x2D
    bne $v0, $zero, .L801B09C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B09C0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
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

# @routine m_raise 801B09FC SetUpLifeScene
# WHAT IT DOES: Sets up the scene of Life.
# HOW: Counts the targets. Over one target the creature stands above its head and glints fall round it; with more it stands over their middle and a
#      ring of sparks is thrown out. The creature starts lower by 672 and faces away from the caster. The task ends at once.
# Entry: nothing; the targets and the caster are in globals. Exit: nothing.
.section .text.SetUpLifeScene, "ax", @progbits
.globl SetUpLifeScene
SetUpLifeScene:
    addiu $sp, $sp, -0x30
    addu $v1, $zero, $zero
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    lui $a1, %hi(revive_targets)
    lw $a1, %lo(revive_targets)($a1)
    ori $a0, $zero, 0x1
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sllv $v0, $a0, $v1
.L801B0A2C:
    and $v0, $v0, $a1
    beq $v0, $zero, .L801B0A48
     nop
    addiu $s0, $s0, 0x1
    bne $s0, $a0, .L801B0A48
     nop
    addu $s2, $v1, $zero
.L801B0A48:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0A2C
     sllv $v0, $a0, $v1
    lui $a0, %hi(RunLifeCreature)
    addiu $a0, $a0, %lo(RunLifeCreature)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $s3, %hi(effect_tasks)
    addiu $s3, $s3, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s1, $v0, $s3
    ori $v0, $zero, 0x1
    bne $s0, $v0, .L801B0B78
     addiu $a1, $s1, 0x4
    addu $a0, $s2, $zero
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    addu $a0, $s2, $zero
    lui $at, %hi(D_80151D15)
    addiu $at, $at, %lo(D_80151D15)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $sp, 0x10
    lhu $v0, 0x12($sp)
    nop
    addiu $v0, $v0, -0x1C0
    sh $v0, 0x6($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $s0, $v0, 0xE0
    slti $v0, $s0, 0x3B7
    bne $v0, $zero, .L801B0B30
     nop
    ori $s0, $zero, 0x3B6
.L801B0B30:
    lui $a0, %hi(RunLifeGlintShower)
    addiu $a0, $a0, %lo(RunLifeGlintShower)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sll $v0, $s0, 1
    sh $s0, 0xE($a2)
    j .L801B0BC8
     sh $v0, 0x10($a2)
.L801B0B78:
    lui $a0, %hi(revive_targets)
    lw $a0, %lo(revive_targets)($a0)
    jal GetTargetsCentre
     ori $s0, $zero, 0xA80
    lui $a0, %hi(RunLifeSparkRing)
    addiu $a0, $a0, %lo(RunLifeSparkRing)
    addiu $v0, $zero, -0x620
    jal StartEffectTask
     sh $v0, 0x6($s1)
    sll $v0, $v0, 5
    addu $a2, $v0, $s3
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    sh $s0, 0xE($a2)
.L801B0BC8:
    lhu $v0, 0x6($s1)
    lui $a0, %hi(revive_caster)
    lw $a0, %lo(revive_caster)($a0)
    addiu $v0, $v0, -0x2A0
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sh $v0, 0x6($s1)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x2A
    sh $v1, 0x14($s1)
    addiu $v0, $v0, 0x800
    andi $v0, $v0, 0xFFF
    sh $v0, 0xC($s1)
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_raise 801B0C3C StartLifeScene
# WHAT IT DOES: Starts the scene of Life.
# HOW: Starts the task that changes the packet buffer and the one that sets the scene up, keeps targets and caster, and plays the sound.
# Entry: targets, caster. Exit: the packet task, targets and caster in globals.
.section .text.StartLifeScene, "ax", @progbits
.globl StartLifeScene
StartLifeScene:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RevivePacketBufferTask)
    addiu $a0, $a0, %lo(RevivePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(SetUpLifeScene)
    addiu $a0, $a0, %lo(SetUpLifeScene)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(revive_packet_task)
    sw $v0, %lo(revive_packet_task)($at)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(revive_targets)
    sw $a0, %lo(revive_targets)($at)
    lui $at, %hi(revive_caster)
    sw $s1, %lo(revive_caster)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x17E
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
