# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lasboss2 801B0C28 AddSuperNovaSpeck
# WHAT IT DOES: Puts one more speck far before the camera.
# HOW: Takes the first free place in the list. How far it is from the middle is left to chance. An angle is worked out and not used.
# Entry: nothing. Exit: one more speck in use, if one was free.
.section .text.AddSuperNovaSpeck, "ax", @progbits
.globl AddSuperNovaSpeck
AddSuperNovaSpeck:
    addiu $sp, $sp, -0x20
    addu $a0, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, 0x576
    ori $s1, $s1, 0x19F1
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $a0, 16
.L801B0C48:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $s0, $v1, 2
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L801B0D5C
     addiu $v0, $a0, 0x1
    jal func_80042DA8
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CD71A)
    addiu $at, $at, %lo(D_801CD71A)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x5DC
    lui $at, %hi(D_801CD71C)
    addiu $at, $at, %lo(D_801CD71C)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042DA8
     nop
    mult $v0, $s1
    ori $v1, $zero, 0x2EE0
    lui $at, %hi(D_801CD720)
    addiu $at, $at, %lo(D_801CD720)
    addu $at, $at, $s0
    sh $v1, 0x0($at)
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x5DC
    lui $at, %hi(D_801CD71E)
    addiu $at, $at, %lo(D_801CD71E)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    j .L801B0D74
     nop
.L801B0D5C:
    addu $a0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801B0C48
     sll $v0, $a0, 16
.L801B0D74:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_lasboss2 801B0D8C RunSuperNovaSpecks
# WHAT IT DOES: A task that draws all specks and moves them on, for 120 frames.
# HOW: Each is one half clear dot. While they are drawn, the middle of the picture lies at 160, 90. Four new ones come in each frame, and one lasts
#      30 frames. From frame 88 on they get darker.
# Entry: nothing; the running task has the light. Exit: nothing.
.section .text.RunSuperNovaSpecks, "ax", @progbits
.globl RunSuperNovaSpecks
RunSuperNovaSpecks:
    addiu $sp, $sp, -0x38
    addiu $a0, $sp, 0x10
    addiu $a1, $sp, 0x14
    sw $s2, 0x28($sp)
    addu $s2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    jal ReadGeomOffset
     addu $s3, $v0, $v1
    ori $a0, $zero, 0xA0
    jal SetGeomOffset
     ori $a1, $zero, 0x5A
    lui $s0, %hi(super_nova_speck_matrix)
    addiu $s0, $s0, %lo(super_nova_speck_matrix)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    sll $v1, $s2, 16
.L801B0DF4:
    sra $v1, $v1, 16
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $a1, $v0, 2
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L801B0EA4
     addiu $v0, $s2, 0x1
    lui $s0, %hi(super_nova_next_packet)
    lw $s0, %lo(super_nova_next_packet)($s0)
    lui $a0, %hi(D_801CD71C)
    addiu $a0, $a0, %lo(D_801CD71C)
    addu $a0, $a1, $a0
    addiu $a2, $sp, 0x18
    addiu $a3, $sp, 0x1C
    jal RotTransPers
     addiu $a1, $s0, 0x8
    addu $s1, $v0, $zero
    blez $s1, .L801B0EA4
     addiu $v0, $s2, 0x1
    jal SetTile1
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal SetSemiTrans
     ori $a1, $zero, 0x1
    addu $a1, $s0, $zero
    sra $a0, $s1, 2
    lbu $v0, 0x1A($s3)
    sll $a0, $a0, 2
    sb $v0, 0x6($s0)
    sb $v0, 0x5($s0)
    sb $v0, 0x4($s0)
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal AddPrim
     addu $a0, $a0, $v0
    addiu $v0, $s0, 0xC
    lui $at, %hi(super_nova_next_packet)
    sw $v0, %lo(super_nova_next_packet)($at)
    addiu $v0, $s2, 0x1
.L801B0EA4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801B0DF4
     sll $v1, $s2, 16
    lw $a0, 0x10($sp)
    lw $a1, 0x14($sp)
    jal SetGeomOffset
     nop
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B1004
     addu $s2, $zero, $zero
.L801B0EE0:
    jal AddSuperNovaSpeck
     nop
    addiu $v0, $s2, 0x1
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x4
    bne $v0, $zero, .L801B0EE0
     ori $a1, $zero, 0x1E
    addu $s2, $zero, $zero
    lui $a2, %hi(super_nova_specks)
    addiu $a2, $a2, %lo(super_nova_specks)
    sll $v0, $s2, 16
.L801B0F14:
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $a0, $v1, 2
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    nop
    beq $v0, $zero, .L801B0FA4
     addiu $v0, $s2, 0x1
    lui $at, %hi(D_801CD720)
    addiu $at, $at, %lo(D_801CD720)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x190
    lui $at, %hi(D_801CD720)
    addiu $at, $at, %lo(D_801CD720)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801CD71A)
    addiu $at, $at, %lo(D_801CD71A)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    addu $v1, $a0, $a2
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $a1, .L801B0FA4
     addiu $v0, $s2, 0x1
    lui $at, %hi(super_nova_specks)
    addiu $at, $at, %lo(super_nova_specks)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
.L801B0FA4:
    addu $s2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x64
    bne $v0, $zero, .L801B0F14
     sll $v0, $s2, 16
    lh $v0, 0x2($s3)
    nop
    slti $v0, $v0, 0x58
    bne $v0, $zero, .L801B0FE0
     ori $v1, $zero, 0x78
    lhu $v0, 0x1A($s3)
    nop
    addiu $v0, $v0, -0x4
    sh $v0, 0x1A($s3)
.L801B0FE0:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B1004
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B1004:
    lw $ra, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop
