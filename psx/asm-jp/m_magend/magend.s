# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_magend 801B0080 DrawMagendPiece
# WHAT IT DOES: Draws one piece and moves it.
# HOW: It falls faster and faster. It ends on the ground, or when the effect is over. While the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
.section .text.DrawMagendPiece, "ax", @progbits
.globl DrawMagendPiece
DrawMagendPiece:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x200
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $a0, %hi(magend_piece_request)
    addiu $a0, $a0, %lo(magend_piece_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(magend_packet_pointer)
    lw $a3, %lo(magend_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(magend_packet_pointer)
    sw $v0, %lo(magend_packet_pointer)($at)
    bne $v1, $zero, .L801B0160
     nop
    lhu $v0, 0xE($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    addiu $v0, $v0, 0x3
    sh $v0, 0xE($s0)
    lhu $v0, 0x4($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x10($s0)
    lh $a0, 0x6($s0)
    addu $v0, $v0, $v1
    bgtz $a0, .L801B0148
     sh $v0, 0x8($s0)
    lui $v1, %hi(magend_piece_landed)
    lh $v1, %lo(magend_piece_landed)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0150
     nop
.L801B0148:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0150:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B0160:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_magend 801B0174 RunMagend
# WHAT IT DOES: Starts the pieces and hits the target.
# HOW: One piece starts in each of 56 frames, near the attacker's middle. Its step is a fixed one turned at random, upwards and to both sides. Then
#      the target is hit, all pieces are told to end, and the task ends. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the target and the attacker. Exit: the sign for the end in a global.
.section .text.RunMagend, "ax", @progbits
.globl RunMagend
RunMagend:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x50
    sw $s0, 0x40($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x4C($sp)
    sw $s2, 0x48($sp)
    sw $s1, 0x44($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B03D8
     addu $s2, $v0, $s0
    lh $v0, 0x2($s2)
    nop
    slti $v0, $v0, 0x38
    beq $v0, $zero, .L801B0398
     nop
    lui $a0, %hi(DrawMagendPiece)
    addiu $a0, $a0, %lo(DrawMagendPiece)
    jal StartEffectTask
     nop
    sll $s1, $v0, 5
    addu $s1, $s1, $s0
    addiu $a2, $s1, 0x4
    lh $a0, 0x1E($s2)
    lui $s0, 0x51EB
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
     ori $s0, $s0, 0x851F
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
    lhu $a1, 0x8($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x8($s1)
    mult $v0, $s0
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
    addiu $v0, $v0, 0x15E
    jal func_80042BE0
     sh $v0, 0x10($sp)
    mult $v0, $s0
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    sra $v1, $v0, 31
    sh $zero, 0x14($sp)
    mfhi $a2
    sra $a2, $a2, 5
    subu $a2, $a2, $v1
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xFA
    jal RotMatrixYXZ
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    sw $zero, 0x34($sp)
    sw $zero, 0x30($sp)
    jal SetRotMatrix
     sw $zero, 0x2C($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $a0, %hi(magend_piece_step)
    addiu $a0, $a0, %lo(magend_piece_step)
    addiu $a1, $s1, 0xC
    jal RotTransSV
     addiu $a2, $sp, 0x38
.L801B0398:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x38
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B03D8
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(magend_piece_landed)
    sh $v0, %lo(magend_piece_landed)($at)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B03D8:
    lw $ra, 0x4C($sp)
    lw $s2, 0x48($sp)
    lw $s1, 0x44($sp)
    lw $s0, 0x40($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop
