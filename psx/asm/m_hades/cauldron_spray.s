# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B8D48 RunHadesCauldronSpray
# WHAT IT DOES: A task that sprays drops out of the cauldron.
# HOW: Draws all drops in Hades' own space and moves them up, out and down again; they grow, go from red to blue and back,
#      and are gone after 23 frames. New ones, ten or more in a frame, begin on a circle.
# Entry: nothing; the running task. Exit: the task ends after 29 frames.
.section .text.RunHadesCauldronSpray, "ax", @progbits
.globl RunHadesCauldronSpray
RunHadesCauldronSpray:
    addiu $sp, $sp, -0x60
    sw $s3, 0x44($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x40($sp)
    lui $s2, %hi(D_801F11BC)
    addiu $s2, $s2, %lo(D_801F11BC)
    sw $s1, 0x3C($sp)
    lui $s1, %hi(spray_matrix)
    addiu $s1, $s1, %lo(spray_matrix)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x58($sp)
    sw $s7, 0x54($sp)
    sw $s6, 0x50($sp)
    sw $s5, 0x4C($sp)
    sw $s4, 0x48($sp)
    sw $s0, 0x38($sp)
    sll $v0, $v0, 5
    addu $s5, $v0, $v1
    lui $v1, %hi(particles)
    lw $v1, %lo(particles)($v1)
    ori $v0, $zero, 0x9F60
    addu $s6, $v1, $v0
    addu $s0, $s6, $zero
.L801B8DB0:
    lh $v0, 0x0($s0)
    nop
    beq $v0, $zero, .L801B8F94
     addu $a1, $s1, $zero
    lhu $v0, 0x2($s0)
    nop
    andi $v0, $v0, 0xF
    sh $v0, 0x0($s2)
    lw $v0, 0x14($s0)
    lui $v1, 0x2E00
    or $v0, $v0, $v1
    sw $v0, -0x4($s2)
    lhu $v0, 0x1E($s0)
    nop
    sh $v0, 0x10($s1)
    sh $v0, 0x8($s1)
    sh $v0, 0x0($s1)
    lh $v0, 0x4($s0)
    lui $a0, %hi(hades_view)
    addiu $a0, $a0, %lo(hades_view)
    sw $v0, 0x14($s1)
    lh $v0, 0x6($s0)
    nop
    sw $v0, 0x18($s1)
    lh $v0, 0x8($s0)
    addiu $a2, $sp, 0x10
    jal CompMatrix
     sw $v0, 0x1C($s1)
    jal SetRotMatrix
     addu $a0, $s1, $zero
    jal SetTransMatrix
     addiu $a0, $sp, 0x10
    addiu $a0, $s2, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B8F94
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s0)
    lhu $v0, 0x8($s0)
    lhu $a0, 0x10($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0xC($s0)
    lhu $a1, 0xA($s0)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 22
    lhu $a0, 0x10($s0)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s0)
    lhu $v1, 0x1E($s0)
    sll $v0, $a0, 16
    sra $v0, $v0, 22
    subu $a0, $a0, $v0
    lhu $v0, 0xE($s0)
    sh $a0, 0x10($s0)
    lhu $a0, 0x12($s0)
    addu $v1, $v1, $a1
    sh $v1, 0x1E($s0)
    lhu $v1, 0x12($s0)
    addu $v0, $v0, $a0
    sh $v0, 0xE($s0)
    sll $v0, $v1, 16
    sra $v0, $v0, 20
    lh $a0, 0x1A($s0)
    subu $v1, $v1, $v0
    beq $a0, $zero, .L801B8F34
     sh $v1, 0x12($s0)
    lhu $v0, 0x14($s0)
    lhu $v1, 0x18($s0)
    nop
    subu $v0, $v0, $v1
    sh $v0, 0x14($s0)
    lhu $v0, 0x16($s0)
    lhu $v1, 0x18($s0)
    lh $a0, 0x14($s0)
    addu $v0, $v0, $v1
    bgez $a0, .L801B8F6C
     sh $v0, 0x16($s0)
    lhu $v0, 0x1A($s0)
    j .L801B8F64
     sh $zero, 0x14($s0)
.L801B8F34:
    lhu $v1, 0x14($s0)
    lhu $a0, 0x18($s0)
    lhu $v0, 0x16($s0)
    lhu $a1, 0x18($s0)
    addu $v1, $v1, $a0
    subu $v0, $v0, $a1
    sh $v0, 0x16($s0)
    sll $v0, $v0, 16
    bgez $v0, .L801B8F6C
     sh $v1, 0x14($s0)
    lhu $v0, 0x1A($s0)
    sh $zero, 0x16($s0)
.L801B8F64:
    xori $v0, $v0, 0x1
    sh $v0, 0x1A($s0)
.L801B8F6C:
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x17
    bne $v0, $zero, .L801B8F84
     nop
    sh $zero, 0x0($s0)
.L801B8F84:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B8F94:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x12C
    bne $v0, $zero, .L801B8DB0
     addiu $s0, $s0, 0x20
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B9348
     nop
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x1D
    bne $v0, $zero, .L801B8FE0
     addiu $v1, $zero, -0x1
    lh $v0, 0x2($s5)
    nop
    slti $v0, $v0, 0x1D
    beq $v0, $zero, .L801B9338
     sh $v1, 0x0($s5)
