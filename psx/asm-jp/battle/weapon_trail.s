# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D61AC StartWeaponTrail
# WHAT IT DOES: Starts the coloured trail behind a bone or a weapon of a unit.
# HOW: The task LeaveWeaponTrailTask makes a new piece of the trail in every picture. The colour is given its drawing command and
#      a step that takes it to nothing over some frames.
# Entry: the bone, the length of the trail's edge along it, the colour with a kind in its top byte, the frames in which
#        a piece fades, the frames the trail grows. Exit: nothing.
.section .text.StartWeaponTrail, "ax", @progbits
.globl StartWeaponTrail
StartWeaponTrail:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $s3, 0x1C($sp)
    sw $s4, 0x20($sp)
    lw $s4, 0x38($sp)
    lui $a0, %hi(LeaveWeaponTrailTask)
    addiu $a0, $a0, %lo(LeaveWeaponTrailTask)
    sw $ra, 0x24($sp)
    jal StartDrawTask
     addu $s3, $a3, $zero
    lui $v1, 0xFF
    ori $v1, $v1, 0xFFFF
    addu $a0, $s0, $zero
    sll $s0, $v0, 5
    lui $v0, %hi(drawTasks)
    addiu $v0, $v0, %lo(drawTasks)
    addu $s0, $s0, $v0
    srl $v0, $a0, 24
    subu $s1, $zero, $s1
    sh $v0, 0x0($s0)
    and $v0, $a0, $v1
    lui $v1, 0x3A00
    or $v0, $v0, $v1
    addu $a1, $s3, $zero
    sw $s2, 0x4($s0)
    sh $s1, 0x14($s0)
    sw $zero, 0x8($s0)
    jal DivideColourChannels
     sw $v0, 0xC($s0)
    sw $v0, 0x10($s0)
    sh $s4, 0x16($s0)
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
