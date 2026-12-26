# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_raise 801B1FF8 StartLife2Scene
# WHAT IT DOES: Starts the scene of Life 2 and Angel Whisper.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the task that sets the scene up.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartLife2Scene, "ax", @progbits
.globl StartLife2Scene
StartLife2Scene:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(RevivePacketBufferTask)
    addiu $a0, $a0, %lo(RevivePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(life_2_textures)
    addiu $a0, $a0, %lo(life_2_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(revive_packet_task)
    sw $v0, %lo(revive_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpLife2Scene)
    addiu $a0, $a0, %lo(SetUpLife2Scene)
    jal StartEffectTask
     nop
    lui $at, %hi(revive_targets)
    sw $s0, %lo(revive_targets)($at)
    lui $at, %hi(revive_caster)
    sw $s1, %lo(revive_caster)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
