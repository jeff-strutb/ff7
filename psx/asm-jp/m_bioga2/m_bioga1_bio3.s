# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_bioga2 801B0A50 Bio3AllPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer is the place of the textures, which are not
#      needed any more once they are loaded. It ends itself when fewer than two effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.Bio3AllPacketBufferTask, "ax", @progbits
.globl Bio3AllPacketBufferTask
Bio3AllPacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v0, 0x2($a0)
    lui $v1, %hi(bio3_all_textures)
    addiu $v1, $v1, %lo(bio3_all_textures)
    bne $v0, $zero, .L801B0A84
     nop
    lui $v1, %hi(bio3_all_packet_buffer)
    addiu $v1, $v1, %lo(bio3_all_packet_buffer)
.L801B0A84:
    lhu $v0, 0x2($a0)
    lui $at, %hi(bio3_all_packet_pointer)
    sw $v1, %lo(bio3_all_packet_pointer)($at)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0AB0
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0AB0:
    jr $ra
     nop
