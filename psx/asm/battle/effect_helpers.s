# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800D4FA8 NewEffectMessage
# WHAT IT DOES: Takes the next place in the ring of messages that effects send to the battle.
# HOW: Sixteen places; an old message that nobody has read is written over.
# Entry: what the message says. Exit: the message, which the caller fills.
.section .text.NewEffectMessage, "ax", @progbits
.globl NewEffectMessage
NewEffectMessage:
    lui $a1, %hi(effect_message_next)
    lw $a1, %lo(effect_message_next)($a1)
    nop
    sll $v1, $a1, 2
    addiu $v0, $a1, 0x1
    andi $v0, $v0, 0xF
    lui $at, %hi(effect_message_kinds)
    addiu $at, $at, %lo(effect_message_kinds)
    addu $at, $at, $v1
    sw $a0, 0x0($at)
    addu $v1, $v1, $a1
    sll $v1, $v1, 2
    lui $at, %hi(effect_message_next)
    sw $v0, %lo(effect_message_next)($at)
    lui $v0, %hi(effect_messages)
    addiu $v0, $v0, %lo(effect_messages)
    jr $ra
     addu $v0, $v1, $v0

# @routine battle 800D4FF0 ReadEffectMessage
# WHAT IT DOES: Reads the oldest message that an effect has sent.
# HOW: Without a new one it gives the last again, and 0 for what it says.
# Entry: where the message's address goes. Exit: what it says, 0 for nothing new.
.section .text.ReadEffectMessage, "ax", @progbits
.globl ReadEffectMessage
ReadEffectMessage:
    lui $v0, %hi(effect_message_next)
    lw $v0, %lo(effect_message_next)($v0)
    lui $v1, %hi(effect_message_read)
    lw $v1, %lo(effect_message_read)($v1)
    nop
    beq $v0, $v1, .L800D505C
     addu $a1, $a0, $zero
    sll $v0, $v1, 2
    addu $v1, $v0, $v1
    sll $v1, $v1, 2
    lui $a0, %hi(effect_messages)
    addiu $a0, $a0, %lo(effect_messages)
    lui $at, %hi(effect_message_kinds)
    addiu $at, $at, %lo(effect_message_kinds)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    addu $v1, $v1, $a0
    sw $v1, 0x0($a1)
    lui $v1, %hi(effect_message_read)
    lw $v1, %lo(effect_message_read)($v1)
    nop
    addiu $v1, $v1, 0x1
    andi $v1, $v1, 0xF
    lui $at, %hi(effect_message_read)
    sw $v1, %lo(effect_message_read)($at)
    j .L800D5084
     nop
.L800D505C:
    addiu $v0, $v0, -0x1
    andi $v0, $v0, 0xF
    sll $v1, $v0, 2
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $v0, %hi(effect_messages)
    addiu $v0, $v0, %lo(effect_messages)
    addu $v1, $v1, $v0
    sw $v1, 0x0($a1)
    addu $v0, $zero, $zero
.L800D5084:
    jr $ra
     nop

# @routine battle 800D508C FadeScreenTask
# WHAT IT DOES: A task that lays white over the screen and changes how strong it is.
# HOW: Adds a grey to each picture. At full white its step is taken away and it stays; when the grey is gone the
#      task ends. While the battle is halted nothing changes.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.FadeScreenTask, "ax", @progbits
.globl FadeScreenTask
FadeScreenTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D510C
     addu $v1, $v0, $v1
    lw $a0, 0xC($v1)
    nop
    beq $a0, $zero, .L800D510C
     nop
    lw $v0, 0x4($v1)
    nop
    addu $v0, $v0, $a0
    bgtz $v0, .L800D50F4
     sw $v0, 0x4($v1)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($v1)
    lui $at, %hi(screen_fade)
    sw $zero, %lo(screen_fade)($at)
    j .L800D5128
     nop
.L800D50F4:
    ori $a0, $zero, 0xFFFF
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800D510C
     nop
    sw $a0, 0x4($v1)
    sw $zero, 0xC($v1)
