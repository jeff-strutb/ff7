# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B57A8 ShowTyphon
# WHAT IT DOES: Brings Typhon into sight.
# HOW: Waits a frame, then gives him his height, his size and a black colour that hides him wholly. After frame 5 he comes out of it in ten
#      frames. His parts are drawn half clear until it is over.
# Entry: nothing; the running task counts the frames. Exit: the fields of his actor.
.section .text.ShowTyphon, "ax", @progbits
.globl ShowTyphon
ShowTyphon:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5920
     addu $a3, $v0, $v1
    lh $v1, 0x2($a3)
    nop
    bne $v1, $zero, .L801B57EC
     addu $v0, $v1, $zero
    addiu $v0, $v0, 0x1
    j .L801B5920
     sh $v0, 0x2($a3)
.L801B57EC:
    addu $a2, $v1, $zero
    ori $v0, $zero, 0x1
    bne $a2, $v0, .L801B587C
     slti $v0, $a2, 0x5
    lui $a1, %hi(D_80153D22)
    addiu $a1, $a1, %lo(D_80153D22)
    addiu $v0, $zero, -0xBB8
    sh $v0, 0x0($a1)
    lui $v1, %hi(D_80153BC8)
    lh $v1, %lo(D_80153BC8)($v1)
    ori $v0, $zero, 0x1000
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
    ori $v0, $zero, 0xC00
    lui $at, %hi(D_80153BE2)
    sb $zero, %lo(D_80153BE2)($at)
    lui $at, %hi(D_80153BE1)
    sb $zero, %lo(D_80153BE1)($at)
    lui $at, %hi(D_80153BE0)
    sb $zero, %lo(D_80153BE0)($at)
    lui $at, %hi(D_80153BBE)
    sh $v0, %lo(D_80153BBE)($at)
    blez $v1, .L801B5878
     addu $a0, $zero, $zero
    addiu $t0, $a1, -0x15A
    addiu $v1, $a1, -0x12B
.L801B5854:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    ori $v0, $v0, 0x8
    sb $v0, 0x0($v1)
    lh $v0, 0x0($t0)
    nop
    slt $v0, $a0, $v0
    bne $v0, $zero, .L801B5854
     addiu $v1, $v1, 0x1
.L801B5878:
    slti $v0, $a2, 0x5
.L801B587C:
    bne $v0, $zero, .L801B58B4
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    addiu $v0, $a2, -0x5
    sll $v0, $v0, 12
    mult $v0, $v1
    sra $v0, $v0, 31
    mfhi $v1
    sra $v1, $v1, 2
    subu $v1, $v1, $v0
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(D_80153BCC)
    sh $v0, %lo(D_80153BCC)($at)
.L801B58B4:
    lhu $v0, 0x2($a3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($a3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B5920
     nop
    lui $a1, %hi(D_80153BC8)
    addiu $a1, $a1, %lo(D_80153BC8)
    lh $v0, 0x0($a1)
    nop
    blez $v0, .L801B5918
     addu $a0, $zero, $zero
    addiu $v1, $a1, 0x2F
.L801B58F4:
    lbu $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    andi $v0, $v0, 0xF7
    sb $v0, 0x0($v1)
    lh $v0, 0x0($a1)
    nop
    slt $v0, $a0, $v0
    bne $v0, $zero, .L801B58F4
     addiu $v1, $v1, 0x1
.L801B5918:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a3)
.L801B5920:
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tupon 801B592C DrawTyphonBody
# WHAT IT DOES: Draws Typhon's body, part by part.
# HOW: Each part's matrix comes from its turn, its place and the matrix of the part it hangs on. The parts go into an order table of the summon's
#      own, which is then hung in behind the whole scene. Two tables take turns, as one of them is still being drawn.
# Entry: nothing. Exit: the packet pointer moves on.
.section .text.DrawTyphonBody, "ax", @progbits
.globl DrawTyphonBody
DrawTyphonBody:
    addiu $sp, $sp, -0x40
    ori $a1, $zero, 0x1000
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    lui $v0, %hi(typhon_body_order_set)
    lw $v0, %lo(typhon_body_order_set)($v0)
    lui $v1, %hi(typhon_textures)
    addiu $v1, $v1, %lo(typhon_textures)
    sw $ra, 0x38($sp)
    sw $s7, 0x34($sp)
    sw $s6, 0x30($sp)
    sw $s5, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 14
    addu $s5, $v0, $v1
    jal ClearOTagR
     addu $a0, $s5, $zero
    lui $v0, %hi(D_80153BC8)
    lh $v0, %lo(D_80153BC8)($v0)
    lui $s6, %hi(D_80153BB8)
    addiu $s6, $s6, %lo(D_80153BB8)
    blez $v0, .L801B5A54
     addiu $a1, $s5, 0x3FFC
    lui $s7, %hi(typhon_body_request)
    addiu $s7, $s7, %lo(typhon_body_request)
    addu $s4, $s6, $zero
    addu $s1, $s6, $zero
    ori $s3, $zero, 0x174
.L801B59A8:
    addu $s0, $s6, $s3
    lui $a1, %hi(typhon_body_work_matrix)
    lw $a1, %lo(typhon_body_work_matrix)($a1)
    jal RotMatrixYXZ
     addiu $a0, $s0, 0x20
    lui $a1, %hi(typhon_body_work_matrix)
    lw $a1, %lo(typhon_body_work_matrix)($a1)
    lh $v0, 0x19C($s1)
    nop
    sw $v0, 0x14($a1)
    lh $v0, 0x19E($s1)
    nop
    sw $v0, 0x18($a1)
    lh $v0, 0x1A0($s1)
    nop
    sw $v0, 0x1C($a1)
    lw $a0, 0x1A4($s1)
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lw $v0, 0x78($s4)
    nop
    beq $v0, $zero, .L801B5A34
     sw $v0, 0x0($s7)
    addu $a0, $s7, $zero
    addu $a1, $s5, $zero
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     ori $a2, $zero, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B5A34:
    addiu $s4, $s4, 0x4
    addiu $s1, $s1, 0x34
    lh $v0, 0x10($s6)
    addiu $s2, $s2, 0x1
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B59A8
     addiu $s3, $s3, 0x34
    addiu $a1, $s5, 0x3FFC
.L801B5A54:
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    addu $a2, $s5, $zero
    jal AddPrims
     addiu $a0, $a0, 0x4084
    lui $v0, %hi(typhon_body_order_set)
    lw $v0, %lo(typhon_body_order_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(typhon_body_order_set)
    sw $v0, %lo(typhon_body_order_set)($at)
    lw $ra, 0x38($sp)
    lw $s7, 0x34($sp)
    lw $s6, 0x30($sp)
    lw $s5, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine m_tupon 801B5AB0 MoveTyphonBody
# WHAT IT DOES: Moves Typhon along from one place to a second and a third, and draws him. No code calls it.
# HOW: The first way takes ten frames and slows down towards its end. He stays for ten, and the second way takes ten and grows faster. A movement
#      of its own runs all the time.
# Entry: nothing; the running task counts the frames. Exit: the matrix and the parts of his actor.
.section .text.MoveTyphonBody, "ax", @progbits
.globl MoveTyphonBody
MoveTyphonBody:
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
    addu $s2, $v0, $v1
    lh $v0, 0x2($s2)
    lui $s1, %hi(D_80153BB8)
    addiu $s1, $s1, %lo(D_80153BB8)
    bne $v0, $zero, .L801B5B00
     nop
    lui $a0, %hi(typhon_body_turn)
    addiu $a0, $a0, %lo(typhon_body_turn)
    jal RotMatrixYXZ
     addiu $a1, $s1, 0x140
.L801B5B00:
    lh $v1, 0x2($s2)
    nop
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5BA4
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $t0, $v0, $v1
.L801B5B34:
    bgez $t0, .L801B5B40
     addu $a0, $t0, $zero
    addiu $a0, $t0, 0x3
.L801B5B40:
    jal rsin
     sra $a0, $a0, 2
    addiu $s0, $s0, 0x1
    blez $s0, .L801B5B34
     addu $t0, $v0, $zero
    lui $a3, %hi(typhon_body_first_place)
    lh $a3, %lo(typhon_body_first_place)($a3)
    lui $v0, %hi(typhon_body_second_place)
    lh $v0, %lo(typhon_body_second_place)($v0)
    nop
    subu $v0, $v0, $a3
    mult $v0, $t0
    lui $a2, %hi(D_801EDC7E)
    lh $a2, %lo(D_801EDC7E)($a2)
    lui $v0, %hi(D_801EDC86)
    lh $v0, %lo(D_801EDC86)($v0)
    mflo $a0
    subu $v0, $v0, $a2
    mult $v0, $t0
    lui $a1, %hi(D_801EDC80)
    lh $a1, %lo(D_801EDC80)($a1)
    lui $v0, %hi(D_801EDC88)
    lh $v0, %lo(D_801EDC88)($v0)
    j .L801B5C54
     nop
.L801B5BA4:
    addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B5C98
     addiu $v1, $v1, -0xA
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801B5C8C
     lui $v0, 0x6666
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 12
    mult $v1, $v0
    addu $s0, $zero, $zero
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 2
    subu $t0, $v0, $v1
    ori $v0, $zero, 0x1000
    subu $t0, $v0, $t0
.L801B5BE8:
    bgez $t0, .L801B5BF4
     addu $a0, $t0, $zero
    addiu $a0, $t0, 0x3
.L801B5BF4:
    jal rsin
     sra $a0, $a0, 2
    addiu $s0, $s0, 0x1
    blez $s0, .L801B5BE8
     addu $t0, $v0, $zero
    ori $v1, $zero, 0x1000
    lui $a3, %hi(typhon_body_second_place)
    lh $a3, %lo(typhon_body_second_place)($a3)
    lui $v0, %hi(typhon_body_third_place)
    lh $v0, %lo(typhon_body_third_place)($v0)
    subu $t0, $v1, $t0
    subu $v0, $v0, $a3
    mult $v0, $t0
    lui $a2, %hi(D_801EDC86)
    lh $a2, %lo(D_801EDC86)($a2)
    lui $v0, %hi(D_801EDC8E)
    lh $v0, %lo(D_801EDC8E)($v0)
    mflo $a0
    subu $v0, $v0, $a2
    mult $v0, $t0
    lui $a1, %hi(D_801EDC88)
    lh $a1, %lo(D_801EDC88)($a1)
    lui $v0, %hi(D_801EDC90)
    lh $v0, %lo(D_801EDC90)($v0)
.L801B5C54:
    mflo $v1
    subu $v0, $v0, $a1
    mult $v0, $t0
    sra $a0, $a0, 12
    addu $a3, $a3, $a0
    sw $a3, 0x154($s1)
    sra $v1, $v1, 12
    addu $a2, $a2, $v1
    sw $a2, 0x158($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $a1, $a1, $v0
    j .L801B5C98
     sw $a1, 0x15C($s1)
.L801B5C8C:
    addiu $v0, $zero, -0x1
    j .L801B5CE4
     sh $v0, 0x0($s2)
.L801B5C98:
    jal DrawTyphonBody
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5CE4
     nop
    lhu $v0, 0x2($s2)
    lui $a1, %hi(typhon_body_movement_place)
    lw $a1, %lo(typhon_body_movement_place)($a1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    lh $a2, 0x10($s1)
    lui $a3, %hi(typhon_unused_movement)
    addiu $a3, $a3, %lo(typhon_unused_movement)
    jal ReadAnimationFrame
     addiu $a0, $s1, 0x174
    lui $at, %hi(typhon_body_movement_place)
    sw $v0, %lo(typhon_body_movement_place)($at)
.L801B5CE4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
