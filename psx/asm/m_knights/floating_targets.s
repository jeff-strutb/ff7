# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801B4694 MoveKnightsTarget
# WHAT IT DOES: Moves one target through the summon: down with the ground, falling, floating, and back to its place.
# HOW: For 39 frames it stands on the crater's wall and this task draws the shadow. For thirty frames it falls faster and faster.
#      Then it floats up and down by 50, with its middle where its feet stood. An actor that shares its place with another takes the
#      other's swing and height, so both move as one. For the last 75 frames it is out of sight.
# Entry: nothing; the running task holds the actor. Exit: the actor's place and flags; both are put back at the end.
.section .text.MoveKnightsTarget, "ax", @progbits
.globl MoveKnightsTarget
MoveKnightsTarget:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $a0, 0x0($s1)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    nop
    bne $a0, $zero, .L801B4AE8
     addu $s0, $v0, $v1
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B4794
     nop
    lwl $v0, 0x16B($s0)
    lwr $v0, 0x168($s0)
    lwl $v1, 0x16F($s0)
    lwr $v1, 0x16C($s0)
    swl $v0, 0x7($s1)
    swr $v0, 0x4($s1)
    swl $v1, 0xB($s1)
    swr $v1, 0x8($s1)
    lbu $v0, 0x25($s0)
    nop
    sh $v0, 0x1C($s1)
    lbu $v0, 0x25($s0)
    nop
    ori $v0, $v0, 0x10
    sb $v0, 0x25($s0)
    lbu $v0, 0x2B($s0)
    lui $a1, %hi(target_work)
    lw $a1, %lo(target_work)($a1)
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x174
    jal ViewMatrixToWorldPos
     addu $a0, $s0, $a0
    lui $v1, %hi(target_work)
    lw $v1, %lo(target_work)($v1)
    lhu $v0, 0x6($s1)
    lhu $v1, 0x2($v1)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
