# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_gas 801B0F84 StartGasShell
# WHAT IT DOES: Starts the attack Gas Shell.
# HOW: Starts the task that changes the packet buffers, loads the textures and lets the shots at the targets follow each other, 4 frames apart.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartGasShell, "ax", @progbits
.globl StartGasShell
StartGasShell:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GasShellPacketBufferTask)
    addiu $a0, $a0, %lo(GasShellPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(gas_shell_textures)
    addiu $a0, $a0, %lo(gas_shell_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    addu $a1, $s1, $zero
    lui $a3, %hi(StartGasShellOnTarget)
    addiu $a3, $a3, %lo(StartGasShellOnTarget)
    jal ForEachTarget
     ori $a2, $zero, 0x4
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
