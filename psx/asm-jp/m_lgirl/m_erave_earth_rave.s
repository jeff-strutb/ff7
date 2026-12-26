# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_lgirl 801B0C9C StartLuckyGirl
# WHAT IT DOES: Starts the limit break Lucky Girl.
# HOW: Starts the task that changes the packet buffers, loads the textures and starts the attack.
# Entry: targets, attacker. Exit: the tasks run.
.section .text.StartLuckyGirl, "ax", @progbits
.globl StartLuckyGirl
StartLuckyGirl:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(LuckyGirlPacketBufferTask)
    addiu $a0, $a0, %lo(LuckyGirlPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(lucky_girl_textures)
    addiu $a0, $a0, %lo(lucky_girl_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(lucky_girl_packet_task)
    sw $v0, %lo(lucky_girl_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(PrepareLuckyGirl)
    addiu $a0, $a0, %lo(PrepareLuckyGirl)
    jal StartEffectTask
     nop
    lui $at, %hi(lucky_girl_targets)
    sw $s0, %lo(lucky_girl_targets)($at)
    lui $at, %hi(lucky_girl_attacker)
    sw $s1, %lo(lucky_girl_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
