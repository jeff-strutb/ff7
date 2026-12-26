# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_vahamut0 801B24C8 AddBahamutZeroSpark
# WHAT IT DOES: Starts a spark.
# HOW: Takes the first free place in the list of 500.
# Entry: the routine that runs it. Exit: the spark, or 0 when none is free.
.section .text.AddBahamutZeroSpark, "ax", @progbits
.globl AddBahamutZeroSpark
AddBahamutZeroSpark:
    addu $a1, $zero, $zero
    lui $a2, %hi(sparks)
    lw $a2, %lo(sparks)($a2)
    lui $v1, %hi(spark_routines)
    addiu $v1, $v1, %lo(spark_routines)
.L801B24DC:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B24FC
     addu $v0, $a2, $zero
    sw $a0, 0x0($v1)
    sh $zero, 0x0($v0)
    j .L801B2514
     sh $zero, 0x2($v0)
.L801B24FC:
    addiu $a2, $a2, 0x20
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x1F4
    bne $v0, $zero, .L801B24DC
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B2514:
    jr $ra
     nop

# @routine m_vahamut0 801B251C RunBahamutZeroSparksTask
# WHAT IT DOES: Runs all sparks, once in each frame.
# HOW: A spark whose state is -1 afterwards gives its place free. The task ends when no spark is left and no other effect runs.
# Entry: nothing. Exit: nothing.
.section .text.RunBahamutZeroSparksTask, "ax", @progbits
.globl RunBahamutZeroSparksTask
RunBahamutZeroSparksTask:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s5, 0x24($sp)
    addiu $s5, $zero, -0x1
    sw $s1, 0x14($sp)
    lui $s1, %hi(spark_routines)
    addiu $s1, $s1, %lo(spark_routines)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B2568:
    lw $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B25B4
     sll $s0, $s2, 5
    lui $a0, %hi(sparks)
    lw $a0, %lo(sparks)($a0)
    jalr $v0
     addu $a0, $s0, $a0
    lui $v0, %hi(sparks)
    lw $v0, %lo(sparks)($v0)
    nop
    addu $s0, $s0, $v0
    lh $v0, 0x0($s0)
    nop
    bne $v0, $s5, .L801B25B0
     nop
    j .L801B25B4
     sw $zero, 0x0($s1)
.L801B25B0:
    addiu $s3, $s3, 0x1
.L801B25B4:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x1F4
    bne $v0, $zero, .L801B2568
     addiu $s1, $s1, 0x4
    bne $s3, $zero, .L801B25E8
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B25E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B25E8:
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

