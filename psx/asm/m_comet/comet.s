# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_comet 801B0C58 RunComet
# WHAT IT DOES: Runs Comet at one target frame by frame.
# HOW: Frame 0 darkens the stage. Frame 4 starts the rock 5000 above a point 2000 from the attacker; it needs 15 frames to the target and begins 300
#      further back on its way. When it is there, the blast and ten stones start, the screen goes white for a moment and the battle is told of the
#      hit. Then a puff of smoke comes in each of 20 frames.
# Entry: nothing; the running task has the target's number in state and its place. Exit: the tasks it starts.
.section .text.RunComet, "ax", @progbits
.globl RunComet
RunComet:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x38
    sw $s1, 0x24($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B1234
     addu $s3, $v0, $s1
    lh $s4, 0x2($s3)
    nop
    bne $s4, $zero, .L801B0CC8
     ori $a0, $zero, 0x800
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
.L801B0CC8:
    addiu $s4, $s4, -0x4
    bne $s4, $zero, .L801B0F34
     ori $v0, $zero, 0xF
    lui $a0, %hi(DrawCometRock)
    addiu $a0, $a0, %lo(DrawCometRock)
    jal StartEffectTask
     nop
    lui $a1, %hi(comet_attacker)
    lw $a1, %lo(comet_attacker)($a1)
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
    lui $a1, %hi(comet_attacker)
    lw $a1, %lo(comet_attacker)($a1)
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
    addiu $v1, $zero, -0x1388
    sh $v1, 0x6($s0)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    sra $v1, $v1, 12
    addu $a1, $a1, $v1
    sh $a1, 0x4($s0)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $a1, %hi(comet_attacker)
    lw $a1, %lo(comet_attacker)($a1)
    lui $a2, 0x8888
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $a0, $v1, 5
    subu $a0, $a0, $v1
    sll $a0, $a0, 3
    subu $a0, $a0, $a1
    sll $a0, $a0, 2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v1, 0x4($s3)
    lh $v0, 0x4($s0)
    ori $a2, $a2, 0x8889
    subu $v1, $v1, $v0
    mult $v1, $a2
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x10($sp)
    lh $v1, 0x6($s0)
    nop
    subu $v1, $zero, $v1
    mult $v1, $a2
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0xE($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x14($sp)
    lh $v1, 0x8($s3)
    lh $v0, 0x8($s0)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a2
    addiu $a0, $sp, 0x10
    addu $a1, $a0, $zero
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sh $v0, 0x10($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    jal func_8003A08C
     sw $v0, 0x18($sp)
    ori $a0, $zero, 0x21
    lw $v0, 0x10($sp)
    ori $a1, $zero, 0x40
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x4($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lw $v0, 0x14($sp)
    ori $a2, $zero, 0x4C
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x6($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lw $v0, 0x18($sp)
    ori $a3, $zero, 0x4D
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    lhu $v1, 0x8($s0)
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    jal PlayEffectSound
     sh $v1, 0x8($s0)
    ori $v0, $zero, 0xF
.L801B0F34:
    bne $s4, $v0, .L801B10F8
     ori $v0, $zero, 0x10
    lui $a0, %hi(DrawCometBlast)
    addiu $a0, $a0, %lo(DrawCometBlast)
    jal StartEffectTask
     lui $s2, 0x1062
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    addu $s1, $zero, $zero
    lhu $v0, 0x4($s3)
    sh $zero, 0x6($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s3)
    ori $s2, $s2, 0x4DD3
    sh $v0, 0x8($s0)
.L801B0F70:
    lui $a0, %hi(DrawCometStone)
    addiu $a0, $a0, %lo(DrawCometStone)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    lwl $v0, 0x7($s3)
    lwr $v0, 0x4($s3)
    lwl $v1, 0xB($s3)
    lwr $v1, 0x8($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    jal func_80042DA8
     sh $zero, 0x6($s0)
    mult $v0, $s2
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
    mult $v0, $s2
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
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    sh $zero, 0x0($s0)
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 10
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x200
    jal func_80042DA8
     sh $v0, 0x1C($s0)
    andi $v0, $v0, 0x1
    sh $v0, 0x1E($s0)
    slti $v0, $s1, 0xA
    bne $v0, $zero, .L801B0F70
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x10
.L801B10F8:
    bne $s4, $v0, .L801B110C
     ori $v0, $zero, 0xF
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x8
    ori $v0, $zero, 0xF
.L801B110C:
    bne $s4, $v0, .L801B1124
     addiu $v0, $s4, -0xF
    lh $a0, 0x0($s3)
    jal ShowTargetHit
     nop
    addiu $v0, $s4, -0xF
.L801B1124:
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B1218
     ori $v0, $zero, 0x23
    addu $s1, $zero, $zero
    lui $s2, 0x1062
    ori $s2, $s2, 0x4DD3
.L801B113C:
    lui $a0, %hi(DrawCometSmoke)
    addiu $a0, $a0, %lo(DrawCometSmoke)
    jal StartEffectTask
     addiu $s1, $s1, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    mult $v0, $s2
    lhu $a1, 0x4($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x3E8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x4($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    jal func_80042DA8
     sh $v1, 0x6($s0)
    mult $v0, $s2
    lhu $a1, 0x8($s3)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x3E8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    blez $s1, .L801B113C
     sh $a1, 0x8($s0)
    ori $v0, $zero, 0x23
.L801B1218:
    bne $s4, $v0, .L801B1224
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1224:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801B1234:
    lw $ra, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_comet 801B1258 StartCometAtTarget
# WHAT IT DOES: Starts Comet at one target.
# HOW: The task gets the target's number and the place of its middle.
# Entry: the target's number. Exit: nothing.
.section .text.StartCometAtTarget, "ax", @progbits
.globl StartCometAtTarget
StartCometAtTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunComet)
    addiu $a0, $a0, %lo(RunComet)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sh $a0, 0x0($v0)
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $v0, 0x4
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_comet 801B12D8 EndCometTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame, and ends the effect.
# HOW: A task that changes between two buffers, as the other one is still being drawn. When no other effect task is left, it lets the stage get its
#      light back and ends.
# Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
.section .text.EndCometTask, "ax", @progbits
.globl EndCometTask
EndCometTask:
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
    lui $v1, %hi(comet_textures)
    addiu $v1, $v1, %lo(comet_textures)
    bne $v0, $zero, .L801B1318
     nop
    lui $v1, %hi(comet_packet_buffer)
    addiu $v1, $v1, %lo(comet_packet_buffer)
.L801B1318:
    lhu $v0, 0x2($s0)
    lui $at, %hi(comet_packet_pointer)
    sw $v1, %lo(comet_packet_pointer)($at)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1350
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1350:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_comet 801B1364 StartCometOnTargets
# WHAT IT DOES: Starts Comet.
# HOW: Loads the textures if they are not there from the last time, and has the battle start the effect at each target in turn.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartCometOnTargets, "ax", @progbits
.globl StartCometOnTargets
StartCometOnTargets:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(EndCometTask)
    addiu $a0, $a0, %lo(EndCometTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    lui $v0, %hi(actionEffectWaiting)
    lbu $v0, %lo(actionEffectWaiting)($v0)
    lui $at, %hi(comet_attacker)
    sw $s0, %lo(comet_attacker)($at)
    bne $v0, $zero, .L801B13BC
     addu $a0, $s1, $zero
    lui $a0, %hi(comet_textures)
    addiu $a0, $a0, %lo(comet_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s1, $zero
.L801B13BC:
    addu $a1, $s0, $zero
    lui $a3, %hi(StartCometAtTarget)
    addiu $a3, $a3, %lo(StartCometAtTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
