# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wep3 801B226C StartEmeraldBeamTasks
# WHAT IT DOES: Starts the attack Emerald Beam.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartEmeraldBeamTasks, "ax", @progbits
.globl StartEmeraldBeamTasks
StartEmeraldBeamTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(EmeraldBeamPacketBufferTask)
    addiu $a0, $a0, %lo(EmeraldBeamPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(emerald_beam_textures)
    addiu $a0, $a0, %lo(emerald_beam_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(emerald_beam_packet_task)
    sw $v0, %lo(emerald_beam_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareEmeraldBeam)
    addiu $a0, $a0, %lo(PrepareEmeraldBeam)
    jal StartEffectTask
     nop
    lui $at, %hi(emerald_beam_targets)
    sw $s0, %lo(emerald_beam_targets)($at)
    lui $at, %hi(emerald_beam_user)
    sw $s1, %lo(emerald_beam_user)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
