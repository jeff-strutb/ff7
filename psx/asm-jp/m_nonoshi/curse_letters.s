# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_nonoshi 801B16BC DrawCurseMouthSpark
# WHAT IT DOES: Draws one spark at the mouth the letters come out of.
# HOW: An animated picture that faces the camera and rises by 20 a frame. It ends with its animation.
# Entry: nothing; the running drawing task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCurseMouthSpark, "ax", @progbits
.globl DrawCurseMouthSpark
DrawCurseMouthSpark:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x1800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C5BB0)
    addiu $v1, $v1, %lo(D_801C5BB0)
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
    bne $v1, $zero, .L801B1770
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x14
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sh $v0, 0x6($s0)
    lui $v0, %hi(D_801C5870)
    lw $v0, %lo(D_801C5870)($v0)
    sra $v1, $v1, 16
    slt $v1, $v1, $v0
    bne $v1, $zero, .L801B1770
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1770:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_nonoshi 801B1784 ResetCurseLetterPieces
# WHAT IT DOES: Puts the pieces of the letters back together and gives each one a new way to fly.
# HOW: All go to the middle. The ways are random points on a shell above it.
# Entry: nothing. Exit: the places and the steps of the pieces.
.section .text.ResetCurseLetterPieces, "ax", @progbits
.globl ResetCurseLetterPieces
ResetCurseLetterPieces:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(curse_piece_places)
    addiu $s2, $s2, %lo(curse_piece_places)
    sw $s1, 0x14($sp)
    lui $s1, %hi(curse_piece_steps)
    addiu $s1, $s1, %lo(curse_piece_steps)
    sw $ra, 0x1C($sp)
    sll $a2, $s0, 16
.L801B17B0:
    sra $a2, $a2, 13
    addu $v0, $a2, $s2
    addiu $a0, $zero, -0x96
    ori $a1, $zero, 0x32
    sh $zero, 0x4($v0)
    sh $zero, 0x2($v0)
    lui $at, %hi(curse_piece_places)
    addiu $at, $at, %lo(curse_piece_places)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    jal RandomPointOnSphere
     addu $a2, $a2, $s1
    addiu $v0, $s0, 0x1
    addu $s0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L801B17B0
     sll $a2, $s0, 16
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_nonoshi 801B1818 MoveCurseLetterPieces
# WHAT IT DOES: Moves the pieces of the letters on by one frame.
# HOW: They fall, faster by 20 in each frame, and jump up again from the height they burst at.
# Entry: nothing. Exit: the places and the steps of the pieces.
.section .text.MoveCurseLetterPieces, "ax", @progbits
.globl MoveCurseLetterPieces
MoveCurseLetterPieces:
    addu $a3, $zero, $zero
.L801B181C:
    sll $v0, $a3, 16
    sra $a2, $v0, 13
    lui $at, %hi(curse_piece_places)
    addiu $at, $at, %lo(curse_piece_places)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(curse_piece_steps)
    addiu $at, $at, %lo(curse_piece_steps)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801C601E)
    addiu $at, $at, %lo(D_801C601E)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    lui $at, %hi(D_801C6020)
    addiu $at, $at, %lo(D_801C6020)
    addu $at, $at, $a2
    lhu $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(curse_piece_places)
    addiu $at, $at, %lo(curse_piece_places)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801C5C1E)
    addiu $at, $at, %lo(D_801C5C1E)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801C5C20)
    addiu $at, $at, %lo(D_801C5C20)
    addu $at, $at, $a2
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a0
    lui $at, %hi(D_801C5C1E)
    addiu $at, $at, %lo(D_801C5C1E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    lui $at, %hi(D_801C601E)
    addiu $at, $at, %lo(D_801C601E)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    addu $v1, $v1, $a1
    lui $at, %hi(D_801C5C20)
    addiu $at, $at, %lo(D_801C5C20)
    addu $at, $at, $a2
    sh $v1, 0x0($at)
    lui $at, %hi(D_801C5C1E)
    addiu $at, $at, %lo(D_801C5C1E)
    addu $at, $at, $a2
    lh $v1, 0x0($at)
    addiu $v0, $v0, 0x14
    lui $at, %hi(D_801C601E)
    addiu $at, $at, %lo(D_801C601E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    blez $v1, .L801B1934
     addiu $v0, $a3, 0x1
    lui $at, %hi(D_801C601E)
    addiu $at, $at, %lo(D_801C601E)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801C5C1E)
    addiu $at, $at, %lo(D_801C5C1E)
    addu $at, $at, $a2
    sh $zero, 0x0($at)
    subu $v0, $zero, $v0
    lui $at, %hi(D_801C601E)
    addiu $at, $at, %lo(D_801C601E)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    addiu $v0, $a3, 0x1
.L801B1934:
    addu $a3, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x80
    bne $v0, $zero, .L801B181C
     nop
    jr $ra
     nop

# @routine m_nonoshi 801B1954 DrawCurseRing
# WHAT IT DOES: Draws the ring that spreads from the target when the letters burst.
# HOW: It grows and gets darker for 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawCurseRing, "ax", @progbits
.globl DrawCurseRing
DrawCurseRing:
    addiu $sp, $sp, -0x70
    lui $a0, %hi(curse_ring_turn)
    addiu $a0, $a0, %lo(curse_ring_turn)
    sw $s0, 0x60($sp)
    addiu $s0, $sp, 0x20
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x68($sp)
    sw $s1, 0x64($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    addiu $a1, $sp, 0x10
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    sw $v0, 0x18($sp)
    sw $v0, 0x14($sp)
    jal ScaleMatrix
     sw $v0, 0x10($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lh $v0, 0x4($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x34($sp)
    lh $v0, 0x6($s1)
    addiu $s0, $sp, 0x40
    sw $v0, 0x38($sp)
    lh $v0, 0x8($s1)
    addu $a2, $s0, $zero
    jal CompMatrix
     sw $v0, 0x3C($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lui $t0, %hi(D_801C5BBE)
    addiu $t0, $t0, %lo(D_801C5BBE)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lh $v0, 0x2($s1)
    lui $a3, %hi(curse_packet_pointer)
    lw $a3, %lo(curse_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 1
    ori $v0, $zero, 0x80
    subu $v0, $v0, $v1
    jal DrawEffectModel
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(curse_packet_pointer)
    sw $v0, %lo(curse_packet_pointer)($at)
    bne $v1, $zero, .L801B1A90
     ori $v1, $zero, 0x14
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1A90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1A90:
    lw $ra, 0x68($sp)
    lw $s1, 0x64($sp)
    lw $s0, 0x60($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop

# @routine m_nonoshi 801B1AA8 DrawCurseBurst
# WHAT IT DOES: Draws the pieces the letters break into.
# HOW: A model whose triangles all have a place of their own and turn about themselves. They get darker for 20 frames.
# Entry: nothing; the running task holds the place. Exit: the packet pointer and the pieces move on.
.section .text.DrawCurseBurst, "ax", @progbits
.globl DrawCurseBurst
DrawCurseBurst:
    addiu $sp, $sp, -0x98
    lui $a0, %hi(curse_burst_turn)
    addiu $a0, $a0, %lo(curse_burst_turn)
    sw $s0, 0x88($sp)
    addiu $s0, $sp, 0x40
    addu $a1, $s0, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x90($sp)
    sw $s1, 0x8C($sp)
    sll $v0, $v0, 5
    jal RotMatrixYXZ
     addu $s1, $v0, $v1
    lui $a1, %hi(curse_burst_scale)
    addiu $a1, $a1, %lo(curse_burst_scale)
    jal ScaleMatrix
     addu $a0, $s0, $zero
    lh $v0, 0x4($s1)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    sw $v0, 0x54($sp)
    lh $v0, 0x6($s1)
    addu $a1, $s0, $zero
    sw $v0, 0x58($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x20
    jal CompMatrix
     sw $v0, 0x5C($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    addiu $a0, $sp, 0x80
    addiu $s0, $sp, 0x60
    lhu $v0, 0x2($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x84($sp)
    sh $zero, 0x82($sp)
    sll $v0, $v0, 9
    jal RotMatrixYXZ
     sh $v0, 0x80($sp)
    lui $t0, %hi(D_801C5BD6)
    addiu $t0, $t0, %lo(D_801C5BD6)
    addiu $a0, $t0, -0xA
    ori $a2, $zero, 0xC
    lh $v1, 0x2($s1)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(curse_packet_pointer)
    lw $a3, %lo(curse_packet_pointer)($a3)
    lui $v0, %hi(curse_piece_places)
    addiu $v0, $v0, %lo(curse_piece_places)
    sw $v0, 0x10($sp)
    addiu $v0, $sp, 0x20
    sw $v0, 0x14($sp)
    sw $s0, 0x18($sp)
    addiu $a1, $a1, 0x70
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    jal DrawCurseModelPieces
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(curse_packet_pointer)
    sw $v0, %lo(curse_packet_pointer)($at)
    bne $v1, $zero, .L801B1BF4
     nop
    jal MoveCurseLetterPieces
     nop
    lhu $v0, 0x2($s1)
    ori $v1, $zero, 0x14
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1BF4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1BF4:
    lw $ra, 0x90($sp)
    lw $s1, 0x8C($sp)
    lw $s0, 0x88($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_nonoshi 801B1C0C DrawCurseLetter
# WHAT IT DOES: Draws one letter and moves it on.
# HOW: It flies to the target in 20 frames, on a circle round its way that gets wider, and grows and tumbles. Then the circle gets narrower until
#      frame 40. There the last letter starts the burst, and that ends all letters.
# Entry: nothing; the running task holds place and step, the angle on the circle in valueC, the letter in stepC, the circle's radius in valueD, the
#        size in stepD and the tilt in target. Exit: the packet pointer moves on.
.section .text.DrawCurseLetter, "ax", @progbits
.globl DrawCurseLetter
DrawCurseLetter:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $sp, $sp, -0xA0
    sw $s2, 0x98($sp)
    lui $s2, %hi(effect_tasks)
    addiu $s2, $s2, %lo(effect_tasks)
    sw $ra, 0x9C($sp)
    sw $s1, 0x94($sp)
    sw $s0, 0x90($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $s2
    lh $a0, 0x14($s1)
    jal rsin
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x40($sp)
    lh $a0, 0x14($s1)
    jal rcos
     nop
    lh $v1, 0x18($s1)
    nop
    mult $v0, $v1
    addiu $a0, $sp, 0x48
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x44($sp)
    lhu $v0, 0x1C($s1)
    addiu $s0, $sp, 0x50
    sh $v0, 0x48($sp)
    lhu $v0, 0x14($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x4C($sp)
    jal RotMatrixYXZ
     sh $v0, 0x4A($sp)
    addu $a0, $s0, $zero
    lh $v0, 0x1A($s1)
    addiu $a1, $sp, 0x30
    sw $v0, 0x38($sp)
    sw $v0, 0x34($sp)
    jal ScaleMatrix
     sw $v0, 0x30($sp)
    lh $v0, 0x4($s1)
    lh $v1, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $v0, $v0, $v1
    sw $v0, 0x64($sp)
    lh $v0, 0x6($s1)
    lh $v1, 0x44($sp)
    addu $a1, $s0, $zero
    sw $v0, 0x68($sp)
    lh $v0, 0x8($s1)
    addiu $a2, $sp, 0x10
    addu $v0, $v0, $v1
    jal CompMatrix
     sw $v0, 0x6C($sp)
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    jal SetFarColor
     addu $a2, $zero, $zero
    lh $v0, 0x16($s1)
    addiu $a0, $sp, 0x10
    sll $v0, $v0, 2
    lui $at, %hi(curse_letter_models)
    addiu $at, $at, %lo(curse_letter_models)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $s0, %hi(curse_letter_request)
    addiu $s0, $s0, %lo(curse_letter_request)
    jal SetRotMatrix
     sw $v0, 0x0($s0)
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(curse_packet_pointer)
    lw $a3, %lo(curse_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(curse_packet_pointer)
    sw $v0, %lo(curse_packet_pointer)($at)
    bne $v1, $zero, .L801B1EC4
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x14
    beq $v0, $zero, .L801B1E00
     nop
    lh $v0, 0x2($s1)
    lhu $a1, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a2, 0xE($s1)
    sll $a0, $v0, 4
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lhu $v0, 0x4($s1)
    addu $v1, $v1, $a2
    sh $v1, 0x6($s1)
    lhu $v1, 0x1A($s1)
    addu $v0, $v0, $a1
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a1, 0x10($s1)
    addiu $v1, $v1, 0xC0
    sh $v1, 0x1A($s1)
    addu $v0, $v0, $a1
    jal rsin
     sh $v0, 0x8($s1)
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x1C($s1)
    srl $v1, $v1, 9
    sh $v1, 0x18($s1)
    addiu $v0, $v0, 0xBE
    sh $v0, 0x1C($s1)
.L801B1E00:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x14
    sltiu $v0, $v0, 0x15
    beq $v0, $zero, .L801B1E28
     nop
    lhu $v0, 0x18($s1)
    nop
    addiu $v0, $v0, -0x1E
    sh $v0, 0x18($s1)
.L801B1E28:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x28
    bne $v1, $v0, .L801B1E94
     ori $v0, $zero, 0x4
    lh $v1, 0x16($s1)
    nop
    bne $v1, $v0, .L801B1E94
     nop
    lui $a0, %hi(DrawCurseBurst)
    addiu $a0, $a0, %lo(DrawCurseBurst)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s1)
    addu $v0, $v0, $s2
    sh $v1, 0x4($v0)
    lhu $v1, 0x6($s1)
    nop
    sh $v1, 0x6($v0)
    lhu $a1, 0x8($s1)
    lhu $a0, 0x6($v0)
    ori $v1, $zero, 0x1
    lui $at, %hi(curse_letters_burst)
    sh $v1, %lo(curse_letters_burst)($at)
    addiu $a0, $a0, 0xC8
    sh $a1, 0x8($v0)
    sh $a0, 0x6($v0)
.L801B1E94:
    lui $v1, %hi(curse_letters_burst)
    lh $v1, %lo(curse_letters_burst)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B1EAC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1EAC:
    lhu $v1, 0x2($s1)
    lhu $v0, 0x14($s1)
    addiu $v1, $v1, 0x1
    addiu $v0, $v0, 0x100
    sh $v0, 0x14($s1)
    sh $v1, 0x2($s1)
.L801B1EC4:
    lw $ra, 0x9C($sp)
    lw $s2, 0x98($sp)
    lw $s1, 0x94($sp)
    lw $s0, 0x90($sp)
    addiu $sp, $sp, 0xA0
    jr $ra
     nop

# @routine m_nonoshi 801B1EE0 RunCurseLetters
# WHAT IT DOES: Runs the curse on one target.
# HOW: Five letters start, one in every third frame, each with a spark about the mouth. Two sparks a frame appear about the target from frame 41 to
#      47. At 50 the ring starts and the battle is told of the hit. The task ends at 80.
# Entry: nothing; the running task holds the mouth in place, the target's middle in step, and the target. Exit: the pieces have started.
.section .text.RunCurseLetters, "ax", @progbits
.globl RunCurseLetters
RunCurseLetters:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x30
    sw $s0, 0x18($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B2320
     addu $s2, $v0, $s0
    lhu $v0, 0x2($s2)
    nop
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0xF
    beq $v0, $zero, .L801B2130
     lui $s3, 0x5555
    ori $s3, $s3, 0x5556
    mult $a0, $s3
    sra $v0, $v1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    bne $v0, $zero, .L801B2130
     nop
    lui $a0, %hi(DrawCurseLetter)
    addiu $a0, $a0, %lo(DrawCurseLetter)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lhu $v1, 0x4($s2)
    addu $s1, $v0, $s0
    sh $v1, 0x4($s1)
    lhu $v0, 0x6($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x8($s2)
    lui $a0, 0x6666
    sh $v0, 0x8($s1)
    lh $v1, 0xC($s2)
    lh $v0, 0x4($s2)
    ori $a0, $a0, 0x6667
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xC($s1)
    lh $v1, 0xE($s2)
    lh $v0, 0x6($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0xE($s1)
    lh $v1, 0x10($s2)
    lh $v0, 0x8($s2)
    nop
    subu $v1, $v1, $v0
    mult $v1, $a0
    sh $zero, 0x14($s1)
    sh $zero, 0x18($s1)
    sh $zero, 0x1C($s1)
    ori $v0, $zero, 0x400
    sra $v1, $v1, 31
    sh $v0, 0x1A($s1)
    mfhi $v0
    sra $v0, $v0, 3
    subu $v0, $v0, $v1
    sh $v0, 0x10($s1)
    lhu $v1, 0x2($s2)
    nop
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $s3
    lui $s0, 0x51EB
    ori $s0, $s0, 0x851F
    lui $a0, %hi(DrawCurseMouthSpark)
    addiu $a0, $a0, %lo(DrawCurseMouthSpark)
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    jal StartDrawTask
     sh $v0, 0x16($s1)
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    jal func_80042BE0
     addu $s1, $v0, $v1
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x4($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x4($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x6($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    jal func_80042BE0
     sh $a0, 0x6($s1)
    mult $v0, $s0
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    lhu $a0, 0x8($s2)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0xC8
    sh $a0, 0x8($s1)
.L801B2130:
    lh $s0, 0x2($s2)
    ori $v0, $zero, 0x32
    bne $s0, $v0, .L801B219C
     nop
    lui $a0, %hi(DrawCurseRing)
    addiu $a0, $a0, %lo(DrawCurseRing)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lhu $a0, 0xC($s2)
    addu $s1, $v0, $v1
    sh $a0, 0x4($s1)
    lhu $v0, 0xE($s2)
    nop
    sh $v0, 0x6($s1)
    lhu $v0, 0x10($s2)
    nop
    sh $v0, 0x8($s1)
    lh $v0, 0x2($s2)
    nop
    bne $v0, $s0, .L801B219C
     nop
    lh $a0, 0x1C($s2)
    jal ShowTargetHit
     nop
.L801B219C:
    lhu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, -0x29
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L801B22FC
     nop
    addu $s3, $zero, $zero
    lui $s0, 0x1062
    ori $s0, $s0, 0x4DD3
.L801B21C0:
    lui $a0, %hi(DrawCurseHitSpark)
    addiu $a0, $a0, %lo(DrawCurseHitSpark)
    jal StartDrawTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    addu $s1, $v0, $v1
    lui $a1, %hi(singleTargetActor)
    lbu $a1, %lo(singleTargetActor)($a1)
    lh $a0, 0x1C($s2)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s1, 0x4
    jal func_80042BE0
     nop
    mult $v0, $s0
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s1)
    mult $v0, $s0
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s1)
    mult $v0, $s0
    addiu $a1, $s3, 0x1
    addu $s3, $a1, $zero
    sra $v1, $v0, 31
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lhu $a2, 0x8($s1)
    slti $a1, $a1, 0x2
    addiu $a2, $a2, -0x1F4
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 5
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a2, $a2, $v0
    bne $a1, $zero, .L801B21C0
     sh $a2, 0x8($s1)
.L801B22FC:
    lhu $v0, 0x2($s2)
    ori $v1, $zero, 0x50
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s2)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B2320
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s2)
.L801B2320:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_nonoshi 801B2340 StartCurseLettersOnTarget
# WHAT IT DOES: Starts the letters at one target.
# HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
# Entry: the target's number, the attacker's number. Exit: nothing.
.section .text.StartCurseLettersOnTarget, "ax", @progbits
.globl StartCurseLettersOnTarget
StartCurseLettersOnTarget:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunCurseLetters)
    addiu $a0, $a0, %lo(RunCurseLetters)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $a1, $a0, 1
    addu $a1, $a1, $a0
    sll $v1, $a1, 5
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    sll $s0, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    addu $s0, $s0, $v0
    lui $at, %hi(D_80151D13)
    addiu $at, $at, %lo(D_80151D13)
    addu $at, $at, $v1
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0x4
    addu $a0, $s1, $zero
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addiu $a2, $s0, 0xC
    sh $s1, 0x1C($s0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_nonoshi 801B2400 StartCurseLettersOnTargets
# WHAT IT DOES: Starts the curse on all targets.
# HOW: Starts the task that changes the packet buffers, loads the textures and has the battle start the curse on one target after another, four
#      frames apart. A sound plays.
# Entry: targets, attacker. Exit: the pieces of the letters are ready.
.section .text.StartCurseLettersOnTargets, "ax", @progbits
.globl StartCurseLettersOnTargets
StartCurseLettersOnTargets:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(CursePacketBufferTask)
    addiu $a0, $a0, %lo(CursePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(curse_textures)
    addiu $a0, $a0, %lo(curse_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartCurseLettersOnTarget)
    addiu $a3, $a3, %lo(StartCurseLettersOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    ori $a0, $zero, 0x121
    addu $a1, $s1, $zero
    jal PlayBattleSoundAtActor
     ori $a2, $zero, 0x40
    jal ResetCurseLetterPieces
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
