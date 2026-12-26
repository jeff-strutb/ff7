# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_renbaku 801B0000 ChainExplosionPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two
#      effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.ChainExplosionPacketBufferTask, "ax", @progbits
.globl ChainExplosionPacketBufferTask
ChainExplosionPacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(chain_explosion_second_packet_buffer)
    addiu $v1, $v1, %lo(chain_explosion_second_packet_buffer)
    bne $v0, $zero, .L801B0020
     nop
    lui $v1, %hi(chain_explosion_first_packet_buffer)
    addiu $v1, $v1, %lo(chain_explosion_first_packet_buffer)
.L801B0020:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(chain_explosion_packets)
    sw $v1, %lo(chain_explosion_packets)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B004C
     addiu $v0, $zero, -0x1
    lui $v1, %hi(chain_explosion_packet_buffer_task)
    lw $v1, %lo(chain_explosion_packet_buffer_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B004C:
    jr $ra
     nop
