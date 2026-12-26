# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_odin1 801B27DC ClearOdinLancePuffs
# WHAT IT DOES: Empties the list of puffs.
# HOW: A place is free when it has no routine.
# Entry: nothing. Exit: nothing.
.section .text.ClearOdinLancePuffs, "ax", @progbits
.globl ClearOdinLancePuffs
ClearOdinLancePuffs:
    ori $v1, $zero, 0x1F3
    lui $v0, %hi(D_801F7EE0)
    addiu $v0, $v0, %lo(D_801F7EE0)
.L801B27E8:
    sw $zero, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L801B27E8
     addiu $v0, $v0, -0x4
    jr $ra
     nop

# @routine m_odin1 801B2800 TakeOdinLancePuff
# WHAT IT DOES: Starts a puff with the routine that runs it.
# HOW: Takes the first free place.
# Entry: the routine. Exit: the puff, or 0 when all places are taken.
.section .text.TakeOdinLancePuff, "ax", @progbits
.globl TakeOdinLancePuff
TakeOdinLancePuff:
    addu $a1, $zero, $zero
    lui $a2, %hi(odin_lance_puff_list)
    lw $a2, %lo(odin_lance_puff_list)($a2)
    lui $v1, %hi(odin_lance_puff_routines)
    addiu $v1, $v1, %lo(odin_lance_puff_routines)
.L801B2814:
    lw $v0, 0x0($v1)
    nop
    bne $v0, $zero, .L801B2834
     addu $v0, $a2, $zero
    sw $a0, 0x0($v1)
    sh $zero, 0x0($v0)
    j .L801B284C
     sh $zero, 0x2($v0)
.L801B2834:
    addiu $a2, $a2, 0x14
    addiu $a1, $a1, 0x1
    slti $v0, $a1, 0x1F4
    bne $v0, $zero, .L801B2814
     addiu $v1, $v1, 0x4
    addu $v0, $zero, $zero
.L801B284C:
    jr $ra
     nop

# @routine m_odin1 801B2854 RunOdinLancePuffs
# WHAT IT DOES: A task that runs all puffs, once in each frame.
# HOW: A puff that has ended gives its place back.
# Entry: nothing; the running task. Exit: the task ends when no puff is left and no other task runs.
.section .text.RunOdinLancePuffs, "ax", @progbits
.globl RunOdinLancePuffs
RunOdinLancePuffs:
    addiu $sp, $sp, -0x28
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(odin_lance_puff_routines)
    addiu $s1, $s1, %lo(odin_lance_puff_routines)
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sll $v0, $v0, 5
    addu $s4, $v0, $v1
.L801B289C:
    lw $v0, 0x0($s1)
    nop
    beq $v0, $zero, .L801B28E8
     nop
    lui $a0, %hi(odin_lance_puff_list)
    lw $a0, %lo(odin_lance_puff_list)($a0)
    jalr $v0
     addu $a0, $s0, $a0
    lui $v0, %hi(odin_lance_puff_list)
    lw $v0, %lo(odin_lance_puff_list)($v0)
    nop
    addu $v0, $s0, $v0
    lh $v1, 0x0($v0)
    addiu $v0, $zero, -0x1
    bne $v1, $v0, .L801B28E4
     nop
    j .L801B28E8
     sw $zero, 0x0($s1)
.L801B28E4:
    addiu $s3, $s3, 0x1
