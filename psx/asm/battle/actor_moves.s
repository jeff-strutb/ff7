# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800CF2F0 RaiseActorTask
# WHAT IT DOES: A task that moves a unit in height for some pictures.
# HOW: Adds the same step in each picture.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.RaiseActorTask, "ax", @progbits
.globl RaiseActorTask
RaiseActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a2, $v0, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CF334
     addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    j .L800CF3C4
     nop
.L800CF334:
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    sll $v1, $a1, 1
    addu $v1, $v1, $a1
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a1
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a1, %lo(D_1F80000C)($at)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800CF3C4:
    jr $ra
     nop

# @routine battle 800CF3CC TurnActorTask
# WHAT IT DOES: A task that turns a unit for some pictures.
# HOW: Adds the same angle in each picture.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.TurnActorTask, "ax", @progbits
.globl TurnActorTask
TurnActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a0, %lo(D_1F80000C)($at)
    bne $v0, $zero, .L800CF428
     sll $v1, $a0, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CF4A0
     nop
.L800CF428:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A46)
    addiu $at, $at, %lo(D_80151A46)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800CF4A0:
    jr $ra
     nop

# @routine battle 800CF4A8 SlideActorTask
# WHAT IT DOES: A task that slides a unit over the ground for some pictures.
# HOW: Adds a step for x and one for z in each picture.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.SlideActorTask, "ax", @progbits
.globl SlideActorTask
SlideActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a2, $v0, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CF4EC
     addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
    j .L800CF5B4
     nop
.L800CF4EC:
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a2
    lh $a1, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a2
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    lhu $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a1, %lo(D_1F80000C)($at)
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a2
    sh $v0, 0x0($at)
.L800CF5B4:
    jr $ra
     nop

# @routine battle 800CF5BC MoveActorTask
# WHAT IT DOES: A task that moves a unit in a straight line to its target.
# HOW: In the first picture an enemy with a single target works out how much it must rise or sink on the way; the
#      heights count by the scale of each unit. A delay can come before the way.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.MoveActorTask, "ax", @progbits
.globl MoveActorTask
MoveActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lh $a2, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a2, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800008)
    sw $a0, %lo(D_1F800008)($at)
    bne $v0, $zero, .L800CF744
     ori $v0, $zero, 0x1
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    slti $v0, $a2, 0x4
    bne $v0, $zero, .L800CF734
     nop
    lui $v0, %hi(severalTargets)
    lbu $v0, %lo(severalTargets)($v0)
    nop
    bne $v0, $zero, .L800CF734
     sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $v1, $v0
    sll $v1, $a2, 1
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    mflo $v1
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    nop
    mult $a0, $v0
    sra $v1, $v1, 12
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    mflo $v0
    sra $v0, $v0, 12
    subu $v1, $v1, $v0
    div $zero, $v1, $a0
    bne $a0, $zero, .L800CF6FC
     nop
    break 7
.L800CF6FC:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800CF714
     lui $at, 0x8000
    bne $v1, $at, .L800CF714
     nop
    break 6
.L800CF714:
    mflo $v1
    nop
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    j .L800CF744
     nop
.L800CF734:
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    sh $zero, 0x0($at)
.L800CF744:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CF8A8
     addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(actorMoveDelay)
    sb $zero, %lo(actorMoveDelay)($at)
    bne $v0, $zero, .L800CF7A8
     addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CF8B8
     nop
.L800CF7A8:
    lui $a0, %hi(D_1F80000C)
    lw $a0, %lo(D_1F80000C)($a0)
    nop
    sll $v0, $a0, 1
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CF8B8
     nop
.L800CF8A8:
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L800CF8B8:
    jr $ra
     nop

