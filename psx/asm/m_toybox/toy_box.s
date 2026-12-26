# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_toybox 801B0054 StartToyBoxHammerAction
# WHAT IT DOES: Starts Toy Box with the hammer.
# HOW: Hands both values on to the routine that starts any of the four things, with the hammer's number.
# Entry: the targets as bits, the attacker. Exit: nothing.
.section .text.StartToyBoxHammerAction, "ax", @progbits
.globl StartToyBoxHammerAction
StartToyBoxHammerAction:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartToyBox
     addu $a2, $zero, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_toybox 801B1530 StartToyBox
# WHAT IT DOES: Starts Toy Box with one of its four things.
# HOW: Starts the task that changes the packet buffer, loads the textures, keeps the targets and the attacker and starts the task that sets the
#      thing up.
# Entry: the targets as bits, the attacker, which thing. Exit: nothing.
.section .text.StartToyBox, "ax", @progbits
.globl StartToyBox
StartToyBox:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(ToyBoxPacketBufferTask)
    addiu $a0, $a0, %lo(ToyBoxPacketBufferTask)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s2, $a2, $zero
    lui $a0, %hi(toy_box_textures)
    addiu $a0, $a0, %lo(toy_box_textures)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(toy_box_buffer_task)
    sw $v0, %lo(toy_box_buffer_task)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x1
    lui $at, %hi(toy_box_targets)
    sw $s0, %lo(toy_box_targets)($at)
    lui $at, %hi(toy_box_attacker)
    sw $s1, %lo(toy_box_attacker)($at)
    beq $s2, $v0, .L801B15EC
     slti $v0, $s2, 0x2
    beq $v0, $zero, .L801B15C0
     nop
    beq $s2, $zero, .L801B15DC
     nop
    j .L801B161C
     nop
.L801B15C0:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L801B15FC
     ori $v0, $zero, 0x3
    beq $s2, $v0, .L801B160C
     nop
    j .L801B161C
     nop
.L801B15DC:
    lui $a0, %hi(SetUpToyBoxHammerTask)
    addiu $a0, $a0, %lo(SetUpToyBoxHammerTask)
    j .L801B1614
     nop
.L801B15EC:
    lui $a0, %hi(SetUpToyBoxQuestionTask)
    addiu $a0, $a0, %lo(SetUpToyBoxQuestionTask)
    j .L801B1614
     nop
.L801B15FC:
    lui $a0, %hi(SetUpToyBoxFatChocoboTask)
    addiu $a0, $a0, %lo(SetUpToyBoxFatChocoboTask)
    j .L801B1614
     nop
.L801B160C:
    lui $a0, %hi(SetUpToyBoxHellHouseTask)
    addiu $a0, $a0, %lo(SetUpToyBoxHellHouseTask)
.L801B1614:
    jal StartEffectTask
     nop
.L801B161C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
