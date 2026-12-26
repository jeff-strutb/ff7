# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_antlion 801B3708 DrawWhirlsandGrain
# WHAT IT DOES: Draws one grain as a square of two by two and moves it on.
# HOW: Each frame it turns a little round the pit's middle and rises, with seven eighths of the last frame's speed. It ends after 15 frames, darker
#      in the last five.
# Entry: nothing; the running task is the grain. Exit: the battle's packet pointer moves on when the grain can be seen.
.section .text.DrawWhirlsandGrain, "ax", @progbits
.globl DrawWhirlsandGrain
DrawWhirlsandGrain:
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
    lh $a0, 0x2($s2)
    lui $s1, %hi(battle_packet_pointer)
    lw $s1, %lo(battle_packet_pointer)($s1)
    slti $v0, $a0, 0xA
    beq $v0, $zero, .L801B375C
     addiu $a0, $a0, -0xA
    lui $v0, %hi(whirlsand_grain_colour)
    lw $v0, %lo(whirlsand_grain_colour)($v0)
    j .L801B37AC
     sw $v0, 0x4($s1)
.L801B375C:
    slti $v0, $a0, 0x5
    beq $v0, $zero, .L801B37A0
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    lui $a0, %hi(whirlsand_grain_colour)
    addiu $a0, $a0, %lo(whirlsand_grain_colour)
    addiu $a2, $s1, 0x4
    sra $v0, $v0, 31
    mfhi $a1
    sra $a1, $a1, 1
    jal DpqColor
     subu $a1, $a1, $v0
    ori $v0, $zero, 0x2A
    j .L801B37AC
     sb $v0, 0x7($s1)
.L801B37A0:
    addiu $v0, $zero, -0x1
    j .L801B38F4
     sh $v0, 0x0($s2)
.L801B37AC:
    lui $s0, %hi(whirlsand_view)
    addiu $s0, $s0, %lo(whirlsand_view)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $s0, $s2, 0x4
    addu $a0, $s0, $zero
    lui $a3, %hi(whirlsand_grain_work)
    lw $a3, %lo(whirlsand_grain_work)($a3)
    addiu $a1, $s1, 0x8
    addiu $a2, $a3, 0x2C
    jal RotTransPers
     addiu $a3, $a3, 0x30
    lui $a2, %hi(whirlsand_grain_work)
    lw $a2, %lo(whirlsand_grain_work)($a2)
    nop
    sw $v0, 0x28($a2)
    lw $v0, 0x30($a2)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B3864
     lui $v0, 0x500
    sw $v0, 0x0($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0xA($s1)
    addiu $v1, $v0, 0x2
    addiu $a1, $a0, 0x2
    sh $a1, 0x16($s1)
    sh $a1, 0x12($s1)
    addu $a1, $s1, $zero
    sh $v0, 0x10($s1)
    sh $v1, 0x14($s1)
    sh $v1, 0xC($s1)
    sh $a0, 0xE($s1)
    lw $a0, 0x28($a2)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    sra $a0, $a0, 2
    sll $a0, $a0, 2
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s1, 0x18
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L801B3864:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B38F4
     nop
    lhu $v0, 0x2($s2)
    lui $a0, %hi(whirlsand_grain_work)
    lw $a0, %lo(whirlsand_grain_work)($a0)
    addiu $v0, $v0, 0x1
    addiu $a1, $a0, 0x8
    sh $v0, 0x2($s2)
    ori $v0, $zero, 0x80
    sh $zero, 0x0($a0)
    sh $v0, 0x2($a0)
    jal RotMatrix
     sh $zero, 0x4($a0)
    lui $a1, %hi(whirlsand_grain_work)
    lw $a1, %lo(whirlsand_grain_work)($a1)
    lhu $v0, 0x4($s2)
    nop
    sh $v0, 0x0($a1)
    lhu $v0, 0x6($s2)
    lhu $v1, 0xE($s2)
    addu $a2, $s0, $zero
    addu $v0, $v0, $v1
    sh $v0, 0x2($a1)
    lhu $v0, 0x8($s2)
    addiu $a0, $a1, 0x8
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    lh $v1, 0xE($s2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sra $v0, $v0, 3
    sh $v0, 0xE($s2)
.L801B38F4:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_antlion 801B3910 StartWhirlsandGrains
# WHAT IT DOES: Starts the grains, up to three in each frame.
# HOW: The number follows the opening and the closing of the pit. A grain starts at a random place inside the pit, on the sand.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartWhirlsandGrains, "ax", @progbits
.globl StartWhirlsandGrains
StartWhirlsandGrains:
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
    bne $a0, $zero, .L801B3B00
     addu $s4, $v0, $v1
    lh $v1, 0x2($s4)
    nop
    slti $v0, $v1, 0x1E
    beq $v0, $zero, .L801B3990
     lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    sll $v0, $a0, 1
    j .L801B39EC
     addu $v0, $v0, $a0
.L801B3990:
    addiu $v1, $v1, -0x1E
    slti $v0, $v1, 0x3C
    bne $v0, $zero, .L801B39F4
     ori $s3, $zero, 0x300
    addiu $v1, $v1, -0x3C
    slti $v0, $v1, 0x1E
    bne $v0, $zero, .L801B39BC
     lui $v0, 0x8888
    addiu $v0, $zero, -0x1
    j .L801B3B00
     sh $v0, 0x0($s4)
.L801B39BC:
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 4
    sra $v1, $v1, 31
    subu $a0, $v0, $v1
    ori $v1, $zero, 0x1000
    subu $v1, $v1, $a0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
.L801B39EC:
    sll $v0, $v0, 8
    sra $s3, $v0, 12
.L801B39F4:
    lui $v0, %hi(whirlsand_grain_amount)
    lw $v0, %lo(whirlsand_grain_amount)($v0)
    nop
    addu $v0, $s3, $v0
    lui $at, %hi(whirlsand_grain_amount)
    sw $v0, %lo(whirlsand_grain_amount)($at)
    slti $v0, $s3, 0x100
    bne $v0, $zero, .L801B3AF0
     nop
.L801B3A18:
    lui $a0, %hi(DrawWhirlsandGrain)
    addiu $a0, $a0, %lo(DrawWhirlsandGrain)
    jal StartEffectTask
     addiu $s3, $s3, -0x100
    sll $s1, $v0, 5
    lui $v0, %hi(effect_tasks)
    addiu $v0, $v0, %lo(effect_tasks)
    jal func_80042DA8
     addu $s1, $s1, $v0
    jal func_80042DA8
     andi $s2, $v0, 0xFFF
    lui $v1, %hi(whirlsand_radius)
    lw $v1, %lo(whirlsand_radius)($v1)
    andi $v0, $v0, 0xFFF
    sll $v1, $v1, 12
    sra $v1, $v1, 12
    mult $v1, $v0
    addu $a0, $s2, $zero
    mflo $s0
    jal rsin
     sra $s0, $s0, 12
    mult $v0, $s0
    addu $a0, $s2, $zero
    mflo $v0
    sra $v0, $v0, 12
    jal rcos
     sh $v0, 0x4($s1)
    mult $v0, $s0
    addiu $a0, $s1, 0x4
    mflo $v0
    sra $v0, $v0, 12
    jal GetWhirlsandDepth
     sh $v0, 0x8($s1)
    jal func_80042DA8
     sh $v0, 0x6($s1)
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    subu $v0, $zero, $v0
    sh $v0, 0xE($s1)
    slti $v0, $s3, 0x100
    beq $v0, $zero, .L801B3A18
     nop
.L801B3AF0:
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
.L801B3B00:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
