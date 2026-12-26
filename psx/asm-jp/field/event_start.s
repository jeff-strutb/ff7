# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800B9888 InitFieldEvents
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
    beq $v0, $zero, .L800B98EC
     ori $v0, $zero, 0x4
    lui $at, %hi(script_error_flag)
    sb $v1, %lo(script_error_flag)($at)
    lui $at, %hi(script_run_mode)
    sb $v0, %lo(script_run_mode)($at)
.L800B98EC:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800B9908
     ori $a0, $zero, 0x4B
    jal func_80042818
     ori $a1, $zero, 0xA
.L800B9908:
    lbu $v0, 0x0($s0)
    nop
    sltiu $v0, $v0, 0x3
    beq $v0, $zero, .L800B9930
     ori $a0, $zero, 0x4B
    lbu $v0, 0x1($s0)
    nop
    sltiu $v0, $v0, 0x6
    bne $v0, $zero, .L800B9938
     nop
.L800B9930:
    jal func_80042818
     ori $a1, $zero, 0xC
.L800B9938:
    lbu $v0, 0x1($s0)
    nop
    sltiu $v0, $v0, 0x5
    beq $v0, $zero, .L800B9954
     ori $a0, $zero, 0x4B
    jal func_80042818
     ori $a1, $zero, 0xB
.L800B9954:
    jal InitFieldMessages
     nop
    jal ResetFieldEvents
     nop
    jal RunEntityStartScripts
     nop
    lui $v0, %hi(musicLocked)
    lbu $v0, %lo(musicLocked)($v0)
    nop
    bne $v0, $zero, .L800B999C
     nop
    jal ClearSoundCommand
     nop
    ori $v0, $zero, 0xF2
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
.L800B999C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800B99B0 RunFieldEvents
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
    beq $v0, $zero, .L800B99E4
     sw $ra, 0x14($sp)
    jal CloseAllFieldWindows
     nop
    jal CreateFieldPointer
     nop
    lui $at, %hi(closeWindowsPending)
    sb $zero, %lo(closeWindowsPending)($at)
.L800B99E4:
    jal RunEntityScripts
     nop
    lui $v0, %hi(openWindowCount)
    lbu $v0, %lo(openWindowCount)($v0)
    nop
    beq $v0, $zero, .L800B9A24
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
.L800B9A24:
    jal UpdateFieldPointer
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800B9A40 ResetFieldEvents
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
    lui $a0, %hi(D_80075D87)
    addiu $a0, $a0, %lo(D_80075D87)
    sh $v0, 0x10($v1)
.L800B9BE8:
    sb $zero, 0x0($a0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800B9BE8
     addiu $a0, $a0, -0x1
    addu $a3, $zero, $zero
    lui $t8, %hi(waitingScriptPlace)
    addiu $t8, $t8, %lo(waitingScriptPlace)
    lui $t7, %hi(script_request_state)
    addiu $t7, $t7, %lo(script_request_state)
    lui $t6, %hi(requestAsker)
    addiu $t6, $t6, %lo(requestAsker)
    ori $t5, $zero, 0xFF
.L800B9C18:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    blez $v0, .L800B9C98
     addu $a2, $zero, $zero
    sll $t4, $a3, 1
    lui $t3, %hi(entityScriptNumber)
    addiu $t3, $t3, %lo(entityScriptNumber)
    addu $t2, $t6, $zero
    addu $t1, $t7, $zero
    addu $t0, $t8, $zero
.L800B9C4C:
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
    bne $v0, $zero, .L800B9C4C
     addiu $t0, $t0, 0x10
.L800B9C98:
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x8
    bne $v0, $zero, .L800B9C18
     nop
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    blez $v0, .L800B9D38
     addu $a3, $zero, $zero
    ori $a1, $zero, 0x7
    ori $a0, $zero, 0xFF
    lui $v1, %hi(entityWait)
    addiu $v1, $v1, %lo(entityWait)
.L800B9CD4:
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
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    addiu $a3, $a3, 0x1
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800B9CD4
     addiu $v1, $v1, 0x2
.L800B9D38:
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x3($v0)
    nop
    blez $v0, .L800B9FD8
     addu $a3, $zero, $zero
    ori $t0, $zero, 0x10
    addu $a1, $zero, $zero
.L800B9D5C:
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
    bgez $v0, .L800B9F18
     addu $a2, $v1, $zero
    addiu $v0, $v0, 0x1FF
.L800B9F18:
    sra $v0, $v0, 9
    sh $v0, 0x6C($v1)
    lh $v1, 0x10($a0)
    nop
    sll $v0, $v1, 2
    addu $v0, $v0, $v1
    sll $v0, $v0, 4
    bgez $v0, .L800B9F40
     nop
    addiu $v0, $v0, 0x1FF
.L800B9F40:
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
    bne $v0, $zero, .L800B9D5C
     addiu $a1, $a1, 0x84
.L800B9FD8:
    addu $a3, $zero, $zero
.L800B9FDC:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    addu $v0, $v0, $a3
    addiu $a3, $a3, 0x1
    sb $zero, 0xF2($v0)
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800B9FDC
     nop
    addu $a3, $zero, $zero
.L800BA004:
    lui $v0, %hi(fieldState)
    lw $v0, %lo(fieldState)($v0)
    nop
    addu $v0, $v0, $a3
    addiu $a3, $a3, 0x1
    sb $zero, 0xB2($v0)
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800BA004
     nop
    addu $a3, $zero, $zero
    lui $v1, %hi(storedPalettes)
    addiu $v1, $v1, %lo(storedPalettes)
.L800BA034:
    ori $a2, $zero, 0xF
    addiu $v0, $v1, 0x1E
.L800BA03C:
    sh $zero, 0x0($v0)
    addiu $a2, $a2, -0x1
    bgez $a2, .L800BA03C
     addiu $v0, $v0, -0x2
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x40
    bne $v0, $zero, .L800BA034
     addiu $v1, $v1, 0x20
    addu $a3, $zero, $zero
    addu $v1, $zero, $zero
.L800BA064:
    lui $at, %hi(D_8007DE21)
    addiu $at, $at, %lo(D_8007DE21)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE20)
    addiu $at, $at, %lo(D_8007DE20)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE1F)
    addiu $at, $at, %lo(D_8007DE1F)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE1E)
    addiu $at, $at, %lo(D_8007DE1E)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE22)
    addiu $at, $at, %lo(D_8007DE22)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE23)
    addiu $at, $at, %lo(D_8007DE23)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE1C)
    addiu $at, $at, %lo(D_8007DE1C)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE1D)
    addiu $at, $at, %lo(D_8007DE1D)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(D_8007DE26)
    addiu $at, $at, %lo(D_8007DE26)
    addu $at, $at, $v1
    sb $zero, 0x0($at)
    lui $at, %hi(watch_lines)
    addiu $at, $at, %lo(watch_lines)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007DE12)
    addiu $at, $at, %lo(D_8007DE12)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007DE14)
    addiu $at, $at, %lo(D_8007DE14)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007DE16)
    addiu $at, $at, %lo(D_8007DE16)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007DE18)
    addiu $at, $at, %lo(D_8007DE18)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    lui $at, %hi(D_8007DE1A)
    addiu $at, $at, %lo(D_8007DE1A)
    addu $at, $at, $v1
    sh $zero, 0x0($at)
    addiu $a3, $a3, 0x1
    slti $v0, $a3, 0x20
    bne $v0, $zero, .L800BA064
     addiu $v1, $v1, 0x18
    lui $at, %hi(fieldLineCount)
    sh $zero, %lo(fieldLineCount)($at)
    ori $v1, $zero, 0xFF
    ori $a3, $zero, 0x8
    lui $v0, %hi(D_8009A388)
    addiu $v0, $v0, %lo(D_8009A388)
.L800BA17C:
    sb $v1, 0x0($v0)
    addiu $a3, $a3, -0x1
    bgez $a3, .L800BA17C
     addiu $v0, $v0, -0x1
    lui $a0, %hi(D_8009C8F7)
    addiu $a0, $a0, %lo(D_8009C8F7)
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

# @routine field 800BA1C0 RunEntityStartScripts
# WHAT IT DOES: Runs the start script of every entity of the field, before the field is shown.
# HOW: Reads the place of the entity's first script from the table behind the names and the music, runs its opcodes
#      until one is 0, and leaves the entity at the opcode after that. The monitor, which the
#      Japanese release does not have, gets the entity's name.
# Entry: nothing. Exit: nothing; scriptPlace holds where each entity goes on.
.section .text.RunEntityStartScripts, "ax", @progbits
.globl RunEntityStartScripts
RunEntityStartScripts:
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    addiu $sp, $sp, -0x20
    sw $ra, 0x1C($sp)
    sw $s2, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(scriptModelCount)
    sb $zero, %lo(scriptModelCount)($at)
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
    lbu $v0, 0x2($a3)
    nop
    beq $v0, $zero, .L800BA358
     nop
    lui $s1, %hi(scriptPlace)
    addiu $s1, $s1, %lo(scriptPlace)
    lui $s2, %hi(opcode_handlers)
    addiu $s2, $s2, %lo(opcode_handlers)
