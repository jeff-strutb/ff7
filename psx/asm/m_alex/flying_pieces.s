# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_alex 801B3924 RunAlexanderFallingPiece
# WHAT IT DOES: Draws and moves one piece that falls from the summon.
# HOW: Solid for ten frames, then it fades out in five as a half clear model. It loses a sixteenth of its speed in each frame, falls faster
#      by 50 and tumbles. It ends when it reaches the ground.
# Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
.section .text.RunAlexanderFallingPiece, "ax", @progbits
.globl RunAlexanderFallingPiece
RunAlexanderFallingPiece:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B3978
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801EDFA8)
    sw $v0, %lo(D_801EDFA8)($at)
    lui $at, %hi(D_801EDFAE)
    sh $zero, %lo(D_801EDFAE)($at)
    j .L801B39B8
     nop
.L801B3978:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0x5
    beq $v0, $zero, .L801B3B14
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801EDFA8)
    sw $v0, %lo(D_801EDFA8)($at)
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EDFAE)
    sh $v0, %lo(D_801EDFAE)($at)
.L801B39B8:
    lbu $v0, 0x14($s1)
    lui $a0, %hi(falling_piece_work)
    lw $a0, %lo(falling_piece_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s1)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrix
     sh $v0, 0x4($a0)
    lui $v0, %hi(falling_piece_work)
    lw $v0, %lo(falling_piece_work)($v0)
    lh $v1, 0x4($s1)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s1)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s1)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s1)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(falling_piece_work)
    lw $a1, %lo(falling_piece_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(falling_piece_work)
    lw $a0, %lo(falling_piece_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(falling_piece_work)
    lw $a0, %lo(falling_piece_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lh $v0, 0x0($s1)
    addu $a2, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(falling_piece_models)
    addiu $at, $at, %lo(falling_piece_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $s0, %hi(falling_piece_request)
    addiu $s0, $s0, %lo(falling_piece_request)
    jal SetFarColor
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3B94
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $a1, 0xE($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lhu $v0, 0x6($s1)
    addu $v1, $v1, $a0
    sh $v1, 0x4($s1)
    addu $v0, $v0, $a1
    sh $v0, 0x6($s1)
    sll $v0, $v0, 16
    blez $v0, .L801B3B20
     nop
.L801B3B14:
    addiu $v0, $zero, -0x1
    j .L801B3B94
     sh $v0, 0x0($s1)
.L801B3B20:
    lhu $v0, 0x8($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    sra $v0, $v0, 4
    sh $v0, 0xC($s1)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lh $v1, 0x10($s1)
    addiu $v0, $v0, 0x32
    sh $v0, 0xE($s1)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lbu $v1, 0x14($s1)
    sra $v0, $v0, 4
    sh $v0, 0x10($s1)
    lbu $v0, 0x15($s1)
    addiu $v1, $v1, 0x8
    sb $v1, 0x14($s1)
    lbu $v1, 0x16($s1)
    addiu $v0, $v0, 0x10
    sb $v0, 0x15($s1)
    addiu $v1, $v1, 0x20
    sb $v1, 0x16($s1)
.L801B3B94:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_alex 801B3BAC StartAlexanderFallingPieces
# WHAT IT DOES: Lets pieces fall from the summon for 50 frames.
# HOW: Three in each frame, on an oval round the summon and 3000 to 7000 above its feet; they fly outwards at random speeds.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartAlexanderFallingPieces, "ax", @progbits
.globl StartAlexanderFallingPieces
StartAlexanderFallingPieces:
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
    bne $a0, $zero, .L801B3DF0
     addu $s4, $v0, $v1
    addu $s3, $zero, $zero
.L801B3BF0:
    lui $a0, %hi(RunAlexanderFallingPiece)
    addiu $a0, $a0, %lo(RunAlexanderFallingPiece)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s2, $v0, $v1
    lui $v1, 0x5555
    ori $v1, $v1, 0x5556
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    subu $v0, $v0, $v1
    jal func_80042DA8
     sh $v0, 0x0($s2)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    addu $s1, $v0, $zero
    mult $s1, $v1
    sra $v1, $s1, 31
    mfhi $v0
    addu $v0, $v0, $s1
    sra $v0, $v0, 11
    subu $v0, $v0, $v1
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 9
    subu $s1, $s1, $v1
    addiu $s1, $s1, -0x300
    jal rcos
     addu $a0, $s1, $zero
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    srl $v1, $v1, 9
    jal func_80042DA8
     sh $v1, 0x4($s2)
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    addu $a0, $s1, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 8
    subu $a1, $a1, $v1
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 5
    lui $a1, %hi(D_80153D22)
    lhu $a1, %lo(D_80153D22)($a1)
    subu $v0, $v0, $v1
    addiu $a1, $a1, -0x1B58
    addu $v0, $v0, $a1
    jal rsin
     sh $v0, 0x6($s2)
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    sra $v1, $v1, 12
    addiu $v1, $v1, -0x1F4
    jal func_80042DA8
     sh $v1, 0x8($s2)
    lui $v1, 0xEA0E
    ori $v1, $v1, 0xA0EB
    addu $s0, $v0, $zero
    mult $s0, $v1
    addu $a0, $s1, $zero
    sra $v0, $s0, 31
    mfhi $v1
    addu $v1, $v1, $s0
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $s0, $s0, $v0
    jal rcos
     addiu $s0, $s0, 0x50
    mult $s0, $v0
    addu $a0, $s1, $zero
    sh $zero, 0xE($s2)
    mflo $v0
    sra $v0, $v0, 12
    jal rsin
     sh $v0, 0xC($s2)
    mult $s0, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x10($s2)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3DA8
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xFF
.L801B3DA8:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x50
    sh $v0, 0x18($s2)
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L801B3BF0
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x32
    bne $v0, $zero, .L801B3DF0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B3DF0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_alex 801B5850 RunAlexanderBlastPiece
# WHAT IT DOES: Draws and moves one piece the blast throws up.
# HOW: Solid for eight frames, then it fades out in six as a half clear model. It goes straight up by 30 and by a push that
#      loses three sixteenths in each frame, and it tumbles.
# Entry: nothing; the running task is the piece. Exit: the packet pointer moves on.
.section .text.RunAlexanderBlastPiece, "ax", @progbits
.globl RunAlexanderBlastPiece
RunAlexanderBlastPiece:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    beq $v0, $zero, .L801B58A4
     ori $v0, $zero, 0x80
    lui $at, %hi(D_801EE148)
    sw $v0, %lo(D_801EE148)($at)
    lui $at, %hi(D_801EE14E)
    sh $zero, %lo(D_801EE14E)($at)
    j .L801B58F4
     nop
.L801B58A4:
    addiu $v1, $v1, -0x8
    slti $v0, $v1, 0x6
    beq $v0, $zero, .L801B58E8
     lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    sll $v1, $v1, 12
    mult $v1, $v0
    ori $v0, $zero, 0x88
    sra $v1, $v1, 31
    lui $at, %hi(D_801EE148)
    sw $v0, %lo(D_801EE148)($at)
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801EE14E)
    sh $v0, %lo(D_801EE14E)($at)
    j .L801B58F4
     nop
.L801B58E8:
    addiu $v0, $zero, -0x1
    j .L801B5A78
     sh $v0, 0x0($s1)
.L801B58F4:
    lbu $v0, 0x14($s1)
    lui $a0, %hi(blast_piece_work)
    lw $a0, %lo(blast_piece_work)($a0)
    sll $v0, $v0, 4
    sh $v0, 0x0($a0)
    lbu $v0, 0x15($s1)
    nop
    sll $v0, $v0, 4
    sh $v0, 0x2($a0)
    lbu $v0, 0x16($s1)
    addiu $a1, $a0, 0x18
    sll $v0, $v0, 4
    jal RotMatrix
     sh $v0, 0x4($a0)
    lui $v0, %hi(blast_piece_work)
    lw $v0, %lo(blast_piece_work)($v0)
    lh $v1, 0x4($s1)
    nop
    sw $v1, 0x2C($v0)
    lh $v1, 0x6($s1)
    nop
    sw $v1, 0x30($v0)
    lh $v1, 0x8($s1)
    addiu $a0, $v0, 0x18
    sw $v1, 0x34($v0)
    lh $v1, 0x18($s1)
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a1, %hi(blast_piece_work)
    lw $a1, %lo(blast_piece_work)($a1)
    lui $a0, %hi(summon_view)
    addiu $a0, $a0, %lo(summon_view)
    addiu $a1, $a1, 0x18
    jal CompMatrix
     addu $a2, $a1, $zero
    lui $a0, %hi(blast_piece_work)
    lw $a0, %lo(blast_piece_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(blast_piece_work)
    lw $a0, %lo(blast_piece_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    lh $v0, 0x0($s1)
    addu $a2, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(blast_piece_models)
    addiu $at, $at, %lo(blast_piece_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $s0, %hi(blast_piece_request)
    addiu $s0, $s0, %lo(blast_piece_request)
    jal SetFarColor
     sw $v0, 0x0($s0)
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B5A78
     nop
    lhu $v0, 0x2($s1)
    lhu $v1, 0x6($s1)
    lh $a0, 0x1A($s1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    lhu $v0, 0x1A($s1)
    addiu $v1, $v1, -0x1E
    addu $v1, $v1, $v0
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $v1, 0x6($s1)
    lbu $v1, 0x14($s1)
    sra $v0, $v0, 4
    sh $v0, 0x1A($s1)
    lbu $v0, 0x15($s1)
    addiu $v1, $v1, 0x4
    sb $v1, 0x14($s1)
    lbu $v1, 0x16($s1)
    addiu $v0, $v0, 0x8
    sb $v0, 0x15($s1)
    addiu $v1, $v1, 0x15
    sb $v1, 0x16($s1)
.L801B5A78:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
