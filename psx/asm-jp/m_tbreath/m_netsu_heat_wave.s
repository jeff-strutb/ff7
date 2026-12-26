# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B0FFC DrawElectricBlastFragment
# WHAT IT DOES: Draws one glowing fragment that flies up from the ground.
# HOW: One of seven pictures that faces the camera. It rises by 300 a frame and gets darker for 15 frames.
# Entry: nothing; the running task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
.section .text.DrawElectricBlastFragment, "ax", @progbits
.globl DrawElectricBlastFragment
DrawElectricBlastFragment:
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
    lui $v1, %hi(D_801D7270)
    addiu $v1, $v1, %lo(D_801D7270)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x16($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(electric_blast_packet_pointer)
    lw $a3, %lo(electric_blast_packet_pointer)($a3)
    sh $v0, 0x0($v1)
    lh $v1, 0x2($s0)
    addiu $v0, $zero, -0x80
    sll $v1, $v1, 3
    subu $v0, $v0, $v1
    lui $at, %hi(D_801D726E)
    sb $v0, %lo(D_801D726E)($at)
    lui $at, %hi(D_801D726D)
    sb $v0, %lo(D_801D726D)($at)
    lui $at, %hi(D_801D726C)
    sb $v0, %lo(D_801D726C)($at)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $v0, %lo(electric_blast_packet_pointer)($at)
    bne $v1, $zero, .L801B10D0
     nop
    lhu $v0, 0x6($s0)
    lhu $v1, 0x2($s0)
    addiu $v0, $v0, -0x12C
    addiu $v1, $v1, 0x1
    sh $v1, 0x2($s0)
    sll $v1, $v1, 16
    sra $v1, $v1, 16
    sh $v0, 0x6($s0)
    ori $v0, $zero, 0xF
    bne $v1, $v0, .L801B10D0
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B10D0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
