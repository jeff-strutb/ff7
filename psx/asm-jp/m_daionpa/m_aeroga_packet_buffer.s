# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_daionpa 801B0020 GreatSoundWavePacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when
#      fewer than two effects' tasks are left.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.GreatSoundWavePacketBufferTask, "ax", @progbits
.globl GreatSoundWavePacketBufferTask
GreatSoundWavePacketBufferTask:
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sll $v0, $v0, 5
    addu $a0, $v0, $v1
    lh $v1, 0x2($a0)
    nop
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 14
    lui $v1, %hi(great_sound_wave_packet_buffers)
    addiu $v1, $v1, %lo(great_sound_wave_packet_buffers)
    addu $v0, $v0, $v1
    lui $at, %hi(great_sound_wave_packet_pointer)
    sw $v0, %lo(great_sound_wave_packet_pointer)($at)
    lhu $v0, 0x2($a0)
    lui $v1, %hi(effect_task_count)
    lh $v1, %lo(effect_task_count)($v1)
    xori $v0, $v0, 0x1
    slti $v1, $v1, 0x2
    beq $v1, $zero, .L801B0084
     sh $v0, 0x2($a0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($a0)
.L801B0084:
    jr $ra
     nop
