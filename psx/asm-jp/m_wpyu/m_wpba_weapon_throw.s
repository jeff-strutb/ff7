# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_wpyu 801B25A8 StartYuffieWeaponThrow
# WHAT IT DOES: Starts the throw of the weapon that is chosen.
# HOW: Starts the task that changes the buffers for drawing commands, takes the lowest actor of the mask as the target and starts the task that
#      begins the flight.
# Entry: the mask of the targets, the actor that throws. Exit: both are kept.
.section .text.StartYuffieWeaponThrow, "ax", @progbits
.globl StartYuffieWeaponThrow
StartYuffieWeaponThrow:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(GiveYuffiePacketBuffer)
    addiu $a0, $a0, %lo(GiveYuffiePacketBuffer)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    addu $a0, $zero, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(yuffie_packet_task)
    sw $v0, %lo(yuffie_packet_task)($at)
    lui $at, %hi(yuffie_throw_target_mask)
    sw $s0, %lo(yuffie_throw_target_mask)($at)
    srav $v0, $s0, $a0
.L801B25FC:
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801B261C
     nop
    addiu $a1, $a1, 0x1
    bne $a1, $a2, .L801B261C
     nop
    lui $at, %hi(yuffie_throw_target)
    sw $a0, %lo(yuffie_throw_target)($at)
.L801B261C:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L801B25FC
     srav $v0, $s0, $a0
    lui $at, %hi(yuffie_throw_thrower)
    sw $s1, %lo(yuffie_throw_thrower)($at)
    lui $a0, %hi(BeginYuffieWeaponFlight)
    addiu $a0, $a0, %lo(BeginYuffieWeaponFlight)
    jal StartEffectTask
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
