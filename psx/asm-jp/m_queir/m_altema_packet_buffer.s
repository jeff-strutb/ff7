# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_queir 801B0020 Quake2PacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
#      effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.Quake2PacketBufferTask, "ax", @progbits
.globl Quake2PacketBufferTask
Quake2PacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(quake2_second_packet_buffer)
    addiu $v1, $v1, %lo(quake2_second_packet_buffer)
    bne $v0, $zero, .L801B0040
     nop
    lui $v1, %hi(quake2_first_packet_buffer)
    addiu $v1, $v1, %lo(quake2_first_packet_buffer)
.L801B0040:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(quake2_packet)
    sw $v1, %lo(quake2_packet)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B006C
     addiu $v0, $zero, -0x1
    lui $v1, %hi(quake2_packet_buffer_task)
    lw $v1, %lo(quake2_packet_buffer_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B006C:
    jr $ra
     nop
