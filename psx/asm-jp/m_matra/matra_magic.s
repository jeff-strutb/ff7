# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_matra 801B0574 FlyMatraMagicMissile
# WHAT IT DOES: Flies one missile and draws it with its trail.
# HOW: A missile goes through states. It leaves the attacker for 12 frames, bent away from its way. Then it is turned to a random place in the target
#      and winds towards it, faster and faster. It has arrived when it is near or gets no nearer. Then it makes a blast, some with the sound, and the
#      trail gets shorter until nothing is left. The trail is a ring of 6 places, drawn from the oldest to the newest, with the missile's model at
#      the end. After frame 55 it is given up. While the battle is paused the missile is drawn but does not move.
# Entry: nothing; the running task holds the missile's number in place.vx, and 1 in place.vy when the blast plays the sound. Exit: the packet pointer
#        moves on.
.section .text.FlyMatraMagicMissile, "ax", @progbits
.globl FlyMatraMagicMissile
FlyMatraMagicMissile:
    addiu $sp, $sp, -0x90
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    sw $s0, 0x70($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lh $v1, 0x4($s5)
    lui $s4, %hi(D_1F80006C)
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    lui $v1, %hi(matra_magic_missiles)
    addiu $v1, $v1, %lo(matra_magic_missiles)
    addu $s3, $v0, $v1
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lhu $s6, 0x2($s5)
    bne $v0, $zero, .L801B05F0
     ori $v0, $zero, 0x63
    lhu $v0, 0x0($s3)
.L801B05F0:
    nop
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L801B0C0C
     addu $s1, $zero, $zero
    sll $v0, $v1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801B0628:
    lui $v0, 0x6666
    lui $v1, %hi(matra_magic_reach)
    lhu $v1, %lo(matra_magic_reach)($v1)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 16
    sra $a0, $v1, 16
    mult $a0, $v0
    ori $v0, $zero, 0x1
    sw $v0, 0x0($s3)
    sra $v0, $v1, 17
    addu $a0, $a0, $v0
    sra $v1, $v1, 31
    sw $a0, 0x8($s3)
    mfhi $v0
    sra $v0, $v0, 2
    subu $v0, $v0, $v1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sw $v0, 0x4($s3)
.L801B0674:
    lw $v1, 0x4($s3)
    lw $v0, 0x4C($s3)
    nop
    mult $v1, $v0
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x10($sp)
    lw $v1, 0x4($s3)
    lw $v0, 0x50($s3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lw $v1, 0x4($s3)
    lw $v0, 0x54($s3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($sp)
    lhu $v0, 0x24($s3)
    sll $s0, $s6, 16
    addu $v0, $v0, $a0
    sh $v0, 0x24($s3)
    lhu $v0, 0x26($s3)
    lhu $v1, 0x12($sp)
    sra $s0, $s0, 16
    addu $v0, $v0, $v1
    sh $v0, 0x26($s3)
    addiu $v0, $s0, 0x1
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $v0, $a0, 4
    addu $a0, $a0, $v0
    lhu $v0, 0x28($s3)
    lhu $v1, 0x14($sp)
    sll $a0, $a0, 1
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x28($s3)
    lw $v1, 0x8($s3)
    nop
    mult $v0, $v1
    lw $v0, 0x3C($s3)
    mflo $v1
    subu $v0, $zero, $v0
    sra $a3, $v1, 12
    mult $a3, $v0
    lhu $v1, 0x24($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lw $v0, 0x40($s3)
    nop
    subu $v0, $zero, $v0
    mult $a3, $v0
    lhu $v1, 0x26($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lw $v0, 0x44($s3)
    nop
    subu $v0, $zero, $v0
    mult $a3, $v0
    ori $s1, $zero, 0x1
    lhu $v1, 0x28($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    ori $v0, $zero, 0xB
    bne $s0, $v0, .L801B0C0C
     sh $v1, 0x24($sp)
    j .L801B0C08
     ori $v0, $zero, 0x2
.L801B07A8:
    ori $v0, $zero, 0x3
    sw $v0, 0x0($s3)
    ori $v0, $zero, 0x25B
    jal func_80042BE0
     sw $v0, 0x4($s3)
    lui $v1, 0x9249
    ori $v1, $v1, 0x2493
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $a0, $a0, 1
    subu $v0, $v0, $a0
    addiu $v0, $v0, 0x10
    jal func_80042BE0
     sw $v0, 0xC($s3)
    lui $a3, 0x2AAA
    ori $a3, $a3, 0xAAAB
    addiu $s0, $s3, 0x5C
    addu $a0, $s0, $zero
    mult $v0, $a3
    lh $v1, 0x2C($s3)
    lh $a2, 0x24($s3)
    lh $a3, 0x26($s3)
    lh $t0, 0x28($s3)
    addu $a1, $s0, $zero
    sw $zero, 0x18($s3)
    subu $v1, $v1, $a2
    sw $v1, 0x5C($s3)
    lh $v1, 0x2E($s3)
    lh $a2, 0x30($s3)
    subu $v1, $v1, $a3
    subu $a2, $a2, $t0
    sw $v1, 0x60($s3)
    sra $v1, $v0, 31
    sw $a2, 0x64($s3)
    mfhi $a2
    sra $a2, $a2, 1
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC
    jal func_80039EC4
     sw $v0, 0x10($s3)
    addiu $a0, $s3, 0x3C
    addu $a1, $s0, $zero
    addiu $s1, $sp, 0x30
    addu $a2, $s1, $zero
    jal AngleBetweenVectors
     sw $v0, 0x14($s3)
    addu $s2, $v0, $zero
    addu $a0, $s2, $zero
    addiu $s0, $sp, 0x50
    addu $a1, $s0, $zero
    jal BuildAxisAngleMatrix
     addu $a2, $s1, $zero
    addu $a0, $s0, $zero
    addiu $a1, $s3, 0x4C
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    sll $v0, $s2, 1
    sra $v1, $s2, 1
    addu $v0, $v0, $v1
    jal func_80042BE0
     sw $v0, 0x8($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B08D8
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B08D8:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0xA
    ori $v1, $zero, 0x1000
    div $zero, $v1, $v0
    bne $v0, $zero, .L801B08F8
     nop
    break 7
.L801B08F8:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L801B0910
     lui $at, 0x8000
    bne $v1, $at, .L801B0910
     nop
    break 6
.L801B0910:
    mflo $v1
    nop
    sw $v1, 0x58($s3)
    jal func_80042BE0
     sw $v1, 0x48($s3)
    addu $v1, $v0, $zero
    bgez $v1, .L801B0938
     sra $v0, $v0, 3
    addiu $v0, $v1, 0x7
    sra $v0, $v0, 3
.L801B0938:
    sll $v0, $v0, 3
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x6
    sw $v0, 0x68($s3)
.L801B0948:
    lw $v1, 0x4($s3)
    lw $v0, 0x5C($s3)
    nop
    mult $v1, $v0
    mflo $a0
    sra $a0, $a0, 12
    sh $a0, 0x10($sp)
    lw $v1, 0x4($s3)
    lw $v0, 0x60($s3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x12($sp)
    lw $v1, 0x4($s3)
    lw $v0, 0x64($s3)
    nop
    mult $v1, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x14($sp)
    lhu $v0, 0x24($s3)
    nop
    addu $v0, $v0, $a0
    sh $v0, 0x24($s3)
    lhu $v0, 0x26($s3)
    lhu $v1, 0x12($sp)
    nop
    addu $v0, $v0, $v1
    sh $v0, 0x26($s3)
    lhu $v0, 0x28($s3)
    lhu $v1, 0x14($sp)
    lw $a0, 0x48($s3)
    addu $v0, $v0, $v1
    jal rsin
     sh $v0, 0x28($s3)
    lw $v1, 0x8($s3)
    nop
    mult $v0, $v1
    mflo $v0
    lw $v1, 0x4C($s3)
    sra $a3, $v0, 12
    mult $a3, $v1
    lhu $v1, 0x24($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x20($sp)
    lw $v0, 0x50($s3)
    nop
    mult $a3, $v0
    lhu $v1, 0x26($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x22($sp)
    lw $v0, 0x54($s3)
    nop
    mult $a3, $v0
    ori $s1, $zero, 0x1
    lhu $v1, 0x28($s3)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x24($sp)
    lw $v0, 0x4($s3)
    lw $v1, 0xC($s3)
    lw $a0, 0x10($s3)
    lw $a1, 0x58($s3)
    addu $v0, $v0, $v1
    sw $v0, 0x4($s3)
    lw $v0, 0x8($s3)
    lw $v1, 0x48($s3)
    addu $v0, $v0, $a0
    sw $v0, 0x8($s3)
    lw $v0, 0x58($s3)
    lw $a0, 0x68($s3)
    addu $v1, $v1, $a1
    sw $v1, 0x48($s3)
    lh $v1, 0x2C($s3)
    lh $a1, 0x24($s3)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sw $v0, 0x58($s3)
    sw $v1, 0x30($sp)
    lh $v0, 0x2E($s3)
    lh $v1, 0x26($s3)
    addiu $a0, $sp, 0x30
    subu $v0, $v0, $v1
    sw $v0, 0x34($sp)
    lh $v0, 0x30($s3)
    lh $v1, 0x28($s3)
    addu $a1, $a0, $zero
    subu $v0, $v0, $v1
    jal func_80039EC4
     sw $v0, 0x38($sp)
    lw $v1, 0x6C($s3)
    addu $s2, $v0, $zero
    slt $v1, $s2, $v1
    bne $v1, $zero, .L801B0AF0
     ori $v0, $zero, 0x4
    lw $v0, 0x14($s3)
    nop
    slt $v0, $v0, $s2
    beq $v0, $zero, .L801B0B14
     ori $v0, $zero, 0x4
.L801B0AF0:
    sw $v0, 0x0($s3)
    lwl $v0, 0x23($sp)
    lwr $v0, 0x20($sp)
    lwl $v1, 0x27($sp)
    lwr $v1, 0x24($sp)
    swl $v0, 0x37($s3)
    swr $v0, 0x34($s3)
    swl $v1, 0x3B($s3)
    swr $v1, 0x38($s3)
.L801B0B14:
    j .L801B0C0C
     sw $s2, 0x14($s3)
.L801B0B1C:
    lui $a0, %hi(DrawMatraMagicBlast)
    addiu $a0, $a0, %lo(DrawMatraMagicBlast)
    ori $v0, $zero, 0x5
    sw $v0, 0x0($s3)
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    jal StartEffectTask
     sw $v0, 0x4($s3)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lh $a0, 0x6($s5)
    nop
    beq $a0, $zero, .L801B0B70
     addu $s0, $v0, $v1
    jal GetSoundPan
     addiu $a0, $s0, 0x4
    ori $a0, $zero, 0x29
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0xFA
.L801B0B70:
    lwl $v0, 0x37($s3)
    lwr $v0, 0x34($s3)
    lwl $v1, 0x3B($s3)
    lwr $v1, 0x38($s3)
    swl $v0, 0x7($s0)
    swr $v0, 0x4($s0)
    swl $v1, 0xB($s0)
    swr $v1, 0x8($s0)
    lui $v0, 0x1B4E
    lh $v1, 0x32($s3)
    ori $v0, $v0, 0x81B5
    sll $v1, $v1, 12
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sh $v0, 0xC($s0)
.L801B0BB8:
    lw $a3, 0x74($s3)
    nop
    sll $v0, $a3, 3
    addiu $a3, $a3, 0x1
    addu $v0, $s3, $v0
    sh $zero, 0x7E($v0)
    slti $v0, $a3, 0x6
    bne $v0, $zero, .L801B0BE0
     nop
    addu $a3, $zero, $zero
.L801B0BE0:
    lw $v0, 0x70($s3)
    nop
    bne $a3, $v0, .L801B0BF4
     ori $v0, $zero, 0x6
    sw $v0, 0x0($s3)
.L801B0BF4:
    j .L801B0C0C
     sw $a3, 0x74($s3)
.L801B0BFC:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
    addiu $v0, $zero, -0x1
.L801B0C08:
    sw $v0, 0x0($s3)
.L801B0C0C:
    beq $s1, $zero, .L801B0C90
     lui $v1, 0xC
    lw $s2, 0x70($s3)
    lw $a3, 0x74($s3)
    sll $v0, $s2, 3
    addu $v0, $v0, $s3
    lwl $v1, 0x23($sp)
    lwr $v1, 0x20($sp)
    lwl $a0, 0x27($sp)
    lwr $a0, 0x24($sp)
    swl $v1, 0x7B($v0)
    swr $v1, 0x78($v0)
    swl $a0, 0x7F($v0)
    swr $a0, 0x7C($v0)
    addiu $s2, $s2, 0x1
    ori $v1, $zero, 0x1
    sh $v1, 0x7E($v0)
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801B0C60
     nop
    addu $s2, $zero, $zero
.L801B0C60:
    bne $s2, $a3, .L801B0C84
     sll $v0, $s2, 3
    addu $v0, $s3, $v0
    sh $zero, 0x7E($v0)
    addiu $a3, $s2, 0x1
    slti $v0, $a3, 0x6
    bne $v0, $zero, .L801B0C84
     nop
    addu $a3, $zero, $zero
.L801B0C84:
    sw $s2, 0x70($s3)
    sw $a3, 0x74($s3)
    lui $v1, 0xC
.L801B0C90:
    ori $v1, $v1, 0xC0C
    addu $a0, $s4, $zero
    ori $a1, $zero, 0xC
    addu $a2, $zero, $zero
    lw $s0, 0x74($s3)
    addu $s1, $zero, $zero
    sll $v0, $s0, 3
    addu $v0, $v0, $s3
    lwl $a3, 0x7B($v0)
    lwr $a3, 0x78($v0)
    lwl $t0, 0x7F($v0)
    lwr $t0, 0x7C($v0)
    swl $a3, %lo(D_1F80003B)($s4)
    swr $a3, %lo(D_1F800038)($s4)
    swl $t0, %lo(D_1F80003F)($s4)
    swr $t0, %lo(D_1F80003C)($s4)
    lwl $v0, %lo(D_1F80003B)($s4)
    lwr $v0, %lo(D_1F800038)($s4)
    lwl $a3, %lo(D_1F80003F)($s4)
    lwr $a3, %lo(D_1F80003C)($s4)
    swl $v0, %lo(D_1F800033)($s4)
    swr $v0, %lo(D_1F800030)($s4)
    swl $a3, %lo(D_1F800037)($s4)
    swr $a3, %lo(D_1F800034)($s4)
    lhu $v0, %lo(D_1F800030)($s4)
    addu $s2, $s0, $zero
    sw $v1, %lo(D_1F800068)($s4)
    sw $v1, %lo(D_1F800064)($s4)
    lhu $v1, %lo(D_1F800034)($s4)
    addiu $v0, $v0, -0x64
    sh $v0, %lo(D_1F800030)($s4)
    lhu $v0, %lo(D_1F800032)($s4)
    addiu $v1, $v1, -0x64
    sh $v1, %lo(D_1F800034)($s4)
    addiu $v0, $v0, -0x64
    jal PlaceMatraMagicTrailSection
     sh $v0, %lo(D_1F800032)($s4)
.L801B0D24:
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801B0D38
     addiu $a3, $s2, 0x1
    addu $s2, $zero, $zero
    addiu $a3, $s2, 0x1
.L801B0D38:
    slti $v0, $a3, 0x6
    bne $v0, $zero, .L801B0D4C
     sll $v0, $a3, 3
    addu $a3, $zero, $zero
    sll $v0, $a3, 3
.L801B0D4C:
    addu $v0, $s3, $v0
    lh $v0, 0x7E($v0)
    nop
    beq $v0, $zero, .L801B0D68
     addiu $s2, $s2, 0x1
    j .L801B0D24
     addiu $s1, $s1, 0x1
.L801B0D68:
    addu $s2, $s0, $zero
    ori $s0, $zero, 0x1
.L801B0D70:
    slti $v0, $s2, 0x6
    bne $v0, $zero, .L801B0D84
     addiu $a3, $s2, 0x1
    addu $s2, $zero, $zero
    addiu $a3, $s2, 0x1
.L801B0D84:
    slti $v0, $a3, 0x6
    bne $v0, $zero, .L801B0D98
     sll $v0, $a3, 3
    addu $a3, $zero, $zero
    sll $v0, $a3, 3
.L801B0D98:
    addu $a3, $s3, $v0
    lh $v0, 0x7E($a3)
    nop
    beq $v0, $zero, .L801B0E70
     sll $v0, $s2, 3
    addu $v0, $v0, $s3
    lwl $v1, 0x7B($v0)
    lwr $v1, 0x78($v0)
    lwl $a0, 0x7F($v0)
    lwr $a0, 0x7C($v0)
    swl $v1, %lo(D_1F800033)($s4)
    swr $v1, %lo(D_1F800030)($s4)
    swl $a0, %lo(D_1F800037)($s4)
    swr $a0, %lo(D_1F800034)($s4)
    lwl $v0, 0x7B($a3)
    lwr $v0, 0x78($a3)
    lwl $v1, 0x7F($a3)
    lwr $v1, 0x7C($a3)
    swl $v0, %lo(D_1F80003B)($s4)
    swr $v0, %lo(D_1F800038)($s4)
    swl $v1, %lo(D_1F80003F)($s4)
    swr $v1, %lo(D_1F80003C)($s4)
    addu $a0, $zero, $zero
    addu $v1, $s4, $zero
.L801B0DF8:
    lw $v0, 0x40($v1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x50($v1)
    slti $v0, $a0, 0x4
    bne $v0, $zero, .L801B0DF8
     addiu $v1, $v1, 0x4
    addu $a0, $s4, $zero
    ori $a1, $zero, 0x30
    lw $v0, %lo(D_1F800008)($s4)
    lw $v1, %lo(D_1F800068)($s4)
    addu $a2, $zero, $zero
    sw $v0, %lo(D_1F800060)($s4)
    jal PlaceMatraMagicTrailSection
     sw $v1, %lo(D_1F80006C)($s4)
    addu $a0, $s4, $zero
    addu $a1, $s0, $zero
    addu $a2, $s1, $zero
    jal DrawMatraMagicTrailPiece
     addu $a3, $zero, $zero
    bne $s0, $s1, .L801B0E68
     addiu $s2, $s2, 0x1
    lw $v0, 0x0($s3)
    nop
    slti $v0, $v0, 0x4
    beq $v0, $zero, .L801B0E68
     nop
    jal DrawMatraMagicMissile
     addu $a0, $s4, $zero
.L801B0E68:
    j .L801B0D70
     addiu $s0, $s0, 0x1
.L801B0E70:
    sll $v0, $s6, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x37
    bne $v0, $zero, .L801B0E90
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s5)
    addiu $v0, $zero, -0x1
    sw $v0, 0x0($s3)
.L801B0E90:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0EB4
     nop
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B0EB4:
    lw $ra, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @table m_matra 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801B0628
    .word .L801B0674
    .word .L801B07A8
    .word .L801B0948
    .word .L801B0B1C
    .word .L801B0BB8
    .word .L801B0BFC

# @routine m_matra 801B1558 LaunchMatraMagicMissiles
# WHAT IT DOES: Launches the missiles and waits for the end.
# HOW: One missile leaves in every frame when the next record is free. It goes round by round: in each round every target gets one, in an order that
#      is mixed anew. The first and the fourth missile to a target play the sound. A missile gets a random goal inside its target, the way there, and
#      a random direction across that way to swing in; its trail is emptied. When every target has got 8, a count begins: the targets are hit at 15
#      and the task ends at 20. Nothing happens while the battle is paused.
# Entry: nothing; the running task holds the next missile's number in valueC. Exit: the missiles.
.section .text.LaunchMatraMagicMissiles, "ax", @progbits
.globl LaunchMatraMagicMissiles
LaunchMatraMagicMissiles:
    addiu $sp, $sp, -0x98
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x94($sp)
    sw $s6, 0x90($sp)
    sw $s5, 0x8C($sp)
    sw $s4, 0x88($sp)
    sw $s3, 0x84($sp)
    sw $s2, 0x80($sp)
    sw $s1, 0x7C($sp)
    sw $s0, 0x78($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B1D28
     addu $s6, $v0, $v1
    lui $a0, %hi(matra_magic_round)
    lw $a0, %lo(matra_magic_round)($a0)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L801B1718
     nop
    lui $v1, %hi(matra_magic_target_count)
    lw $v1, %lo(matra_magic_target_count)($v1)
    nop
    beq $v1, $a0, .L801B15F4
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L801B15E0
     nop
    beq $v1, $zero, .L801B1708
     nop
    j .L801B1640
     nop
.L801B15E0:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L801B1604
     nop
    j .L801B1640
     nop
.L801B15F4:
    lui $at, %hi(matra_magic_target_order)
    sw $zero, %lo(matra_magic_target_order)($at)
    j .L801B1708
     nop
.L801B1604:
    jal func_80042BE0
     nop
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $s0, $v1, 1
    sll $v1, $s0, 1
    subu $s0, $v0, $v1
    addiu $v0, $s0, 0x1
    andi $v0, $v0, 0x1
    lui $at, %hi(matra_magic_target_order)
    sw $s0, %lo(matra_magic_target_order)($at)
    lui $at, %hi(D_801DE0D8)
    sw $v0, %lo(D_801DE0D8)($at)
    j .L801B1708
     nop
.L801B1640:
    lui $a0, %hi(matra_magic_target_count)
    lw $a0, %lo(matra_magic_target_count)($a0)
    nop
    blez $a0, .L801B1678
     addu $s0, $zero, $zero
    lui $v1, %hi(matra_magic_target_order)
    addiu $v1, $v1, %lo(matra_magic_target_order)
.L801B165C:
    sw $s0, 0x0($v1)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B165C
     addiu $v1, $v1, 0x4
    lui $a0, %hi(matra_magic_target_count)
    lw $a0, %lo(matra_magic_target_count)($a0)
.L801B1678:
    nop
    blez $a0, .L801B1708
     addu $s0, $zero, $zero
    lui $s1, %hi(matra_magic_target_order)
    addiu $s1, $s1, %lo(matra_magic_target_order)
    addu $s5, $s1, $zero
.L801B1690:
    subu $s2, $a0, $s0
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801B1708
     nop
    jal func_80042BE0
     nop
    div $zero, $v0, $s2
    bne $s2, $zero, .L801B16B8
     nop
    break 7
.L801B16B8:
    addiu $at, $zero, -0x1
    bne $s2, $at, .L801B16D0
     lui $at, 0x8000
    bne $v0, $at, .L801B16D0
     nop
    break 6
.L801B16D0:
    mfhi $v1
    lw $s3, 0x0($s1)
    lui $a0, %hi(matra_magic_target_count)
    lw $a0, %lo(matra_magic_target_count)($a0)
    addu $s4, $v1, $s0
    sll $v0, $s4, 2
    addu $v0, $v0, $s5
    lw $v1, 0x0($v0)
    addiu $s0, $s0, 0x1
    sw $v1, 0x0($s1)
    sw $s3, 0x0($v0)
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B1690
     addiu $s1, $s1, 0x4
.L801B1708:
    lui $at, %hi(matra_magic_round)
    sw $zero, %lo(matra_magic_round)($at)
    lui $at, %hi(matra_magic_order_at)
    sw $zero, %lo(matra_magic_order_at)($at)
.L801B1718:
    lui $v0, %hi(matra_magic_round)
    lw $v0, %lo(matra_magic_round)($v0)
    nop
    bne $v0, $zero, .L801B1C74
     nop
    lh $a0, 0x14($s6)
    nop
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    subu $v0, $v0, $a0
    sll $v0, $v0, 3
    lui $at, %hi(matra_magic_missiles)
    addiu $at, $at, %lo(matra_magic_missiles)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B1C74
     addu $a1, $a0, $zero
    addiu $v0, $a1, 0x1
    sh $v0, 0x14($s6)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1C
    bne $v0, $zero, .L801B1784
     addu $s3, $a0, $zero
    sh $zero, 0x14($s6)
.L801B1784:
    lui $a0, %hi(FlyMatraMagicMissile)
    addiu $a0, $a0, %lo(FlyMatraMagicMissile)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $a0, %hi(effect_tasks)
    addiu $a0, $a0, %lo(effect_tasks)
    lui $v1, %hi(matra_magic_order_at)
    lw $v1, %lo(matra_magic_order_at)($v1)
    addu $a0, $v0, $a0
    sh $s3, 0x4($a0)
    sll $v1, $v1, 2
    lui $at, %hi(matra_magic_target_order)
    addiu $at, $at, %lo(matra_magic_target_order)
    addu $at, $at, $v1
    lw $a3, 0x0($at)
    nop
    sll $v1, $a3, 2
    addu $v1, $v1, $a3
    sll $v1, $v1, 2
    lui $at, %hi(D_801DE066)
    addiu $at, $at, %lo(D_801DE066)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    sll $v0, $v0, 16
    sra $s1, $v0, 17
    mult $s1, $s1
    sra $s2, $v0, 16
    lui $at, %hi(D_801DE068)
    addiu $at, $at, %lo(D_801DE068)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_801DE068)
    addiu $at, $at, %lo(D_801DE068)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_801DE068)
    addiu $at, $at, %lo(D_801DE068)
    addu $at, $at, $v1
    lw $v1, 0x0($at)
    mflo $s1
    beq $v1, $v0, .L801B184C
     sll $s4, $s2, 1
    ori $v0, $zero, 0x4
    bne $v1, $v0, .L801B1858
     nop
.L801B184C:
    ori $v0, $zero, 0x1
    j .L801B185C
     sh $v0, 0x6($a0)
.L801B1858:
    sh $zero, 0x6($a0)
.L801B185C:
    sll $v0, $s3, 3
    subu $v0, $v0, $s3
    sll $v0, $v0, 2
    subu $v0, $v0, $s3
    sll $s3, $v0, 3
    lui $s5, %hi(D_801DC8E0)
    addiu $s5, $s5, %lo(D_801DC8E0)
    addu $v0, $s3, $s5
    lui $s0, %hi(matra_magic_origin)
    addiu $s0, $s0, %lo(matra_magic_origin)
    lui $at, %hi(matra_magic_missiles)
    addiu $at, $at, %lo(matra_magic_missiles)
    addu $at, $at, $s3
    sw $zero, 0x0($at)
    lwl $v1, 0x3($s0)
    lwr $v1, 0x0($s0)
    lwl $a0, 0x7($s0)
    lwr $a0, 0x4($s0)
    swl $v1, 0x3($v0)
    swr $v1, 0x0($v0)
    swl $a0, 0x7($v0)
    swr $a0, 0x4($v0)
    addiu $v1, $s5, -0x24
    addu $v1, $s3, $v1
    sll $v0, $a3, 2
    addu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_801DE063)
    addiu $at, $at, %lo(D_801DE063)
    addu $at, $at, $v0
    lwl $a0, 0x0($at)
    lui $at, %hi(D_801DE060)
    addiu $at, $at, %lo(D_801DE060)
    addu $at, $at, $v0
    lwr $a0, 0x0($at)
    lui $at, %hi(D_801DE067)
    addiu $at, $at, %lo(D_801DE067)
    addu $at, $at, $v0
    lwl $a1, 0x0($at)
    lui $at, %hi(D_801DE064)
    addiu $at, $at, %lo(D_801DE064)
    addu $at, $at, $v0
    lwr $a1, 0x0($at)
    swl $a0, 0x37($v1)
    swr $a0, 0x34($v1)
    swl $a1, 0x3B($v1)
    swr $a1, 0x38($v1)
    addiu $v0, $s5, 0x8
    addu $v0, $s3, $v0
    lwl $a0, 0x37($v1)
    lwr $a0, 0x34($v1)
    lwl $a1, 0x3B($v1)
    lwr $a1, 0x38($v1)
    swl $a0, 0x3($v0)
    swr $a0, 0x0($v0)
    swl $a1, 0x7($v0)
    swr $a1, 0x4($v0)
    jal func_80042BE0
     nop
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B1958
     nop
    break 7
.L801B1958:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B1970
     lui $at, 0x8000
    bne $v0, $at, .L801B1970
     nop
    break 6
.L801B1970:
    mfhi $v1
    lui $at, %hi(D_801DC8E8)
    addiu $at, $at, %lo(D_801DC8E8)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DC8E8)
    addiu $at, $at, %lo(D_801DC8E8)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B19B4
     nop
    break 7
.L801B19B4:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B19CC
     lui $at, 0x8000
    bne $v0, $at, .L801B19CC
     nop
    break 6
.L801B19CC:
    mfhi $v1
    lui $at, %hi(D_801DC8EA)
    addiu $at, $at, %lo(D_801DC8EA)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DC8EA)
    addiu $at, $at, %lo(D_801DC8EA)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    div $zero, $v0, $s4
    bne $s4, $zero, .L801B1A10
     nop
    break 7
.L801B1A10:
    addiu $at, $zero, -0x1
    bne $s4, $at, .L801B1A28
     lui $at, 0x8000
    bne $v0, $at, .L801B1A28
     nop
    break 6
.L801B1A28:
    mfhi $v1
    addu $v0, $s2, $zero
    lui $at, %hi(D_801DC8EE)
    addiu $at, $at, %lo(D_801DC8EE)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801DC8EC)
    addiu $at, $at, %lo(D_801DC8EC)
    addu $at, $at, $s3
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801DC928)
    addiu $at, $at, %lo(D_801DC928)
    addu $at, $at, $s3
    sw $s1, 0x0($at)
    lui $at, %hi(D_801DC92C)
    addiu $at, $at, %lo(D_801DC92C)
    addu $at, $at, $s3
    sw $zero, 0x0($at)
    lui $at, %hi(D_801DC930)
    addiu $at, $at, %lo(D_801DC930)
    addu $at, $at, $s3
    sw $zero, 0x0($at)
    subu $v1, $v1, $s2
    addu $v0, $v0, $v1
    lui $at, %hi(D_801DC8EC)
    addiu $at, $at, %lo(D_801DC8EC)
    addu $at, $at, $s3
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B1AB0
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B1AB0:
    sra $s1, $v0, 12
    sll $v0, $s1, 12
    subu $s1, $v1, $v0
    addu $a1, $a0, $zero
    lui $at, %hi(D_801DC8E8)
    addiu $at, $at, %lo(D_801DC8E8)
    addu $at, $at, $s3
    lh $a3, 0x0($at)
    lh $v0, 0x0($s0)
    lui $v1, %hi(D_801DC8A6)
    lh $v1, %lo(D_801DC8A6)($v1)
    subu $a3, $a3, $v0
    sw $a3, 0x10($sp)
    lui $at, %hi(D_801DC8EA)
    addiu $at, $at, %lo(D_801DC8EA)
    addu $at, $at, $s3
    lh $v0, 0x0($at)
    lui $t0, %hi(D_801DC8A8)
    lh $t0, %lo(D_801DC8A8)($t0)
    subu $v0, $v0, $v1
    addu $v1, $a3, $v0
    sw $v0, 0x14($sp)
    lui $at, %hi(D_801DC8EC)
    addiu $at, $at, %lo(D_801DC8EC)
    addu $at, $at, $s3
    lh $a2, 0x0($at)
    subu $v0, $zero, $v0
    sw $v1, 0x28($sp)
    subu $a2, $a2, $t0
    subu $v0, $v0, $a2
    subu $a3, $a3, $a2
    sw $a2, 0x18($sp)
    sw $v0, 0x20($sp)
    jal func_80039EC4
     sw $a3, 0x24($sp)
    addiu $s0, $sp, 0x20
    addu $a0, $s0, $zero
    jal func_80039EC4
     addu $a1, $s0, $zero
    addu $a0, $s1, $zero
    addiu $s1, $sp, 0x30
    addu $a1, $s1, $zero
    jal BuildAxisAngleMatrix
     addiu $a2, $sp, 0x10
    addu $a0, $s1, $zero
    addu $a1, $s0, $zero
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    addiu $v0, $s5, 0x18
    addu $v0, $s3, $v0
    lw $v1, 0x10($sp)
    lw $a0, 0x14($sp)
    lw $a1, 0x18($sp)
    lw $a2, 0x1C($sp)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    addiu $v0, $s5, 0x28
    addu $v0, $s3, $v0
    lw $v1, 0x20($sp)
    lw $a0, 0x24($sp)
    lw $a1, 0x28($sp)
    lw $a2, 0x2C($sp)
    sw $v1, 0x0($v0)
    sw $a0, 0x4($v0)
    sw $a1, 0x8($v0)
    sw $a2, 0xC($v0)
    ori $s1, $zero, 0x5
    addiu $v0, $s3, 0x28
.L801B1BC8:
    lui $at, %hi(D_801DC93A)
    addiu $at, $at, %lo(D_801DC93A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $s1, $s1, -0x1
    bgez $s1, .L801B1BC8
     addiu $v0, $v0, -0x8
    lui $v0, %hi(matra_magic_order_at)
    lw $v0, %lo(matra_magic_order_at)($v0)
    lui $v1, %hi(matra_magic_target_count)
    lw $v1, %lo(matra_magic_target_count)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(matra_magic_order_at)
    sw $v0, %lo(matra_magic_order_at)($at)
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B1C74
     addu $s2, $zero, $zero
    blez $v1, .L801B1C50
     addu $s0, $zero, $zero
    addu $a0, $v1, $zero
    addu $v1, $zero, $zero
.L801B1C1C:
    lui $at, %hi(D_801DE068)
    addiu $at, $at, %lo(D_801DE068)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L801B1C40
     addiu $v1, $v1, 0x14
    addiu $s2, $s2, 0x1
.L801B1C40:
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $a0
    bne $v0, $zero, .L801B1C1C
     nop
.L801B1C50:
    lui $v0, %hi(matra_magic_target_count)
    lw $v0, %lo(matra_magic_target_count)($v0)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B1C6C
     ori $v0, $zero, 0x1
    ori $v0, $zero, 0x2
.L801B1C6C:
    lui $at, %hi(matra_magic_round)
    sw $v0, %lo(matra_magic_round)($at)
.L801B1C74:
    lui $v1, %hi(matra_magic_round)
    lw $v1, %lo(matra_magic_round)($v1)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B1CFC
     ori $v0, $zero, 0xF
    lui $v1, %hi(matra_magic_end_frame)
    lw $v1, %lo(matra_magic_end_frame)($v1)
    nop
    bne $v1, $v0, .L801B1CE4
     nop
    lui $v0, %hi(matra_magic_target_count)
    lw $v0, %lo(matra_magic_target_count)($v0)
    nop
    blez $v0, .L801B1CE4
     addu $s0, $zero, $zero
    addu $s1, $zero, $zero
.L801B1CB4:
    lui $at, %hi(matra_magic_targets)
    addiu $at, $at, %lo(matra_magic_targets)
    addu $at, $at, $s1
    lw $a0, 0x0($at)
    jal ShowTargetHit
     addiu $s1, $s1, 0x14
    lui $v0, %hi(matra_magic_target_count)
    lw $v0, %lo(matra_magic_target_count)($v0)
    addiu $s0, $s0, 0x1
    slt $v0, $s0, $v0
    bne $v0, $zero, .L801B1CB4
     nop
.L801B1CE4:
    lui $v0, %hi(matra_magic_end_frame)
    lw $v0, %lo(matra_magic_end_frame)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(matra_magic_end_frame)
    sw $v0, %lo(matra_magic_end_frame)($at)
.L801B1CFC:
    lui $v0, %hi(matra_magic_end_frame)
    lw $v0, %lo(matra_magic_end_frame)($v0)
    nop
    slti $v0, $v0, 0x14
    bne $v0, $zero, .L801B1D18
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B1D18:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B1D28:
    lw $ra, 0x94($sp)
    lw $s6, 0x90($sp)
    lw $s5, 0x8C($sp)
    lw $s4, 0x88($sp)
    lw $s3, 0x84($sp)
    lw $s2, 0x80($sp)
    lw $s1, 0x7C($sp)
    lw $s0, 0x78($sp)
    addiu $sp, $sp, 0x98
    jr $ra
     nop

# @routine m_matra 801B1D54 SetUpMatraMagic
# WHAT IT DOES: Sets the enemy skill Matra Magic up.
# HOW: Finds the place and the size of every target, starts the task that launches the missiles, and keeps the attacker's place and size. The sizes
#      have a limit. The task ends at once.
# Entry: nothing; targets and attacker are in globals. Exit: the targets' records, the start of the missiles and how far they go out there.
.section .text.SetUpMatraMagic, "ax", @progbits
.globl SetUpMatraMagic
SetUpMatraMagic:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(matra_magic_target_count)
    lw $a0, %lo(matra_magic_target_count)($a0)
    addiu $v1, $zero, -0x1
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    lui $at, %hi(effect_tasks)
    addiu $at, $at, %lo(effect_tasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    blez $a0, .L801B1E48
     addu $s2, $zero, $zero
    addu $s1, $zero, $zero
.L801B1D9C:
    lui $at, %hi(matra_magic_targets)
    addiu $at, $at, %lo(matra_magic_targets)
    addu $at, $at, $s1
    lw $a0, 0x0($at)
    lui $a2, %hi(D_801DE060)
    addiu $a2, $a2, %lo(D_801DE060)
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $s0, $v0, 5
    subu $s0, $s0, $v0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    jal GetActorBonePosition
     addu $a2, $s1, $a2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    addiu $v1, $v0, 0x8C
    slti $v0, $v1, 0x4F3
    bne $v0, $zero, .L801B1E10
     addiu $s2, $s2, 0x1
    ori $v1, $zero, 0x4F2
.L801B1E10:
    lui $at, %hi(D_801DE066)
    addiu $at, $at, %lo(D_801DE066)
    addu $at, $at, $s1
    sh $v1, 0x0($at)
    lui $at, %hi(D_801DE068)
    addiu $at, $at, %lo(D_801DE068)
    addu $at, $at, $s1
    sw $zero, 0x0($at)
    lui $v0, %hi(matra_magic_target_count)
    lw $v0, %lo(matra_magic_target_count)($v0)
    nop
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B1D9C
     addiu $s1, $s1, 0x14
.L801B1E48:
    lui $a0, %hi(LaunchMatraMagicMissiles)
    addiu $a0, $a0, %lo(LaunchMatraMagicMissiles)
    jal StartEffectTask
     nop
    lui $a0, %hi(matra_magic_attacker)
    lw $a0, %lo(matra_magic_attacker)($a0)
    sll $v0, $v0, 5
    lui $at, %hi(D_80162D88)
    addiu $at, $at, %lo(D_80162D88)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_part_numbers)
    addiu $at, $at, %lo(actor_part_numbers)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    lui $a2, %hi(matra_magic_origin)
    addiu $a2, $a2, %lo(matra_magic_origin)
    jal GetActorBonePosition
     nop
    lui $a0, %hi(matra_magic_attacker)
    lw $a0, %lo(matra_magic_attacker)($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151CF2)
    addiu $at, $at, %lo(D_80151CF2)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_801DC8AA)
    sh $v0, %lo(D_801DC8AA)($at)
    addiu $v0, $v0, 0x1F4
    lui $at, %hi(matra_magic_reach)
    sh $v0, %lo(matra_magic_reach)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x76D
    bne $v0, $zero, .L801B1F1C
     ori $v0, $zero, 0x76C
    lui $at, %hi(matra_magic_reach)
    sh $v0, %lo(matra_magic_reach)($at)
.L801B1F1C:
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_matra 801B1F38 BeginMatraMagic
# WHAT IT DOES: Begins the enemy skill Matra Magic.
# HOW: Starts the task that changes the packet buffer, loads the textures, frees all missiles, puts the targets into a list, turns a direction by the
#      attacker's own turn, starts the task that sets the effect up and plays the sound.
# Entry: the targets as bits, the attacker. Exit: the list, the attacker and the counts in globals.
.section .text.BeginMatraMagic, "ax", @progbits
.globl BeginMatraMagic
BeginMatraMagic:
    addiu $sp, $sp, -0x48
    sw $s2, 0x40($sp)
    addu $s2, $a0, $zero
    sw $s1, 0x3C($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(MatraMagicPacketBufferTask)
    addiu $a0, $a0, %lo(MatraMagicPacketBufferTask)
    sw $ra, 0x44($sp)
    jal StartEffectTask
     sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(matra_magic_textures)
    addiu $a0, $a0, %lo(matra_magic_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(matra_magic_packet_task)
    sw $v0, %lo(matra_magic_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addiu $v1, $zero, -0x1
    ori $v0, $zero, 0x16C8
.L801B1F98:
    lui $at, %hi(matra_magic_missiles)
    addiu $at, $at, %lo(matra_magic_missiles)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $v0, -0xD8
    bgez $v0, .L801B1F98
     addu $a2, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    srav $v0, $s2, $v1
.L801B1FC0:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B1FE4
     nop
    lui $at, %hi(matra_magic_targets)
    addiu $at, $at, %lo(matra_magic_targets)
    addu $at, $at, $a0
    sw $v1, 0x0($at)
    addiu $a0, $a0, 0x14
    addiu $a2, $a2, 0x1
.L801B1FE4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B1FC0
     srav $v0, $s2, $v1
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    addu $a1, $s0, $zero
    ori $v0, $zero, 0x400
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    lui $at, %hi(matra_magic_missile_scale)
    sh $v0, %lo(matra_magic_missile_scale)($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    sh $zero, 0x10($sp)
    lui $at, %hi(D_80151E42)
    addiu $at, $at, %lo(D_80151E42)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(matra_magic_target_count)
    sw $a2, %lo(matra_magic_target_count)($at)
    lui $at, %hi(matra_magic_attacker)
    sw $s1, %lo(matra_magic_attacker)($at)
    lui $at, %hi(matra_magic_end_frame)
    sw $zero, %lo(matra_magic_end_frame)($at)
    lui $at, %hi(matra_magic_spare_a)
    sh $zero, %lo(matra_magic_spare_a)($at)
    lui $at, %hi(matra_magic_spare_b)
    sh $zero, %lo(matra_magic_spare_b)($at)
    lui $at, %hi(matra_magic_round)
    sw $v0, %lo(matra_magic_round)($at)
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v1, 0x12($sp)
    addu $a0, $s0, $zero
    lui $a1, %hi(matra_magic_forward)
    addiu $a1, $a1, %lo(matra_magic_forward)
    jal ApplyMatrixLV
     addu $a2, $a1, $zero
    lui $a0, %hi(SetUpMatraMagic)
    addiu $a0, $a0, %lo(SetUpMatraMagic)
    jal StartEffectTask
     nop
    jal GetTargetsSoundPan
     addu $a0, $s2, $zero
    ori $a0, $zero, 0x28
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x82
    lw $ra, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop
