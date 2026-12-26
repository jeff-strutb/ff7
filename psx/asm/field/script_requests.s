# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800C2F7C RequestScriptOpcode
# WHAT IT DOES: Opcode 01, req: asks an entity for a script and goes on whatever comes of it.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptOpcode, "ax", @progbits
.globl RequestScriptOpcode
RequestScriptOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C2FA4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0790)
    addiu $a0, $a0, %lo(D_800A0790)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C2FA4:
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
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C2FFC RequestScriptWaitStartOpcode
# WHAT IT DOES: Opcode 02, reqsw: asks an entity for a script and waits until it is taken.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptWaitStartOpcode, "ax", @progbits
.globl RequestScriptWaitStartOpcode
RequestScriptWaitStartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3024
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0794)
    addiu $a0, $a0, %lo(D_800A0794)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C3024:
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
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C307C RequestScriptWaitEndOpcode
# WHAT IT DOES: Opcode 03, reqew: asks an entity for a script and waits until it has ended.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptWaitEndOpcode, "ax", @progbits
.globl RequestScriptWaitEndOpcode
RequestScriptWaitEndOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C30A4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A079C)
    addiu $a0, $a0, %lo(D_800A079C)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C30A4:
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
    ori $a0, $zero, 0x3
    addu $v0, $v0, $v1
    lbu $a1, 0x1($v0)
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C30FC RequestPartyScriptOpcode
# WHAT IT DOES: Opcode 04, preq: asks a member of the party for a script and goes on whatever comes of it.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptOpcode, "ax", @progbits
.globl RequestPartyScriptOpcode
RequestPartyScriptOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3124
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A07A4)
    addiu $a0, $a0, %lo(D_800A07A4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C3124:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a1, $v0, .L800C3180
     nop
    j .L800C3190
     ori $a1, $zero, 0xFF
.L800C3180:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800C3190:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x1
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C31E4 RequestPartyScriptWaitStartOpcode
# WHAT IT DOES: Opcode 05, prqsw: asks a member of the party for a script and waits until it is taken.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptWaitStartOpcode, "ax", @progbits
.globl RequestPartyScriptWaitStartOpcode
RequestPartyScriptWaitStartOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C320C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A07AC)
    addiu $a0, $a0, %lo(D_800A07AC)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C320C:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a1, $v0, .L800C3268
     nop
    j .L800C3278
     ori $a1, $zero, 0xFF
.L800C3268:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800C3278:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x2
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C32CC RequestPartyScriptWaitEndOpcode
# WHAT IT DOES: Opcode 06, prqew: asks a member of the party for a script and waits until it has ended.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptWaitEndOpcode, "ax", @progbits
.globl RequestPartyScriptWaitEndOpcode
RequestPartyScriptWaitEndOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C32F4
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A07B4)
    addiu $a0, $a0, %lo(D_800A07B4)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x2
.L800C32F4:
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
    lbu $v0, 0x1($v0)
    nop
    lui $at, %hi(fieldParty)
    addiu $at, $at, %lo(fieldParty)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    ori $v0, $zero, 0xFF
    bne $a1, $v0, .L800C3350
     nop
    j .L800C3360
     ori $a1, $zero, 0xFF
.L800C3350:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800C3360:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    ori $a0, $zero, 0x3
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800C33B4 HandleScriptRequest
# WHAT IT DOES: Asks another entity to run a script, in one of the three ways the scripts have.
# HOW: At the level the entity runs now the request is refused. At a less urgent one the script is put down as
#      waiting there. At a more urgent one it starts at once: the present place is kept, a walk or a jump that a script
#      began ends, and so does a wait. For the third way the request notes who asks, and the script's end marks it.
# Entry: the way, the entity or 255 for none, the level, the script.
# Exit: goes on, 3 bytes further, or the turn is over and the opcode comes again.
.section .text.HandleScriptRequest, "ax", @progbits
.globl HandleScriptRequest
HandleScriptRequest:
    addiu $sp, $sp, -0x38
    sw $s3, 0x1C($sp)
    addu $s3, $a0, $zero
    sw $s5, 0x24($sp)
    addu $s5, $s3, $zero
    sw $s6, 0x28($sp)
    addu $s6, $a1, $zero
    sw $s4, 0x20($sp)
    addu $s4, $a2, $zero
    sw $s2, 0x18($sp)
    addu $s2, $a3, $zero
    sw $s1, 0x14($sp)
    andi $s1, $s6, 0xFF
    ori $v0, $zero, 0xFF
    sw $ra, 0x30($sp)
    sw $s7, 0x2C($sp)
    bne $s1, $v0, .L800C342C
     sw $s0, 0x10($sp)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3784
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A07BC)
    addiu $a0, $a0, %lo(D_800A07BC)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
    j .L800C3784
     nop
