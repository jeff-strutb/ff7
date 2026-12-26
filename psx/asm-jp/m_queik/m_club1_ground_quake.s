# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queik 801B0074 DrawQuake1Ground
# WHAT IT DOES: Draws the block at the target.
# HOW: It grows for eight frames, stays for six and shrinks for eight. The hit comes in the frame in which it begins to shrink.
# Entry: nothing; the running task has the place, the radius in stepX, its step in stepY and the target in stepZ. Exit: the packet pointer moves
#        on.
.section .text.DrawQuake1Ground, "ax", @progbits
.globl DrawQuake1Ground
DrawQuake1Ground:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sh $zero, 0x12($sp)
    sh $zero, 0x14($sp)
    sll $v1, $v1, 5
    jal RotMatrix
     addu $s1, $v1, $v0
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x1B4E
    sw $v0, 0x34($sp)
    lh $v1, 0xC($s1)
    ori $a0, $a0, 0x81B5
    sll $v1, $v1, 12
    mult $v1, $a0
    addiu $a1, $sp, 0x38
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 6
    subu $v0, $v0, $v1
    sw $v0, 0x40($sp)
    sw $v0, 0x3C($sp)
    jal ScaleMatrix
     sw $v0, 0x38($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, 0x1F80
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(quake1_packet_pointer)
    lw $a3, %lo(quake1_packet_pointer)($a3)
    lui $v0, %hi(quake1_block_model)
    addiu $v0, $v0, %lo(quake1_block_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $zero, %lo(D_1F800004)($at)
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $zero, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(quake1_packet_pointer)
    sw $v0, %lo(quake1_packet_pointer)($at)
    slti $v1, $v1, 0x16
    bne $v1, $zero, .L801B01B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01B0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0234
     ori $v0, $zero, 0xE
    lh $v1, 0x2($s1)
    nop
    bne $v1, $v0, .L801B01EC
     slti $v0, $v1, 0x8
    lh $a0, 0x10($s1)
    jal ShowTargetHit
     nop
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
.L801B01EC:
    beq $v0, $zero, .L801B0204
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    j .L801B0220
     addu $v0, $v0, $v1
.L801B0204:
    slti $v0, $v1, 0xE
    bne $v0, $zero, .L801B0224
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0xE($s1)
    nop
    subu $v0, $v0, $v1
.L801B0220:
    sh $v0, 0xC($s1)
.L801B0224:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0234:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_queik 801B024C StartQuake1OnTarget
# WHAT IT DOES: Puts the block on the ground under the target.
# HOW: It gets 224 wider than the target's body, but at most 1900, in eight equal steps.
# Entry: the target's number. Exit: nothing.
.section .text.StartQuake1OnTarget, "ax", @progbits
.globl StartQuake1OnTarget
StartQuake1OnTarget:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $a0, %hi(DrawQuake1Ground)
    addiu $a0, $a0, %lo(DrawQuake1Ground)
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    addu $a0, $s2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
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
    sh $zero, 0x6($s1)
    sh $zero, 0xC($s1)
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0xE0
    sh $v0, 0xE($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B02F4
     ori $v0, $zero, 0x76C
    sh $v0, 0xE($s1)
.L801B02F4:
    lh $v0, 0xE($s1)
    nop
    bgez $v0, .L801B0308
     nop
    addiu $v0, $v0, 0x7
.L801B0308:
    sra $v0, $v0, 3
    sh $v0, 0xE($s1)
    sh $s2, 0x10($s1)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
