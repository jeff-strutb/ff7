# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B0F78 DrawEmeraldBeamBubble
# WHAT IT DOES: Draws one bubble that flies away from the eye and moves it on.
# HOW: It flies slower to the sides and faster upwards in every frame, by an eighth. It gets darker from frame 10 on and ends after frame 16. While
#      the battle is paused it is drawn but does not move.
# Entry: nothing; the running task holds the place, the step and, in valueC, the size. Exit: the packet pointer moves on.
.section .text.DrawEmeraldBeamBubble, "ax", @progbits
.globl DrawEmeraldBeamBubble
DrawEmeraldBeamBubble:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s1, $v0, $v1
    lh $v1, 0x2($s1)
    nop
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0FD0
     addiu $v0, $v1, -0xA
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    addiu $v0, $zero, -0x80
    j .L801B0FD4
     subu $v0, $v0, $v1
.L801B0FD0:
    ori $v0, $zero, 0x80
.L801B0FD4:
    lui $s0, %hi(D_801D36A8)
    addiu $s0, $s0, %lo(D_801D36A8)
    lui $at, %hi(D_801D36AA)
    sb $v0, %lo(D_801D36AA)($at)
    lui $at, %hi(D_801D36A9)
    sb $v0, %lo(D_801D36A9)($at)
    sb $v0, 0x0($s0)
    lhu $a2, 0x14($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x4
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(emerald_beam_packets)
    lw $a3, %lo(emerald_beam_packets)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(emerald_beam_packets)
    sw $v0, %lo(emerald_beam_packets)($at)
    slti $v1, $v1, 0x10
    bne $v1, $zero, .L801B1048
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B1048:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B10D4
     nop
    lhu $a2, 0x2($s1)
    lhu $v0, 0x4($s1)
    lhu $a0, 0xC($s1)
    lhu $v1, 0x6($s1)
    lhu $a1, 0xE($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x4($s1)
    lhu $v0, 0x8($s1)
    lhu $a0, 0x10($s1)
    addu $v1, $v1, $a1
    sh $v1, 0x6($s1)
    lhu $v1, 0xC($s1)
    addiu $a2, $a2, 0x1
    sh $a2, 0x2($s1)
    addu $v0, $v0, $a0
    sh $v0, 0x8($s1)
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    lhu $a0, 0xE($s1)
    subu $v1, $v1, $v0
    sh $v1, 0xC($s1)
    lhu $v1, 0x10($s1)
    sll $v0, $a0, 16
    sra $v0, $v0, 19
    addu $a0, $a0, $v0
    sll $v0, $v1, 16
    sra $v0, $v0, 19
    subu $v1, $v1, $v0
    sh $a0, 0xE($s1)
    sh $v1, 0x10($s1)
.L801B10D4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
