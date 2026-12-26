# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_beata 801B0074 DrawBetaFirstModel
# WHAT IT DOES: Draws the first wall of fire and turns it.
# HOW: The model is a third wider than it is high. It gets darker from frame 42 on and ends after frame 50. While the battle is paused it is drawn
#      but does not turn.
# Entry: nothing; the running task holds the place, the turn and the size. Exit: the packet pointer moves on.
.section .text.DrawBetaFirstModel, "ax", @progbits
.globl DrawBetaFirstModel
DrawBetaFirstModel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x5555
    sw $v0, 0x34($sp)
    lhu $v1, 0x10($s1)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $a2, $v1, 16
    mult $a2, $a0
    addiu $a1, $sp, 0x38
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    sw $a2, 0x40($sp)
    sw $a2, 0x3C($sp)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $a2
    sw $v0, 0x38($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(beta_first_model)
    addiu $v0, $v0, %lo(beta_first_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2A
    bne $v0, $zero, .L801B01B8
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x2A
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B01B8:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(beta_packet_pointer)
    lw $a3, %lo(beta_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(beta_packet_pointer)
    sw $v0, %lo(beta_packet_pointer)($at)
    slti $v1, $v1, 0x32
    bne $v1, $zero, .L801B01F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B01F0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0220
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B0220:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_beata 801B0238 DrawBetaSecondModel
# WHAT IT DOES: Draws the second wall of fire and turns it.
# HOW: The same as for the first wall, with a model of its own.
# Entry: nothing; the running task holds the place, the turn and the size. Exit: the packet pointer moves on.
.section .text.DrawBetaSecondModel, "ax", @progbits
.globl DrawBetaSecondModel
DrawBetaSecondModel:
    addiu $sp, $sp, -0x58
    addiu $a0, $sp, 0x10
    lui $v1, %hi(current_effect_task)
    lh $v1, %lo(current_effect_task)($v1)
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    sw $s0, 0x48($sp)
    addiu $s0, $sp, 0x18
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sh $zero, 0x10($sp)
    sll $v1, $v1, 5
    addu $s1, $v1, $v0
    lhu $v0, 0xC($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x2C($sp)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x30($sp)
    lh $v0, 0x8($s1)
    lui $a0, 0x5555
    sw $v0, 0x34($sp)
    lhu $v1, 0x10($s1)
    ori $a0, $a0, 0x5556
    sll $v1, $v1, 16
    sra $a2, $v1, 16
    mult $a2, $a0
    addiu $a1, $sp, 0x38
    addu $a0, $s0, $zero
    sra $v1, $v1, 31
    sw $a2, 0x40($sp)
    sw $a2, 0x3C($sp)
    mfhi $v0
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    addu $v0, $v0, $a2
    sw $v0, 0x38($sp)
    jal ScaleMatrix
     sw $v0, 0x40($sp)
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(beta_second_model)
    addiu $v0, $v0, %lo(beta_second_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x2A
    bne $v0, $zero, .L801B037C
     ori $a2, $zero, 0xC
    addiu $v0, $v1, -0x2A
    sll $v0, $v0, 4
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B037C:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(beta_packet_pointer)
    lw $a3, %lo(beta_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(beta_packet_pointer)
    sw $v0, %lo(beta_packet_pointer)($at)
    slti $v1, $v1, 0x32
    bne $v1, $zero, .L801B03B4
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B03B4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B03E4
     nop
    lhu $v0, 0xC($s1)
    lhu $v1, 0x2($s1)
    lhu $a0, 0xE($s1)
    addiu $v1, $v1, 0x1
    addu $v0, $v0, $a0
    sh $v0, 0xC($s1)
    sh $v1, 0x2($s1)
.L801B03E4:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_beata 801B03FC DrawBetaEmber
# WHAT IT DOES: Draws one ember with its tail, both half clear.
# HOW: The head is a square of 2 pixels. The tail is a triangle from there to the ember's old place and gets darker on the way. An ember too far out
#      is left out. The tail begins at the head's corners, so two points on the screen are enough for both.
# Entry: the working memory with order table, shift and packet pointer, the ember's new place, its old one. Exit: the packet pointer moves on.
.section .text.DrawBetaEmber, "ax", @progbits
.globl DrawBetaEmber
DrawBetaEmber:
    addu $t2, $a0, $zero
    lwc2 $0, 0x0($a1)
    lwc2 $1, 0x4($a1)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    addiu $v0, $t2, 0x18
    .word 0x484CF800         # cfc2 $t4, $31
    nop
    sw $t4, 0x0($v0)
    lw $v0, 0x18($t2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B0618
     addiu $v0, $t2, 0x5C
    swc2 $14, 0x0($v0)
    addiu $v0, $t2, 0x14
    mfc2 $t4, $19
    nop
    sra $t4, $t4, 2
    sw $t4, 0x0($v0)
    lw $a1, 0x8($t2)
    nop
    addiu $t0, $a1, 0x18
    addiu $t1, $a1, 0x34
    lwc2 $0, 0x0($a2)
    lwc2 $1, 0x4($a2)
    nop
    nop
    .word 0x4A180001         # cop2 0x0180001
    ori $v0, $zero, 0x5
    sb $v0, 0x3($a1)
    ori $v0, $zero, 0x28
    sb $v0, 0x7($a1)
    ori $v0, $zero, 0x6
    sb $v0, 0x1B($a1)
    ori $v0, $zero, 0x42
    sb $v0, 0x4($a1)
    ori $v0, $zero, 0x22
    sb $v0, 0x6($a1)
    ori $v0, $zero, 0x14
    sb $v0, 0x1D($a1)
    ori $v0, $zero, 0x10
    sb $v0, 0x1E($a1)
    ori $v0, $zero, 0x16
    sb $v0, 0x25($a1)
    ori $v0, $zero, 0x12
    sb $v0, 0x26($a1)
    ori $v0, $zero, 0x4
    sb $v0, 0x2C($a1)
    sb $v0, 0x2D($a1)
    sb $v0, 0x2E($a1)
    lbu $v0, 0x7($a1)
    ori $v1, $zero, 0x30
    sb $v1, 0x1F($a1)
    sb $v1, 0x1C($a1)
    lbu $v1, 0x1F($a1)
    ori $a0, $zero, 0x32
    sb $a0, 0x5($a1)
    sb $a0, 0x24($a1)
    ori $v0, $v0, 0x2
    ori $v1, $v1, 0x2
    sb $v0, 0x7($a1)
    addiu $v0, $t2, 0x60
    sb $v1, 0x1F($a1)
    swc2 $14, 0x0($v0)
    lui $v0, 0x1
    ori $v0, $v0, 0x1
    lui $a3, 0xFF
    ori $a3, $a3, 0xFFFF
    lw $v1, 0x5C($t2)
    lw $a0, 0x60($t2)
    addu $v0, $v1, $v0
    sw $v0, 0xC($a1)
    ori $v0, $zero, 0xFFFF
    addu $v0, $v1, $v0
    sw $v0, 0x10($a1)
    lui $v0, 0x2
    addu $v0, $v1, $v0
    sw $v1, 0x8($a1)
    sw $v0, 0x14($a1)
    sw $v1, 0x20($a1)
    sw $v0, 0x28($a1)
    sw $a0, 0x30($a1)
    lw $v0, 0x14($t2)
    lw $v1, 0x4($t2)
    lui $a2, 0xFF00
    srav $v0, $v0, $v1
    lw $v1, 0x0($t2)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x0($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v1, 0x14($t2)
    lw $v0, 0x4($t2)
    nop
    srav $v1, $v1, $v0
    lw $v0, 0x0($t2)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    and $a0, $a1, $a3
    and $v0, $v0, $a2
    or $v0, $v0, $a0
    sw $v0, 0x0($v1)
    lw $v0, 0x14($t2)
    lw $v1, 0x4($t2)
    nop
    srav $v0, $v0, $v1
    lw $v1, 0x0($t2)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lw $v1, 0x18($a1)
    lw $v0, 0x0($v0)
    and $v1, $v1, $a2
    and $v0, $v0, $a3
    or $v1, $v1, $v0
    sw $v1, 0x18($a1)
    lw $v1, 0x14($t2)
    lw $v0, 0x4($t2)
    nop
    srav $v1, $v1, $v0
    lw $v0, 0x0($t2)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lw $v0, 0x0($v1)
    and $t0, $t0, $a3
    and $v0, $v0, $a2
    or $v0, $v0, $t0
    sw $v0, 0x0($v1)
    sw $t1, 0x8($t2)
.L801B0618:
    jr $ra
     nop

# @routine m_beata 801B0620 MoveBetaEmbers
# WHAT IT DOES: Moves and draws all embers that burn.
# HOW: Each ember looks for the two wind points that are nearest to it, with the sum of the three differences for the distance. The wind of the
#      nearest and half of the other's, both divided by the ember's own weight, carry it on. While the battle is paused the embers are drawn, but
#      they do not move and do not burn down.
# Entry: the working memory. Exit: the place behind the last packet.
.section .text.MoveBetaEmbers, "ax", @progbits
.globl MoveBetaEmbers
MoveBetaEmbers:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    addu $a0, $s0, $zero
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    jal SetRotMatrix
     sw $s2, 0x18($sp)
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $s2, %hi(D_801DAD40)
    addiu $s2, $s2, %lo(D_801DAD40)
    addiu $s4, $s2, -0x2
    addiu $s3, $s2, -0x4
    addu $s0, $zero, $zero
.L801B066C:
    lui $at, %hi(beta_embers)
    addiu $at, $at, %lo(beta_embers)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B09BC
     lui $v0, 0x7FFF
    ori $v0, $v0, 0xFFFF
    addu $t1, $zero, $zero
    lh $t2, 0x0($s3)
    lh $t3, 0x0($s4)
    lh $t4, 0x0($s2)
    addu $a0, $zero, $zero
    sw $v0, 0x68($s1)
    sw $v0, 0x64($s1)
.L801B06A8:
    lui $at, %hi(beta_wind)
    addiu $at, $at, %lo(beta_wind)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    lw $v1, 0x64($s1)
    subu $t0, $t2, $v0
    lui $at, %hi(D_801C2C2E)
    addiu $at, $at, %lo(D_801C2C2E)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    bgez $t0, .L801B06DC
     nop
    subu $t0, $zero, $t0
.L801B06DC:
    subu $a3, $t3, $v0
    lui $at, %hi(D_801C2C30)
    addiu $at, $at, %lo(D_801C2C30)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    bgez $a3, .L801B06FC
     nop
    subu $a3, $zero, $a3
.L801B06FC:
    subu $a2, $t4, $v0
    bgez $a2, .L801B070C
     nop
    subu $a2, $zero, $a2
.L801B070C:
    addu $v0, $t0, $a3
    addu $t0, $v0, $a2
    slt $v0, $t0, $v1
    beq $v0, $zero, .L801B0748
     nop
    lw $v0, 0x68($s1)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801B0740
     nop
    lw $v0, 0x6C($s1)
    sw $v1, 0x68($s1)
    sw $v0, 0x70($s1)
.L801B0740:
    sw $t0, 0x64($s1)
    sw $t1, 0x6C($s1)
.L801B0748:
    addiu $t1, $t1, 0x1
    slti $v0, $t1, 0x10
    bne $v0, $zero, .L801B06A8
     addiu $a0, $a0, 0x10
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $at, %hi(D_801DAD54)
    addiu $at, $at, %lo(D_801DAD54)
    addu $at, $at, $s0
    lw $t1, 0x0($at)
    beq $v0, $zero, .L801B0784
     addu $a2, $zero, $zero
    addu $a3, $zero, $zero
    j .L801B0968
     addu $t0, $zero, $zero
.L801B0784:
    lw $a2, 0x6C($s1)
    nop
    sll $a2, $a2, 4
    lui $at, %hi(D_801C2C34)
    addiu $at, $at, %lo(D_801C2C34)
    addu $at, $at, $a2
    lh $t0, 0x0($at)
    nop
    div $zero, $t0, $t1
    bne $t1, $zero, .L801B07B4
     nop
    break 7
.L801B07B4:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B07CC
     lui $at, 0x8000
    bne $t0, $at, .L801B07CC
     nop
    break 6
.L801B07CC:
    mflo $t0
    lw $v1, 0x70($s1)
    nop
    sll $v1, $v1, 4
    lui $at, %hi(D_801C2C34)
    addiu $at, $at, %lo(D_801C2C34)
    addu $at, $at, $v1
    lhu $a1, 0x0($at)
    nop
    sll $a1, $a1, 16
    sra $a1, $a1, 17
    div $zero, $a1, $t1
    bne $t1, $zero, .L801B0808
     nop
    break 7
.L801B0808:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B0820
     lui $at, 0x8000
    bne $a1, $at, .L801B0820
     nop
    break 6
.L801B0820:
    mflo $a1
    lui $at, %hi(D_801C2C36)
    addiu $at, $at, %lo(D_801C2C36)
    addu $at, $at, $a2
    lh $a3, 0x0($at)
    nop
    div $zero, $a3, $t1
    bne $t1, $zero, .L801B0848
     nop
    break 7
.L801B0848:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B0860
     lui $at, 0x8000
    bne $a3, $at, .L801B0860
     nop
    break 6
.L801B0860:
    mflo $a3
    lui $at, %hi(D_801C2C36)
    addiu $at, $at, %lo(D_801C2C36)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    nop
    sll $a0, $a0, 16
    sra $a0, $a0, 17
    div $zero, $a0, $t1
    bne $t1, $zero, .L801B0890
     nop
    break 7
.L801B0890:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B08A8
     lui $at, 0x8000
    bne $a0, $at, .L801B08A8
     nop
    break 6
.L801B08A8:
    mflo $a0
    lui $at, %hi(D_801C2C38)
    addiu $at, $at, %lo(D_801C2C38)
    addu $at, $at, $a2
    lh $a2, 0x0($at)
    nop
    div $zero, $a2, $t1
    bne $t1, $zero, .L801B08D0
     nop
    break 7
.L801B08D0:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B08E8
     lui $at, 0x8000
    bne $a2, $at, .L801B08E8
     nop
    break 6
.L801B08E8:
    mflo $a2
    lui $at, %hi(D_801C2C38)
    addiu $at, $at, %lo(D_801C2C38)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    nop
    sll $v1, $v1, 16
    sra $v1, $v1, 17
    div $zero, $v1, $t1
    bne $t1, $zero, .L801B0918
     nop
    break 7
.L801B0918:
    addiu $at, $zero, -0x1
    bne $t1, $at, .L801B0930
     lui $at, 0x8000
    bne $v1, $at, .L801B0930
     nop
    break 6
.L801B0930:
    mflo $v1
    lui $at, %hi(beta_embers)
    addiu $at, $at, %lo(beta_embers)
    addu $at, $at, $s0
    lw $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(beta_embers)
    addiu $at, $at, %lo(beta_embers)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addu $t0, $t0, $a1
    addu $a3, $a3, $a0
    addu $a2, $a2, $v1
.L801B0968:
    addu $a0, $s1, $zero
    addu $v0, $t2, $t0
    sh $v0, 0x3C($s1)
    addu $v0, $t3, $a3
    sh $v0, 0x3E($s1)
    addu $v0, $t4, $a2
    lui $a2, %hi(D_801DAD3C)
    addiu $a2, $a2, %lo(D_801DAD3C)
    addiu $a1, $s1, 0x3C
    addu $a2, $s0, $a2
    jal DrawBetaEmber
     sh $v0, 0x40($s1)
    lhu $v0, 0x3C($s1)
    nop
    sh $v0, 0x0($s3)
    lhu $v0, 0x3E($s1)
    nop
    sh $v0, 0x0($s4)
    lhu $v0, 0x40($s1)
    nop
    sh $v0, 0x0($s2)
.L801B09BC:
    addiu $s2, $s2, 0x20
    addiu $s4, $s4, 0x20
    addiu $s3, $s3, 0x20
    lui $v0, %hi(D_801DBC40)
    addiu $v0, $v0, %lo(D_801DBC40)
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B066C
     addiu $s0, $s0, 0x20
    lw $v0, 0x8($s1)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_beata 801B0A04 PlaceBetaEmbers
# WHAT IT DOES: Gives every ember a place and a weight, and moves the wind points to the targets.
# HOW: The embers lie in a random place of a flat box around the middle of the targets, but not near the middle itself. None of them burns yet. The
#      weight comes from the last bits of the place. The wind points are measured from the middle in the program's data; each start adds the middle
#      to them, so the data is right for one use only.
# Entry: nothing; the middle of the targets is set. Exit: the embers and the wind points.
.section .text.PlaceBetaEmbers, "ax", @progbits
.globl PlaceBetaEmbers
PlaceBetaEmbers:
    addiu $sp, $sp, -0x38
    sw $s6, 0x28($sp)
    ori $s6, $zero, 0x1F40
    sw $fp, 0x30($sp)
    ori $fp, $zero, 0xBB8
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x1F40
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s7, 0x2C($sp)
    lui $s7, %hi(beta_center)
    addiu $s7, $s7, %lo(beta_center)
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s4, 0x20($sp)
    lui $s4, %hi(D_801DAD44)
    addiu $s4, $s4, %lo(D_801DAD44)
    sw $ra, 0x34($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L801B0A54:
    lui $at, %hi(beta_embers)
    addiu $at, $at, %lo(beta_embers)
    addu $at, $at, $s2
    sw $zero, 0x0($at)
    jal func_80042DA8
     nop
    div $zero, $v0, $s6
    bne $s6, $zero, .L801B0A7C
     nop
    break 7
.L801B0A7C:
    addiu $at, $zero, -0x1
    bne $s6, $at, .L801B0A94
     lui $at, 0x8000
    bne $v0, $at, .L801B0A94
     nop
    break 6
.L801B0A94:
    mfhi $v1
    lh $v0, 0x0($s7)
    nop
    addu $v0, $v0, $v1
    sra $v1, $s6, 1
    jal func_80042DA8
     subu $s1, $v0, $v1
    div $zero, $v0, $s5
    bne $s5, $zero, .L801B0AC0
     nop
    break 7
.L801B0AC0:
    addiu $at, $zero, -0x1
    bne $s5, $at, .L801B0AD8
     lui $at, 0x8000
    bne $v0, $at, .L801B0AD8
     nop
    break 6
.L801B0AD8:
    mfhi $v1
    lh $v0, 0x4($s7)
    nop
    addu $v0, $v0, $v1
    sra $v1, $s5, 1
    jal func_80042DA8
     subu $s0, $v0, $v1
    div $zero, $v0, $fp
    bne $fp, $zero, .L801B0B04
     nop
    break 7
.L801B0B04:
    addiu $at, $zero, -0x1
    bne $fp, $at, .L801B0B1C
     lui $at, 0x8000
    bne $v0, $at, .L801B0B1C
     nop
    break 6
.L801B0B1C:
    mfhi $v1
    blez $s1, .L801B0B3C
     subu $a0, $zero, $v1
    slti $v0, $s1, 0x320
    beq $v0, $zero, .L801B0B4C
     nop
    j .L801B0B4C
     addiu $s1, $s1, 0x320
.L801B0B3C:
    slti $v0, $s1, -0x31F
    bne $v0, $zero, .L801B0B4C
     nop
    addiu $s1, $s1, -0x320
.L801B0B4C:
    blez $s0, .L801B0B64
     slti $v0, $s0, 0x320
    beq $v0, $zero, .L801B0B74
     ori $v1, $zero, 0x3
    j .L801B0B74
     addiu $s0, $s0, 0x320
.L801B0B64:
    slti $v0, $s0, -0x31F
    bne $v0, $zero, .L801B0B74
     ori $v1, $zero, 0x3
    addiu $s0, $s0, -0x320
.L801B0B74:
    addiu $v0, $s4, 0xC
    lui $at, %hi(D_801DAD3C)
    addiu $at, $at, %lo(D_801DAD3C)
    addu $at, $at, $s2
    sh $s1, 0x0($at)
    lui $at, %hi(D_801DAD3E)
    addiu $at, $at, %lo(D_801DAD3E)
    addu $at, $at, $s2
    sh $a0, 0x0($at)
    lui $at, %hi(D_801DAD40)
    addiu $at, $at, %lo(D_801DAD40)
    addu $at, $at, $s2
    sh $s0, 0x0($at)
.L801B0BA8:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B0BA8
     addiu $v0, $v0, -0x4
    andi $v1, $s1, 0xF
    andi $v0, $s0, 0xF
    addiu $v0, $v0, 0x56
    addu $v1, $v1, $v0
    andi $v0, $a0, 0x3
    sll $v0, $v0, 4
    addu $v1, $v1, $v0
    lui $at, %hi(D_801DAD54)
    addiu $at, $at, %lo(D_801DAD54)
    addu $at, $at, $s2
    sw $v1, 0x0($at)
    addiu $s2, $s2, 0x20
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x78
    bne $v0, $zero, .L801B0A54
     addiu $s4, $s4, 0x20
    addu $s3, $zero, $zero
    lui $a3, %hi(beta_center)
    addiu $a3, $a3, %lo(beta_center)
    lui $a0, %hi(D_801C2C30)
    addiu $a0, $a0, %lo(D_801C2C30)
    addiu $a2, $a0, -0x2
    addiu $a1, $a0, -0x4
.L801B0C14:
    lhu $v0, 0x0($a1)
    lhu $v1, 0x0($a3)
    addiu $s3, $s3, 0x1
    addu $v0, $v0, $v1
    sh $v0, 0x0($a1)
    lhu $v0, 0x0($a2)
    lhu $v1, 0x2($a3)
    addiu $a1, $a1, 0x10
    addu $v0, $v0, $v1
    sh $v0, 0x0($a2)
    lhu $v0, 0x0($a0)
    lhu $v1, 0x4($a3)
    addiu $a2, $a2, 0x10
    addu $v0, $v0, $v1
    sh $v0, 0x0($a0)
    slti $v0, $s3, 0x10
    bne $v0, $zero, .L801B0C14
     addiu $a0, $a0, 0x10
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

# @routine m_beata 801B0C90 RunBetaEmbers
# WHAT IT DOES: Draws the embers and lights them.
# HOW: Ten embers begin to burn in each of the first 12 frames, for 34 to 41 frames each. The task ends after frame 54. While the battle is paused
#      the embers are drawn but no new ones are lit.
# Entry: nothing; the running task counts the embers that are lit. Exit: the packet pointer moves on.
.section .text.RunBetaEmbers, "ax", @progbits
.globl RunBetaEmbers
RunBetaEmbers:
    ori $v0, $zero, 0x2
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lui $v1, %hi(beta_packet_pointer)
    lw $v1, %lo(beta_packet_pointer)($v1)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    addiu $v0, $v0, 0x70
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    lui $at, %hi(D_1F800008)
    sw $v1, %lo(D_1F800008)($at)
    lui $a2, %hi(battle_camera_matrix)
    addiu $a2, $a2, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x1C
    lw $v1, 0x0($a2)
    lw $a0, 0x4($a2)
    sw $v1, 0x0($a1)
    sw $a0, 0x4($a1)
    lw $v1, 0x8($a2)
    lw $a0, 0xC($a2)
    sw $v1, 0x8($a1)
    sw $a0, 0xC($a1)
    lw $v1, 0x10($a2)
    lw $a0, 0x14($a2)
    sw $v1, 0x10($a1)
    sw $a0, 0x14($a1)
    lw $v1, 0x18($a2)
    lw $a0, 0x1C($a2)
    sw $v1, 0x18($a1)
    sw $a0, 0x1C($a1)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, 0x1F80
    sll $v0, $v0, 5
    jal MoveBetaEmbers
     addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    lui $at, %hi(beta_packet_pointer)
    sw $v0, %lo(beta_packet_pointer)($at)
    slti $v1, $v1, 0x36
    bne $v1, $zero, .L801B0D64
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0D64:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0E08
     nop
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0xC
    beq $v0, $zero, .L801B0DF8
     nop
    lh $v1, 0x12($s1)
    nop
    addiu $s2, $v1, 0xA
    slt $v0, $v1, $s2
    beq $v0, $zero, .L801B0DF4
     nop
    sll $s0, $v1, 5
    sll $s3, $s2, 5
.L801B0DAC:
    jal func_80042DA8
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B0DC8
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B0DC8:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x22
    lui $at, %hi(beta_embers)
    addiu $at, $at, %lo(beta_embers)
    addu $at, $at, $s0
    sw $v0, 0x0($at)
    addiu $s0, $s0, 0x20
    slt $v0, $s0, $s3
    bne $v0, $zero, .L801B0DAC
     nop
.L801B0DF4:
    sh $s2, 0x12($s1)
.L801B0DF8:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B0E08:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_beata 801B0E28 RunBeta
# WHAT IT DOES: Runs Beta frame by frame.
# HOW: The screen goes white in the first 10 frames. Frame 14 brings it back and starts the two walls, which turn at different speeds, and the
#      embers. The stage goes to black from there to frame 34 and comes back from frame 64 on. Frame 60 tells the battle of the hits, frame 72 ends
#      the task. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the middle of the targets and how far the fire reaches. Exit: nothing.
.section .text.RunBeta, "ax", @progbits
.globl RunBeta
RunBeta:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    lui $s0, %hi(effect_tasks)
    addiu $s0, $s0, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B10C0
     addu $s1, $v0, $s0
    lh $v0, 0x2($s1)
    nop
    bne $v0, $zero, .L801B0E78
     nop
    jal FadeScreenToWhite
     ori $a0, $zero, 0xA
.L801B0E78:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0xE
    bne $v1, $v0, .L801B0F9C
     nop
    jal FadeScreenFromWhite
     ori $a0, $zero, 0x24
    lui $a0, %hi(DrawBetaFirstModel)
    addiu $a0, $a0, %lo(DrawBetaFirstModel)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x7728
    addiu $v0, $zero, -0x10
    sh $zero, 0xC($a2)
    sh $v0, 0xE($a2)
    lh $v1, 0x10($s1)
    ori $a0, $a0, 0x773
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a0, %hi(DrawBetaSecondModel)
    addiu $a0, $a0, %lo(DrawBetaSecondModel)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 10
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    lwl $v0, 0x7($s1)
    lwr $v0, 0x4($s1)
    lwl $v1, 0xB($s1)
    lwr $v1, 0x8($s1)
    swl $v0, 0x7($a2)
    swr $v0, 0x4($a2)
    swl $v1, 0xB($a2)
    swr $v1, 0x8($a2)
    lui $a0, 0x1B4E
    addiu $v0, $zero, -0x9C4
    sh $v0, 0x6($a2)
    addiu $v0, $zero, -0xC
    sh $zero, 0xC($a2)
    sh $v0, 0xE($a2)
    lh $v1, 0x10($s1)
    ori $a0, $a0, 0x81B5
    sll $v1, $v1, 12
    mult $v1, $a0
    lui $a0, %hi(RunBetaEmbers)
    addiu $a0, $a0, %lo(RunBetaEmbers)
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 8
    subu $v0, $v0, $v1
    jal StartEffectTask
     sh $v0, 0x10($a2)
    sll $v0, $v0, 5
    addu $a2, $v0, $s0
    sh $zero, 0x12($a2)
    lui $at, %hi(stage_colour_blue)
    sb $zero, %lo(stage_colour_blue)($at)
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
.L801B0F9C:
    lhu $v1, 0x2($s1)
    nop
    addiu $v0, $v1, -0xE
    sltiu $v0, $v0, 0x14
    beq $v0, $zero, .L801B0FF4
     sll $v1, $v1, 16
    sra $v1, $v1, 16
    addiu $v1, $v1, -0xE
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v1, $v0, 4
    addu $v0, $v0, $v1
    sll $v1, $v0, 2
    lui $at, %hi(beta_stage_level)
    sh $v1, %lo(beta_stage_level)($at)
    sll $v0, $v0, 18
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1001
    bne $v0, $zero, .L801B0FF4
     ori $v0, $zero, 0x1000
    lui $at, %hi(beta_stage_level)
    sh $v0, %lo(beta_stage_level)($at)
.L801B0FF4:
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x40
    bne $v0, $zero, .L801B103C
     ori $v0, $zero, 0x3C
    addiu $v1, $v1, -0x40
    sll $v1, $v1, 9
    ori $v0, $zero, 0x1000
    subu $v0, $v0, $v1
    lui $at, %hi(beta_stage_level)
    sh $v0, %lo(beta_stage_level)($at)
    sll $v0, $v0, 16
    bgez $v0, .L801B1034
     nop
    lui $at, %hi(beta_stage_level)
    sh $zero, %lo(beta_stage_level)($at)
.L801B1034:
    lh $v1, 0x2($s1)
    ori $v0, $zero, 0x3C
.L801B103C:
    bne $v1, $v0, .L801B107C
     nop
    addu $s0, $zero, $zero
    ori $s2, $zero, 0x1
.L801B104C:
    lui $v1, %hi(beta_targets)
    lw $v1, %lo(beta_targets)($v1)
    sllv $v0, $s2, $s0
    and $v0, $v0, $v1
    beq $v0, $zero, .L801B106C
     nop
    jal ShowTargetHit
     addu $a0, $s0, $zero
.L801B106C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801B104C
     nop
.L801B107C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x48
    bne $v0, $zero, .L801B109C
     addiu $v0, $zero, -0x1
    lui $at, %hi(beta_stage_level)
    sh $zero, %lo(beta_stage_level)($at)
    sh $v0, 0x0($s1)
.L801B109C:
    lui $v0, %hi(beta_stage_level)
    lhu $v0, %lo(beta_stage_level)($v0)
    nop
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B10C0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_beata 801B10DC SetUpBeta
# WHAT IT DOES: Prepares Beta.
# HOW: A task that lives for one frame. It starts the timetable in the middle of the targets and lays out the embers there.
# Entry: nothing. Exit: the middle of the targets in the effect's global.
.section .text.SetUpBeta, "ax", @progbits
.globl SetUpBeta
SetUpBeta:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(RunBeta)
    addiu $a0, $a0, %lo(RunBeta)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal StartEffectTask
     nop
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $s0, $v0, 5
    addu $s0, $s0, $v1
    lui $a0, %hi(beta_targets)
    lw $a0, %lo(beta_targets)($a0)
    jal GetTargetsCentre
     addiu $a1, $s0, 0x4
    ori $v0, $zero, 0xF00
    sh $v0, 0x10($s0)
    lui $a1, %hi(beta_center)
    addiu $a1, $a1, %lo(beta_center)
    lwl $v0, 0x7($s0)
    lwr $v0, 0x4($s0)
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    swl $v0, 0x3($a1)
    swr $v0, 0x0($a1)
    swl $v1, 0x7($a1)
    swr $v1, 0x4($a1)
    jal PlaceBetaEmbers
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_beata 801B1184 BeginBeta
# WHAT IT DOES: Starts Beta.
# HOW: Starts the task for the drawing memory, loads the textures, starts the task that prepares the effect, and plays the sound from the direction
#      of the targets.
# Entry: the targets as bits. Exit: the targets in the effect's global.
.section .text.BeginBeta, "ax", @progbits
.globl BeginBeta
BeginBeta:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(BetaPacketBufferTask)
    addiu $a0, $a0, %lo(BetaPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(beta_textures)
    addiu $a0, $a0, %lo(beta_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(beta_packet_task)
    sw $v0, %lo(beta_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpBeta)
    addiu $a0, $a0, %lo(SetUpBeta)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    lui $at, %hi(beta_targets)
    sw $a0, %lo(beta_targets)($at)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x8C
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