.L801B8FE0:
    jal func_80042DA8
     ori $s7, $zero, 0x1810
    lui $a2, 0x2AAA
    ori $a2, $a2, 0xAAAB
    lh $a0, 0x2($s5)
    ori $v1, $zero, 0x3B
    subu $v1, $v1, $a0
    mult $v1, $a2
    mfhi $a1
    mult $v0, $a2
    sra $v1, $v1, 31
    subu $a1, $a1, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addu $s4, $a1, $v0
    slti $v0, $s4, 0xA
    beq $v0, $zero, .L801B9040
     addu $s3, $zero, $zero
    ori $s4, $zero, 0xA
.L801B9040:
    blez $s4, .L801B9338
     addu $a0, $zero, $zero
.L801B9048:
    addu $v1, $s6, $zero
.L801B904C:
    lh $v0, 0x0($v1)
    nop
    beq $v0, $zero, .L801B9070
     slti $v0, $a0, 0x12C
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x12C
    bne $v0, $zero, .L801B904C
     addiu $v1, $v1, 0x20
    slti $v0, $a0, 0x12C
.L801B9070:
    beq $v0, $zero, .L801B9338
     sll $v0, $a0, 5
    addu $s1, $v0, $s6
    ori $v0, $zero, 0x1
    sh $v0, 0x0($s1)
    jal func_80042DA8
     sh $zero, 0x2($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B909C
     nop
    addiu $v0, $v1, 0xFFF
.L801B909C:
    sra $s2, $v0, 12
    sll $v0, $s2, 12
    jal func_80042DA8
     subu $s2, $v1, $v0
    lui $v1, 0x51EB
    ori $v1, $v1, 0x851F
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 7
    subu $a1, $a1, $v1
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v1, $v1, 3
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x3C
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x4($s1)
    lui $v1, 0x94F
    ori $v1, $v1, 0x2095
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 2
    subu $a1, $a1, $v1
    sll $v1, $a1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x23
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0x6($s1)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x8($s1)
    addu $v1, $v0, $zero
    bgez $v1, .L801B9170
     addiu $s3, $s3, 0x1
    addiu $v0, $v1, 0xF
.L801B9170:
    sra $v0, $v0, 4
    sll $v0, $v0, 4
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x20
    jal func_80042DA8
     sh $v0, 0xA($s1)
    lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $v1, $v0, 31
    mfhi $a1
    sra $a1, $a1, 5
    subu $a1, $a1, $v1
    sll $v1, $a1, 2
    addu $v1, $v1, $a1
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    jal rcos
     addiu $s0, $v0, 0x73
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0xC($s1)
    lui $v1, 0x1B4E
    ori $v1, $v1, 0x81B5
    mult $v0, $v1
    addu $a0, $s2, $zero
    sra $a1, $v0, 31
    mfhi $v1
    sra $v1, $v1, 4
    subu $v1, $v1, $a1
    sll $a1, $v1, 2
    addu $a1, $a1, $v1
    sll $v1, $a1, 4
    subu $v1, $v1, $a1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x190
    subu $v0, $zero, $v0
    jal rsin
     sh $v0, 0xE($s1)
    mult $v0, $s0
    mflo $v0
    sra $v0, $v0, 12
    subu $v0, $zero, $v0
    jal func_80042DA8
     sh $v0, 0x10($s1)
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
    addiu $v0, $v0, 0x1C
    jal func_80042DA8
     sh $v0, 0x12($s1)
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $s0, $v0, 0x6
    ori $v1, $zero, 0x80
    div $zero, $v1, $s0
    bne $s0, $zero, .L801B92B0
     nop
    break 7
.L801B92B0:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B92C8
     lui $at, 0x8000
    bne $v1, $at, .L801B92C8
     nop
    break 6
.L801B92C8:
    mflo $v1
    sh $zero, 0x16($s1)
    sh $zero, 0x1A($s1)
    ori $v0, $zero, 0x80
    sh $v0, 0x14($s1)
    jal func_80042DA8
     sh $v1, 0x18($s1)
    lui $v1, 0x2E8B
    ori $v1, $v1, 0xA2E9
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 9
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    subu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $s2, $v0, 0x800
    mult $s7, $s2
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x1E($s1)
    slt $v0, $s3, $s4
    bne $v0, $zero, .L801B9048
     addu $a0, $zero, $zero
.L801B9338:
    lhu $v0, 0x2($s5)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s5)
.L801B9348:
    lw $ra, 0x58($sp)
    lw $s7, 0x54($sp)
    lw $s6, 0x50($sp)
    lw $s5, 0x4C($sp)
    lw $s4, 0x48($sp)
    lw $s3, 0x44($sp)
    lw $s2, 0x40($sp)
    lw $s1, 0x3C($sp)
    lw $s0, 0x38($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine m_hades 801B98BC StartHadesCauldronSpray
# WHAT IT DOES: A task that starts the spray after two frames.
# HOW: Empties the places of all drops.
# Entry: nothing; the running task. Exit: the task ends with that start.
.section .text.StartHadesCauldronSpray, "ax", @progbits
.globl StartHadesCauldronSpray
StartHadesCauldronSpray:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L801B994C
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    ori $v0, $zero, 0x2
    bne $v1, $v0, .L801B993C
     nop
    lui $a0, %hi(RunHadesCauldronSpray)
    addiu $a0, $a0, %lo(RunHadesCauldronSpray)
    jal StartEffectTask
     nop
    lui $v0, %hi(particles)
    lw $v0, %lo(particles)($v0)
    ori $v1, $zero, 0x12B
    addiu $v0, $v0, 0x2560
.L801B991C:
    lui $at, 0x1
    addu $at, $v0, $at
    sh $zero, -0x60A0($at)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B991C
     addiu $v0, $v0, -0x20
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B993C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B994C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
