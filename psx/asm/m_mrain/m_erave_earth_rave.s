# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_mrain 801B289C StartMeteorainTasks
# WHAT IT DOES: Starts the limit break Meteorain.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartMeteorainTasks, "ax", @progbits
.globl StartMeteorainTasks
StartMeteorainTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(MeteorainPacketBufferTask)
    addiu $a0, $a0, %lo(MeteorainPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(meteorain_textures)
    addiu $a0, $a0, %lo(meteorain_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(meteorain_packet_task)
    sw $v0, %lo(meteorain_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpMeteorain)
    addiu $a0, $a0, %lo(SetUpMeteorain)
    jal StartEffectTask
     nop
    lui $at, %hi(meteorain_targets)
    sw $s0, %lo(meteorain_targets)($at)
    lui $at, %hi(meteorain_attacker)
    sw $s1, %lo(meteorain_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
