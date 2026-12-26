# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_heart1 801B137C PlayHeartSparkles
# WHAT IT DOES: Starts the sparkling of the target and its sound.
# HOW: The sound comes from the side of the targets.
# Entry: the target. Exit: nothing.
.section .text.PlayHeartSparkles, "ax", @progbits
.globl PlayHeartSparkles
PlayHeartSparkles:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartHeartSparkles
     nop
    lui $a0, %hi(heart_sparkle_targets)
    lw $a0, %lo(heart_sparkle_targets)($a0)
    jal GetTargetsSoundPan
     nop
    ori $a0, $zero, 0x20
    addu $a1, $v0, $zero
    jal PlayEffectSound
     ori $a2, $zero, 0x6
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
