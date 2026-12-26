# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_flame 801B1014 StartFlameStreams
# WHAT IT DOES: Starts a stream of fire at every target.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartFlameStreams, "ax", @progbits
.globl StartFlameStreams
StartFlameStreams:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(flame_thrower_textures)
    addiu $a0, $a0, %lo(flame_thrower_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FlameThrowerPacketBufferTask)
    addiu $a0, $a0, %lo(FlameThrowerPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFlameStream)
    addiu $a3, $a3, %lo(StartFlameStream)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine m_flame 801B1084 StartFlameStreamsOtherPart
# WHAT IT DOES: Starts a stream of fire from another body part of the attacker at every target.
# HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartFlameStreamsOtherPart, "ax", @progbits
.globl StartFlameStreamsOtherPart
StartFlameStreamsOtherPart:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(flame_thrower_textures)
    addiu $a0, $a0, %lo(flame_thrower_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(FlameThrowerPacketBufferTask)
    addiu $a0, $a0, %lo(FlameThrowerPacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartFlameStreamOtherPart)
    addiu $a3, $a3, %lo(StartFlameStreamOtherPart)
    jal ForEachTarget
     addu $a2, $zero, $zero
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
