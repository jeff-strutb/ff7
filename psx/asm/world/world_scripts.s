# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800AB5E4 StartWorldScripts
# WHAT IT DOES: Sets the world map's scripts up.
# HOW: Behind the 0x400 bytes of entries lies the code. Memory 0 is in the save data, 1 to 3 are one area of
#      64 bytes here, which is cleared with the three kept places and the rest.
# Entry: the loaded script file. Exit: the globals of the scripts are set.
.section .text.StartWorldScripts, "ax", @progbits
.globl StartWorldScripts
StartWorldScripts:
    ori $a2, $zero, 0x3F
    lui $v1, %hi(script_shared_bytes)
    addiu $v1, $v1, %lo(script_shared_bytes)
    addiu $a1, $v1, 0x3F
    lui $at, %hi(script_entries)
    sw $a0, %lo(script_entries)($at)
    addiu $a0, $a0, 0x400
    lui $v0, %hi(script_stack)
    addiu $v0, $v0, %lo(script_stack)
    lui $at, %hi(script_stack_top)
    sw $v0, %lo(script_stack_top)($at)
    lui $v0, %hi(savedVars)
    addiu $v0, $v0, %lo(savedVars)
    lui $at, %hi(script_code)
    sw $a0, %lo(script_code)($at)
    lui $at, %hi(script_memories)
    sw $v0, %lo(script_memories)($at)
    lui $at, %hi(D_8010ADA0)
    sw $v1, %lo(D_8010ADA0)($at)
    lui $at, %hi(D_8010AD9C)
    sw $v1, %lo(D_8010AD9C)($at)
    lui $at, %hi(D_8010AD98)
    sw $v1, %lo(D_8010AD98)($at)
    lui $at, %hi(script_unit)
    sw $zero, %lo(script_unit)($at)
    lui $at, %hi(script_last_ground)
    sh $zero, %lo(script_last_ground)($at)
    lui $at, %hi(script_first_runs)
    sw $zero, %lo(script_first_runs)($at)
    lui $at, %hi(script_has_waited)
    sw $zero, %lo(script_has_waited)($at)
.L800AB660:
    sb $zero, 0x0($a1)
    addiu $a2, $a2, -0x1
    bgez $a2, .L800AB660
     addiu $a1, $a1, -0x1
    lui $a0, %hi(script_places)
    addiu $a0, $a0, %lo(script_places)
    addu $v1, $zero, $zero
.L800AB67C:
    sw $zero, 0x8($a0)
    sw $zero, 0x4($a0)
    lui $at, %hi(script_places)
    addiu $at, $at, %lo(script_places)
    addu $at, $at, $v1
    sw $zero, 0x0($at)
    addiu $v1, $v1, 0x10
    slti $v0, $v1, 0x30
    bne $v0, $zero, .L800AB67C
     addiu $a0, $a0, 0x10
    lui $at, %hi(D_8010AE28)
    sw $zero, %lo(D_8010AE28)($at)
    lui $at, %hi(script_bits_come)
    sw $zero, %lo(script_bits_come)($at)
    lui $at, %hi(D_8010AE30)
    sw $zero, %lo(D_8010AE30)($at)
    lui $at, %hi(script_bits_gone)
    sw $zero, %lo(script_bits_gone)($at)
    lui $at, %hi(D_8010AE3C)
    sw $zero, %lo(D_8010AE3C)($at)
    lui $at, %hi(D_8010AE38)
    sw $zero, %lo(D_8010AE38)($at)
    lui $at, %hi(script_return_place)
    sw $zero, %lo(script_return_place)($at)
    jr $ra
     nop

# @routine world 800AB6E4 StartEntityScript
# WHAT IT DOES: Starts a script for the current model.
# HOW: Not while one of the same or a higher level runs, but level 3 also stops level 3. The one that runs is
#      put aside, up to four, error 65 above that. Finds the script by halves in the second part of the table of
#      entries, whose numbers rise. When there is no such script, the one put aside goes on.
# Entry: the script's number, the level from 0 to 3. Exit: nothing.
.section .text.StartEntityScript, "ax", @progbits
.globl StartEntityScript
StartEntityScript:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    beq $v1, $zero, .L800AB8D0
     sw $ra, 0x1C($sp)
    lbu $a0, 0x57($v1)
    nop
    slt $v0, $a0, $s1
    bne $v0, $zero, .L800AB744
     nop
    bne $a0, $s1, .L800AB734
     ori $v0, $zero, 0x3
    beq $s1, $v0, .L800AB744
     nop
.L800AB734:
    lh $v0, 0x46($v1)
    nop
    bne $v0, $zero, .L800AB8D0
     nop