.L801B28E8:
    addiu $s1, $s1, 0x4
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x1F4
    bne $v0, $zero, .L801B289C
     addiu $s0, $s0, 0x14
    bne $s3, $zero, .L801B2920
     nop
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    nop
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B2920
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B2920:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin1 801B3070 DrawOdinLanceWhirlPuff
# WHAT IT DOES: Draws and moves one puff of the whirl.
# HOW: A sprite that always faces the camera. Its pictures run over 45 frames. In the last 15 frames of the whirl all puffs go dark together,
#      by the frame of the whirl the puff began in (state). Its step gets smaller along x and y and larger along z.
# Entry: the puff. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceWhirlPuff, "ax", @progbits
.globl DrawOdinLanceWhirlPuff
DrawOdinLanceWhirlPuff:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(odin_lance_view_matrix)
    addiu $s0, $s0, %lo(odin_lance_view_matrix)
    sw $ra, 0x20($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(D_801F2864)
    addiu $s0, $s0, %lo(D_801F2864)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    lui $a0, %hi(D_801F286C)
    lw $a0, %lo(D_801F286C)($a0)
    nop
    blez $a0, .L801B30E8
     addiu $s0, $s0, -0x14
    ori $a1, $zero, 0x20
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
.L801B30E8:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lh $v1, 0x2($s1)
    lh $v0, 0x0($s1)
    nop
    addu $v1, $v1, $v0
    slti $v0, $v1, 0x50
    bne $v0, $zero, .L801B316C
     lui $v0, 0x2E20
    addiu $v1, $v1, -0x50
    lui $v0, 0x8888
    ori $v0, $v0, 0x8889
    sll $v1, $v1, 12
    mult $v1, $v0
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 3
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    subu $v0, $zero, $v0
    sra $v0, $v0, 12
    addiu $v0, $v0, 0x20
    lui $at, %hi(D_801F284A)
    sb $v0, %lo(D_801F284A)($at)
    lui $at, %hi(D_801F2849)
    sb $v0, %lo(D_801F2849)($at)
    lui $at, %hi(D_801F2848)
    sb $v0, %lo(D_801F2848)($at)
    j .L801B3178
     nop
.L801B316C:
    ori $v0, $v0, 0x2020
    lui $at, %hi(D_801F2848)
    sw $v0, %lo(D_801F2848)($at)
.L801B3178:
    lh $v1, 0x2($s1)
    lui $v0, %hi(D_801DBDA0)
    lbu $v0, %lo(D_801DBDA0)($v0)
    nop
    mult $v1, $v0
    mflo $v1
    lui $v0, 0xB60B
    ori $v0, $v0, 0x60B7
    mult $v1, $v0
    lui $t0, %hi(D_801F284C)
    addiu $t0, $t0, %lo(D_801F284C)
    addiu $a0, $t0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    mfhi $v0
    addu $v0, $v0, $v1
    sra $v0, $v0, 5
    sra $v1, $v1, 31
    subu $v0, $v0, $v1
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($t0)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B32A4
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    slti $v0, $v1, 0x2D
    beq $v0, $zero, .L801B3230
     addiu $v0, $zero, -0x1
    lh $v0, 0x0($s1)
    nop
    addu $v0, $v1, $v0
    slti $v0, $v0, 0x5F
    bne $v0, $zero, .L801B3238
     addiu $v0, $zero, -0x1
.L801B3230:
    j .L801B32A4
     sh $v0, 0x0($s1)
.L801B3238:
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 8
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    sra $v0, $v0, 8
    sh $v0, 0xC($s1)
    sll $v0, $v1, 8
    subu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    sra $v0, $v0, 8
    sh $v0, 0xE($s1)
    sll $v0, $v1, 6
    addu $v0, $v0, $v1
    sra $v0, $v0, 6
    sh $v0, 0x10($s1)
.L801B32A4:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin1 801B32BC RunOdinLanceWhirl
# WHAT IT DOES: A task that blows the whirl out of one point in the air, for 80 frames.
# HOW: Fifteen jets, five of them in each frame. A jet turns on by a sixteenth of a circle each time and takes another direction and speed after
#      a few times. The task also empties the list of puffs and starts the one that runs them.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.RunOdinLanceWhirl, "ax", @progbits
.globl RunOdinLanceWhirl
RunOdinLanceWhirl:
    addiu $sp, $sp, -0x38
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    sw $s6, 0x28($sp)
    sw $s5, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3630
     addu $s6, $v0, $v1
    lh $v0, 0x2($s6)
    nop
    bne $v0, $zero, .L801B334C
     ori $v0, $zero, 0xA8
.L801B3318:
    lui $at, %hi(D_801F2B8A)
    addiu $at, $at, %lo(D_801F2B8A)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    addiu $v0, $v0, -0xC
    bgez $v0, .L801B3318
     nop
    jal ClearOdinLancePuffs
     nop
    lui $a0, %hi(RunOdinLancePuffs)
    addiu $a0, $a0, %lo(RunOdinLancePuffs)
    jal StartEffectTask
     nop
.L801B334C:
    lhu $v0, 0x2($s6)
    nop
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0x50
    beq $v0, $zero, .L801B3618
     lui $v0, 0x5555
    ori $v0, $v0, 0x5556
    mult $a0, $v0
    sra $v0, $v1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 2
    addu $s2, $v1, $v0
    ori $v0, $zero, 0x1
    beq $v0, $zero, .L801B3620
     addu $s7, $s2, $zero
    lui $s5, 0x51EB
    ori $s5, $s5, 0x851F
    sll $v0, $s2, 1
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $v1, %hi(odin_lance_whirl_jets)
    addiu $v1, $v1, %lo(odin_lance_whirl_jets)
    addu $s3, $v0, $v1
    addiu $v1, $v1, 0x8
    addu $s4, $v0, $v1
    addu $s0, $v0, $zero
.L801B33D0:
    lui $a0, %hi(DrawOdinLanceWhirlPuff)
    addiu $a0, $a0, %lo(DrawOdinLanceWhirlPuff)
    jal TakeOdinLancePuff
     nop
    lhu $v1, 0x2($s6)
    addu $s1, $v0, $zero
    jal func_80042BE0
     sh $v1, 0x0($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x64
    jal func_80042BE0
     sh $v0, 0x4($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0x834
    jal func_80042BE0
     sh $v0, 0x6($s1)
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 6
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    addiu $v0, $v0, -0xC1C
    sh $v0, 0x8($s1)
    lui $at, %hi(D_801F2B8A)
    addiu $at, $at, %lo(D_801F2B8A)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    addiu $v1, $zero, -0x1
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801F2B8A)
    addiu $at, $at, %lo(D_801F2B8A)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B35A8
     nop
    jal func_80042BE0
     nop
    andi $v0, $v0, 0x7FF
    lui $v1, %hi(odin_lance_whirl_angle)
    lw $v1, %lo(odin_lance_whirl_angle)($v1)
    addiu $v0, $v0, 0x400
    addu $v0, $v0, $v1
    lui $at, %hi(odin_lance_whirl_angle)
    sw $v0, %lo(odin_lance_whirl_angle)($at)
    sh $v0, 0x0($s3)
    ori $v0, $zero, 0x400
    lui $at, %hi(D_801F2B82)
    addiu $at, $at, %lo(D_801F2B82)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    addu $v1, $v0, $zero
    bgez $v1, .L801B3524
     sra $v0, $v0, 7
    addiu $v0, $v1, 0x7F
    sra $v0, $v0, 7
.L801B3524:
    sll $v0, $v0, 7
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x180
    lui $at, %hi(D_801F2B84)
    addiu $at, $at, %lo(D_801F2B84)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    jal func_80042BE0
     nop
    mult $v0, $s5
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 4
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x64
    jal func_80042BE0
     sh $v0, 0x0($s4)
    srl $v1, $v0, 31
    addu $v1, $v0, $v1
    sra $v1, $v1, 1
    sll $v1, $v1, 1
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0x3
    lui $at, %hi(D_801F2B8A)
    addiu $at, $at, %lo(D_801F2B8A)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
.L801B35A8:
    lui $a0, %hi(odin_lance_whirl_jets)
    addiu $a0, $a0, %lo(odin_lance_whirl_jets)
    addu $a0, $s0, $a0
    lui $a1, %hi(odin_lance_whirl_work)
    lw $a1, %lo(odin_lance_whirl_work)($a1)
    addiu $s0, $s0, 0xC
    jal RotMatrixYXZ
     addiu $a1, $a1, 0x8
    addiu $s2, $s2, 0x1
    lui $a1, %hi(odin_lance_whirl_work)
    lw $a1, %lo(odin_lance_whirl_work)($a1)
    addiu $a2, $s1, 0xC
    sh $zero, 0x0($a1)
    lhu $v0, 0x0($s4)
    addiu $a0, $a1, 0x8
    sh $zero, 0x4($a1)
    jal ApplyMatrixSV
     sh $v0, 0x2($a1)
    lhu $v0, 0x0($s3)
    addiu $s4, $s4, 0xC
    addiu $v0, $v0, 0x100
    sh $v0, 0x0($s3)
    addiu $v0, $s7, 0x5
    slt $v0, $s2, $v0
    bne $v0, $zero, .L801B33D0
     addiu $s3, $s3, 0xC
    j .L801B3620
     nop
.L801B3618:
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s6)
.L801B3620:
    lhu $v0, 0x2($s6)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s6)
