# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_spade2 801B13C0 AwaitSpadeHealEnd
# WHAT IT DOES: A task that starts the healing when the card has reached the target.
# HOW: Waits until frame 90.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.AwaitSpadeHealEnd, "ax", @progbits
.globl AwaitSpadeHealEnd
AwaitSpadeHealEnd:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1430
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x5A
    bne $v1, $v0, .L801B1420
     nop
    lui $a0, %hi(spade_heal_target)
    lw $a0, %lo(spade_heal_target)($a0)
    lui $a1, %hi(spade_heal_attacker)
    lw $a1, %lo(spade_heal_attacker)($a1)
    jal StartSpadeHeal
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1420:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B1430:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_spade2 801B1444 BeginSpadeHeal
# WHAT IT DOES: Starts the card and the healing that follows it.
# HOW: Runs as a task for one frame. Both tasks it starts get the target's place.
# Entry: nothing. Exit: this task ends.
.section .text.BeginSpadeHeal, "ax", @progbits
.globl BeginSpadeHeal
BeginSpadeHeal:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(spade_heal_target)
    lw $a0, %lo(spade_heal_target)($a0)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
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
     addiu $a2, $sp, 0x10
    lui $a0, %hi(RunSpadeHealCard)
    addiu $a0, $a0, %lo(RunSpadeHealCard)
    jal StartEffectTask
     nop
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    jal NoteSpadeHealPlaces
     nop
    lui $a0, %hi(AwaitSpadeHealEnd)
    addiu $a0, $a0, %lo(AwaitSpadeHealEnd)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x13($sp)
    lwr $v0, 0x10($sp)
    lwl $v1, 0x17($sp)
    lwr $v1, 0x14($sp)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_spade2 801B1540 StartSpadeHealCard
# WHAT IT DOES: Gets the card that heals ready.
# HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
# Entry: the targets as bits, the attacker's number. Exit: the globals of the effect are set.
.section .text.StartSpadeHealCard, "ax", @progbits
.globl StartSpadeHealCard
StartSpadeHealCard:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(SpadeHealPacketBufferTask)
    addiu $a0, $a0, %lo(SpadeHealPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(spade_heal_textures)
    addiu $a0, $a0, %lo(spade_heal_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(spade_heal_packet_task)
    sw $v0, %lo(spade_heal_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(spade_heal_targets)
    sw $s0, %lo(spade_heal_targets)($at)
    srav $v0, $s0, $v1
.L801B15AC:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B15CC
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B15CC
     nop
    lui $at, %hi(spade_heal_target)
    sw $v1, %lo(spade_heal_target)($at)
.L801B15CC:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B15AC
     srav $v0, $s0, $v1
    lui $at, %hi(spade_heal_attacker)
    sw $s1, %lo(spade_heal_attacker)($at)
    lui $a0, %hi(BeginSpadeHeal)
    addiu $a0, $a0, %lo(BeginSpadeHeal)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
