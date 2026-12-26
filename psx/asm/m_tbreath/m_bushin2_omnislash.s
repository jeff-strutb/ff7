# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tbreath 801B045C ElectricBlastPacketBufferTask
# WHAT IT DOES: Gives Electric Blast the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer lies where the textures were, which are in
#      video memory by then. The task ends itself when fewer than two effects' tasks are left.
# Entry: nothing; the running task's frame says which buffer is next. Exit: the packet pointer.
.section .text.ElectricBlastPacketBufferTask, "ax", @progbits
.globl ElectricBlastPacketBufferTask
ElectricBlastPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a1, $v0, $v1
    lh $v0, 0x2($a1)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    sll $v0, $v0, 2
    lui $at, %hi(electric_blast_packet_buffers)
    addiu $at, $at, %lo(electric_blast_packet_buffers)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lhu $v0, 0x2($a1)
    slti $v1, $v1, 0x2
    xori $v0, $v0, 0x1
    sh $v0, 0x2($a1)
    lui $at, %hi(electric_blast_packet_pointer)
    sw $a0, %lo(electric_blast_packet_pointer)($at)
    beq $v1, $zero, .L801B04B8
     addiu $v0, $zero, -0x1
    sh $v0, 0x0($a1)
.L801B04B8:
    jr $ra
     nop
