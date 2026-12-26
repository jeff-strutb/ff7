# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gaishu 801B0094 UpdateGauntletDome
# WHAT IT DOES: Draws the dome of light over the targets.
# HOW: A model that turns and grows for 30 frames and then sinks into the ground. Its brightness rises for 8 frames and falls from frame 43 on.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.UpdateGauntletDome, "ax", @progbits
.globl UpdateGauntletDome
UpdateGauntletDome:
    addiu $sp, $sp, -0x70
    lui $a2, %hi(D_801B33FE)
    addiu $a2, $a2, %lo(D_801B33FE)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 7
    jal RotMatrix
     sh $v0, 0x0($a2)
    addiu $a0, $sp, 0x10
    lui $v0, %hi(gauntlet_dome_size)
    lh $v0, %lo(gauntlet_dome_size)($v0)
    addiu $a1, $sp, 0x50
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B340E)
    addiu $t0, $t0, %lo(D_801B340E)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(gauntlet_dome_level)
    lh $v1, %lo(gauntlet_dome_level)($v1)
    lui $a3, %hi(gauntlet_packets)
    lw $a3, %lo(gauntlet_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gauntlet_packets)
    sw $v0, %lo(gauntlet_packets)($at)
    bne $v1, $zero, .L801B0264
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x1E
    beq $v0, $zero, .L801B01D8
     nop
    lui $v0, %hi(gauntlet_dome_size)
    lhu $v0, %lo(gauntlet_dome_size)($v0)
    nop
    addiu $v0, $v0, 0x258
    lui $at, %hi(gauntlet_dome_size)
    sh $v0, %lo(gauntlet_dome_size)($at)
    j .L801B01E8
     nop
.L801B01D8:
    lhu $v0, 0x6($s1)
    nop
    addiu $v0, $v0, -0x12C
    sh $v0, 0x6($s1)
.L801B01E8:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B0214
     nop
    lui $v0, %hi(gauntlet_dome_level)
    lhu $v0, %lo(gauntlet_dome_level)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(gauntlet_dome_level)
    sh $v0, %lo(gauntlet_dome_level)($at)
