# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_shaku 801B04C8 RunWaveArtilleryScreenFlash
# WHAT IT DOES: Makes the screen red while the wave runs, and takes the red back.
# HOW: The red grows by 15 in each of 16 frames, stays, and goes down from frame 35 on. The task ends after 50 frames.
# Entry: the running task. Exit: nothing.
.section .text.RunWaveArtilleryScreenFlash, "ax", @progbits
.globl RunWaveArtilleryScreenFlash
RunWaveArtilleryScreenFlash:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $a1, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(wave_artillery_flash_level)
    lh $a0, %lo(wave_artillery_flash_level)($a0)
    addu $a2, $zero, $zero
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    jal AddScreenColour
     addu $s0, $v0, $v1
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0594
     nop
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x10
    beq $v0, $zero, .L801B0544
     nop
    lui $v0, %hi(wave_artillery_flash_level)
    lhu $v0, %lo(wave_artillery_flash_level)($v0)
    nop
    addiu $v0, $v0, 0xF
    lui $at, %hi(wave_artillery_flash_level)
    sh $v0, %lo(wave_artillery_flash_level)($at)
.L801B0544:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x23
    bne $v0, $zero, .L801B0570
     ori $v1, $zero, 0x32
    lui $v0, %hi(wave_artillery_flash_level)
    lhu $v0, %lo(wave_artillery_flash_level)($v0)
    nop
    addiu $v0, $v0, -0xF
    lui $at, %hi(wave_artillery_flash_level)
    sh $v0, %lo(wave_artillery_flash_level)($at)
.L801B0570:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0594
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0594:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_shaku 801B1590 RunWaveArtillery
# WHAT IT DOES: Runs Wave Artillery from the first light at the attacker to the hit.
# HOW: A timetable. The gathering light starts at once, the wave and the red screen in frame 20. In frames 37 to 43 a piece flies off every
#      target in a way of its own; the hit is shown in frame 40. The camera shakes from frame 21 on. The task ends after 70 frames.
# Entry: the running task: the place it starts from, the wave's way, the attacker. Exit: nothing.
.section .text.RunWaveArtillery, "ax", @progbits
.globl RunWaveArtillery
RunWaveArtillery:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s1, 0x4C($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B194C
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B1654
     nop
    lui $a0, %hi(DrawWaveArtilleryMuzzleFlash)
    addiu $a0, $a0, %lo(DrawWaveArtilleryMuzzleFlash)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(DrawWaveArtilleryMuzzleLight)
    addiu $a0, $a0, %lo(DrawWaveArtilleryMuzzleLight)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    ori $a0, $zero, 0x174
    sh $v0, 0x8($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B1654:
    lh $s3, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $s3, $v0, .L801B171C
     nop
    lui $a0, %hi(DrawWaveArtilleryWave)
    addiu $a0, $a0, %lo(DrawWaveArtilleryWave)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    lui $a0, %hi(RunWaveArtilleryBall)
    addiu $a0, $a0, %lo(RunWaveArtilleryBall)
    jal StartEffectTask
     sh $v0, 0x8($s0)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s0, $v0, $s1
    sh $v1, 0x4($s0)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x8($s2)
    nop
    sh $v0, 0x8($s0)
    lhu $v0, 0xC($s2)
    nop
    sh $v0, 0xC($s0)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0xE($s0)
    lhu $v0, 0x10($s2)
    ori $a0, $zero, 0x176
    sh $v0, 0x10($s0)
    lh $a1, 0x1E($s2)
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s3, .L801B171C
     nop
    lui $a0, %hi(RunWaveArtilleryScreenFlash)
    addiu $a0, $a0, %lo(RunWaveArtilleryScreenFlash)
    jal StartEffectTask
     nop
.L801B171C:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x36
    bne $v1, $v0, .L801B1734
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x10
.L801B1734:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x25
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B1878
     nop
    addu $s3, $zero, $zero
    addiu $s4, $sp, 0x20
.L801B1754:
    lui $v1, %hi(wave_artillery_targets)
    lh $v1, %lo(wave_artillery_targets)($v1)
    sll $v0, $s3, 16
    sra $s1, $v0, 16
    srav $v1, $v1, $s1
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B1860
     addiu $v0, $s3, 0x1
    lui $a0, %hi(DrawWaveArtilleryExplosion)
    addiu $a0, $a0, %lo(DrawWaveArtilleryExplosion)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s0, $v0, $v1
    addu $a0, $s1, $zero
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
     addiu $a2, $s0, 0x4
    ori $v0, $zero, 0x50
    sh $v0, 0x12($sp)
    sh $zero, 0x14($sp)
    jal func_80042BE0
     sh $zero, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B17F4
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B17F4:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    jal func_80042BE0
     sh $v0, 0x18($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B1814
     addiu $a0, $sp, 0x18
    addiu $v0, $v1, 0xFFF
.L801B1814:
    addu $a1, $s4, $zero
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    sh $v0, 0x1C($sp)
    jal RotMatrixYXZ
     sh $zero, 0x1A($sp)
    addu $a0, $s4, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s4, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s0, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s3, 0x1
.L801B1860:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B1754
     nop
.L801B1878:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B18DC
     nop
    addu $s3, $zero, $zero
.L801B188C:
    lui $v1, %hi(wave_artillery_targets)
    lh $v1, %lo(wave_artillery_targets)($v1)
    sll $v0, $s3, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B18B8
     addiu $v0, $s3, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s3, 0x1
.L801B18B8:
    addu $s3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B188C
     ori $a0, $zero, 0xFA
    addiu $a1, $zero, -0x1
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
.L801B18DC:
    lhu $v0, 0x2($s2)
    nop
    sll $a2, $v0, 16
    sra $a1, $a2, 16
    slti $v0, $a1, 0x15
    bne $v0, $zero, .L801B1928
     srl $v0, $a2, 31
    lui $a0, %hi(D_801035E6)
    addiu $a0, $a0, %lo(D_801035E6)
    addu $v0, $a1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v0, $a1, $v0
    sll $v0, $v0, 16
    lhu $v1, 0x0($a0)
    sra $v0, $v0, 11
    addiu $v1, $v1, 0x10
    subu $v1, $v1, $v0
    sh $v1, 0x0($a0)
.L801B1928:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B194C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B194C:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop
