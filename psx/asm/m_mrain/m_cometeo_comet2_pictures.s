# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mrain 801B0EA8 DrawMeteorainStillSmoke
# WHAT IT DOES: Draws one puff of smoke until its animation ends. Nothing here is known to start it.
# HOW: It does not move.
# Entry: nothing; the running task has the place and counts the frames. Exit: the packet pointer moves on.
.section .text.DrawMeteorainStillSmoke, "ax", @progbits
.globl DrawMeteorainStillSmoke
DrawMeteorainStillSmoke:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x2500
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_801D5800)
    addiu $s0, $s0, %lo(D_801D5800)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lhu $v0, 0x2($s1)
    addiu $a0, $s1, 0x4
    jal PlaceScaledBillboard
     sh $v0, 0x0($s0)
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(meteorain_packet_pointer)
    lw $a3, %lo(meteorain_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(meteorain_packet_pointer)
    sw $v0, %lo(meteorain_packet_pointer)($at)
    bne $v1, $zero, .L801B0F54
     nop
    lhu $v0, 0x2($s1)
    lui $v1, %hi(D_801D2A2C)
    lw $v1, %lo(D_801D2A2C)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0F54
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0F54:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