.L800BA20C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lhu $a1, 0x6($a3)
    lbu $v0, 0x2($a3)
    sll $a2, $v1, 1
    sll $a1, $a1, 18
    sra $a1, $a1, 16
    sll $v1, $v1, 6
    sll $v0, $v0, 3
    addu $v0, $v1, $v0
    addu $v0, $v0, $a1
    addu $v0, $v0, $a3
    lbu $a0, 0x20($v0)
    addu $a2, $a2, $s1
    sh $a0, 0x0($a2)
    lbu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $v1, $v1, $a3
    addu $v1, $v1, $a1
    lbu $v0, 0x21($v1)
    nop
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sh $a0, 0x0($a2)
    lhu $v0, 0x0($a2)
    nop
    addu $v0, $a3, $v0
    lbu $v0, 0x0($v0)
    nop
    lui $at, %hi(currentOpcode)
    sb $v0, %lo(currentOpcode)($at)
    beq $v0, $zero, .L800BA304
     nop
    lui $s0, %hi(scriptPlace)
    addiu $s0, $s0, %lo(scriptPlace)
.L800BA2A0:
    lui $v0, %hi(currentOpcode)
    lbu $v0, %lo(currentOpcode)($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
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
    bne $v0, $zero, .L800BA2A0
     nop
.L800BA304:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $a0, $v1, 1
    addu $a0, $a0, $s1
    lhu $v0, 0x0($a0)
    addiu $v1, $v1, 0x1
    lui $at, %hi(currentEntity)
    sb $v1, %lo(currentEntity)($at)
    addiu $v0, $v0, 0x1
    sh $v0, 0x0($a0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lbu $v1, 0x2($a3)
    nop
    sltu $v0, $v0, $v1
    bne $v0, $zero, .L800BA20C
     nop
    lui $at, %hi(currentEntity)
    sb $zero, %lo(currentEntity)($at)
.L800BA358:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800BA374 RemoveUnusedModels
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
.L800BA384:
    sra $v0, $v0, 16
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BA410
     nop
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    beq $v0, $a1, .L800BA410
     nop
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    beq $a0, $a1, .L800BA414
     addiu $v0, $a2, 0x1
    lui $v0, %hi(model_list)
    lw $v0, %lo(model_list)($v0)
    nop
    lhu $v0, 0x2($v0)
    nop
    slt $v0, $a0, $v0
    beq $v0, $zero, .L800BA414
     addiu $v0, $a2, 0x1
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    sb $a3, 0x5($v0)
.L800BA410:
    addiu $v0, $a2, 0x1
.L800BA414:
    addu $a2, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800BA384
     sll $v0, $a2, 16
    lui $v0, %hi(model_list)
    lw $v0, %lo(model_list)($v0)
    nop
    lhu $v0, 0x2($v0)
    nop
    beq $v0, $zero, .L800BA560
     addu $a2, $zero, $zero
    ori $t1, $zero, 0xFF
    ori $t0, $zero, 0x1
    sll $v0, $a2, 16
.L800BA454:
    sra $a0, $v0, 16
    lui $v1, %hi(model_entries)
    lw $v1, %lo(model_entries)($v1)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    lbu $v1, 0x5($v0)
    nop
    bne $v1, $zero, .L800BA53C
     addiu $v0, $a2, 0x1
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    lbu $v0, 0x2($v0)
    nop
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800BA538
     addu $a1, $zero, $zero
    addu $a3, $a0, $zero
    sll $v0, $a1, 16
.L800BA4A0:
    sra $v0, $v0, 16
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $v0
    lbu $a0, 0x0($at)
    nop
    bne $a0, $a3, .L800BA510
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
.L800BA510:
    addiu $v0, $a1, 0x1
    addu $a1, $v0, $zero
    lui $v1, %hi(fieldScript)
    lw $v1, %lo(fieldScript)($v1)
    sll $v0, $v0, 16
    lbu $v1, 0x2($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BA4A0
     sll $v0, $a1, 16
.L800BA538:
    addiu $v0, $a2, 0x1
.L800BA53C:
    addu $a2, $v0, $zero
    lui $v1, %hi(model_list)
    lw $v1, %lo(model_list)($v1)
    sll $v0, $v0, 16
    lhu $v1, 0x2($v1)
    sra $v0, $v0, 16
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800BA454
     sll $v0, $a2, 16
.L800BA560:
    jr $ra
     nop
