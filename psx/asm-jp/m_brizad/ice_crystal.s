# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizad 801B0000 RunIceSpellCrystal
# WHAT IT DOES: Draws the crystal.
# HOW: It grows with each frame and with the size of the target, and fades at the same time. Ends at 15.
# Entry: nothing; the running task holds place, turn and the target's radius. Exit: the packet pointer moves on.
.section .text.RunIceSpellCrystal, "ax", @progbits
.globl RunIceSpellCrystal
RunIceSpellCrystal:
    addiu $sp, $sp, -0x50
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x48($sp)
    sw $s1, 0x44($sp)
    sw $s0, 0x40($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x18($s0)
    lh $a0, 0x2($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    mult $a0, $v0
    mflo $v0
    sra $v1, $v0, 12
    ori $v0, $zero, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L801B0070
     nop
    ori $v1, $zero, 0x7FFF
.L801B0070:
    sw $v1, 0x38($sp)
    sw $v1, 0x34($sp)
    sw $v1, 0x30($sp)
    lh $v1, 0x2($s0)
    nop
    bgez $v1, .L801B0094
     sll $v0, $v1, 3
    j .L801B00A4
     addu $s1, $zero, $zero
.L801B0094:
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $s1, $v0, 2
.L801B00A4:
    addiu $a0, $s0, 0x8
    jal RotMatrixYXZ
     addiu $a1, $sp, 0x10
    addiu $a0, $sp, 0x10
    jal ScaleMatrix
     addiu $a1, $sp, 0x30
    lh $v0, 0x10($s0)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x24($sp)
    lh $v0, 0x12($s0)
    addiu $a1, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x14($s0)
    addu $a2, $a1, $zero
    jal CompMatrix
     sw $v0, 0x2C($sp)
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B100E)
    addiu $v0, $v0, %lo(D_801B100E)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice_spell_next_packet)
    lw $a3, %lo(ice_spell_next_packet)($a3)
    ori $a2, $zero, 0xC
    sh $s1, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(ice_spell_next_packet)
    sw $v0, %lo(ice_spell_next_packet)($at)
    bne $v1, $zero, .L801B0174
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B0174
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0174:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_brizad 801B018C RunIceSpell
# WHAT IT DOES: Runs the spell at one target.
# HOW: All of it happens in frame 0: the crystal starts in the middle of the target's body, and the battle is told of the hit.
# Entry: nothing; the running task holds the target. Exit: nothing.
.section .text.RunIceSpell, "ax", @progbits
.globl RunIceSpell
RunIceSpell:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0270
     addu $s1, $v0, $s2
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0260
     nop
    lui $a0, %hi(RunIceSpellCrystal)
    addiu $a0, $a0, %lo(RunIceSpellCrystal)
    jal StartEffectTask
     nop
    sll $s0, $v0, 5
    lh $a0, 0x4($s1)
    addu $s0, $s0, $s2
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
     addiu $a2, $s0, 0x10
    sh $zero, 0xC($s0)
    sh $zero, 0xA($s0)
    sh $zero, 0x8($s0)
    lh $a0, 0x4($s1)
    jal GetActorScaledRadius
     nop
    sh $v0, 0x18($s0)
    lh $a0, 0x4($s1)
    jal ShowTargetHit
     nop
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0260
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0260:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0270:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizad 801B028C StartIceSpellOnTargetUnused
# WHAT IT DOES: Starts the spell at one target.
# HOW: The task gets the target's number. Nothing here is known to call it; the next routine does the same and is the one in use.
# Entry: the target's number. Exit: nothing.
.section .text.StartIceSpellOnTargetUnused, "ax", @progbits
.globl StartIceSpellOnTargetUnused
StartIceSpellOnTargetUnused:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunIceSpell)
    addiu $a0, $a0, %lo(RunIceSpell)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizad 801B02D4 StartIceSpellOnTarget
# WHAT IT DOES: Starts the spell at one target, for the battle's round over the targets.
# HOW: The task gets the target's number.
# Entry: the target's number. Exit: nothing.
.section .text.StartIceSpellOnTarget, "ax", @progbits
.globl StartIceSpellOnTarget
StartIceSpellOnTarget:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(RunIceSpell)
    addiu $a0, $a0, %lo(RunIceSpell)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D78)
    addiu $at, $at, %lo(D_80162D78)
    addu $at, $at, $v0
    sh $s0, 0x0($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_brizad 801B037C StartIceSpell
# WHAT IT DOES: Starts the spell.
# HOW: Starts the task that gives out the packet buffers, has the battle start the spell at every target in turn, four frames apart, and plays its
#      sound from the targets' side of the picture. The battle calls it.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartIceSpell, "ax", @progbits
.globl StartIceSpell
StartIceSpell:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(IceSpellPacketBufferTask)
    addiu $a0, $a0, %lo(IceSpellPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartIceSpellOnTarget)
    addiu $a3, $a3, %lo(StartIceSpellOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lui $a0, %hi(actionTargets)
    lh $a0, %lo(actionTargets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x18
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
