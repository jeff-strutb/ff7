# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_jibaku2 801B04C8 DarkenJibaku2Stage
# WHAT IT DOES: Darkens the stage while the blast lasts.
# HOW: Frame 0 starts to fade it to black over 20 frames; frame 40 starts to bring it back and ends the task.
# Entry: nothing. Exit: nothing.
.section .text.DarkenJibaku2Stage, "ax", @progbits
.globl DarkenJibaku2Stage
DarkenJibaku2Stage:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B051C
     ori $a0, $zero, 0x1000
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
.L801B051C:
    lhu $v0, 0x2($s0)
    ori $v1, $zero, 0x28
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B054C
     addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x14
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B054C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_jibaku2 801B0D10 RunJibaku2
# WHAT IT DOES: Runs the blast.
# HOW: The first 15 frames show small bursts of fire at random places. Frame 15 throws twelve pieces up and twelve streaks out, with a sound. Every
#      fourth frame of the next twelve starts a whirl on a circle of 1200. The frames 16 to 20 start four clouds of smoke and eight bursts that fly
#      out, the frames 33 to 43 two more bursts each. The hit comes in frame 40, and frame 50 is the end.
# Entry: nothing; the running task holds the attacker's middle in step. Exit: nothing.
.section .text.RunJibaku2, "ax", @progbits
.globl RunJibaku2
RunJibaku2:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1594
     addu $s4, $v0, $s0
    lh $v0, 0x2($s4)
    nop
    slti $v0, $v0, 0xF
    beq $v0, $zero, .L801B0E68
     nop
    lui $a0, %hi(DrawJibaku2Blast)
    addiu $a0, $a0, %lo(DrawJibaku2Blast)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s3, $v0, $s0
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0x10($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x8($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0E5C
     sra $v0, $v0, 2
    addiu $v0, $v1, 0x3
    sra $v0, $v0, 2
.L801B0E5C:
    sll $v0, $v0, 2
    subu $v0, $v1, $v0
    sh $v0, 0x16($s3)
.L801B0E68:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B10A8
     addu $s1, $zero, $zero
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
.L801B0E80:
    lui $a0, %hi(DrawJibaku2Debris)
    addiu $a0, $a0, %lo(DrawJibaku2Debris)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042DA8
     sh $a0, 0x4($s3)
    mult $v0, $s0
    addiu $a0, $zero, -0x12C
    ori $a1, $zero, 0x64
    addiu $a2, $s3, 0xC
    lhu $t0, 0x10($s4)
    sra $v1, $v0, 31
    sh $zero, 0x6($s3)
    mfhi $a3
    sra $a3, $a3, 7
    subu $a3, $a3, $v1
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v1, $v1, 3
    addu $v1, $v1, $a3
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $t0, $t0, $v0
    addiu $t0, $t0, -0xC8
    jal RandomPointOnSphere
     sh $t0, 0x8($s3)
    jal func_80042DA8
     nop
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0xC
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    bne $a1, $zero, .L801B0E80
     sh $v0, 0x16($s3)
    addu $s1, $zero, $zero
    addiu $s2, $sp, 0x20
.L801B0F8C:
    lui $a0, %hi(DrawJibaku2Streak)
    addiu $a0, $a0, %lo(DrawJibaku2Streak)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    lhu $a0, 0xC($s4)
    addu $s3, $v0, $v1
    sh $zero, 0x6($s3)
    sh $a0, 0x4($s3)
    lhu $v0, 0x10($s4)
    jal func_80042DA8
     sh $v0, 0x8($s3)
    subu $v1, $zero, $v0
    bgez $v1, .L801B0FD4
     addu $v0, $v1, $zero
    addiu $v0, $v1, 0x3FF
.L801B0FD4:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    sll $s0, $v0, 16
    sra $s0, $s0, 16
    addu $a0, $s0, $zero
    jal rcos
     sh $v0, 0x14($s3)
    addu $a0, $s0, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal rsin
     sh $v1, 0x10($sp)
    sll $a2, $s1, 16
    srl $a2, $a2, 8
    addiu $a0, $sp, 0x18
    addu $a1, $s2, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    srl $v1, $v1, 9
    sh $v1, 0x12($sp)
    sh $zero, 0x14($sp)
    sh $zero, 0x1C($sp)
    sh $zero, 0x18($sp)
    sh $a2, 0x1A($sp)
    jal RotMatrixYXZ
     sh $a2, 0x16($s3)
    addu $a0, $s2, $zero
    sw $zero, 0x3C($sp)
    sw $zero, 0x38($sp)
    jal SetRotMatrix
     sw $zero, 0x34($sp)
    jal SetTransMatrix
     addu $a0, $s2, $zero
    addiu $a0, $sp, 0x10
    addiu $a1, $s3, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x40
    addiu $v0, $s1, 0x1
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xC
    bne $v0, $zero, .L801B0F8C
     ori $a0, $zero, 0x98
    lh $a1, 0x1E($s4)
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
.L801B10A8:
    lhu $s1, 0x2($s4)
    nop
    addiu $v0, $s1, -0xF
    sltiu $v0, $v0, 0xC
    beq $v0, $zero, .L801B1170
     nop
    lhu $v0, 0x2($s4)
    nop
    andi $v0, $v0, 0x3
    bne $v0, $zero, .L801B1170
     sll $s1, $s1, 16
    lui $a0, %hi(DrawJibaku2Whirl)
    addiu $a0, $a0, %lo(DrawJibaku2Whirl)
    sra $s1, $s1, 16
    addiu $s1, $s1, -0xF
    jal StartEffectTask
     sra $s1, $s1, 2
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    sll $s0, $s1, 2
    addu $s0, $s0, $s1
    sll $s0, $s0, 2
    addu $s0, $s0, $s1
    sll $v0, $s0, 6
    addu $s0, $s0, $v0
    jal rsin
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    lhu $a1, 0xC($s4)
    sra $v0, $v0, 12
    sh $zero, 0x6($s3)
    addu $a1, $a1, $v0
    jal rcos
     sh $a1, 0x4($s3)
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 4
    lhu $v1, 0x10($s4)
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s3)
.L801B1170:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x10
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L801B1374
     lui $s0, 0x51EB
    addu $s1, $zero, $zero
    ori $s0, $s0, 0x851F
.L801B1190:
    lui $a0, %hi(DrawJibaku2Smoke)
    addiu $a0, $a0, %lo(DrawJibaku2Smoke)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0xC($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    jal func_80042DA8
     sh $a0, 0x4($s3)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    subu $v0, $zero, $v0
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s3)
    mult $v0, $s0
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x4
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    lhu $a0, 0x10($s4)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x320
    bne $a1, $zero, .L801B1190
     sh $a0, 0x8($s3)
    addu $s1, $zero, $zero
.L801B128C:
    jal func_80042DA8
     nop
    bgez $v0, .L801B12A0
     addu $s0, $v0, $zero
    addiu $s0, $v0, 0xFFF
.L801B12A0:
    lui $a0, %hi(DrawJibaku2Blast)
    addiu $a0, $a0, %lo(DrawJibaku2Blast)
    sra $s0, $s0, 12
    sll $s0, $s0, 12
    jal StartEffectTask
     subu $s0, $v0, $s0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s3, $v0, $v1
    addiu $v0, $zero, -0xC8
    sll $s0, $s0, 16
    lhu $v1, 0xC($s4)
    sra $s0, $s0, 16
    sh $v0, 0x6($s3)
    sh $v1, 0x4($s3)
    lhu $v0, 0x10($s4)
    addu $a0, $s0, $zero
    jal rsin
     sh $v0, 0x8($s3)
    addu $a0, $s0, $zero
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal rcos
     sh $v1, 0xC($s3)
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    srl $v1, $v1, 10
    jal func_80042DA8
     sh $v1, 0x10($s3)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    subu $v0, $zero, $v0
    mult $v0, $v1
    addiu $a1, $s1, 0x1
    addu $s1, $a1, $zero
    ori $v1, $zero, 0x5
    sh $v1, 0x16($s3)
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x8
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x78
    bne $a1, $zero, .L801B128C
     sh $v0, 0xE($s3)
.L801B1374:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, -0x21
    sltiu $v0, $v0, 0xB
    beq $v0, $zero, .L801B1554
     nop
    lui $s1, %hi(DrawJibaku2Blast)
    addiu $s1, $s1, %lo(DrawJibaku2Blast)
    jal StartEffectTask
     addu $a0, $s1, $zero
    sll $v0, $v0, 5
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    jal func_80042DA8
     addu $s3, $v0, $s2
    lui $s0, 0x1B4E
    ori $s0, $s0, 0x81B5
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    addu $a0, $s1, $zero
    ori $v1, $zero, 0x4
    lhu $a2, 0x10($s4)
    sra $a1, $v0, 31
    sh $v1, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    addiu $a2, $a2, -0x258
    jal StartEffectTask
     sh $a2, 0x8($s3)
    sll $v0, $v0, 5
    jal func_80042DA8
     addu $s3, $v0, $s2
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xC($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x4($s3)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $a0, $v1, 4
    subu $a0, $a0, $v1
    sll $a0, $a0, 4
    lhu $v1, 0xE($s4)
    subu $v0, $v0, $a0
    addu $v1, $v1, $v0
    addiu $v1, $v1, -0x258
    jal func_80042DA8
     sh $v1, 0x6($s3)
    mult $v0, $s0
    ori $v1, $zero, 0x6
    lhu $a1, 0x10($s4)
    sra $a0, $v0, 31
    sh $v1, 0x16($s3)
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0x258
    sh $a1, 0x8($s3)
.L801B1554:
    lh $v1, 0x2($s4)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1570
     nop
    lh $a0, 0x1C($s4)
    jal ShowTargetHit
     nop
.L801B1570:
    lhu $v0, 0x2($s4)
    ori $v1, $zero, 0x32
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1594
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B1594:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_jibaku2 801B15B8 StartJibaku2OnTarget
# WHAT IT DOES: Starts the blast for one target.
# HOW: The blast is seen at the middle of the attacker, whatever the target.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartJibaku2OnTarget, "ax", @progbits
.globl StartJibaku2OnTarget
StartJibaku2OnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(RunJibaku2)
    addiu $a0, $a0, %lo(RunJibaku2)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s1, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s2, 0x1C($s0)
    sh $s1, 0x1E($s0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_jibaku2 801B164C StartJibaku2Targets
# WHAT IT DOES: Starts the self-destruction.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one blast for each target with four frames between
#      them, plays the sound and darkens the stage.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartJibaku2Targets, "ax", @progbits
.globl StartJibaku2Targets
StartJibaku2Targets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Jibaku2PacketBufferTask)
    addiu $a0, $a0, %lo(Jibaku2PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(jibaku2_textures)
    addiu $a0, $a0, %lo(jibaku2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartJibaku2OnTarget)
    addiu $a3, $a3, %lo(StartJibaku2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x13E
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     addu $a2, $zero, $zero
    lui $a0, %hi(DarkenJibaku2Stage)
    addiu $a0, $a0, %lo(DarkenJibaku2Stage)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
