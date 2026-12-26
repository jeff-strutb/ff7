# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B20CC DrawTyphonWhite
# WHAT IT DOES: A task that keeps a grey or white cover on the picture and changes how bright it is.
# HOW: When the cover is all white its step is taken away and it stays; when it is gone the task ends. While the battle is
#      halted nothing changes. Two packets take turns, as one of them is still being drawn.
# Entry: nothing; the running task has the level. Exit: typhon_white_task is 0 once the cover is gone.
.section .text.DrawTyphonWhite, "ax", @progbits
.globl DrawTyphonWhite
DrawTyphonWhite:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B214C
     addu $v1, $v0, $v1
    lw $a0, 0xC($v1)
    nop
    beq $a0, $zero, .L801B214C
     nop
    lw $v0, 0x4($v1)
    nop
    addu $v0, $v0, $a0
    bgtz $v0, .L801B2134
     sw $v0, 0x4($v1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
    lui $at, %hi(typhon_white_task)
    sw $zero, %lo(typhon_white_task)($at)
    j .L801B21B8
     nop
.L801B2134:
    ori $a0, $zero, 0xFFFF
    slt $v0, $a0, $v0
    beq $v0, $zero, .L801B214C
     nop
    sw $a0, 0x4($v1)
    sw $zero, 0xC($v1)
.L801B214C:
    lui $a2, %hi(typhon_white_packets)
    addiu $a2, $a2, %lo(typhon_white_packets)
    lui $a0, %hi(typhon_white_packet_set)
    lw $a0, %lo(typhon_white_packet_set)($a0)
    lbu $v0, 0x5($v1)
    sll $a0, $a0, 4
    addu $v1, $a0, $a2
    sb $v0, 0x6($v1)
    sb $v0, 0x5($v1)
    lui $at, %hi(D_801EDA94)
    addiu $at, $at, %lo(D_801EDA94)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lui $a1, %hi(typhon_white_packet_set)
    lw $a1, %lo(typhon_white_packet_set)($a1)
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    sll $a1, $a1, 4
    addiu $a0, $a0, 0x4088
    jal AddPrim
     addu $a1, $a1, $a2
    lui $v0, %hi(typhon_white_packet_set)
    lw $v0, %lo(typhon_white_packet_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(typhon_white_packet_set)
    sw $v0, %lo(typhon_white_packet_set)($at)
.L801B21B8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tupon 801B21C8 StartTyphonWhite
# WHAT IT DOES: Turns the screen white over some frames.
# HOW: There is one task for it; while it runs no other is started.
# Entry: the number of frames. Exit: typhon_white_task, the task.
.section .text.StartTyphonWhite, "ax", @progbits
.globl StartTyphonWhite
StartTyphonWhite:
    lui $v0, %hi(typhon_white_task)
    lw $v0, %lo(typhon_white_task)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L801B2244
     sw $ra, 0x14($sp)
    lui $a0, %hi(DrawTyphonWhite)
    addiu $a0, $a0, %lo(DrawTyphonWhite)
    jal StartEffectTask
     nop
    lui $a0, 0x1
    div $zero, $a0, $s0
    bne $s0, $zero, .L801B2208
     nop
    break 7
.L801B2208:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L801B2220
     lui $at, 0x8000
    bne $a0, $at, .L801B2220
     nop
    break 6
.L801B2220:
    mflo $a0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(typhon_white_task)
    sw $v0, %lo(typhon_white_task)($at)
    sw $zero, 0x4($v0)
    sw $a0, 0xC($v0)
.L801B2244:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