.L801B3630:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine m_odin1 801B3660 DrawOdinLanceVapour
# WHAT IT DOES: Draws and moves one puff of the vapour that rises from Odin and his horse.
# HOW: A sprite that always faces the camera, one picture in each frame. It goes up and back.
# Entry: the puff. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceVapour, "ax", @progbits
.globl DrawOdinLanceVapour
DrawOdinLanceVapour:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(odin_lance_view_matrix)
    addiu $s0, $s0, %lo(odin_lance_view_matrix)
    sw $ra, 0x20($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(D_801F2894)
    addiu $s0, $s0, %lo(D_801F2894)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    lui $a0, %hi(D_801F289C)
    lw $a0, %lo(D_801F289C)($a0)
    nop
    blez $a0, .L801B36D8
     addiu $s0, $s0, -0x14
    ori $a1, $zero, 0x20
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
.L801B36D8:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801F287C)
    addiu $v1, $v1, %lo(D_801F287C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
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
    bne $v1, $zero, .L801B3784
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DBDA0)
    lbu $v1, %lo(D_801DBDA0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3764
     addiu $v0, $zero, -0x1
    j .L801B3784
     sh $v0, 0x0($s1)
.L801B3764:
    lhu $v0, 0x4($s1)
    lhu $v1, 0x8($s1)
    sh $v0, 0x4($s1)
    lhu $v0, 0x6($s1)
    addiu $v1, $v1, -0x28
    sh $v1, 0x8($s1)
    addiu $v0, $v0, -0x14
    sh $v0, 0x6($s1)
.L801B3784:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin1 801B379C StartOdinLanceVapour
# WHAT IT DOES: A task that lets vapour rise from Odin and his horse for 30 frames.
# HOW: Three puffs in each frame, each near a part of the body taken by chance. The part's place is brought from the camera's space back into
#      the summon's.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartOdinLanceVapour, "ax", @progbits
.globl StartOdinLanceVapour
StartOdinLanceVapour:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3A00
     addu $s4, $v0, $v1
    lui $a0, %hi(odin_lance_view_matrix)
    addiu $a0, $a0, %lo(odin_lance_view_matrix)
    addu $s2, $zero, $zero
    lui $a1, %hi(odin_lance_vapour_work)
    lw $a1, %lo(odin_lance_vapour_work)($a1)
    addiu $s3, $a0, 0x14
    jal TransposeMatrix
     addiu $a1, $a1, 0x18
    lui $a0, %hi(odin_lance_vapour_work)
    lw $a0, %lo(odin_lance_vapour_work)($a0)
    lui $s1, 0x51EB
    jal SetRotMatrix
     addiu $a0, $a0, 0x18
    lui $a0, %hi(odin_lance_vapour_work)
    lw $a0, %lo(odin_lance_vapour_work)($a0)
    ori $s1, $s1, 0x851F
    jal SetTransMatrix
     addiu $a0, $a0, 0x18
.L801B3824:
    lui $a0, %hi(DrawOdinLanceVapour)
    addiu $a0, $a0, %lo(DrawOdinLanceVapour)
    jal TakeOdinLancePuff
     addiu $s2, $s2, 0x1
    jal func_80042BE0
     addu $s0, $v0, $zero
    lui $v1, %hi(D_80153FC4)
    lh $v1, %lo(D_80153FC4)($v1)
    nop
    div $zero, $v0, $v1
    bne $v1, $zero, .L801B3858
     nop
    break 7
.L801B3858:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801B3870
     lui $at, 0x8000
    bne $v0, $at, .L801B3870
     nop
    break 6
.L801B3870:
    mfhi $v1
    lhu $a1, 0x0($s3)
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015413C)
    addiu $at, $at, %lo(D_8015413C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $a0, %hi(odin_lance_vapour_work)
    lw $a0, %lo(odin_lance_vapour_work)($a0)
    subu $v1, $v1, $a1
    sh $v1, 0x0($a0)
    lui $at, %hi(D_80154140)
    addiu $at, $at, %lo(D_80154140)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lhu $a1, 0x4($s3)
    nop
    subu $v1, $v1, $a1
    sh $v1, 0x2($a0)
    lui $at, %hi(D_80154144)
    addiu $at, $at, %lo(D_80154144)
    addu $at, $at, $v0
    lhu $v0, 0x0($at)
    lhu $v1, 0x8($s3)
    addiu $a1, $a0, 0x8
    subu $v0, $v0, $v1
    jal ApplyRotMatrix
     sh $v0, 0x4($a0)
    jal func_80042BE0
     nop
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lui $a0, %hi(odin_lance_vapour_work)
    lw $a0, %lo(odin_lance_vapour_work)($a0)
    sll $v1, $v1, 4
    lhu $a0, 0x8($a0)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, -0x4B0
    jal func_80042BE0
     sh $a0, 0x4($s0)
    mult $v0, $s1
    lui $v1, %hi(odin_lance_vapour_work)
    lw $v1, %lo(odin_lance_vapour_work)($v1)
    nop
    lhu $a1, 0xC($v1)
    sra $v1, $v0, 31
    addiu $a1, $a1, -0xC8
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    sll $v1, $v1, 4
    subu $v0, $v0, $v1
    addu $a1, $a1, $v0
    jal func_80042BE0
     sh $a1, 0x6($s0)
    mult $v0, $s1
    sra $v1, $v0, 31
    mfhi $a0
    sra $a0, $a0, 7
    subu $a0, $a0, $v1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 3
    addu $v1, $v1, $a0
    lui $a0, %hi(odin_lance_vapour_work)
    lw $a0, %lo(odin_lance_vapour_work)($a0)
    sll $v1, $v1, 4
    lhu $a0, 0x10($a0)
    subu $v0, $v0, $v1
    addu $a0, $a0, $v0
    addiu $a0, $a0, 0x12C
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L801B3824
     sh $a0, 0x8($s0)
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1E
    bne $v0, $zero, .L801B3A00
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B3A00:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin1 801B3A24 DrawOdinLanceDust
# WHAT IT DOES: Draws and moves one puff of the dust round the horse.
# HOW: A sprite that always faces the camera, one picture in each frame. It gets slower along the ground and rises a little faster.
# Entry: the puff. Exit: the packet pointer moves on.
.section .text.DrawOdinLanceDust, "ax", @progbits
.globl DrawOdinLanceDust
DrawOdinLanceDust:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x18($sp)
    lui $s0, %hi(odin_lance_view_matrix)
    addiu $s0, $s0, %lo(odin_lance_view_matrix)
    sw $ra, 0x20($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addiu $a0, $s1, 0x4
    lui $s0, %hi(D_801F28C4)
    addiu $s0, $s0, %lo(D_801F28C4)
    addu $a1, $s0, $zero
    jal RotTrans
     addiu $a2, $sp, 0x10
    lui $a0, %hi(D_801F28CC)
    lw $a0, %lo(D_801F28CC)($a0)
    nop
    blez $a0, .L801B3A9C
     addiu $s0, $s0, -0x14
    ori $a1, $zero, 0x20
    sra $a0, $a0, 4
    sll $a0, $a0, 2
    lui $v0, %hi(battle_frame)
    lw $v0, %lo(battle_frame)($v0)
    addiu $a0, $a0, 0x70
    jal ChangeTexturePage
     addu $a0, $a0, $v0
.L801B3A9C:
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v1, %hi(D_801F28AC)
    addiu $v1, $v1, %lo(D_801F28AC)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s1)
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
    bne $v1, $zero, .L801B3B94
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    lui $v1, %hi(D_801DBDA0)
    lbu $v1, %lo(D_801DBDA0)($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B3B28
     addiu $v0, $zero, -0x1
    j .L801B3B94
     sh $v0, 0x0($s1)
.L801B3B28:
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0x10($s1)
    lh $a0, 0xC($s1)
    addu $v0, $v0, $v1
    sh $v0, 0x8($s1)
    sll $v0, $a0, 4
    subu $v0, $v0, $a0
    lh $v1, 0xE($s1)
    sra $v0, $v0, 4
    sh $v0, 0xC($s1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lh $v1, 0x10($s1)
    sra $v0, $v0, 5
    sh $v0, 0xE($s1)
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sra $v0, $v0, 4
    sh $v0, 0x10($s1)
.L801B3B94:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine m_odin1 801B3BAC StartOdinLanceDust
# WHAT IT DOES: A task that throws up dust round the middle of the summon's space for five frames.
# HOW: Five puffs in each frame, from 300 to 500 away on the side the summon looks to, and each flies outward and up.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.StartOdinLanceDust, "ax", @progbits
.globl StartOdinLanceDust
StartOdinLanceDust:
    addiu $sp, $sp, -0x28
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B3D9C
     addu $s4, $v0, $v1
    addu $s2, $zero, $zero
    lui $s3, 0x51EB
    ori $s3, $s3, 0x851F
.L801B3BF8:
    lui $a0, %hi(DrawOdinLanceDust)
    addiu $a0, $a0, %lo(DrawOdinLanceDust)
    jal TakeOdinLancePuff
     nop
    jal func_80042BE0
     addu $s1, $v0, $zero
    addu $v1, $v0, $zero
    lui $a0, %hi(odin_lance_dust_work)
    lw $a0, %lo(odin_lance_dust_work)($a0)
    bgez $v1, .L801B3C2C
     sra $v0, $v0, 8
    addiu $v0, $v1, 0xFF
    sra $v0, $v0, 8
.L801B3C2C:
    sll $v0, $v0, 8
    subu $v0, $v1, $v0
    addiu $v0, $v0, 0x100
    jal func_80042BE0
     sh $v0, 0x0($a0)
    addu $v1, $v0, $zero
    lui $a0, %hi(odin_lance_dust_work)
    lw $a0, %lo(odin_lance_dust_work)($a0)
    bgez $v1, .L801B3C5C
     sra $v0, $v0, 10
    addiu $v0, $v1, 0x3FF
    sra $v0, $v0, 10
.L801B3C5C:
    sll $v0, $v0, 10
    subu $v0, $v1, $v0
    addiu $v0, $v0, -0x200
    sh $v0, 0x2($a0)
    jal func_80042BE0
     sh $zero, 0x4($a0)
    addu $s0, $v0, $zero
    mult $s0, $s3
    lui $v0, %hi(odin_lance_dust_work)
    lw $v0, %lo(odin_lance_dust_work)($v0)
    nop
    lh $a0, 0x2($v0)
    sra $v0, $s0, 31
    mfhi $v1
    sra $v1, $v1, 6
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $s0, $s0, $v0
    jal rsin
     addiu $s0, $s0, 0x12C
    mult $s0, $v0
    lui $v1, %hi(odin_lance_dust_work)
    lw $v1, %lo(odin_lance_dust_work)($v1)
    sh $zero, 0x6($s1)
    mflo $v0
    sra $v0, $v0, 12
    sh $v0, 0x4($s1)
    lh $a0, 0x2($v1)
    jal rcos
     addiu $s2, $s2, 0x1
    mult $s0, $v0
    lui $a0, %hi(odin_lance_dust_work)
    lw $a0, %lo(odin_lance_dust_work)($a0)
    nop
    addiu $a1, $a0, 0x18
    mflo $v0
    sra $v0, $v0, 12
    jal RotMatrixYXZ
     sh $v0, 0x8($s1)
    lui $v0, %hi(odin_lance_dust_work)
    lw $v0, %lo(odin_lance_dust_work)($v0)
    nop
    sh $zero, 0x0($v0)
    jal func_80042BE0
     sh $zero, 0x2($v0)
    mult $v0, $s3
    lui $a1, %hi(odin_lance_dust_work)
    lw $a1, %lo(odin_lance_dust_work)($a1)
    sra $v1, $v0, 31
    addiu $a0, $a1, 0x18
    mfhi $a2
    sra $a2, $a2, 5
    subu $a2, $a2, $v1
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v1, $v1, 3
    addu $v1, $v1, $a2
    sll $v1, $v1, 2
    subu $v0, $v0, $v1
    addiu $v0, $v0, 0xC8
    addiu $a2, $s1, 0xC
    jal ApplyMatrixSV
     sh $v0, 0x4($a1)
    slti $v0, $s2, 0x5
    bne $v0, $zero, .L801B3BF8
     nop
    lhu $v0, 0x2($s4)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s4)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801B3D9C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s4)
.L801B3D9C:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
