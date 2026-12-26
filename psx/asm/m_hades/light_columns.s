# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hades 801B8150 RunHadesLightColumn
# WHAT IT DOES: A task that draws one column of light, which grows upwards and fades.
# HOW: The column stands in Hades' own space. It grows by a step that gets smaller, and goes a little to black from frame 8 on.
# Entry: nothing; the running task holds the angle (stepY) and the height (valueC) with its step (stepC). Exit: the task
#        ends after 14 frames, or at once when the summon is over.
.section .text.RunHadesLightColumn, "ax", @progbits
.globl RunHadesLightColumn
RunHadesLightColumn:
    addiu $sp, $sp, -0x58
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(summon_over)
    lw $a0, %lo(summon_over)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x50($sp)
    sw $s1, 0x4C($sp)
    sw $s0, 0x48($sp)
    sll $v0, $v0, 5
    bgez $a0, .L801B8190
     addu $s1, $v0, $v1
    addiu $v0, $zero, -0x1
    j .L801B82FC
     sh $v0, 0x0($s1)
.L801B8190:
    addiu $a0, $sp, 0x10
    addiu $s0, $sp, 0x18
    sh $zero, 0x10($sp)
    lhu $v0, 0xE($s1)
    addu $a1, $s0, $zero
    sh $zero, 0x14($sp)
    jal RotMatrix
     sh $v0, 0x12($sp)
    addu $a0, $s0, $zero
    ori $v0, $zero, 0x1000
    sw $zero, 0x2C($sp)
    sw $zero, 0x30($sp)
    sw $zero, 0x34($sp)
    sw $v0, 0x40($sp)
    sw $v0, 0x38($sp)
    lh $v0, 0x14($s1)
    addiu $a1, $sp, 0x38
    jal ScaleMatrix
     sw $v0, 0x3C($sp)
    lui $a0, %hi(hades_view)
    addiu $a0, $a0, %lo(hades_view)
    addu $a1, $s0, $zero
    jal CompMatrix
     addu $a2, $s0, $zero
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    lui $v0, %hi(column_model)
    addiu $v0, $v0, %lo(column_model)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    ori $v0, $zero, 0x8
    ori $a0, $zero, 0x80
    lui $at, %hi(D_1F800004)
    sw $v0, %lo(D_1F800004)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(D_1F800008)
    sh $zero, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F80000A)
    sh $a0, %lo(D_1F80000A)($at)
    lui $at, %hi(D_1F80000C)
    sh $v0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F80000E)
    sh $zero, %lo(D_1F80000E)($at)
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0x8
    bne $v0, $zero, .L801B8278
     ori $a2, $zero, 0xC
    addiu $v1, $v1, -0x8
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    subu $v0, $a0, $v0
    lui $at, %hi(D_1F80000A)
    sh $v0, %lo(D_1F80000A)($at)
.L801B8278:
    lui $a0, 0x1F80
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    jal DrawEffectModel
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    slti $v1, $v1, 0xE
    bne $v1, $zero, .L801B82B0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B82B0:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B82FC
     nop
    lhu $v0, 0xE($s1)
    lhu $a1, 0x2($s1)
    lhu $a0, 0x16($s1)
    lhu $v1, 0x16($s1)
    sh $v0, 0xE($s1)
    lhu $v0, 0x14($s1)
    addiu $a1, $a1, 0x1
    sh $a1, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x14($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $v1, 0x16($s1)
.L801B82FC:
    lw $ra, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x58
    jr $ra
     nop

# @routine m_hades 801B8314 StartHadesLightColumns
# WHAT IT DOES: A task that starts a column of light in every sixth frame.
# HOW: The first one comes in frame 2.
# Entry: nothing; the running task. Exit: the task ends with the summon.
.section .text.StartHadesLightColumns, "ax", @progbits
.globl StartHadesLightColumns
StartHadesLightColumns:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    bne $v0, $zero, .L801B83EC
     sw $s0, 0x10($sp)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $s1, %hi(effect_tasks)
    addiu $s1, $s1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $s0, $v0, $s1
    lhu $v0, 0x2($s0)
    nop
    sll $v1, $v0, 16
    sra $a0, $v1, 16
    slti $v0, $a0, 0x2
    bne $v0, $zero, .L801B83C4
     lui $v0, 0x2AAA
    ori $v0, $v0, 0xAAAB
    mult $a0, $v0
    sra $v0, $v1, 31
    mfhi $v1
    subu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    subu $v0, $a0, $v0
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L801B83C4
     nop
    lui $a0, %hi(RunHadesLightColumn)
    addiu $a0, $a0, %lo(RunHadesLightColumn)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    addu $v0, $v0, $s1
    ori $v1, $zero, 0x400
    sh $zero, 0xE($v0)
    sh $v1, 0x16($v0)
    sh $v1, 0x14($v0)
.L801B83C4:
    lui $v0, %hi(summon_over)
    lw $v0, %lo(summon_over)($v0)
    nop
    bgez $v0, .L801B83DC
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B83DC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B83EC:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
