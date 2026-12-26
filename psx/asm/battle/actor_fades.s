# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B5FC4 StartActorFades
# WHAT IT DOES: Starts the fades an actor has been asked for.
# HOW: Hands the actor on.
# Entry: the actor. Exit: nothing.
.section .text.StartActorFades, "ax", @progbits
.globl StartActorFades
StartActorFades:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a0, $a0, 16
    jal StartRequestedFades
     sra $a0, $a0, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B5FE8 MakeActorTransparent
# WHAT IT DOES: Makes an actor be drawn see-through.
# HOW: Sets a bit for each part of its body and of its weapon.
# Entry: the actor. Exit: nothing.
.section .text.MakeActorTransparent, "ax", @progbits
.globl MakeActorTransparent
MakeActorTransparent:
    addiu $sp, $sp, -0x10
    sll $a1, $a0, 16
    sra $a1, $a1, 16
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v1, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800B606C
     addu $a2, $zero, $zero
    addu $a1, $v1, $zero
    lui $v0, %hi(D_80151923)
    addiu $v0, $v0, %lo(D_80151923)
    addu $v1, $a1, $v0
.L800B603C:
    lbu $v0, 0x0($v1)
    addiu $a2, $a2, 0x1
    ori $v0, $v0, 0x8
    sb $v0, 0x0($v1)
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B603C
     addiu $v1, $v1, 0x1
.L800B606C:
    sll $a1, $a0, 16
    sra $v0, $a1, 10
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800B60D4
     addu $a2, $zero, $zero
    lui $a3, %hi(D_800FA716)
    addiu $a3, $a3, %lo(D_800FA716)
    sra $a0, $a1, 10
    addu $v1, $a0, $a3
.L800B60A0:
    addu $v1, $v1, $a2
    lbu $v0, 0x0($v1)
    nop
    ori $v0, $v0, 0x8
    sb $v0, 0x0($v1)
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $a0
    lh $v0, 0x0($at)
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800B60A0
     addu $v1, $a0, $a3
.L800B60D4:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800B60E0 StartRequestedFades
# WHAT IT DOES: Starts to fade an actor out or in when that has been asked for.
# HOW: A task does the work. It gets the number of frames and the steps for the colour and for how clear the actor is.
#      Actors of the party are seen at once; an enemy only when its formation shows it from the start.
# Entry: the actor. Exit: nothing; the request is taken away.
.section .text.StartRequestedFades, "ax", @progbits
.globl StartRequestedFades
StartRequestedFades:
    addiu $sp, $sp, -0x20
    sll $v0, $a0, 16
    sw $s1, 0x14($sp)
    sra $s1, $v0, 16
    sll $v1, $s1, 1
    addu $v1, $v1, $s1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s1
    sw $s0, 0x10($sp)
    sll $s0, $v0, 2
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    andi $v0, $v1, 0x2
    beq $v0, $zero, .L800B62AC
     addu $s2, $a0, $zero
    lui $a0, %hi(FadeActorOutTask)
    addiu $a0, $a0, %lo(FadeActorOutTask)
    andi $v0, $v1, 0xFD
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal StartActorTask
     nop
    lui $v1, %hi(actorFadeFrames)
    lbu $v1, %lo(actorFadeFrames)($v1)
    lui $a0, %hi(actorFadeFrames)
    lbu $a0, %lo(actorFadeFrames)($a0)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v0
    sh $s2, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    divu $zero, $v1, $a0
    bne $a0, $zero, .L800B61BC
     nop
    break 7
.L800B61BC:
    mflo $v1
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $s0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    divu $zero, $v1, $a0
    bne $a0, $zero, .L800B6204
     nop
    break 7
.L800B6204:
    mflo $v1
    nop
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    nop
    divu $zero, $a1, $a0
    bne $a0, $zero, .L800B6240
     nop
    break 7
.L800B6240:
    mflo $a1
    ori $v1, $zero, 0x1000
    div $zero, $v1, $a0
    bne $a0, $zero, .L800B6258
     nop
    break 7
.L800B6258:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800B6270
     lui $at, 0x8000
    bne $v1, $at, .L800B6270
     nop
    break 6
.L800B6270:
    mflo $v1
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $v0
    sh $a1, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jal MakeActorTransparent
     addu $a0, $s1, $zero
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
.L800B62AC:
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L800B64B0
     andi $v0, $v1, 0xFB
    lui $a0, %hi(FadeActorInTask)
    addiu $a0, $a0, %lo(FadeActorInTask)
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
    jal StartActorTask
     nop
    lui $v1, %hi(actorFadeFrames)
    lbu $v1, %lo(actorFadeFrames)($v1)
    lui $a1, %hi(actorFadeFrames)
    lbu $a1, %lo(actorFadeFrames)($a1)
    lui $at, %hi(D_1F800000)
    sw $v0, %lo(D_1F800000)($at)
    sll $v0, $v0, 5
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $v0
    sh $s2, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    divu $zero, $v1, $a1
    bne $a1, $zero, .L800B633C
     nop
    break 7
.L800B633C:
    mflo $v1
    ori $a0, $zero, 0x1000
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $s0
    sh $a0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    nop
    divu $zero, $v1, $a1
    bne $a1, $zero, .L800B6388
     nop
    break 7
.L800B6388:
    mflo $v1
    nop
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    nop
    divu $zero, $a0, $a1
    bne $a1, $zero, .L800B63C4
     nop
    break 7
.L800B63C4:
    mflo $a0
    ori $v1, $zero, 0x1000
    div $zero, $v1, $a1
    bne $a1, $zero, .L800B63DC
     nop
    break 7
.L800B63DC:
    addiu $at, $zero, -0x1
    bne $a1, $at, .L800B63F4
     lui $at, 0x8000
    bne $v1, $at, .L800B63F4
     nop
    break 6
.L800B63F4:
    mflo $v1
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    ori $v0, $zero, 0x3
    bne $s1, $v0, .L800B6448
     slti $v0, $s1, 0x4
    lui $v0, %hi(D_80153BDD)
    lbu $v0, %lo(D_80153BDD)($v0)
    nop
    andi $v0, $v0, 0xFB
    lui $at, %hi(D_80153BDD)
    sb $v0, %lo(D_80153BDD)($at)
    jal MakeActorTransparent
     ori $a0, $zero, 0x3
    slti $v0, $s1, 0x4
.L800B6448:
    bne $v0, $zero, .L800B647C
     addiu $v0, $s1, -0x4
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_800F7E10)
    addiu $at, $at, %lo(D_800F7E10)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B64A4
     nop
.L800B647C:
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFB
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $s0
    sb $v0, 0x0($at)
.L800B64A4:
    sll $a0, $s2, 16
    jal MakeActorTransparent
     sra $a0, $a0, 16
.L800B64B0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B64CC FadeActorOutTask
# WHAT IT DOES: The task that fades an actor out.
# HOW: Makes the actor clearer by a step in each frame and takes its added colour away; at the end it is hidden.
# Entry: the current actor task. Exit: nothing. The list of actor tasks calls it.
.section .text.FadeActorOutTask, "ax", @progbits
.globl FadeActorOutTask
FadeActorOutTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    lui $a2, 0x1F80
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    ori $a2, $a2, 0x8
    sw $a0, 0x0($a2)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B65B4
     sll $v0, $a0, 1
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    ori $v1, $v1, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(currentActorTask)
    lh $v1, %lo(currentActorTask)($v1)
    addiu $v0, $zero, -0x1
    sll $v1, $v1, 5
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lw $v1, 0x0($a2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151235)
    addiu $at, $at, %lo(D_80151235)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    j .L800B6774
     nop
