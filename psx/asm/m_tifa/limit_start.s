# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine m_tifa 801B0020 TifaPacketBufferTask
# WHAT IT DOES: Gives the limit break its buffer for drawing commands, one of two by turns.
# HOW: The two lie in the program's big buffer, behind the sparks. The task ends when no other effect task runs.
# Entry: nothing. Exit: the packet pointer stands at the start of the buffer.
.section .text.TifaPacketBufferTask, "ax", @progbits
.globl TifaPacketBufferTask
TifaPacketBufferTask:
    lui $v0, %hi(battle_frame_side)
    lw $v0, %lo(battle_frame_side)($v0)
    nop
    bne $v0, $zero, .L801B0044
     lui $v1, 0x1
    lui $v1, %hi(tifa_buffer_address)
    lw $v1, %lo(tifa_buffer_address)($v1)
    j .L801B0050
     ori $v0, $zero, 0x9960
.L801B0044:
    lui $v0, %hi(tifa_buffer_address)
    lw $v0, %lo(tifa_buffer_address)($v0)
    ori $v1, $v1, 0x4960
.L801B0050:
    addu $v1, $v0, $v1
    lui $v0, %hi(effect_task_count)
    lh $v0, %lo(effect_task_count)($v0)
    lui $at, %hi(tifa_next_packet)
    sw $v1, %lo(tifa_next_packet)($at)
    slti $v0, $v0, 0x2
    beq $v0, $zero, .L801B0080
     addiu $v0, $zero, -0x1
    lui $v1, %hi(tifa_packet_buffer_task)
    lw $v1, %lo(tifa_packet_buffer_task)($v1)
    nop
    sw $v0, 0x0($v1)
.L801B0080:
    jr $ra
     nop

# @routine m_tifa 801B00B0 StartBeatRush
# WHAT IT DOES: Starts Beat Rush.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartBeatRush, "ax", @progbits
.globl StartBeatRush
StartBeatRush:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B00D0 StartSomersault
# WHAT IT DOES: Starts Somersault.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartSomersault, "ax", @progbits
.globl StartSomersault
StartSomersault:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x2
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B00F0 StartWaterkick
# WHAT IT DOES: Starts Waterkick.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartWaterkick, "ax", @progbits
.globl StartWaterkick
StartWaterkick:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x3
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B0110 StartMeteodrive
# WHAT IT DOES: Starts Meteodrive.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartMeteodrive, "ax", @progbits
.globl StartMeteodrive
StartMeteodrive:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x4
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B0130 StartDolphinBlow
# WHAT IT DOES: Starts Dolphin Blow.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartDolphinBlow, "ax", @progbits
.globl StartDolphinBlow
StartDolphinBlow:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x5
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B0150 StartMeteorStrike
# WHAT IT DOES: Starts Meteor Strike.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartMeteorStrike, "ax", @progbits
.globl StartMeteorStrike
StartMeteorStrike:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x6
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801B0170 StartFinalHeaven
# WHAT IT DOES: Starts Final Heaven.
# HOW: The routine for all blows does it.
# Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
.section .text.StartFinalHeaven, "ax", @progbits
.globl StartFinalHeaven
StartFinalHeaven:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StartTifaBlow
     ori $a2, $zero, 0x7
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801BCCD4 TifaBufferMessageTask
# WHAT IT DOES: Sends the battle a message with the program's big buffer, five frames after it was started. Nothing known starts it.
# HOW: The message is of kind 7, with the value 26.
# Entry: nothing; the running task counts the frames. Exit: nothing.
.section .text.TifaBufferMessageTask, "ax", @progbits
.globl TifaBufferMessageTask
TifaBufferMessageTask:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(current_effect_task)
    lh $v0, %lo(current_effect_task)($v0)
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    addu $s0, $v0, $v1
    lh $v0, 0x2($s0)
    nop
    slti $v0, $v0, 0x5
    bne $v0, $zero, .L801BCD30
     nop
    jal NewEffectMessage
     ori $a0, $zero, 0x7
    ori $v1, $zero, 0x1A
    sh $v1, 0x10($v0)
    lui $v1, %hi(tifa_big_buffer)
    addiu $v1, $v1, %lo(tifa_big_buffer)
    sw $v1, 0xC($v0)
    addiu $v0, $zero, -0x1
    sh $v0, 0x0($s0)
