# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800BE7CC RequestScriptOpcode
# WHAT IT DOES: Opcode 01, req: asks an entity for a script and goes on whatever comes of it.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptOpcode, "ax", @progbits
.globl RequestScriptOpcode
RequestScriptOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x1
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    lbu $a1, 0x1($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE828 RequestScriptWaitStartOpcode
# WHAT IT DOES: Opcode 02, reqsw: asks an entity for a script and waits until it is taken.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptWaitStartOpcode, "ax", @progbits
.globl RequestScriptWaitStartOpcode
RequestScriptWaitStartOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x2
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    lbu $a1, 0x1($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE884 RequestScriptWaitEndOpcode
# WHAT IT DOES: Opcode 03, reqew: asks an entity for a script and waits until it has ended.
# HOW: The second argument is the level in its upper three bits and the script in its lower five.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestScriptWaitEndOpcode, "ax", @progbits
.globl RequestScriptWaitEndOpcode
RequestScriptWaitEndOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $v0, $v0, 1
    lui $at, %hi(scriptPlace)
    addiu $at, $at, %lo(scriptPlace)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    lui $v0, %hi(fieldScript)
    lw $v0, %lo(fieldScript)($v0)
    ori $a0, $zero, 0x3
    addu $v0, $v0, $v1
    lbu $a2, 0x2($v0)
    lbu $a3, 0x2($v0)
    lbu $a1, 0x1($v0)
    srl $a2, $a2, 5
    jal HandleScriptRequest
     andi $a3, $a3, 0x1F
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine field 800BE8E0 RequestPartyScriptOpcode
# WHAT IT DOES: Opcode 04, preq: asks a member of the party for a script and goes on whatever comes of it.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptOpcode, "ax", @progbits
.globl RequestPartyScriptOpcode
RequestPartyScriptOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    bne $a1, $v0, .L800BE940
     nop
    j .L800BE950
     ori $a1, $zero, 0xFF
.L800BE940:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800BE950:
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

# @routine field 800BE9A4 RequestPartyScriptWaitStartOpcode
# WHAT IT DOES: Opcode 05, prqsw: asks a member of the party for a script and waits until it is taken.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptWaitStartOpcode, "ax", @progbits
.globl RequestPartyScriptWaitStartOpcode
RequestPartyScriptWaitStartOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    bne $a1, $v0, .L800BEA04
     nop
    j .L800BEA14
     ori $a1, $zero, 0xFF
.L800BEA04:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800BEA14:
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

# @routine field 800BEA68 RequestPartyScriptWaitEndOpcode
# WHAT IT DOES: Opcode 06, prqew: asks a member of the party for a script and waits until it has ended.
# HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
# Entry: nothing. Exit: as HandleScriptRequest has it.
.section .text.RequestPartyScriptWaitEndOpcode, "ax", @progbits
.globl RequestPartyScriptWaitEndOpcode
RequestPartyScriptWaitEndOpcode:
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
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
    bne $a1, $v0, .L800BEAC8
     nop
    j .L800BEAD8
     ori $a1, $zero, 0xFF
.L800BEAC8:
    lui $at, %hi(characterEntity)
    addiu $at, $at, %lo(characterEntity)
    addu $at, $at, $a1
    lbu $a1, 0x0($at)
.L800BEAD8:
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

# @routine field 800BEB2C HandleScriptRequest
# WHAT IT DOES: Asks another entity to run a script, in one of the three ways the scripts have.
# HOW: At the level the entity runs now the request is refused. At a less urgent one the script is put down as
#      waiting there. At a more urgent one it starts at once: the present place is kept, a walk or a jump that a script
#      began ends, and so does a wait. For the third way the request notes who asks, and the script's end marks it.
# Entry: the way, the entity or 255 for none, the level, the script.
# Exit: goes on, 3 bytes further, or the turn is over and the opcode comes again.
.section .text.HandleScriptRequest, "ax", @progbits
.globl HandleScriptRequest
HandleScriptRequest:
    addu $t6, $a0, $zero
    addu $t5, $a2, $zero
    andi $a2, $a1, 0xFF
    ori $v0, $zero, 0xFF
    beq $a2, $v0, .L800BECE4
     addu $t4, $a3, $zero
    sll $v0, $a0, 16
    sra $v1, $v0, 16
    blez $v1, .L800BEBE0
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800BEBE4
     andi $t1, $a1, 0xFF
    ori $v0, $zero, 0x3
    bne $v1, $v0, .L800BEBE4
     sll $a3, $a2, 3
    lui $v0, %hi(requestAsker)
    addiu $v0, $v0, %lo(requestAsker)
    addu $v0, $a3, $v0
    andi $a2, $t5, 0xFF
    addu $t0, $v0, $a2
    lbu $v1, 0x0($t0)
    lui $v0, %hi(currentEntity)
    lbu $v0, %lo(currentEntity)($v0)
    nop
    bne $v1, $v0, .L800BEBE4
     nop
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    addu $v0, $a3, $v0
    addu $a2, $v0, $a2
    lbu $v1, 0x0($a2)
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BEF04
     ori $v0, $zero, 0x2
    bne $v1, $v0, .L800BEBE4
     ori $v0, $zero, 0xFF
    sb $zero, 0x0($a2)
    sb $v0, 0x0($t0)
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $a0, $a0, 1
    j .L800BEEC8
     addu $a0, $a0, $v0
.L800BEBE0:
    andi $t1, $a1, 0xFF
.L800BEBE4:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t1
    lbu $v0, 0x0($at)
    andi $t2, $t5, 0xFF
    bne $v0, $t2, .L800BEC1C
     sltu $v0, $v0, $t2
    sll $v0, $t6, 16
.L800BEC04:
    sra $v1, $v0, 16
    ori $v0, $zero, 0x1
    beq $v1, $v0, .L800BECE4
     nop
    j .L800BEF08
     nop
.L800BEC1C:
    beq $v0, $zero, .L800BED4C
     sll $v0, $t1, 4
    lui $v1, %hi(waitingScriptPlace)
    addiu $v1, $v1, %lo(waitingScriptPlace)
    addu $v0, $v0, $v1
    sll $v1, $t2, 1
    addu $t0, $v1, $v0
    lhu $v0, 0x0($t0)
    nop
    bne $v0, $zero, .L800BEC04
     sll $v0, $t6, 16
    andi $v1, $t4, 0xFF
    sll $v1, $v1, 1
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $a0, $t1, 6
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
    sll $v0, $t6, 16
    sra $v1, $v0, 16
    blez $v1, .L800BEF04
     sh $a1, 0x0($t0)
    slti $v0, $v1, 0x3
    bne $v0, $zero, .L800BECE4
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800BED10
     ori $v0, $zero, 0x1
    j .L800BEF08
     nop
.L800BECE4:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $v0, %hi(scriptPlace)
    addiu $v0, $v0, %lo(scriptPlace)
    sll $v1, $v1, 1
    addu $v1, $v1, $v0
    lhu $a0, 0x0($v1)
    addu $v0, $zero, $zero
    addiu $a0, $a0, 0x3
    j .L800BEF08
     sh $a0, 0x0($v1)
.L800BED10:
    lui $v1, %hi(requestAsker)
    addiu $v1, $v1, %lo(requestAsker)
    sll $a0, $t1, 3
    addu $v1, $a0, $v1
    lui $a1, %hi(currentEntity)
    lbu $a1, %lo(currentEntity)($a1)
    addu $v1, $v1, $t2
    sb $a1, 0x0($v1)
    lui $v1, %hi(script_request_state)
    addiu $v1, $v1, %lo(script_request_state)
    addu $a0, $a0, $v1
    addu $a0, $a0, $t2
    ori $v1, $zero, 0x1
    j .L800BEF08
     sb $v1, 0x0($a0)
.L800BED4C:
    lui $v0, %hi(script_request_state)
    addiu $v0, $v0, %lo(script_request_state)
    sll $t3, $t1, 3
    addu $v0, $t3, $v0
    addu $t8, $v0, $t2
    lbu $v0, 0x0($t8)
    nop
    bne $v0, $zero, .L800BEF08
     ori $v0, $zero, 0x1
    lui $v0, %hi(entityScriptNumber)
    addiu $v0, $v0, %lo(entityScriptNumber)
    addu $v0, $t3, $v0
    addu $v0, $v0, $t2
    lui $a0, %hi(waitingScriptPlace)
    addiu $a0, $a0, %lo(waitingScriptPlace)
    sll $v1, $t1, 4
    addu $v1, $v1, $a0
    lui $t9, %hi(scriptPlace)
    addiu $t9, $t9, %lo(scriptPlace)
    sll $t7, $t1, 1
    addu $t0, $t7, $t9
    sb $t4, 0x0($v0)
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t1
    lbu $v0, 0x0($at)
    lhu $a0, 0x0($t0)
    lui $a3, %hi(fieldScript)
    lw $a3, %lo(fieldScript)($a3)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    andi $v1, $t4, 0xFF
    sll $v1, $v1, 1
    sh $a0, 0x0($v0)
    sll $a0, $t1, 6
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
    addu $at, $at, $t1
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xFF
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $t1
    sb $t5, 0x0($at)
    beq $v1, $v0, .L800BEE7C
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(scriptModels)
    lw $v1, %lo(scriptModels)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sb $zero, 0x5D($v0)
.L800BEE7C:
    lui $at, %hi(entityWait)
    addiu $at, $at, %lo(entityWait)
    addu $at, $at, $t7
    sh $zero, 0x0($at)
    sll $v0, $t6, 16
    sra $v1, $v0, 16
    blez $v1, .L800BEF04
     slti $v0, $v1, 0x3
    bne $v0, $zero, .L800BEEB4
     ori $v0, $zero, 0x3
    beq $v1, $v0, .L800BEEDC
     ori $v0, $zero, 0x1
    j .L800BEF08
     nop
.L800BEEB4:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    sll $a0, $a0, 1
    addu $a0, $a0, $t9
.L800BEEC8:
    lhu $v1, 0x0($a0)
    addu $v0, $zero, $zero
    addiu $v1, $v1, 0x3
    j .L800BEF08
     sh $v1, 0x0($a0)
.L800BEEDC:
    lui $v1, %hi(requestAsker)
    addiu $v1, $v1, %lo(requestAsker)
    addu $v1, $t3, $v1
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    addu $v1, $v1, $t2
    sb $a0, 0x0($v1)
    ori $v1, $zero, 0x1
    j .L800BEF08
     sb $v1, 0x0($t8)
.L800BEF04:
    ori $v0, $zero, 0x1
.L800BEF08:
    jr $ra
     nop

# @routine field 800BEF10 EndScriptOpcode
# WHAT IT DOES: Opcode 00, ret: ends the present script.
# HOW: Marks the script as done for one who waits, then goes on with the next level that has a script waiting. The
#      lowest level never ends: there the opcode comes again and again.
# Entry: nothing. Exit: goes on, or the turn is over on the lowest level.
.section .text.EndScriptOpcode, "ax", @progbits
.globl EndScriptOpcode
EndScriptOpcode:
    lui $a0, %hi(currentEntity)
    lbu $a0, %lo(currentEntity)($a0)
    nop
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $a1, 0x0($at)
    nop
    sltiu $v0, $a1, 0x7
    bne $v0, $zero, .L800BEF44
     addiu $sp, $sp, -0x8
    j .L800BF0C0
     ori $v0, $zero, 0x1
.L800BEF44:
    lui $v1, %hi(script_request_state)
    addiu $v1, $v1, %lo(script_request_state)
    sll $v0, $a0, 3
    addu $v0, $v0, $v1
    addu $a0, $v0, $a1
    lbu $v1, 0x0($a0)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800BEF6C
     ori $v0, $zero, 0x2
    sb $v0, 0x0($a0)
.L800BEF6C:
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
    bne $v1, $zero, .L800BF08C
     addu $v0, $zero, $zero
.L800BEFF4:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a1
    lbu $v0, 0x0($at)
    nop
    sltiu $v0, $v0, 0x7
    beq $v0, $zero, .L800BF08C
     addu $v0, $zero, $zero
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
    beq $v0, $zero, .L800BEFF4
     sh $v0, 0x0($a0)
    addu $v0, $zero, $zero
.L800BF08C:
    lui $v1, %hi(currentEntity)
    lbu $v1, %lo(currentEntity)($v1)
    lui $a1, %hi(waitingScriptPlace)
    addiu $a1, $a1, %lo(waitingScriptPlace)
    sll $a0, $v1, 4
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $v1
    lbu $v1, 0x0($at)
    addu $a0, $a0, $a1
    sll $v1, $v1, 1
    addu $v1, $v1, $a0
    sh $zero, 0x0($v1)
.L800BF0C0:
    addiu $sp, $sp, 0x8
    jr $ra
     nop

# @routine field 800BF0CC ReturnToScriptOpcode
# WHAT IT DOES: Opcode 07, retto: ends the present script and goes on with another one at a given level.
# HOW: The argument is the level in its upper three bits and the script in its lower five. Each level passed on the way
#      is marked as done, and what waited there is forgotten.
# Entry: nothing. Exit: goes on.
.section .text.ReturnToScriptOpcode, "ax", @progbits
.globl ReturnToScriptOpcode
ReturnToScriptOpcode:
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
    beq $v0, $zero, .L800BF20C
     ori $t1, $zero, 0x1
    lui $t2, %hi(script_request_state)
    addiu $t2, $t2, %lo(script_request_state)
    ori $t0, $zero, 0x2
    lui $a3, %hi(waitingScriptPlace)
    addiu $a3, $a3, %lo(waitingScriptPlace)
    addu $a2, $v1, $zero
.L800BF148:
    lui $at, %hi(entityPriority)
    addiu $at, $at, %lo(entityPriority)
    addu $at, $at, $a0
    lbu $v1, 0x0($at)
    nop
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800BF20C
     nop
    sll $v0, $a0, 3
    addu $v0, $v0, $t2
    addu $v1, $v0, $v1
    lbu $v0, 0x0($v1)
    nop
    bne $v0, $t1, .L800BF188
     nop
    sb $t0, 0x0($v1)
.L800BF188:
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
    bne $v0, $zero, .L800BF148
     nop
.L800BF20C:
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
    jr $ra
     addu $v0, $zero, $zero
