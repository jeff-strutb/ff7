# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_matra 801B04A8 DrawMatraMagicBlast
# WHAT IT DOES: Draws the blast of one missile.
# HOW: One picture for each frame. It ends after frame 11. While the battle is paused it is drawn but does not go on.
# Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
.section .text.DrawMatraMagicBlast, "ax", @progbits
.globl DrawMatraMagicBlast
DrawMatraMagicBlast:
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
    lhu $v0, 0x2($s1)
    lui $s0, %hi(D_801B888C)
    addiu $s0, $s0, %lo(D_801B888C)
    sh $v0, 0x0($s0)
    lhu $a2, 0xC($s1)
    addiu $a0, $s1, 0x4
    sll $a2, $a2, 16
    sra $a1, $a2, 16
    sra $a2, $a2, 19
    jal PlaceScaledBillboard
     subu $a2, $zero, $a2
    addiu $a0, $s0, -0x8
    ori $a2, $zero, 0xC
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(matra_magic_packet_pointer)
    lw $a3, %lo(matra_magic_packet_pointer)($a3)
    jal DrawEffectSpriteFrame
     addiu $a1, $a1, 0x70
    lh $v1, 0x2($s1)
    lui $at, %hi(matra_magic_packet_pointer)
    sw $v0, %lo(matra_magic_packet_pointer)($at)
    slti $v1, $v1, 0xB
    bne $v1, $zero, .L801B0538
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s1)
.L801B0538:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B055C
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B055C:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
