# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BA568 RunEntityScripts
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
    bne $v0, $zero, .L800BA5B4
     addu $s2, $zero, $zero
    ori $v1, $zero, 0xFF
.L800BA5B4:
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
    beq $v1, $v0, .L800BA644
     lui $a1, 0x91A2
    lui $at, %hi(played_seconds)
    sb $a0, %lo(played_seconds)($at)
    lui $at, %hi(played_frames)
    sb $zero, %lo(played_frames)($at)
    j .L800BA65C
     nop
.L800BA644:
    lui $v0, %hi(played_frames)
    lbu $v0, %lo(played_frames)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(played_frames)
    sb $v0, %lo(played_frames)($at)
.L800BA65C:
    lui $a0, %hi(countdownTime)
    addiu $a0, $a0, %lo(countdownTime)
    lw $v0, 0x0($a0)
    ori $a1, $a1, 0xB3C5
    multu $v0, $a1
    mfhi $v0
    srl $v1, $v0, 11
    andi $v0, $v1, 0xFFFF
    sltiu $v0, $v0, 0x100
    bne $v0, $zero, .L800BA68C
     nop
    ori $v1, $zero, 0xFF
.L800BA68C:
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
    beq $v1, $v0, .L800BA714
     ori $v0, $zero, 0x1E
    lui $at, %hi(countdown_seconds)
    sb $a0, %lo(countdown_seconds)($at)
    j .L800BA728
     nop
.L800BA714:
    lui $v0, %hi(countdown_frames)
    lbu $v0, %lo(countdown_frames)($v0)
    nop
    beq $v0, $zero, .L800BA730
     addiu $v0, $v0, -0x1
.L800BA728:
    lui $at, %hi(countdown_frames)
    sb $v0, %lo(countdown_frames)($at)
.L800BA730:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $s1, 0x3($v0)
    nop
    beq $s1, $zero, .L800BA814
     nop
    addu $s0, $zero, $zero
.L800BA750:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v1, $s0, $v0
    lbu $v0, 0x5A($v1)
    nop
    beq $v0, $zero, .L800BA7B8
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    bne $v0, $zero, .L800BA7A4
     nop
    bne $s2, $zero, .L800BA7A4
     ori $a1, $zero, 0x1
    lbu $a0, 0x57($v1)
    ori $a2, $zero, 0x1
    jal RequestEntityScript
     ori $s2, $zero, 0x1
.L800BA7A4:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $s0, $v0
    sb $zero, 0x5A($v0)
.L800BA7B8:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v1, $s0, $v0
    lbu $v0, 0x58($v1)
    nop
    beq $v0, $zero, .L800BA7F8
     ori $a1, $zero, 0x1
    lbu $a0, 0x57($v1)
    jal RequestEntityScript
     ori $a2, $zero, 0x2
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $s0, $v0
    sb $zero, 0x58($v0)
.L800BA7F8:
    addiu $s0, $s0, 0x84
    sll $v0, $s1, 5
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800BA750
     nop
.L800BA814:
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    nop
    blez $v0, .L800BA9EC
     addu $s1, $zero, $zero
    addu $s0, $zero, $zero
.L800BA82C:
    lui $at, %hi(D_8007DE21)
    addiu $at, $at, %lo(D_8007DE21)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA88C
     nop
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $v0, 0x32($v0)
    nop
    bne $v0, $zero, .L800BA87C
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x1
.L800BA87C:
    lui $at, %hi(D_8007DE21)
    addiu $at, $at, %lo(D_8007DE21)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BA88C:
    lui $at, %hi(D_8007DE20)
    addiu $at, $at, %lo(D_8007DE20)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA8D0
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x2
    lui $at, %hi(D_8007DE20)
    addiu $at, $at, %lo(D_8007DE20)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BA8D0:
    lui $at, %hi(D_8007DE1F)
    addiu $at, $at, %lo(D_8007DE1F)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA914
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x3
    lui $at, %hi(D_8007DE1F)
    addiu $at, $at, %lo(D_8007DE1F)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BA914:
    lui $at, %hi(D_8007DE22)
    addiu $at, $at, %lo(D_8007DE22)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA958
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x5
    lui $at, %hi(D_8007DE22)
    addiu $at, $at, %lo(D_8007DE22)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BA958:
    lui $at, %hi(D_8007DE23)
    addiu $at, $at, %lo(D_8007DE23)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA99C
     ori $a1, $zero, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    jal RequestEntityScript
     ori $a2, $zero, 0x6
    lui $at, %hi(D_8007DE23)
    addiu $at, $at, %lo(D_8007DE23)
    addu $at, $at, $s0
    sb $zero, 0x0($at)
.L800BA99C:
    lui $at, %hi(D_8007DE1E)
    addiu $at, $at, %lo(D_8007DE1E)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BA9D4
     addiu $s1, $s1, 0x1
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    ori $a1, $zero, 0x1
    jal RequestEntityScript
     ori $a2, $zero, 0x4
.L800BA9D4:
    lui $v0, %hi(fieldLineCount)
    lh $v0, %lo(fieldLineCount)($v0)
    nop
    slt $v0, $s1, $v0
    bne $v0, $zero, .L800BA82C
     addiu $s0, $s0, 0x18
.L800BA9EC:
    lui $s3, %hi(scriptPlace)
    addiu $s3, $s3, %lo(scriptPlace)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $s2, %hi(opcode_handlers)
    addiu $s2, $s2, %lo(opcode_handlers)
    lbu $s1, 0x2($v0)