.L800C342C:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C349C
     sll $v0, $s3, 16
    lui $s0, %hi(script_trace_text)
    addiu $s0, $s0, %lo(script_trace_text)
    lui $a1, %hi(D_800A07C8)
    addiu $a1, $a1, %lo(D_800A07C8)
    jal TextCopyLine
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    sll $a1, $s1, 3
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    addiu $a1, $a1, 0x20
    jal TextAppend
     addu $a1, $a1, $v0
    lui $a1, %hi(D_800A02B8)
    addiu $a1, $a1, %lo(D_800A02B8)
    jal TextAppend
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    andi $a1, $s2, 0xFF
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    sll $v0, $s3, 16
.L800C349C:
    sra $v1, $v0, 16
    blez $v1, .L800C3590
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C3594
     andi $s0, $s6, 0xFF
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800C3594
     sll $a1, $s1, 3
    lui $v0, %hi(requestAsker)
    addiu $v0, $v0, %lo(requestAsker)
    addu $v0, $a1, $v0
    andi $a0, $s4, 0xFF
    addu $s1, $v0, $a0
    lbu $v1, 0x0($s1)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800C3594
     nop
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    addu $v0, $a1, $v0
    addu $s0, $v0, $a0
    lbu $v1, 0x0($s0)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C3518
     ori $v0, $zero, 0x2
    beq $v1, $v0, .L800C3540
     nop
    j .L800C3594
     andi $s0, $s6, 0xFF
.L800C3518:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C39F0
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800A07CC)
    addiu $a0, $a0, %lo(D_800A07CC)
    j .L800C39E4
     addu $a1, $zero, $zero
.L800C3540:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3568
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A07D8)
    addiu $a0, $a0, %lo(D_800A07D8)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C3568:
    ori $v0, $zero, 0xFF
    sb $zero, 0x0($s0)
    sb $v0, 0x0($s1)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    j .L800C3988
     addu $a0, $a0, $v0
.L800C3590:
    andi $s0, $s6, 0xFF
.L800C3594:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    andi $s1, $s4, 0xFF
    bne $v0, $s1, .L800C35FC
     sltu $v0, $v0, $s1
    sll $v0, $s5, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C3650
     nop
    blez $v1, .L800C39EC
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L800C39F0
     ori $v0, $zero, 0x1
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C39F0
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800A07EC)
    addiu $a0, $a0, %lo(D_800A07EC)
    j .L800C39E4
     addu $a1, $zero, $zero
.L800C35FC:
    beq $v0, $zero, .L800C37EC
     sll $v0, $s0, 4
    lui $v1, %hi(waitingScriptPlace)
    addiu $v1, $v1, %lo(waitingScriptPlace)
    addu $v0, $v0, $v1
    sll $v1, $s1, 1
    addu $t0, $v1, $v0
    lhu $v0, 0x0($t0)
    nop
    beq $v0, $zero, .L800C36C8
     sll $v0, $s5, 16
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800C3650
     nop
    blez $v1, .L800C39EC
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L800C39F0
     ori $v0, $zero, 0x1
    j .L800C36A0
     nop
.L800C3650:
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a0, %hi(script_trace)
    lbu $a0, %lo(script_trace)($a0)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $v0, 0x0($v1)
    andi $a0, $a0, 0x3
    addiu $v0, $v0, 0x3
    beq $a0, $zero, .L800C3698
     sh $v0, 0x0($v1)
    lui $a0, %hi(D_800A07E4)
    addiu $a0, $a0, %lo(D_800A07E4)
    addu $a1, $zero, $zero
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C3698:
    j .L800C39F0
     addu $v0, $zero, $zero
