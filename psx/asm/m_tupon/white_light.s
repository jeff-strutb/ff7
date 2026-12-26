# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tupon 801B5D00 DrawTyphonBackdrop
# WHAT IT DOES: Lays a cover over the stage that goes over to white in 20 frames. Then the stage is no longer drawn.
# HOW: A flat packet of the whole picture's size, between two changes of the way of mixing, so that only it is mixed. Two take turns, as one of
#      them is still being drawn.
# Entry: nothing; the running task counts the frames. Exit: stage_hide_flags hides the ground in the end.
.section .text.DrawTyphonBackdrop, "ax", @progbits
.globl DrawTyphonBackdrop
DrawTyphonBackdrop:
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
    lh $a0, 0x2($s1)
    nop
    slti $v0, $a0, 0x14
    beq $v0, $zero, .L801B5DFC
     lui $v1, 0x6666
    ori $v1, $v1, 0x6667
    sll $v0, $a0, 12
    mult $v0, $v1
    ori $a0, $zero, 0xFF
    ori $a1, $zero, 0xFF
    ori $a2, $zero, 0xFF
    sra $v0, $v0, 31
    mfhi $s0
    sra $s0, $s0, 3
    jal SetFarColor
     subu $s0, $s0, $v0
    lui $a0, %hi(typhon_backdrop_colour)
    addiu $a0, $a0, %lo(typhon_backdrop_colour)
    addu $a1, $s0, $zero
    lui $a2, %hi(typhon_backdrop_packet_set)
    lw $a2, %lo(typhon_backdrop_packet_set)($a2)
    lui $s0, %hi(D_801EDC98)
    addiu $s0, $s0, %lo(D_801EDC98)
    sll $a2, $a2, 4
    jal DpqColor
     addu $a2, $a2, $s0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x20
    jal ChangeTexturePage
     addiu $a0, $a0, 0x40A4
    addiu $s0, $s0, -0x4
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(typhon_backdrop_packet_set)
    lw $a1, %lo(typhon_backdrop_packet_set)($a1)
    addiu $a0, $a0, 0x40A4
    sll $a1, $a1, 4
    jal AddPrim
     addu $a1, $a1, $s0
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x40
    jal ChangeTexturePage
     addiu $a0, $a0, 0x40A4
    lui $v0, %hi(typhon_backdrop_packet_set)
    lw $v0, %lo(typhon_backdrop_packet_set)($v0)
    nop
    xori $v0, $v0, 0x1
    lui $at, %hi(typhon_backdrop_packet_set)
    sw $v0, %lo(typhon_backdrop_packet_set)($at)
    j .L801B5E20
     nop
.L801B5DFC:
    lui $v0, %hi(stage_hide_flags)
    lbu $v0, %lo(stage_hide_flags)($v0)
    addiu $v1, $zero, -0x1
    sh $v1, 0x0($s1)
    ori $v0, $v0, 0x4
    lui $at, %hi(stage_hide_flags)
    sb $v0, %lo(stage_hide_flags)($at)
    j .L801B5E44
     nop
.L801B5E20:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L801B5E44
     nop
    lhu $v0, 0x2($s1)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s1)
.L801B5E44:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_tupon 801B5E5C FlashTyphonWhite
# WHAT IT DOES: Lets the screen flash white: four frames to white and four back.
# HOW: In its frame 0 it has the white come up, in frame 4 it has it go again and ends the task. Nothing happens
#      while the battle is paused.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.FlashTyphonWhite, "ax", @progbits
.globl FlashTyphonWhite
FlashTyphonWhite:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L801B5ED4
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    nop
    bne $v1, $zero, .L801B5EAC
     ori $v0, $zero, 0x4
    jal StartTyphonWhite
     ori $a0, $zero, 0x4
    j .L801B5EC4
     nop
.L801B5EAC:
    bne $v1, $v0, .L801B5EC4
     nop
    jal EndTyphonWhite
     ori $a0, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B5EC4:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L801B5ED4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
