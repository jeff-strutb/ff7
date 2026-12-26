# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo 800AC2A8 FadeStoryDome
# WHAT IT DOES: Lets a dome of snow stand for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryDome, "ax", @progbits
.globl FadeStoryDome
FadeStoryDome:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800AC2EC
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AC2EC
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800AC2EC:
    jr $ra
     nop

# @routine snobo 800AC820 FadeStoryRock
# WHAT IT DOES: Lets a rock stand for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryRock, "ax", @progbits
.globl FadeStoryRock
FadeStoryRock:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800AC864
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800AC864
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800AC864:
    jr $ra
     nop

# @routine snobo 800ACDE4 FadeStoryMoogle
# WHAT IT DOES: Lets a moogle stand for 61 more frames, flicker for 31 and go.
# HOW: The time goes up to above 60, then the flicker count, which hides it in every other frame, up to above 30.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.FadeStoryMoogle, "ax", @progbits
.globl FadeStoryMoogle
FadeStoryMoogle:
    lhu $v0, 0x84($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3D
    bne $v0, $zero, .L800ACE28
     sh $v1, 0x84($a0)
    lhu $v0, 0x8A($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800ACE28
     sh $v1, 0x8A($a0)
    sb $zero, 0x0($a0)
.L800ACE28:
    jr $ra
     nop
