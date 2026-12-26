# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_kien 801B0214 DrawKiengiriSpark
# WHAT IT DOES: Draws one spark at the target.
# HOW: One of six sprites that face the camera, one picture for each frame. It ends after the last picture.
# Entry: nothing; the running task holds the place, and in valueD which sprite it is. Exit: the packet pointer moves on.
.section .text.DrawKiengiriSpark, "ax", @progbits
.globl DrawKiengiriSpark
DrawKiengiriSpark:
    addiu $sp, $sp, -0x28
    ori $a1, $zero, 0x3000
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801C20DC)
    addiu $v1, $v1, %lo(D_801C20DC)
    addiu $a0, $v1, -0x8
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    ori $a2, $zero, 0xC
    sh $v0, 0x0($v1)
    lh $v0, 0x18($s0)
    lui $a3, %hi(kiengiri_packet_pointer)
    lw $a3, %lo(kiengiri_packet_pointer)($a3)
    sll $v0, $v0, 2
    lui $at, %hi(kiengiri_spark_animations)
    addiu $at, $at, %lo(kiengiri_spark_animations)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sw $v0, -0x8($v1)
    lui $at, %hi(kiengiri_packet_pointer)
    sw $v0, %lo(kiengiri_packet_pointer)($at)
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    lui $s1, %hi(kiengiri_spark_animations)
    addiu $s1, $s1, %lo(kiengiri_spark_animations)
    bne $v0, $zero, .L801B02F0
     nop
    lhu $v0, 0x2($s0)
    lh $v1, 0x18($s0)
    addiu $v0, $v0, 0x1
    sll $v1, $v1, 2
    addu $v1, $v1, $s1
    sh $v0, 0x2($s0)
    lw $v1, 0x0($v1)
    sll $v0, $v0, 16
    lw $v1, 0x4($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B02F0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B02F0:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
