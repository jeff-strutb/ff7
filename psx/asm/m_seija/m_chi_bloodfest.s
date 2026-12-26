# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_seija 801B0D2C StartDoomOfTheLivingTask
# WHAT IT DOES: Starts Bloodfest.
# HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, finds the middle of the targets, starts the blows
#      and turns the stage dark red.
# Entry: the targets as bits, the attacker's number. Exit: nothing.
.section .text.StartDoomOfTheLivingTask, "ax", @progbits
.globl StartDoomOfTheLivingTask
StartDoomOfTheLivingTask:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $a0, %hi(DoomOfTheLivingPacketBufferTask)
    addiu $a0, $a0, %lo(DoomOfTheLivingPacketBufferTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s1, $a1, $zero
    lui $a0, %hi(doom_of_the_living_textures)
    addiu $a0, $a0, %lo(doom_of_the_living_textures)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    addu $a0, $s0, $zero
    lui $a1, %hi(doom_of_the_living_centre)
    addiu $a1, $a1, %lo(doom_of_the_living_centre)
    lui $at, %hi(doom_of_the_living_targets)
    sh $a0, %lo(doom_of_the_living_targets)($at)
    jal GetTargetsCentre
     nop
    lui $a0, %hi(RunDoomOfTheLiving)
    addiu $a0, $a0, %lo(RunDoomOfTheLiving)
    jal StartEffectTask
     nop
    ori $a0, $zero, 0x1000
    sll $v0, $v0, 5
    lui $at, %hi(D_80162996)
    addiu $at, $at, %lo(D_80162996)
    addu $at, $at, $v0
    sh $s1, 0x0($at)
    ori $v0, $zero, 0x40
    lui $at, %hi(stage_colour_green)
    sb $zero, %lo(stage_colour_green)($at)
    lui $at, %hi(stage_colour_red)
    sb $zero, %lo(stage_colour_red)($at)
    lui $at, %hi(stage_colour_blue)
    sb $v0, %lo(stage_colour_blue)($at)
    jal FadeStageBrightness
     ori $a1, $zero, 0xA
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
