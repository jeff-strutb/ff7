# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B7F6C WaitWhileBattlePaused
# WHAT IT DOES: Waits for something that another part of the program reports.
# HOW: Keeps the disc's reader going while a flag of the kernel is set, then clears the flag beside it.
# Entry: nothing. Exit: nothing.
.section .text.WaitWhileBattlePaused, "ax", @progbits
.globl WaitWhileBattlePaused
WaitWhileBattlePaused:
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    addiu $sp, $sp, -0x20
    beq $v0, $zero, .L800B7F9C
     sw $ra, 0x18($sp)
.L800B7F80:
    jal CheckEffectThread
     nop
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L800B7F80
     nop
.L800B7F9C:
    lui $at, %hi(battle_paused)
    sb $zero, %lo(battle_paused)($at)
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B7FB4 CheckEffectThread
# WHAT IT DOES: Notes whether files are still being loaded.
# HOW: Asks the disc's reader, which goes on with its work at the same time.
# Entry: nothing. Exit: nothing; effectLoadRunning is 0 when nothing is left to load.
.section .text.CheckEffectThread, "ax", @progbits
.globl CheckEffectThread
CheckEffectThread:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal DiscStep
     nop
    lui $at, %hi(effectLoadRunning)
    sb $v0, %lo(effectLoadRunning)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B7FDC DrawBattleShowFrame
# WHAT IT DOES: Makes and shows one picture of the battle.
# HOW: Empties the drawing lists, moves and draws everything, and notes whether the show is idle: no script and no
#      effect runs. The rules keep the time of the turns going. Then come the menu, the clock and the change of
#      pictures.
# Entry: nothing. Exit: nothing; battleShowIdle is 1 when the show is idle.
.section .text.DrawBattleShowFrame, "ax", @progbits
.globl DrawBattleShowFrame
DrawBattleShowFrame:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal CheckEffectThread
     nop
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x10
    jal ClearOTagR
     addiu $a0, $a0, 0x40A4
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x2
    jal ClearOTag
     addiu $a0, $a0, 0x4070
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x2
    jal ClearOTag
     addiu $a0, $a0, 0x4078
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x1000
    jal ClearOTagR
     addiu $a0, $a0, 0x70
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x9
    jal ClearOTagR
     addiu $a0, $a0, 0x4080
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x2
    jal ClearOTag
     addiu $a0, $a0, 0x40E4
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    ori $a1, $zero, 0x2
    jal ClearOTag
     addiu $a0, $a0, 0x40EC
    lui $v1, 0x8018
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    bne $v0, $zero, .L800B8098
     ori $v1, $v1, 0x4000
    lui $v1, 0x8016
    ori $v1, $v1, 0x8000
.L800B8098:
    lui $at, %hi(battle_packet_pointer)
    sw $v1, %lo(battle_packet_pointer)($at)
    jal QueueMixingMode
     ori $a0, $zero, 0x1
    jal RunBattleMessages
     nop
    jal RunBattleScene
     nop
    addu $a0, $zero, $zero
    ori $a2, $zero, 0x1
    addu $v1, $zero, $zero
    lui $a1, %hi(effect_task_count)
    lh $a1, %lo(effect_task_count)($a1)
.L800B80CC:
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800B80F8
     nop
    lui $at, %hi(battleShowIdle)
    sb $zero, %lo(battleShowIdle)($at)
    j .L800B8128
     nop
.L800B80F8:
    bne $a1, $zero, .L800B8110
     nop
    lui $at, %hi(battleShowIdle)
    sb $a2, %lo(battleShowIdle)($at)
    j .L800B811C
     addiu $a0, $a0, 0x1
.L800B8110:
    lui $at, %hi(battleShowIdle)
    sb $zero, %lo(battleShowIdle)($at)
    addiu $a0, $a0, 0x1
.L800B811C:
    slti $v0, $a0, 0xA
    bne $v0, $zero, .L800B80CC
     addiu $v1, $v1, 0xB9C
.L800B8128:
    jal UpdateBattleTurnState
     nop
    jal QueueMixingMode
     ori $a0, $zero, 0x2
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    jal DrawBattleTopWindow
     addiu $a0, $a0, 0x40E4
    lui $v0, %hi(emptyCallMade)
    lbu $v0, %lo(emptyCallMade)($v0)
    nop
    bne $v0, $zero, .L800B8170
     nop
    jal ResetGraph
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x1
    lui $at, %hi(emptyCallMade)
    sb $v0, %lo(emptyCallMade)($at)
.L800B8170:
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800B81A8
     ori $a1, $zero, 0x10
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    ori $a2, $zero, 0x10
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lw $a3, 0x0($v0)
    jal DrawBattleTimer
     addiu $a0, $a0, 0x40E4
.L800B81A8:
    jal VSync
     ori $a0, $zero, 0x1
    lui $at, %hi(frame_time_unread)
    sw $v0, %lo(frame_time_unread)($at)
    jal ImageQueueRun
     nop
    jal CheckEffectThread
     nop
    jal SwapBattleDrawBuffers
     nop
    lui $a0, %hi(battleViewDistance)
    lh $a0, %lo(battleViewDistance)($a0)
    lui $at, %hi(drawBufferResult)
    sw $v0, %lo(drawBufferResult)($at)
    jal SetGeomScreen
     nop
    lui $v0, %hi(battleFrameCounter)
    lbu $v0, %lo(battleFrameCounter)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(battleFrameCounter)
    sb $v0, %lo(battleFrameCounter)($at)
    jal WaitWhileBattlePaused
     nop
    jal PublishActorScreenPlaces
     nop
    lui $v0, %hi(readyMembersShown)
    lhu $v0, %lo(readyMembersShown)($v0)
    nop
    lui $at, %hi(readyMembersCopy)
    sh $v0, %lo(readyMembersCopy)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B8234 StartWaitingActionEffect
