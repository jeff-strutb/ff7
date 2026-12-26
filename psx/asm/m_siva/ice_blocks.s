# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B3644 PrepareShivaIcePieces
# WHAT IT DOES: Makes the list of pieces a block of ice will burst into.
# HOW: One for each triangle: its middle is the piece's place, it flies off the way the triangle faces, and it is given a turn at random.
# Entry: the block's mesh, the first free place in the list. Exit: the place behind the block's last piece.
.section .text.PrepareShivaIcePieces, "ax", @progbits
.globl PrepareShivaIcePieces
PrepareShivaIcePieces:
    addiu $sp, $sp, -0x38
    sw $s5, 0x2C($sp)
    addu $s5, $a1, $zero
    sw $s3, 0x24($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s4, 0x28($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0x0($a0)
    addiu $s2, $a0, 0x4
    addu $s1, $s2, $v0
    lh $s6, 0x0($s1)
    nop
    blez $s6, .L801B3908
     addiu $s1, $s1, 0x4
    lui $s4, 0x5555
    ori $s4, $s4, 0x5556
    sll $s0, $s5, 5
.L801B3698:
    lh $a2, 0x0($s1)
    lh $a1, 0x2($s1)
    lh $a3, 0x4($s1)
    addu $a2, $s2, $a2
    addu $a1, $s2, $a1
    addu $a3, $s2, $a3
    lh $v1, 0x0($a2)
    lh $v0, 0x0($a1)
    lh $a0, 0x0($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(shiva_ice_pieces)
    addu $at, $at, $s0
    sh $v0, %lo(shiva_ice_pieces)($at)
    lh $v1, 0x2($a2)
    lh $v0, 0x2($a1)
    lh $a0, 0x2($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F92BA)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92BA)($at)
    lh $v1, 0x4($a2)
    lh $v0, 0x4($a1)
    lh $a0, 0x4($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F92BC)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92BC)($at)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a2)
    lui $a0, %hi(shiva_ice_side_work)
    lw $a0, %lo(shiva_ice_side_work)($a0)
    subu $v0, $v0, $v1
    sw $v0, 0x0($a0)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x4($a0)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x8($a0)
    lh $v0, 0x0($a3)
    lh $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($a0)
    lh $v0, 0x2($a3)
    lh $v1, 0x2($a1)
    addiu $a2, $a0, 0x20
    subu $v0, $v0, $v1
    sw $v0, 0x14($a0)
    lh $v0, 0x4($a3)
    lh $v1, 0x4($a1)
    addiu $a1, $a0, 0x10
    subu $v0, $v0, $v1
    jal OuterProduct0
     sw $v0, 0x18($a0)
    lui $a0, %hi(shiva_ice_side_work)
    lw $a0, %lo(shiva_ice_side_work)($a0)
    nop
    lw $v1, 0x20($a0)
    nop
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 7
    lui $at, %hi(D_801F92C0)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C0)($at)
    lw $v1, 0x24($a0)
    nop
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 7
    lui $at, %hi(D_801F92C2)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C2)($at)
    lw $v1, 0x28($a0)
    nop
    subu $v1, $zero, $v1
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    srl $v0, $v0, 7
    lui $at, %hi(D_801F92C4)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C4)($at)
    lui $v0, %hi(shiva_ice_pieces)
    addiu $v0, $v0, %lo(shiva_ice_pieces)
    addu $v0, $s0, $v0
    sh $zero, 0x14($v0)
    sh $zero, 0x12($v0)
    lui $at, %hi(D_801F92C8)
    addu $at, $at, $s0
    sh $zero, %lo(D_801F92C8)($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3874
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B3874:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801F92D0)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92D0)($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B38A8
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B38A8:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801F92D2)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92D2)($at)
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B38D8
     addiu $s5, $s5, 0x1
    addiu $v0, $v1, 0xFF
.L801B38D8:
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    lui $at, %hi(D_801F92D4)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92D4)($at)
    addiu $s0, $s0, 0x20
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801B3698
     addiu $s1, $s1, 0x14
.L801B3908:
    addu $v0, $s5, $zero
    lw $ra, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_siva 801B3938 MoveShivaIcePieces
