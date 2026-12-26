# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_energy 801B04C8 DrawEnergyShotCloud
# WHAT IT DOES: Draws one cloud of dust that stays in its place.
# HOW: Runs as a draw task and ends after the last picture of the sprite. The dome of light starts six of them a frame.
# Entry: nothing; the running draw task holds the place. Exit: the battle's packet pointer moves on.
.section .text.DrawEnergyShotCloud, "ax", @progbits
.globl DrawEnergyShotCloud
DrawEnergyShotCloud:
    addiu $sp, $sp, -0x18
    ori $a1, $zero, 0x2800
    addu $a2, $zero, $zero
    lui $v0, %hi(currentDrawTask)
    lh $v0, %lo(currentDrawTask)($v0)
    lui $v1, %hi(drawTasks)
    addiu $v1, $v1, %lo(drawTasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    jal PlaceScaledBillboard
     addiu $a0, $s0, 0x4
    lui $v1, %hi(D_801D7160)
    addiu $v1, $v1, %lo(D_801D7160)
    addiu $a0, $v1, -0x8
    ori $a2, $zero, 0xC
    lhu $v0, 0x2($s0)
    lui $a1, %hi(battle_frame)
    lw $a1, %lo(battle_frame)($a1)
    lui $a3, %hi(battle_packet_pointer)
    lw $a3, %lo(battle_packet_pointer)($a3)
    addiu $a1, $a1, 0x70
    jal DrawEffectSpriteFrame
     sh $v0, 0x0($v1)
    lui $v1, %hi(battle_paused)
    lbu $v1, %lo(battle_paused)($v1)
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    bne $v1, $zero, .L801B0570
     nop
    lhu $v0, 0x2($s0)
    lui $v1, %hi(D_801D6E5C)
    lw $v1, %lo(D_801D6E5C)($v1)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L801B0570
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B0570:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