.L800D510C:
    lbu $a0, 0x5($v1)
    nop
    addu $a1, $a0, $zero
    jal AddScreenColour
     addu $a2, $a0, $zero
    lui $at, %hi(battle_packet_pointer)
    sw $v0, %lo(battle_packet_pointer)($at)
.L800D5128:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D5138 FadeScreenToWhite
# WHAT IT DOES: Takes the screen to full white over some pictures.
# HOW: There is one task for it; it is started when it does not run yet.
# Entry: the number of pictures. Exit: nothing.
.section .text.FadeScreenToWhite, "ax", @progbits
.globl FadeScreenToWhite
FadeScreenToWhite:
    lui $v0, %hi(screen_fade)
    lw $v0, %lo(screen_fade)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $v0, $zero, .L800D517C
     sw $ra, 0x14($sp)
    lui $a0, %hi(FadeScreenTask)
    addiu $a0, $a0, %lo(FadeScreenTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(screen_fade)
    sw $v0, %lo(screen_fade)($at)
.L800D517C:
    lui $v0, 0x1
    div $zero, $v0, $s0
    bne $s0, $zero, .L800D5190
     nop
    break 7
.L800D5190:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800D51A8
     lui $at, 0x8000
    bne $v0, $at, .L800D51A8
     nop
    break 6
.L800D51A8:
    mflo $v0
    lui $v1, %hi(screen_fade)
    lw $v1, %lo(screen_fade)($v1)
    nop
    sw $zero, 0x4($v1)
    sw $v0, 0xC($v1)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D51D4 FadeScreenFromWhite
# WHAT IT DOES: Brings the screen back from white over some pictures.
# HOW: Does nothing when no white lies over it.
# Entry: the number of pictures. Exit: nothing.
.section .text.FadeScreenFromWhite, "ax", @progbits
.globl FadeScreenFromWhite
FadeScreenFromWhite:
    lui $a1, %hi(screen_fade)
    lw $a1, %lo(screen_fade)($a1)
    nop
    beq $a1, $zero, .L800D5228
     nop
    lw $v0, 0x4($a1)
    nop
    subu $v0, $zero, $v0
    div $zero, $v0, $a0
    bne $a0, $zero, .L800D5204
     nop
    break 7
.L800D5204:
    addiu $at, $zero, -0x1
    bne $a0, $at, .L800D521C
     lui $at, 0x8000
    bne $v0, $at, .L800D521C
     nop
    break 6
.L800D521C:
    mflo $v0
    nop
    sw $v0, 0xC($a1)
.L800D5228:
    jr $ra
     nop

# @routine battle 800D5230 FadeStageTask
# WHAT IT DOES: A task that changes the light of the stage.
# HOW: Adds a step in each picture; it ends when its pictures are over.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.FadeStageTask, "ax", @progbits
.globl FadeStageTask
FadeStageTask:
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D5298
     addu $a1, $v0, $v1
    lw $v0, 0x4($a1)
    lw $v1, 0x8($a1)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x4($a1)
    sra $v0, $v0, 16
    lui $at, %hi(stage_fade_level)
    sh $v0, %lo(stage_fade_level)($at)
    lw $v0, 0xC($a1)
    nop
    addiu $v0, $v0, -0x1
    bne $v0, $zero, .L800D5298
     sw $v0, 0xC($a1)
    addiu $v0, $zero, -0x1
    lui $at, %hi(stage_fade)
    sw $zero, %lo(stage_fade)($at)
    sh $v0, 0x0($a1)
.L800D5298:
    jr $ra
     nop

# @routine battle 800D52A0 FadeStageBrightness
# WHAT IT DOES: Moves the light of the stage to a level over some pictures.
# HOW: While one such task runs, another one is not started.
# Entry: the level, 0 is full light; the number of pictures. Exit: nothing.
.section .text.FadeStageBrightness, "ax", @progbits
.globl FadeStageBrightness
FadeStageBrightness:
    lui $v0, %hi(stage_fade)
    lw $v0, %lo(stage_fade)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    bne $v0, $zero, .L800D5338
     sw $ra, 0x18($sp)
    lui $a0, %hi(FadeStageTask)
    addiu $a0, $a0, %lo(FadeStageTask)
    jal StartEffectTask
     nop
    lui $a1, %hi(stage_fade_level)
    lh $a1, %lo(stage_fade_level)($a1)
    sll $a0, $s1, 16
    sll $a1, $a1, 16
    subu $a0, $a0, $a1
    div $zero, $a0, $s0
    bne $s0, $zero, .L800D52F8
     nop
    break 7
.L800D52F8:
    addiu $at, $zero, -0x1
    bne $s0, $at, .L800D5310
     lui $at, 0x8000
    bne $a0, $at, .L800D5310
     nop
    break 6
.L800D5310:
    mflo $a0
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(stage_fade)
    sw $v0, %lo(stage_fade)($at)
    sw $s0, 0xC($v0)
    sw $a1, 0x4($v0)
    sw $a0, 0x8($v0)
.L800D5338:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D5350 RunForEachTarget
# WHAT IT DOES: A task that calls a routine for one target after the other.
# HOW: Looks for the next unit in the mask and calls. Without a pause it goes on in the same picture.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.RunForEachTarget, "ax", @progbits
.globl RunForEachTarget
RunForEachTarget:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D5430
     addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    bne $v0, $zero, .L800D5408
     nop
.L800D5390:
    lh $v0, 0x0($s0)
    lh $a0, 0x4($s0)
    j .L800D53A8
     addu $v1, $v0, $zero
.L800D53A0:
    addu $v1, $v0, $zero
    sh $v1, 0x0($s0)
.L800D53A8:
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800D53A0
     addiu $v0, $v1, 0x1
    lw $v0, 0xC($s0)
    lh $a0, 0x0($s0)
    lh $a1, 0x6($s0)
    jalr $v0
     nop
    ori $v0, $zero, 0x1
    lhu $a0, 0x0($s0)
    lh $v1, 0x4($s0)
    addiu $a0, $a0, 0x1
    sllv $v0, $v0, $a0
    slt $v1, $v1, $v0
    beq $v1, $zero, .L800D53F8
     sh $a0, 0x0($s0)
    addiu $v0, $zero, -0x1
    j .L800D5430
     sh $v0, 0x0($s0)
.L800D53F8:
    lh $v0, 0x8($s0)
    nop
    beq $v0, $zero, .L800D5390
     nop
.L800D5408:
    lhu $v0, 0x2($s0)
    lh $v1, 0x8($s0)
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800D5430
     nop
    sh $zero, 0x2($s0)
.L800D5430:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D5444 ForEachTarget
# WHAT IT DOES: Has a routine called for every target, one after the other with a pause between.
# HOW: Fills a task for RunForEachTarget.
# Entry: the mask of the targets, a value for the routine, the pause, the routine. Exit: nothing.
.section .text.ForEachTarget, "ax", @progbits
.globl ForEachTarget
ForEachTarget:
    addiu $sp, $sp, -0x28
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $s3, 0x1C($sp)
    lui $a0, %hi(RunForEachTarget)
    addiu $a0, $a0, %lo(RunForEachTarget)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     addu $s3, $a3, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    sh $s0, 0x4($v0)
    sh $s1, 0x6($v0)
    sh $s2, 0x8($v0)
    sw $s3, 0xC($v0)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800D54BC CountTargets
# WHAT IT DOES: Counts the units in a mask.
# HOW: Looks at ten bits.
# Entry: the mask. Exit: how many.
.section .text.CountTargets, "ax", @progbits
.globl CountTargets
CountTargets:
    addu $a1, $zero, $zero
    addu $v1, $zero, $zero
.L800D54C4:
    srav $v0, $a0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800D54D8
     addiu $v1, $v1, 0x1
    addiu $a1, $a1, 0x1
.L800D54D8:
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L800D54C4
     nop
    jr $ra
     addu $v0, $a1, $zero

# @routine battle 800D54EC GetTargetsCentre
# WHAT IT DOES: Gives the middle of the places where several units stand.
# HOW: The middle between the least and the most of x and of z, on the ground.
# Entry: the mask of the units, where the place goes. Exit: the place.
.section .text.GetTargetsCentre, "ax", @progbits
.globl GetTargetsCentre
GetTargetsCentre:
    ori $t1, $zero, 0x7FFF
    ori $t3, $zero, 0x7FFF
    addiu $t0, $zero, -0x8000
    addiu $t2, $zero, -0x8000
    addu $a3, $zero, $zero
    lui $a2, %hi(D_80151A24)
    addiu $a2, $a2, %lo(D_80151A24)
.L800D5508:
    srav $v0, $a0, $a3
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800D5560
     nop
    lh $v1, 0x28($a2)
    nop
    slt $v0, $v1, $t1
    beq $v0, $zero, .L800D5530
     slt $v0, $t0, $v1
    addu $t1, $v1, $zero
.L800D5530:
    beq $v0, $zero, .L800D553C
     nop
    addu $t0, $v1, $zero
.L800D553C:
    lh $v1, 0x2C($a2)
    nop
    slt $v0, $v1, $t3
    beq $v0, $zero, .L800D5554
     slt $v0, $t2, $v1
    addu $t3, $v1, $zero
.L800D5554:
    beq $v0, $zero, .L800D5560
     nop
    addu $t2, $v1, $zero
.L800D5560:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0xA
    bne $v0, $zero, .L800D5508
     addiu $a2, $a2, 0xB9C
    addu $v0, $t1, $t0
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x0($a1)
    addu $v0, $t3, $t2
    srl $v1, $v0, 31
    addu $v0, $v0, $v1
    sra $v0, $v0, 1
    sh $v0, 0x4($a1)
    addu $v0, $a1, $zero
    jr $ra
     sh $zero, 0x2($a1)

# @routine battle 800D55A4 GetActorScaledRadius
# WHAT IT DOES: Gives the radius of a unit's body, times 16.
# HOW: The unit's scale counts.
# Entry: the unit. Exit: the radius.
.section .text.GetActorScaledRadius, "ax", @progbits
.globl GetActorScaledRadius
GetActorScaledRadius:
    sll $v1, $a0, 1
    addu $v1, $v1, $a0
    sll $v0, $v1, 5
    subu $v0, $v0, $v1
    sll $v0, $v0, 3
    subu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_801518EA)
    addiu $at, $at, %lo(D_801518EA)
    addu $at, $at, $v0
    lh $v1, 0x0($at)
    lui $at, %hi(D_801518F6)
    addiu $at, $at, %lo(D_801518F6)
    addu $at, $at, $v0
    lh $v0, 0x0($at)
    sll $v1, $v1, 4
    mult $v0, $v1
    mflo $v0
    jr $ra
     sra $v0, $v0, 12

