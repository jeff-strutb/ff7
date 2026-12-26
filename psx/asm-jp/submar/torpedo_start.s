# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine submar 800AAFF0 ResetTorpedoes
# WHAT IT DOES: Empties all places for torpedoes.
# HOW: Every field is set, and the first sixteen get the speed of the player's torpedoes, the rest that of the
#      enemies'.
# Entry: the stage's values. Exit: the torpedoes; the count of those that missed is 0.
.section .text.ResetTorpedoes, "ax", @progbits
.globl ResetTorpedoes
ResetTorpedoes:
    addu $a0, $zero, $zero
    ori $t2, $zero, 0x1000
    lui $t1, %hi(torpedoes)
    addiu $t1, $t1, %lo(torpedoes)
    addiu $a3, $t1, 0x48
    addiu $a2, $t1, 0x20
    addiu $a1, $t1, 0x10
    addu $v1, $t1, $zero
    addu $t0, $zero, $zero
    addiu $t3, $t1, 0x38
.L800AB018:
    addu $v0, $t0, $t3
    sw $zero, 0x0($v1)
    sw $zero, 0x4($v1)
    sw $zero, 0x8($v1)
    sw $zero, 0x0($a1)
    sw $zero, 0x4($a1)
    sw $zero, 0x8($a1)
    sh $zero, 0x0($a2)
    sh $zero, 0x2($a2)
    sh $zero, 0x4($a2)
    sh $zero, 0x0($v0)
    sh $zero, 0x2($v0)
    sh $t2, 0x4($v0)
    addiu $v0, $t1, 0x40
    addu $v0, $t0, $v0
    sh $zero, 0x0($v0)
    sh $zero, 0x2($v0)
    sh $zero, 0x4($v0)
    sh $zero, 0x0($a3)
    sh $zero, 0x2($a3)
    sh $t2, 0x4($a3)
    addiu $a3, $a3, 0xC8
    addiu $a2, $a2, 0xC8
    addiu $a1, $a1, 0xC8
    ori $v0, $zero, 0x20
    sw $v0, 0x78($v1)
    ori $v0, $zero, 0x1
    sw $zero, 0x64($v1)
    sw $t2, 0x68($v1)
    sw $zero, 0x70($v1)
    sw $zero, 0x74($v1)
    sw $v0, 0x7C($v1)
    sw $zero, 0x80($v1)
    sw $zero, 0x84($v1)
    addiu $v1, $v1, 0xC8
    addiu $a0, $a0, 0x1
    sltiu $v0, $a0, 0x20
    bne $v0, $zero, .L800AB018
     addiu $t0, $t0, 0xC8
    addu $a0, $zero, $zero
    lui $a1, %hi(D_800B1E74)
    addiu $a1, $a1, %lo(D_800B1E74)
    addiu $v1, $t3, -0x38
