# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_night 801B2528 StartNightmareTasks
# WHAT IT DOES: Gets Nightmare ready.
# HOW: Starts the task of the packet buffer, loads the textures and takes the first of the targets. The rest begins with the next frame.
# Entry: the targets as bits, the attacker's number. Exit: the globals of the attack are set.
.section .text.StartNightmareTasks, "ax", @progbits
.globl StartNightmareTasks
StartNightmareTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(NightmarePacketBufferTask)
    addiu $a0, $a0, %lo(NightmarePacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(nightmare_textures)
    addiu $a0, $a0, %lo(nightmare_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(nightmare_packet_buffer_task)
    sw $v0, %lo(nightmare_packet_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $v1, $zero, $zero
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    lui $at, %hi(nightmare_targets)
    sw $s0, %lo(nightmare_targets)($at)
    srav $v0, $s0, $v1
.L801B2594:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B25B4
     nop
    addiu $a0, $a0, 0x1
    bne $a0, $a1, .L801B25B4
     nop
    lui $at, %hi(nightmare_target)
    sw $v1, %lo(nightmare_target)($at)
.L801B25B4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801B2594
     srav $v0, $s0, $v1
    lui $at, %hi(nightmare_attacker)
    sw $s1, %lo(nightmare_attacker)($at)
    lui $a0, %hi(SetUpNightmare)
    addiu $a0, $a0, %lo(SetUpNightmare)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
