# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_siva 801B30DC DrawShivaGlitter
# WHAT IT DOES: Draws one piece of glitter.
# HOW: A sprite that always faces the viewer, one picture for each frame. It ends with the last picture.
# Entry: the piece. Exit: nothing.
.section .text.DrawShivaGlitter, "ax", @progbits
.globl DrawShivaGlitter
DrawShivaGlitter:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    addiu $a0, $s0, 0x4
    ori $a1, $zero, 0x2000
    sw $ra, 0x14($sp)
    jal PlaceShivaBillboard
     addu $a2, $zero, $zero
    lui $v1, %hi(D_801F02F0)
    addiu $v1, $v1, %lo(D_801F02F0)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B3174
     nop
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801D9C2C)
    lbu $v1, %lo(D_801D9C2C)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3174
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B3174:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_siva 801B3188 DrawShivaBreathParticleTask
# WHAT IT DOES: Draws one stream of the breath and lets glitter fall from it.
# HOW: A model that points along its way and has a size of its own. The glitter is counted for all streams together: every 256 units make a
#      piece, and each stream adds 160 in each frame. The task ends after 15 frames.
# Entry: the running task: the place, the way, the matrix, the size. Exit: nothing.
.section .text.DrawShivaBreathParticleTask, "ax", @progbits
.globl DrawShivaBreathParticleTask
DrawShivaBreathParticleTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a2, %hi(shiva_breath_work)
    lw $a2, %lo(shiva_breath_work)($a2)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lw $v1, 0x14($s1)
    lh $v0, 0x4($s1)
    nop
    sw $v0, 0x14($v1)
    lw $v1, 0x14($s1)
    lh $v0, 0x6($s1)
    nop
    sw $v0, 0x18($v1)
    lw $v1, 0x14($s1)
    lh $v0, 0x8($s1)
    lui $a0, %hi(shiva_view_matrix)
    addiu $a0, $a0, %lo(shiva_view_matrix)
    sw $v0, 0x1C($v1)
    lw $a1, 0x14($s1)
    jal CompMatrix
     addiu $a2, $a2, 0x18
    lui $v0, %hi(shiva_breath_work)
    lw $v0, %lo(shiva_breath_work)($v0)
    lh $v1, 0x18($s1)
    addiu $a0, $v0, 0x18
    addiu $a1, $v0, 0x8
    sw $v1, 0x10($v0)
    sw $v1, 0xC($v0)
    jal ScaleMatrix
     sw $v1, 0x8($v0)
    lui $a0, %hi(shiva_breath_work)
    lw $a0, %lo(shiva_breath_work)($a0)
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shiva_breath_work)
    lw $a0, %lo(shiva_breath_work)($a0)
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(shiva_breath_request)
    addiu $a0, $a0, %lo(shiva_breath_request)
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B33EC
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0xF
    bne $v0, $zero, .L801B32A8
     addiu $v0, $zero, -0x1
    j .L801B33EC
     sh $v0, 0x0($s1)
.L801B32A8:
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    subu $v0, $v0, $a0
    subu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x8($s1)
    lhu $a0, 0x10($s1)
    sh $v0, 0x4($s1)
    lui $v0, %hi(shiva_glitter_owed)
    lw $v0, %lo(shiva_glitter_owed)($v0)
    subu $v1, $v1, $a0
    addiu $v0, $v0, 0xA0
    lui $at, %hi(shiva_glitter_owed)
    sw $v0, %lo(shiva_glitter_owed)($at)
    slti $v0, $v0, 0x100
    bne $v0, $zero, .L801B33EC
     sh $v1, 0x8($s1)
    lui $s2, 0x51EB
    ori $s2, $s2, 0x851F