# @routine battle 800CF8C0 StartActorReturn
# WHAT IT DOES: Sends a unit back to where it stood when the battle began.
# HOW: Cuts the way into equal steps for ReturnActorTask. A unit that was its own target has not moved.
# Entry: the unit, the number of pictures, a delay before it starts. Exit: nothing.
.section .text.StartActorReturn, "ax", @progbits
.globl StartActorReturn
StartActorReturn:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $s0, $zero
    sw $s2, 0x18($sp)
    lui $a0, %hi(ReturnActorTask)
    addiu $a0, $a0, %lo(ReturnActorTask)
    sw $ra, 0x20($sp)
    jal StartActorTask
     addu $s2, $a2, $zero
    andi $v0, $v0, 0xFF
    sll $a3, $v0, 5
    addu $v0, $s3, $zero
    lui $v1, %hi(attackedActor)
    lbu $v1, %lo(attackedActor)($v1)
    sll $s0, $s0, 16
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $a3
    sb $s2, 0x0($at)
    lui $v0, %hi(attackedActor)
    lbu $v0, %lo(attackedActor)($v0)
    sra $s0, $s0, 16
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a3
    sh $s1, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a3
    sh $v1, 0x0($at)
    bne $v0, $s0, .L800CF998
     sll $v0, $s0, 1
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a3
    sh $zero, 0x0($at)
    j .L800CFAF4
     nop
.L800CF998:
    addu $v0, $v0, $s0
    sll $a2, $v0, 1
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $s0
    sll $a0, $a0, 2
    lui $at, %hi(actorStartPlaces)
    addiu $at, $at, %lo(actorStartPlaces)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    nop
    subu $v0, $v0, $v1
    sll $v1, $s3, 16
    sra $v1, $v1, 16
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CF9F4
     nop
    break 7
.L800CF9F4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFA0C
     lui $at, 0x8000
    bne $v0, $at, .L800CFA0C
     nop
    break 6
.L800CFA0C:
    mflo $v0
    nop
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163C84)
    addiu $at, $at, %lo(D_80163C84)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lh $a1, 0x0($at)
    nop
    subu $v0, $v0, $a1
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CFA5C
     nop
    break 7
.L800CFA5C:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFA74
     lui $at, 0x8000
    bne $v0, $at, .L800CFA74
     nop
    break 6
.L800CFA74:
    mflo $v0
    nop
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
    lui $at, %hi(D_80163C82)
    addiu $at, $at, %lo(D_80163C82)
    addu $at, $at, $a2
    lh $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    lh $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800CFAC4
     nop
    break 7
.L800CFAC4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800CFADC
     lui $at, 0x8000
    bne $v0, $at, .L800CFADC
     nop
    break 6
.L800CFADC:
    mflo $v0
    nop
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a3
    sh $v0, 0x0($at)
.L800CFAF4:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800CFB14 ReturnActorTask
# WHAT IT DOES: A task that moves a unit back to its place.
# HOW: Waits for its delay, then adds the three steps in each picture.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.ReturnActorTask, "ax", @progbits
.globl ReturnActorTask
ReturnActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a0, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CFC98
     addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CFBA8
     sll $v0, $a0, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CFCA8
     nop
.L800CFBA8:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800CFCA8
     nop
.L800CFC98:
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
.L800CFCA8:
    jr $ra
     nop

# @routine battle 800CFCB0 HopActorTask
# WHAT IT DOES: A task that moves a unit over the ground in a hop.
# HOW: The height comes from a table of curves with eight steps each; the task holds the number of the curve and
#      counts the steps.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.HopActorTask, "ax", @progbits
.globl HopActorTask
HopActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $t0, $v0, 5
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $t0
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800CFCF4
     addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $t0
    sh $v0, 0x0($at)
    j .L800CFE58
     nop
.L800CFCF4:
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $t0
    lh $a2, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $t0
    lh $a3, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $t0
    lhu $v1, 0x0($at)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a2
    sll $a0, $a0, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BC)
    addiu $at, $at, %lo(D_801620BC)
    addu $at, $at, $t0
    lw $a1, 0x0($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $t0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_1F80000C)
    sw $a2, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800008)
    sw $a3, %lo(D_1F800008)($at)
    lui $at, %hi(D_1F800010)
    sw $a1, %lo(D_1F800010)($at)
    addu $v0, $v0, $v1
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    sll $a1, $a1, 4
    addiu $v0, $v1, 0x1
    lui $at, %hi(D_801620C4)
    addiu $at, $at, %lo(D_801620C4)
    addu $at, $at, $t0
    sb $v0, 0x0($at)
    lui $v0, %hi(hop_curves)
    addiu $v0, $v0, %lo(hop_curves)
    addu $a1, $a1, $v0
    sll $v1, $v1, 1
    addu $v1, $v1, $a1
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    lhu $v0, 0x0($at)
    lhu $a1, 0x0($v1)
    lui $v1, %hi(currentActorTask)
    lh $v1, %lo(currentActorTask)($v1)
    addu $v0, $v0, $a1
    sll $v1, $v1, 5
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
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
.L800CFE58:
    jr $ra
     nop

# @routine battle 800CFE60 RiseThenMoveActorTask
# WHAT IT DOES: A task that lets a unit rise first and then move to its target while it sinks.
# HOW: Three phases: it sets the time of the rise; it rises by a fixed step; it moves over the ground and comes down
#      by a step worked out from the height it reached and the scale of the target.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.RiseThenMoveActorTask, "ax", @progbits
.globl RiseThenMoveActorTask
RiseThenMoveActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lh $a2, 0x0($at)
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a1
    lh $a3, 0x0($at)
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F80000C)
    sw $a2, %lo(D_1F80000C)($at)
    lui $at, %hi(D_1F800008)
    sw $a3, %lo(D_1F800008)($at)
    beq $v1, $v0, .L800CFF20
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800CFED4
     nop
    beq $v1, $zero, .L800CFEE8
     ori $v0, $zero, 0x1
    j .L800D01B8
     nop
.L800CFED4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D0098
     nop
    j .L800D01B8
     nop
.L800CFEE8:
    lui $at, %hi(D_801620C5)
    addiu $at, $at, %lo(D_801620C5)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    j .L800D01B8
     nop
.L800CFF20:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D0040
     sll $v1, $a2, 1
    ori $v0, $zero, 0x2
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $a2, 1
    addu $v0, $v0, $a2
    sll $a0, $v0, 5
    subu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $a2
    lui $at, %hi(D_801620C6)
    addiu $at, $at, %lo(D_801620C6)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sll $a0, $a0, 2
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    sll $v1, $a3, 1
    addu $v1, $v1, $a3
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a3
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lui $at, %hi(D_801620BC)
    addiu $at, $at, %lo(D_801620BC)
    addu $at, $at, $a1
    lw $a0, 0x0($at)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    subu $v1, $v1, $a0
    mult $v1, $v0
    mflo $v0
    lui $at, %hi(D_801620C6)
    addiu $at, $at, %lo(D_801620C6)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sra $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800D0008
     nop
    break 7
.L800D0008:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800D0020
     lui $at, 0x8000
    bne $v0, $at, .L800D0020
     nop
    break 6
.L800D0020:
    mflo $v0
    nop
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800D01B8
     nop
.L800D0040:
    addu $v1, $v1, $a2
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a2
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801620C0)
    addiu $at, $at, %lo(D_801620C0)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    j .L800D0190
     nop
.L800D0098:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D00D0
     sll $v0, $a2, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800D01B8
     nop
.L800D00D0:
    addu $v0, $v0, $a2
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a2
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    subu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L800D0190:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800D01B8:
    jr $ra
     nop

# @routine battle 800D01C0 MoveThenDropActorTask
# WHAT IT DOES: A task that moves a unit up to its target and then lets it drop on it.
# HOW: Three phases: it works out the step to the height it shall reach; it moves over the ground while it rises; it
#      drops, by a step that counts the scale of the target.
# Entry: nothing. Exit: nothing. The list of unit tasks calls it.
.section .text.MoveThenDropActorTask, "ax", @progbits
.globl MoveThenDropActorTask
MoveThenDropActorTask:
    lui $v0, %hi(currentActorTask)
    lh $v0, %lo(currentActorTask)($v0)
    nop
    sll $a1, $v0, 5
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    lui $at, %hi(D_801620B4)
    addiu $at, $at, %lo(D_801620B4)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    lh $v1, 0x0($at)
    lui $at, %hi(D_1F800008)
    sw $v0, %lo(D_1F800008)($at)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_1F80000C)
    sw $a0, %lo(D_1F80000C)($at)
    beq $v1, $v0, .L800D02E8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800D0234
     nop
    beq $v1, $zero, .L800D0248
     sll $v1, $a0, 1
    j .L800D0570
     nop
