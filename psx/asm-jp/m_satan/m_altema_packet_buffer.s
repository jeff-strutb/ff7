# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_satan 801B008C SatanSlamPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
#      effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.SatanSlamPacketBufferTask, "ax", @progbits
.globl SatanSlamPacketBufferTask
SatanSlamPacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(satan_packets_b)
    addiu $v1, $v1, %lo(satan_packets_b)
    bne $v0, $zero, .L801B00AC
     nop
    lui $v1, %hi(satan_packets_a)
    addiu $v1, $v1, %lo(satan_packets_a)
.L801B00AC:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(satan_packet_pointer)
    sw $v1, %lo(satan_packet_pointer)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B00D8
     addiu $v0, $zero, -0x1
    lui $v1, %hi(satan_packet_task)
    lw $v1, %lo(satan_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B00D8:
    jr $ra
     nop