.L801B0214:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2B
    bne $v0, $zero, .L801B0240
     ori $v1, $zero, 0x32
    lui $v0, %hi(gauntlet_dome_level)
    lhu $v0, %lo(gauntlet_dome_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(gauntlet_dome_level)
    sh $v0, %lo(gauntlet_dome_level)($at)
.L801B0240:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0264
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0264:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_gaishu 801B027C UpdateGauntletGlow
# WHAT IT DOES: Draws the glow in the middle of the targets.
# HOW: A model that turns and grows for 60 frames. Its brightness rises for 8 frames and falls from frame 44 on.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.UpdateGauntletGlow, "ax", @progbits
.globl UpdateGauntletGlow
UpdateGauntletGlow:
    addiu $sp, $sp, -0x70
    lui $a2, %hi(D_801B341A)
    addiu $a2, $a2, %lo(D_801B341A)
    addiu $a0, $a2, -0x2
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sw $s0, 0x60($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v0, 5
    jal RotMatrix
     sh $v0, 0x0($a2)
    addiu $a0, $sp, 0x10
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x50
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addiu $v0, $v0, 0x800
    sw $v0, 0x58($sp)
    sw $v0, 0x54($sp)
    jal ScaleMatrix
     sw $v0, 0x50($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addiu $a1, $sp, 0x10
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x30
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801B342A)
    addiu $t0, $t0, %lo(D_801B342A)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    ori $v0, $zero, 0x1000
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $v1, %hi(gauntlet_glow_level)
    lh $v1, %lo(gauntlet_glow_level)($v1)
    lui $a3, %hi(gauntlet_packets)
    lw $a3, %lo(gauntlet_packets)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(gauntlet_packets)
    sw $v0, %lo(gauntlet_packets)($at)
    bne $v1, $zero, .L801B041C
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x8
    beq $v0, $zero, .L801B03CC
     nop
    lui $v0, %hi(gauntlet_glow_level)
    lhu $v0, %lo(gauntlet_glow_level)($v0)
    nop
    addiu $v0, $v0, 0x2
    lui $at, %hi(gauntlet_glow_level)
    sh $v0, %lo(gauntlet_glow_level)($at)
.L801B03CC:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x2C
    bne $v0, $zero, .L801B03F8
     ori $v1, $zero, 0x3C
    lui $v0, %hi(gauntlet_glow_level)
    lhu $v0, %lo(gauntlet_glow_level)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(gauntlet_glow_level)
    sh $v0, %lo(gauntlet_glow_level)($at)
.L801B03F8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B041C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B041C:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_gaishu 801B0434 UpdateGauntletStreak
# WHAT IT DOES: Draws one streak of light that runs into the middle.
# HOW: A half clear line, dark at its far end. Both ends lie in the way the task is turned and come closer in 10 frames, the far one from 8000
#      and the near one from 2000 away.
# Entry: nothing; the running task holds the place, and the turn in step. Exit: the packet pointer moves on.
.section .text.UpdateGauntletStreak, "ax", @progbits
.globl UpdateGauntletStreak
UpdateGauntletStreak:
    addiu $sp, $sp, -0x68
    addiu $a1, $sp, 0x10
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    jal RotMatrixYXZ
     addiu $a0, $s2, 0xC
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s2)
    addiu $a0, $sp, 0x10
    jal SetRotMatrix
     sw $v0, 0x2C($sp)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $s1, $sp, 0x30
    addu $a0, $s1, $zero
    addu $a1, $s1, $zero
    addiu $s4, $sp, 0x40
    addu $a2, $s4, $zero
    lh $v1, 0x2($s2)
    ori $s6, $zero, 0xA
    sh $zero, 0x32($sp)
    sh $zero, 0x30($sp)
    subu $v1, $s6, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 5
    jal RotTransSV
     sh $v0, 0x34($sp)
    addiu $s3, $sp, 0x38
    addu $a0, $s3, $zero
    addu $a1, $s3, $zero
    lh $v1, 0x2($s2)
    addu $a2, $s4, $zero
    sh $zero, 0x3A($sp)
    sh $zero, 0x38($sp)
    subu $v1, $s6, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal RotTransSV
     sh $v0, 0x3C($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s0, %hi(gauntlet_packets)
    lw $s0, %lo(gauntlet_packets)($s0)
    jal SetLineG2
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a0, $s1, $zero
    addiu $a1, $s0, 0x8
    addiu $s1, $sp, 0x44
    addu $a2, $s1, $zero
    jal RotTransPers
     addu $a3, $s4, $zero
    addu $s5, $v0, $zero
    blez $s5, .L801B05DC
     addiu $a1, $s0, 0x10
    addu $a0, $s3, $zero
    addu $a2, $s1, $zero
    addu $a3, $s4, $zero
    ori $v0, $zero, 0x80
    sb $zero, 0x6($s0)
    sb $zero, 0x5($s0)
    sb $zero, 0x4($s0)
    sb $v0, 0xE($s0)
    sb $v0, 0xD($s0)
    jal RotTransPers
     sb $v0, 0xC($s0)
    addu $a1, $s0, $zero
    sra $a0, $s5, 2
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0x14
    lui $at, %hi(gauntlet_packets)
    sw $v0, %lo(gauntlet_packets)($at)
.L801B05DC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0614
     nop
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s6, .L801B0614
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B0614:
    lw $ra, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_gaishu 801B0640 RunGauntlet
# WHAT IT DOES: Runs the blast frame by frame.
# HOW: Frame 20 plays the sounds. From 20 on streaks run in, six in a frame at first and one less every ten frames. Frame 30 starts the glow and
#      turns the stage dark blue, 40 starts the dome, 80 tells the battle of the hit on every target. Frame 100 brings the stage's light back
#      and ends it.
# Entry: nothing. Exit: nothing.
.section .text.RunGauntlet, "ax", @progbits
.globl RunGauntlet
RunGauntlet:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x40
    sw $s0, 0x28($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    sll $v0, $v0, 5
    andi $s3, $v1, 0xFF
    bne $s3, $zero, .L801B092C
     addu $s2, $v0, $s0
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L801B06DC
     ori $v0, $zero, 0x1E
    lui $a0, %hi(gauntlet_targets)
    lh $a0, %lo(gauntlet_targets)($a0)
    ori $v0, $zero, 0x21
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal GetTargetsSoundPan
     nop
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x130
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    ori $v0, $zero, 0x145
    lui $at, %hi(sound_third_value)
    sw $v0, %lo(sound_third_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x1E
.L801B06DC:
    bne $v1, $v0, .L801B074C
     nop
    lui $a0, %hi(UpdateGauntletGlow)
    addiu $a0, $a0, %lo(UpdateGauntletGlow)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(gauntlet_center)
    lhu $v1, %lo(gauntlet_center)($v1)
    addu $s0, $v0, $s0
    sh $v1, 0x4($s0)
    lui $v0, %hi(D_801CB43E)
    lhu $v0, %lo(D_801CB43E)($v0)
    ori $a0, $zero, 0x1000
    sh $v0, 0x6($s0)
    lui $v0, %hi(D_801CB440)
    lhu $v0, %lo(D_801CB440)($v0)
    nop
    sh $v0, 0x8($s0)
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B074C:
    lhu $v1, 0x2($s2)
    nop
    addiu $v0, $v1, -0x14
    sltiu $v0, $v0, 0x3C
    beq $v0, $zero, .L801B0848
     lui $a0, 0x6666
    ori $a0, $a0, 0x6667
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x50
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    slt $v0, $s3, $v0
    beq $v0, $zero, .L801B0848
     addu $s1, $zero, $zero
    lui $s3, %hi(gauntlet_center)
    addiu $s3, $s3, %lo(gauntlet_center)
.L801B07A0:
    lui $a0, %hi(UpdateGauntletStreak)
    addiu $a0, $a0, %lo(UpdateGauntletStreak)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x0($s3)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lhu $v0, 0x2($s3)
    nop
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($s3)
    sh $zero, 0xC($s0)
    jal func_80042BE0
     sh $v0, 0x8($s0)
    addu $a0, $v0, $zero
    bgez $a0, .L801B07F4
     lui $v1, 0x6666
    addiu $v0, $a0, 0xFFF
.L801B07F4:
    ori $v1, $v1, 0x6667
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $a0, $v0
    sh $v0, 0xE($s0)
    sh $zero, 0x10($s0)
    lh $v0, 0x2($s2)
    ori $a0, $zero, 0x50
    subu $a0, $a0, $v0
    mult $a0, $v1
    addiu $v1, $s1, 0x1
    addu $s1, $v1, $zero
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sra $a0, $a0, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $a0
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B07A0
     nop
.L801B0848:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B08AC
     ori $v0, $zero, 0x50
    lui $a0, %hi(UpdateGauntletDome)
    addiu $a0, $a0, %lo(UpdateGauntletDome)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $a0, %hi(gauntlet_center)
    lhu $a0, %lo(gauntlet_center)($a0)
    addu $s0, $v0, $v1
    sh $a0, 0x4($s0)
    lui $v0, %hi(D_801CB43E)
    lhu $v0, %lo(D_801CB43E)($v0)
    nop
    sh $v0, 0x6($s0)
    lui $v0, %hi(D_801CB440)
    lhu $v0, %lo(D_801CB440)($v0)
    nop
    sh $v0, 0x8($s0)
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x50
.L801B08AC:
    bne $v1, $v0, .L801B08FC
     nop
    addu $s1, $zero, $zero
.L801B08B8:
    lui $v1, %hi(gauntlet_targets)
    lh $v1, %lo(gauntlet_targets)($v1)
    sll $v0, $s1, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B08E4
     addiu $v0, $s1, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s1, 0x1
.L801B08E4:
    addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B08B8
     nop
.L801B08FC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x64
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B092C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
.L801B092C:
    lw $ra, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_gaishu 801B094C StartGauntletTasks
# WHAT IT DOES: Starts the whole effect.
# HOW: The buffer for drawing commands, the textures, the middle of the targets and the task that runs it all.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartGauntletTasks, "ax", @progbits
.globl StartGauntletTasks
StartGauntletTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GauntletPacketBufferTask)
    addiu $a0, $a0, %lo(GauntletPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(gauntlet_textures)
    addiu $a0, $a0, %lo(gauntlet_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(gauntlet_center)
    addiu $a1, $a1, %lo(gauntlet_center)
    lui $at, %hi(gauntlet_targets)
    sh $a0, %lo(gauntlet_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunGauntlet)
    addiu $a0, $a0, %lo(RunGauntlet)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D92)
    addiu $at, $at, %lo(D_80162D92)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
