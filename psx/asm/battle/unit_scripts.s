# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800A5FB0 FindAiScript
# WHAT IT DOES: Finds the script an owner has for an event.
# HOW: A block of scripts begins with a table of its owners; each owner has a table of its events. 0xFFFF
#      in either means there is none.
# Entry: the block, the owner or -1, the event. Exit: the script or NULL.
.section .text.FindAiScript, "ax", @progbits
.globl FindAiScript
FindAiScript:
    addiu $v0, $zero, -0x1
    beq $a1, $v0, .L800A5FF8
     addu $v1, $zero, $zero
    sll $v0, $a1, 1
    addu $v0, $v0, $a0
    lhu $a1, 0x0($v0)
    ori $a3, $zero, 0xFFFF
    beq $a1, $a3, .L800A5FF8
     nop
    andi $v0, $a1, 0xFFFE
    addu $a0, $a0, $v0
    sll $v0, $a2, 1
    addu $v0, $v0, $a0
    lhu $a1, 0x0($v0)
    nop
    beq $a1, $a3, .L800A5FF8
     nop
    addu $v1, $a0, $a1
.L800A5FF8:
    jr $ra
     addu $v0, $v1, $zero

# @routine battle 800A6000 RunActorAiScript
# WHAT IT DOES: Runs a unit's script for an event.
# HOW: Notes the event for the scene's scripts. An enemy's script comes from the scene, a party member's
#      from the block of character scripts, where another set may have been chosen for the character. A size
#      or an animation for being hit that the script has changed is put into the show.
# Entry: the unit, the event, how the result is queued. Exit: nothing.
.section .text.RunActorAiScript, "ax", @progbits
.globl RunActorAiScript
RunActorAiScript:
    addiu $sp, $sp, -0x60
    sw $s2, 0x50($sp)
    addu $s2, $a0, $zero
    addu $a3, $a1, $zero
    sw $s4, 0x58($sp)
    addu $s4, $a2, $zero
    sw $s1, 0x4C($sp)
    addu $s1, $zero, $zero
    sw $s3, 0x54($sp)
    addiu $s3, $zero, -0x1
    lui $a0, %hi(D_800F7DBC)
    addiu $a0, $a0, %lo(D_800F7DBC)
    ori $v0, $zero, 0x1
    sw $ra, 0x5C($sp)
    sw $s0, 0x48($sp)
    lhu $v1, 0x0($a0)
    sllv $v0, $v0, $a3
    or $v1, $v1, $v0
    slti $v0, $s2, 0x4
    bne $v0, $zero, .L800A6070
     sh $v1, 0x0($a0)
    addiu $v0, $s2, -0x4
    sll $v0, $v0, 4
    lui $at, %hi(D_80163658)
    addu $at, $at, $v0
    lh $a1, %lo(D_80163658)($at)
    j .L800A60BC
     addiu $a0, $a0, -0x1018
.L800A6070:
    slti $v0, $s2, 0x3
    beq $v0, $zero, .L800A60C8
     sll $v0, $s2, 4
    lui $at, %hi(shown_actors)
    addu $at, $at, $v0
    lb $s3, %lo(shown_actors)($at)
    addiu $v0, $zero, -0x1
    beq $s3, $v0, .L800A60B0
     ori $v0, $zero, 0xFF
    lui $at, %hi(characterAiScriptSets)
    addu $at, $at, $s3
    lbu $v1, %lo(characterAiScriptSets)($at)
    nop
    beq $v1, $v0, .L800A60B0
     nop
    addu $s3, $v1, $zero
.L800A60B0:
    lui $a0, %hi(characterAiScripts)
    addiu $a0, $a0, %lo(characterAiScripts)
    addu $a1, $s3, $zero
.L800A60BC:
    jal FindAiScript
     addu $a2, $a3, $zero
    addu $s1, $v0, $zero
.L800A60C8:
    beq $s1, $zero, .L800A61B0
     addu $s0, $zero, $zero
    addiu $a0, $sp, 0x10
    addu $v1, $zero, $zero