.L800C36A0:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C39F0
     ori $v0, $zero, 0x1
    lui $a0, %hi(D_800A07EC)
    addiu $a0, $a0, %lo(D_800A07EC)
    j .L800C39E4
     addu $a1, $zero, $zero
.L800C36C8:
    andi $v1, $s2, 0xFF
    sll $v1, $v1, 1
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $a0, $s0, 6
    lhu $a2, 0x6($a3)
    lbu $v0, 0x2($a3)
    sll $a2, $a2, 18
    sra $a2, $a2, 16
    sll $v0, $v0, 3
    addu $v0, $a0, $v0
    addu $v0, $v1, $v0
    addu $v0, $v0, $a2
    addu $v0, $v0, $a3
    lbu $a1, 0x20($v0)
    nop
    sh $a1, 0x0($t0)
    lbu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    addu $a0, $a0, $a3
    addu $v1, $v1, $a0
    addu $v1, $v1, $a2
    lbu $v0, 0x21($v1)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800C375C
     sh $a1, 0x0($t0)
    lui $a0, %hi(D_800A07F8)
    addiu $a0, $a0, %lo(D_800A07F8)
    addu $a1, $zero, $zero
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C375C:
    sll $v0, $s5, 16
    sra $v1, $v0, 16
    blez $v1, .L800C39EC
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C3784
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800C37B0
     ori $v0, $zero, 0x1
    j .L800C39F0
     nop
.L800C3784:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    j .L800C39F0
     sh $a0, 0x0($v1)
.L800C37B0:
    lui $v1, %hi(requestAsker)
    addiu $v1, $v1, %lo(requestAsker)
    sll $a0, $s0, 3
    addu $v1, $a0, $v1
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addu $v1, $v1, $s1
    sb $a1, 0x0($v1)
    lui $v1, %hi(script_request_state)
    addiu $v1, $v1, %lo(script_request_state)
    addu $a0, $a0, $v1
    addu $a0, $a0, $s1
    ori $v1, $zero, 0x1
    j .L800C39F0
     sb $v1, 0x0($a0)
.L800C37EC:
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    sll $s3, $s0, 3
    addu $v0, $s3, $v0
    addu $s6, $v0, $s1
    lbu $v0, 0x0($s6)
    nop
    bne $v0, $zero, .L800C39C4
     sll $v1, $s0, 4
    lui $v0, %hi(entityScriptNumber)
    addiu $v0, $v0, %lo(entityScriptNumber)
    addu $v0, $s3, $v0
    addu $v0, $v0, $s1
    lui $a0, %hi(waitingScriptPlace)
    addiu $a0, $a0, %lo(waitingScriptPlace)
    addu $v1, $v1, $a0
    lui $s7, %hi(scriptPlace)
    addiu $s7, $s7, %lo(scriptPlace)
    sll $t1, $s0, 1
    addu $t0, $t1, $s7
    sb $s2, 0x0($v0)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $s0
    lbu $v0, 0x0($at)
    lhu $a0, 0x0($t0)
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    andi $v1, $s2, 0xFF
    sll $v1, $v1, 1
    sh $a0, 0x0($v0)
    sll $a0, $s0, 6
    lhu $a2, 0x6($a3)
    lbu $v0, 0x2($a3)
    sll $a2, $a2, 18
    sra $a2, $a2, 16
    sll $v0, $v0, 3
    addu $v0, $a0, $v0
    addu $v0, $v1, $v0
    addu $v0, $v0, $a2
    addu $v0, $v0, $a3
    lbu $a1, 0x20($v0)
    nop
    sh $a1, 0x0($t0)
    lbu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 3
    addu $a0, $a0, $v0
    addu $a0, $a0, $a3
    addu $v1, $v1, $a0
    addu $v1, $v1, $a2
    lbu $v0, 0x21($v1)
    nop
    sll $v0, $v0, 8
    or $a1, $a1, $v0
    sh $a1, 0x0($t0)
    lui $at, %hi(entityModel)
    addiu $at, $at, %lo(entityModel)
    addu $at, $at, $s0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $s0
    sb $s4, 0x0($at)
    beq $v1, $v0, .L800C3918
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x5D($v0)
.L800C3918:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    lui $at, %hi(entityWait)
    addiu $at, $at, %lo(entityWait)
    addu $at, $at, $t1
    sh $zero, 0x0($at)
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C394C
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A07F8)
    addiu $a0, $a0, %lo(D_800A07F8)
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C394C:
    sll $v0, $s5, 16
    sra $v1, $v0, 16
    blez $v1, .L800C39EC
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800C3974
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800C399C
     ori $v0, $zero, 0x1
    j .L800C39F0
     nop
.L800C3974:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $s7
.L800C3988:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800C39F0
     sh $v1, 0x0($a0)
.L800C399C:
    lui $v1, %hi(requestAsker)
    addiu $v1, $v1, %lo(requestAsker)
    addu $v1, $s3, $v1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addu $v1, $v1, $s1
    sb $a0, 0x0($v1)
    ori $v1, $zero, 0x1
    j .L800C39F0
     sb $v1, 0x0($s6)
.L800C39C4:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C39EC
     addu $a1, $zero, $zero
    lui $a0, %hi(D_800A0800)
    addiu $a0, $a0, %lo(D_800A0800)
.L800C39E4:
    jal ScriptTraceValue
     addu $a2, $zero, $zero
.L800C39EC:
    ori $v0, $zero, 0x1
.L800C39F0:
    lw $ra, 0x30($sp)
    lw $s7, 0x2C($sp)
    lw $s6, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x38
    jr $ra
     nop

# @routine field 800C3A20 EndScriptOpcode
# WHAT IT DOES: Opcode 00, ret: ends the present script.
# HOW: Marks the script as done for one who waits, then goes on with the next level that has a script waiting. The
#      lowest level never ends: there the opcode comes again and again.
# Entry: nothing. Exit: goes on, or the turn is over on the lowest level.
.section .text.EndScriptOpcode, "ax", @progbits
.globl EndScriptOpcode
EndScriptOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x20
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3A48
     sw $ra, 0x18($sp)
    lui $a0, %hi(D_800A080C)
    addiu $a0, $a0, %lo(D_800A080C)
    jal ScriptTraceOpcode
     addu $a1, $zero, $zero
.L800C3A48:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    nop
    sltiu $v0, $a1, 0x7
    bne $v0, $zero, .L800C3A7C
     sll $v0, $a0, 3
    j .L800C3C24
     ori $v0, $zero, 0x1
.L800C3A7C:
    lui $v1, %hi(script_request_state)
    addiu $v1, $v1, %lo(script_request_state)
    addu $v0, $v0, $v1
    addu $a0, $v0, $a1
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800C3AA0
     ori $v0, $zero, 0x2
    sb $v0, 0x0($a0)
.L800C3AA0:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $a3, %hi(waitingScriptPlace)
    addiu $a3, $a3, %lo(waitingScriptPlace)
    addiu $v0, $v0, 0x1
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $a2, %hi(scriptPlace)
    addiu $a2, $a2, %lo(scriptPlace)
    sll $v1, $a1, 4
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    sll $v0, $a1, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    sh $v1, 0x0($at)
    bne $v1, $zero, .L800C3BBC
     nop
.L800C3B28:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L800C3BBC
     nop
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    nop
    sll $a0, $a1, 1
    sll $v1, $a1, 4
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lhu $v0, 0x0($v0)
    addu $a0, $a0, $a2
    beq $v0, $zero, .L800C3B28
     sh $v0, 0x0($a0)
.L800C3BBC:
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    lui $v1, %hi(waitingScriptPlace)
    addiu $v1, $v1, %lo(waitingScriptPlace)
    sll $a0, $a1, 4
    addu $a0, $a0, $v1
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    lui $v1, %hi(script_trace)
    lbu $v1, %lo(script_trace)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $a0
    andi $v1, $v1, 0x3
    beq $v1, $zero, .L800C3C20
     sh $zero, 0x0($v0)
    lui $a0, %hi(D_800A0810)
    addiu $a0, $a0, %lo(D_800A0810)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
