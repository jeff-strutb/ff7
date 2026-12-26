# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_brizag2 801B3F24 RunIce3AllPuff
# WHAT IT DOES: Draws one puff of smoke and moves it on.
# HOW: The picture stands upright; it is turned so that it points the way the puff flies. Ends at 7, with its last picture.
# Entry: nothing; the running task holds place, way, size and speed. Exit: the packet pointer moves on.
.section .text.RunIce3AllPuff, "ax", @progbits
.globl RunIce3AllPuff
RunIce3AllPuff:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $s1, 0x1F80
    ori $s1, $s1, 0x84
    lui $a0, %hi(ice3_all_puff_up)
    addiu $a0, $a0, %lo(ice3_all_puff_up)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x84
    lui $a2, 0x1F80
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lw $v0, 0xC($s0)
    lw $v1, 0x10($s0)
    lw $a3, 0x14($s0)
    lw $t0, 0x18($s0)
    sw $v0, 0x0($s1)
    sw $v1, 0x4($s1)
    sw $a3, 0x8($s1)
    sw $t0, 0xC($s1)
    jal AngleBetweenVectors
     ori $a2, $a2, 0x94
    addu $a0, $v0, $zero
    lui $a1, 0x1F80
    ori $a1, $a1, 0x54
    lui $a2, 0x1F80
    jal BuildAxisAngleMatrix
     ori $a2, $a2, 0x94
    lh $v0, 0x4($s0)
    lui $a0, 0x1F80
    lui $at, %hi(D_1F800068)
    sw $v0, %lo(D_1F800068)($at)
    lh $v0, 0x6($s0)
    ori $a0, $a0, 0x54
    lui $at, %hi(D_1F80006C)
    sw $v0, %lo(D_1F80006C)($at)
    lh $v0, 0x8($s0)
    lui $a1, 0x1F80
    lui $at, %hi(D_1F800070)
    sw $v0, %lo(D_1F800070)($at)
    lh $v0, 0x1C($s0)
    nop
    lui $at, %hi(D_1F80007C)
    sw $v0, %lo(D_1F80007C)($at)
    lui $at, %hi(D_1F800078)
    sw $v0, %lo(D_1F800078)($at)
    lui $at, %hi(D_1F800074)
    sw $v0, %lo(D_1F800074)($at)
    jal ScaleMatrix
     ori $a1, $a1, 0x74
    lui $a0, %hi(battle_camera_matrix)
    addiu $a0, $a0, %lo(battle_camera_matrix)
    lui $a1, 0x1F80
    ori $a1, $a1, 0x54
    lui $a2, 0x1F80
    jal CompMatrix
     ori $a2, $a2, 0x54
    lui $a0, 0x1F80
    jal SetRotMatrix
     ori $a0, $a0, 0x54
    lui $a0, 0x1F80
    jal SetTransMatrix
     ori $a0, $a0, 0x54
    lui $v1, %hi(D_801D920C)
    addiu $v1, $v1, %lo(D_801D920C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(ice3_all_next_packet)
    lw $a3, %lo(ice3_all_next_packet)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    lui $at, %hi(ice3_all_next_packet)
    sw $v0, %lo(ice3_all_next_packet)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B4080
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B4080:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B410C
     nop
    lh $a0, 0x1E($s0)
    lw $v0, 0x0($s1)
    nop
    mult $a0, $v0
    lhu $v1, 0x4($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lui $v0, %hi(D_1F800088)
    lw $v0, %lo(D_1F800088)($v0)
    nop
    mult $a0, $v0
    lhu $v1, 0x6($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x6($s0)
    lui $v0, %hi(D_1F80008C)
    lw $v0, %lo(D_1F80008C)($v0)
    nop
    mult $a0, $v0
    lhu $v0, 0x2($s0)
    lhu $v1, 0x8($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
.L801B410C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_brizag2 801B46E0 RunIce3AllSmoke
# WHAT IT DOES: Sends out eight puffs of smoke in each of nine frames.
# HOW: A puff starts on the ground or above it, half the spell's size from the middle or up to half as much again, and flies on outwards. Way, size
#      and speed are random. Ends at 16.
# Entry: nothing; the running task holds place and size. Exit: nothing.
.section .text.RunIce3AllSmoke, "ax", @progbits
.globl RunIce3AllSmoke
RunIce3AllSmoke:
    addiu $sp, $sp, -0x40
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B4964
     addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x9
    beq $v0, $zero, .L801B493C
     nop
    ori $s5, $zero, 0x2BC0
    lhu $v0, 0x10($s1)
    addu $s2, $zero, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 17
    sll $v0, $v0, 16
    sra $s4, $v0, 16
    sra $s3, $v0, 17
.L801B475C:
    lui $a0, %hi(RunIce3AllPuff)
    addiu $a0, $a0, %lo(RunIce3AllPuff)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    jal func_80042DA8
     addu $s0, $v0, $v1
    addu $v1, $v0, $zero
    bgez $v1, .L801B4794
     sra $v0, $v0, 12
    addiu $v0, $v1, 0xFFF
    sra $v0, $v0, 12
.L801B4794:
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    jal func_80042DA8
     sw $v0, 0x10($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B47BC
     sra $v0, $v0, 11
    addiu $v0, $v1, 0x7FF
    sra $v0, $v0, 11
.L801B47BC:
    sll $v0, $v0, 11
    subu $v0, $v0, $v1
    jal func_80042DA8
     sw $v0, 0x14($sp)
    addu $v1, $v0, $zero
    bgez $v1, .L801B47DC
     addiu $a0, $sp, 0x10
    addiu $v0, $v1, 0xFFF
.L801B47DC:
    sra $v0, $v0, 12
    sll $v0, $v0, 12
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x800
    addu $a1, $a0, $zero
    jal func_8003A08C
     sw $v0, 0x18($sp)
    jal func_80042DA8
     addiu $s2, $s2, 0x1
    div $zero, $v0, $s3
    bne $s3, $zero, .L801B4810
     nop
    break 7
.L801B4810:
    addiu $at, $zero, -0x1
    bne $s3, $at, .L801B4828
     lui $at, 0x8000
    bne $v0, $at, .L801B4828
     nop
    break 6
.L801B4828:
    mfhi $a0
    lw $v0, 0x10($sp)
    addu $a0, $s4, $a0
    mult $a0, $v0
    lhu $v1, 0x4($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x4($s0)
    lw $v0, 0x14($sp)
    nop
    mult $a0, $v0
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x6($s0)
    lw $v0, 0x18($sp)
    nop
    mult $a0, $v0
    lhu $v1, 0x8($s1)
    mflo $v0
    sra $v0, $v0, 12
    addu $v1, $v1, $v0
    sh $v1, 0x8($s0)
    lw $v0, 0x10($sp)
    lw $v1, 0x14($sp)
    lw $a0, 0x18($sp)
    lw $a1, 0x1C($sp)
    sw $v0, 0xC($s0)
    sw $v1, 0x10($s0)
    sw $a0, 0x14($s0)
    sw $a1, 0x18($s0)
    jal func_80042DA8
     nop
    lui $v1, 0x7878
    ori $v1, $v1, 0x7879
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 11
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    addu $v1, $v1, $a0
    sll $v1, $v1, 8
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xA00
    mult $s5, $v0
    mflo $v0
    sra $v0, $v0, 12
    jal func_80042DA8
     sh $v0, 0x1C($s0)
    lui $v1, 0x9C09
    ori $v1, $v1, 0xC09D
    mult $v0, $v1
    sra $a0, $v0, 31
    mfhi $v1
    addu $v1, $v1, $v0
    sra $v1, $v1, 7
    subu $v1, $v1, $a0
    sll $a0, $v1, 3
    subu $a0, $a0, $v1
    sll $v1, $a0, 4
    subu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x82
    sh $v0, 0x1E($s0)
    slti $v0, $s2, 0x8
    bne $v0, $zero, .L801B475C
     nop
.L801B493C:
    lh $v0, 0x2($s1)
    nop
    slti $v0, $v0, 0x10
    bne $v0, $zero, .L801B4954
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B4954:
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B4964:
    lw $ra, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop
