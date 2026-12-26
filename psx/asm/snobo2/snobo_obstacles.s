# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine snobo2 800B01EC ThrowDomePiece
# WHAT IT DOES: Lets a piece of a dome fly for 41 frames, then flicker and go.
# HOW: It falls faster by the same amount every frame. It goes on flying while it flickers.
# Entry: the actor. Exit: the actor is free at the end.
.section .text.ThrowDomePiece, "ax", @progbits
.globl ThrowDomePiece
ThrowDomePiece:
    addu $a2, $a0, $zero
    lhu $v0, 0x84($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x29
    bne $v0, $zero, .L800B0238
     sh $v1, 0x84($a2)
    lhu $v0, 0x8A($a2)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x1F
    bne $v0, $zero, .L800B0238
     sh $v1, 0x8A($a2)
    j .L800B0274
     sb $zero, 0x0($a2)
.L800B0238:
    lw $v0, 0x28($a2)
    lw $a0, 0x6C($a2)
    lw $v1, 0x2C($a2)
    lw $a1, 0x70($a2)
    addu $v0, $v0, $a0
    sw $v0, 0x28($a2)
    lw $v0, 0x30($a2)
    lw $a0, 0x74($a2)
    addu $v1, $v1, $a1
    sw $v1, 0x2C($a2)
    lw $v1, 0x70($a2)
    addu $v0, $v0, $a0
    addiu $v1, $v1, 0x1000
    sw $v0, 0x30($a2)
    sw $v1, 0x70($a2)
.L800B0274:
    jr $ra
     nop

# @routine snobo2 800B2534 UpdateStoryTree
# WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
# HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
#      routine tips it over. A soft one goes straight to the routine that takes it away.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryTree, "ax", @progbits
.globl UpdateStoryTree
UpdateStoryTree:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800B2590
     nop
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B2584
     ori $a1, $zero, 0x10C
    lui $v0, %hi(FellCourse1Tree)
    addiu $v0, $v0, %lo(FellCourse1Tree)
    sh $zero, 0x14($a0)
    sw $v0, 0x38($a0)
    ori $a0, $zero, 0x1
    jal PlaySnowboardSound
     ori $a2, $zero, 0x7F
    j .L800B2590
     nop
.L800B2584:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($a0)
.L800B2590:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B2794 WaitForHitOnCourse2Tree
# WHAT IT DOES: Waits until the rider hits the tree. A hard hit fells it, a soft one lets it go.
# HOW: A hard hit is one at a speed above 256: it cannot be hit again, a sound comes at full volume and the next
#      routine tips it over. A soft one goes straight to the routine that takes it away.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.WaitForHitOnCourse2Tree, "ax", @progbits
.globl WaitForHitOnCourse2Tree
WaitForHitOnCourse2Tree:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lbu $v0, 0x1($a0)
    nop
    beq $v0, $zero, .L800B27F0
     nop
    lbu $v0, 0x1($a0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B27E4
     ori $a1, $zero, 0x10C
    lui $v0, %hi(FellCourse2Tree)
    addiu $v0, $v0, %lo(FellCourse2Tree)
    sh $zero, 0x14($a0)
    sw $v0, 0x38($a0)
    ori $a0, $zero, 0x1
    jal PlaySnowboardSound
     ori $a2, $zero, 0x7F
    j .L800B27F0
     nop
.L800B27E4:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($a0)
.L800B27F0:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine snobo2 800B2D0C UpdateStoryRock
# WHAT IT DOES: Waits until the rider hits the rock, then lets it go. After a hard hit it cannot be hit again.
# HOW: A hard hit is one at a speed above 256, and only that one sounds. The next routine is the same after both.
# Entry: the actor. Exit: its next routine, once it was hit.
.section .text.UpdateStoryRock, "ax", @progbits
.globl UpdateStoryRock
UpdateStoryRock:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    lbu $v0, 0x1($s0)
    nop
    beq $v0, $zero, .L800B2D5C
     nop
    lbu $v0, 0x1($s0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B2D50
     ori $a0, $zero, 0x2
    sh $zero, 0x14($s0)
    ori $a1, $zero, 0x10C
    jal PlaySnowboardSound
     addu $a2, $zero, $zero
.L800B2D50:
    lui $v0, %hi(FadeStorySnowman)
    addiu $v0, $v0, %lo(FadeStorySnowman)
    sw $v0, 0x38($s0)
.L800B2D5C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