.L800BAA08:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lbu $v0, 0x2($v0)
    nop
    sltu $v1, $v1, $v0
    bne $v1, $zero, .L800BAA34
     nop
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
.L800BAA34:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    beq $v0, $zero, .L800BAA70
     nop
    lui $v0, %hi(partyGatherEntity)
    lbu $v0, %lo(partyGatherEntity)($v0)
    nop
    bne $v0, $v1, .L800BAAE4
     nop
.L800BAA70:
    ori $s0, $zero, 0x8
.L800BAA74:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s3
    lhu $v1, 0x0($v0)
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
    addu $v0, $v0, $s2
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    bne $v0, $zero, .L800BAAE4
     nop
    addiu $s0, $s0, -0x1
    bne $s0, $zero, .L800BAA74
     nop
.L800BAAE4:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $s1, $s1, -0x1
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentEntity)
    sb $v0, %lo(currentEntity)($at)
    bne $s1, $zero, .L800BAA08
     nop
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

# @routine field 800BAB2C UpdateScriptedAnims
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
    blez $v0, .L800BAEC8
     addu $t2, $zero, $zero
    lui $t0, %hi(entityModel)
    addiu $t0, $t0, %lo(entityModel)
.L800BAB50:
    lbu $a0, 0x0($t0)
    ori $v0, $zero, 0xFF
    beq $a0, $v0, .L800BAEA8
     nop
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    nop
    lh $v0, 0x2A($v1)
    nop
    bne $v0, $a0, .L800BAB8C
     nop
    lbu $v0, 0x32($v1)
    nop
    beq $v0, $zero, .L800BAEA8
     nop
.L800BAB8C:
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800BAEA8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A013C)
    addiu $at, $at, %lo(D_800A013C)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800BABC8:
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
    beq $v0, $v1, .L800BACD0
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
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    addu $a0, $a1, $a0
    sll $v0, $v0, 4
    addu $v0, $v0, $a0
    lhu $v0, 0x0($v0)
    addu $v1, $v1, $a2
    addiu $v0, $v0, -0x1
    j .L800BAEA8
     sh $v0, 0x64($v1)
.L800BACD0:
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
    lui $at, %hi(D_80074D6A)
    addiu $at, $at, %lo(D_80074D6A)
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
    j .L800BAD70
     addu $a0, $v0, $t1
.L800BAD50:
    lbu $v1, 0x0($t0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
.L800BAD70:
    lhu $v0, 0x62($a0)
    lh $v1, 0x64($a0)
    sll $v0, $v0, 16
    sra $v0, $v0, 20
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BAEA8
     nop
    j .L800BAEA8
     sh $zero, 0x62($a0)
.L800BAD94:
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
    bne $v0, $zero, .L800BAEA8
     ori $v0, $zero, 0x4
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800BADDC:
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
    j .L800BAEA8
     sh $v0, 0x62($v1)
.L800BAE10:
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
    bne $v0, $zero, .L800BAEA8
     nop
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $zero, 0x0($at)
    j .L800BAEA8
     nop
.L800BAE60:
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
    bne $v0, $zero, .L800BAEA8
     ori $v0, $zero, 0x3
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L800BAEA8:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    addiu $t2, $t2, 0x1
    slt $v0, $t2, $v0
    bne $v0, $zero, .L800BAB50
     addiu $t0, $t0, 0x1
.L800BAEC8:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @table field 800A013C D_800A013C
.section .rodata.D_800A013C, "a", @progbits
.globl D_800A013C
D_800A013C:
    .word .L800BABC8
    .word .L800BAD50
    .word .L800BAD94
    .word .L800BADDC
    .word .L800BADDC
    .word .L800BAE10
    .word .L800BAE60

# @routine field 800BAED4 RequestEntityScript
# WHAT IT DOES: Asks an entity to run one of its scripts at a given level.
# HOW: When the entity is busy with something less urgent and nothing waits at that level, its present place is put
#      aside and it goes on at the script's start. A script that is empty is not started. A walk of the entity's
#      model ends, and with it its animation. The monitor gets a line for the request and one for the answer.
# Entry: the entity, the level, where a lower one is more urgent, the script. Exit: 0 when the entity does something
#        as urgent or more, else not 0.
.section .text.RequestEntityScript, "ax", @progbits
.globl RequestEntityScript
RequestEntityScript:
    addu $v1, $a2, $zero
    addu $t5, $a0, $zero
    addu $t4, $a1, $zero
    sll $a0, $a0, 16
    sra $t0, $a0, 16
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t0
    lbu $v0, 0x0($at)
    sll $a1, $a1, 16
    sra $t1, $a1, 16
    slt $v0, $t1, $v0
    beq $v0, $zero, .L800BB0E4
     addu $t3, $v1, $zero
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    sll $t2, $t0, 3
    addu $v0, $t2, $v0
    addu $v0, $v0, $t1
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800BB0E8
     sll $a0, $v1, 16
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
    beq $v0, $zero, .L800BB0DC
     sll $a0, $t0, 4
    lui $v0, %hi(entityScriptNumber)
    addiu $v0, $v0, %lo(entityScriptNumber)
    addu $v0, $t2, $v0
    addu $v0, $v0, $t1
    sb $t3, 0x0($v0)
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
    sb $t4, 0x0($at)
    beq $v1, $v0, .L800BB0C8
     sll $v0, $t5, 16
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $a0, $v0, $v1
    lbu $v1, 0x5D($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BB094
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
.L800BB094:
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
    sll $v0, $t5, 16
.L800BB0C8:
    sra $v0, $v0, 15
    lui $at, %hi(entityWait)
    addiu $at, $at, %lo(entityWait)
    addu $at, $at, $v0
    sh $zero, 0x0($at)
.L800BB0DC:
    j .L800BB0E8
     ori $v0, $zero, 0x1
.L800BB0E4:
    addu $v0, $zero, $zero
.L800BB0E8:
    jr $ra
     nop
