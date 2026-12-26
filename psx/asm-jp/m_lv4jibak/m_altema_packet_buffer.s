# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lv4jibak 801B001C Level4SuicidePacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
#      effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.Level4SuicidePacketBufferTask, "ax", @progbits
.globl Level4SuicidePacketBufferTask
Level4SuicidePacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(level4_suicide_second_packet_buffer)
    addiu $v1, $v1, %lo(level4_suicide_second_packet_buffer)
    bne $v0, $zero, .L801B003C
     nop
    lui $v1, %hi(level4_suicide_first_packet_buffer)
    addiu $v1, $v1, %lo(level4_suicide_first_packet_buffer)
.L801B003C:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(level4_suicide_packet_pointer)
    sw $v1, %lo(level4_suicide_packet_pointer)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0068
     addiu $v0, $zero, -0x1
    lui $v1, %hi(level4_suicide_packet_task)
    lw $v1, %lo(level4_suicide_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B0068:
    jr $ra
     nop