.L800A60D8:
    lui $at, %hi(D_800F83F3)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F83F3)($at)
    nop
    sb $v0, 0x0($a0)
    lui $at, %hi(D_800F83F0)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F83F0)($at)
    addiu $s0, $s0, 0x1
    sb $v0, 0x1($a0)
    lui $at, %hi(D_800F83F1)
    addu $at, $at, $v1
    lbu $v0, %lo(D_800F83F1)($at)
    addiu $v1, $v1, 0x68
    sb $v0, 0x2($a0)
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A60D8
     addiu $a0, $a0, 0x5
    addu $a0, $s2, $zero
    jal SetAiActor
     addu $a1, $s4, $zero
    addu $a0, $s2, $zero
    addu $a1, $s1, $zero
    jal RunAiBytecode
     addu $a2, $s3, $zero
    addu $s0, $zero, $zero
    addu $s2, $zero, $zero
    addu $s3, $zero, $zero
.L800A6148:
    addiu $v0, $sp, 0x10
    addu $s1, $v0, $s3
    lbu $v0, 0x0($s1)
    lui $at, %hi(D_800F83F3)
    addu $at, $at, $s2
    lbu $a2, %lo(D_800F83F3)($at)
    nop
    beq $v0, $a2, .L800A6178
     addu $a0, $s0, $zero
    ori $a1, $zero, 0x4
    jal QueueAnimNote
     ori $a3, $zero, 0x10
.L800A6178:
    lbu $a1, 0x2($s1)
    lui $at, %hi(D_800F83F1)
    addu $at, $at, $s2
    lbu $a2, %lo(D_800F83F1)($at)
    nop
    beq $a1, $a2, .L800A619C
     addu $a0, $s0, $zero
    jal ReplaceTargetReaction
     addu $a3, $zero, $zero
.L800A619C:
    addiu $s2, $s2, 0x68
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800A6148
     addiu $s3, $s3, 0x5
.L800A61B0:
    lw $ra, 0x5C($sp)
    lw $s4, 0x58($sp)
    lw $s3, 0x54($sp)
    lw $s2, 0x50($sp)
    lw $s1, 0x4C($sp)
    lw $s0, 0x48($sp)
    addiu $sp, $sp, 0x60
    jr $ra
     nop

# @routine battle 800A61D4 RunFormationScripts
# WHAT IT DOES: Runs the scene's own scripts for the events that have happened.
# HOW: Each event has a bit, which is cleared. The scene has four sets of scripts, of which one is chosen.
# Entry: nothing. Exit: nothing.
.section .text.RunFormationScripts, "ax", @progbits
.globl RunFormationScripts
RunFormationScripts:
    addiu $sp, $sp, -0x20
    addiu $a0, $zero, -0x1
    addu $a1, $zero, $zero
    sw $ra, 0x18($sp)
    sw $s1, 0x14($sp)
    jal SetAiActor
     sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    lui $s1, %hi(D_800F7DBC)
    addiu $s1, $s1, %lo(D_800F7DBC)
.L800A61FC:
    lhu $v1, 0x0($s1)
    nop
    srav $v0, $v1, $s0
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A6250
     addiu $a0, $s1, -0x1218
    addu $a2, $s0, $zero
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s0
    nor $v0, $zero, $v0
    lui $a1, %hi(D_800F83CC)
    lhu $a1, %lo(D_800F83CC)($a1)
    and $v0, $v1, $v0
    sh $v0, 0x0($s1)
    jal FindAiScript
     andi $a1, $a1, 0x3
    beq $v0, $zero, .L800A6250
     ori $a0, $zero, 0x3
    addu $a1, $v0, $zero
    jal RunAiBytecode
     addiu $a2, $zero, -0x1