# WHAT IT DOES: Moves the pieces of one block of ice and makes their matrices.
# HOW: Their steps lose an eighth in each frame. All pieces of a block have the same turn; the one each was given is not used.
# Entry: the block's mesh, its first piece, a matrix with the turn, the matrix of the block's space. Exit: the pieces' matrices.
.section .text.MoveShivaIcePieces, "ax", @progbits
.globl MoveShivaIcePieces
MoveShivaIcePieces:
    addiu $sp, $sp, -0x38
    sw $s7, 0x2C($sp)
    addu $s7, $a1, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a2, $zero
    sw $ra, 0x34($sp)
    sw $fp, 0x30($sp)
    sw $s6, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v0, 0x0($a0)
    nop
    addu $a0, $a0, $v0
    lh $s6, 0x4($a0)
    addu $s4, $s7, $zero
    addu $v0, $s4, $s6
    slt $v0, $s4, $v0
    beq $v0, $zero, .L801B3ADC
     addu $fp, $a3, $zero
    sll $v0, $s4, 5
    lui $v1, %hi(D_801F92BC)
    addiu $v1, $v1, %lo(D_801F92BC)
    addu $s3, $v0, $v1
    addiu $a0, $v1, -0x2
    addu $s2, $v0, $a0
    addiu $v1, $v1, -0x4
    addu $s1, $v0, $v1
    addu $s0, $v0, $zero
.L801B39B4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3A8C
     addiu $s4, $s4, 0x1
    lhu $v0, 0x0($s1)
    lui $at, %hi(D_801F92C0)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F92C0)($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s1)
    lhu $v0, 0x0($s2)
    lui $at, %hi(D_801F92C2)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F92C2)($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    lhu $v0, 0x0($s3)
    lui $at, %hi(D_801F92C4)
    addu $at, $at, $s0
    lhu $v1, %lo(D_801F92C4)($at)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x0($s3)
    lui $at, %hi(D_801F92C0)
    addu $at, $at, $s0
    lh $v1, %lo(D_801F92C0)($at)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F92C2)
    addu $at, $at, $s0
    lh $v1, %lo(D_801F92C2)($at)
    sra $v0, $v0, 3
    lui $at, %hi(D_801F92C0)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C0)($at)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801F92C4)
    addu $at, $at, $s0
    lh $v1, %lo(D_801F92C4)($at)
    sra $v0, $v0, 3
    lui $at, %hi(D_801F92C2)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C2)($at)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    lui $at, %hi(D_801F92C4)
    addu $at, $at, $s0
    sh $v0, %lo(D_801F92C4)($at)
.L801B3A8C:
    lh $v0, 0x0($s1)
    addiu $s1, $s1, 0x20
    lui $a2, %hi(shiva_ice_piece_matrices)
    addiu $a2, $a2, %lo(shiva_ice_piece_matrices)
    addu $a2, $s0, $a2
    addiu $s0, $s0, 0x20
    addu $a0, $fp, $zero
    addu $a1, $s5, $zero
    sw $v0, 0x14($s5)
    lh $v0, 0x0($s2)
    addiu $s2, $s2, 0x20
    sw $v0, 0x18($s5)
    lh $v0, 0x0($s3)
    addiu $s3, $s3, 0x20
    jal CompMatrix
     sw $v0, 0x1C($s5)
    addu $v0, $s7, $s6
    slt $v0, $s4, $v0
    bne $v0, $zero, .L801B39B4
     nop
.L801B3ADC:
    lw $ra, 0x34($sp)
    lw $fp, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_siva 801B3B10 DrawShivaIceBlockTask
