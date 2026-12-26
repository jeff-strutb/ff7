# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BA534 InitFieldEvents
# WHAT IT DOES: Gets the scripts of a new field ready to run.
# HOW: Keeps the three pointers the scripts work with, makes sure the script is of version 2.5, resets the windows and
#      all that belongs to the entities, and runs the start script of each entity. Unless the music is locked, the
#      record of the sound command is cleared and command 242 goes to the sound driver. Button 0x100 on the second
#      pad stops the scripts for the monitor.
# Entry: the field's state, its models, its script. Exit: nothing. A wrong version ends in SystemError.
.section .text.InitFieldEvents, "ax", @progbits
.globl InitFieldEvents
InitFieldEvents:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a2, $zero
    sw $ra, 0x14($sp)
    lh $v0, 0x6A($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(fieldState)
    sw $a0, %lo(fieldState)($at)
    lui $at, %hi(scriptModels)
    sw $a1, %lo(scriptModels)($at)
    lui $at, %hi(fieldScript)
    sw $s0, %lo(fieldScript)($at)
    lui $at, %hi(script_error_flag)
    sb $zero, %lo(script_error_flag)($at)
    lui $at, %hi(closeWindowsPending)
    sb $v1, %lo(closeWindowsPending)($at)
    lui $at, %hi(script_monitor_forced)
    sb $zero, %lo(script_monitor_forced)($at)
    andi $v0, $v0, 0x100
    beq $v0, $zero, .L800BA598
     ori $v0, $zero, 0x4
    lui $at, %hi(script_error_flag)
    sb $v1, %lo(script_error_flag)($at)
    lui $at, %hi(script_run_mode)
    sb $v0, %lo(script_run_mode)($at)
.L800BA598:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800BA5B4
     ori $a0, $zero, 0x4B
    jal func_800429E0
     ori $a1, $zero, 0xA
.L800BA5B4:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800BA5DC
     ori $a0, $zero, 0x4B
    lbu $v0, 0x1($s0)
    nop
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800BA5E4
     nop
.L800BA5DC:
    jal func_800429E0
     ori $a1, $zero, 0xC
.L800BA5E4:
    lbu $v0, 0x1($s0)
    nop
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800BA600
     ori $a0, $zero, 0x4B
    jal func_800429E0
     ori $a1, $zero, 0xB
.L800BA600:
    jal InitFieldMessages
     nop
    jal ResetFieldEvents
     nop
    jal RunEntityStartScripts
     nop
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    nop
    bne $v0, $zero, .L800BA648
     nop
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0xF2
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800BA648:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BA65C RunFieldEvents
# WHAT IT DOES: Runs the scripts of all entities for one picture and draws the windows and the pointing hand.
# HOW: In the first picture of a field it closes all windows, gets the pointing hand ready and checks the script's
#      version once more. The scripts stand still while the monitor has stopped them, or while it waits for the next
#      step. In the Japanese release there is no monitor: the version is not checked again and the scripts always run.
# Entry: the ordering table. Exit: nothing.
.section .text.RunFieldEvents, "ax", @progbits
.globl RunFieldEvents
RunFieldEvents:
    lui $v0, %hi(closeWindowsPending)
    lbu $v0, %lo(closeWindowsPending)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    beq $v0, $zero, .L800BA738
     sw $ra, 0x14($sp)
    jal CloseAllFieldWindows
     nop
    jal CreateFieldPointer
     nop
    jal DebugWindowsInit
     nop
    jal DebugWindowsLayout
     nop
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $at, %hi(script_error_flag)
    sb $zero, %lo(script_error_flag)($at)
    lui $at, %hi(script_monitor_forced)
    sb $zero, %lo(script_monitor_forced)($at)
    lui $at, %hi(closeWindowsPending)
    sb $zero, %lo(closeWindowsPending)($at)
    lbu $v0, 0x1($v0)
    nop
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800BA6D4
     ori $a0, $zero, 0x4B
    jal func_800429E0
     ori $a1, $zero, 0xB
.L800BA6D4:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x0($v0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800BA6FC
     ori $a0, $zero, 0x4B
    jal func_800429E0
     ori $a1, $zero, 0xA
.L800BA6FC:
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    nop
    lbu $v0, 0x0($v1)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800BA730
     ori $a0, $zero, 0x4B
    lbu $v0, 0x1($v1)
    nop
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800BA738
     nop
.L800BA730:
    jal func_800429E0
     ori $a1, $zero, 0xC
.L800BA738:
    lui $v1, %hi(script_run_mode)
    lbu $v1, %lo(script_run_mode)($v1)
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800BA770
     ori $v0, $zero, 0x5
    bne $v1, $v0, .L800BA768
     nop
    lui $v0, %hi(script_step_wanted)
    lbu $v0, %lo(script_step_wanted)($v0)
    nop
    beq $v0, $zero, .L800BA770
     nop
.L800BA768:
    jal RunEntityScripts
     nop
.L800BA770:
    lui $v0, %hi(openWindowCount)
    lbu $v0, %lo(openWindowCount)($v0)
    nop
    beq $v0, $zero, .L800BA7A8
     ori $a1, $zero, 0x4
    lui $a0, %hi(fieldWindows)
    addiu $a0, $a0, %lo(fieldWindows)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    lbu $a3, 0x0($v0)
    addu $a2, $s0, $zero
    jal DrawFieldWindows
     xori $a3, $a3, 0x1
.L800BA7A8:
    jal UpdateFieldPointer
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BA7C4 ResetFieldEvents
# WHAT IT DOES: Resets all that the scripts of a field change.
# HOW: The field's state, the 256 variables that last as long as the field, the scripts that wait for each entity, the
#      entities, the models, the locks of the ground, the background's groups, the kept colours and the lines. A
#      model's speed and the two radii about it follow from the script's scale.
# Entry: nothing. Exit: nothing.
.section .text.ResetFieldEvents, "ax", @progbits
.globl ResetFieldEvents
ResetFieldEvents:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x1($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sh $zero, 0x2($v1)
    sh $zero, 0x26($v1)
    lbu $a1, 0x3($v0)
    sb $zero, 0x32($v1)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    ori $v0, $zero, 0x1
    sh $v0, 0x2E($v1)
    ori $v0, $zero, 0x2
    sh $zero, 0x2A($v1)
    sh $zero, 0x2C($v1)
    sh $v0, 0x30($v1)
    lui $at, %hi(scriptLocksPlayer)
    sb $zero, %lo(scriptLocksPlayer)($at)
    sh $a1, 0x28($v1)
    sb $zero, 0x33($a0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x34($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x35($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x3B($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x36($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x37($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x3D($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sw $zero, 0x48($v0)
    sw $zero, 0x44($v0)
    sh $zero, 0x40($v0)
    sh $zero, 0x3E($v0)
    sb $zero, 0x3C($v1)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x12($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x13($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x14($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x8A($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sh $zero, 0x18($v0)
    sh $zero, 0x1A($v0)
    sb $zero, 0x98($v1)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x8B($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    sb $zero, 0x99($v0)
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    addiu $sp, $sp, -0x18
    sb $zero, 0x3A($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    ori $a3, $zero, 0xFF
    sh $zero, 0x8E($v0)
    sh $zero, 0x9C($v0)
    sh $zero, 0x94($v0)
    sh $zero, 0xA2($v0)
    sh $zero, 0x96($v0)
    sh $zero, 0xA4($v0)
    sb $zero, 0x1D($v1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    lhu $v0, 0x8($v0)
    lui $a0, %hi(D_80075F23)
    addiu $a0, $a0, %lo(D_80075F23)
    sh $v0, 0x10($v1)
.L800BA96C:
    sb $zero, 0x0($a0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800BA96C
     addiu $a0, $a0, -0x1
    addu $a3, $zero, $zero
    lui $t8, %hi(waitingScriptPlace)
    addiu $t8, $t8, %lo(waitingScriptPlace)
    lui $t7, %hi(script_request_state)
    addiu $t7, $t7, %lo(script_request_state)
    lui $t6, %hi(requestAsker)
    addiu $t6, $t6, %lo(requestAsker)
    ori $t5, $zero, 0xFF
.L800BA99C:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    blez $v0, .L800BAA1C
     addu $a2, $zero, $zero
    sll $t4, $a3, 1
    lui $t3, %hi(entityScriptNumber)
    addiu $t3, $t3, %lo(entityScriptNumber)
    addu $t2, $t6, $zero
    addu $t1, $t7, $zero
    addu $t0, $t8, $zero
.L800BA9D0:
    addu $a1, $t3, $a3
    addiu $t3, $t3, 0x8
    addu $a0, $t2, $a3
    addiu $t2, $t2, 0x8
    addu $v1, $t1, $a3
    addiu $t1, $t1, 0x8
    addu $v0, $t4, $t0
    sh $zero, 0x0($v0)
    sb $zero, 0x0($v1)
    sb $t5, 0x0($a0)
    sb $zero, 0x0($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    addiu $a2, $a2, 0x1
    slt $v0, $a2, $v0
    bne $v0, $zero, .L800BA9D0
     addiu $t0, $t0, 0x10
.L800BAA1C:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800BA99C
     nop
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    blez $v0, .L800BAACC
     addu $a3, $zero, $zero
    ori $a1, $zero, 0x7
    ori $a0, $zero, 0xFF
    lui $v1, %hi(entityWait)
    addiu $v1, $v1, %lo(entityWait)
.L800BAA58:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a3
    sb $a1, 0x0($at)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $a3
    sb $a0, 0x0($at)
    sh $zero, 0x0($v1)
    lui $at, %hi(partyGatherStep)
    addiu $at, $at, %lo(partyGatherStep)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $at, %hi(entityLine)
    addiu $at, $at, %lo(entityLine)
    addu $at, $at, $a3
    sb $a0, 0x0($at)
    lui $at, %hi(script_traced_entities)
    addiu $at, $at, %lo(script_traced_entities)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800BAA58
     addiu $v1, $v1, 0x2
.L800BAACC:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x3($v0)
    nop
    blez $v0, .L800BAD6C
     addu $a3, $zero, $zero
    ori $t0, $zero, 0x10
    addu $a1, $zero, $zero
.L800BAAF0:
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x36($v0)
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sh $zero, 0x66($v0)
    sw $zero, 0xC($v0)
    sw $zero, 0x10($v0)
    sw $zero, 0x14($v0)
    sh $zero, 0x72($v0)
    sh $zero, 0x74($v0)
    addu $v1, $a1, $v1
    sb $zero, 0x38($v1)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x3B($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x39($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x3A($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x56($v0)
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sh $zero, 0x3C($v0)
    sh $zero, 0x3E($v0)
    sh $zero, 0x40($v0)
    sh $zero, 0x46($v0)
    sh $zero, 0x4C($v0)
    sh $zero, 0x42($v0)
    sh $zero, 0x48($v0)
    sh $zero, 0x4E($v0)
    sh $zero, 0x44($v0)
    sh $zero, 0x4A($v0)
    sh $zero, 0x50($v0)
    sh $zero, 0x52($v0)
    sh $zero, 0x54($v0)
    addu $v1, $a1, $v1
    sb $zero, 0x5E($v1)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sh $t0, 0x60($v0)
    sb $zero, 0x5C($v0)
    lui $v1, %hi(fieldState)
    lw $v1, %lo(fieldState)($v1)
    sw $zero, 0x78($v0)
    sw $zero, 0x7C($v0)
    sw $zero, 0x80($v0)
    sh $zero, 0x62($v0)
    sh $zero, 0x64($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    lh $a0, 0x10($v1)
    addu $v0, $a1, $v0
    sb $zero, 0x5D($v0)
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $a0, $a0, 1
    addu $v1, $a1, $v1
    sh $a0, 0x70($v0)
    sb $zero, 0x5A($v1)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sh $zero, 0x68($v1)
    sh $zero, 0x6A($v1)
    addu $v0, $a1, $v0
    sb $zero, 0x58($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x59($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x5B($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $a1, $v0
    sb $zero, 0x37($v0)
    lui $a0, %hi(fieldState)
    lw $a0, %lo(fieldState)($a0)
    nop
    lh $v1, 0x10($a0)
    nop
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 1
    addu $v1, $a1, $v1
    bgez $v0, .L800BACAC
     addu $a2, $v1, $zero
    addiu $v0, $v0, 0x1FF
.L800BACAC:
    sra $v0, $v0, 9
    sh $v0, 0x6C($v1)
    lh $v1, 0x10($a0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    bgez $v0, .L800BACD4
     nop
    addiu $v0, $v0, 0x1FF
.L800BACD4:
    sra $v0, $v0, 9
    sh $v0, 0x6E($a2)
    lui $at, %hi(modelIdleAnim)
    addiu $at, $at, %lo(modelIdleAnim)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $at, %hi(modelAnimState)
    addiu $at, $at, %lo(modelAnimState)
    addu $at, $at, $a3
    sb $zero, 0x0($at)
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $a3, 1
    lui $at, %hi(modelAnimSpeed)
    addiu $at, $at, %lo(modelAnimSpeed)
    addu $at, $at, $v0
    sh $t0, 0x0($at)
    lui $at, %hi(idleAnimSpeed)
    addiu $at, $at, %lo(idleAnimSpeed)
    addu $at, $at, $v0
    sh $t0, 0x0($at)
    addu $v1, $a1, $v1
    sb $zero, 0x8($v1)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sh $zero, 0x0($v1)
    sh $zero, 0x2($v1)
    sw $zero, 0x4($v1)
    addu $v0, $a1, $v0
    sb $zero, 0x9($v0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $a3, $a3, 0x1
    lbu $v0, 0x3($v0)
    nop
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800BAAF0
     addiu $a1, $a1, 0x84
.L800BAD6C:
    addu $a3, $zero, $zero
.L800BAD70:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    addu $v0, $v0, $a3
    addiu $a3, $a3, 0x1
    sb $zero, 0xF2($v0)
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800BAD70
     nop
    addu $a3, $zero, $zero
.L800BAD98:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    addu $v0, $v0, $a3
    addiu $a3, $a3, 0x1
    sb $zero, 0xB2($v0)
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800BAD98
     nop
    addu $a3, $zero, $zero
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
.L800BADC8:
    ori $a2, $zero, 0xF
    addiu $v0, $v1, 0x1E
.L800BADD0:
    sh $zero, 0x0($v0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L800BADD0
     addiu $v0, $v0, -0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800BADC8
     addiu $v1, $v1, 0x20
    addu $a3, $zero, $zero
    addu $v1, $zero, $zero
.L800BADF8:
    lui $at, %hi(D_8007E7BD)
    addiu $at, $at, %lo(D_8007E7BD)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7BC)
    addiu $at, $at, %lo(D_8007E7BC)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7BB)
    addiu $at, $at, %lo(D_8007E7BB)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7BA)
    addiu $at, $at, %lo(D_8007E7BA)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7BE)
    addiu $at, $at, %lo(D_8007E7BE)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7BF)
    addiu $at, $at, %lo(D_8007E7BF)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7B8)
    addiu $at, $at, %lo(D_8007E7B8)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7B9)
    addiu $at, $at, %lo(D_8007E7B9)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007E7C2)
    addiu $at, $at, %lo(D_8007E7C2)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(watch_lines)
    addiu $at, $at, %lo(watch_lines)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007E7AE)
    addiu $at, $at, %lo(D_8007E7AE)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007E7B0)
    addiu $at, $at, %lo(D_8007E7B0)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007E7B2)
    addiu $at, $at, %lo(D_8007E7B2)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007E7B4)
    addiu $at, $at, %lo(D_8007E7B4)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007E7B6)
    addiu $at, $at, %lo(D_8007E7B6)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x20
    bne $v0, $zero, .L800BADF8
     addiu $v1, $v1, 0x18
    lui $at, %hi(fieldLineCount)
    sh $zero, %lo(fieldLineCount)($at)
    ori $v1, $zero, 0xFF
    ori $a3, $zero, 0x8
    lui $v0, %hi(D_8009AD38)
    addiu $v0, $v0, %lo(D_8009AD38)
.L800BAF10:
    sb $v1, 0x0($v0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800BAF10
     addiu $v0, $v0, -0x1
    lui $a0, %hi(D_8009D2A7)
    addiu $a0, $a0, %lo(D_8009D2A7)
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0xFF
    lui $at, %hi(partyGatherEntity)
    sb $v0, %lo(partyGatherEntity)($at)
    lui $at, %hi(pointerHidden)
    sb $zero, %lo(pointerHidden)($at)
    ori $v1, $v1, 0x3
    sb $v1, 0x0($a0)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BAF54 RunEntityStartScripts
# WHAT IT DOES: Runs the start script of every entity of the field, before the field is shown.
# HOW: Reads the place of the entity's first script from the table behind the names and the music, runs its opcodes
#      until one is 0, and leaves the entity at the opcode after that. The monitor, which the
#      Japanese release does not have, gets the entity's name.
# Entry: nothing. Exit: nothing; scriptPlace holds where each entity goes on.
.section .text.RunEntityStartScripts, "ax", @progbits
.globl RunEntityStartScripts
RunEntityStartScripts:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $sp, $sp, -0x28
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(scriptModelCount)
    sb $zero, %lo(scriptModelCount)($at)
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
    lbu $v0, 0x2($v0)
    nop
    beq $v0, $zero, .L800BB194
     nop
    lui $s1, %hi(script_trace_line)
    addiu $s1, $s1, %lo(script_trace_line)
    lui $s2, %hi(scriptPlace)
    addiu $s2, $s2, %lo(scriptPlace)
    lui $s3, %hi(opcode_handlers)
    addiu $s3, $s3, %lo(opcode_handlers)
.L800BAFAC:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800BB03C
     nop
    lui $a1, %hi(actor_title)
    addiu $a1, $a1, %lo(actor_title)
    jal TextCopyLine
     addu $a0, $s1, $zero
    addu $a0, $s1, $zero
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    sll $a1, $a1, 3
    addiu $a1, $a1, 0x20
    jal TextAppend
     addu $a1, $a1, $v0
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800BB01C
     ori $a0, $zero, 0x4
    addu $a1, $zero, $zero
    jal DebugWindowSetLine
     addu $a2, $s1, $zero
.L800BB01C:
    lui $v0, %hi(script_trace_choice)
    lbu $v0, %lo(script_trace_choice)($v0)
    nop
    andi $v0, $v0, 0x2
    beq $v0, $zero, .L800BB03C
     nop
    jal ScriptTracePrint
     addu $a0, $s1, $zero
.L800BB03C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a0, %hi(fieldScript)
    lw $a0, %lo(fieldScript)($a0)
    sll $a3, $v1, 1
    sll $v1, $v1, 6
    lhu $a2, 0x6($a0)
    lbu $v0, 0x2($a0)
    sll $a2, $a2, 18
    sra $a2, $a2, 16
    sll $v0, $v0, 3
    addu $v0, $v1, $v0
    addu $v0, $v0, $a2
    addu $v0, $v0, $a0
    lbu $a1, 0x20($v0)
    addu $a3, $a3, $s2
    sh $a1, 0x0($a3)
    lbu $v0, 0x2($a0)
    nop
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $v1, $v1, $a0
    addu $v1, $v1, $a2
    lbu $v0, 0x21($v1)
    nop
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    sh $a1, 0x0($a3)
    lhu $v0, 0x0($a3)
    nop
    addu $a0, $a0, $v0
    lbu $v0, 0x0($a0)
    nop
    lui $at, %hi(currentOpcode)
    sb $v0, %lo(currentOpcode)($at)
    beq $v0, $zero, .L800BB13C
     nop
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
.L800BB0D8:
    lui $v0, %hi(currentOpcode)
    lbu $v0, %lo(currentOpcode)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s3
    lw $v0, 0x0($v0)
    nop
    jalr $v0
     nop
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $v0, $v0, 1
    addu $v0, $v0, $s0
    lhu $v1, 0x0($v0)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(currentOpcode)
    sb $v0, %lo(currentOpcode)($at)
    bne $v0, $zero, .L800BB0D8
     nop
.L800BB13C:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    sll $a0, $v0, 1
    addu $a0, $a0, $s2
    lhu $v1, 0x0($a0)
    addiu $v0, $v0, 0x1
    lui $at, %hi(currentEntity)
    sb $v0, %lo(currentEntity)($at)
    addiu $v1, $v1, 0x1
    sh $v1, 0x0($a0)
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lbu $v1, 0x2($v1)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800BAFAC
     nop
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
.L800BB194:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine field 800BB1B4 RemoveUnusedModels
# WHAT IT DOES: Leaves only those main characters on the field that are in the party.
# HOW: Marks the models of the party's three members as in use. Then every entity whose model is not in use loses it;
#      the model is hidden, and can be walked through and not spoken to.
# Entry: nothing. Exit: nothing.
.section .text.RemoveUnusedModels, "ax", @progbits
.globl RemoveUnusedModels
RemoveUnusedModels:
    addu $a2, $zero, $zero
    ori $a1, $zero, 0xFF
    ori $a3, $zero, 0x1
    sll $v0, $a2, 16
.L800BB1C4:
    sra $v0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BB250
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BB250
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    beq $a0, $a1, .L800BB254
     addiu $v0, $a2, 0x1
    lui $v0, %hi(model_list)
    lw $v0, %lo(model_list)($v0)
    nop
    lhu $v0, 0x2($v0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800BB254
     addiu $v0, $a2, 0x1
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    sb $a3, 0x5($v0)
.L800BB250:
    addiu $v0, $a2, 0x1
.L800BB254:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800BB1C4
     sll $v0, $a2, 16
    lui $v0, %hi(model_list)
    lw $v0, %lo(model_list)($v0)
    nop
    lhu $v0, 0x2($v0)
    nop
    beq $v0, $zero, .L800BB3A0
     addu $a2, $zero, $zero
    ori $t1, $zero, 0xFF
    ori $t0, $zero, 0x1
    sll $v0, $a2, 16
.L800BB294:
    sra $a0, $v0, 16
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $v1, 0x5($v0)
    nop
    bne $v1, $zero, .L800BB37C
     addiu $v0, $a2, 0x1
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800BB378
     addu $a1, $zero, $zero
    addu $a3, $a0, $zero
    sll $v0, $a1, 16
.L800BB2E0:
    sra $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    bne $a0, $a3, .L800BB350
     sll $v1, $a0, 5
    addu $v1, $v1, $a0
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    sb $t1, 0x0($at)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    sll $v1, $v1, 2
    addu $v0, $v1, $v0
    sb $zero, 0x5C($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v0, $v1, $v0
    sb $t0, 0x59($v0)
    lui $v0, %hi(scriptModels)
    lw $v0, %lo(scriptModels)($v0)
    nop
    addu $v1, $v1, $v0
    sb $t0, 0x5B($v1)
.L800BB350:
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 16
    lbu $v1, 0x2($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BB2E0
     sll $v0, $a1, 16
.L800BB378:
    addiu $v0, $a2, 0x1
.L800BB37C:
    addu $a2, $v0, $zero
    lui $v1, %hi(model_list)
    lw $v1, %lo(model_list)($v1)
    sll $v0, $v0, 16
    lhu $v1, 0x2($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BB294
     sll $v0, $a2, 16
.L800BB3A0:
    jr $ra
     nop