# @routine battle 800D55F4 PlayEffectSound
# WHAT IT DOES: Gives a command to the sound driver.
# HOW: The commands 33, 34 and 35 have three, four and five values, all others two.
# Entry: the command, its values. Exit: nothing.
.section .text.PlayEffectSound, "ax", @progbits
.globl PlayEffectSound
PlayEffectSound:
    sw $a0, 0x0($sp)
    sw $a1, 0x4($sp)
    sw $a2, 0x8($sp)
    sw $a3, 0xC($sp)
    addiu $sp, $sp, -0x18
    sw $a0, 0x18($sp)
    lhu $v0, 0x18($sp)
    sw $ra, 0x10($sp)
    andi $v1, $v0, 0xFFFF
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x22
    beq $v1, $v0, .L800D565C
     addiu $a3, $sp, 0x18
    slti $v0, $v1, 0x23
    beq $v0, $zero, .L800D5648
     ori $v0, $zero, 0x21
    beq $v1, $v0, .L800D5660
     ori $a2, $zero, 0x3
    j .L800D5660
     ori $a2, $zero, 0x2
.L800D5648:
    ori $v0, $zero, 0x23
    beq $v1, $v0, .L800D5660
     ori $a2, $zero, 0x5
    j .L800D5660
     ori $a2, $zero, 0x2
