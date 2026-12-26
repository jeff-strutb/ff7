# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_sdust 801B355C StartStardustRay
# WHAT IT DOES: Starts the limit break Stardust Ray.
# HOW: Starts the task that gives out the packet buffers, loads the textures and starts the task that sets the attack up.
# Entry: the targets as bits. Exit: the targets, and the task of the packet buffers, in the effect's globals.
.section .text.StartStardustRay, "ax", @progbits
.globl StartStardustRay
StartStardustRay:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(SwapStardustRayBufferTask)
    addiu $a0, $a0, %lo(SwapStardustRayBufferTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    lui $a0, %hi(stardust_ray_textures)
    addiu $a0, $a0, %lo(stardust_ray_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(stardust_ray_packet_buffer_task)
    sw $v0, %lo(stardust_ray_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpStardustRayTask)
    addiu $a0, $a0, %lo(SetUpStardustRayTask)
    jal StartEffectTask
     nop
    lui $at, %hi(stardust_ray_targets)
    sw $s0, %lo(stardust_ray_targets)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