# WHAT IT DOES: Starts the effect of the action that is shown, when one waits.
# HOW: The actor at work brings it about.
# Entry: 1 when an effect waits. Exit: nothing; none waits any more.
.section .text.StartWaitingActionEffect, "ax", @progbits
.globl StartWaitingActionEffect
StartWaitingActionEffect:
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800B8258
     sw $ra, 0x10($sp)
    lui $a0, %hi(actingActor)
    lbu $a0, %lo(actingActor)($a0)
    jal StartActionEffect
     nop
    lui $at, %hi(actionEffectWaiting)
    sb $zero, %lo(actionEffectWaiting)($at)
.L800B8258:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B8268 ReturnActorsToIdle
# WHAT IT DOES: Lets every actor whose movement has ended go back to its idle movement.
# HOW: The rules say which movement that is; it changes with the statuses. An actor that is being hit is left alone.
# Entry: nothing. Exit: nothing.
.section .text.ReturnActorsToIdle, "ax", @progbits
.globl ReturnActorsToIdle
ReturnActorsToIdle:
    addu $t0, $zero, $zero
    ori $t1, $zero, 0x1
    lui $a1, %hi(actorIdleAnimations)
    addiu $a1, $a1, %lo(actorIdleAnimations)
    addu $a0, $zero, $zero
    addu $a3, $zero, $zero
    addu $a2, $zero, $zero
.L800B8284:
    lui $at, %hi(D_801636B9)
    addiu $at, $at, %lo(D_801636B9)
    addu $at, $at, $a2
    lbu $v0, 0x0($at)
    nop
    sb $v0, 0x0($a1)
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $a3
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800B8338
     addiu $a3, $a3, 0x74
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $a0
    lh $v1, 0x0($at)
    lbu $v0, 0x0($a1)
    nop
    beq $v1, $v0, .L800B8338
     nop
    lui $at, %hi(D_8015190A)
    addiu $at, $at, %lo(D_8015190A)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $t1, .L800B8338
     nop
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    ori $v0, $v0, 0x1
    lui $at, %hi(D_80151922)
    addiu $at, $at, %lo(D_80151922)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
    lbu $v0, 0x0($a1)
    nop
    lui $at, %hi(D_801518E6)
    addiu $at, $at, %lo(D_801518E6)
    addu $at, $at, $a0
    sh $v0, 0x0($at)
.L800B8338:
    addiu $a1, $a1, 0x1
    addiu $a0, $a0, 0xB9C
    addiu $t0, $t0, 0x1
    slti $v0, $t0, 0xA
    bne $v0, $zero, .L800B8284
     addiu $a2, $a2, 0x10
    lui $at, %hi(D_80163787)
    sb $zero, %lo(D_80163787)($at)
    jr $ra
     nop

# @routine battle 800B8360 QueueMixingMode
# WHAT IT DOES: Sets the way see-through shapes are mixed with the picture for the list of modes.
# HOW: Puts a packet with the drawing mode into that list.
# Entry: the way of mixing, 0 to 3. Exit: nothing; the next free packet lies behind it.
.section .text.QueueMixingMode, "ax", @progbits
.globl QueueMixingMode
QueueMixingMode:
    addiu $sp, $sp, -0x20
    ori $a1, $zero, 0x1
    andi $a3, $a0, 0x3
    ori $a2, $zero, 0x1
    lui $v0, %hi(battle_packet_pointer)
    lw $v0, %lo(battle_packet_pointer)($v0)
    sll $a3, $a3, 5
    sw $ra, 0x18($sp)
    sw $zero, 0x10($sp)
    jal SetDrawMode
     addu $a0, $v0, $zero
    lui $a0, %hi(battle_frame)
    lw $a0, %lo(battle_frame)($a0)
    lui $a1, %hi(battle_packet_pointer)
    lw $a1, %lo(battle_packet_pointer)($a1)
    nop
    addiu $v0, $a1, 0xC
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
    jal AddPrim
     addiu $a0, $a0, 0x4078
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B83C4 QueueActorModels
# WHAT IT DOES: Draws the actors of both sides in the right order.
# HOW: The party comes first, unless one of it hangs on another actor; then the enemies do.
# Entry: nothing. Exit: nothing.
.section .text.QueueActorModels, "ax", @progbits
.globl QueueActorModels
QueueActorModels:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a0, $zero, $zero
    addu $v1, $zero, $zero
.L800B83D4:
    lui $at, %hi(D_8015120C)
    addiu $at, $at, %lo(D_8015120C)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800B840C
     addiu $a0, $a0, 0x1
    jal QueueEnemyModels
     nop
    jal QueuePartyModels
     nop
    j .L800B8428
     nop
.L800B840C:
    slti $v0, $a0, 0x3
    bne $v0, $zero, .L800B83D4
     addiu $v1, $v1, 0x74
    jal QueuePartyModels
     nop
    jal QueueEnemyModels
     nop
.L800B8428:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
