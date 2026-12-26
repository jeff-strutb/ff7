# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tsol 801B06EC StartToySoldierTasks
# WHAT IT DOES: Begins Toy Soldiers.
# HOW: Starts the task that changes the packet buffer and the one that finds the soldiers' place.
# Entry: the targets as bits, the attacker. Exit: both in globals.
.section .text.StartToySoldierTasks, "ax", @progbits
.globl StartToySoldierTasks
StartToySoldierTasks:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(ToySoldiersPacketBufferTask)
    addiu $a0, $a0, %lo(ToySoldiersPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(PlaceToySoldiers)
    addiu $a0, $a0, %lo(PlaceToySoldiers)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(toy_soldiers_packet_task)
    sw $v0, %lo(toy_soldiers_packet_task)($at)
    jal StartEffectTask
     nop
    lui $at, %hi(toy_soldiers_targets)
    sw $s0, %lo(toy_soldiers_targets)($at)
    lui $at, %hi(toy_soldiers_attacker)
    sw $s1, %lo(toy_soldiers_attacker)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