.L800B65B4:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $a0, 0x0($a2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(currentActorTask)
    lh $a0, %lo(currentActorTask)($a0)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $a0, $a0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $a0, 0x0($a2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(currentActorTask)
    lh $a0, %lo(currentActorTask)($a0)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $a0, $a0, 5
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v1, 0x0($a2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80151235)
    addiu $at, $at, %lo(D_80151235)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(currentActorTask)
    lh $v1, %lo(currentActorTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800B6774:
    jr $ra
     nop

# @routine battle 800B677C FadeActorInTask
# WHAT IT DOES: The task that fades an actor in.
# HOW: Makes the actor more solid by a step in each frame and brings its added colour back; at the end its parts are
#      drawn solid again and its statuses are shown.
# Entry: the current actor task. Exit: nothing. The list of actor tasks calls it.
.section .text.FadeActorInTask, "ax", @progbits
.globl FadeActorInTask
FadeActorInTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    lui $a2, 0x1F80
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    ori $a2, $a2, 0x8
    sw $a0, 0x0($a2)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B69C8
     addiu $sp, $sp, -0x10
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    blez $v0, .L800B6894
     addu $a1, $zero, $zero
    lui $a2, 0x1F80
    ori $a2, $a2, 0x8
    lui $a3, %hi(D_80151923)
    addiu $a3, $a3, %lo(D_80151923)
    lw $a0, 0x0($a2)
    nop
    sll $v1, $a0, 1
.L800B6820:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a3
    addu $v0, $v0, $a1
    lbu $v1, 0x0($v0)
    nop
    andi $v1, $v1, 0xF7
    sb $v1, 0x0($v0)
    lw $a0, 0x0($a2)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(actor_bodies)
    addiu $at, $at, %lo(actor_bodies)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800B6820
     sll $v1, $a0, 1
.L800B6894:
    lui $v0, %hi(D_1F800008)
    lw $v0, %lo(D_1F800008)($v0)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    blez $v0, .L800B6920
     addu $a1, $zero, $zero
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    lui $a2, %hi(D_800FA716)
    addiu $a2, $a2, %lo(D_800FA716)
.L800B68D0:
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 6
    addu $v0, $v0, $a2
    addu $v0, $v0, $a1
    lbu $v1, 0x0($v0)
    nop
    andi $v1, $v1, 0xF7
    sb $v1, 0x0($v0)
    lw $v0, 0x0($a0)
    nop
    sll $v0, $v0, 6
    lui $at, %hi(D_800FA714)
    addiu $at, $at, %lo(D_800FA714)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    addiu $a1, $a1, 0x1
    slt $v0, $a1, $v0
    bne $v0, $zero, .L800B68D0
     nop
.L800B6920:
    lui $a0, 0x1F80
    ori $a0, $a0, 0x8
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    addiu $v1, $zero, -0x1
    sll $v0, $v0, 5
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $v1, 0x0($a0)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151235)
    addiu $at, $at, %lo(D_80151235)
    addu $at, $at, $v0
    sb $zero, 0x0($at)
    lw $a0, 0x0($a0)
    nop
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    nop
    ori $v1, $v1, 0x20
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800B6B8C
     nop
.L800B69C8:
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lbu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $a0, 0x0($a2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(currentActorTask)
    lh $a0, %lo(currentActorTask)($a0)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $a0, $a0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $a0, 0x0($a2)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $a0, %hi(currentActorTask)
    lh $a0, %lo(currentActorTask)($a0)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    sll $a0, $a0, 5
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a0
    lbu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lw $v1, 0x0($a2)
    nop
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_80151235)
    addiu $at, $at, %lo(D_80151235)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    lui $v1, %hi(currentActorTask)
    lh $v1, %lo(currentActorTask)($v1)
    nop
    sll $v1, $v1, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800B6B8C:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine battle 800B6B98 ResetActorLooks
# WHAT IT DOES: Gives a row of actors the look they begin a battle with.
# HOW: Solid, without added colour, in normal size and with the idle movement started again. An enemy can be hidden or
#      not drawn at all by its formation.
# Entry: the first actor, the one after the last. Exit: nothing.
.section .text.ResetActorLooks, "ax", @progbits
.globl ResetActorLooks
ResetActorLooks:
    addu $a2, $a0, $zero
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800B6D64
     sll $v0, $a2, 3
    ori $t2, $zero, 0x1
    ori $t1, $zero, 0x1000
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sll $a3, $v0, 2
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $a0, %hi(D_80151922)
    addiu $a0, $a0, %lo(D_80151922)
    addu $t0, $v0, $a0
    addu $a0, $v0, $zero
    sll $v1, $v1, 2
    addiu $v1, $v1, -0x30
.L800B6BF4:
    ori $v0, $zero, 0x1F
    lui $at, %hi(D_80151908)
    addiu $at, $at, %lo(D_80151908)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    ori $v0, $zero, 0x80
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    slti $v0, $a2, 0x4
    lui $at, %hi(D_801518F8)
    addiu $at, $at, %lo(D_801518F8)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_8015190C)
    addiu $at, $at, %lo(D_8015190C)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190D)
    addiu $at, $at, %lo(D_8015190D)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    lui $at, %hi(D_8015190E)
    addiu $at, $at, %lo(D_8015190E)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    bne $v0, $zero, .L800B6CE0
     nop
    lui $at, %hi(D_800F7E10)
    addiu $at, $at, %lo(D_800F7E10)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    bne $v0, $zero, .L800B6C98
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
.L800B6C98:
    lui $at, %hi(D_800F7E10)
    addiu $at, $at, %lo(D_800F7E10)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800B6CE0
     nop
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x4
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800B6CE0:
    lui $v0, %hi(actorLooks)
    addiu $v0, $v0, %lo(actorLooks)
    addu $v0, $a3, $v0
    sb $t2, 0x0($t0)
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $a0
    sh $zero, 0x0($at)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $a0
    sh $t1, 0x0($at)
    sh $t1, 0x3C($v0)
    sh $t1, 0x3A($v0)
    lui $at, %hi(D_80151238)
    addiu $at, $at, %lo(D_80151238)
    addu $at, $at, $a3
    sh $t1, 0x0($at)
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    sb $t2, 0x0($at)
    lui $at, %hi(D_80151233)
    addiu $at, $at, %lo(D_80151233)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    addiu $a3, $a3, 0x74
    addiu $t0, $t0, 0xB9C
    addiu $a0, $a0, 0xB9C
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $a1
    bne $v0, $zero, .L800B6BF4
     addiu $v1, $v1, 0xC
.L800B6D64:
    jr $ra
     nop
