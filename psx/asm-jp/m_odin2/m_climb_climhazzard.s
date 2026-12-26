# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin2 801B3C14 PushOdinSwordTrailEdge
# WHAT IT DOES: Tells how far an edge of the trail is moved out so that it seems to come from a longer blade.
# HOW: Goes the given length from the first end towards the second and takes the second end away from that place.
# Entry: the two ends of the blade, the length, where the result goes. Exit: reach is the way from the second end to the new place.
.section .text.PushOdinSwordTrailEdge, "ax", @progbits
.globl PushOdinSwordTrailEdge
PushOdinSwordTrailEdge:
    addiu $sp, $sp, -0x38
    sw $s0, 0x20($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x24($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x28($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    lh $v0, 0x0($s1)
    lh $v1, 0x0($s0)
    addu $s3, $a3, $zero
    subu $v0, $v0, $v1
    sw $v0, 0x10($sp)
    lh $v0, 0x2($s1)
    lh $v1, 0x2($s0)
    addiu $a0, $sp, 0x10
    subu $v0, $v0, $v1
    sw $v0, 0x14($sp)
    lh $v0, 0x4($s1)
    lh $v1, 0x4($s0)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x18($sp)
    lw $v0, 0x10($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x0($s1)
    lhu $v0, 0x0($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x0($s3)
    lw $v0, 0x14($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x2($s1)
    lhu $v0, 0x2($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x2($s3)
    lw $v0, 0x18($sp)
    nop
    mult $s2, $v0
    lhu $a0, 0x4($s1)
    lhu $v0, 0x4($s0)
    mflo $v1
    sra $v1, $v1, 12
    addu $v0, $v0, $v1
    subu $v0, $v0, $a0
    sh $v0, 0x4($s3)
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
