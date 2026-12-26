# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mizufuki 801B017C DrawMizufukiBurst
# WHAT IT DOES: Draws the burst at the attacker.
# HOW: A sprite twice as large as life. Ends after its last picture.
# Entry: nothing; the running task holds the place. Exit: the effect's packet pointer moves on.
.section .text.DrawMizufukiBurst, "ax", @progbits
.globl DrawMizufukiBurst
DrawMizufukiBurst:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D1D4C)
    addiu $v1, $v1, %lo(D_801D1D4C)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B0220
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(mizufuki_burst_picture_count)
    lw $v1, %lo(mizufuki_burst_picture_count)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0220
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0220:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_mizufuki 801B03B0 DrawMizufukiPuff
# WHAT IT DOES: Draws one puff that flies out of the fountain and moves it on.
# HOW: A sprite twice as large as life. Ends after its last picture.
# Entry: nothing; the running task holds place and step. Exit: the effect's packet pointer moves on.
.section .text.DrawMizufukiPuff, "ax", @progbits
.globl DrawMizufukiPuff
DrawMizufukiPuff:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D1D58)
    addiu $v1, $v1, %lo(D_801D1D58)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(mizufuki_packet_pointer)
    lw $a3, %lo(mizufuki_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(mizufuki_packet_pointer)
    sw $v0, %lo(mizufuki_packet_pointer)($at)
    bne $v1, $zero, .L801B0484
     nop
    lhu $v0, 0x4($s0)
    lhu $a0, 0xC($s0)
    lhu $v1, 0x6($s0)
    lhu $a1, 0xE($s0)
    addu $v0, $v0, $a0
    addu $v1, $v1, $a1
    sh $v1, 0x6($s0)
    lhu $v1, 0x8($s0)
    lhu $a0, 0x10($s0)
    sh $v0, 0x4($s0)
    lhu $v0, 0x2($s0)
    addu $v1, $v1, $a0
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sh $v1, 0x8($s0)
    lui $v1, %hi(D_801D1914)
    lw $v1, %lo(D_801D1914)($v1)
    sra $v0, $v0, 16
    bne $v0, $v1, .L801B0484
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0484:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
