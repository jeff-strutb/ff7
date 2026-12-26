# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_graviga2 801B1CB8 EndDemi3AllTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame, and ends the effect.
# HOW: A task that changes between two buffers, as the other one is still being drawn. When no other effect task is left, it lets the stage get its
#      light back and ends.
# Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
.section .text.EndDemi3AllTask, "ax", @progbits
.globl EndDemi3AllTask
EndDemi3AllTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    lui $v1, %hi(demi_3_all_textures)
    addiu $v1, $v1, %lo(demi_3_all_textures)
    bne $v0, $zero, .L801B1CF8
     nop
    lui $v1, %hi(demi_3_all_packet_buffer)
    addiu $v1, $v1, %lo(demi_3_all_packet_buffer)
.L801B1CF8:
    lhu $v0, 0x2($s0)
    lui $at, %hi(demi_3_all_packet_pointer)
    sw $v1, %lo(demi_3_all_packet_pointer)($at)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B1D30
     sh $v0, 0x2($s0)
    addu $a0, $zero, $zero
    jal FadeStageBrightness
     ori $a1, $zero, 0x4
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801B1D30:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
