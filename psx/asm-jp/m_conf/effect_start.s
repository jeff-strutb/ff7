# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_conf 801B002C ConfusionPacketBufferTask
# WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
# HOW: Follows the battle's own change of drawing buffers. It ends its task when fewer than two effects' tasks are left. The vector that
#      ScatterConfusionPictures starts from lies in front of it.
# Entry: nothing. Exit: the buffer's address in the effect's global.
.section .text.ConfusionPacketBufferTask, "ax", @progbits
.globl ConfusionPacketBufferTask
ConfusionPacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    lui $v1, %hi(confusion_packets_2)
    addiu $v1, $v1, %lo(confusion_packets_2)
    bne $v0, $zero, .L801B004C
     nop
    lui $v1, %hi(confusion_packets_1)
    addiu $v1, $v1, %lo(confusion_packets_1)
.L801B004C:
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(confusion_packet_pointer)
    sw $v1, %lo(confusion_packet_pointer)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0078
     addiu $v0, $zero, -0x1
    lui $v1, %hi(confusion_packet_task)
    lw $v1, %lo(confusion_packet_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B0078:
    jr $ra
     nop

# @routine m_conf 801B2618 ConfusionOrChocobuckleStart
# WHAT IT DOES: Starts Confusion or Chocobuckle.
# HOW: Starts the task that changes the drawing buffers, sends the textures to video RAM and starts the task that sets the effect up.
# Entry: targets as bits, attacker, 0 for Confusion. Exit: targets and attacker in the effect's globals.
.section .text.ConfusionOrChocobuckleStart, "ax", @progbits
.globl ConfusionOrChocobuckleStart
ConfusionOrChocobuckleStart:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(ConfusionPacketBufferTask)
    addiu $a0, $a0, %lo(ConfusionPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s0, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $a0, %hi(confusion_textures)
    addiu $a0, $a0, %lo(confusion_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(confusion_packet_task)
    sw $v0, %lo(confusion_packet_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(SetUpConfusion)
    addiu $a0, $a0, %lo(SetUpConfusion)
    beq $s0, $zero, .L801B268C
     nop
    lui $a0, %hi(SetUpChocobuckle)
    addiu $a0, $a0, %lo(SetUpChocobuckle)
.L801B268C:
    jal StartEffectTask
     nop
    lui $at, %hi(confusion_targets)
    sw $s1, %lo(confusion_targets)($at)
    lui $at, %hi(confusion_attacker)
    sw $s2, %lo(confusion_attacker)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
