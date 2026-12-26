# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss 801B21C8 ShakeLasboss1Camera
# WHAT IT DOES: A task that shakes the camera up and down while the orb grows.
# HOW: The eye and the point it looks at move together, up in one frame and down in the next, by one more in each of the 70 frames.
# Entry: nothing; lasboss1_camera_shake is how far. Exit: nothing.
.section .text.ShakeLasboss1Camera, "ax", @progbits
.globl ShakeLasboss1Camera
ShakeLasboss1Camera:
    addiu $sp, $sp, -0x8
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B22E0
     addu $a3, $v0, $v1
    lh $v0, 0x2($a3)
    nop
    slti $v0, $v0, 0x46
    beq $v0, $zero, .L801B221C
     nop
    lui $v0, %hi(lasboss1_camera_shake)
    lhu $v0, %lo(lasboss1_camera_shake)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(lasboss1_camera_shake)
    sh $v0, %lo(lasboss1_camera_shake)($at)
.L801B221C:
    lui $a0, %hi(lasboss1_camera_shake)
    lh $a0, %lo(lasboss1_camera_shake)($a0)
    lhu $v0, 0x2($a3)
    addu $a2, $a0, $zero
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    mult $v1, $a2
    lui $a1, %hi(D_801031EA)
    addiu $a1, $a1, %lo(D_801031EA)
    subu $a0, $zero, $a0
    srl $v0, $a0, 31
    addu $a0, $a0, $v0
    sra $a0, $a0, 1
    lhu $v1, 0x0($a1)
    mflo $v0
    addu $v0, $a0, $v0
    addu $v1, $v1, $v0
    sh $v1, 0x0($a1)
    lhu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    srl $v0, $v0, 31
    addu $v0, $v1, $v0
    sra $v0, $v0, 1
    sll $v0, $v0, 1
    subu $v1, $v1, $v0
    mult $v1, $a2
    lui $a1, %hi(D_80158D02)
    addiu $a1, $a1, %lo(D_80158D02)
    lhu $v0, 0x0($a1)
    mflo $v1
    addu $a0, $a0, $v1
    addu $v0, $v0, $a0
    sh $v0, 0x0($a1)
    lhu $v0, 0x2($a3)
    ori $v1, $zero, 0x46
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B22E0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B22E0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine m_lasboss 801B22EC RunLasboss1
# WHAT IT DOES: The timetable of the attack: starts every part of it at its frame.
# HOW: The orb comes first, with one puff of dust in each frame, then two. At 70 it bursts in a flash; at 110 the beam comes. From 130 to 190 there
#      are rings, bolts and pieces, and from 170 on the rings get smaller. The targets are hit at 180 and all is over at 200.
# Entry: nothing; the running task has the place of the orb. Exit: the tasks it starts.
.section .text.RunLasboss1, "ax", @progbits
.globl RunLasboss1
RunLasboss1:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x60
    sw $s0, 0x48($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s3, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B2A30
     addu $s3, $v0, $s0
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B239C
     nop
    lui $a0, %hi(DrawLasboss1Orb)
    addiu $a0, $a0, %lo(DrawLasboss1Orb)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s0
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    sh $zero, 0x18($s2)
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x13D
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B239C:
    lh $v1, 0x2($s3)
    nop
    slti $v0, $v1, 0x46
    beq $v0, $zero, .L801B253C
     slti $v0, $v1, 0x28
    beq $v0, $zero, .L801B2464
     nop
    lui $a0, %hi(DrawLasboss1Dust)
    addiu $a0, $a0, %lo(DrawLasboss1Dust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $s2, $v0, $s0
    lhu $v1, 0x4($s3)
    addiu $v0, $zero, -0x190
    sh $v0, 0x6($s2)
    sh $v1, 0x4($s2)
    lhu $v1, 0x8($s3)
    addiu $v0, $zero, -0x32
    sh $v0, 0xE($s2)
    jal func_80042DA8
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2408
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B2408:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x14($s2)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    ori $v1, $zero, 0x3000
    sh $v1, 0x1A($s2)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x1F4
    j .L801B2538
     sh $v0, 0x18($s2)
.L801B2464:
    addu $s0, $zero, $zero
.L801B2468:
    lui $a0, %hi(DrawLasboss1Dust)
    addiu $a0, $a0, %lo(DrawLasboss1Dust)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    lhu $v1, 0x4($s3)
    addiu $v0, $zero, -0x190
    sh $v0, 0x6($s2)
    sh $v1, 0x4($s2)
    lhu $v1, 0x8($s3)
    addiu $v0, $zero, -0x32
    sh $v0, 0xE($s2)
    jal func_80042DA8
     sh $v1, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B24C0
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B24C0:
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x400
    jal func_80042DA8
     sh $v0, 0x14($s2)
    lui $v1, 0x576
    ori $v1, $v1, 0x19F1
    mult $v0, $v1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    ori $v1, $zero, 0x4000
    sh $v1, 0x1A($s2)
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x2
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3E8
    bne $a1, $zero, .L801B2468
     sh $v0, 0x18($s2)
.L801B2538:
    lh $v1, 0x2($s3)
.L801B253C:
    ori $v0, $zero, 0x46
    bne $v1, $v0, .L801B25EC
     ori $v0, $zero, 0x6E
    lui $a0, %hi(FlashLasboss1Screen)
    addiu $a0, $a0, %lo(FlashLasboss1Screen)
    jal StartEffectTask
     ori $s0, $zero, 0x40
    lui $a0, %hi(DrawLasboss1Shell)
    addiu $a0, $a0, %lo(DrawLasboss1Shell)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
    ori $v0, $zero, 0x28
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x182
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    ori $v0, $zero, 0x29
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x241
    lui $at, %hi(sound_first_value)
    sw $s0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x6E
.L801B25EC:
    bne $v1, $v0, .L801B2634
     nop
    lui $a0, %hi(DrawLasboss1Beam)
    addiu $a0, $a0, %lo(DrawLasboss1Beam)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0x4($s3)
    addu $s2, $v0, $v1
    sh $a0, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    sh $v0, 0x8($s2)
.L801B2634:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0x82
    bne $v1, $v0, .L801B266C
     ori $v0, $zero, 0x2A
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x13E
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
.L801B266C:
    lhu $a0, 0x2($s3)
    nop
    addiu $v0, $a0, -0x82
    sltiu $v0, $v0, 0x3C
    beq $v0, $zero, .L801B2984
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    mult $a0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $a0, $a0, $v0
    sll $a0, $a0, 16
    bne $a0, $zero, .L801B2730
     nop
    lui $s0, %hi(DrawLasboss1Ring)
    addiu $s0, $s0, %lo(DrawLasboss1Ring)
    jal StartEffectTask
     addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    addu $a0, $s0, $zero
    jal StartEffectTask
     sh $v0, 0x8($s2)
    sll $v0, $v0, 5
    lhu $v1, 0x4($s3)
    addu $s2, $v0, $s1
    sh $v1, 0x4($s2)
    lhu $v0, 0x6($s3)
    nop
    sh $v0, 0x6($s2)
    lhu $v0, 0x8($s3)
    nop
    addiu $v0, $v0, -0x1B53
    sh $v0, 0x8($s2)
.L801B2730:
    jal func_80042DA8
     nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B281C
     addu $s0, $zero, $zero
    lui $a0, %hi(DrawLasboss1Bolt)
    addiu $a0, $a0, %lo(DrawLasboss1Bolt)
    jal StartEffectTask
     lui $s0, 0x1062
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s2, $v0, $v1
    ori $v0, $zero, 0x3E8
    jal func_80042DA8
     sh $v0, 0x4($s2)
    ori $s0, $s0, 0x4DD3
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    lhu $a0, 0x6($s3)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x1F4
    jal func_80042DA8
     sh $a0, 0x6($s2)
    mult $v0, $s0
    sra $v1, $v0, 31
    sh $zero, 0xC($s2)
    sh $zero, 0xE($s2)
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x7D0
    jal func_80042DA8
     sh $v0, 0x8($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B2808
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B2808:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x600
    sh $v0, 0x10($s2)
    addu $s0, $zero, $zero
.L801B281C:
    lui $s1, 0x51EB
    ori $s1, $s1, 0x851F
.L801B2824:
    lui $a0, %hi(DrawLasboss1Debris)
    addiu $a0, $a0, %lo(DrawLasboss1Debris)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x640
    jal func_80042DA8
     sh $v0, 0x4($s2)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 5
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x3E8
    jal func_80042DA8
     sh $v0, 0x8($s2)
    subu $v0, $zero, $v0
    mult $v0, $s1
    addiu $v1, $zero, -0xC8
    sh $v1, 0xE($s2)
    sra $v1, $v0, 31
    sh $zero, 0xC($s2)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x6($s2)
    mult $v0, $s1
    addiu $a1, $s0, 0x1
    addu $s0, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x3
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    bne $a1, $zero, .L801B2824
     sh $v0, 0x10($s2)
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0xAA
    bne $v0, $zero, .L801B2984
     nop
    lui $v0, %hi(lasboss1_ring_width)
    lhu $v0, %lo(lasboss1_ring_width)($v0)
    nop
    addiu $v0, $v0, -0x258
    lui $at, %hi(lasboss1_ring_width)
    sh $v0, %lo(lasboss1_ring_width)($at)
.L801B2984:
    lh $v1, 0x2($s3)
    ori $v0, $zero, 0xB4
    bne $v1, $v0, .L801B29DC
     nop
    addu $s0, $zero, $zero
.L801B2998:
    lui $v1, %hi(lasboss1_targets)
    lh $v1, %lo(lasboss1_targets)($v1)
    sll $v0, $s0, 16
    sra $a0, $v0, 16
    srav $v1, $v1, $a0
    andi $v1, $v1, 0x1
    beq $v1, $zero, .L801B29C4
     addiu $v0, $s0, 0x1
    jal ShowTargetHit
     nop
    addiu $v0, $s0, 0x1
.L801B29C4:
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B2998
     nop
.L801B29DC:
    lhu $v0, 0x2($s3)
    ori $v1, $zero, 0xC8
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2A30
     ori $v0, $zero, 0x28
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    addiu $v0, $zero, -0x1
    lui $at, %hi(cinematicEffectActive)
    sb $zero, %lo(cinematicEffectActive)($at)
    sh $v0, 0x0($s3)
.L801B2A30:
    lw $ra, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_lasboss 801B2A50 StartLasboss1Tasks
# WHAT IT DOES: Starts the attack.
# HOW: Its space lies at the battle's own middle without a turn; the timetable is told where the orb is. A script moves the camera.
# Entry: the targets, one bit each, and the attacker. Exit: the tasks it starts.
.section .text.StartLasboss1Tasks, "ax", @progbits
.globl StartLasboss1Tasks
StartLasboss1Tasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(Lasboss1PacketBufferTask)
    addiu $a0, $a0, %lo(Lasboss1PacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(lasboss1_textures)
    addiu $a0, $a0, %lo(lasboss1_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(lasboss1_target_middle)
    addiu $a1, $a1, %lo(lasboss1_target_middle)
    lui $at, %hi(lasboss1_targets)
    sh $a0, %lo(lasboss1_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunLasboss1)
    addiu $a0, $a0, %lo(RunLasboss1)
    jal StartEffectTask
     nop
    addu $a0, $s1, $zero
    sll $a1, $s1, 1
    addu $a1, $a1, $s1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $s1
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_8015191E)
    addiu $at, $at, %lo(D_8015191E)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    lui $a0, %hi(lasboss1_targets)
    lh $a0, %lo(lasboss1_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0xC
    lui $a0, %hi(lasboss1_space_turn)
    addiu $a0, $a0, %lo(lasboss1_space_turn)
    lui $v0, %hi(D_801E6BFC)
    addiu $v0, $v0, %lo(D_801E6BFC)
    addiu $s0, $v0, -0x14
    lui $at, %hi(D_801E6C00)
    sw $zero, %lo(D_801E6C00)($at)
    sw $zero, 0x0($v0)
    lui $at, %hi(D_801E6C04)
    sw $zero, %lo(D_801E6C04)($at)
    jal RotMatrixYXZ
     addu $a1, $s0, $zero
    lui $a0, %hi(lasboss1_camera_script)
    addiu $a0, $a0, %lo(lasboss1_camera_script)
    addu $a1, $s0, $zero
    jal StartLasboss1Camera
     addu $a2, $s1, $zero
    lui $a0, %hi(ShakeLasboss1Camera)
    addiu $a0, $a0, %lo(ShakeLasboss1Camera)
    jal StartEffectTask
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
