# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine jet 800A16A4 GetTrackPlace
# WHAT IT DOES: Works out where something stands that rides on the track, and how it is turned.
# HOW: The upper half of the place is the piece of track, the lower half the way along it. The turn lies between
#      those of the piece and the next, the short way round. The place is the middle between the two rails at that
#      point. From there it goes up by the height along the normal of the piece, which comes from the line across
#      the rails and the line along the track.
# Entry: the place, the height, and where the position and the turn go. Exit: both are set.
.section .text.GetTrackPlace, "ax", @progbits
.globl GetTrackPlace
GetTrackPlace:
    addiu $sp, $sp, -0xF0
    sw $s7, 0xE4($sp)
    addu $s7, $a1, $zero
    sw $fp, 0xE8($sp)
    addu $fp, $a2, $zero
    srl $v0, $a0, 16
    sll $t0, $v0, 3
    lui $v1, %hi(coaster_turns)
    lw $v1, %lo(coaster_turns)($v1)
    addiu $t1, $t0, 0x8
    sw $a3, 0xC0($sp)
    andi $a3, $a0, 0xFFFF
    sw $ra, 0xEC($sp)
    sw $s6, 0xE0($sp)
    sw $s5, 0xDC($sp)
    sw $s4, 0xD8($sp)
    sw $s3, 0xD4($sp)
    sw $s2, 0xD0($sp)
    sw $s1, 0xCC($sp)
    sw $s0, 0xC8($sp)
    addu $s6, $v1, $t0
    addu $v1, $v1, $t1
    lh $a1, 0x0($v1)
    lh $v0, 0x0($s6)
    lh $a2, 0x2($s6)
    subu $s4, $a1, $v0
    lh $a1, 0x2($v1)
    lh $v1, 0x4($v1)
    lh $v0, 0x4($s6)
    nop
    subu $s5, $v1, $v0
    slti $v0, $s4, 0x801
    bne $v0, $zero, .L800A1730
     subu $s3, $a2, $a1
    addiu $s4, $s4, -0x1000
.L800A1730:
    slti $v0, $s3, 0x801
    bne $v0, $zero, .L800A1740
     slti $v0, $s5, 0x801
    addiu $s3, $s3, -0x1000
.L800A1740:
    bne $v0, $zero, .L800A174C
     slti $v0, $s4, -0x800
    addiu $s5, $s5, -0x1000
.L800A174C:
    beq $v0, $zero, .L800A1758
     slti $v0, $s3, -0x800
    addiu $s4, $s4, 0x1000
.L800A1758:
    beq $v0, $zero, .L800A1764
     slti $v0, $s5, -0x800
    addiu $s3, $s3, 0x1000
.L800A1764:
    beq $v0, $zero, .L800A1770
     mult $s4, $a3
    addiu $s5, $s5, 0x1000
