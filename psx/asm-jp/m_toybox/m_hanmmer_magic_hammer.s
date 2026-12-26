# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toybox 801B0960 DrawToyBoxHammerPuffTask
# WHAT IT DOES: Draws one cloud of the dust that the hammer throws up and moves it.
# HOW: Goes through eight pictures that stand side by side in the texture, one a frame.
# Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
.section .text.DrawToyBoxHammerPuffTask, "ax", @progbits
.globl DrawToyBoxHammerPuffTask
DrawToyBoxHammerPuffTask:
    addiu $sp, $sp, -0x20
    addu $a2, $zero, $zero
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v0, 0x2($s1)
    lui $s0, %hi(D_801C1A18)
    addiu $s0, $s0, %lo(D_801C1A18)
    sll $v0, $v0, 5
    sb $v0, 0x0($s0)
    lh $a1, 0x12($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x4
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(toy_box_packet)
    lw $a3, %lo(toy_box_packet)($a3)
    jal DrawEffectSprite
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(toy_box_packet)
    sw $v0, %lo(toy_box_packet)($at)
    slti $v1, $v1, 0x7
    bne $v1, $zero, .L801B09E8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B09E8:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B0A28
     nop
    lhu $a0, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a1, 0x16($s1)
    lhu $v1, 0x8($s1)
    lhu $a2, 0x18($s1)
    addiu $a0, $a0, 0x1
    addu $v0, $v0, $a1
    addu $v1, $v1, $a2
    sh $v0, 0x4($s1)
    sh $v1, 0x8($s1)
    sh $a0, 0x2($s1)
.L801B0A28:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
