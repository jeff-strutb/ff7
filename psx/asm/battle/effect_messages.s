# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B888C FindActionTarget
# WHAT IT DOES: Finds a unit among the targets of the action that is shown.
# HOW: Walks the list of 78. The original gives no result when the unit is not in it.
# Entry: the unit. Exit: its place in the list.
.section .text.FindActionTarget, "ax", @progbits
.globl FindActionTarget
FindActionTarget:
    addu $v1, $zero, $zero
.L800B8890:
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $a0, $v0, .L800B88B4
     sll $v0, $v1, 16
    j .L800B88C4
     sra $v0, $v0, 16
.L800B88B4:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0x4E
    bne $v0, $zero, .L800B8890
     nop
.L800B88C4:
    jr $ra
     nop

# @routine battle 800B88CC ShowActorHit
# WHAT IT DOES: Starts the task that shows how a unit is hit.
# HOW: The numbers come from the unit's first place in the list of targets.
# Entry: the unit. Exit: nothing.
.section .text.ShowActorHit, "ax", @progbits
.globl ShowActorHit
ShowActorHit:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    lui $a0, %hi(ShowHitTask)
    addiu $a0, $a0, %lo(ShowHitTask)
    sw $ra, 0x14($sp)
    jal StartEffectTask
     nop
    addu $a0, $s0, $zero
    addu $s0, $v0, $zero
    sll $v0, $s0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v0
    sh $a0, 0x0($at)
    jal FindActionTarget
     nop
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    jal FillHitTask
     addu $a1, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B8944 ShowActorHitOfSeveral
# WHAT IT DOES: Starts the task that shows one hit of several on a unit.
# HOW: The place in the list of targets is given. The unit is marked when it falls with this hit.
# Entry: the unit, the place. Exit: nothing.
.section .text.ShowActorHitOfSeveral, "ax", @progbits
.globl ShowActorHitOfSeveral
ShowActorHitOfSeveral:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(ShowHitTask)
    addiu $a0, $a0, %lo(ShowHitTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    addu $a0, $s0, $zero
    sll $v1, $v0, 5
    lui $at, %hi(D_8016297C)
    addiu $at, $at, %lo(D_8016297C)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_80162980)
    addiu $at, $at, %lo(D_80162980)
    addu $at, $at, $v1
    sh $s1, 0x0($at)
    jal FillHitTask
     addu $a1, $v0, $zero
    sll $s0, $s0, 3
    lui $at, %hi(D_80163CC2)
    addiu $at, $at, %lo(D_80163CC2)
    addu $at, $at, $s0
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800B89E4
     sll $v0, $s1, 3
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    j .L800B8A0C
     ori $v1, $v1, 0x10
.L800B89E4:
    subu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFEF
.L800B8A0C:
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B8A34 FillHitTask
# WHAT IT DOES: Gives a hit's task the numbers it shows.
# HOW: Copies the waiting record and adds the unit that acts and whether the hit is silent.
# Entry: the place in the list of targets, the task. Exit: nothing.
.section .text.FillHitTask, "ax", @progbits
.globl FillHitTask
FillHitTask:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(pendingHits)
    addiu $at, $at, %lo(pendingHits)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    sll $a1, $a1, 5
    lui $at, %hi(D_80162982)
    addiu $at, $at, %lo(D_80162982)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $v0, %hi(actingActor)
    lbu $v0, %lo(actingActor)($v0)
    lui $at, %hi(D_800F99EE)
    addiu $at, $at, %lo(D_800F99EE)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80162984)
    addiu $at, $at, %lo(D_80162984)
    addu $at, $at, $a1
    sh $v0, 0x0($at)
    lui $at, %hi(D_80162986)
    addiu $at, $at, %lo(D_80162986)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    lui $at, %hi(D_800F99F0)
    addiu $at, $at, %lo(D_800F99F0)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_80162988)
    addiu $at, $at, %lo(D_80162988)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    lui $at, %hi(D_800F99F2)
    addiu $at, $at, %lo(D_800F99F2)
    addu $at, $at, $v1
    lh $v0, 0x0($at)
    nop
    lui $at, %hi(D_8016298C)
    addiu $at, $at, %lo(D_8016298C)
    addu $at, $at, $a1
    sw $v0, 0x0($at)
    lui $v0, %hi(hitTaskSilent)
    lbu $v0, %lo(hitTaskSilent)($v0)
    lui $at, %hi(D_800F99F4)
    addiu $at, $at, %lo(D_800F99F4)
    addu $at, $at, $v1
    lhu $a0, 0x0($at)
    lui $at, %hi(D_80162990)
    addiu $at, $at, %lo(D_80162990)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    lui $at, %hi(D_8016297E)
    addiu $at, $at, %lo(D_8016297E)
    addu $at, $at, $a1
    sh $a0, 0x0($at)
    lui $at, %hi(D_800F99F6)
    addiu $at, $at, %lo(D_800F99F6)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(D_80162991)
    addiu $at, $at, %lo(D_80162991)
    addu $at, $at, $a1
    sb $v0, 0x0($at)
    jr $ra
     nop

# @routine battle 800B8B48 HandleEffectMessages
# WHAT IT DOES: Does what the effects asked for since the last picture.
# HOW: Takes one message after the other. 1 and 2 begin and end a mark at a point, 4 and 5 show a hit with the new
#      statuses, 6 is a barrier, 7 reads a file, 9 is a hit alone, 10 is one hit of several.
# Entry: nothing. Exit: nothing.
.section .text.HandleEffectMessages, "ax", @progbits
.globl HandleEffectMessages
HandleEffectMessages:
    addiu $sp, $sp, -0x28
    sw $s1, 0x1C($sp)
    lui $s1, %hi(creaturePlaceX)
    addiu $s1, $s1, %lo(creaturePlaceX)
    sw $ra, 0x20($sp)
    sw $s0, 0x18($sp)
.L800B8B60:
    jal ReadEffectMessage
     addiu $a0, $sp, 0x10
    beq $v0, $zero, .L800B8E30
     addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L800B8B60
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0634)
    addiu $at, $at, %lo(D_800A0634)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800B8B98:
    lw $v0, 0x10($sp)
    nop
    lh $s0, 0x0($v0)
    lui $at, %hi(oneHitOfSeveral)
    sb $zero, %lo(oneHitOfSeveral)($at)
    jal ShowActorHit
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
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
    jal FindActionTarget
     addu $a0, $s0, $zero
    sll $v1, $s0, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v0, $v0, 16
    sra $v0, $v0, 13
    lui $at, %hi(D_80163CC4)
    addiu $at, $at, %lo(D_80163CC4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sll $v1, $v1, 2
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    j .L800B8B60
     nop
.L800B8C44:
    lw $v0, 0x10($sp)
    nop
    lh $a0, 0x0($v0)
    lui $at, %hi(oneHitOfSeveral)
    sb $zero, %lo(oneHitOfSeveral)($at)
    jal ShowActorHit
     nop
    j .L800B8B60
     nop
.L800B8C68:
    lw $v1, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(oneHitOfSeveral)
    sb $v0, %lo(oneHitOfSeveral)($at)
    lh $s0, 0x0($v1)
    lh $a1, 0x10($v1)
    jal ShowActorHitOfSeveral
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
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
    jal FindActionTarget
     addu $a0, $s0, $zero
    sll $v1, $s0, 3
    subu $v1, $v1, $s0
    sll $v1, $v1, 2
    addu $v1, $v1, $s0
    sll $v0, $v0, 16
    sra $v0, $v0, 13
    sll $v1, $v1, 2
    lui $a0, %hi(hitsShown)
    lbu $a0, %lo(hitsShown)($a0)
    lui $at, %hi(D_80163CC4)
    addiu $at, $at, %lo(D_80163CC4)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addiu $a0, $a0, 0x1
    lui $at, %hi(actorLooks)
    addiu $at, $at, %lo(actorLooks)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    lui $at, %hi(hitsShown)
    sb $a0, %lo(hitsShown)($at)
    j .L800B8B60
     nop
.L800B8D2C:
    lw $v1, 0x10($sp)
    nop
    lhu $v0, 0x4($v1)
    nop
    sh $v0, 0x0($s1)
    lhu $v0, 0x6($v1)
    nop
    sh $v0, 0x2($s1)
    lhu $v0, 0x8($v1)
    nop
    sh $v0, 0x4($s1)
    lhu $v0, 0x10($v1)
    lui $a0, %hi(RunEffectCreatureTask)
    addiu $a0, $a0, %lo(RunEffectCreatureTask)
    lui $at, %hi(creatureFacing)
    sh $v0, %lo(creatureFacing)($at)
    jal StartEffectTask
     nop
    lui $at, %hi(effectCreatureState)
    sb $zero, %lo(effectCreatureState)($at)
    j .L800B8B60
     nop
.L800B8D84:
    ori $v0, $zero, 0xFF
    lui $at, %hi(effectCreatureState)
    sb $v0, %lo(effectCreatureState)($at)
    j .L800B8B60
     nop
.L800B8D98:
    lw $v0, 0x10($sp)
    nop
    lh $s0, 0x0($v0)
    jal StartBarrierEffect
     addu $a0, $s0, $zero
    sll $v1, $s0, 1
    addu $v1, $v1, $s0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $s0
    sll $v0, $v0, 2
    ori $v1, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    j .L800B8B60
     nop
.L800B8DE4:
    lw $v1, 0x10($sp)
    nop
    lh $v0, 0x10($v1)
    lw $a2, 0xC($v1)
    sll $v0, $v0, 3
    lui $at, %hi(effect_files)
    addiu $at, $at, %lo(effect_files)
    addu $at, $at, $v0
    lw $a0, 0x0($at)
    lui $at, %hi(D_800E8C94)
    addiu $at, $at, %lo(D_800E8C94)
    addu $at, $at, $v0
    lw $a1, 0x0($at)
    jal DiscReadPacked
     addu $a3, $zero, $zero
    jal CheckEffectThread
     nop
    j .L800B8B60
     nop
.L800B8E30:
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table battle 800A0634 D_800A0634
.section .rodata.D_800A0634, "a", @progbits
.globl D_800A0634
D_800A0634:
    .word .L800B8D2C
    .word .L800B8D84
    .word .L800B8B60
    .word .L800B8B98
    .word .L800B8B98
    .word .L800B8D98
    .word .L800B8DE4
    .word .L800B8B60
    .word .L800B8C44
    .word .L800B8C68

# @routine battle 800B8E48 EndActorSpecialLook
# WHAT IT DOES: Ends the special look a unit had during an effect.
# HOW: Its script counts as over; the 0x80 of its display flags and its own scale go.
# Entry: the unit. Exit: nothing.
.section .text.EndActorSpecialLook, "ax", @progbits
.globl EndActorSpecialLook
EndActorSpecialLook:
    andi $a0, $a0, 0xFF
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
    ori $a1, $zero, 0x1
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v0
    sb $a1, 0x0($at)
    andi $v1, $v1, 0x7F
    lui $at, %hi(D_80151909)
    addiu $at, $at, %lo(D_80151909)
    addu $at, $at, $v0
    sb $v1, 0x0($at)
    sll $v0, $a0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    nop
    andi $v1, $v1, 0xFFDF
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    jr $ra
     nop