.L800A1770:
    mflo $s4
    mult $s3, $a3
    mflo $s3
    mult $s5, $a3
    lui $t7, %hi(coaster_left_rail)
    lw $t7, %lo(coaster_left_rail)($t7)
    nop
    addu $t6, $t7, $t0
    addu $t7, $t7, $t1
    lh $v0, 0x0($t7)
    lh $v1, 0x0($t6)
    mflo $s5
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $a1
    sw $a1, 0xA0($sp)
    lh $v0, 0x2($t7)
    lh $v1, 0x2($t6)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $a0
    sw $a0, 0xA4($sp)
    lh $v0, 0x4($t7)
    lh $v1, 0x4($t6)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    lui $t5, %hi(coaster_right_rail)
    lw $t5, %lo(coaster_right_rail)($t5)
    nop
    addu $a2, $t5, $t0
    addu $t5, $t5, $t1
    mflo $v0
    sw $v0, 0xA8($sp)
    lh $s2, 0x0($t6)
    sra $a1, $a1, 16
    addu $s2, $s2, $a1
    sw $s2, 0x10($sp)
    lh $s1, 0x2($t6)
    sra $a0, $a0, 16
    addu $s1, $s1, $a0
    sw $s1, 0x14($sp)
    lh $s0, 0x4($t6)
    sra $v0, $v0, 16
    addu $s0, $s0, $v0
    sw $s0, 0x18($sp)
    lh $v0, 0x0($t5)
    lh $v1, 0x0($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $a1
    sw $a1, 0xB0($sp)
    lh $v0, 0x2($t5)
    lh $v1, 0x2($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    mflo $a0
    sw $a0, 0xB4($sp)
    lh $v0, 0x4($t5)
    lh $v1, 0x4($a2)
    nop
    subu $v0, $v0, $v1
    mult $v0, $a3
    sra $a1, $a1, 16
    sra $a0, $a0, 16
    mflo $v1
    sw $v1, 0xB8($sp)
    lh $t4, 0x0($a2)
    sra $v1, $v1, 16
    addu $t4, $t4, $a1
    addu $v0, $t4, $s2
    sra $v0, $v0, 1
    sw $t4, 0x20($sp)
    lh $t2, 0x2($a2)
    addiu $a1, $sp, 0x60
    addu $t2, $t2, $a0
    sw $t2, 0x24($sp)
    lh $t1, 0x4($a2)
    subu $t4, $t4, $s2
    sw $v0, 0x30($sp)
    addu $v0, $t2, $s1
    sra $v0, $v0, 1
    addu $t1, $t1, $v1
    sw $t1, 0x28($sp)
    sw $v0, 0x34($sp)
    addu $v0, $t1, $s0
    sra $v0, $v0, 1
    sw $v0, 0x38($sp)
    lh $t0, 0x0($a2)
    lh $v0, 0x0($t6)
    addiu $a0, $sp, 0x70
    addu $t0, $t0, $v0
    sra $t0, $t0, 1
    sw $t0, 0x50($sp)
    lh $a3, 0x2($a2)
    lh $v0, 0x2($t6)
    subu $t2, $t2, $s1
    addu $a3, $a3, $v0
    sra $a3, $a3, 1
    sw $a3, 0x54($sp)
    lh $t3, 0x4($a2)
    lh $v0, 0x4($t6)
    subu $t1, $t1, $s0
    addu $t3, $t3, $v0
    sra $t3, $t3, 1
    sw $t3, 0x58($sp)
    lh $v1, 0x0($t5)
    lh $v0, 0x0($t7)
    addiu $s0, $sp, 0x80
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    sw $v1, 0x40($sp)
    lh $v0, 0x2($t5)
    lh $a2, 0x2($t7)
    subu $v1, $v1, $t0
    addu $v0, $v0, $a2
    sra $v0, $v0, 1
    sw $v0, 0x44($sp)
    lh $a2, 0x4($t5)
    lh $t5, 0x4($t7)
    subu $v0, $v0, $a3
    sw $v1, 0x70($sp)
    sw $v0, 0x74($sp)
    sw $t4, 0x60($sp)
    sw $t2, 0x64($sp)
    sw $t1, 0x68($sp)
    addu $a2, $a2, $t5
    sra $a2, $a2, 1
    sw $a2, 0x48($sp)
    subu $a2, $a2, $t3
    sw $a2, 0x78($sp)
    jal OuterProduct0
     addu $a2, $s0, $zero
    addu $a0, $s0, $zero
    jal func_80039EC4
     addiu $a1, $sp, 0x90
    lw $v0, 0x90($sp)
    nop
    mult $v0, $s7
    lh $v1, 0x30($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x0($fp)
    lw $v0, 0x94($sp)
    nop
    mult $v0, $s7
    lh $v1, 0x34($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x4($fp)
    lw $v0, 0x98($sp)
    nop
    mult $v0, $s7
    sra $s4, $s4, 16
    lh $v1, 0x38($sp)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sw $v1, 0x8($fp)
    lhu $v0, 0x0($s6)
    lw $t8, 0xC0($sp)
    addu $v0, $v0, $s4
    sh $v0, 0x0($t8)
    lhu $v0, 0x2($s6)
    sra $s3, $s3, 16
    subu $v0, $s3, $v0
    sh $v0, 0x2($t8)
    lhu $v0, 0x4($s6)
    sra $s5, $s5, 16
    addu $v0, $v0, $s5
    sh $v0, 0x4($t8)
    lw $ra, 0xEC($sp)
    lw $fp, 0xE8($sp)
    lw $s7, 0xE4($sp)
    lw $s6, 0xE0($sp)
    lw $s5, 0xDC($sp)
    lw $s4, 0xD8($sp)
    lw $s3, 0xD4($sp)
    lw $s2, 0xD0($sp)
    lw $s1, 0xCC($sp)
    lw $s0, 0xC8($sp)
    addiu $sp, $sp, 0xF0
    jr $ra
     nop
