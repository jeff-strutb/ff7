# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_q_shu 801B007C DrawAbsorbingAttackerSpark
# WHAT IT DOES: Draws one spark near the attacker.
# HOW: An animated sprite that faces the camera, one picture for each frame. It ends with its last picture.
# Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
.section .text.DrawAbsorbingAttackerSpark, "ax", @progbits
.globl DrawAbsorbingAttackerSpark
DrawAbsorbingAttackerSpark:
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
    lui $v1, %hi(D_801BDA98)
    addiu $v1, $v1, %lo(D_801BDA98)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(absorbing_packet_pointer)
    lw $a3, %lo(absorbing_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(absorbing_packet_pointer)
    sw $v0, %lo(absorbing_packet_pointer)($at)
    bne $v1, $zero, .L801B0124
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(absorbing_attacker_spark_pictures)
    lw $v1, %lo(absorbing_attacker_spark_pictures)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0124
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0124:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