.L800D0234:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800D04C0
     nop
    j .L800D0570
     nop
.L800D0248:
    lui $at, %hi(D_801620C6)
    addiu $at, $at, %lo(D_801620C6)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a0
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620C0)
    addiu $at, $at, %lo(D_801620C0)
    addu $at, $at, $a1
    lw $v0, 0x0($at)
    lui $at, %hi(D_801620C6)
    addiu $at, $at, %lo(D_801620C6)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    subu $v0, $v0, $a0
    div $zero, $v0, $v1
    bne $v1, $zero, .L800D02C4
     nop
    break 7
.L800D02C4:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800D02DC
     lui $at, 0x8000
    bne $v0, $at, .L800D02DC
     nop
    break 6
.L800D02DC:
    mflo $v0
    j .L800D03D0
     ori $v1, $zero, 0x1
.L800D02E8:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D03F8
     sll $v0, $a0, 1
    lui $at, %hi(D_801620B6)
    addiu $at, $at, %lo(D_801620B6)
    addu $at, $at, $a1
    lh $a0, 0x0($at)
    lui $at, %hi(D_801620C5)
    addiu $at, $at, %lo(D_801620C5)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801620C0)
    addiu $at, $at, %lo(D_801620C0)
    addu $at, $at, $a1
    lw $v1, 0x0($at)
    lui $at, %hi(D_801620BC)
    addiu $at, $at, %lo(D_801620BC)
    addu $at, $at, $a1
    lw $a0, 0x0($at)
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    subu $v1, $v1, $a0
    mult $v1, $v0
    mflo $v0
    lui $at, %hi(D_801620C5)
    addiu $at, $at, %lo(D_801620C5)
    addu $at, $at, $a1
    lbu $v1, 0x0($at)
    sra $v0, $v0, 12
    div $zero, $v0, $v1
    bne $v1, $zero, .L800D03B0
     nop
    break 7
.L800D03B0:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L800D03C8
     lui $at, 0x8000
    bne $v0, $at, .L800D03C8
     nop
    break 6
.L800D03C8:
    mflo $v0
    ori $v1, $zero, 0x2
.L800D03D0:
    lui $at, %hi(D_801620AE)
    addiu $at, $at, %lo(D_801620AE)
    addu $at, $at, $a1
    sh $v1, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800D0570
     nop
.L800D03F8:
    addu $v0, $v0, $a0
    sll $v1, $v0, 5
    subu $v1, $v1, $v0
    sll $v1, $v1, 3
    subu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B8)
    addiu $at, $at, %lo(D_801620B8)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4C)
    addiu $at, $at, %lo(D_80151A4C)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620BA)
    addiu $at, $at, %lo(D_801620BA)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A50)
    addiu $at, $at, %lo(D_80151A50)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    addu $v0, $v0, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
    j .L800D0548
     nop
.L800D04C0:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lh $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800D04F8
     sll $v1, $a0, 1
    addiu $v0, $zero, -0x1
    lui $at, %hi(actorTasks)
    addiu $at, $at, %lo(actorTasks)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    j .L800D0570
     nop
.L800D04F8:
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $at, %hi(D_801620B2)
    addiu $at, $at, %lo(D_801620B2)
    addu $at, $at, $a1
    lhu $a0, 0x0($at)
    nop
    subu $v1, $v1, $a0
    lui $at, %hi(D_80151A4E)
    addiu $at, $at, %lo(D_80151A4E)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
.L800D0548:
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    lhu $v0, 0x0($at)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(D_801620B0)
    addiu $at, $at, %lo(D_801620B0)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
.L800D0570:
    jr $ra
     nop
