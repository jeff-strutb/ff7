# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_cometeo 801B0C4C RunComet2Fall
# WHAT IT DOES: Runs the fall of one rock.
# HOW: Frame 0 starts the rock 6000 above a point 3000 from the attacker; it needs ten frames to its place and begins 500 further back on its way.
#      Frame 9 starts the blast and five stones, and each of the frames 10 to 24 a puff of smoke.
# Entry: nothing; the running task has the place where the rock comes down. Exit: the tasks it starts.
.section .text.RunComet2Fall, "ax", @progbits
.globl RunComet2Fall
RunComet2Fall:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s1, 0x24($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B11D4
     addu $s2, $v0, $s1
    lh $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L801B0EF4
     nop
    lui $a0, %hi(DrawComet2Rock)
    addiu $a0, $a0, %lo(DrawComet2Rock)
    jal StartEffectTask
     nop
    lui $a1, %hi(comet2_attacker)
    lw $a1, %lo(comet2_attacker)($a1)
    sll $v0, $v0, 5
    sll $a0, $a1, 1
    addu $a0, $a0, $a1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v1
    lh $a0, 0x0($at)
    jal rsin
     addu $s0, $v0, $s1
    lui $a1, %hi(comet2_attacker)
    lw $a1, %lo(comet2_attacker)($a1)
    nop
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    lhu $a1, 0x0($at)
    addiu $v1, $zero, -0x1770
    sh $v1, 0x6($s0)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    sh $a1, 0x4($s0)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $a1, %hi(comet2_attacker)
    lw $a1, %lo(comet2_attacker)($a1)
    lui $a2, 0x6666
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, 0x4($s2)
    lh $v0, 0x4($s0)
    ori $a2, $a2, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    lh $v1, 0x6($s2)
    lh $v0, 0x6($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    lh $v1, 0x8($s2)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal func_8003A08C
     sw $v0, 0x18($sp)
    lw $v1, 0x10($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x4($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lw $v1, 0x14($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x6($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lw $v1, 0x18($sp)
    nop
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x8($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s0)
.L801B0EF4:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x9
    bne $v1, $v0, .L801B10C4
     nop
    lui $a0, %hi(DrawComet2Blast)
    addiu $a0, $a0, %lo(DrawComet2Blast)
    jal StartEffectTask
     lui $s3, 0x1062
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    addu $s1, $zero, $zero
    ori $s3, $s3, 0x4DD3
.L801B0F44:
    lui $a0, %hi(DrawComet2Stone)
    addiu $a0, $a0, %lo(DrawComet2Stone)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s2)
    lwr $v0, 0x4($s2)
    lwl $v1, 0xB($s2)
    lwr $v1, 0x8($s2)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     sh $zero, 0x6($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA
    jal func_80042DA8
     sh $v0, 0xC($s0)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x12C
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0xE($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA
    jal func_80042DA8
     sh $v0, 0x10($s0)
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, -0x20
    jal func_80042DA8
     sb $v0, 0x18($s0)
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, -0x20
    jal func_80042DA8
     sb $v0, 0x19($s0)
    andi $v0, $v0, 0x3F
    addiu $v0, $v0, -0x20
    jal func_80042DA8
     sb $v0, 0x1A($s0)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    sh $zero, 0x0($s0)
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 11
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 9
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x200
    jal func_80042DA8
     sh $v0, 0x1C($s0)
    andi $v0, $v0, 0x1
    sh $v0, 0x1E($s0)
    slti $v0, $s1, 0x5
    bne $v0, $zero, .L801B0F44
     nop
.L801B10C4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0xA
    sltiu $v0, $v0, 0xF
    beq $v0, $zero, .L801B11B0
     nop
    addu $s1, $zero, $zero
    lui $s3, 0x6666
    ori $s3, $s3, 0x6667
.L801B10E8:
    lui $a0, %hi(DrawComet2Smoke)
    addiu $a0, $a0, %lo(DrawComet2Smoke)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s3
    lhu $a1, 0x4($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x500
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s3
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    subu $a0, $a0, $v0
    jal func_80042DA8
     sh $a0, 0x6($s0)
    mult $v0, $s3
    lhu $a1, 0x8($s2)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x500
    mfhi $a0
    sra $a0, $a0, 10
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    blez $s1, .L801B10E8
     sh $a1, 0x8($s0)
.L801B11B0:
    lh $v1, 0x2($s2)
    ori $v0, $zero, 0x19
    bne $v1, $v0, .L801B11C4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B11C4:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B11D4:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_cometeo 801B11F4 RunComet2
# WHAT IT DOES: Runs Comet 2 frame by frame.
# HOW: Darkens the stage for eight frames. Then a rock starts every ten frames, six in all, each up to 3000 from the middle of the targets. From the
#      20th of these frames on the battle is told every eight frames of one more target that is hit.
# Entry: nothing; the running task has in state how many targets were told. Exit: the tasks it starts.
.section .text.RunComet2, "ax", @progbits
.globl RunComet2
RunComet2:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B13E0
     addu $s2, $v0, $v1
    lh $s0, 0x2($s2)
    nop
    bne $s0, $zero, .L801B1268
     addiu $s0, $s0, -0x8
    ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x8
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    j .L801B13D0
     nop
.L801B1268:
    bltz $s0, .L801B13D0
     addiu $v0, $s0, -0x14
    bltz $v0, .L801B12CC
     andi $v0, $v0, 0x7
    bne $v0, $zero, .L801B12D0
     slti $v0, $s0, 0x3C
    lh $v0, 0x0($s2)
    nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s1, $v0, .L801B12D0
     slti $v0, $s0, 0x3C
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    sh $s1, 0x0($v0)
    lhu $v1, 0x0($s2)
    nop
    sh $v1, 0x10($v0)
    lhu $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s2)
.L801B12CC:
    slti $v0, $s0, 0x3C
.L801B12D0:
    beq $v0, $zero, .L801B13C8
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $s0, $v0
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    bne $s0, $v0, .L801B13D0
     nop
    lui $a0, %hi(RunComet2Fall)
    addiu $a0, $a0, %lo(RunComet2Fall)
    jal StartEffectTask
     lui $s1, 0x576
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $s0, $v0
    ori $s1, $s1, 0x19F1
    mult $v0, $s1
    lui $a1, %hi(comet2_targets_center)
    lhu $a1, %lo(comet2_targets_center)($a1)
    sra $v1, $v0, 31
    sh $zero, 0x6($s0)
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    addiu $a1, $a1, -0xBB8
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 4
    lui $a0, %hi(D_801D425C)
    lhu $a0, %lo(D_801D425C)($a0)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xBB8
    j .L801B13D0
     sh $a0, 0x8($s0)
.L801B13C8:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B13D0:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
.L801B13E0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_cometeo 801B1488 StartComet2OnTargets
# WHAT IT DOES: Starts Comet 2.
# HOW: Notes the middle of the targets, loads the textures if they are not there from the last time and plays both sounds from the side where the
#      targets stand.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartComet2OnTargets, "ax", @progbits
.globl StartComet2OnTargets
StartComet2OnTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(EndComet2Task)
    addiu $a0, $a0, %lo(EndComet2Task)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $a1, %hi(comet2_targets_center)
    addiu $a1, $a1, %lo(comet2_targets_center)
    lui $at, %hi(comet2_targets)
    sw $s1, %lo(comet2_targets)($at)
    lui $at, %hi(comet2_attacker)
    sw $s0, %lo(comet2_attacker)($at)
    jal GetTargetsCentre
     addu $a0, $s1, $zero
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    nop
    bne $v0, $zero, .L801B14F4
     addu $a1, $zero, $zero
    lui $a0, %hi(comet2_textures)
    addiu $a0, $a0, %lo(comet2_textures)
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
.L801B14F4:
    lui $a0, %hi(RunComet2)
    addiu $a0, $a0, %lo(RunComet2)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    jal GetTargetsSoundPan
     addu $a0, $s1, $zero
    ori $a0, $zero, 0x21
    addu $a1, $v0, $zero
    ori $a2, $zero, 0x94
    jal PlayEffectSound
     ori $a3, $zero, 0x19C
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
