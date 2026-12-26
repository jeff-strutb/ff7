# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lunatic 801B0D44 StartLunaticHighTasks
# WHAT IT DOES: Gets the limit break Lunatic High ready.
# HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
# Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
.section .text.StartLunaticHighTasks, "ax", @progbits
.globl StartLunaticHighTasks
StartLunaticHighTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(LunaticHighPacketBufferTask)
    addiu $a0, $a0, %lo(LunaticHighPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(lunatic_high_textures)
    addiu $a0, $a0, %lo(lunatic_high_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(lunatic_high_packet_task)
    sw $v0, %lo(lunatic_high_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(lunatic_high_targets)
    sw $s0, %lo(lunatic_high_targets)($at)
    srav $v0, $s0, $v1
.L801B0DB0:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B0DD0
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B0DD0
     nop
    lui $at, %hi(lunatic_high_target)
    sw $v1, %lo(lunatic_high_target)($at)
.L801B0DD0:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B0DB0
     srav $v0, $s0, $v1
    lui $at, %hi(lunatic_high_attacker)
    sw $s1, %lo(lunatic_high_attacker)($at)
    lui $a0, %hi(RunLunaticHigh)
    addiu $a0, $a0, %lo(RunLunaticHigh)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