.L800A6250:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x8
    bne $v0, $zero, .L800A61FC
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800A6278 HandleActorDeath
# WHAT IT DOES: Does what follows a unit's death.
# HOW: An enemy is counted once for the party member that beat it. The first time, the unit's materia and
#      its script for death get their turn. When they have queued something, and nothing forbids it, the
#      unit is given a last action and stays on its feet until then.
# Entry: who did it, the unit, 1 when its hits need no change. Exit: nothing.
.section .text.HandleActorDeath, "ax", @progbits
.globl HandleActorDeath
HandleActorDeath:
    addiu $sp, $sp, -0x30
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s0, 0x10($sp)
    addu $s0, $a1, $zero
    sw $s5, 0x24($sp)
    addu $s5, $a2, $zero
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    slti $v0, $s0, 0x4
    sw $ra, 0x28($sp)
    sw $s4, 0x20($sp)
    bne $v0, $zero, .L800A6324
     sw $s2, 0x18($sp)
    sll $v0, $s0, 4
    addu $v0, $v0, $s0
    sll $a0, $v0, 2
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $a0
    lbu $v1, %lo(D_800F5BE1)($at)
    nop
    andi $v0, $v1, 0x20
    bne $v0, $zero, .L800A6328
     sll $v0, $s0, 1
    ori $v0, $v1, 0x20
    lui $at, %hi(D_800F5BE1)
    addu $at, $at, $a0
    sb $v0, %lo(D_800F5BE1)($at)
    slti $v0, $s1, 0x3
    beq $v0, $zero, .L800A6324
     sll $v0, $s1, 1
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    addu $v0, $v0, $s1
    sll $v0, $v0, 2
    lui $at, %hi(D_800F5E67)
    addu $at, $at, $v0
    lbu $v1, %lo(D_800F5E67)($at)
    nop
    addiu $v1, $v1, 0x1
    lui $at, %hi(D_800F5E67)
    addu $at, $at, $v0
    sb $v1, %lo(D_800F5E67)($at)
.L800A6324:
    sll $v0, $s0, 1
.L800A6328:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $s2, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s2
    lw $v1, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v1, 0x2000
    bne $v0, $zero, .L800A6430
     sll $v0, $s0, 1
    lui $s4, %hi(D_800F6B9B)
    lbu $s4, %lo(D_800F6B9B)($s4)
    ori $v0, $v1, 0x2000
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $s2
    sw $v0, %lo(D_800F83E4)($at)
    slti $v0, $s1, 0x4
    bne $v0, $zero, .L800A6380
     addu $a0, $s0, $zero
    jal QueueSupportReactions
     addu $a1, $zero, $zero
.L800A6380:
    beq $s1, $s0, .L800A63A0
     ori $v0, $zero, 0x1
    sllv $v0, $v0, $s1
    lui $at, %hi(D_800F83FA)
    addu $at, $at, $s2
    sh $v0, %lo(D_800F83FA)($at)
    j .L800A63B0
     addu $a0, $s0, $zero
.L800A63A0:
    lui $at, %hi(D_800F83FA)
    addu $at, $at, $s2
    sh $zero, %lo(D_800F83FA)($at)
    addu $a0, $s0, $zero
.L800A63B0:
    ori $a1, $zero, 0x3
    jal RunActorAiScript
     addu $a2, $zero, $zero
    lui $v0, %hi(D_800F6B9B)
    lbu $v0, %lo(D_800F6B9B)($v0)
    nop
    bne $v0, $s4, .L800A63D8
     nop
    beq $s5, $zero, .L800A6430
     sll $v0, $s0, 1
.L800A63D8:
    sll $v0, $s0, 1
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x1000
    bne $v0, $zero, .L800A642C
     ori $s3, $zero, 0x1
    ori $v0, $zero, 0x1
    sllv $v0, $v0, $s0
    lui $at, %hi(D_800F83B2)
    sh $v0, %lo(D_800F83B2)($at)
    addu $a0, $s0, $zero
    ori $a1, $zero, 0x25
    jal QueueAiAction
     addu $a2, $zero, $zero
    ori $s3, $zero, 0x1
.L800A642C:
    sll $v0, $s0, 1
.L800A6430:
    addu $v0, $v0, $s0
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    sll $v0, $v0, 3
    lui $at, %hi(D_800F83E4)
    addu $at, $at, $v0
    lw $v0, %lo(D_800F83E4)($at)
    nop
    andi $v0, $v0, 0x1000
    beq $v0, $zero, .L800A6460
     nop
    ori $s3, $zero, 0x1
.L800A6460:
    beq $s3, $zero, .L800A6478
     nop
    bne $s5, $zero, .L800A6478
     nop
    jal ClearKillFlags
     addu $a0, $s0, $zero
.L800A6478:
    lw $ra, 0x28($sp)
    lw $s5, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800A64A0 SetCharacterAiScript
# WHAT IT DOES: Chooses another set of scripts for a character.
# HOW: Writes it into a table; 255 there means the character's own.
# Entry: the character, the set. Exit: nothing.
.section .text.SetCharacterAiScript, "ax", @progbits
.globl SetCharacterAiScript
SetCharacterAiScript:
    lui $at, %hi(characterAiScriptSets)
    addu $at, $at, $a0
    sb $a1, %lo(characterAiScriptSets)($at)
    jr $ra
     nop