# WHAT IT DOES: Draws one block of ice: it grows, stands, bursts and fades.
# HOW: Five frames to its full size, whole up to frame 24, and in pieces for the 30 frames after that.
# Entry: the running task: in state which block it is, the turn and its growth, the matrix, the first piece. Exit: nothing.
.section .text.DrawShivaIceBlockTask, "ax", @progbits
.globl DrawShivaIceBlockTask
DrawShivaIceBlockTask:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x0($s0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(shiva_ice_meshes)
    addu $at, $at, $v0
    lw $v0, %lo(shiva_ice_meshes)($at)
    lui $s3, %hi(shiva_ice_request)
    addiu $s3, $s3, %lo(shiva_ice_request)
    sw $v0, 0x0($s3)
    lh $a0, 0x2($s0)
    lui $s2, %hi(shiva_ice_meshes)
    addiu $s2, $s2, %lo(shiva_ice_meshes)
    slti $v0, $a0, 0x19
    beq $v0, $zero, .L801B3C5C
     slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B3BBC
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $a0, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $s1, $v0, $v1
    sll $v0, $s1, 3
    addu $v0, $v0, $s1
    sll $v0, $v0, 9
    lui $v1, %hi(shiva_ice_block_work)
    lw $v1, %lo(shiva_ice_block_work)($v1)
    j .L801B3BC8
     sra $v0, $v0, 12
.L801B3BBC:
    lui $v1, %hi(shiva_ice_block_work)
    lw $v1, %lo(shiva_ice_block_work)($v1)
    ori $v0, $zero, 0x1200
.L801B3BC8:
    sw $v0, 0x10($v1)
    sw $v0, 0xC($v1)
    sw $v0, 0x8($v1)
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    lui $a2, %hi(shiva_ice_block_work)
    lw $a2, %lo(shiva_ice_block_work)($a2)
    lw $a1, 0x14($s0)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $a1, %hi(shiva_ice_block_work)
    lw $a1, %lo(shiva_ice_block_work)($a1)
    nop
    addiu $a0, $a1, 0x18
    jal ScaleMatrix
     addiu $a1, $a1, 0x8
    lui $a0, %hi(shiva_ice_block_work)
    lw $a0, %lo(shiva_ice_block_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shiva_ice_block_work)
    lw $a0, %lo(shiva_ice_block_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shiva_ice_request)
    addiu $a0, $a0, %lo(shiva_ice_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawShivaIceMesh
     addiu $a1, $a1, 0x70
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B3DBC
     nop
.L801B3C5C:
    addiu $a0, $a0, -0x19
    slti $v0, $a0, 0x1E
    beq $v0, $zero, .L801B3DB0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $a0, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    bne $a0, $zero, .L801B3CB4
     subu $s1, $v0, $v1
    lui $a1, %hi(shiva_ice_block_work)
    lw $a1, %lo(shiva_ice_block_work)($a1)
    ori $v0, $zero, 0x1200
    sw $v0, 0x10($a1)
    sw $v0, 0xC($a1)
    sw $v0, 0x8($a1)
    lw $a0, 0x14($s0)
    jal ScaleMatrix
     addiu $a1, $a1, 0x8
.L801B3CB4:
    lui $a1, %hi(shiva_ice_block_work)
    lw $a1, %lo(shiva_ice_block_work)($a1)
    addiu $a0, $s0, 0x4
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x18
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3D0C
     nop
    lhu $v0, 0x4($s0)
    lhu $v1, 0xC($s0)
    lhu $a0, 0xE($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lhu $v0, 0x6($s0)
    lhu $v1, 0x8($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x6($s0)
    sh $v1, 0x8($s0)
.L801B3D0C:
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    lui $a2, %hi(shiva_ice_block_work)
    lw $a2, %lo(shiva_ice_block_work)($a2)
    lw $a1, 0x14($s0)
    jal CompMatrix
     addiu $a2, $a2, 0x38
    lh $a1, 0x1A($s0)
    lui $a3, %hi(shiva_ice_block_work)
    lw $a3, %lo(shiva_ice_block_work)($a3)
    lh $v0, 0x0($s0)
    addiu $a2, $a3, 0x18
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x0($v0)
    jal MoveShivaIcePieces
     addiu $a3, $a3, 0x38
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addu $a0, $s3, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v1, %hi(shiva_ice_piece_matrices)
    addiu $v1, $v1, %lo(shiva_ice_piece_matrices)
    lui $at, %hi(D_801F0342)
    sh $s1, %lo(D_801F0342)($at)
    lh $v0, 0x1A($s0)
    addiu $a1, $a1, 0x70
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    jal DrawShivaIcePieces
     sw $v0, 0x10($sp)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    j .L801B3DBC
     nop
.L801B3DB0:
    addiu $v0, $zero, -0x1
    j .L801B3DE0
     sh $v0, 0x0($s0)
.L801B3DBC:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B3DE0
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B3DE0:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_siva 801B3E00 StartShivaIceBlocksTask
# WHAT IT DOES: Starts the four blocks of ice.
# HOW: Each stands at a place of its own and leans the way that place lies. Their pieces follow one another in one list.
# Entry: the running task, which ends. Exit: nothing.
.section .text.StartShivaIceBlocksTask, "ax", @progbits
.globl StartShivaIceBlocksTask
StartShivaIceBlocksTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3FA8
     addu $s6, $v0, $v1
    addu $s5, $zero, $zero
    addu $s4, $zero, $zero
    addu $s3, $zero, $zero
    addu $s2, $zero, $zero
.L801B3E58:
    lui $a0, %hi(DrawShivaIceBlockTask)
    addiu $a0, $a0, %lo(DrawShivaIceBlockTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    sh $s4, 0x0($s1)
    sh $zero, 0x8($s1)
    sh $zero, 0x6($s1)
    jal func_80042DA8
     sh $zero, 0x4($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3EA0
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B3EA0:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    jal func_80042DA8
     sh $v0, 0xC($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3EC8
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B3EC8:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    jal func_80042DA8
     sh $v0, 0xE($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B3EEC
     nop
    addiu $v0, $v1, 0xFF
.L801B3EEC:
    lui $a0, %hi(shiva_ice_places)
    addiu $a0, $a0, %lo(shiva_ice_places)
    addu $a0, $s2, $a0
    lui $s0, %hi(shiva_ice_matrices)
    addiu $s0, $s0, %lo(shiva_ice_matrices)
    addu $s0, $s3, $s0
    addu $a1, $s0, $zero
    sra $v0, $v0, 8
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x80
    jal BuildDirectionMatrix
     sh $v0, 0x10($s1)
    addu $a1, $s5, $zero
    lui $at, %hi(shiva_ice_places)
    addu $at, $at, $s2
    lh $v0, %lo(shiva_ice_places)($at)
    sll $v1, $s4, 2
    lui $at, %hi(D_801F0B88)
    addu $at, $at, $s3
    sw $v0, %lo(D_801F0B88)($at)
    lui $at, %hi(D_801F0312)
    addu $at, $at, $s2
    lh $v0, %lo(D_801F0312)($at)
    addiu $s4, $s4, 0x1
    lui $at, %hi(D_801F0B8C)
    addu $at, $at, $s3
    sw $v0, %lo(D_801F0B8C)($at)
    lui $at, %hi(D_801F0314)
    addu $at, $at, $s2
    lh $v0, %lo(D_801F0314)($at)
    addiu $s2, $s2, 0x8
    lui $at, %hi(D_801F0B90)
    addu $at, $at, $s3
    sw $v0, %lo(D_801F0B90)($at)
    sw $s0, 0x14($s1)
    sh $a1, 0x1A($s1)
    lui $at, %hi(shiva_ice_meshes)
    addu $at, $at, $v1
    lw $a0, %lo(shiva_ice_meshes)($at)
    jal PrepareShivaIcePieces
     addiu $s3, $s3, 0x20
    addu $s5, $v0, $zero
    slti $v0, $s4, 0x4
    bne $v0, $zero, .L801B3E58
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B3FA8:
    lw $ra, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_siva 801B3FD4 DrawShivaSmokeTask
# WHAT IT DOES: Draws one cloud of smoke.
# HOW: A sprite that stands upright along its own matrix and turns to the viewer, one picture for each frame. It ends with the last picture.
# Entry: the running task: the matrix, the size. Exit: nothing.
.section .text.DrawShivaSmokeTask, "ax", @progbits
.globl DrawShivaSmokeTask
DrawShivaSmokeTask:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(shiva_smoke_work)
    lw $a2, %lo(shiva_smoke_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lw $a1, 0x14($s0)
    jal CompMatrix
     addiu $a2, $a2, 0x10
    lui $a0, %hi(shiva_smoke_work)
    lw $a0, %lo(shiva_smoke_work)($a0)
    jal OrthonormalizeFromSecondColumn
     addiu $a0, $a0, 0x10
    lui $a1, %hi(shiva_smoke_work)
    lw $a1, %lo(shiva_smoke_work)($a1)
    lh $v0, 0x18($s0)
    addiu $a0, $a1, 0x10
    sw $v0, 0x8($a1)
    sw $v0, 0x4($a1)
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    lui $a0, %hi(shiva_smoke_work)
    lw $a0, %lo(shiva_smoke_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x10
    lui $a0, %hi(shiva_smoke_work)
    lw $a0, %lo(shiva_smoke_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x10
    lui $v1, %hi(D_801F0354)
    addiu $v1, $v1, %lo(D_801F0354)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B40DC
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D9CF4)
    lbu $v1, %lo(D_801D9CF4)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B40DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B40DC:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B40F0 SpreadShivaSmokeTask
# WHAT IT DOES: Lets smoke rise round the blocks of ice for 15 frames.
# HOW: One cloud at each block in each frame, up to 800 units beside it, with a size of its own.
# Entry: the running task. Exit: nothing.
.section .text.SpreadShivaSmokeTask, "ax", @progbits
.globl SpreadShivaSmokeTask
SpreadShivaSmokeTask:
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
    bne $a0, $zero, .L801B4310
     addu $s4, $v0, $v1
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
    lui $s3, %hi(shiva_smoke_matrices)
    addiu $s3, $s3, %lo(shiva_smoke_matrices)
    addu $s0, $zero, $zero
.L801B4144:
    lui $a0, %hi(DrawShivaSmokeTask)
    addiu $a0, $a0, %lo(DrawShivaSmokeTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $v0, $v1
    mult $v0, $s2
    sra $v1, $v0, 31
    lui $at, %hi(shiva_ice_places)
    addu $at, $at, $s0
    lhu $a1, %lo(shiva_ice_places)($at)
    lui $a2, %hi(shiva_smoke_start_work)
    lw $a2, %lo(shiva_smoke_start_work)($a2)
    addiu $a1, $a1, -0x320
    sh $zero, 0x2($a2)
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042DA8
     sh $a1, 0x0($a2)
    mult $v0, $s2
    sra $v1, $v0, 31
    lui $a0, %hi(shiva_smoke_start_work)
    lw $a0, %lo(shiva_smoke_start_work)($a0)
    lui $a1, %hi(shiva_smoke_count)
    lw $a1, %lo(shiva_smoke_count)($a1)
    lui $at, %hi(D_801F0314)
    addu $at, $at, $s0
    lhu $a3, %lo(D_801F0314)($at)
    sll $a1, $a1, 5
    addu $a1, $a1, $s3
    addiu $a3, $a3, -0x320
    mfhi $a2
    sra $a2, $a2, 9
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addu $a3, $a3, $v0
    jal BuildDirectionMatrix
     sh $a3, 0x4($a0)
    lui $a1, %hi(shiva_smoke_start_work)
    lw $a1, %lo(shiva_smoke_start_work)($a1)
    lui $a0, %hi(shiva_smoke_turn)
    addiu $a0, $a0, %lo(shiva_smoke_turn)
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x8
    lui $a0, %hi(shiva_smoke_count)
    lw $a0, %lo(shiva_smoke_count)($a0)
    lui $a1, %hi(shiva_smoke_start_work)
    lw $a1, %lo(shiva_smoke_start_work)($a1)
    sll $a0, $a0, 5
    addu $a0, $a0, $s3
    jal MulMatrix
     addiu $a1, $a1, 0x8
    lui $a0, %hi(shiva_smoke_start_work)
    lw $a0, %lo(shiva_smoke_start_work)($a0)
    lui $v0, %hi(shiva_smoke_count)
    lw $v0, %lo(shiva_smoke_count)($v0)
    lh $v1, 0x0($a0)
    sll $v0, $v0, 5
    lui $at, %hi(D_801F0C08)
    addu $at, $at, $v0
    sw $v1, %lo(D_801F0C08)($at)
    lh $v1, 0x2($a0)
    lui $at, %hi(D_801F0C0C)
    addu $at, $at, $v0
    sw $v1, %lo(D_801F0C0C)($at)
    lh $v1, 0x4($a0)
    lui $at, %hi(D_801F0C10)
    addu $at, $at, $v0
    sw $v1, %lo(D_801F0C10)($at)
    addu $v0, $v0, $s3
    jal func_80042DA8
     sw $v0, 0x14($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B42B4
     addiu $s0, $s0, 0x8
    addiu $v0, $v1, 0x1FFF
.L801B42B4:
    sra $v0, $v0, 13
    sll $v0, $v0, 13
    subu $v0, $v1, $v0
    lui $v1, %hi(shiva_smoke_count)
    lw $v1, %lo(shiva_smoke_count)($v1)
    addiu $v0, $v0, 0x4000
    sh $v0, 0x18($s1)
    slti $v0, $s0, 0x20
    addiu $v1, $v1, 0x1
    lui $at, %hi(shiva_smoke_count)
    sw $v1, %lo(shiva_smoke_count)($at)
    bne $v0, $zero, .L801B4144
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B4310
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B4310:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
