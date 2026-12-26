# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga1 801B00E8 MoveDemi3Flight
# WHAT IT DOES: Moves the ball to the target.
# HOW: It is not drawn itself; it leaves one ball of the trail at each place it comes to. It ends after 8 frames, at the target.
# Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
.section .text.MoveDemi3Flight, "ax", @progbits
.globl MoveDemi3Flight
MoveDemi3Flight:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $v1, $zero, .L801B01A8
     addu $s0, $v0, $s1
    lhu $v0, 0x8($s0)
    lhu $v1, 0x10($s0)
    lhu $a0, 0x12($s0)
    lhu $a1, 0x14($s0)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s0)
    lhu $v0, 0xA($s0)
    lhu $v1, 0xC($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    lui $a0, %hi(DrawDemi3Trail)
    addiu $a0, $a0, %lo(DrawDemi3Trail)
    sh $v0, 0xA($s0)
    jal StartEffectTask
     sh $v1, 0xC($s0)
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    lwl $v1, 0xB($s0)
    lwr $v1, 0x8($s0)
    lwl $a0, 0xF($s0)
    lwr $a0, 0xC($s0)
    swl $v1, 0xB($v0)
    swr $v1, 0x8($v0)
    swl $a0, 0xF($v0)
    swr $a0, 0xC($v0)
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B01A8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B01A8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
