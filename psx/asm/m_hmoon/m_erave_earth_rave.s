# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_hmoon 801B1140 StartHowlingMoon
# WHAT IT DOES: Starts the limit break Howling Moon.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartHowlingMoon, "ax", @progbits
.globl StartHowlingMoon
StartHowlingMoon:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(HowlingMoonPacketBufferTask)
    addiu $a0, $a0, %lo(HowlingMoonPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(howling_moon_textures)
    addiu $a0, $a0, %lo(howling_moon_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(howling_moon_packet_task)
    sw $v0, %lo(howling_moon_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpHowlingMoonTask)
    addiu $a0, $a0, %lo(SetUpHowlingMoonTask)
    jal StartEffectTask
     nop
    lui $at, %hi(howling_moon_targets)
    sw $s0, %lo(howling_moon_targets)($at)
    lui $at, %hi(howling_moon_attacker)
    sw $s1, %lo(howling_moon_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
