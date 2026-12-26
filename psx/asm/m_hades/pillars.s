# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B5C1C RunHadesPillarDust
# WHAT IT DOES: A task that throws up dust round the foot of a rising pillar.
# HOW: As for the ground's dust, but the clouds get smaller, the circle keeps its width, and new ones, up to six in a
#      frame, start for 20 frames only.
# Entry: nothing; the running task holds the middle (place), the speed (stepY) and what is added to it (valueB), how many
#        clouds come in a frame (valueD) and which set of dust is its own (valueE). Exit: the task ends after 36 frames.
.section .text.RunHadesPillarDust, "ax", @progbits
.globl RunHadesPillarDust
RunHadesPillarDust:
    addiu $sp, $sp, -0x58
    sw $s4, 0x48($sp)
    addu $s4, $zero, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(D_801F1068)
    addiu $s2, $s2, %lo(D_801F1068)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s3, 0x44($sp)
    sw $s1, 0x3C($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v1, 0x1C($s3)
    lui $s1, %hi(pillar_dust_matrix)
    addiu $s1, $s1, %lo(pillar_dust_matrix)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(particles)
    lw $v1, %lo(particles)($v1)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    addu $s0, $s5, $zero
.L801B5C94:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B5DB4
     ori $v0, $zero, 0x40
    lhu $v1, 0x2($s0)
    sh $v0, 0x2($s2)
    ori $v1, $v1, 0x8000
    sh $v1, 0x0($s2)
    lhu $v0, 0x16($s0)
    nop
    sh $v0, 0x10($s1)
    sh $v0, 0x8($s1)
    sh $v0, 0x0($s1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    addu $a1, $s1, $zero
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5DB4
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    lhu $v1, 0x10($s0)
    subu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    lhu $v0, 0x16($s0)
    sh $a0, 0xC($s0)
    sh $v1, 0x10($s0)
    lh $v1, 0x2($s0)
    addiu $v0, $v0, -0x8
    slti $v1, $v1, 0xF
    bne $v1, $zero, .L801B5DA4
     sh $v0, 0x16($s0)
    sh $zero, 0x0($s0)
.L801B5DA4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5DB4:
    addiu $s4, $s4, 0x1
    slti $v0, $s4, 0x12C
    bne $v0, $zero, .L801B5C94
     addiu $s0, $s0, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B6074
     nop
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x24
    bne $v0, $zero, .L801B5DF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B5DF0:
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B6064
     nop
    lh $v0, 0x18($s3)
    nop
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B5E20
     ori $s6, $zero, 0x1900
    ori $v0, $zero, 0x5
    sh $v0, 0x18($s3)
.L801B5E20:
    lhu $v0, 0x18($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x18($s3)
    sll $v0, $v0, 16
    blez $v0, .L801B6040
     addu $s4, $zero, $zero
    addu $v1, $zero, $zero
.L801B5E40:
    addu $a0, $s5, $zero
.L801B5E44:
    lh $v0, 0x0($a0)
    nop
    beq $v0, $zero, .L801B5E68
     slti $v0, $v1, 0x12C
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x12C
    bne $v0, $zero, .L801B5E44
     addiu $a0, $a0, 0x18
    slti $v0, $v1, 0x12C
.L801B5E68:
    beq $v0, $zero, .L801B6040
     sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $s2, $v0, $s5
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s2)
    jal func_80042DA8
     sh $zero, 0x2($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B5E9C
     addiu $s4, $s4, 0x1
    addiu $v0, $v1, 0xFFF
.L801B5E9C:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    jal func_80042DA8
     subu $s1, $v1, $v0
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
     addiu $s0, $v0, 0xB4
    mult $v0, $s0
    lhu $v1, 0x4($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x4($s2)
    lui $v1, 0x8888
    ori $v1, $v1, 0x8889
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $a1, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $a1, $v1, 4
    subu $a1, $a1, $v1
    sll $a1, $a1, 1
    lhu $v1, 0x6($s3)
    subu $v0, $v0, $a1
    subu $v1, $v1, $v0
    jal rsin
     sh $v1, 0x6($s2)
    mult $v0, $s0
    lhu $v1, 0x8($s3)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x8($s2)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 1
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    subu $v0, $v0, $v1
    lh $v1, 0xE($s3)
    addiu $v0, $v0, 0x6E
    jal rcos
     addu $s0, $v1, $v0
    mult $v0, $s0
    addu $a0, $s1, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s2)
    lui $v1, 0xB216
    ori $v1, $v1, 0x42C9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    addu $a0, $a0, $v0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 7
    subu $v0, $v0, $v1
    addiu $s1, $v0, 0x580
    mult $s6, $s1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x16($s2)
    lh $v0, 0x18($s3)
    nop
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B5E40
     addu $v1, $zero, $zero
.L801B6040:
    lhu $v0, 0xE($s3)
    lhu $v1, 0x12($s3)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0xE($s3)
    sll $v0, $v0, 16
    bgez $v0, .L801B6064
     nop
    sh $zero, 0xE($s3)
.L801B6064:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B6074:
    lw $ra, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hades 801B60A0 RunHadesPillar
# WHAT IT DOES: A task that draws one pillar and lets it rise out of the ground.
# HOW: The pillar goes up to the ground's height, slower and slower, while the limit it is cut at goes down its mesh, so
#      nothing shows below the ground. The mesh is brought to the pillar's own width and height.
# Entry: nothing; the running task holds the place with its step (stepY), the limit (valueD) with its step (stepD), which
#        pillar it is (valueE) and for how many frames it rises (valueF). Exit: the task ends with the summon.
.section .text.RunHadesPillar, "ax", @progbits
.globl RunHadesPillar
RunHadesPillar:
    addiu $sp, $sp, -0x58
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $a0, $sp, 0x10
    sw $ra, 0x54($sp)
    sw $s2, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    addu $s2, $v0, $v1
    lh $s0, 0x1C($s2)
    addiu $s1, $sp, 0x18
    sh $zero, 0x10($sp)
    sll $s0, $s0, 2
    lui $at, %hi(pillar_angles)
    addiu $at, $at, %lo(pillar_angles)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addu $a1, $s1, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s2)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s2)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s2)
    lui $a0, 0x6666
    sw $v0, 0x34($sp)
    lui $at, %hi(pillar_widths)
    addiu $at, $at, %lo(pillar_widths)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a0, 0xBAE9
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lui $at, %hi(pillar_heights)
    addiu $at, $at, %lo(pillar_heights)
    addu $at, $at, $s0
    lw $v1, 0x0($at)
    ori $a0, $a0, 0x7519
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $a1, $sp, 0x38
    addu $a0, $s1, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 11
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addu $a1, $s1, $zero
    jal CompMatrix
     addu $a2, $s1, $zero
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addu $a0, $s1, $zero
    lui $v0, %hi(pillar_mesh)
    addiu $v0, $v0, %lo(pillar_mesh)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0xC
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(battle_packet_pointer)
    lw $v1, %lo(battle_packet_pointer)($v1)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F80000C)
    sw $v1, %lo(D_1F80000C)($at)
    lh $a1, 0x18($s2)
    jal DrawHadesPillar
     lui $a0, 0x1F80
    lui $v1, %hi(summon_over)
    lw $v1, %lo(summon_over)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bgez $v1, .L801B6228
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B6228:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B62C4
     nop
    lh $v0, 0x2($s2)
    lh $v1, 0x1E($s2)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B62B4
     nop
    lhu $v0, 0x6($s2)
    lhu $a0, 0xE($s2)
    lhu $v1, 0xE($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lh $a0, 0x6($s2)
    subu $v1, $v1, $v0
    bgez $a0, .L801B6284
     sh $v1, 0xE($s2)
    sh $zero, 0x6($s2)
.L801B6284:
    lhu $v0, 0x18($s2)
    lhu $a0, 0x1A($s2)
    lhu $v1, 0x1A($s2)
    addu $v0, $v0, $a0
    sh $v0, 0x18($s2)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lh $a0, 0x18($s2)
    subu $v1, $v1, $v0
    blez $a0, .L801B62B4
     sh $v1, 0x1A($s2)
    sh $zero, 0x18($s2)
.L801B62B4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B62C4:
    lw $ra, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hades 801B62E0 StartHadesPillars
# WHAT IT DOES: A task that starts the four pillars, each at its own time, and the dust at their feet.
# HOW: A pillar begins a seventh of its way per frame and all cut away. Its dust uses the set after the ground's and those of the
#      pillars before it.
# Entry: nothing; the running task. Exit: the task ends with the start of the last pillar.
.section .text.StartHadesPillars, "ax", @progbits
.globl StartHadesPillars
StartHadesPillars:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x30
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B64D0
     sw $s0, 0x10($sp)
    addu $s2, $zero, $zero
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s6, $v0, $zero
    ori $s4, $zero, 0x1C20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    ori $s3, $zero, 0x1
    sll $v0, $v0, 5
    addu $s5, $v0, $s6
.L801B6338:
    sll $s1, $s2, 2
    lh $v1, 0x2($s5)
    lui $at, %hi(pillar_starts)
    addiu $at, $at, %lo(pillar_starts)
    addu $at, $at, $s1
    lw $v0, 0x0($at)
    nop
    bne $v1, $v0, .L801B648C
     nop
    lui $a0, %hi(RunHadesPillar)
    addiu $a0, $a0, %lo(RunHadesPillar)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lui $at, %hi(pillar_x)
    addiu $at, $at, %lo(pillar_x)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    addu $s0, $s0, $s6
    sh $v0, 0x4($s0)
    lui $at, %hi(pillar_y)
    addiu $at, $at, %lo(pillar_y)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $a0, 0x9249
    sh $v0, 0x6($s0)
    lhu $v1, 0x6($s0)
    ori $a0, $a0, 0x2493
    sll $v1, $v1, 16
    sra $a1, $v1, 16
    mult $a1, $a0
    lui $at, %hi(pillar_z)
    addiu $at, $at, %lo(pillar_z)
    addu $at, $at, $s1
    lhu $a0, 0x0($at)
    addiu $v0, $zero, -0xAF5
    sh $v0, 0x18($s0)
    ori $v0, $zero, 0x190
    sra $v1, $v1, 31
    sh $v0, 0x1A($s0)
    sh $s2, 0x1C($s0)
    sh $a0, 0x8($s0)
    mfhi $v0
    addu $v0, $v0, $a1
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    subu $v0, $zero, $v0
    sh $v0, 0xE($s0)
    lui $at, %hi(pillar_rising_frames)
    addiu $at, $at, %lo(pillar_rising_frames)
    addu $at, $at, $s1
    lhu $v0, 0x0($at)
    lui $a0, %hi(RunHadesPillarDust)
    addiu $a0, $a0, %lo(RunHadesPillarDust)
    jal StartEffectTask
     sh $v0, 0x1E($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s6
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    addu $a1, $zero, $zero
    addu $a0, $s4, $zero
    lui $a2, %hi(particles)
    lw $a2, %lo(particles)($a2)
    addiu $v1, $zero, -0x46
    sh $v1, 0x6($v0)
    ori $v1, $zero, 0x6E
    sh $v1, 0xE($v0)
    addiu $v1, $zero, -0x8
    sh $v1, 0x12($v0)
    ori $v1, $zero, 0x2
    sh $v1, 0x18($v0)
    sh $s3, 0x1C($v0)
.L801B6474:
    addu $v0, $a2, $a0
    sh $zero, 0x0($v0)
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x12C
    bne $v0, $zero, .L801B6474
     addiu $a0, $a0, 0x18
.L801B648C:
    addiu $s4, $s4, 0x1C20
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L801B6338
     addiu $s3, $s3, 0x1
    lh $v0, 0x2($s5)
    lui $v1, %hi(D_801F10F8)
    lw $v1, %lo(D_801F10F8)($v1)
    nop
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B64C0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
.L801B64C0:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B64D0:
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
