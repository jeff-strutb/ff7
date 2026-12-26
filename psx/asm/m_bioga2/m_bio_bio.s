# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga2 801B04A4 RunBio3AllBubble
# WHAT IT DOES: Draws one bubble that bursts.
# HOW: It stays in its place and shows a new picture in each of its 6 frames. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
.section .text.RunBio3AllBubble, "ax", @progbits
.globl RunBio3AllBubble
RunBio3AllBubble:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801E37E4)
    addiu $s0, $s0, %lo(D_801E37E4)
    sh $v0, 0x0($s0)
    lh $a1, 0x10($s1)
    jal PlaceScaledBillboard
     addiu $a0, $s1, 0x8
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(bio3_all_packet_pointer)
    lw $a3, %lo(bio3_all_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(bio3_all_packet_pointer)
    sw $v0, %lo(bio3_all_packet_pointer)($at)
    bne $v1, $zero, .L801B054C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x6
    bne $v0, $zero, .L801B054C
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B054C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