.L801BCD30:
    lhu $v0, 0x2($s0)
    nop
    addiu $v0, $v0, 0x1
    sh $v0, 0x2($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801BCD54 FirstOfTargets
# WHAT IT DOES: Gives the first of the targets.
# HOW: Counts the bits from the lowest up and keeps the place of the first one that is set. With no bit set the result is left to
#      chance.
# Entry: the targets as bits. Exit: the target's place among the actors.
.section .text.FirstOfTargets, "ax", @progbits
.globl FirstOfTargets
FirstOfTargets:
    addu $v1, $zero, $zero
    addu $a1, $zero, $zero
    ori $a3, $zero, 0x1
.L801BCD60:
    srav $v0, $a0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L801BCD80
     nop
    addiu $a1, $a1, 0x1
    bne $a1, $a3, .L801BCD80
     nop
    addu $a2, $v1, $zero
.L801BCD80:
    addiu $v1, $v1, 0x1
    slti $v0, $v1, 0xA
    bne $v0, $zero, .L801BCD60
     nop
    jr $ra
     addu $v0, $a2, $zero

# @routine m_tifa 801BCD98 PrepareTifaLimits
# WHAT IT DOES: Makes everything ready that all of the blows use.
# HOW: Hands the pictures and two single pixels to the video memory and works out the points of the disc and of the two rings.
# Entry: nothing. Exit: the addresses of the big buffer and of the sparks.
.section .text.PrepareTifaLimits, "ax", @progbits
.globl PrepareTifaLimits
PrepareTifaLimits:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(tifa_big_buffer)
    addiu $a0, $a0, %lo(tifa_big_buffer)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $v0, $zero, 0x9000
    addu $v0, $a0, $v0
    sw $ra, 0x10($sp)
    lui $at, %hi(tifa_buffer_address)
    sw $a0, %lo(tifa_buffer_address)($at)
    lui $at, %hi(hit_sparks)
    sw $v0, %lo(hit_sparks)($at)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $a0, %hi(single_pixels_area)
    addiu $a0, $a0, %lo(single_pixels_area)
    lui $a1, %hi(single_pixels)
    addiu $a1, $a1, %lo(single_pixels)
    jal ImageQueueLoad
     nop
    ori $a0, $zero, 0x8
    jal MakeTifaCirclePoints
     ori $a1, $zero, 0x100
    ori $a0, $zero, 0x20
    lui $a2, %hi(light_ring_outer_points)
    addiu $a2, $a2, %lo(light_ring_outer_points)
    jal MakeTifaRingPoints
     ori $a1, $zero, 0x200
    ori $a0, $zero, 0x20
    lui $a2, %hi(light_ring_inner_points)
    addiu $a2, $a2, %lo(light_ring_inner_points)
    jal MakeTifaRingPoints
     ori $a1, $zero, 0x180
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine m_tifa 801BCE2C StartTifaBlow
# WHAT IT DOES: Starts one of the seven blows.
# HOW: Starts the task that gives out the buffers and then the timetable of the blow. In Final Heaven the menu text is hidden.
# Entry: the targets as bits, Tifa's place among the actors, the blow, 1 to 7. Exit: the timetable's valueC is the first
#        target.
.section .text.StartTifaBlow, "ax", @progbits
.globl StartTifaBlow
StartTifaBlow:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a2, $zero
    lui $a0, %hi(TifaPacketBufferTask)
    addiu $a0, $a0, %lo(TifaPacketBufferTask)
    sw $ra, 0x20($sp)
    jal StartEffectTask
     sw $s0, 0x10($sp)
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $v0, $v0, $v1
    lui $at, %hi(tifa_packet_buffer_task)
    sw $v0, %lo(tifa_packet_buffer_task)($at)
    sltiu $v0, $s1, 0x8
    beq $v0, $zero, .L801BCF3C
     sll $v0, $s1, 2
    lui $at, %hi(D_801B0000)
    addiu $at, $at, %lo(D_801B0000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801BCE9C:
    lui $a0, %hi(DirectBeatRushTask)
    addiu $a0, $a0, %lo(DirectBeatRushTask)
    j .L801BCEF4
     nop
.L801BCEAC:
    lui $a0, %hi(DirectSomersaultTask)
    addiu $a0, $a0, %lo(DirectSomersaultTask)
    j .L801BCEF4
     nop
.L801BCEBC:
    lui $a0, %hi(DirectWaterkickTask)
    addiu $a0, $a0, %lo(DirectWaterkickTask)
    j .L801BCEF4
     nop
.L801BCECC:
    lui $a0, %hi(DirectMeteodriveTask)
    addiu $a0, $a0, %lo(DirectMeteodriveTask)
    j .L801BCEF4
     nop
.L801BCEDC:
    lui $a0, %hi(DirectDolphinBlowTask)
    addiu $a0, $a0, %lo(DirectDolphinBlowTask)
    j .L801BCEF4
     nop
.L801BCEEC:
    lui $a0, %hi(DirectMeteorStrikeTask)
    addiu $a0, $a0, %lo(DirectMeteorStrikeTask)
.L801BCEF4:
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    j .L801BCF3C
     addu $s0, $v0, $v1
.L801BCF10:
    lui $a0, %hi(DirectFinalHeavenTask)
    addiu $a0, $a0, %lo(DirectFinalHeavenTask)
    jal StartEffectTask
     nop
    sll $v0, $v0, 5
    lui $v1, %hi(effect_tasks)
    addiu $v1, $v1, %lo(effect_tasks)
    addu $s0, $v0, $v1
    ori $v0, $zero, 0x1
    lui $at, %hi(cinematicEffectActive)
    sb $v0, %lo(cinematicEffectActive)($at)
.L801BCF3C:
    jal FirstOfTargets
     addu $a0, $s2, $zero
    sh $v0, 0x14($s0)
    sh $s1, 0x16($s0)
    sh $zero, 0x18($s0)
    lui $at, %hi(tifa_targets)
    sw $s2, %lo(tifa_targets)($at)
    lui $at, %hi(tifa_actor)
    sw $s3, %lo(tifa_actor)($at)
    lui $at, %hi(trail_next_line)
    sw $zero, %lo(trail_next_line)($at)
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table m_tifa 801B0000 D_801B0000
.section .rodata.D_801B0000, "a", @progbits
.globl D_801B0000
D_801B0000:
    .word .L801BCF3C
    .word .L801BCE9C
    .word .L801BCEAC
    .word .L801BCEBC
    .word .L801BCECC
    .word .L801BCEDC
    .word .L801BCEEC
    .word .L801BCF10
