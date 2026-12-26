# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mabaria 801B0020 DrawMBarrierShield
# WHAT IT DOES: Draws one shield.
# HOW: It grows from a quarter to four times its size over 16 frames, times the size in a global. From frame 8 on it fades to black. The fade in a
#      global takes part of its light from the start. It is turned as the target is. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and in step the turn. Exit: the packet pointer moves on.
.section .text.DrawMBarrierShield, "ax", @progbits
.globl DrawMBarrierShield
DrawMBarrierShield:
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
    lh $v1, 0x2($s0)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 10
    subu $v0, $v0, $v1
    bgez $v0, .L801B006C
     nop
    addiu $v0, $v0, 0xF
.L801B006C:
    sra $v0, $v0, 4
    lui $v1, %hi(mbarrier_shield_scale)
    lw $v1, %lo(mbarrier_shield_scale)($v1)
    addiu $v0, $v0, 0x400
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    sw $v0, 0x30($sp)
    lh $v1, 0x2($s0)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B00B0
     addiu $v0, $v1, -0x8
    j .L801B00B4
     addu $s1, $zero, $zero
.L801B00B0:
    sll $s1, $v0, 9
.L801B00B4:
    ori $v0, $zero, 0x1000
    lui $v1, %hi(mbarrier_shield_least_fade)
    lw $v1, %lo(mbarrier_shield_least_fade)($v1)
    subu $v0, $v0, $s1
    mult $v0, $v1
    addiu $a0, $s0, 0xC
    addiu $a1, $sp, 0x10
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     addu $s1, $s1, $v0
    lh $v0, 0x4($s0)
    nop
    sw $v0, 0x24($sp)
    lh $v0, 0x6($s0)
    addiu $a0, $sp, 0x10
    sw $v0, 0x28($sp)
    lh $v0, 0x8($s0)
    addiu $a1, $sp, 0x30
    jal ScaleMatrix
     sw $v0, 0x2C($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addiu $a1, $sp, 0x10
    jal CompMatrix
     addu $a2, $a1, $zero
    jal SetRotMatrix
     addiu $a0, $sp, 0x10
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $v0, %hi(D_801B0C9A)
    addiu $v0, $v0, %lo(D_801B0C9A)
    addiu $a0, $v0, -0xA
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mbarrier_packet_pointer)
    lw $a3, %lo(mbarrier_packet_pointer)($a3)
    ori $a2, $zero, 0xC
    sh $s1, 0x0($v0)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mbarrier_packet_pointer)
    sw $v0, %lo(mbarrier_packet_pointer)($at)
    bne $v1, $zero, .L801B01A8
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B01A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01A8:
    lw $ra, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_mabaria 801B01C0 RunMBarrier
# WHAT IT DOES: Starts the shields of one target and hands the spell to the target.
# HOW: A shield starts in each of the frames 0, 4 and 8. Frame 16 shows what the spell does and ends the task. Nothing happens while the battle is
#      paused.
# Entry: nothing; the running task holds the place, in step the turn and in valueC the target. Exit: nothing.
.section .text.RunMBarrier, "ax", @progbits
.globl RunMBarrier
RunMBarrier:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B0360
     addu $s0, $v0, $s1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L801B025C
     nop
    lui $a0, %hi(DrawMBarrierShield)
    addiu $a0, $a0, %lo(DrawMBarrierShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
.L801B025C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B02CC
     ori $v0, $zero, 0x8
    lui $a0, %hi(DrawMBarrierShield)
    addiu $a0, $a0, %lo(DrawMBarrierShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x8
.L801B02CC:
    bne $v1, $v0, .L801B032C
     nop
    lui $a0, %hi(DrawMBarrierShield)
    addiu $a0, $a0, %lo(DrawMBarrierShield)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s1
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lwl $v0, 0xF($s0)
    lwr $v0, 0xC($s0)
    lwl $v1, 0x13($s0)
    lwr $v1, 0x10($s0)
    swl $v0, 0xF($a2)
    swr $v0, 0xC($a2)
    swl $v1, 0x13($a2)
    swr $v1, 0x10($a2)
.L801B032C:
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x10
    bne $v1, $v0, .L801B0350
     nop
    lh $a0, 0x14($s0)
    jal ShowTargetHit
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0350:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0360:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mabaria 801B0378 StartMBarrierOnTarget
# WHAT IT DOES: Starts MBarrier on one target.
# HOW: The shields stand in front of the target, as far away as its body is wide, and are turned as it is.
# Entry: the target. Exit: nothing.
.section .text.StartMBarrierOnTarget, "ax", @progbits
.globl StartMBarrierOnTarget
StartMBarrierOnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(RunMBarrier)
    addiu $a0, $a0, %lo(RunMBarrier)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s1, $s1, $v0
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $s2
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rsin
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x4($s1)
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $s0
    lh $a0, 0x0($at)
    jal rcos
     nop
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    nop
    mult $v0, $v1
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    sh $v1, 0x8($s1)
    lui $at, %hi(D_80151A47)
    addiu $at, $at, %lo(D_80151A47)
    addu $at, $at, $s0
    lwl $v0, 0x0($at)
    lui $at, %hi(actor_stands)
    addiu $at, $at, %lo(actor_stands)
    addu $at, $at, $s0
    lwr $v0, 0x0($at)
    lui $at, %hi(D_80151A4B)
    addiu $at, $at, %lo(D_80151A4B)
    addu $at, $at, $s0
    lwl $v1, 0x0($at)
    lui $at, %hi(D_80151A48)
    addiu $at, $at, %lo(D_80151A48)
    addu $at, $at, $s0
    lwr $v1, 0x0($at)
    swl $v0, 0xF($s1)
    swr $v0, 0xC($s1)
    swl $v1, 0x13($s1)
    swr $v1, 0x10($s1)
    sh $s2, 0x14($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_mabaria 801B053C StartMBarrierOnTargets
# WHAT IT DOES: Begins MBarrier.
# HOW: Sets the shields' size to twice the model's and takes none of their light, starts the task that changes the packet buffer, starts the spell on
#      all targets at once and plays the sound.
# Entry: the targets as bits, the attacker. Exit: size and fade in globals.
.section .text.StartMBarrierOnTargets, "ax", @progbits
.globl StartMBarrierOnTargets
StartMBarrierOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MBarrierPacketBufferTask)
    addiu $a0, $a0, %lo(MBarrierPacketBufferTask)
    ori $v0, $zero, 0x2000
    sw $ra, 0x18($sp)
    lui $at, %hi(mbarrier_shield_scale)
    sw $v0, %lo(mbarrier_shield_scale)($at)
    lui $at, %hi(mbarrier_shield_least_fade)
    sw $zero, %lo(mbarrier_shield_least_fade)($at)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartMBarrierOnTarget)
    addiu $a3, $a3, %lo(StartMBarrierOnTarget)
    jal ForEachTarget
     addu $a2, $zero, $zero
    ori $a0, $zero, 0x20
    ori $a1, $zero, 0x40
    jal PlayEffectSound
     ori $a2, $zero, 0x43
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