.L801B4794:
    lui $v0, %hi(knights_sharing_targets)
    lh $v0, %lo(knights_sharing_targets)($v0)
    lh $v1, 0x0($s1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L801B47C4
     nop
    lh $v1, 0xC($s1)
    lh $s2, 0x10($s1)
    j .L801B47F8
     nop
.L801B47C4:
    lui $at, %hi(knights_shared_with)
    addiu $at, $at, %lo(knights_shared_with)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(knights_target_tasks)
    addiu $at, $at, %lo(knights_target_tasks)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    lh $v1, 0xC($v0)
    lh $s2, 0x10($v0)
.L801B47F8:
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x27
    beq $v0, $zero, .L801B49D0
     nop
    lh $v0, 0x168($s0)
    lui $v1, %hi(D_801EC348)
    lw $v1, %lo(D_801EC348)($v1)
    nop
    subu $v0, $v0, $v1
    mult $v0, $v0
    lh $v0, 0x16C($s0)
    lui $v1, %hi(D_801EC350)
    lw $v1, %lo(D_801EC350)($v1)
    mflo $a1
    subu $v0, $v0, $v1
    mult $v0, $v0
    mflo $a0
    jal SquareRoot0
     addu $a0, $a1, $a0
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    jal GetKnightsCraterDepth
     subu $a0, $a0, $v0
    lhu $v1, 0x6($s1)
    nop
    addu $v1, $v1, $v0
    sh $v1, 0x16A($s0)
    lhu $v0, 0x1C($s1)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L801B4AD8
     nop
    lui $a0, %hi(target_work)
    lw $a0, %lo(target_work)($a0)
    nop
    addiu $a1, $a0, 0x18
    sh $zero, 0x4($a0)
    sh $zero, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x0($a0)
    lh $v1, 0xC($s0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B48DC
     nop
    lh $v0, 0x6($s1)
    lui $v1, %hi(target_work)
    lw $v1, %lo(target_work)($v1)
    subu $v0, $zero, $v0
    sw $v0, 0x30($v1)
    sw $v0, 0x2C($v1)
    j .L801B4914
     sw $zero, 0x34($v1)
.L801B48DC:
    lui $a0, %hi(target_work)
    lw $a0, %lo(target_work)($a0)
    lh $v0, 0x19C($s0)
    nop
    sw $v0, 0x2C($a0)
    lh $v0, 0x6($s1)
    nop
    subu $v0, $zero, $v0
    sw $v0, 0x30($a0)
    lh $v0, 0x1A0($s0)
    lh $v1, 0xC($s0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x34($a0)
.L801B4914:
    lui $v0, %hi(target_work)
    lw $v0, %lo(target_work)($v0)
    lhu $v1, 0x8($s0)
    addiu $a0, $v0, 0x18
    sw $v1, 0x8($v0)
    sw $zero, 0xC($v0)
    lhu $v1, 0xA($s0)
    addiu $a1, $v0, 0x8
    jal ScaleMatrix
     sw $v1, 0x10($v0)
    lui $a1, %hi(target_work)
    lw $a1, %lo(target_work)($a1)
    addiu $a0, $s0, 0x140
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(target_work)
    lw $a0, %lo(target_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(target_work)
    lw $a0, %lo(target_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
    lui $a0, %hi(target_shadow_request)
    addiu $a0, $a0, %lo(target_shadow_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x406C
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal ChangeTexturePage
     addiu $a0, $a0, 0x406C
    j .L801B4AD8
     nop
.L801B49D0:
    addiu $a0, $a0, -0x27
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B4A2C
     nop
    bne $a0, $zero, .L801B49EC
     nop
    sh $zero, 0xE($s1)
.L801B49EC:
    lhu $v0, 0x16A($s0)
    lhu $v1, 0xE($s1)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x16A($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x61A9
    bne $v0, $zero, .L801B4A18
     ori $v0, $zero, 0x61A8
    sh $v0, 0x16A($s0)
.L801B4A18:
    lhu $v0, 0xE($s1)
    nop
    addiu $v0, $v0, 0x32
    j .L801B4AD8
     sh $v0, 0xE($s1)
.L801B4A2C:
    addiu $a0, $a0, -0x1E
    slti $v0, $a0, 0x3BB
    beq $v0, $zero, .L801B4A6C
     nop
    sll $a0, $a0, 7
    jal rsin
     addu $a0, $v1, $a0
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 3
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    sra $v1, $v1, 12
    addu $v1, $s2, $v1
    j .L801B4AD8
     sh $v1, 0x16A($s0)
.L801B4A6C:
    addiu $a0, $a0, -0x3BB
    slti $v0, $a0, 0x4B
    bne $v0, $zero, .L801B4AC0
     nop
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x16B($s0)
    swr $v0, 0x168($s0)
    swl $v1, 0x16F($s0)
    swr $v1, 0x16C($s0)
    lbu $v1, 0x25($s0)
    lbu $v0, 0x1C($s1)
    andi $v1, $v1, 0xEB
    andi $v0, $v0, 0x14
    or $v1, $v1, $v0
    addiu $v0, $zero, -0x1
    sb $v1, 0x25($s0)
    j .L801B4AE8
     sh $v0, 0x0($s1)
.L801B4AC0:
    bne $a0, $zero, .L801B4AD8
     nop
    lbu $v0, 0x25($s0)
    sh $s2, 0x16A($s0)
    ori $v0, $v0, 0x4
    sb $v0, 0x25($s0)
.L801B4AD8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4AE8:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_knights 801B4B04 StartKnightsTargetTask
# WHAT IT DOES: Makes one target sink and float.
# HOW: Takes a free task, gives it the actor and a random place in the swing, and notes the task for the actor.
# Entry: the actor. Exit: nothing.
.section .text.StartKnightsTargetTask, "ax", @progbits
.globl StartKnightsTargetTask
StartKnightsTargetTask:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    lui $a0, %hi(MoveKnightsTarget)
    addiu $a0, $a0, %lo(MoveKnightsTarget)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    jal func_80042DA8
     sh $s1, 0x0($s0)
    andi $v0, $v0, 0xFFF
    sll $s1, $s1, 2
    sh $v0, 0xC($s0)
    lui $at, %hi(knights_target_tasks)
    addiu $at, $at, %lo(knights_target_tasks)
    addu $at, $at, $s1
    sw $s0, 0x0($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
