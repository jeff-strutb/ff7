# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gravira 801B0C10 StartDemi2
# WHAT IT DOES: Starts the spell Demi2.
# HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers, and starts the spell at each target with
#      a pause of 8 frames between them.
# Entry: the targets as bits, the caster. Exit: nothing.
.section .text.StartDemi2, "ax", @progbits
.globl StartDemi2
StartDemi2:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    lui $a0, %hi(demi_2_textures)
    addiu $a0, $a0, %lo(demi_2_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x18($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(Demi2PacketBufferTask)
    addiu $a0, $a0, %lo(Demi2PacketBufferTask)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartDemi2OnTarget)
    addiu $a3, $a3, %lo(StartDemi2OnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x8
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
