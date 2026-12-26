# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seija 801B0028 DoomOfTheLivingPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
# Entry: nothing; the running task's frame says which buffer. Exit: the buffer's address in the effect's global.
.section .text.DoomOfTheLivingPacketBufferTask, "ax", @progbits
.globl DoomOfTheLivingPacketBufferTask
DoomOfTheLivingPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(doom_of_the_living_packet_buffers)
    addiu $v1, $v1, %lo(doom_of_the_living_packet_buffers)
    sll $v0, $v0, 15
    addu $v0, $v0, $v1
    lui $at, %hi(doom_of_the_living_packet_pointer)
    sw $v0, %lo(doom_of_the_living_packet_pointer)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0080
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0080:
    jr $ra
     nop
