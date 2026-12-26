# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_renbaku 801B08C4 StartChainExplosionTasks
# WHAT IT DOES: Starts Chain Explosion.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that finds the middle of the targets.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartChainExplosionTasks, "ax", @progbits
.globl StartChainExplosionTasks
StartChainExplosionTasks:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ChainExplosionPacketBufferTask)
    addiu $a0, $a0, %lo(ChainExplosionPacketBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(chain_explosion_textures)
    addiu $a0, $a0, %lo(chain_explosion_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(chain_explosion_packet_buffer_task)
    sw $v0, %lo(chain_explosion_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpChainExplosion)
    addiu $a0, $a0, %lo(SetUpChainExplosion)
    jal StartEffectTask
     nop
    lui $at, %hi(chain_explosion_targets)
    sw $s0, %lo(chain_explosion_targets)($at)
    lui $at, %hi(chain_explosion_next)
    sw $zero, %lo(chain_explosion_next)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
