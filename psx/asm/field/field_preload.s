# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800AB310 NextFieldPreload
# WHAT IT DOES: Keeps the reading of the next field's file going, one step a picture.
# HOW: When the disc is free and the main loop is about to change to a field, the file is asked for; it goes behind
#      the models of this field, but not above 801B0000. When the disc says the file is there, or the change is asked
#      for, the state of the reading goes on.
# Entry: nothing. Exit: the state in field_state.load_state, 2 when the main loop may change.
.section .text.NextFieldPreload, "ax", @progbits
.globl NextFieldPreload
NextFieldPreload:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(preloadState)
    lh $v1, %lo(preloadState)($v1)
    ori $v0, $zero, 0x1
    sw $ra, 0x14($sp)
    bne $v1, $v0, .L800AB34C
     sw $s0, 0x10($sp)
    jal DiscStep
     nop
    bne $v0, $zero, .L800AB498
     ori $v0, $zero, 0x2
    lui $at, %hi(preloadState)
    sh $v0, %lo(preloadState)($at)
    j .L800AB498
     nop
.L800AB34C:
    lui $s0, %hi(D_8009ABF5)
    addiu $s0, $s0, %lo(D_8009ABF5)
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x14
    bne $v1, $v0, .L800AB374
     nop
    jal MovieStop
     nop
    j .L800AB434
     ori $v0, $zero, 0x2
.L800AB374:
    jal DiscStep
     nop
    addu $v1, $v0, $zero
    beq $v1, $zero, .L800AB398
     ori $v0, $zero, 0xA
    beq $v1, $v0, .L800AB454
     ori $v0, $zero, 0x3
    j .L800AB498
     nop
.L800AB398:
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800AB40C
     nop
    lui $v0, %hi(D_8009AC1A)
    lh $v0, %lo(D_8009AC1A)($v0)
    nop
    bne $v0, $zero, .L800AB40C
     lui $v0, 0x801A
    lui $a0, %hi(free_memory)
    lw $a0, %lo(free_memory)($a0)
    ori $v0, $v0, 0xFFFF
    sltu $v0, $v0, $a0
    bne $v0, $zero, .L800AB3E4
     nop
    lui $a1, %hi(D_8009ABF6)
    lh $a1, %lo(D_8009ABF6)($a1)
    j .L800AB3F0
     nop
.L800AB3E4:
    lui $a1, %hi(D_8009ABF6)
    lh $a1, %lo(D_8009ABF6)($a1)
    lui $a0, 0x801B
.L800AB3F0:
    jal MovieStart
     nop
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009AC1A)
    sh $v0, %lo(D_8009AC1A)($at)
    lui $at, %hi(movieInUse)
    sh $v0, %lo(movieInUse)($at)
.L800AB40C:
    lui $v0, %hi(moviePlaying)
    lhu $v0, %lo(moviePlaying)($v0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800AB498
     ori $v0, $zero, 0x1
    lui $at, %hi(movieJustEnded)
    sh $v0, %lo(movieJustEnded)($at)
    ori $v0, $zero, 0x2
.L800AB434:
    lui $at, %hi(moviePlaying)
    sh $zero, %lo(moviePlaying)($at)
    lui $at, %hi(movieInUse)
    sh $zero, %lo(movieInUse)($at)
    lui $at, %hi(D_8009AC1A)
    sh $v0, %lo(D_8009AC1A)($at)
    j .L800AB498
     nop
.L800AB454:
    lbu $v1, 0x0($s0)
    nop
    bne $v1, $v0, .L800AB478
     ori $v0, $zero, 0x4
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009AC1A)
    sh $v0, %lo(D_8009AC1A)($at)
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x4
.L800AB478:
    bne $v1, $v0, .L800AB498
     ori $s0, $zero, 0x1
    lui $at, %hi(D_8009AC1A)
    sh $s0, %lo(D_8009AC1A)($at)
    jal MoviePlay
     nop
    lui $at, %hi(moviePlaying)
    sh $s0, %lo(moviePlaying)($at)
.L800AB498:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
