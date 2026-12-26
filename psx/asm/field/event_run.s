# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BB3A8 RunEntityScripts
# WHAT IT DOES: Runs the scripts of all entities for one picture.
# HOW: First it writes the time played and the countdown as hours, minutes and seconds where the scripts can read them;
#      beside the first it counts the pictures of the second, beside the second it counts down from 30. Then models
#      that were spoken to or walked into and lines that the player used ask their entities for a script. Talking
#      starts nothing while the player is locked, and only one model is heard in a picture. Last every entity runs up
#      to eight opcodes; one that returns something else than 0 ends its turn. An entity that is walking to or from
#      the others of the party waits, but for the one that gathers them. The monitor can go by one entity or by
#      one opcode at a time; the Japanese release has no monitor.
# Entry: nothing. Exit: nothing.
.section .text.RunEntityScripts, "ax", @progbits
.globl RunEntityScripts
RunEntityScripts:
    addiu $sp, $sp, -0x30
    lui $a1, 0x91A2
    lui $a0, %hi(play_seconds)
    addiu $a0, $a0, %lo(play_seconds)
    sw $ra, 0x28($sp)
    sw $s3, 0x24($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    sw $s0, 0x18($sp)
    lw $v0, 0x0($a0)
    ori $a1, $a1, 0xB3C5
    multu $v0, $a1
    mfhi $v0
    srl $v1, $v0, 11
    andi $v0, $v1, 0xFFFF
    sltiu $v0, $v0, 0x100
    bne $v0, $zero, .L800BB3F4
     addu $s1, $zero, $zero
    ori $v1, $zero, 0xFF
.L800BB3F4:
    lw $a0, 0x0($a0)
    nop
    multu $a0, $a1
    lui $at, %hi(played_hours)
    sb $v1, %lo(played_hours)($at)
    lui $a1, 0x8888
    ori $a1, $a1, 0x8889
    mfhi $v1
    srl $v1, $v1, 11
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v1, $a0, $v0
    andi $a0, $v1, 0xFFFF
    multu $a0, $a1
    mfhi $v1
    srl $v1, $v1, 5
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    lui $at, %hi(played_minutes)
    sb $v1, %lo(played_minutes)($at)
    lui $v1, %hi(played_seconds)
    lbu $v1, %lo(played_seconds)($v1)
    andi $v0, $a0, 0xFFFF
    beq $v1, $v0, .L800BB484
     lui $a1, 0x91A2
    lui $at, %hi(played_seconds)
    sb $a0, %lo(played_seconds)($at)
    lui $at, %hi(played_frames)
    sb $zero, %lo(played_frames)($at)
    j .L800BB49C
     nop
.L800BB484:
    lui $v0, %hi(played_frames)
    lbu $v0, %lo(played_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(played_frames)
    sb $v0, %lo(played_frames)($at)
.L800BB49C:
    lui $a0, %hi(countdownTime)
    addiu $a0, $a0, %lo(countdownTime)
    lw $v0, 0x0($a0)
    ori $a1, $a1, 0xB3C5
    multu $v0, $a1
    mfhi $v0
    srl $v1, $v0, 11
    andi $v0, $v1, 0xFFFF
    sltiu $v0, $v0, 0x100
    bne $v0, $zero, .L800BB4CC
     nop
    ori $v1, $zero, 0xFF
.L800BB4CC:
    lw $a0, 0x0($a0)
    nop
    multu $a0, $a1
    lui $at, %hi(countdown_hours)
    sb $v1, %lo(countdown_hours)($at)
    lui $a1, 0x8888
    ori $a1, $a1, 0x8889
    mfhi $v1
    srl $v1, $v1, 11
    sll $v0, $v1, 3
    subu $v0, $v0, $v1
    sll $v0, $v0, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    subu $v1, $a0, $v0
    andi $a0, $v1, 0xFFFF
    multu $a0, $a1
    mfhi $v1
    srl $v1, $v1, 5
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 2
    subu $a0, $a0, $v0
    lui $at, %hi(countdown_minutes)
    sb $v1, %lo(countdown_minutes)($at)
    lui $v1, %hi(countdown_seconds)
    lbu $v1, %lo(countdown_seconds)($v1)
    andi $v0, $a0, 0xFFFF
    beq $v1, $v0, .L800BB554
     ori $v0, $zero, 0x1E
    lui $at, %hi(countdown_seconds)
    sb $a0, %lo(countdown_seconds)($at)
    j .L800BB568
     nop
.L800BB554:
    lui $v0, %hi(countdown_frames)
    lbu $v0, %lo(countdown_frames)($v0)
    nop
    beq $v0, $zero, .L800BB570
     addiu $v0, $v0, -0x1
.L800BB568:
    lui $at, %hi(countdown_frames)
    sb $v0, %lo(countdown_frames)($at)
.L800BB570:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $s2, 0x3($v0)
    nop
    beq $s2, $zero, .L800BB654
     nop
    addu $s0, $zero, $zero
.L800BB590:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v1, $s0, $v0
    lbu $v0, 0x5A($v1)
    nop
    beq $v0, $zero, .L800BB5F8
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    bne $v0, $zero, .L800BB5E4
     nop
    bne $s1, $zero, .L800BB5E4
     ori $a1, $zero, 0x1
    lbu $a0, 0x57($v1)
    ori $a2, $zero, 0x1
    jal RequestEntityScript
     ori $s1, $zero, 0x1
.L800BB5E4:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $s0, $v0
    sb $zero, 0x5A($v0)
.L800BB5F8:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v1, $s0, $v0
    lbu $v0, 0x58($v1)
    nop
    beq $v0, $zero, .L800BB638
     ori $a1, $zero, 0x1
    lbu $a0, 0x57($v1)
    jal RequestEntityScript
     ori $a2, $zero, 0x2
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $s0, $v0
    sb $zero, 0x58($v0)
.L800BB638:
    addiu $s0, $s0, 0x84
    sll $v0, $s2, 5
    addu $v0, $v0, $s2
    sll $v0, $v0, 2
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BB590
     nop
.L800BB654:
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    nop
    blez $v0, .L800BB82C
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L800BB66C:
    lui $at, %hi(D_8007E7BD)
    addiu $at, $at, %lo(D_8007E7BD)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB6CC
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    bne $v0, $zero, .L800BB6BC
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x1
.L800BB6BC:
    lui $at, %hi(D_8007E7BD)
    addiu $at, $at, %lo(D_8007E7BD)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BB6CC:
    lui $at, %hi(D_8007E7BC)
    addiu $at, $at, %lo(D_8007E7BC)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB710
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x2
    lui $at, %hi(D_8007E7BC)
    addiu $at, $at, %lo(D_8007E7BC)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BB710:
    lui $at, %hi(D_8007E7BB)
    addiu $at, $at, %lo(D_8007E7BB)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB754
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x3
    lui $at, %hi(D_8007E7BB)
    addiu $at, $at, %lo(D_8007E7BB)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BB754:
    lui $at, %hi(D_8007E7BE)
    addiu $at, $at, %lo(D_8007E7BE)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB798
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x5
    lui $at, %hi(D_8007E7BE)
    addiu $at, $at, %lo(D_8007E7BE)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BB798:
    lui $at, %hi(D_8007E7BF)
    addiu $at, $at, %lo(D_8007E7BF)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB7DC
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x6
    lui $at, %hi(D_8007E7BF)
    addiu $at, $at, %lo(D_8007E7BF)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BB7DC:
    lui $at, %hi(D_8007E7BA)
    addiu $at, $at, %lo(D_8007E7BA)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB814
     addiu $s1, $s1, 0x1
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $a1, $zero, 0x1
    jal RequestEntityScript
     ori $a2, $zero, 0x4
.L800BB814:
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    nop
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800BB66C
     addiu $s0, $s0, 0x18
.L800BB82C:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $s3, $zero, 0x5
    lbu $s2, 0x2($v0)
.L800BB83C:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lbu $v0, 0x2($v0)
    nop
    sltu $v1, $v1, $v0
    bne $v1, $zero, .L800BB868
     nop
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
.L800BB868:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BB890
     nop
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    jal ScriptMonitorShow
     ori $a0, $zero, 0x4
.L800BB890:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB8CC
     nop
    lui $v0, %hi(partyGatherEntity)
    lbu $v0, %lo(partyGatherEntity)($v0)
    nop
    bne $v0, $v1, .L800BBB14
     nop
.L800BB8CC:
    ori $s0, $zero, 0x8
.L800BB8D0:
    lui $v0, %hi(script_run_mode)
    lbu $v0, %lo(script_run_mode)($v0)
    nop
    bne $v0, $s3, .L800BB964
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BB964
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BB93C
     ori $a0, $zero, 0x3
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BB964
     nop
.L800BB93C:
    ori $s1, $zero, 0x1
.L800BB940:
    sll $a1, $s1, 16
    lui $a2, %hi(D_800A013C)
    addiu $a2, $a2, %lo(D_800A013C)
    jal DebugWindowSetLine
     sra $a1, $a1, 16
    addiu $s1, $s1, 0x1
    slti $v0, $s1, 0x9
    bne $v0, $zero, .L800BB940
     ori $a0, $zero, 0x3
.L800BB964:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(currentOpcode)
    sb $v0, %lo(currentOpcode)($at)
    lui $v0, %hi(currentOpcode)
    lbu $v0, %lo(currentOpcode)($v0)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(opcode_handlers)
    addiu $at, $at, %lo(opcode_handlers)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jalr $v0
     nop
    beq $v0, $zero, .L800BBA54
     nop
    lui $v0, %hi(script_run_mode)
    lbu $v0, %lo(script_run_mode)($v0)
    nop
    bne $v0, $s3, .L800BBB14
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BBB14
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BBA44
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BBB14
     nop
.L800BBA44:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    j .L800BBAF8
     addiu $v0, $v0, 0x1
.L800BBA54:
    lui $v0, %hi(script_run_mode)
    lbu $v0, %lo(script_run_mode)($v0)
    nop
    bne $v0, $s3, .L800BBB08
     nop
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BBB08
     nop
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800BBAC0
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BBB08
     nop
.L800BBAC0:
    lui $v0, %hi(script_steps_done)
    lw $v0, %lo(script_steps_done)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(script_steps_done)
    sw $v0, %lo(script_steps_done)($at)
    slti $v0, $v0, 0x8
    bne $v0, $zero, .L800BBB88
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $at, %hi(script_steps_done)
    sw $zero, %lo(script_steps_done)($at)
    addiu $v0, $v0, 0x1
.L800BBAF8:
    lui $at, %hi(currentEntity)
    sb $v0, %lo(currentEntity)($at)
    j .L800BBB88
     nop
.L800BBB08:
    addiu $s0, $s0, -0x1
    bne $s0, $zero, .L800BB8D0
     nop
.L800BBB14:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $v1, %hi(script_run_mode)
    lbu $v1, %lo(script_run_mode)($v1)
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentEntity)
    sb $v0, %lo(currentEntity)($at)
    bne $v1, $s3, .L800BBB80
     addiu $s2, $s2, -0x1
    lui $v1, %hi(script_trace_choice)
    lbu $v1, %lo(script_trace_choice)($v1)
    nop
    andi $v0, $v1, 0x1
    beq $v0, $zero, .L800BBB80
     andi $v0, $v1, 0x4
    beq $v0, $zero, .L800BBB88
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    bne $v0, $zero, .L800BBB88
     nop
.L800BBB80:
    bne $s2, $zero, .L800BB83C
     nop
.L800BBB88:
    lui $v1, %hi(script_run_mode)
    lbu $v1, %lo(script_run_mode)($v1)
    ori $v0, $zero, 0x5
    bne $v1, $v0, .L800BBBA4
     nop
    lui $at, %hi(script_step_wanted)
    sb $zero, %lo(script_step_wanted)($at)
.L800BBBA4:
    jal UpdateScriptedAnims
     nop
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine field 800BBBCC UpdateScriptedAnims
# WHAT IT DOES: Sees to the animations of the models when they come to their end.
# HOW: A model that idles gets the animation it stands with, which repeats. Others repeat, stop at their last picture,
#      or go back to idling, as the state of the animation says. The model the player moves is left alone until the
#      player is locked.
# Entry: nothing. Exit: nothing.
.section .text.UpdateScriptedAnims, "ax", @progbits
.globl UpdateScriptedAnims
UpdateScriptedAnims:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $sp, $sp, -0x8
    lbu $v0, 0x2($v0)
    nop
    blez $v0, .L800BBF68
     addu $t2, $zero, $zero
    lui $t0, %hi(entityModel)
    addiu $t0, $t0, %lo(entityModel)
.L800BBBF0:
    lbu $a0, 0x0($t0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800BBF48
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lh $v0, 0x2A($v1)
    nop
    bne $v0, $a0, .L800BBC2C
     nop
    lbu $v0, 0x32($v1)
    nop
    beq $v0, $zero, .L800BBF48
     nop
.L800BBC2C:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800BBF48
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0144)
    addiu $at, $at, %lo(D_800A0144)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BBC68:
    lbu $a0, 0x0($t0)
    lui $t1, %hi(scriptModels)
    lw $t1, %lo(scriptModels)($t1)
    sll $v0, $a0, 5
    addu $v0, $v0, $a0
    sll $a3, $v0, 2
    addu $a2, $a3, $t1
    lbu $v0, 0x5E($a2)
    lui $at, %hi(modelIdleAnim)
    addiu $at, $at, %lo(modelIdleAnim)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    beq $v0, $v1, .L800BBD70
     sll $v0, $a0, 3
    sb $v1, 0x5E($a2)
    lbu $v1, 0x0($t0)
    lui $a2, %hi(scriptModels)
    lw $a2, %lo(scriptModels)($a2)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    sll $v1, $v1, 1
    lui $at, %hi(idleAnimSpeed)
    addiu $at, $at, %lo(idleAnimSpeed)
    addu $at, $at, $v1
    lhu $v1, 0x0($at)
    addu $v0, $v0, $a2
    sh $v1, 0x60($v0)
    lbu $v1, 0x0($t0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a2
    sh $zero, 0x62($v0)
    lbu $a0, 0x0($t0)
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $a1, 0x4($v0)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lhu $a1, 0x1A($v0)
    lw $a0, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a0, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    j .L800BBF48
     sh $v0, 0x64($v1)
.L800BBD70:
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    nop
    addu $v0, $v0, $v1
    lbu $a1, 0x4($v0)
    lui $v1, %hi(model_set)
    lw $v1, %lo(model_set)($v1)
    sll $v0, $a1, 3
    addu $v0, $v0, $a1
    lw $v1, 0x4($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lhu $a0, 0x1A($v0)
    lw $v1, 0x1C($v0)
    lui $at, %hi(D_80074F02)
    addiu $at, $at, %lo(D_80074F02)
    addu $at, $at, $a3
    lbu $v0, 0x0($at)
    addu $a0, $a0, $v1
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    nop
    addiu $v0, $v0, -0x1
    sh $v0, 0x64($a2)
    lbu $v1, 0x0($t0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    j .L800BBE10
     addu $a0, $v0, $t1
.L800BBDF0:
    lbu $v1, 0x0($t0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
.L800BBE10:
    lhu $v0, 0x62($a0)
    lh $v1, 0x64($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BBF48
     nop
    j .L800BBF48
     sh $zero, 0x62($a0)
.L800BBE34:
    lbu $a0, 0x0($t0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x62($v1)
    lh $v1, 0x64($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BBF48
     ori $v0, $zero, 0x4
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800BBE7C:
    lbu $v0, 0x0($t0)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x64($v1)
    nop
    sll $v0, $v0, 4
    j .L800BBF48
     sh $v0, 0x62($v1)
.L800BBEB0:
    lbu $a0, 0x0($t0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x62($v1)
    lh $v1, 0x64($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BBF48
     nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    j .L800BBF48
     nop
.L800BBF00:
    lbu $a0, 0x0($t0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lhu $v0, 0x62($v1)
    lh $v1, 0x64($v1)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BBF48
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800BBF48:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    addiu $t2, $t2, 0x1
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BBBF0
     addiu $t0, $t0, 0x1
.L800BBF68:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table field 800A0144 D_800A0144
.section .rodata.D_800A0144, "a", @progbits
.globl D_800A0144
D_800A0144:
    .word .L800BBC68
    .word .L800BBDF0
    .word .L800BBE34
    .word .L800BBE7C
    .word .L800BBE7C
    .word .L800BBEB0
    .word .L800BBF00

# @routine field 800BBF74 RequestEntityScript
# WHAT IT DOES: Asks an entity to run one of its scripts at a given level.
# HOW: When the entity is busy with something less urgent and nothing waits at that level, its present place is put
#      aside and it goes on at the script's start. A script that is empty is not started. A walk of the entity's
#      model ends, and with it its animation. The monitor gets a line for the request and one for the answer.
# Entry: the entity, the level, where a lower one is more urgent, the script. Exit: 0 when the entity does something
#        as urgent or more, else not 0.
.section .text.RequestEntityScript, "ax", @progbits
.globl RequestEntityScript
RequestEntityScript:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a2, $zero
    sw $ra, 0x20($sp)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BC0A4
     sw $s0, 0x10($sp)
    addiu $v0, $a2, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x6
    beq $v0, $zero, .L800BC06C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A01BC)
    addiu $at, $at, %lo(D_800A01BC)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BBFDC:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0160)
    addiu $a1, $a1, %lo(D_800A0160)
    j .L800BC064
     nop
.L800BBFF4:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0168)
    addiu $a1, $a1, %lo(D_800A0168)
    j .L800BC064
     nop
.L800BC00C:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0170)
    addiu $a1, $a1, %lo(D_800A0170)
    j .L800BC064
     nop
.L800BC024:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0178)
    addiu $a1, $a1, %lo(D_800A0178)
    j .L800BC064
     nop
.L800BC03C:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A0180)
    addiu $a1, $a1, %lo(D_800A0180)
    j .L800BC064
     nop
.L800BC054:
    lui $a0, %hi(script_trace_text)
    addiu $a0, $a0, %lo(script_trace_text)
    lui $a1, %hi(D_800A018C)
    addiu $a1, $a1, %lo(D_800A018C)
.L800BC064:
    jal TextCopyLine
     nop
.L800BC06C:
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    addu $a0, $s0, $zero
    sll $a1, $s1, 16
    sra $a1, $a1, 13
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $a1, $a1, 0x20
    jal TextAppend
     addu $a1, $a1, $v0
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800BC0A4:
    sll $v0, $s1, 16
    sra $t0, $v0, 16
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    sll $v1, $s3, 16
    sra $t1, $v1, 16
    slt $v0, $t1, $v0
    beq $v0, $zero, .L800BC2EC
     sll $t2, $t0, 3
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    addu $v0, $t2, $v0
    addu $v0, $v0, $t1
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800BC318
     sll $a0, $s2, 16
    sra $a0, $a0, 15
    lui $a2, %hi(fieldScript)
    lw $a2, %lo(fieldScript)($a2)
    sll $v1, $t0, 6
    lhu $a3, 0x6($a2)
    lbu $v0, 0x2($a2)
    sll $a3, $a3, 18
    sra $a3, $a3, 16
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $a1, $a0, $v1
    addu $a1, $a1, $a3
    addu $a1, $a1, $a2
    addu $v1, $v1, $a2
    addu $a0, $a0, $v1
    addu $a0, $a0, $a3
    lbu $v0, 0x21($a0)
    lbu $a3, 0x20($a1)
    sll $v0, $v0, 8
    or $a3, $a3, $v0
    addu $a2, $a3, $a2
    lbu $v0, 0x0($a2)
    nop
    beq $v0, $zero, .L800BC2BC
     sll $a0, $t0, 4
    lui $v0, %hi(entityScriptNumber)
    addiu $v0, $v0, %lo(entityScriptNumber)
    addu $v0, $t2, $v0
    addu $v0, $v0, $t1
    sb $s2, 0x0($v0)
    lui $v0, %hi(waitingScriptPlace)
    addiu $v0, $v0, %lo(waitingScriptPlace)
    addu $a0, $a0, $v0
    lui $a1, %hi(scriptPlace)
    addiu $a1, $a1, %lo(scriptPlace)
    sll $v0, $t0, 1
    addu $v0, $v0, $a1
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    lhu $a1, 0x0($v0)
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    sh $a1, 0x0($v1)
    sh $a3, 0x0($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t0
    sb $s3, 0x0($at)
    beq $v1, $v0, .L800BC280
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BC250
     nop
    sb $zero, 0x5E($a0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    lui $a0, %hi(scriptModels)
    lw $a0, %lo(scriptModels)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $zero, 0x62($v0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v1, 0x0($at)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    sh $zero, 0x64($v0)
.L800BC250:
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sb $zero, 0x5D($v1)
.L800BC280:
    sll $v0, $s1, 16
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sra $v0, $v0, 15
    lui $at, %hi(entityWait)
    addiu $at, $at, %lo(entityWait)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800BC318
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800A0198)
    addiu $a0, $a0, %lo(D_800A0198)
    j .L800BC2DC
     addu $a1, $zero, $zero
.L800BC2BC:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BC2E4
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A01A4)
    addiu $a0, $a0, %lo(D_800A01A4)
.L800BC2DC:
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800BC2E4:
    j .L800BC318
     ori $v0, $zero, 0x1
.L800BC2EC:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BC314
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A01AC)
    addiu $a0, $a0, %lo(D_800A01AC)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800BC314:
    addu $v0, $zero, $zero
.L800BC318:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table field 800A01BC D_800A01BC
.section .rodata.D_800A01BC, "a", @progbits
.globl D_800A01BC
D_800A01BC:
    .word .L800BBFDC
    .word .L800BBFF4
    .word .L800BC00C
    .word .L800BC024
    .word .L800BC03C
    .word .L800BC054