.L800D565C:
    ori $a2, $zero, 0x4
.L800D5660:
    beq $a2, $zero, .L800D5690
     ori $a1, $zero, 0x1
    lui $a0, %hi(sound_first_value)
    addiu $a0, $a0, %lo(sound_first_value)
    addiu $v1, $a3, 0x4
.L800D5674:
    lw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a1, $a1, 0x1
    sw $v0, 0x0($a0)
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800D5674
     addiu $a0, $a0, 0x4
.L800D5690:
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D56A8 GetSoundPan
# WHAT IT DOES: Gives the side from which a sound at a point comes.
# HOW: The place on the screen from left to right, 0 to 127.
# Entry: the point. Exit: the side.
.section .text.GetSoundPan, "ax", @progbits
.globl GetSoundPan
GetSoundPan:
    addiu $sp, $sp, -0x30
    sw $s1, 0x24($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x20($sp)
    lui $s0, %hi(battle_camera_matrix)
    addiu $s0, $s0, %lo(battle_camera_matrix)
    sw $ra, 0x28($sp)
    jal SetRotMatrix
     addu $a0, $s0, $zero
    jal SetTransMatrix
     addu $a0, $s0, $zero
    addu $a0, $s1, $zero
    addiu $a1, $sp, 0x10
    addiu $a2, $sp, 0x18
    jal RotTransPers
     addiu $a3, $sp, 0x1C
    lh $v0, 0x10($sp)
    nop
    bgez $v0, .L800D5700
     slti $v0, $v0, 0x140
    j .L800D5710
     sh $zero, 0x10($sp)
.L800D5700:
    bne $v0, $zero, .L800D5714
     lui $v0, 0x6666
    ori $v0, $zero, 0x13F
    sh $v0, 0x10($sp)
.L800D5710:
    lui $v0, 0x6666
.L800D5714:
    lh $v1, 0x10($sp)
    ori $v0, $v0, 0x6667
    sll $v1, $v1, 7
    mult $v1, $v0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 7
    subu $v0, $v0, $v1
    lw $ra, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800D574C GetTargetsSoundPan
# WHAT IT DOES: Gives the side from which a sound at the middle of several units comes.
# HOW: The two routines above.
# Entry: the mask of the units. Exit: the side.
.section .text.GetTargetsSoundPan, "ax", @progbits
.globl GetTargetsSoundPan
GetTargetsSoundPan:
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    jal GetTargetsCentre
     addiu $a1, $sp, 0x10
    jal GetSoundPan
     addiu $a0, $sp, 0x10
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D5774 ShowTargetHit
# WHAT IT DOES: Tells the battle that an effect has hit a target.
# HOW: A target that a barrier covers gets another message.
# Entry: the target. Exit: the message.
.section .text.ShowTargetHit, "ax", @progbits
.globl ShowTargetHit
ShowTargetHit:
    lui $v0, %hi(barrier_targets)
    lh $v0, %lo(barrier_targets)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    srav $v0, $v0, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800D57A0
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x6
.L800D57A0:
    jal NewEffectMessage
     nop
    sh $s0, 0x0($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800D57C0 RunHitMessages
# WHAT IT DOES: A task that tells the battle of one target after the other that it is hit.
# HOW: Waits, then sends a message at every pause and takes the target out of its mask, until none is left.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.RunHitMessages, "ax", @progbits
.globl RunHitMessages
RunHitMessages:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s0, 0x18($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D58BC
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $a0, 0x4($s0)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L800D58AC
     subu $v1, $v1, $a0
    lh $v0, 0x6($s0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800D5820
     nop
    break 7
.L800D5820:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800D5838
     lui $at, 0x8000
    bne $v1, $at, .L800D5838
     nop
    break 6
.L800D5838:
    mfhi $v0
    nop
    bne $v0, $zero, .L800D58AC
     nop
    lh $v0, 0x0($s0)
    lh $a0, 0x8($s0)
    j .L800D5860
     addu $v1, $v0, $zero
.L800D5858:
    addu $v1, $v0, $zero
    sh $v1, 0x0($s0)
.L800D5860:
    srav $v0, $a0, $v0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800D5858
     addiu $v0, $v1, 0x1
    jal NewEffectMessage
     ori $a0, $zero, 0x4
    lhu $v1, 0x0($s0)
    nop
    sh $v1, 0x0($v0)
    lh $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $v1
    lhu $v1, 0x8($s0)
    nor $v0, $zero, $v0
    and $v1, $v1, $v0
    bne $v1, $zero, .L800D58AC
     sh $v1, 0x8($s0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L800D58AC:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L800D58BC:
    lw $ra, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D58D0 StartHitMessages
# WHAT IT DOES: Has the battle told of several targets that they are hit, one after the other.
# HOW: Fills a task for RunHitMessages.
# Entry: the mask of the targets, the wait before the first, the pause between them. Exit: nothing.
.section .text.StartHitMessages, "ax", @progbits
.globl StartHitMessages
StartHitMessages:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a1, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(RunHitMessages)
    addiu $a0, $a0, %lo(RunHitMessages)
    sw $ra, 0x1C($sp)
    jal StartEffectTask
     addu $s0, $a2, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    sh $s1, 0x8($v0)
    sh $s0, 0x6($v0)
    sh $s2, 0x4($v0)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D5938 HitListMessagesTask
# WHAT IT DOES: A task that tells the battle of the units in the list effectTargetList that they are hit.
# HOW: As RunHitMessages, with a message that also says the place in the list.
# Entry: nothing. Exit: nothing. The list of effect tasks calls it.
.section .text.HitListMessagesTask, "ax", @progbits
.globl HitListMessagesTask
HitListMessagesTask:
    addiu $sp, $sp, -0x20
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $a0, %hi(battle_paused)
    lbu $a0, %lo(battle_paused)($a0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    bne $a0, $zero, .L800D5A4C
     addu $s0, $v0, $v1
    lh $v1, 0x2($s0)
    lh $a0, 0x4($s0)
    nop
    slt $v0, $v1, $a0
    bne $v0, $zero, .L800D5A3C
     subu $v1, $v1, $a0
    lh $v0, 0x6($s0)
    nop
    div $zero, $v1, $v0
    bne $v0, $zero, .L800D59A0
     nop
    break 7
.L800D59A0:
    addiu $at, $zero, -0x1
    bne $v0, $at, .L800D59B8
     lui $at, 0x8000
    bne $v1, $at, .L800D59B8
     nop
    break 6
.L800D59B8:
    mfhi $v0
    nop
    bne $v0, $zero, .L800D5A3C
     ori $s2, $zero, 0xFF
    lh $v0, 0x0($s0)
    nop
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $s1, 0x0($at)
    nop
    beq $s1, $s2, .L800D5A38
     addiu $v0, $zero, -0x1
    jal NewEffectMessage
     ori $a0, $zero, 0xA
    sh $s1, 0x0($v0)
    lhu $v1, 0x0($s0)
    nop
    sh $v1, 0x10($v0)
    lhu $v0, 0x0($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($s0)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    lui $at, %hi(effectTargetList)
    addiu $at, $at, %lo(effectTargetList)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $s2, .L800D5A3C
     addiu $v0, $zero, -0x1
.L800D5A38:
    sh $v0, 0x0($s0)
.L800D5A3C:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
.L800D5A4C:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800D5A68 StartHitListMessages
# WHAT IT DOES: Has the battle told of the units in the list effectTargetList that they are hit.
# HOW: Fills a task for HitListMessagesTask.
# Entry: the wait before the first, the pause between them. Exit: nothing.
.section .text.StartHitListMessages, "ax", @progbits
.globl StartHitListMessages
StartHitListMessages:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    lui $a0, %hi(HitListMessagesTask)
    addiu $a0, $a0, %lo(HitListMessagesTask)
    sw $ra, 0x18($sp)
    jal StartEffectTask
     addu $s0, $a1, $zero
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    sh $s0, 0x6($v0)
    sh $s1, 0x4($v0)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