.L800C3C20:
    addu $v0, $zero, $zero
.L800C3C24:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine field 800C3C34 ReturnToScriptOpcode
# WHAT IT DOES: Opcode 07, retto: ends the present script and goes on with another one at a given level.
# HOW: The argument is the level in its upper three bits and the script in its lower five. Each level passed on the way
#      is marked as done, and what waited there is forgotten.
# Entry: nothing. Exit: goes on.
.section .text.ReturnToScriptOpcode, "ax", @progbits
.globl ReturnToScriptOpcode
ReturnToScriptOpcode:
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3C5C
     sw $ra, 0x10($sp)
    lui $a0, %hi(D_800A0818)
    addiu $a0, $a0, %lo(D_800A0818)
    jal ScriptTraceOpcode
     ori $a1, $zero, 0x1
.L800C3C5C:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $v0, $a0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    nop
    addu $v0, $v0, $v1
    lbu $v1, 0x1($v0)
    lbu $v0, 0x1($v0)
    srl $t3, $v1, 5
    andi $v0, $v0, 0x1F
    andi $a1, $v0, 0xFF
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addiu $v1, $t3, -0x1
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800C3D98
     ori $t1, $zero, 0x1
    lui $t2, %hi(script_request_state)
    addiu $t2, $t2, %lo(script_request_state)
    ori $t0, $zero, 0x2
    lui $a3, %hi(waitingScriptPlace)
    addiu $a3, $a3, %lo(waitingScriptPlace)
    addu $a2, $v1, $zero
.L800C3CD8:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800C3D98
     sll $v0, $a0, 3
    addu $v0, $v0, $t2
    addu $v1, $v0, $v1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $t1, .L800C3D14
     nop
    sb $t0, 0x0($v1)
.L800C3D14:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    nop
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $v1, $a0, 4
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    addu $v1, $v1, $a3
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    sh $zero, 0x0($v0)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    nop
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800C3CD8
     nop
.L800C3D98:
    lui $v1, %hi(entityScriptNumber)
    addiu $v1, $v1, %lo(entityScriptNumber)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $t2, %hi(scriptPlace)
    addiu $t2, $t2, %lo(scriptPlace)
    sll $v0, $v0, 3
    addu $v0, $v0, $v1
    addu $v0, $t3, $v0
    sb $a1, 0x0($v0)
    sll $a1, $a1, 1
    lui $t1, %hi(currentEntity)
    lbu $t1, %lo(currentEntity)($t1)
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $t0, $t1, 1
    sll $v1, $t1, 6
    lhu $a2, 0x6($a3)
    lbu $v0, 0x2($a3)
    sll $a2, $a2, 18
    sra $a2, $a2, 16
    sll $v0, $v0, 3
    addu $v0, $v1, $v0
    addu $v0, $a1, $v0
    addu $v0, $v0, $a2
    addu $v0, $v0, $a3
    lbu $a0, 0x20($v0)
    addu $t0, $t0, $t2
    sh $a0, 0x0($t0)
    lbu $v0, 0x2($a3)
    nop
    sll $v0, $v0, 3
    addu $v1, $v1, $v0
    addu $v1, $v1, $a3
    addu $a1, $a1, $v1
    addu $a1, $a1, $a2
    lbu $v0, 0x21($a1)
    nop
    sll $v0, $v0, 8
    or $a0, $a0, $v0
    sh $a0, 0x0($t0)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t1
    sb $t3, 0x0($at)
    lui $v0, %hi(script_trace)
    lbu $v0, %lo(script_trace)($v0)
    nop
    andi $v0, $v0, 0x3
    beq $v0, $zero, .L800C3E90
     addu $v0, $zero, $zero
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    lui $a0, %hi(D_800A0810)
    addiu $a0, $a0, %lo(D_800A0810)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v0
    lbu $a1, 0x0($at)
    jal ScriptTraceValue
     ori $a2, $zero, 0x2
    addu $v0, $zero, $zero
.L800C3E90:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