.L801B32FC:
    lui $a0, %hi(DrawShivaGlitter)
    addiu $a0, $a0, %lo(DrawShivaGlitter)
    jal AddShivaGlitter
     nop
    jal func_80042BE0
     addu $s0, $v0, $zero
    mult $v0, $s2
    lhu $a1, 0x4($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x4($s0)
    mult $v0, $s2
    lhu $a1, 0x6($s1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0x64
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s2
    sra $v1, $v0, 31
    lui $a2, %hi(shiva_glitter_owed)
    lw $a2, %lo(shiva_glitter_owed)($a2)
    lhu $a1, 0x8($s1)
    addiu $a2, $a2, -0x100
    addiu $a1, $a1, -0x64
    lui $at, %hi(shiva_glitter_owed)
    sw $a2, %lo(shiva_glitter_owed)($at)
    slti $a2, $a2, 0x100
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    beq $a2, $zero, .L801B32FC
     sh $a1, 0x8($s0)
.L801B33EC:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_siva 801B3408 BreatheShivaIceTask
# WHAT IT DOES: Lets the breath of ice stream out for 30 frames.
# HOW: Four streams in each frame, each in a way, with a speed and with a size of its own. Their matrices are used in turn, 60 of them.
# Entry: the running task. Exit: nothing.
.section .text.BreatheShivaIceTask, "ax", @progbits
.globl BreatheShivaIceTask
BreatheShivaIceTask:
    addiu $sp, $sp, -0x30
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x2C($sp)
    sw $s4, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3620
     addu $s3, $v0, $v1
    ori $s2, $zero, 0x400
    slti $v0, $s2, 0x100
    bne $v0, $zero, .L801B35F8
     nop
    lui $s4, %hi(shiva_breath_matrices)
    addiu $s4, $s4, %lo(shiva_breath_matrices)
.L801B3460:
    lui $a0, %hi(DrawShivaBreathParticleTask)
    addiu $a0, $a0, %lo(DrawShivaBreathParticleTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s1, $v0, $v1
    addiu $v0, $zero, -0xBB8
    sh $v0, 0x6($s1)
    ori $v0, $zero, 0x3E8
    sh $zero, 0x4($s1)
    jal func_80042BE0
     sh $v0, 0x8($s1)
    lui $v1, %hi(shiva_breath_start_work)
    lw $v1, %lo(shiva_breath_start_work)($v1)
    andi $v0, $v0, 0xFFF
    sh $v0, 0x0($v1)
    ori $v0, $zero, 0x400
    jal func_80042BE0
     sh $v0, 0x2($v1)
    addu $v1, $v0, $zero
    lui $a0, %hi(shiva_breath_start_work)
    lw $a0, %lo(shiva_breath_start_work)($a0)
    bgez $v1, .L801B34CC
     addiu $a1, $a0, 0x8
    addiu $v0, $v1, 0x3FF
.L801B34CC:
    sra $v0, $v0, 10
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    jal RotMatrixYXZ
     sh $v0, 0x4($a0)
    jal func_80042BE0
     addiu $s0, $s1, 0xC
    lui $v1, 0x1062
    ori $v1, $v1, 0x4DD3
    mult $v0, $v1
    sra $v1, $v0, 31
    lui $a1, %hi(shiva_breath_start_work)
    lw $a1, %lo(shiva_breath_start_work)($a1)
    nop
    addiu $a0, $a1, 0x8
    sh $zero, 0x2($a1)
    sh $zero, 0x4($a1)
    mfhi $a2
    sra $a2, $a2, 5
    subu $a2, $a2, $v1
    sll $v1, $a2, 5
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x5DC
    addu $a2, $s0, $zero
    jal ApplyMatrixSV
     sh $v0, 0x0($a1)
    lui $a1, %hi(shiva_next_breath_matrix)
    lw $a1, %lo(shiva_next_breath_matrix)($a1)
    addu $a0, $s0, $zero
    sll $a1, $a1, 5
    jal BuildDirectionMatrix
     addu $a1, $a1, $s4
    lui $v1, 0x8888
    lui $v0, %hi(shiva_next_breath_matrix)
    lw $v0, %lo(shiva_next_breath_matrix)($v0)
    ori $v1, $v1, 0x8889
    addiu $a0, $v0, 0x1
    mult $a0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $s4
    sra $v1, $a0, 31
    sw $v0, 0x14($s1)
    mfhi $v0
    addu $v0, $v0, $a0
    sra $v0, $v0, 5
    subu $v0, $v0, $v1
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v1, $v1, 2
    subu $a0, $a0, $v1
    lui $at, %hi(shiva_next_breath_matrix)
    sw $a0, %lo(shiva_next_breath_matrix)($at)
    jal func_80042BE0
     addiu $s2, $s2, -0x100
    lui $v1, 0x2AAA
    ori $v1, $v1, 0xAAAB
    mult $v0, $v1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 5
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 6
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x40
    sh $v0, 0x18($s1)
    slti $v0, $s2, 0x100
    beq $v0, $zero, .L801B3460
     nop
.L801B35F8:
    lhu $v0, 0x2($s3)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s3)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B3620
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s3)
.L801B3620:
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
