# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B4200 RunAlexanderSpark
# WHAT IT DOES: Runs one puff of a jet.
# HOW: The whole animation is run through in ten frames. All three steps lose an eighth in each frame.
# Entry: the particle. Exit: the packet pointer moves on.
.section .text.RunAlexanderSpark, "ax", @progbits
.globl RunAlexanderSpark
RunAlexanderSpark:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    sw $ra, 0x14($sp)
    lh $a1, 0x14($s0)
    jal SetAlexanderSpriteMatrix
     addu $a2, $zero, $zero
    lh $v1, 0x2($s0)
    lui $v0, %hi(D_801DEA40)
    lbu $v0, %lo(D_801DEA40)($v0)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    mult $v1, $v0
    lui $t0, %hi(D_801EDFD0)
    addiu $t0, $t0, %lo(D_801EDFD0)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    ori $v0, $v0, 0x8000
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B4334
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xA
    bne $v0, $zero, .L801B42C8
     addiu $v0, $zero, -0x1
    j .L801B4334
     sh $v0, 0x0($s0)
.L801B42C8:
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0xC($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    lh $v1, 0xE($s0)
    sra $v0, $v0, 3
    sh $v0, 0xC($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lh $v1, 0x10($s0)
    sra $v0, $v0, 3
    sh $v0, 0xE($s0)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0x10($s0)
.L801B4334:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_alex 801B4348 StartAlexanderSparks
# WHAT IT DOES: Sends out the three jets for five frames.
# HOW: Each jet keeps its angle and speed for two to four frames and then takes new random ones. In each frame it sends a puff
#      from 300 away from the common point, in the jet's own way.
# Entry: nothing; the running task counts the frames. Exit: nothing, though it is
#        declared with a result.
.section .text.StartAlexanderSparks, "ax", @progbits
.globl StartAlexanderSparks
StartAlexanderSparks:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B45F0
     addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801B43B8
     addu $s1, $zero, $zero
    ori $s1, $zero, 0x2
    lui $v0, %hi(D_801F05FC)
    addiu $v0, $v0, %lo(D_801F05FC)
.L801B43A4:
    sh $zero, 0x0($v0)
    addiu $s1, $s1, -0x1
    bgez $s1, .L801B43A4
     addiu $v0, $v0, -0x2
    addu $s1, $zero, $zero
.L801B43B8:
    lui $s4, %hi(puff_jet_origin)
    addiu $s4, $s4, %lo(puff_jet_origin)
.L801B43C0:
    lui $v0, %hi(puff_jet_frames)
    addiu $v0, $v0, %lo(puff_jet_frames)
    sll $s2, $s1, 1
    addu $s0, $s2, $v0
    lhu $v0, 0x0($s0)
    addiu $v1, $zero, -0x1
    addiu $v0, $v0, -0x1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B44B8
     nop
    jal func_80042DA8
     nop
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 8
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 9
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x100
    lui $at, %hi(puff_jet_angles)
    addiu $at, $at, %lo(puff_jet_angles)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x2
    jal func_80042DA8
     sh $v0, 0x0($s0)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 5
    subu $v1, $v1, $a0
    sll $a0, $v1, 2
    addu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    lui $at, %hi(puff_jet_speeds)
    addiu $at, $at, %lo(puff_jet_speeds)
    addu $at, $at, $s2
    sh $v0, 0x0($at)
.L801B44B8:
    lui $a0, %hi(puff_jet_work)
    lw $a0, %lo(puff_jet_work)($a0)
    addiu $v0, $zero, -0x120
    sh $zero, 0x0($a0)
    lui $at, %hi(puff_jet_angles)
    addiu $at, $at, %lo(puff_jet_angles)
    addu $at, $at, $s2
    lhu $v1, 0x0($at)
    addiu $a1, $a0, 0x8
    sh $v0, 0x4($a0)
    jal RotMatrixYXZ
     sh $v1, 0x2($a0)
    lui $a0, %hi(RunAlexanderSpark)
    addiu $a0, $a0, %lo(RunAlexanderSpark)
    jal StartAlexanderParticle
     nop
    addiu $v1, $zero, -0x12C
    lui $a1, %hi(puff_jet_work)
    lw $a1, %lo(puff_jet_work)($a1)
    addu $s0, $v0, $zero
    addiu $a0, $a1, 0x8
    addu $a2, $a1, $zero
    sh $v1, 0x0($a1)
    sh $zero, 0x2($a1)
    jal ApplyMatrixSV
     sh $zero, 0x4($a1)
    lui $a1, %hi(puff_jet_work)
    lw $a1, %lo(puff_jet_work)($a1)
    lhu $v1, 0x0($s4)
    lhu $v0, 0x0($a1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($a1)
    lhu $v1, 0x2($s4)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lhu $v0, 0x4($a1)
    lhu $v1, 0x4($s4)
    addiu $a2, $s0, 0xC
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lui $at, %hi(puff_jet_speeds)
    addiu $at, $at, %lo(puff_jet_speeds)
    addu $at, $at, $s2
    lhu $v0, 0x0($at)
    addiu $a0, $a1, 0x8
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    subu $v0, $zero, $v0
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B45A4
     addiu $s1, $s1, 0x1
    addiu $v0, $v1, 0x7FF
.L801B45A4:
    sra $v0, $v0, 11
    sll $v0, $v0, 11
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x1000
    sh $v0, 0x14($s0)
    slti $v0, $s1, 0x3
    bne $v0, $zero, .L801B43C0
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B45F0
     nop
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B45F0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