.L800AB0C4:
    lw $v0, 0x0($a1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x6C($v1)
    sltiu $v0, $a0, 0x10
    bne $v0, $zero, .L800AB0C4
     addiu $v1, $v1, 0xC8
    ori $a0, $zero, 0x10
    lui $a1, %hi(D_800B1E80)
    addiu $a1, $a1, %lo(D_800B1E80)
    lui $v1, %hi(D_800F6BEC)
    addiu $v1, $v1, %lo(D_800F6BEC)
.L800AB0F0:
    lw $v0, 0x0($a1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x6C($v1)
    sltiu $v0, $a0, 0x20
    bne $v0, $zero, .L800AB0F0
     addiu $v1, $v1, 0xC8
    lui $at, %hi(torpedoes_missed)
    sw $zero, %lo(torpedoes_missed)($at)
    jr $ra
     nop

# @routine submar 800AB118 FirePlayerTorpedo
# WHAT IT DOES: Fires a torpedo at the enemy the player has locked on to.
# HOW: It takes a loaded tube, a free place among the first sixteen and an enemy that is locked; without one of the
#      three nothing happens. The torpedo starts beside the submarine, to the left from the odd tubes, no slower
#      than half its own speed, and all points of its trail lie at the start.
# Entry: the player, the enemies. Exit: the torpedo; the tube is empty.
.section .text.FirePlayerTorpedo, "ax", @progbits
.globl FirePlayerTorpedo
FirePlayerTorpedo:
    addiu $sp, $sp, -0x20
    lui $a0, %hi(D_800AE984)
    addiu $a0, $a0, %lo(D_800AE984)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lw $v1, 0x0($a0)
    lui $v0, 0x2
    beq $v1, $v0, .L800AB16C
     addu $t0, $zero, $zero
    lui $a1, 0x2
    addu $v1, $a0, $zero
    addiu $t0, $t0, 0x1
.L800AB14C:
    slti $v0, $t0, 0x4
    beq $v0, $zero, .L800AB46C
     addiu $v1, $v1, 0x4
    lw $v0, 0x0($v1)
    nop
    bne $v0, $a1, .L800AB14C
     addiu $t0, $t0, 0x1
    addiu $t0, $t0, -0x1
.L800AB16C:
    slti $v0, $t0, 0x4
    beq $v0, $zero, .L800AB46C
     addu $t5, $t0, $zero
    lui $v1, %hi(D_800F5FE8)
    lw $v1, %lo(D_800F5FE8)($v1)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800AB1BC
     addu $t0, $zero, $zero
    ori $a0, $zero, 0x1
    lui $v1, %hi(torpedoes)
    addiu $v1, $v1, %lo(torpedoes)
    addiu $t0, $t0, 0x1
.L800AB19C:
    slti $v0, $t0, 0x10
    beq $v0, $zero, .L800AB46C
     addiu $v1, $v1, 0xC8
    lw $v0, 0x7C($v1)
    nop
    bne $v0, $a0, .L800AB19C
     addiu $t0, $t0, 0x1
    addiu $t0, $t0, -0x1
.L800AB1BC:
    slti $v0, $t0, 0x10
    beq $v0, $zero, .L800AB46C
     nop
    lui $t3, %hi(enemy_subs)
    addiu $t3, $t3, %lo(enemy_subs)
    lui $t6, %hi(D_800B1E74)
    addiu $t6, $t6, %lo(D_800B1E74)
    lui $t1, %hi(D_800AE8EC)
    addiu $t1, $t1, %lo(D_800AE8EC)
    addiu $t7, $t1, 0x98
    lui $t4, %hi(torpedoes)
    addiu $t4, $t4, %lo(torpedoes)
    addiu $t8, $t4, 0xA0
    addiu $t9, $t4, 0xC4
    addiu $t2, $t3, 0x8
.L800AB1F8:
    lw $v0, 0x30($t2)
    nop
    andi $v0, $v0, 0x800
    beq $v0, $zero, .L800AB454
     nop
    lh $v0, 0x0($t1)
    lui $v1, %hi(torpedo_start_side)
    lw $v1, %lo(torpedo_start_side)($v1)
    nop
    mult $v0, $v1
    mflo $a1
    lh $v0, 0x2($t1)
    nop
    mult $v0, $v1
    mflo $a2
    lh $v0, 0x4($t1)
    nop
    mult $v0, $v1
    andi $v0, $t5, 0x1
    mflo $a3
    beq $v0, $zero, .L800AB25C
     nop
    subu $a1, $zero, $a1
    subu $a2, $zero, $a2
    subu $a3, $zero, $a3
.L800AB25C:
    lh $v0, 0x8($t1)
    lui $v1, %hi(torpedo_start_up)
    lw $v1, %lo(torpedo_start_up)($v1)
    nop
    mult $v0, $v1
    mflo $a0
    lh $v0, 0xA($t1)
    nop
    mult $v0, $v1
    mflo $s1
    lh $v0, 0xC($t1)
    nop
    mult $v0, $v1
    lw $v0, -0x1C($t1)
    addu $a1, $a1, $a0
    addu $a1, $a1, $v0
    lw $v0, -0x18($t1)
    addu $a2, $a2, $s1
    addu $a2, $a2, $v0
    sll $v0, $t0, 1
    addu $v0, $v0, $t0
    sll $v0, $v0, 3
    addu $v0, $v0, $t0
    sll $t0, $v0, 3
    addu $a0, $t0, $t4
    mflo $v1
    addu $a3, $a3, $v1
    lw $v1, -0x14($t1)
    sra $v0, $a1, 12
    sh $v0, 0xA0($a0)
    sra $v0, $a2, 12
    sw $a1, 0x0($a0)
    sw $a2, 0x4($a0)
    sh $v0, 0xA2($a0)
    addu $a3, $a3, $v1
    sra $v0, $a3, 12
    sw $a3, 0x8($a0)
    sh $v0, 0xA4($a0)
    lw $v0, 0x0($t3)
    nop
    sw $v0, 0x10($a0)
    lw $v0, -0x4($t2)
    nop
    sw $v0, 0x14($a0)
    lw $v0, 0x0($t2)
    nop
    sw $v0, 0x18($a0)
    lhu $v0, -0x8($t1)
    nop
    sh $v0, 0x20($a0)
    lhu $v0, -0x6($t1)
    nop
    sh $v0, 0x22($a0)
    lhu $v0, -0x4($t1)
    nop
    sh $v0, 0x24($a0)
    lw $v1, 0x0($t6)
    lw $a1, 0x90($t1)
    srl $v0, $v1, 31
    addu $v1, $v1, $v0
    sra $v1, $v1, 1
    slt $v0, $v1, $a1
    bne $v0, $zero, .L800AB360
     nop
    addu $a1, $v1, $zero
.L800AB360:
    sw $a1, 0x70($a0)
    lw $v1, 0x4($t6)
    ori $v0, $zero, 0x2
    sw $v0, 0x7C($a0)
    sll $v0, $t5, 2
    sw $v1, 0x74($a0)
    lui $v1, %hi(torpedo_trail_time)
    lw $v1, %lo(torpedo_trail_time)($v1)
    addu $v0, $v0, $t7
    sw $t3, 0x84($a0)
    sw $zero, 0x0($v0)
    sw $v1, 0x88($a0)
    addu $v1, $t0, $t8
    addiu $v0, $v1, 0x8
    sw $v0, 0x90($a0)
    addiu $v0, $v1, 0x10
    sw $v0, 0x94($a0)
    addiu $v0, $v1, 0x18
    sw $v0, 0x98($a0)
    addiu $v0, $v1, 0x20
    sw $v1, 0x8C($a0)
    sw $v0, 0x9C($a0)
    addu $a0, $t4, $t0
    addiu $v0, $t4, 0xA8
    lw $v1, 0x0($v1)
    lw $a0, 0xA4($a0)
    addu $v0, $t0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t4, 0xAC
    addu $v0, $t0, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t4, 0xB0
    addu $v0, $t0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t4, 0xB4
    addu $v0, $t0, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t4, 0xB8
    addu $v0, $t0, $v0
    sw $v1, 0x0($v0)
    addiu $v0, $t4, 0xBC
    addu $v0, $t0, $v0
    sw $a0, 0x0($v0)
    addiu $v0, $t4, 0xC0
    addu $v0, $t0, $v0
    sw $v1, 0x0($v0)
    addu $v0, $t0, $t9
    sw $a0, 0x0($v0)
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x1D2
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    j .L800AB46C
     nop
.L800AB454:
    addiu $t3, $t3, 0x74
    lui $v0, %hi(sea_map)
    addiu $v0, $v0, %lo(sea_map)
    sltu $v0, $t3, $v0
    bne $v0, $zero, .L800AB1F8
     addiu $t2, $t2, 0x74
.L800AB46C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
