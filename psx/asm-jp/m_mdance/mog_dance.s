# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mdance 801B04B4 StartMogDanceHealing
# WHAT IT DOES: Starts the healing on every target.
# HOW: One target after the other, 10 frames apart, when there are five or more; otherwise all at once. The sound plays.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartMogDanceHealing, "ax", @progbits
.globl StartMogDanceHealing
StartMogDanceHealing:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal CountTargets
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    slti $v0, $v0, 0x5
    xori $v0, $v0, 0x1
    subu $v0, $zero, $v0
    lui $a3, %hi(StartMogDanceSparkles)
    addiu $a3, $a3, %lo(StartMogDanceSparkles)
    jal ForEachTarget
     andi $a2, $v0, 0xA
    jal GetTargetsSoundPan
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mdance 801B0524 RunMogDance
# WHAT IT DOES: The timetable of the dance.
# HOW: Frame 6 has the battle show the moogle, with its face to the party. The step's sound plays in the frames 21, 29, 37, 44 and 50. Frame 36 turns
#      the moogle round, frame 48 starts the healing, and frame 50 takes the moogle away and ends the task. Nothing happens while the battle is
#      paused.
# Entry: nothing; the running task holds the moogle's place and in step.vx the attacker's turn. Exit: nothing.
.section .text.RunMogDance, "ax", @progbits
.globl RunMogDance
RunMogDance:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B0664
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x6
    bne $v1, $v0, .L801B05A4
     ori $v0, $zero, 0x15
    jal NewEffectMessage
     ori $a0, $zero, 0x1
    lwl $v1, 0x7($s0)
    lwr $v1, 0x4($s0)
    lwl $a0, 0xB($s0)
    lwr $a0, 0x8($s0)
    swl $v1, 0x7($v0)
    swr $v1, 0x4($v0)
    swl $a0, 0xB($v0)
    swr $a0, 0x8($v0)
    lhu $v1, 0xC($s0)
    nop
    addiu $v1, $v1, 0x800
    sh $v1, 0x10($v0)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x15
.L801B05A4:
    beq $v1, $v0, .L801B05CC
     ori $v0, $zero, 0x1D
    beq $v1, $v0, .L801B05CC
     ori $v0, $zero, 0x25
    beq $v1, $v0, .L801B05CC
     ori $v0, $zero, 0x2C
    beq $v1, $v0, .L801B05CC
     ori $v0, $zero, 0x32
    bne $v1, $v0, .L801B05E4
     nop
.L801B05CC:
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x263
.L801B05E4:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x24
    bne $v1, $v0, .L801B0614
     ori $v0, $zero, 0x32
    lui $v1, %hi(D_80154116)
    addiu $v1, $v1, %lo(D_80154116)
    lhu $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x800
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x32
.L801B0614:
    bne $v1, $v0, .L801B062C
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x2
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B062C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x30
    bne $v1, $v0, .L801B0654
     nop
    lui $a0, %hi(mog_dance_targets)
    lw $a0, %lo(mog_dance_targets)($a0)
    lui $a1, %hi(mog_dance_attacker)
    lw $a1, %lo(mog_dance_attacker)($a1)
    jal StartMogDanceHealing
     nop
.L801B0654:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0664:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_mdance 801B0678 PlaceMogDance
# WHAT IT DOES: Finds where the moogle dances and starts the dance.
# HOW: 900 in front of the middle of the targets, on the side the attacker looks away from. The task ends at once.
# Entry: nothing; targets and attacker are in globals. Exit: nothing.
.section .text.PlaceMogDance, "ax", @progbits
.globl PlaceMogDance
PlaceMogDance:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunMogDance)
    addiu $a0, $a0, %lo(RunMogDance)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lui $a0, %hi(mog_dance_targets)
    lw $a0, %lo(mog_dance_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    lui $a0, %hi(mog_dance_attacker)
    lw $a0, %lo(mog_dance_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    ori $v1, $zero, 0x800
    sh $v0, 0xC($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0730
     nop
    lhu $v0, 0x8($s0)
    j .L801B073C
     addiu $v0, $v0, 0x384
.L801B0730:
    lhu $v0, 0x8($s0)
    nop
    addiu $v0, $v0, -0x384
.L801B073C:
    sh $v0, 0x8($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_mdance 801B0754 BeginMogDance
# WHAT IT DOES: Begins Mog Dance.
# HOW: Starts the task that changes the packet buffer and the one that finds the moogle's place.
# Entry: the targets as bits, the attacker. Exit: both in globals.
.section .text.BeginMogDance, "ax", @progbits
.globl BeginMogDance
BeginMogDance:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MogDancePacketBufferTask)
    addiu $a0, $a0, %lo(MogDancePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(PlaceMogDance)
    addiu $a0, $a0, %lo(PlaceMogDance)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(mog_dance_packet_task)
    sw $v0, %lo(mog_dance_packet_task)($at)
    jal StartEffectTask
     nop
    lui $at, %hi(mog_dance_targets)
    sw $s0, %lo(mog_dance_targets)($at)
    lui $at, %hi(mog_dance_attacker)
    sw $s1, %lo(mog_dance_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