# @routine m_vahamut0 801B2610 DrawBahamutZeroBombFrame
# WHAT IT DOES: Draws one frame of an animated sprite that is made of pieces.
# HOW: Steps over the frames before it. Each piece is a textured quad in the plane of the matrix that is set. A piece with a corner too
#      far out is left out.
# Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets. The table
#        given is not used, the battle's own is. Exit: the place behind the last packet.
.section .text.DrawBahamutZeroBombFrame, "ax", @progbits
.globl DrawBahamutZeroBombFrame
DrawBahamutZeroBombFrame:
    addiu $sp, $sp, -0x70
    sw $s7, 0x64($sp)
    addu $s7, $a0, $zero
    sw $s2, 0x50($sp)
    addu $s2, $a3, $zero
    sw $s3, 0x54($sp)
    addu $s3, $zero, $zero
    sw $ra, 0x6C($sp)
    sw $fp, 0x68($sp)
    sw $s6, 0x60($sp)
    sw $s5, 0x5C($sp)
    sw $s4, 0x58($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sw $a2, 0x28($sp)
    lw $v0, 0x0($s7)
    lhu $a1, 0x8($s7)
    nop
    blez $a1, .L801B2684
     addiu $a0, $v0, 0x8
.L801B2660:
    lh $v0, 0x2($a0)
    addiu $s3, $s3, 0x1
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addiu $v1, $v1, 0x4
    slt $v0, $s3, $a1
    bne $v0, $zero, .L801B2660
     addu $a0, $a0, $v1
.L801B2684:
    lh $fp, 0x2($a0)
    addiu $a0, $a0, 0x4
    lui $v0, %hi(piece_sprite_work)
    lw $v0, %lo(piece_sprite_work)($v0)
    addu $s3, $zero, $zero
    sh $zero, 0x1C($v0)
    sh $zero, 0x14($v0)
    sh $zero, 0xC($v0)
    blez $fp, .L801B2850
     sh $zero, 0x4($v0)
    lui $s5, 0xFF
    ori $s5, $s5, 0xFFFF
    lui $t0, 0xFF00
    addiu $s1, $a0, 0xA
    addiu $s0, $s2, 0x1D
.L801B26C0:
    lhu $v1, 0x6($s1)
    lhu $a1, 0x8($s1)
    lhu $v0, -0x6($s1)
    lui $a0, %hi(piece_sprite_work)
    lw $a0, %lo(piece_sprite_work)($a0)
    srl $s6, $v1, 8
    sll $v0, $v0, 5
    andi $v1, $v1, 0xFF
    srl $s4, $a1, 8
    sh $v0, 0x10($a0)
    sh $v0, 0x0($a0)
    lhu $v0, -0x6($s1)
    andi $a1, $a1, 0xFF
    addu $v1, $v1, $v0
    sll $v1, $v1, 5
    sh $v1, 0x18($a0)
    sh $v1, 0x8($a0)
    lhu $v0, -0x4($s1)
    addiu $a2, $a0, 0x10
    sll $v0, $v0, 5
    sh $v0, 0xA($a0)
    sh $v0, 0x2($a0)
    lhu $v0, -0x4($s1)
    addiu $a3, $a0, 0x18
    addu $a1, $a1, $v0
    sll $a1, $a1, 5
    addiu $v0, $s2, 0x8
    sh $a1, 0x1A($a0)
    sh $a1, 0x12($a0)
    sw $v0, 0x10($sp)
    addiu $v0, $s2, 0x10
    sw $v0, 0x14($sp)
    addiu $v0, $s2, 0x18
    sw $v0, 0x18($sp)
    addiu $v0, $s2, 0x20
    sw $v0, 0x1C($sp)
    addiu $v0, $a0, 0x20
    sw $v0, 0x20($sp)
    addiu $v0, $a0, 0x24
    addiu $a1, $a0, 0x8
    sw $v0, 0x24($sp)
    jal RotAverage4
     sw $t0, 0x40($sp)
    addu $a1, $v0, $zero
    lui $v1, %hi(piece_sprite_work)
    lw $v1, %lo(piece_sprite_work)($v1)
    lw $t0, 0x40($sp)
    lw $v0, 0x24($v1)
    lui $v1, 0x6
    and $v0, $v0, $v1
    bne $v0, $zero, .L801B2844
     addiu $s3, $s3, 0x1
    lui $v0, 0x900
    sw $v0, 0x0($s2)
    lw $v0, 0x4($s7)
    nop
    sw $v0, -0x19($s0)
    lhu $v0, 0x4($s1)
    nop
    sh $v0, -0xF($s0)
    lhu $v0, 0x2($s1)
    nop
    sh $v0, -0x7($s0)
    lbu $v0, -0x2($s1)
    nop
    addu $v1, $s6, $v0
    sb $v0, -0x1($s0)
    sb $v0, -0x11($s0)
    sb $v1, 0x7($s0)
    sb $v1, -0x9($s0)
    lbu $v0, 0x0($s1)
    ori $a0, $zero, 0xE
    addu $v1, $s4, $v0
    sb $v0, -0x8($s0)
    sb $v0, -0x10($s0)
    sb $v1, 0x8($s0)
    sb $v1, 0x0($s0)
    addiu $s0, $s0, 0x28
    lw $t1, 0x28($sp)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    lw $v1, 0x0($s2)
    subu $a0, $a0, $t1
    srav $a0, $a1, $a0
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    lw $v0, 0x70($a0)
    and $v1, $v1, $t0
    and $v0, $v0, $s5
    or $v1, $v1, $v0
    sw $v1, 0x0($s2)
    and $v1, $s2, $s5
    lw $v0, 0x70($a0)
    addiu $s2, $s2, 0x28
    and $v0, $v0, $t0
    or $v0, $v0, $v1
    sw $v0, 0x70($a0)
.L801B2844:
    slt $v0, $s3, $fp
    bne $v0, $zero, .L801B26C0
     addiu $s1, $s1, 0x14
.L801B2850:
    addu $v0, $s2, $zero
    lw $ra, 0x6C($sp)
    lw $fp, 0x68($sp)
    lw $s7, 0x64($sp)
    lw $s6, 0x60($sp)
    lw $s5, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x70
    jr $ra
     nop
