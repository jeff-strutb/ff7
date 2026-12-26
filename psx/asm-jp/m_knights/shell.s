# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_knights 801BC99C DrawKnightsActor
# WHAT IT DOES: Draws an actor into an order table of the summon's own.
# HOW: Draws the model at each bone with the matrix the battle left there. An actor that is not present is left out.
# Entry: the actor, the order table, the shift, the place for the packets. Exit: the place behind the last packet.
.section .text.DrawKnightsActor, "ax", @progbits
.globl DrawKnightsActor
DrawKnightsActor:
    addiu $sp, $sp, -0x50
    sw $s7, 0x44($sp)
    addu $s7, $a1, $zero
    sw $fp, 0x48($sp)
    addu $fp, $a2, $zero
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $v1, %hi(battleModels)
    addiu $v1, $v1, %lo(battleModels)
    sw $s2, 0x30($sp)
    addu $s2, $v0, $v1
    sw $ra, 0x4C($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s1, 0x2C($sp)
    sw $s0, 0x28($sp)
    lbu $v0, 0x25($s2)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801BCACC
     addu $s5, $a3, $zero
    lh $v0, 0x10($s2)
    nop
    blez $v0, .L801BCACC
     addu $s3, $zero, $zero
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $s6, $v0, 2
    ori $s4, $zero, 0x174
    addu $s1, $s2, $zero
.L801BCA38:
    lw $v0, 0x78($s1)
    nop
    beq $v0, $zero, .L801BCAB4
     nop
    addu $s0, $s2, $s4
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $sp, 0x10
    lw $v0, 0x78($s1)
    addu $a1, $s7, $zero
    sw $v0, 0x10($sp)
    addu $v0, $s2, $s3
    lbu $v0, 0x3F($v0)
    addu $a2, $fp, $zero
    ori $v0, $v0, 0x90
    sw $v0, 0x14($sp)
    lui $at, %hi(actor_texture_scrolls)
    addiu $at, $at, %lo(actor_texture_scrolls)
    addu $at, $at, $s6
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x20
    sh $zero, 0x1A($sp)
    sh $v0, 0x1C($sp)
    sh $v1, 0x18($sp)
    lhu $v0, 0x16($s2)
    addu $a3, $s5, $zero
    jal DrawEffectModel
     sh $v0, 0x1E($sp)
    addu $s5, $v0, $zero
.L801BCAB4:
    addiu $s4, $s4, 0x34
    lh $v0, 0x10($s2)
    addiu $s3, $s3, 0x1
    slt $v0, $s3, $v0
    bne $v0, $zero, .L801BCA38
     addiu $s1, $s1, 0x4
.L801BCACC:
    addu $v0, $s5, $zero
    lw $ra, 0x4C($sp)
    lw $fp, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @routine m_knights 801BCB04 BuildKnightsShell
# WHAT IT DOES: Takes the shell's model apart into pieces.
# HOW: Each face becomes a piece with its middle, the row it is in, a step along the way it faces at a random speed, and a random turn. Before a
#      face's direction is brought to length one it is halved until each part is within 0x4000.
# Entry: nothing. Exit: the pieces; their colours are full white.
.section .text.BuildKnightsShell, "ax", @progbits
.globl BuildKnightsShell
BuildKnightsShell:
    addiu $sp, $sp, -0x68
    lui $v0, %hi(shell_memory)
    addiu $v0, $v0, %lo(shell_memory)
    sw $s2, 0x50($sp)
    addu $s2, $v0, $zero
    addiu $v0, $s2, 0x2AA8
    lui $at, %hi(shell_matrices)
    sw $v0, %lo(shell_matrices)($at)
    addiu $v0, $s2, 0x4CC8
    lui $at, %hi(shell_colours)
    sw $v0, %lo(shell_colours)($at)
    addiu $v0, $s2, 0x510C
    lui $at, %hi(shell_depths)
    sw $v0, %lo(shell_depths)($at)
    lui $v0, %hi(shell_mesh)
    lw $v0, %lo(shell_mesh)($v0)
    sw $s3, 0x54($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x5C($sp)
    lui $s5, %hi(D_801C76B4)
    addiu $s5, $s5, %lo(D_801C76B4)
    sw $ra, 0x64($sp)
    sw $s6, 0x60($sp)
    sw $s4, 0x58($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    lui $at, %hi(shell_pieces)
    sw $s2, %lo(shell_pieces)($at)
    addu $s1, $v0, $s5
    lh $s6, 0x0($s1)
    nop
    blez $s6, .L801BCEF0
     addiu $s1, $s1, 0x4
    lui $s4, 0x5555
    ori $s4, $s4, 0x5556
    addiu $s0, $s2, 0x4
.L801BCB94:
    lh $a2, 0x0($s1)
    lh $a1, 0x2($s1)
    lh $a3, 0x4($s1)
    addu $a2, $s5, $a2
    addu $a1, $s5, $a1
    addu $a3, $s5, $a3
    lh $v1, 0x0($a2)
    lh $v0, 0x0($a1)
    lh $a0, 0x0($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x4($s0)
    lh $v1, 0x2($a2)
    lh $v0, 0x2($a1)
    lh $a0, 0x2($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x6($s0)
    lh $v1, 0x4($a2)
    lh $v0, 0x4($a1)
    lh $a0, 0x4($a3)
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    mult $v1, $s4
    sra $v1, $v1, 31
    mfhi $v0
    subu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lh $v0, 0x0($a2)
    lh $v1, 0x0($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($a2)
    lh $v1, 0x2($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($a2)
    lh $v1, 0x4($a1)
    nop
    subu $v0, $v0, $v1
    sw $v0, 0x18($sp)
    lh $v0, 0x0($a1)
    lh $v1, 0x0($a3)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x20($sp)
    lh $v0, 0x2($a1)
    lh $v1, 0x2($a3)
    addiu $a2, $sp, 0x30
    subu $v0, $v0, $v1
    sw $v0, 0x24($sp)
    lh $v0, 0x4($a1)
    lh $v1, 0x4($a3)
    addiu $a1, $sp, 0x20
    subu $v0, $v0, $v1
    jal OuterProduct0
     sw $v0, 0x28($sp)
    lw $v0, 0x30($sp)
    ori $v1, $zero, 0x8000
    addiu $v0, $v0, 0x4000
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L801BCCEC
     ori $a1, $zero, 0x8000
    lw $v0, 0x34($sp)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $v1, $v0
    bne $v0, $zero, .L801BCCEC
     nop
    lw $v0, 0x38($sp)
    nop
    addiu $v0, $v0, 0x4000
    sltu $v0, $v1, $v0
    beq $v0, $zero, .L801BCD3C
     addiu $a0, $sp, 0x30
.L801BCCE8:
    ori $a1, $zero, 0x8000
.L801BCCEC:
    lw $v0, 0x30($sp)
    lw $v1, 0x34($sp)
    lw $a0, 0x38($sp)
    sra $v0, $v0, 1
    sra $v1, $v1, 1
    sra $a0, $a0, 1
    sw $v0, 0x30($sp)
    addiu $v0, $v0, 0x4000
    sltu $v0, $a1, $v0
    sw $v1, 0x34($sp)
    bne $v0, $zero, .L801BCCE8
     sw $a0, 0x38($sp)
    addiu $v0, $v1, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801BCCE8
     addiu $v0, $a0, 0x4000
    sltu $v0, $a1, $v0
    bne $v0, $zero, .L801BCCEC
     ori $a1, $zero, 0x8000
    addiu $a0, $sp, 0x30
.L801BCD3C:
    jal func_80039EC4
     addu $a1, $a0, $zero
    jal func_80042BE0
     nop
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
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
    lw $v1, 0x30($sp)
    addiu $v0, $v0, 0x3E8
    mult $v0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xC($s0)
    lw $v1, 0x34($sp)
    nop
    mult $v0, $v1
    mflo $v1
    sra $v1, $v1, 12
    sh $v1, 0xE($s0)
    lw $v1, 0x38($sp)
    nop
    mult $v0, $v1
    lh $a0, 0x6($s0)
    nop
    addiu $a0, $a0, 0x300C
    mflo $v0
    lui $v1, 0x214D
    ori $v1, $v1, 0x215
    mult $a0, $v1
    sra $v0, $v0, 12
    sra $a0, $a0, 31
    sh $v0, 0x10($s0)
    ori $v0, $zero, 0x19
    mfhi $v1
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    subu $v0, $v0, $v1
    sh $v0, 0x0($s2)
    sh $zero, 0x14($s0)
    sh $zero, 0x16($s0)
    jal func_80042BE0
     sh $zero, 0x18($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BCE20
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801BCE20:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x8
    jal func_80042BE0
     sh $v0, 0x1C($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BCE48
     sra $v0, $v0, 4
    addiu $v0, $v1, 0xF
    sra $v0, $v0, 4
.L801BCE48:
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x8
    jal func_80042BE0
     sh $v0, 0x1E($s0)
    addu $v1, $v0, $zero
    bgez $v1, .L801BCE6C
     addiu $s2, $s2, 0x28
    addiu $v0, $v1, 0xF
.L801BCE6C:
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x8
    sh $v0, 0x20($s0)
    ori $v0, $zero, 0x1000
    jal func_80042BE0
     sh $v0, -0x2($s0)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addiu $s1, $s1, 0x10
    lui $a2, 0x22FF
    ori $a2, $a2, 0xFFFF
    sll $a1, $s3, 2
    addiu $s3, $s3, 0x1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x4
    sh $v0, 0x0($s0)
    lui $v0, %hi(shell_colours)
    lw $v0, %lo(shell_colours)($v0)
    addiu $s0, $s0, 0x28
    addu $a1, $a1, $v0
    slt $v0, $s3, $s6
    bne $v0, $zero, .L801BCB94
     sw $a2, 0x0($a1)
.L801BCEF0:
    lw $ra, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x68
    jr $ra
     nop

# @routine m_knights 801BCF1C ThinKnightsShell
# WHAT IT DOES: Lets a wave of turning pieces run over the shell while it still stands.
# HOW: The pieces in the five rows from the given one on turn on and lose some height. Then every piece gets its matrix.
# Entry: the shell's matrix, the first of the rows. Exit: the pieces' matrices.
.section .text.ThinKnightsShell, "ax", @progbits
.globl ThinKnightsShell
ThinKnightsShell:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    lui $s1, %hi(shell_pieces)
    lw $s1, %lo(shell_pieces)($s1)
    sw $s2, 0x18($sp)
    lui $s2, %hi(shell_matrices)
    lw $s2, %lo(shell_matrices)($s2)
    sw $s5, 0x24($sp)
    addu $s5, $a0, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a1, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x28($sp)
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x2
.L801BCF5C:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BCFD4
     addiu $s3, $s3, 0x1
    lh $v1, 0x0($s1)
    nop
    slt $v0, $v1, $s4
    bne $v0, $zero, .L801BCFD8
     addiu $a0, $s1, 0x18
    addiu $v0, $s4, 0x5
    slt $v0, $v1, $v0
    beq $v0, $zero, .L801BCFD8
     nop
    lhu $v0, 0x16($s0)
    lhu $a0, 0x1E($s0)
    lhu $v1, 0x18($s0)
    lhu $a1, 0x20($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x16($s0)
    lhu $v0, 0x1A($s0)
    lhu $a0, 0x22($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x18($s0)
    lhu $v1, 0x0($s0)
    lhu $a1, 0x2($s0)
    addu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v0, 0x1A($s0)
    sh $v1, 0x0($s0)
.L801BCFD4:
    addiu $a0, $s1, 0x18
.L801BCFD8:
    lui $a1, %hi(shell_wave_work)
    lw $a1, %lo(shell_wave_work)($a1)
    addiu $s1, $s1, 0x28
    jal RotMatrix
     addiu $a1, $a1, 0x10
    lui $a1, %hi(shell_wave_work)
    lw $a1, %lo(shell_wave_work)($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x8($s0)
    addiu $a0, $a1, 0x10
    sw $v0, 0x28($a1)
    lh $v1, 0xA($s0)
    ori $v0, $zero, 0x1000
    sw $v0, 0x4($a1)
    sw $v0, 0x0($a1)
    sw $v1, 0x2C($a1)
    lh $v0, 0x0($s0)
    addiu $s0, $s0, 0x28
    jal ScaleMatrix
     sw $v0, 0x8($a1)
    addu $a0, $s5, $zero
    addu $a2, $s2, $zero
    lui $a1, %hi(shell_wave_work)
    lw $a1, %lo(shell_wave_work)($a1)
    addiu $s2, $s2, 0x20
    jal CompMatrix
     addiu $a1, $a1, 0x10
    slti $v0, $s3, 0x111
    bne $v0, $zero, .L801BCF5C
     nop
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine m_knights 801BD080 ScatterKnightsShell
# WHAT IT DOES: Lets the pieces of the shell fly off, row after row.
# HOW: A row starts one frame after the one before. A piece's step shrinks to 15 sixteenths in each frame and gets 10 more upwards, and its
#      colour falls from white to black in thirty frames. Then every piece gets its matrix.
# Entry: the shell's matrix, the frame, the size of the pieces. Exit: the pieces' matrices and colours.
.section .text.ScatterKnightsShell, "ax", @progbits
.globl ScatterKnightsShell
ScatterKnightsShell:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    lui $s1, %hi(shell_pieces)
    lw $s1, %lo(shell_pieces)($s1)
    sw $s3, 0x1C($sp)
    lui $s3, %hi(shell_matrices)
    lw $s3, %lo(shell_matrices)($s3)
    sw $s6, 0x28($sp)
    addu $s6, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s0, 0x10($sp)
    addiu $s0, $s1, 0x2
.L801BD0C8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801BD208
     ori $v0, $zero, 0x19
    lh $v1, 0x0($s1)
    nop
    subu $v0, $v0, $v1
    slt $v0, $v0, $s5
    beq $v0, $zero, .L801BD208
     nop
    lhu $v0, 0x6($s0)
    lhu $a0, 0xE($s0)
    lhu $v1, 0x8($s0)
    lhu $a1, 0x10($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x6($s0)
    lhu $v0, 0xA($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x8($s0)
    lhu $v1, 0x12($s0)
    lh $a0, 0xE($s0)
    lhu $a1, 0x22($s0)
    addu $v0, $v0, $v1
    sh $v0, 0xA($s0)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0x10($s0)
    lhu $a0, 0x1E($s0)
    sra $v0, $v0, 4
    sh $v0, 0xE($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    lh $v1, 0x12($s0)
    addiu $v0, $v0, -0xA
    sh $v0, 0x10($s0)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lhu $v1, 0x16($s0)
    sra $v0, $v0, 4
    sh $v0, 0x12($s0)
    lhu $v0, 0x18($s0)
    addu $v1, $v1, $a0
    lhu $a0, 0x20($s0)
    sh $v1, 0x16($s0)
    lhu $v1, 0x1A($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v0, 0x18($s0)
    sh $v1, 0x1A($s0)
    lh $v1, 0x0($s1)
    addiu $v0, $s5, -0x19
    addu $v1, $v0, $v1
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801BD1F0
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 8
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    ori $v1, $zero, 0xFF
    subu $a0, $v1, $v0
    sll $v1, $a0, 8
    lui $v0, 0x2200
    or $v1, $v1, $v0
    or $v1, $a0, $v1
    sll $v0, $a0, 16
    j .L801BD1F4
     or $a0, $v1, $v0
.L801BD1F0:
    lui $a0, 0x2200
.L801BD1F4:
    lui $v1, %hi(shell_colours)
    lw $v1, %lo(shell_colours)($v1)
    sll $v0, $s2, 2
    addu $v0, $v0, $v1
    sw $a0, 0x0($v0)
.L801BD208:
    lui $a1, %hi(shell_scatter_work)
    lw $a1, %lo(shell_scatter_work)($a1)
    addiu $a0, $s1, 0x18
    jal RotMatrix
     addiu $a1, $a1, 0x10
    lui $a1, %hi(shell_scatter_work)
    lw $a1, %lo(shell_scatter_work)($a1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x24($a1)
    lh $v0, 0x8($s0)
    nop
    sw $v0, 0x28($a1)
    lh $v0, 0xA($s0)
    nop
    sw $v0, 0x2C($a1)
    lh $v0, 0x0($s0)
    nop
    mult $v0, $s4
    addiu $s1, $s1, 0x28
    addiu $s2, $s2, 0x1
    addiu $a0, $a1, 0x10
    addiu $s0, $s0, 0x28
    sw $s4, 0x4($a1)
    sw $s4, 0x8($a1)
    mflo $v0
    sra $v0, $v0, 12
    jal ScaleMatrix
     sw $v0, 0x0($a1)
    addu $a0, $s6, $zero
    addu $a2, $s3, $zero
    lui $a1, %hi(shell_scatter_work)
    lw $a1, %lo(shell_scatter_work)($a1)
    addiu $s3, $s3, 0x20
    jal CompMatrix
     addiu $a1, $a1, 0x10
    slti $v0, $s2, 0x111
    bne $v0, $zero, .L801BD0C8
     nop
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

# @routine m_knights 801BD2D0 RunKnightsShell
# WHAT IT DOES: Runs the shell at the end of the summon.
# HOW: The summon draws everything in an order table of its own: the actors that stand in the summon, the shell's pieces, and a grey picture-wide
#      tile. For thirty frames the wave runs over the shell; for 45 its pieces fly off while the tile goes from grey to black. The whole table is
#      then put into the battle's.
# Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
.section .text.RunKnightsShell, "ax", @progbits
.globl RunKnightsShell
RunKnightsShell:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s3, $v0, $v1
    lh $v0, 0x2($s3)
    nop
    bne $v0, $zero, .L801BD318
     addu $s0, $zero, $zero
    jal BuildKnightsShell
     nop
.L801BD318:
    ori $a1, $zero, 0x1000
    addu $s1, $zero, $zero
    lui $a0, %hi(shell_side)
    lw $a0, %lo(shell_side)($a0)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    sll $a0, $a0, 14
    jal ClearOTagR
     addu $a0, $a0, $v0
.L801BD33C:
    lui $v0, %hi(knights_moved_targets)
    lh $v0, %lo(knights_moved_targets)($v0)
    nop
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801BD3C8
     nop
    lui $at, %hi(D_80151D05)
    addiu $at, $at, %lo(D_80151D05)
    addu $at, $at, $s1
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L801BD3C8
     nop
    lui $at, %hi(knights_actor_flags)
    addiu $at, $at, %lo(knights_actor_flags)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x46
    bne $v0, $zero, .L801BD3C8
     addu $a0, $s0, $zero
    ori $a2, $zero, 0xC
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $a1, %hi(shell_side)
    lw $a1, %lo(shell_side)($a1)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    sll $a1, $a1, 14
    jal DrawKnightsActor
     addu $a1, $a1, $v0
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801BD3C8:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L801BD33C
     addiu $s1, $s1, 0xB9C
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    ori $v0, $zero, 0x400
    addiu $a1, $a0, 0x18
    sh $zero, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrixYXZ
     sh $zero, 0x4($a0)
    lui $a0, %hi(knights_view)
    addiu $a0, $a0, %lo(knights_view)
    lui $v1, %hi(shell_work)
    lw $v1, %lo(shell_work)($v1)
    addiu $v0, $zero, -0x7D0
    addiu $a1, $v1, 0x18
    addu $a2, $a1, $zero
    sw $zero, 0x34($v1)
    sw $zero, 0x2C($v1)
    jal CompMatrix
     sw $v0, 0x30($v1)
    lh $s2, 0x2($s3)
    nop
    slti $v0, $s2, 0x1E
    beq $v0, $zero, .L801BD474
     addu $a1, $s2, $zero
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    jal ThinKnightsShell
     addiu $a0, $a0, 0x18
    lui $v1, 0x6280
    lui $v0, %hi(shell_side)
    lw $v0, %lo(shell_side)($v0)
    ori $v1, $v1, 0x8080
    sll $v0, $v0, 4
    lui $at, %hi(D_801ED100)
    addiu $at, $at, %lo(D_801ED100)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    j .L801BD5D0
     ori $a1, $zero, 0x20
.L801BD474:
    addiu $s2, $s2, -0x1E
    slti $v0, $s2, 0x2D
    beq $v0, $zero, .L801BD5D0
     ori $a1, $zero, 0x20
    bne $s2, $zero, .L801BD548
     lui $v1, 0xB60B
    addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801BD494:
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    lui $v0, %hi(shell_pieces)
    lw $v0, %lo(shell_pieces)($v0)
    addu $a0, $v1, $zero
    bgez $v1, .L801BD4B8
     addu $a1, $s1, $v0
    addiu $a0, $v1, 0x1FF
.L801BD4B8:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal func_80042BE0
     sh $v0, 0x20($a1)
    addu $v1, $v0, $zero
    lui $v0, %hi(shell_pieces)
    lw $v0, %lo(shell_pieces)($v0)
    addu $a0, $v1, $zero
    bgez $v1, .L801BD4EC
     addu $a1, $s1, $v0
    addiu $a0, $v1, 0x1FF
.L801BD4EC:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    jal func_80042BE0
     sh $v0, 0x22($a1)
    addu $v1, $v0, $zero
    lui $v0, %hi(shell_pieces)
    lw $v0, %lo(shell_pieces)($v0)
    addu $a0, $v1, $zero
    bgez $v1, .L801BD520
     addu $a1, $s1, $v0
    addiu $a0, $v1, 0x1FF
.L801BD520:
    sra $v0, $a0, 9
    sll $v0, $v0, 9
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x100
    sh $v0, 0x24($a1)
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x111
    bne $v0, $zero, .L801BD494
     addiu $s1, $s1, 0x28
    lui $v1, 0xB60B
.L801BD548:
    ori $v1, $v1, 0x60B7
    sll $v0, $s2, 12
    mult $v0, $v1
    addu $a1, $s2, $zero
    lui $a0, %hi(shell_work)
    lw $a0, %lo(shell_work)($a0)
    ori $a2, $zero, 0x1000
    addiu $a0, $a0, 0x18
    mfhi $s0
    addu $s0, $s0, $v0
    sra $s0, $s0, 5
    sra $v0, $v0, 31
    jal ScatterKnightsShell
     subu $s0, $s0, $v0
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $s0
    srl $v1, $v1, 5
    lui $a0, %hi(shell_side)
    lw $a0, %lo(shell_side)($a0)
    lui $v0, %hi(shell_tiles)
    addiu $v0, $v0, %lo(shell_tiles)
    sll $a0, $a0, 4
    addu $v0, $a0, $v0
    sb $v1, 0x6($v0)
    sb $v1, 0x5($v0)
    ori $v0, $zero, 0x2C
    lui $at, %hi(D_801ED100)
    addiu $at, $at, %lo(D_801ED100)
    addu $at, $at, $a0
    sb $v1, 0x0($at)
    bne $s2, $v0, .L801BD5CC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801BD5CC:
    ori $a1, $zero, 0x20
.L801BD5D0:
    lui $a0, %hi(shell_side)
    lw $a0, %lo(shell_side)($a0)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    sll $a0, $a0, 14
    addu $a0, $a0, $v0
    jal ChangeTexturePage
     addiu $a0, $a0, 0x3FF8
    lui $a0, %hi(shell_request)
    addiu $a0, $a0, %lo(shell_request)
    addu $a2, $zero, $zero
    lui $a1, %hi(shell_side)
    lw $a1, %lo(shell_side)($a1)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    lui $v1, %hi(shell_colours)
    lw $v1, %lo(shell_colours)($v1)
    sll $a1, $a1, 14
    addu $a1, $a1, $v0
    lui $v0, %hi(shell_matrices)
    lw $v0, %lo(shell_matrices)($v0)
    addiu $a1, $a1, 0x3FF8
    sw $v1, 0x14($sp)
    jal DrawKnightsShellPieces
     sw $v0, 0x10($sp)
    lui $a0, %hi(shell_side)
    lw $a0, %lo(shell_side)($a0)
    ori $a1, $zero, 0x40
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    sll $a0, $a0, 14
    addu $a0, $a0, $v0
    jal ChangeTexturePage
     addiu $a0, $a0, 0x3FF8
    lui $a1, %hi(shell_tiles)
    addiu $a1, $a1, %lo(shell_tiles)
    lui $v0, %hi(shell_side)
    lw $v0, %lo(shell_side)($v0)
    lui $v1, %hi(shell_depths)
    lw $v1, %lo(shell_depths)($v1)
    sll $a0, $v0, 14
    addu $a0, $a0, $v1
    addiu $a0, $a0, 0x3FF8
    sll $v0, $v0, 4
    jal AddPrim
     addu $a1, $v0, $a1
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a2, %hi(shell_side)
    lw $a2, %lo(shell_side)($a2)
    lui $v0, %hi(shell_depths)
    lw $v0, %lo(shell_depths)($v0)
    addiu $a0, $a0, 0x74
    sll $a2, $a2, 14
    addu $a2, $a2, $v0
    jal AddPrims
     addiu $a1, $a2, 0x3FFC
    lui $v0, %hi(shell_side)
    lw $v0, %lo(shell_side)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    xori $v0, $v0, 0x1
    lui $at, %hi(shell_side)
    sw $v0, %lo(shell_side)($at)
    bne $v1, $zero, .L801BD6F8
     nop
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
.L801BD6F8:
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