.L800AB744:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lbu $v0, 0x54($v0)
    nop
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800AB76C
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x41
.L800AB76C:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    nop
    lh $v0, 0x46($a0)
    nop
    beq $v0, $zero, .L800AB7D8
     nop
    lbu $v0, 0x54($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 2
    sb $v1, 0x54($a0)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    addiu $v0, $v0, 0x2C
    lhu $a0, 0x46($v1)
    addu $a1, $v0, $v1
    sh $a0, 0x0($a1)
    lbu $v0, 0x56($v1)
    nop
    sb $v0, 0x2($a1)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lbu $v0, 0x57($v0)
    ori $s2, $zero, 0x1
    sb $v0, 0x3($a1)
.L800AB7D8:
    lui $v0, %hi(script_entries)
    lw $v0, %lo(script_entries)($v0)
    ori $v1, $zero, 0x40
    addiu $a0, $v0, 0x200
.L800AB7E8:
    lhu $v0, 0x0($a0)
    nop
    beq $v0, $s0, .L800AB828
     slt $v0, $v0, $s0
    beq $v0, $zero, .L800AB808
     sll $v0, $v1, 2
    j .L800AB80C
     addu $a0, $a0, $v0
.L800AB808:
    subu $a0, $a0, $v0
.L800AB80C:
    sra $v1, $v1, 1
    bne $v1, $zero, .L800AB7E8
     nop
    lhu $v0, 0x0($a0)
    nop
    bne $v0, $s0, .L800AB844
     nop
.L800AB828:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    lhu $v0, 0x2($a0)
    nop
    sh $v0, 0x46($v1)
    j .L800AB858
     sb $s1, 0x57($v1)
.L800AB844:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    sh $zero, 0x46($v0)
    sb $zero, 0x57($v0)
.L800AB858:
    beq $s2, $zero, .L800AB8D0
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lh $v0, 0x46($v1)
    nop
    bne $v0, $zero, .L800AB8D0
     nop
    lbu $v0, 0x54($v1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x54($v1)
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    addiu $v0, $v0, 0x2C
    addu $a1, $v0, $v1
    lhu $v0, 0x0($a1)
    nop
    sh $v0, 0x46($v1)
    lbu $v0, 0x2($a1)
    nop
    sb $v0, 0x56($v1)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    lbu $v0, 0x3($a1)
    nop
    sb $v0, 0x57($v1)
.L800AB8D0:
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800AB8EC ClosePlayerEntity
# WHAT IT DOES: Says whether the player's model can be touched and asked for its scripts.
# HOW: Sets or clears its flag.
# Entry: 1 for not, 0 for yes. Exit: nothing.
.section .text.ClosePlayerEntity, "ax", @progbits
.globl ClosePlayerEntity
ClosePlayerEntity:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800AB924
     nop
    beq $a0, $zero, .L800AB914
     nop
    lbu $v0, 0x51($v1)
    j .L800AB920
     ori $v0, $v0, 0x10
.L800AB914:
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xEF
.L800AB920:
    sb $v0, 0x51($v1)
.L800AB924:
    jr $ra
     nop

# @routine world 800AB92C CallCommonEntityScript
# WHAT IT DOES: Starts one of the map's own scripts for the current model.
# HOW: The level is the script's number less 2, from 0 to 3. A model that cannot be touched does not start it.
# Entry: the script's number. Exit: nothing.
.section .text.CallCommonEntityScript, "ax", @progbits
.globl CallCommonEntityScript
CallCommonEntityScript:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800AB978
     sw $ra, 0x10($sp)
    lbu $v0, 0x51($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800AB978
     addiu $a1, $a0, -0x2
    bgez $a1, .L800AB960
     andi $a0, $a0, 0xFF
    addu $a1, $zero, $zero
.L800AB960:
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800AB970
     nop
    ori $a1, $zero, 0x3
.L800AB970:
    jal StartEntityScript
     nop
.L800AB978:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AB988 CallEntityScript
# WHAT IT DOES: Starts a script of a kind of model.
# HOW: Makes the model of that kind the current one, if it is on the map. The scripts of models have
#      numbers 0x4000 and up: the kind in bits 8 to 13, the script in the low byte.
# Entry: the kind, the script. Exit: nothing.
.section .text.CallEntityScript, "ax", @progbits
.globl CallEntityScript
CallEntityScript:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    sw $ra, 0x18($sp)
    jal SelectEntityByModel
     addu $s1, $a1, $zero
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800ABA00
     nop
    lbu $v0, 0x51($v0)
    nop
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800ABA00
     addiu $a1, $s1, -0x2
    sll $v1, $s0, 8
    andi $v1, $v1, 0x3F00
    andi $v0, $s1, 0xFF
    ori $v0, $v0, 0x4000
    bgez $a1, .L800AB9E8
     or $a0, $v1, $v0
    addu $a1, $zero, $zero
.L800AB9E8:
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800AB9F8
     nop
    ori $a1, $zero, 0x3
.L800AB9F8:
    jal StartEntityScript
     nop
.L800ABA00:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800ABA18 CallWorldSystemScript
# WHAT IT DOES: Starts a script of the map itself.
# HOW: Runs it with the map's own record. Number 1 also sets script_first_runs, which holds back many commands
#      and the scripts of touched models.
# Entry: the script's number. Exit: nothing.
.section .text.CallWorldSystemScript, "ax", @progbits
.globl CallWorldSystemScript
CallWorldSystemScript:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(map_script_unit)
    addiu $v0, $v0, %lo(map_script_unit)
    lui $at, %hi(current_unit)
    sw $v0, %lo(current_unit)($at)
    ori $v0, $zero, 0x1
    bne $a0, $v0, .L800ABA40
     sw $ra, 0x10($sp)
    lui $at, %hi(script_first_runs)
    sw $a0, %lo(script_first_runs)($at)
.L800ABA40:
    addiu $a1, $a0, -0x2
    bgez $a1, .L800ABA50
     andi $a0, $a0, 0xFF
    addu $a1, $zero, $zero
.L800ABA50:
    slti $v0, $a1, 0x4
    bne $v0, $zero, .L800ABA60
     nop
    ori $a1, $zero, 0x3
.L800ABA60:
    jal StartEntityScript
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800ABA78 CallMeshScript
# WHAT IT DOES: Starts the script of the ground the player stands on.
# HOW: Those scripts have numbers 0x8000 and up: the block in bits 4 to 13, the ground's number in the low
#      four. They run with the map's own record at the highest level.
# Entry: the ground's number, and a second number that counts five. Exit: nothing.
.section .text.CallMeshScript, "ax", @progbits
.globl CallMeshScript
CallMeshScript:
    addiu $sp, $sp, -0x28
    sw $s0, 0x18($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x1C($sp)
    addu $s1, $a1, $zero
    addu $a1, $zero, $zero
    lui $v0, %hi(map_script_unit)
    addiu $v0, $v0, %lo(map_script_unit)
    addiu $a2, $sp, 0x10
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $a3, $sp, 0x12
    sw $ra, 0x20($sp)
    lui $at, %hi(current_unit)
    sw $v0, %lo(current_unit)($at)
    jal GetWorldMeshPlace
     addiu $a0, $a0, 0xC
    ori $a1, $zero, 0x3
    sll $s0, $s0, 16
    sra $s0, $s0, 16
    sll $s1, $s1, 16
    lh $v0, 0x12($sp)
    sra $s1, $s1, 16
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    lh $v0, 0x10($sp)
    sll $a0, $a0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 4
    andi $a0, $a0, 0x3FF0
    sll $v0, $s1, 2
    addu $v0, $v0, $s1
    addu $s0, $s0, $v0
    andi $s0, $s0, 0xF
    ori $s0, $s0, 0x8000
    jal StartEntityScript
     or $a0, $a0, $s0
    lw $ra, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine world 800ABB24 PopScriptValue
# WHAT IT DOES: Takes the last value off the stack of the scripts.
# HOW: A cell is a value, a bit, a byte or a word of one of the memories, or a number of the map: places,
#      buttons, kinds, chance and so on. Error 62 for an empty stack, 63 for a word at an odd address.
# Entry: nothing. Exit: the value.
.section .text.PopScriptValue, "ax", @progbits
.globl PopScriptValue
PopScriptValue:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    lui $v0, %hi(script_entries)
    addiu $v0, $v0, %lo(script_entries)
    sw $ra, 0x14($sp)
    addiu $v1, $v1, -0x8
    sltu $v0, $v0, $v1
    lui $at, %hi(script_stack_top)
    sw $v1, %lo(script_stack_top)($at)
    bne $v0, $zero, .L800ABB60
     addu $s0, $zero, $zero
    jal ReportWorldError
     ori $a0, $zero, 0x3E
.L800ABB60:
    lui $a0, %hi(script_stack_top)
    lw $a0, %lo(script_stack_top)($a0)
    nop
    lhu $v0, 0x4($a0)
    nop
    andi $a1, $v0, 0x3
    sltiu $v0, $a1, 0x3
    beq $v0, $zero, .L800ABC78
     nop
    lhu $v0, 0x4($a0)
    nop
    andi $v1, $v0, 0xFFFC
    ori $v0, $zero, 0x114
    beq $v1, $v0, .L800ABBDC
     slti $v0, $v1, 0x115
    beq $v0, $zero, .L800ABBB4
     ori $v0, $zero, 0x110
    beq $v1, $v0, .L800ABBD0
     addu $v0, $s0, $zero
    j .L800ABE44
     nop
.L800ABBB4:
    ori $v0, $zero, 0x118
    beq $v1, $v0, .L800ABC10
     ori $v0, $zero, 0x11C
    beq $v1, $v0, .L800ABC3C
     sll $v0, $a1, 2
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABBD0:
    lw $s0, 0x0($a0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABBDC:
    sll $v0, $a1, 2
    lw $a0, 0x0($a0)
    lui $at, %hi(script_memories)
    addiu $at, $at, %lo(script_memories)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    sra $v1, $a0, 3
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    andi $a0, $a0, 0x7
    srav $v0, $v0, $a0
    j .L800ABE3C
     andi $s0, $v0, 0x1
.L800ABC10:
    sll $v0, $a1, 2
    lui $at, %hi(script_memories)
    addiu $at, $at, %lo(script_memories)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lw $v1, 0x0($a0)
    nop
    addu $v0, $v0, $v1
    lbu $s0, 0x0($v0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABC3C:
    lui $at, %hi(script_memories)
    addiu $at, $at, %lo(script_memories)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lw $v0, 0x0($a0)
    nop
    addu $s0, $v1, $v0
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800ABC6C
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x3F
.L800ABC6C:
    lh $s0, 0x0($s0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABC78:
    lw $v1, 0x0($a0)
    nop
    sltiu $v0, $v1, 0x15
    beq $v0, $zero, .L800ABE3C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0268)
    addiu $at, $at, %lo(D_800A0268)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800ABCA8:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v0, 0xC($v0)
    j .L800ABE3C
     sra $s0, $v0, 13
.L800ABCC0:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v0, 0x14($v0)
    j .L800ABE3C
     sra $s0, $v0, 13
.L800ABCD8:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v0, 0xC($v0)
    j .L800ABE3C
     andi $s0, $v0, 0x1FFF
.L800ABCF0:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v0, 0x14($v0)
    j .L800ABE3C
     andi $s0, $v0, 0x1FFF
.L800ABD08:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lhu $v0, 0x40($v0)
    nop
    srl $v0, $v0, 4
    j .L800ABE3C
     andi $s0, $v0, 0xFF
.L800ABD28:
    jal GetWorldExitKind
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABD38:
    jal GetWorldExitPlace
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABD48:
    jal GetWorldMapOptions
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABD58:
    jal GetPlayerEntityModel
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABD68:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lbu $s0, 0x50($v0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABD80:
    jal GetLastChocoboClass
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABD90:
    jal HasFledLastBattle
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABDA0:
    jal GetSwampEntrySide
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABDB0:
    jal GetWorldChoice
     nop
    sll $v0, $v0, 16
    j .L800ABE3C
     sra $s0, $v0, 16
.L800ABDC4:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lhu $v0, 0x4A($v0)
    nop
    srl $v0, $v0, 5
    j .L800ABE3C
     andi $s0, $v0, 0x7
.L800ABDE4:
    jal GetPartyLeaderModel
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABDF4:
    jal GetWorldRandom
     nop
    j .L800ABE3C
     addu $s0, $v0, $zero
.L800ABE04:
    lui $s0, %hi(script_bits_come)
    lw $s0, %lo(script_bits_come)($s0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABE14:
    lui $s0, %hi(D_8010AE28)
    lw $s0, %lo(D_8010AE28)($s0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABE24:
    lui $s0, %hi(script_bits_gone)
    lw $s0, %lo(script_bits_gone)($s0)
    j .L800ABE44
     addu $v0, $s0, $zero
.L800ABE34:
    lui $s0, %hi(D_8010AE30)
    lw $s0, %lo(D_8010AE30)($s0)
.L800ABE3C:
    nop
    addu $v0, $s0, $zero
.L800ABE44:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table world 800A0268 D_800A0268
.section .rodata.D_800A0268, "a", @progbits
.globl D_800A0268
D_800A0268:
    .word .L800ABCA8
    .word .L800ABCC0
    .word .L800ABCD8
    .word .L800ABCF0
    .word .L800ABD08
    .word .L800ABD28
    .word .L800ABD38
    .word .L800ABD48
    .word .L800ABD58
    .word .L800ABD80
    .word .L800ABD90
    .word .L800ABDA0
    .word .L800ABDB0
    .word .L800ABDC4
    .word .L800ABDE4
    .word .L800ABD68
    .word .L800ABDF4
    .word .L800ABE04
    .word .L800ABE14
    .word .L800ABE24
    .word .L800ABE34

# @routine world 800ABE58 StoreScriptValue
# WHAT IT DOES: Writes a value to the place the last cell of the stack names.
# HOW: The place is a bit, a byte or a word of one of the memories. The cell then holds the value.
#      Error 64 when the cell is no place, 62 and 63 as in PopScriptValue.
# Entry: the value. Exit: nothing.
.section .text.StoreScriptValue, "ax", @progbits
.globl StoreScriptValue
StoreScriptValue:
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    lui $v0, %hi(script_entries)
    addiu $v0, $v0, %lo(script_entries)
    sw $ra, 0x18($sp)
    sw $s0, 0x10($sp)
    addiu $v1, $v1, -0x8
    sltu $v0, $v0, $v1
    lui $at, %hi(script_stack_top)
    sw $v1, %lo(script_stack_top)($at)
    bne $v0, $zero, .L800ABE98
     addu $s1, $a0, $zero
    jal ReportWorldError
     ori $a0, $zero, 0x3E
.L800ABE98:
    lui $a0, %hi(script_stack_top)
    lw $a0, %lo(script_stack_top)($a0)
    nop
    lhu $v0, 0x4($a0)
    lhu $v1, 0x4($a0)
    andi $v0, $v0, 0x3
    sll $v0, $v0, 2
    andi $v1, $v1, 0xFFFC
    lui $at, %hi(script_memories)
    addiu $at, $at, %lo(script_memories)
    addu $at, $at, $v0
    lw $s0, 0x0($at)
    ori $v0, $zero, 0x118
    beq $v1, $v0, .L800ABF44
     slti $v0, $v1, 0x119
    beq $v0, $zero, .L800ABEEC
     ori $v0, $zero, 0x114
    beq $v1, $v0, .L800ABF00
     nop
    j .L800ABF80
     nop
.L800ABEEC:
    ori $v0, $zero, 0x11C
    beq $v1, $v0, .L800ABF58
     nop
    j .L800ABF80
     nop
.L800ABF00:
    lw $v0, 0x0($a0)
    nop
    sra $v1, $v0, 3
    addu $s0, $s0, $v1
    andi $v0, $v0, 0x7
    ori $v1, $zero, 0x1
    sllv $a0, $v1, $v0
    lbu $v0, 0x0($s0)
    nor $v1, $zero, $a0
    and $v0, $v0, $v1
    sb $v0, 0x0($s0)
    lbu $v0, 0x0($s0)
    beq $s1, $zero, .L800ABF3C
     nop
    or $v0, $v0, $a0
.L800ABF3C:
    j .L800ABF88
     sb $v0, 0x0($s0)
.L800ABF44:
    lw $v0, 0x0($a0)
    nop
    addu $v0, $s0, $v0
    j .L800ABF88
     sb $s1, 0x0($v0)
.L800ABF58:
    lw $v0, 0x0($a0)
    nop
    addu $s0, $s0, $v0
    andi $v0, $s0, 0x1
    beq $v0, $zero, .L800ABF78
     nop
    jal ReportWorldError
     ori $a0, $zero, 0x3F
.L800ABF78:
    j .L800ABF88
     sh $s1, 0x0($s0)
.L800ABF80:
    jal ReportWorldError
     ori $a0, $zero, 0x40
.L800ABF88:
    lui $v0, %hi(script_stack_top)
    lw $v0, %lo(script_stack_top)($v0)
    ori $v1, $zero, 0x110
    sw $s1, 0x0($v0)
    sh $v1, 0x4($v0)
    addiu $v0, $v0, 0x8
    lui $at, %hi(script_stack_top)
    sw $v0, %lo(script_stack_top)($at)
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800ABFC0 RunScriptOperator
# WHAT IT DOES: Does an operator of a script.
# HOW: Takes one or two values off the stack and puts the result there. 24 and 27 ask how far away and in what
#      direction one of the marked points is, 25 how far a model is, 26 how far a kept place is.
# Entry: the operator. Exit: nothing.
.section .text.RunScriptOperator, "ax", @progbits
.globl RunScriptOperator
RunScriptOperator:
    addiu $sp, $sp, -0x28
    andi $a0, $a0, 0xFFFF
    addiu $a0, $a0, -0x15
    sltiu $v0, $a0, 0xCC
    sw $ra, 0x24($sp)
    beq $v0, $zero, .L800AC390
     sw $s0, 0x20($sp)
    sll $v0, $a0, 2
    lui $at, %hi(D_800A02C0)
    addiu $at, $at, %lo(D_800A02C0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800ABFFC:
    jal PopScriptValue
     nop
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     subu $v0, $zero, $v0
.L800AC014:
    jal PopScriptValue
     nop
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     sltiu $v0, $v0, 0x1
.L800AC02C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    mult $v0, $s0
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    mflo $v0
    j .L800AC390
     sw $v0, 0x0($v1)
.L800AC054:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     addu $v0, $v0, $s0
.L800AC074:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     subu $v0, $v0, $s0
.L800AC094:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     slt $v0, $v0, $s0
.L800AC0B4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     slt $v0, $s0, $v0
.L800AC0D4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    slt $v0, $s0, $v0
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     xori $v0, $v0, 0x1
.L800AC0F8:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    slt $v0, $v0, $s0
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     xori $v0, $v0, 0x1
.L800AC11C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    xor $v0, $v0, $s0
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     sltiu $v0, $v0, 0x1
.L800AC140:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    xor $v0, $v0, $s0
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     sltu $v0, $zero, $v0
.L800AC164:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     sllv $v0, $v0, $s0
.L800AC184:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     srav $v0, $v0, $s0
.L800AC1A4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     and $v0, $v0, $s0
.L800AC1C4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     or $v0, $v0, $s0
.L800AC1E4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $a0, %hi(script_stack_top)
    lw $a0, %lo(script_stack_top)($a0)
    beq $v0, $zero, .L800AC238
     addu $v1, $zero, $zero
    j .L800AC238
     sltu $v1, $zero, $s0
.L800AC20C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s0, $v0, $zero
    lui $a0, %hi(script_stack_top)
    lw $a0, %lo(script_stack_top)($a0)
    bne $v0, $zero, .L800AC234
     addu $v1, $zero, $zero
    beq $s0, $zero, .L800AC238
     nop
.L800AC234:
    ori $v1, $zero, 0x1
.L800AC238:
    j .L800AC390
     sw $v1, 0x0($a0)
.L800AC240:
    jal PopScriptValue
     nop
    jal StoreScriptValue
     addu $a0, $v0, $zero
    j .L800AC390
     nop
.L800AC258:
    jal PopScriptValue
     nop
    addu $a0, $v0, $zero
    jal SelectWorldPoint
     addiu $a1, $zero, -0x1
    jal GetActiveEntityPosition
     addiu $a0, $sp, 0x10
    jal GetSelectedPointDistance
     addiu $a0, $sp, 0x10
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    j .L800AC38C
     sra $v0, $v0, 5
.L800AC28C:
    lui $v0, %hi(script_stack_top)
    lw $v0, %lo(script_stack_top)($v0)
    lui $s0, %hi(current_unit)
    lw $s0, %lo(current_unit)($s0)
    jal PopScriptValue
     sw $zero, 0x0($v0)
    jal SelectEntityByModel
     addu $a0, $v0, $zero
    beq $v0, $zero, .L800AC2D4
     addiu $a1, $s0, 0xC
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    jal GetWorldDistance
     addiu $a0, $a0, 0xC
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    sra $v0, $v0, 4
    sw $v0, 0x0($v1)
.L800AC2D4:
    lui $at, %hi(current_unit)
    sw $s0, %lo(current_unit)($at)
    j .L800AC390
     nop
.L800AC2E4:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    lui $s0, %hi(script_stack_top)
    lw $s0, %lo(script_stack_top)($s0)
    lw $a0, 0xC($v1)
    lw $a1, 0x10($v1)
    lw $a2, 0x14($v1)
    lw $a3, 0x18($v1)
    sw $a0, 0x10($sp)
    sw $a1, 0x14($sp)
    sw $a2, 0x18($sp)
    sw $a3, 0x1C($sp)
    addu $a1, $v0, $zero
    addiu $a0, $sp, 0x10
    sltiu $v0, $a1, 0x3
    beq $v0, $zero, .L800AC350
     sw $zero, 0x14($sp)
    sll $a1, $a1, 4
    lui $v0, %hi(script_places)
    addiu $v0, $v0, %lo(script_places)
    jal GetWorldDistance
     addu $a1, $a1, $v0
    sra $v0, $v0, 4
    j .L800AC390
     sw $v0, 0x0($s0)
.L800AC350:
    j .L800AC390
     sw $zero, 0x0($s0)
.L800AC358:
    jal PopScriptValue
     nop
    addu $a0, $v0, $zero
    jal SelectWorldPoint
     addiu $a1, $zero, -0x1
    jal GetActiveEntityPosition
     addiu $a0, $sp, 0x10
    jal GetSelectedPointAngle
     addiu $a0, $sp, 0x10
    sll $v0, $v0, 16
    lui $v1, %hi(script_stack_top)
    lw $v1, %lo(script_stack_top)($v1)
    sra $v0, $v0, 20
.L800AC38C:
    sw $v0, 0x0($v1)
.L800AC390:
    lui $v0, %hi(script_stack_top)
    lw $v0, %lo(script_stack_top)($v0)
    ori $v1, $zero, 0x110
    sh $v1, 0x4($v0)
    addiu $v0, $v0, 0x8
    lui $at, %hi(script_stack_top)
    sw $v0, %lo(script_stack_top)($at)
    lw $ra, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @table world 800A02C0 D_800A02C0
.section .rodata.D_800A02C0, "a", @progbits
.globl D_800A02C0
D_800A02C0:
    .word .L800ABFFC
    .word .L800AC390
    .word .L800AC014
    .word .L800AC258
    .word .L800AC28C
    .word .L800AC2E4
    .word .L800AC358
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC02C
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC054
    .word .L800AC074
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC164
    .word .L800AC184
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC094
    .word .L800AC0B4
    .word .L800AC0D4
    .word .L800AC0F8
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC11C
    .word .L800AC140
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC1A4
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC1C4
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC1E4
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC20C
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC390
    .word .L800AC240

# @routine world 800AC3C0 PushScriptValue
# WHAT IT DOES: Puts a value or the name of a place on the stack of the scripts.
# HOW: The word that follows in the script goes with it. 256 empties the stack. Error 61 without a script.
# Entry: what kind of cell it is. Exit: nothing.
.section .text.PushScriptValue, "ax", @progbits
.globl PushScriptValue
PushScriptValue:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    andi $v1, $s0, 0xFFFF
    ori $v0, $zero, 0x100
    bne $v1, $v0, .L800AC3F4
     sw $ra, 0x14($sp)
    lui $v0, %hi(script_stack)
    addiu $v0, $v0, %lo(script_stack)
    lui $at, %hi(script_stack_top)
    sw $v0, %lo(script_stack_top)($at)
    j .L800AC470
     nop
.L800AC3F4:
    lui $v0, %hi(script_stack_top)
    lw $v0, %lo(script_stack_top)($v0)
    nop
    beq $v0, $zero, .L800AC41C
     nop
    lui $v0, %hi(script_unit)
    lw $v0, %lo(script_unit)($v0)
    nop
    bne $v0, $zero, .L800AC424
     nop
.L800AC41C:
    jal ReportWorldError
     ori $a0, $zero, 0x3D
.L800AC424:
    lui $a1, %hi(script_stack_top)
    lw $a1, %lo(script_stack_top)($a1)
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    sh $s0, 0x4($a1)
    lhu $v0, 0x46($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sh $v1, 0x46($a0)
    lui $v1, %hi(script_code)
    lw $v1, %lo(script_code)($v1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $v1, 0x0($v0)
    addiu $v0, $a1, 0x8
    lui $at, %hi(script_stack_top)
    sw $v0, %lo(script_stack_top)($at)
    sw $v1, 0x0($a1)
.L800AC470:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AC484 RunScriptJump
# WHAT IT DOES: Does a jump, a return or a call of a script.
# HOW: 512 jumps, 513 jumps when the last value is 0, 515 returns to the script put aside. When none is, the
#      script starts again at its second entry, or once script_first_runs is set, the map's own starts the first
#      entry of every model. 516 and up call a script of a model; a kind from 64 on means the current model.
# Entry: the word. Exit: 1 when the script gives way in this frame, 0 when it goes on.
.section .text.RunScriptJump, "ax", @progbits
.globl RunScriptJump
RunScriptJump:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    andi $v1, $s0, 0xFFFF
    ori $v0, $zero, 0x201
    beq $v1, $v0, .L800AC514
     sw $ra, 0x18($sp)
    slti $v0, $v1, 0x202
    beq $v0, $zero, .L800AC4C4
     ori $v0, $zero, 0x200
    beq $v1, $v0, .L800AC4D8
     nop
    j .L800AC67C
     nop
.L800AC4C4:
    ori $v0, $zero, 0x203
    beq $v1, $v0, .L800AC568
     nop
    j .L800AC67C
     nop
.L800AC4D8:
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    nop
    lhu $v0, 0x46($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sh $v1, 0x46($a0)
    lui $v1, %hi(script_code)
    lw $v1, %lo(script_code)($v1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $s0, 0x0($v0)
    j .L800AC6E4
     sh $s0, 0x46($a0)
.L800AC514:
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    nop
    lhu $v0, 0x46($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sh $v1, 0x46($a0)
    lui $v1, %hi(script_code)
    lw $v1, %lo(script_code)($v1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $s0, 0x0($v0)
    jal PopScriptValue
     nop
    bne $v0, $zero, .L800AC6E8
     addu $v0, $s1, $zero
    lui $v0, %hi(script_unit)
    lw $v0, %lo(script_unit)($v0)
    j .L800AC6E4
     sh $s0, 0x46($v0)
.L800AC568:
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    nop
    lbu $v0, 0x54($v1)
    nop
    beq $v0, $zero, .L800AC5D8
     nop
    lbu $v0, 0x54($v1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x54($v1)
    andi $v0, $v0, 0xFF
    sll $v0, $v0, 2
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    addiu $v0, $v0, 0x2C
    addu $v0, $v0, $a0
    lhu $v1, 0x0($v0)
    nop
    sh $v1, 0x46($a0)
    lbu $v1, 0x2($v0)
    nop
    sb $v1, 0x56($a0)
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    lbu $v0, 0x3($v0)
    j .L800AC6E4
     sb $v0, 0x57($v1)
.L800AC5D8:
    sb $zero, 0x57($v1)
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    beq $v0, $zero, .L800AC640
     sh $zero, 0x46($v1)
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    lui $v0, %hi(map_script_unit)
    addiu $v0, $v0, %lo(map_script_unit)
    bne $v1, $v0, .L800AC6E4
     ori $s1, $zero, 0x1
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AC6E8
     addu $v0, $s1, $zero
.L800AC61C:
    lbu $a0, 0x50($s0)
    jal CallEntityScript
     ori $a1, $zero, 0x1
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AC61C
     nop
    j .L800AC6E4
     ori $s1, $zero, 0x1
.L800AC640:
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    lui $v0, %hi(map_script_unit)
    addiu $v0, $v0, %lo(map_script_unit)
    bne $v1, $v0, .L800AC668
     nop
    jal CallWorldSystemScript
     ori $a0, $zero, 0x2
    j .L800AC6E4
     ori $s1, $zero, 0x1
.L800AC668:
    lbu $a0, 0x50($v1)
    jal CallEntityScript
     ori $a1, $zero, 0x2
    j .L800AC6E4
     ori $s1, $zero, 0x1
.L800AC67C:
    jal PopScriptValue
     nop
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    nop
    sb $v0, 0x52($v1)
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    nop
    lbu $a0, 0x52($v1)
    nop
    sltiu $v0, $a0, 0x40
    beq $v0, $zero, .L800AC6C4
     andi $a1, $s0, 0xFFFF
    jal CallEntityScript
     addiu $a1, $a1, -0x204
    j .L800AC6E4
     ori $s1, $zero, 0x1
.L800AC6C4:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    andi $a0, $s0, 0xFFFF
    lbu $v0, 0x50($v0)
    addiu $a0, $a0, -0x204
    jal CallCommonEntityScript
     sb $v0, 0x52($v1)
    ori $s1, $zero, 0x1
.L800AC6E4:
    addu $v0, $s1, $zero
.L800AC6E8:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800AC700 RunScriptCommand
# WHAT IT DOES: Does a command of a script.
# HOW: The values it needs are on the stack, the last one first. Most commands work on the current model. Those
#      that wait for something put the script back on themselves. Error 67 without a current model.
# Entry: the command, 768 and up. Exit: 1 when the script gives way in this frame, 0 when it goes on.
.section .text.RunScriptCommand, "ax", @progbits
.globl RunScriptCommand
RunScriptCommand:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    addiu $sp, $sp, -0x40
    sw $s0, 0x30($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x3C($sp)
    sw $s2, 0x38($sp)
    bne $v0, $zero, .L800AC72C
     sw $s1, 0x34($sp)
    jal ReportWorldError
     ori $a0, $zero, 0x43
.L800AC72C:
    andi $v0, $s0, 0xFFFF
    addiu $v1, $v0, -0x300
    sltiu $v0, $v1, 0x56
    beq $v0, $zero, .L800AD61C
     sll $v0, $v1, 2
    lui $at, %hi(D_800A05F0)
    addiu $at, $at, %lo(D_800A05F0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800AC75C:
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    jal SelectEntityByModel
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal AddWorldEntity
     nop
    jal SetActiveEntityModel
     addu $a0, $s0, $zero
    addu $a0, $s0, $zero
    jal CallEntityScript
     addu $a1, $zero, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AC79C:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lbu $a0, 0x50($v0)
    jal PushBoardedModel
     nop
    lui $s1, %hi(current_unit)
    lw $s1, %lo(current_unit)($s1)
    jal DetachWorldEntity
     addu $a0, $s1, $zero
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    jal SelectEntityByModel
     addu $a0, $s0, $zero
    bne $v0, $zero, .L800AC7F0
     nop
    jal AddWorldEntity
     nop
    jal SetActiveEntityModel
     addu $a0, $s0, $zero
.L800AC7F0:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    sw $s1, 0x8($v1)
    ori $v0, $v0, 0x2
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800AC810:
    jal MakeActiveEntityPlayer
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lh $a0, 0x40($v0)
    jal SetWorldWalkAngle
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AC838:
    jal PopScriptValue
     nop
    jal SelectEntityByModel
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AC850:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    j .L800AD61C
     sb $v0, 0x50($v1)
.L800AC868:
    jal PopScriptValue
     nop
    addu $a0, $v0, $zero
    jal SetWorldPlayerControl
     ori $a1, $zero, 0x3
    j .L800AD620
     addu $v0, $zero, $zero
.L800AC884:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sb $v0, 0x55($v1)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x40
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800AC8BC:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sb $v0, 0x55($v1)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xBF
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800AC8F4:
    jal PopScriptValue
     nop
    sll $v0, $v0, 4
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    andi $v0, $v0, 0xFF0
    sh $v0, 0x40($a0)
    bne $a0, $v1, .L800AD61C
     sh $v0, 0x4C($a0)
    lh $a0, 0x40($a0)
    jal SetWorldWalkAngle
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AC934:
    jal PopScriptValue
     nop
    sll $v0, $v0, 4
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    andi $v0, $v0, 0xFFF
    j .L800AD61C
     sh $v0, 0x4C($v1)
.L800AC954:
    lui $s1, %hi(current_unit)
    lw $s1, %lo(current_unit)($s1)
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800ACBC8
     sll $s0, $v0, 4
    jal PopScriptValue
     nop
    jal SelectEntityByModel
     addu $a0, $v0, $zero
    beq $v0, $zero, .L800ACBC8
     addiu $a0, $s1, 0xC
    lui $a1, %hi(current_unit)
    lw $a1, %lo(current_unit)($a1)
    jal GetAngleToWorldPoint
     addiu $a1, $a1, 0xC
    addu $v0, $v0, $s0
    j .L800ACBC8
     sh $v0, 0x40($s1)
.L800AC9AC:
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    sltiu $v0, $s0, 0x3
    beq $v0, $zero, .L800AD61C
     sll $v0, $s0, 4
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lw $a0, 0xC($v1)
    lw $a1, 0x10($v1)
    lw $a2, 0x14($v1)
    lw $a3, 0x18($v1)
    lui $at, %hi(script_places)
    addiu $at, $at, %lo(script_places)
    addu $at, $at, $v0
    sw $a0, 0x0($at)
    lui $at, %hi(D_8010ADF8)
    addiu $at, $at, %lo(D_8010ADF8)
    addu $at, $at, $v0
    sw $a1, 0x0($at)
    lui $at, %hi(D_8010ADFC)
    addiu $at, $at, %lo(D_8010ADFC)
    addu $at, $at, $v0
    sw $a2, 0x0($at)
    lui $at, %hi(D_8010AE00)
    addiu $at, $at, %lo(D_8010AE00)
    addu $at, $at, $v0
    sw $a3, 0x0($at)
    lui $at, %hi(D_8010ADF8)
    addiu $at, $at, %lo(D_8010ADF8)
    addu $at, $at, $v0
    sw $zero, 0x0($at)
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACA38:
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    sltiu $v0, $s0, 0x3
    beq $v0, $zero, .L800AD61C
     sll $v0, $s0, 4
    lui $a1, %hi(script_places)
    addiu $a1, $a1, %lo(script_places)
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addu $a1, $v0, $a1
    jal GetAngleToWorldPoint
     addiu $a0, $a0, 0xC
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sh $v0, 0x40($v1)
    j .L800AD61C
     sh $v0, 0x4C($v1)
.L800ACA84:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    lui $a2, %hi(current_unit)
    lw $a2, %lo(current_unit)($a2)
    sll $v0, $v0, 13
    lw $v1, 0xC($a2)
    lw $a0, 0x14($a2)
    andi $v1, $v1, 0x1FFF
    or $v0, $v0, $v1
    andi $a0, $a0, 0x1FFF
    sw $v0, 0xC($a2)
    j .L800ACAFC
     sll $v0, $s1, 13
.L800ACAC0:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addiu $a1, $zero, -0x2000
    lui $a2, %hi(current_unit)
    lw $a2, %lo(current_unit)($a2)
    andi $v0, $v0, 0x1FFF
    lw $v1, 0xC($a2)
    lw $a0, 0x14($a2)
    and $v1, $v1, $a1
    or $v0, $v0, $v1
    and $a0, $a0, $a1
    sw $v0, 0xC($a2)
    andi $v0, $s1, 0x1FFF
.L800ACAFC:
    lw $a1, 0xC($a2)
    lw $v1, 0x1C($a2)
    or $a0, $v0, $a0
    bne $a1, $v1, .L800ACB20
     sw $a0, 0x14($a2)
    lw $v0, 0x24($a2)
    nop
    beq $a0, $v0, .L800AD620
     addu $v0, $zero, $zero
.L800ACB20:
    lbu $v0, 0x51($a2)
    nop
    ori $v0, $v0, 0x1
    j .L800AD61C
     sb $v0, 0x51($a2)
.L800ACB34:
    lui $s1, %hi(current_unit)
    lw $s1, %lo(current_unit)($s1)
    nop
    beq $s1, $zero, .L800ACBC8
     nop
    jal PopScriptValue
     nop
    jal SelectEntityByModel
     addu $a0, $v0, $zero
    beq $v0, $zero, .L800ACBC8
     nop
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v1, 0xC($v0)
    lw $a0, 0x10($v0)
    lw $a1, 0x14($v0)
    lw $a2, 0x18($v0)
    sw $v1, 0xC($s1)
    sw $a0, 0x10($s1)
    sw $a1, 0x14($s1)
    sw $a2, 0x18($s1)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v1, 0x1C($v0)
    lw $a0, 0x20($v0)
    lw $a1, 0x24($v0)
    lw $a2, 0x28($v0)
    sw $v1, 0x1C($s1)
    sw $a0, 0x20($s1)
    sw $a1, 0x24($s1)
    sw $a2, 0x28($s1)
    lbu $v0, 0x51($s1)
    nop
    ori $v0, $v0, 0x1
    sb $v0, 0x51($s1)
.L800ACBC8:
    lui $at, %hi(current_unit)
    sw $s1, %lo(current_unit)($at)
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACBD8:
    jal PopScriptValue
     nop
    beq $v0, $zero, .L800ACC00
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    j .L800ACC18
     andi $v0, $v0, 0xDF
.L800ACC00:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x20
.L800ACC18:
    jal PopScriptValue
     sb $v0, 0x51($v1)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sb $v0, 0x5D($v1)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    j .L800AD61C
     sb $zero, 0x53($v0)
.L800ACC40:
    lui $a0, %hi(script_return_place)
    addiu $a0, $a0, %lo(script_return_place)
    jal PlacePlayerEntityAtRest
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACC58:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    j .L800AD61C
     sb $v0, 0x5C($v1)
.L800ACC70:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    j .L800AD61C
     sh $v0, 0x44($v1)
.L800ACC88:
    jal PopScriptValue
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sb $v0, 0x5F($v1)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x80
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800ACCC0:
    jal PopScriptValue
     nop
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    nop
    lbu $v1, 0x51($a0)
    sw $v0, 0x10($a0)
    ori $v1, $v1, 0x80
    j .L800AD61C
     sb $v1, 0x51($a0)
.L800ACCE8:
    jal RestoreActiveEntityPosition
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACCF8:
    jal CanPlayerBoardActiveEntity
     nop
    beq $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal UpdateWorldBoarding
     ori $a0, $zero, 0x1
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACD18:
    jal RemoveActiveWorldEntity
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACD28:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xF7
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800ACD48:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x8
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800ACD68:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal StartWorldFadeIn
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACD8C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal StartWorldFadeOut
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACDB0:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal SelectWorldPoint
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACDD4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal SetWorldPointMesh
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACDF8:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal SetWorldPointOffset
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACE1C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s2, $v0, $zero
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    addu $a1, $s1, $zero
    jal SetWorldPointLight
     addu $a2, $s2, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACE4C:
    jal PopScriptValue
     nop
    jal SetWorldPointRadius
     addu $a0, $v0, $zero
    jal PopScriptValue
     nop
    jal SetWorldPointFadeRange
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACE74:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s2, $v0, $zero
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    addu $a1, $s1, $zero
    jal SetWorldPointSkyTop
     addu $a2, $s2, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACEA4:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s2, $v0, $zero
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    addu $a1, $s1, $zero
    jal SetWorldPointSkyBottom
     addu $a2, $s2, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACED4:
    jal PopScriptValue
     nop
    jal SetWorldCameraMode
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACEEC:
    jal PopScriptValue
     nop
    jal SetWorldViewAngleTarget
     sll $a0, $v0, 4
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF04:
    jal PopScriptValue
     nop
    jal SetWorldViewAngle
     sll $a0, $v0, 4
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF1C:
    jal PopScriptValue
     nop
    jal SetWorldViewTurnSpeed
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF34:
    jal PopScriptValue
     nop
    jal SetWorldViewPitchSpeed
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF4C:
    jal PopScriptValue
     nop
    jal SetWorldViewZoomSpeed
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF64:
    jal PopScriptValue
     nop
    jal SetWorldShake
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF7C:
    jal PopScriptValue
     nop
    jal PlayWorldSound
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACF94:
    jal StartMidgarZolom
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACFA4:
    jal SetWorldMusicChangeOn
     ori $a0, $zero, 0x1
    jal PlayWorldMusic
     ori $a0, $zero, 0x4
    jal PopScriptValue
     nop
    jal StartWorldBattle
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACFCC:
    jal PopScriptValue
     nop
    jal StartWorldCountdown
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACFE4:
    jal PopScriptValue
     nop
    jal SetWorldEncountersOn
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800ACFFC:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    sll $v0, $v0, 8
    jal EnterFieldFromWorld
     or $a0, $v0, $s1
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD020:
    jal PopScriptValue
     nop
    jal LeaveWorldForField
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD038:
    jal PopScriptValue
     nop
    jal SetWorldMapOptions
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD050:
    jal PopScriptValue
     nop
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    j .L800AD61C
     sb $v0, 0x56($v1)
.L800AD068:
    jal TryWorldDismount
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD078:
    jal StartSubmarineRise
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD088:
    jal ReleasePlayerRider
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD098:
    jal PopScriptValue
     nop
    beq $v0, $zero, .L800AD0C8
     nop
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xEF
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800AD0C8:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x10
    j .L800AD61C
     sb $v0, 0x51($v1)
.L800AD0E8:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    ori $a0, $zero, 0x3
    ori $v0, $v0, 0x10
    jal SetChocoboPathStep
     sb $v0, 0x51($v1)
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD110:
    jal PopScriptValue
     nop
    jal AllowTinyBroncoFlight
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD128:
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    jal SetWorldChocoboColour
     addu $a0, $s0, $zero
    ori $a0, $zero, 0x13
    sll $a1, $s0, 16
    jal SetWorldModelColour
     sra $a1, $a1, 16
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD154:
    jal PopScriptValue
     nop
    ori $a0, $zero, 0xD
    addiu $v0, $v0, 0x5
    sll $v0, $v0, 16
    jal SetWorldModelColour
     sra $a1, $v0, 16
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD178:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal PopScriptValue
     nop
    addu $a0, $v0, $zero
    jal SelectWorldPoint
     addiu $a1, $zero, -0x1
    addiu $s0, $sp, 0x20
    jal GetActiveEntityPosition
     addu $a0, $s0, $zero
    jal GetSelectedPointAngle
     addu $a0, $s0, $zero
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    sh $v0, 0x3C($v1)
    sh $v0, 0x40($v1)
    sh $v0, 0x4C($v1)
    j .L800AD61C
     sh $zero, 0x3E($v1)
.L800AD1D4:
    jal PopScriptValue
     nop
    jal SetWorldChangeStage
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD1EC:
    jal PopScriptValue
     nop
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    jal StartWorldEntityEffect
     addu $a1, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD20C:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s2, $v0, $zero
    jal PopScriptValue
     addu $s1, $v0, $zero
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800AD61C
     addu $s0, $v0, $zero
    addu $a0, $s0, $zero
    lbu $a1, 0x50($v1)
    addu $a2, $s1, $zero
    jal SetWorldEffectTimer
     addu $a3, $s2, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD254:
    jal PopScriptValue
     nop
    jal StopWorldEffectTimer
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD26C:
    jal PopScriptValue
     nop
    jal SetMeteorShown
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD284:
    jal SetWorldMusicChangeOn
     ori $a0, $zero, 0x1
    jal PopScriptValue
     nop
    addu $s0, $v0, $zero
    jal PlayWorldMusic
     addu $a0, $s0, $zero
    beq $s0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal SetWorldMusicChangeOn
     addu $a0, $zero, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD2B8:
    jal PopScriptValue
     nop
    jal SetWorldMusicVolume
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD2D0:
    jal PopScriptValue
     nop
    jal PopScriptValue
     sh $v0, 0x1E($sp)
    jal PopScriptValue
     sh $v0, 0x1C($sp)
    jal PopScriptValue
     sh $v0, 0x1A($sp)
    addiu $a0, $sp, 0x18
    jal SetWorldMessageFrame
     sh $v0, 0x18($sp)
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD304:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s1, $v0, $zero
    addu $a0, $v0, $zero
    jal SetWorldMessageStyle
     addu $a1, $s1, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD328:
    jal PopScriptValue
     nop
    sll $v0, $v0, 16
    jal ShowWorldMessage
     sra $a0, $v0, 16
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD344:
    jal PopScriptValue
     nop
    jal PopScriptValue
     addu $s2, $v0, $zero
    jal PopScriptValue
     addu $s1, $v0, $zero
    sll $v0, $v0, 16
    sra $a0, $v0, 16
    sll $a1, $s1, 16
    sra $a1, $a1, 16
    sll $a2, $s2, 16
    jal AskWorldChoice
     sra $a2, $a2, 16
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD380:
    jal GetWorldChoice
     nop
    sll $v0, $v0, 16
    bgez $v0, .L800AD620
     addu $v0, $zero, $zero
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    j .L800AD524
     nop
.L800AD3B8:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal CloseWorldMessage
     nop
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    j .L800AD4F4
     addu $s0, $v0, $zero
.L800AD3E4:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal IsWorldMessageOpen
     nop
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    j .L800AD4F4
     addu $s0, $v0, $zero
.L800AD410:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    lui $v0, %hi(script_unit)
    lw $v0, %lo(script_unit)($v0)
    nop
    lbu $a0, 0x52($v0)
    lui $s1, %hi(current_unit)
    lw $s1, %lo(current_unit)($s1)
    jal SelectEntityByModel
     nop
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    lhu $v1, 0x46($s1)
    lbu $v0, 0x57($v0)
    lui $at, %hi(current_unit)
    sw $s1, %lo(current_unit)($at)
    sltu $s0, $zero, $v0
    addu $v0, $s0, $zero
    subu $v1, $v1, $v0
    j .L800AD620
     sh $v1, 0x46($s1)
.L800AD470:
    jal RequestChocoboPath
     nop
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD480:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD61C
     nop
    jal GetChocoboPathResult
     nop
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    sltiu $s0, $v0, 0x1
    lhu $v1, 0x46($a0)
    j .L800AD4F8
     addu $v0, $s0, $zero
.L800AD4B4:
    jal PopScriptValue
     nop
    jal PlaceChocoboOnPath
     addu $a0, $v0, $zero
    j .L800AD620
     addu $v0, $zero, $zero
.L800AD4CC:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD620
     addu $v0, $zero, $zero
    jal IsChocoboWalking
     nop
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    addu $s0, $v0, $zero
.L800AD4F4:
    lhu $v1, 0x46($a0)
.L800AD4F8:
    nop
    subu $v1, $v1, $v0
    j .L800AD620
     sh $v1, 0x46($a0)
.L800AD508:
    lui $v0, %hi(script_has_waited)
    lw $v0, %lo(script_has_waited)($v0)
    nop
    beq $v0, $zero, .L800AD53C
     nop
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
.L800AD524:
    nop
    lhu $v1, 0x46($a0)
    ori $v0, $zero, 0x1
    addiu $v1, $v1, -0x1
    j .L800AD620
     sh $v1, 0x46($a0)
.L800AD53C:
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    nop
    lbu $v0, 0x56($v1)
    nop
    addiu $v0, $v0, -0x1
    sb $v0, 0x56($v1)
    andi $v0, $v0, 0xFF
    beq $v0, $zero, .L800AD584
     ori $v0, $zero, 0x1
    lui $v1, %hi(script_unit)
    lw $v1, %lo(script_unit)($v1)
    nop
    lhu $v0, 0x46($v1)
    nop
    addiu $v0, $v0, -0x1
    j .L800AD58C
     sh $v0, 0x46($v1)
.L800AD584:
    lui $at, %hi(script_has_waited)
    sw $v0, %lo(script_has_waited)($at)
.L800AD58C:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    sh $zero, 0x12($sp)
    sh $zero, 0x10($sp)
    lbu $v0, 0x51($a0)
    lbu $v1, 0x55($a0)
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L800AD5B4
     nop
    sll $v1, $v1, 4
.L800AD5B4:
    sh $v1, 0x14($sp)
    lh $a1, 0x4C($a0)
    jal RotateWorldOffset
     addiu $a0, $sp, 0x10
    lh $a0, 0x10($sp)
    lh $a1, 0x14($sp)
    jal MoveActiveEntity
     nop
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    nop
    lbu $v0, 0x5C($a0)
    lhu $v1, 0x44($a0)
    sll $v0, $v0, 24
    sra $v0, $v0, 24
    subu $v1, $v1, $v0
    lb $v0, 0x5F($a0)
    sh $v1, 0x44($a0)
    lw $v1, 0x10($a0)
    lui $a1, %hi(script_unit)
    lw $a1, %lo(script_unit)($a1)
    addu $v0, $v0, $v1
    sw $v0, 0x10($a0)
    lbu $v0, 0x56($a1)
    j .L800AD620
     sltu $v0, $zero, $v0
.L800AD61C:
    addu $v0, $zero, $zero
.L800AD620:
    lw $ra, 0x3C($sp)
    lw $s2, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @table world 800A05F0 D_800A05F0
.section .rodata.D_800A05F0, "a", @progbits
.globl D_800A05F0
D_800A05F0:
    .word .L800AC75C
    .word .L800AD61C
    .word .L800AC810
    .word .L800AC8BC
    .word .L800AC8F4
    .word .L800AD050
    .word .L800AD508
    .word .L800AC868
    .word .L800ACA84
    .word .L800ACAC0
    .word .L800ACC58
    .word .L800ACC70
    .word .L800ACCF8
    .word .L800ACCE8
    .word .L800ACBD8
    .word .L800AD61C
    .word .L800ACDB0
    .word .L800ACDD4
    .word .L800ACDF8
    .word .L800ACE1C
    .word .L800ACE4C
    .word .L800ACE74
    .word .L800ACEA4
    .word .L800ACFA4
    .word .L800ACFFC
    .word .L800AD038
    .word .L800ACD18
    .word .L800AD61C
    .word .L800ACED4
    .word .L800ACF7C
    .word .L800ACEEC
    .word .L800ACF1C
    .word .L800ACF94
    .word .L800AD178
    .word .L800AD61C
    .word .L800AD61C
    .word .L800AD2D0
    .word .L800AD328
    .word .L800AD344
    .word .L800AD380
    .word .L800AC934
    .word .L800ACF34
    .word .L800ACF4C
    .word .L800ACFE4
    .word .L800AD304
    .word .L800AD3B8
    .word .L800AD3E4
    .word .L800ACF04
    .word .L800AC838
    .word .L800AD068
    .word .L800AD0E8
    .word .L800AC954
    .word .L800AD410
    .word .L800AD088
    .word .L800AC884
    .word .L800AD110
    .word .L800ACD28
    .word .L800ACD48
    .word .L800ACC88
    .word .L800ACD8C
    .word .L800AD078
    .word .L800AD020
    .word .L800AD284
    .word .L800AD470
    .word .L800AD4B4
    .word .L800AD480
    .word .L800AD4CC
    .word .L800AC79C
    .word .L800AC9AC
    .word .L800ACA38
    .word .L800AC850
    .word .L800ACB34
    .word .L800ACD68
    .word .L800AD1D4
    .word .L800AD1EC
    .word .L800AD128
    .word .L800AD154
    .word .L800AD20C
    .word .L800AD254
    .word .L800ACCC0
    .word .L800AD26C
    .word .L800AD2B8
    .word .L800ACF64
    .word .L800ACC40
    .word .L800AD098
    .word .L800ACFCC

# @routine world 800AD63C RunEntityScript
# WHAT IT DOES: Runs the script of a model for one frame and turns the model.
# HOW: Takes words and does them until one gives way. Then, when the model has run into another and the map lets
#      it, starts script 3 of that one, or script 4 while button 0x20 is held.
# Entry: the model, which is also the current one. Exit: nothing.
.section .text.RunEntityScript, "ax", @progbits
.globl RunEntityScript
RunEntityScript:
    lui $v0, %hi(script_unit)
    lw $v0, %lo(script_unit)($v0)
    addiu $sp, $sp, -0x20
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
    lh $v0, 0x46($v0)
    lui $at, %hi(script_has_waited)
    sw $zero, %lo(script_has_waited)($at)
    beq $v0, $zero, .L800AD704
     addu $s1, $a0, $zero
    addu $s0, $zero, $zero
.L800AD66C:
    lui $a0, %hi(script_unit)
    lw $a0, %lo(script_unit)($a0)
    nop
    lhu $v0, 0x46($a0)
    nop
    addiu $v1, $v0, 0x1
    sll $v0, $v0, 16
    sh $v1, 0x46($a0)
    lui $v1, %hi(script_code)
    lw $v1, %lo(script_code)($v1)
    sra $v0, $v0, 15
    addu $v0, $v0, $v1
    lhu $a0, 0x0($v0)
    nop
    sltiu $v0, $a0, 0x100
    beq $v0, $zero, .L800AD6C0
     sltiu $v0, $a0, 0x200
    jal RunScriptOperator
     nop
    j .L800AD6FC
     nop
.L800AD6C0:
    beq $v0, $zero, .L800AD6D8
     sltiu $v0, $a0, 0x300
    jal PushScriptValue
     nop
    j .L800AD6FC
     nop
.L800AD6D8:
    beq $v0, $zero, .L800AD6F0
     nop
    jal RunScriptJump
     nop
    j .L800AD6FC
     addu $s0, $v0, $zero
.L800AD6F0:
    jal RunScriptCommand
     nop
    addu $s0, $v0, $zero
.L800AD6FC:
    beq $s0, $zero, .L800AD66C
     nop
.L800AD704:
    lh $a0, 0x40($s1)
    jal EaseActiveEntityTurn
     nop
    lw $v0, 0x4($s1)
    nop
    beq $v0, $zero, .L800AD770
     nop
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    nop
    bne $v0, $zero, .L800AD770
     nop
    jal HasWorldPlayerControl
     nop
    beq $v0, $zero, .L800AD770
     nop
    jal PadReadInOwnOrder
     nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L800AD75C
     ori $a1, $zero, 0x3
    ori $a1, $zero, 0x4
.L800AD75C:
    lw $v0, 0x4($s1)
    nop
    lbu $a0, 0x50($v0)
    jal CallEntityScript
     nop
.L800AD770:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800AD788 RunWorldScripts
# WHAT IT DOES: Runs all scripts of the world map for one frame.
# HOW: First the map's own, then that of each model in the list.
# Entry: nothing. Exit: nothing.
.section .text.RunWorldScripts, "ax", @progbits
.globl RunWorldScripts
RunWorldScripts:
    addiu $sp, $sp, -0x18
    lui $a0, %hi(map_script_unit)
    addiu $a0, $a0, %lo(map_script_unit)
    sw $ra, 0x14($sp)
    sw $s0, 0x10($sp)
    lui $at, %hi(script_unit)
    sw $a0, %lo(script_unit)($at)
    lui $at, %hi(current_unit)
    sw $a0, %lo(current_unit)($at)
    jal RunEntityScript
     nop
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AD7F0
     nop
.L800AD7C8:
    lui $at, %hi(current_unit)
    sw $s0, %lo(current_unit)($at)
    lui $at, %hi(script_unit)
    sw $s0, %lo(script_unit)($at)
    jal RunEntityScript
     addu $a0, $s0, $zero
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AD7C8
     nop
.L800AD7F0:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AD804 CallTerrainScript
# WHAT IT DOES: Starts the script of the ground when the player comes on it.
# HOW: The player's model must stand on the ground; kind 13 may be up to 500 above it. The script starts once
#      for each stay on the same number. Number 7 also stops every kind but 13 there.
# Entry: nothing. Exit: nothing.
.section .text.CallTerrainScript, "ax", @progbits
.globl CallTerrainScript
CallTerrainScript:
    lui $v0, %hi(script_first_runs)
    lw $v0, %lo(script_first_runs)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    bne $v0, $zero, .L800AD914
     sw $s0, 0x10($sp)
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lbu $v0, 0x51($v0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800AD914
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    beq $v0, $zero, .L800AD87C
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lh $v1, 0x42($v0)
    lw $v0, 0x10($v0)
    nop
    subu $v0, $v0, $v1
    slti $v0, $v0, 0x1F4
    beq $v0, $zero, .L800AD914
     nop
    j .L800AD89C
     nop
.L800AD87C:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lbu $v0, 0x51($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AD914
     nop
.L800AD89C:
    jal GetPlayerGroundTrigger
     nop
    addu $s0, $v0, $zero
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800AD90C
     nop
    lui $v0, %hi(script_last_ground)
    lh $v0, %lo(script_last_ground)($v0)
    nop
    beq $v0, $s0, .L800AD8E0
     addiu $a0, $s0, -0x3
    lui $at, %hi(script_last_ground)
    sh $s0, %lo(script_last_ground)($at)
    sll $a0, $a0, 16
    sra $a0, $a0, 16
    jal CallMeshScript
     addu $a1, $zero, $zero
.L800AD8E0:
    ori $v0, $zero, 0x7
    bne $s0, $v0, .L800AD914
     nop
    jal IsPlayerModelInMask
     ori $a0, $zero, 0x2000
    bne $v0, $zero, .L800AD914
     nop
    jal RestorePlayerEntityPosition
     nop
    j .L800AD914
     nop
.L800AD90C:
    lui $at, %hi(script_last_ground)
    sh $zero, %lo(script_last_ground)($at)
.L800AD914:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AD928 AreWorldScriptsRunning
# WHAT IT DOES: Says whether any script of the world map still runs.
# HOW: Looks at the map's own record, then at the models up to the first that runs one.
# Entry: nothing. Exit: 1 or 0.
.section .text.AreWorldScriptsRunning, "ax", @progbits
.globl AreWorldScriptsRunning
AreWorldScriptsRunning:
    lui $v0, %hi(D_80109DBA)
    lh $v0, %lo(D_80109DBA)($v0)
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    nop
    beq $v1, $zero, .L800AD968
     sltu $a0, $zero, $v0
    bne $a0, $zero, .L800AD968
     nop
.L800AD94C:
    lh $v0, 0x46($v1)
    lw $v1, 0x0($v1)
    sltu $v0, $zero, $v0
    beq $v1, $zero, .L800AD968
     or $a0, $a0, $v0
    beq $a0, $zero, .L800AD94C
     nop
.L800AD968:
    jr $ra
     addu $v0, $a0, $zero

# @routine world 800AD970 SaveWorldEntityPlace
# WHAT IT DOES: Writes the place of a model to the save data.
# HOW: A table gives the entry of its kind; 9 there means it is not kept. Packs the place, the kind, the
#      height and the angle into two words.
# Entry: the model. Exit: nothing.
.section .text.SaveWorldEntityPlace, "ax", @progbits
.globl SaveWorldEntityPlace
SaveWorldEntityPlace:
    addu $a3, $a0, $zero
    lbu $t0, 0x50($a3)
    nop
    lui $at, %hi(unit_kept_entry)
    addiu $at, $at, %lo(unit_kept_entry)
    addu $at, $at, $t0
    lbu $a1, 0x0($at)
    nop
    sltiu $v0, $a1, 0x6
    beq $v0, $zero, .L800ADA00
     lui $a0, 0x7
    ori $a0, $a0, 0xFFFF
    lui $a2, 0x3
    ori $a2, $a2, 0xFFFF
    sll $a1, $a1, 3
    lui $v0, %hi(kept_places)
    lw $v0, %lo(kept_places)($v0)
    lw $v1, 0x1C($a3)
    addu $a1, $a1, $v0
    and $v1, $v1, $a0
    sll $a0, $t0, 19
    lui $v0, 0xF8
    and $a0, $a0, $v0
    or $v1, $v1, $a0
    lh $v0, 0x40($a3)
    lui $a0, 0xFF00
    sll $v0, $v0, 20
    and $v0, $v0, $a0
    or $v1, $v1, $v0
    sw $v1, 0x0($a1)
    lw $v1, 0x24($a3)
    lw $v0, 0x20($a3)
    and $v1, $v1, $a2
    sll $v0, $v0, 18
    or $v1, $v1, $v0
    sw $v1, 0x4($a1)
.L800ADA00:
    jr $ra
     nop

# @routine world 800ADA08 SaveWorldEntityPlaces
# WHAT IT DOES: Writes the places of all models to the save data.
# HOW: Leaves out the hidden ones.
# Entry: nothing. Exit: nothing.
.section .text.SaveWorldEntityPlaces, "ax", @progbits
.globl SaveWorldEntityPlaces
SaveWorldEntityPlaces:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800ADA50
     sw $ra, 0x14($sp)
.L800ADA24:
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x8
    bne $v0, $zero, .L800ADA40
     nop
    jal SaveWorldEntityPlace
     addu $a0, $s0, $zero
.L800ADA40:
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800ADA24
     nop
.L800ADA50:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800ADA64 RestoreWorldEntityPlace
# WHAT IT DOES: Brings a model to the place the save data keeps for its kind.
# HOW: Finds the entry by the kind and unpacks it. The model stays when there is none.
# Entry: the model. Exit: nothing.
.section .text.RestoreWorldEntityPlace, "ax", @progbits
.globl RestoreWorldEntityPlace
RestoreWorldEntityPlace:
    lui $a1, %hi(kept_places)
    lw $a1, %lo(kept_places)($a1)
    nop
    addiu $v1, $a1, 0x30
    sltu $v0, $a1, $v1
    beq $v0, $zero, .L800ADB28
     nop
    lbu $a2, 0x50($a0)
.L800ADA84:
    lw $v0, 0x0($a1)
    nop
    sra $v0, $v0, 19
    andi $v0, $v0, 0x1F
    beq $v0, $a2, .L800ADAAC
     nop
    addiu $a1, $a1, 0x8
    sltu $v0, $a1, $v1
    bne $v0, $zero, .L800ADA84
     nop
.L800ADAAC:
    lui $v0, %hi(kept_places)
    lw $v0, %lo(kept_places)($v0)
    nop
    addiu $v0, $v0, 0x30
    sltu $v0, $a1, $v0
    beq $v0, $zero, .L800ADB28
     nop
    beq $a0, $zero, .L800ADB28
     lui $v1, 0x7
    lw $v0, 0x0($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x1C($a0)
    sw $v0, 0xC($a0)
    lw $v0, 0x4($a1)
    lui $v1, 0x3
    sra $v0, $v0, 18
    sw $v0, 0x20($a0)
    sw $v0, 0x10($a0)
    lw $v0, 0x4($a1)
    ori $v1, $v1, 0xFFFF
    and $v0, $v0, $v1
    sw $v0, 0x24($a0)
    sw $v0, 0x14($a0)
    lw $v0, 0x0($a1)
    sh $zero, 0x3E($a0)
    sra $v0, $v0, 20
    andi $v0, $v0, 0xFF0
    sh $v0, 0x40($a0)
    sh $v0, 0x3C($a0)
    sh $v0, 0x4C($a0)
.L800ADB28:
    jr $ra
     nop

# @routine world 800ADB30 NotePartyChangeModels
# WHAT IT DOES: Says for the scripts which bits of a set have gone and which have come.
# HOW: Up to two of each, as the bit's number and 32. Bit 6 is looked at first. 0 stands for none.
# Entry: the set before, the set now. Exit: the four numbers of the scripts are set.
.section .text.NotePartyChangeModels, "ax", @progbits
.globl NotePartyChangeModels
NotePartyChangeModels:
    nor $v0, $zero, $a1
    and $a2, $a0, $v0
    addu $a3, $zero, $zero
    lui $v1, %hi(script_bits_gone)
    addiu $v1, $v1, %lo(script_bits_gone)
    ori $t1, $zero, 0x40
    andi $v0, $a2, 0x40
    lui $at, %hi(D_8010AE28)
    sw $zero, %lo(D_8010AE28)($at)
    lui $at, %hi(script_bits_come)
    sw $zero, %lo(script_bits_come)($at)
    lui $at, %hi(D_8010AE30)
    sw $zero, %lo(D_8010AE30)($at)
    beq $v0, $zero, .L800ADB80
     sw $zero, 0x0($v1)
    ori $v0, $zero, 0x26
    sw $v0, 0x0($v1)
    ori $a3, $zero, 0x1
    addiu $v0, $zero, -0x41
    and $a2, $a2, $v0
.L800ADB80:
    sltiu $v0, $a3, 0x2
    beq $v0, $zero, .L800ADBC0
     addu $t0, $zero, $zero
    sll $v0, $a3, 2
    addu $v1, $v0, $v1
.L800ADB94:
    beq $a2, $zero, .L800ADBC0
     andi $v0, $a2, 0x1
    beq $v0, $zero, .L800ADBB4
     srl $a2, $a2, 1
    addiu $v0, $t0, 0x20
    sw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a3, $a3, 0x1
.L800ADBB4:
    sltiu $v0, $a3, 0x2
    bne $v0, $zero, .L800ADB94
     addiu $t0, $t0, 0x1
.L800ADBC0:
    nor $v0, $zero, $a0
    and $a2, $v0, $a1
    and $v0, $a2, $t1
    beq $v0, $zero, .L800ADBEC
     addu $a3, $zero, $zero
    ori $v0, $zero, 0x26
    lui $at, %hi(script_bits_come)
    sw $v0, %lo(script_bits_come)($at)
    ori $a3, $zero, 0x1
    nor $v0, $zero, $t1
    and $a2, $a2, $v0
.L800ADBEC:
    sltiu $v0, $a3, 0x2
    beq $v0, $zero, .L800ADC34
     addu $t0, $zero, $zero
    lui $v1, %hi(script_bits_come)
    addiu $v1, $v1, %lo(script_bits_come)
    sll $v0, $a3, 2
    addu $v1, $v0, $v1
.L800ADC08:
    beq $a2, $zero, .L800ADC34
     andi $v0, $a2, 0x1
    beq $v0, $zero, .L800ADC28
     srl $a2, $a2, 1
    addiu $v0, $t0, 0x20
    sw $v0, 0x0($v1)
    addiu $v1, $v1, 0x4
    addiu $a3, $a3, 0x1
.L800ADC28:
    sltiu $v0, $a3, 0x2
    bne $v0, $zero, .L800ADC08
     addiu $t0, $t0, 0x1
.L800ADC34:
    jr $ra
     nop

# @routine world 800ADC3C SetScriptReturnPlace
# WHAT IT DOES: Keeps the place a script can bring the player to.
# HOW: Copies it to script_return_place, which command 851 reads.
# Entry: the place. Exit: nothing.
.section .text.SetScriptReturnPlace, "ax", @progbits
.globl SetScriptReturnPlace
SetScriptReturnPlace:
    lui $a2, %hi(script_return_place)
    addiu $a2, $a2, %lo(script_return_place)
    lw $v0, 0x0($a0)
    lw $v1, 0x4($a0)
    lw $a1, 0x8($a0)
    sw $v0, 0x0($a2)
    sw $v1, 0x4($a2)
    sw $a1, 0x8($a2)
    lw $v0, 0xC($a0)
    nop
    sw $v0, 0xC($a2)
    jr $ra
     nop
