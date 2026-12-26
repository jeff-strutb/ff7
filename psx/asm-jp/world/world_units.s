# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine world 800A88EC ResetWorldEntities
# WHAT IT DOES: Sets the models of the world map up.
# HOW: Chains the sixteen records to the list of free ones, clears the two fixed records (the map's own, for
#      scripts without a model, and the one of kind 9 that kind 3 carries), and forgets the current models.
# Entry: the table of kept places in the save data. Exit: the lists are ready.
.section .text.ResetWorldEntities, "ax", @progbits
.globl ResetWorldEntities
ResetWorldEntities:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    lui $v1, %hi(D_8010AC24)
    addiu $v1, $v1, %lo(D_8010AC24)
    ori $v0, $zero, 0xC40
    sw $ra, 0x1C($sp)
    sw $s1, 0x14($sp)
    sw $s0, 0x10($sp)
.L800A8910:
    lui $at, %hi(map_unit_records)
    addiu $at, $at, %lo(map_unit_records)
    addu $at, $at, $v0
    sw $v1, 0x0($at)
    addiu $v0, $v0, -0xE0
    bgez $v0, .L800A8910
     addiu $v1, $v1, -0xE0
    lui $s1, %hi(map_script_unit)
    addiu $s1, $s1, %lo(map_script_unit)
    lui $v0, %hi(map_unit_records)
    addiu $v0, $v0, %lo(map_unit_records)
    lui $at, %hi(D_8010AC24)
    sw $zero, %lo(D_8010AC24)($at)
    lui $at, %hi(free_units)
    sw $v0, %lo(free_units)($at)
    lui $at, %hi(player_unit)
    sw $zero, %lo(player_unit)($at)
    lui $at, %hi(current_unit)
    sw $zero, %lo(current_unit)($at)
    lui $at, %hi(active_units)
    sw $zero, %lo(active_units)($at)
    jal ClearWorldEntity
     addu $a0, $s1, $zero
    lui $s0, %hi(unit9_record)
    addiu $s0, $s0, %lo(unit9_record)
    jal ClearWorldEntity
     addu $a0, $s0, $zero
    addu $a0, $zero, $zero
    ori $v0, $zero, 0x9
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    lui $at, %hi(D_80109E74)
    sb $v0, %lo(D_80109E74)($at)
    sw $zero, 0x0($s1)
    jal SetPlayerEntityTilt
     sw $zero, 0x0($s0)
    lui $at, %hi(kept_places)
    sw $s2, %lo(kept_places)($at)
    lui $at, %hi(unit6_tilt_z)
    sw $zero, %lo(unit6_tilt_z)($at)
    lui $at, %hi(unit6_tilt_x)
    sw $zero, %lo(unit6_tilt_x)($at)
    lui $at, %hi(unit19_sunk)
    sw $zero, %lo(unit19_sunk)($at)
    lui $at, %hi(player_soft_steps)
    sw $zero, %lo(player_soft_steps)($at)
    lui $at, %hi(player_height_step)
    sw $zero, %lo(player_height_step)($at)
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A89EC AddWorldEntity
# WHAT IT DOES: Puts a new model on the map and makes it the current one.
# HOW: Takes a free record, error 50 when there is none, puts it first in the list and clears it.
# Entry: nothing. Exit: the record.
.section .text.AddWorldEntity, "ax", @progbits
.globl AddWorldEntity
AddWorldEntity:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(free_units)
    lw $s0, %lo(free_units)($s0)
    nop
    bne $s0, $zero, .L800A8A10
     sw $ra, 0x14($sp)
    jal ReportWorldError
     ori $a0, $zero, 0x32
.L800A8A10:
    lw $v0, 0x0($s0)
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    addu $a0, $s0, $zero
    lui $at, %hi(current_unit)
    sw $s0, %lo(current_unit)($at)
    lui $at, %hi(active_units)
    sw $s0, %lo(active_units)($at)
    lui $at, %hi(free_units)
    sw $v0, %lo(free_units)($at)
    jal ClearWorldEntity
     sw $v1, 0x0($s0)
    addu $v0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8A58 ClearWorldEntityDrawKinds
# WHAT IT DOES: Sets a mark in every model of the map.
# HOW: Writes -1 to unk5E of each record in the list.
# Entry: nothing. Exit: nothing.
.section .text.ClearWorldEntityDrawKinds, "ax", @progbits
.globl ClearWorldEntityDrawKinds
ClearWorldEntityDrawKinds:
    lui $v0, %hi(active_units)
    lw $v0, %lo(active_units)($v0)
    nop
    beq $v0, $zero, .L800A8A84
     nop
    addiu $v1, $zero, -0x1
.L800A8A70:
    sb $v1, 0x5E($v0)
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L800A8A70
     nop
.L800A8A84:
    jr $ra
     nop

# @routine world 800A8A8C ClearWorldEntity
# WHAT IT DOES: Clears the record of a model.
# HOW: Sets every word but the link to 0. The mark of -1 it sets first is cleared with the rest.
# Entry: the record. Exit: nothing.
.section .text.ClearWorldEntity, "ax", @progbits
.globl ClearWorldEntity
ClearWorldEntity:
    addiu $v0, $zero, -0x1
    sb $v0, 0x5E($a0)
    addiu $v1, $a0, 0x4
    addiu $a0, $a0, 0xE0
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800A8ABC
     nop
.L800A8AA8:
    sw $zero, 0x0($v1)
    addiu $v1, $v1, 0x4
    sltu $v0, $v1, $a0
    bne $v0, $zero, .L800A8AA8
     nop
.L800A8ABC:
    jr $ra
     nop

# @routine world 800A8AC4 RemoveWorldEntity
# WHAT IT DOES: Removes a model from the map for good.
# HOW: Takes it out of the list and gives its record back to the free ones.
# Entry: the record. Exit: nothing.
.section .text.RemoveWorldEntity, "ax", @progbits
.globl RemoveWorldEntity
RemoveWorldEntity:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    sw $ra, 0x14($sp)
    jal DetachWorldEntity
     addu $s0, $a0, $zero
    lui $v0, %hi(free_units)
    lw $v0, %lo(free_units)($v0)
    lui $at, %hi(free_units)
    sw $s0, %lo(free_units)($at)
    sw $v0, 0x0($s0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8B00 DetachWorldEntity
# WHAT IT DOES: Takes a model out of the list of those on the map. The record stays as it is.
# HOW: It is no longer the current model, nor the player's, nor touched or carried by another. When its
#      model's data is in state 12, it is given up too.
# Entry: the record. Exit: nothing.
.section .text.DetachWorldEntity, "ax", @progbits
.globl DetachWorldEntity
DetachWorldEntity:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    bne $s0, $v0, .L800A8B24
     sw $ra, 0x14($sp)
    lui $at, %hi(current_unit)
    sw $zero, %lo(current_unit)($at)
.L800A8B24:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    bne $s0, $v0, .L800A8B40
     nop
    lui $at, %hi(player_unit)
    sw $zero, %lo(player_unit)($at)
.L800A8B40:
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    nop
    beq $v1, $zero, .L800A8BF4
     addu $a0, $zero, $zero
.L800A8B54:
    lw $v0, 0x4($v1)
    nop
    bne $v0, $s0, .L800A8B68
     nop
    sw $zero, 0x4($v1)
.L800A8B68:
    lw $v0, 0x8($v1)
    nop
    bne $v0, $s0, .L800A8B7C
     nop
    sw $zero, 0x8($v1)
.L800A8B7C:
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A8B54
     nop
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    nop
    beq $v1, $zero, .L800A8BF4
     addu $a0, $zero, $zero
.L800A8BA0:
    beq $v1, $s0, .L800A8BBC
     nop
    addu $a0, $v1, $zero
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A8BA0
     nop
.L800A8BBC:
    beq $v1, $zero, .L800A8BF4
     nop
    beq $a0, $zero, .L800A8BD8
     nop
    lw $v0, 0x0($v1)
    j .L800A8BF0
     sw $v0, 0x0($a0)
.L800A8BD8:
    lw $v0, 0x0($v1)
    nop
    lui $at, %hi(active_units)
    sw $v0, %lo(active_units)($at)
    beq $v1, $zero, .L800A8BF4
     nop
.L800A8BF0:
    sw $zero, 0x0($v1)
.L800A8BF4:
    lbu $a0, 0x50($s0)
    jal GetWorldModel
     nop
    addu $a0, $v0, $zero
    beq $a0, $zero, .L800A8C2C
     ori $v0, $zero, 0xC
    lb $v1, 0x1($a0)
    nop
    bne $v1, $v0, .L800A8C2C
     nop
    jal RestoreWorldModel
     nop
    addiu $v0, $zero, -0x1
    sb $v0, 0x5E($s0)
.L800A8C2C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8C40 AttachWorldEntity
# WHAT IT DOES: Puts a model that is out of the list back on the map.
# HOW: Only when its link is empty; it becomes the first of the list.
# Entry: the record. Exit: nothing.
.section .text.AttachWorldEntity, "ax", @progbits
.globl AttachWorldEntity
AttachWorldEntity:
    beq $a0, $zero, .L800A8C6C
     nop
    lw $v0, 0x0($a0)
    nop
    bne $v0, $zero, .L800A8C6C
     nop
    lui $v0, %hi(active_units)
    lw $v0, %lo(active_units)($v0)
    lui $at, %hi(active_units)
    sw $a0, %lo(active_units)($at)
    sw $v0, 0x0($a0)
.L800A8C6C:
    jr $ra
     nop

# @routine world 800A8C74 HasExtraModelEntity
# WHAT IT DOES: Says whether a model of kind 32 or above is on the map.
# HOW: Goes through the list up to the first one.
# Entry: nothing. Exit: 1 or 0.
.section .text.HasExtraModelEntity, "ax", @progbits
.globl HasExtraModelEntity
HasExtraModelEntity:
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    nop
    beq $v1, $zero, .L800A8CAC
     nop
.L800A8C88:
    lbu $v0, 0x50($v1)
    nop
    sltiu $v0, $v0, 0x20
    beq $v0, $zero, .L800A8CAC
     nop
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A8C88
     nop
.L800A8CAC:
    jr $ra
     sltu $v0, $zero, $v1

# @routine world 800A8CB4 PutPlayerIntoActiveEntity
# WHAT IT DOES: Puts the player's model into the current one, which the player then moves.
# HOW: Only when the current one is empty. The old one leaves the map's list and hangs on the new one.
# Entry: nothing. Exit: the current model is the player's.
.section .text.PutPlayerIntoActiveEntity, "ax", @progbits
.globl PutPlayerIntoActiveEntity
PutPlayerIntoActiveEntity:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(player_unit)
    lw $s0, %lo(player_unit)($s0)
    nop
    beq $s0, $zero, .L800A8D14
     sw $ra, 0x14($sp)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A8D14
     nop
    lw $v0, 0x8($v0)
    nop
    bne $v0, $zero, .L800A8D14
     nop
    jal DetachWorldEntity
     addu $a0, $s0, $zero
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    sw $s0, 0x8($v0)
    lui $at, %hi(player_unit)
    sw $v0, %lo(player_unit)($at)
.L800A8D14:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8D28 ReleasePlayerRider
# WHAT IT DOES: Lets out the model the player's one carries, and gives it to the player.
# HOW: Puts it on the map at the same place, looking the same way, and has it drawn.
# Entry: nothing. Exit: the model let out is the player's.
.section .text.ReleasePlayerRider, "ax", @progbits
.globl ReleasePlayerRider
ReleasePlayerRider:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a0, $zero, .L800A8E0C
     sw $s0, 0x10($sp)
    lw $s0, 0x8($a0)
    nop
    beq $s0, $zero, .L800A8E0C
     nop
    jal AttachWorldEntity
     addu $a0, $s0, $zero
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    sw $v0, 0x4($s0)
    lw $v1, 0xC($v0)
    lw $a0, 0x10($v0)
    lw $a1, 0x14($v0)
    lw $a2, 0x18($v0)
    sw $v1, 0xC($s0)
    sw $a0, 0x10($s0)
    sw $a1, 0x14($s0)
    sw $a2, 0x18($s0)
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lw $v1, 0x1C($v0)
    lw $a0, 0x20($v0)
    lw $a1, 0x24($v0)
    lw $a2, 0x28($v0)
    sw $v1, 0x1C($s0)
    sw $a0, 0x20($s0)
    sw $a1, 0x24($s0)
    sw $a2, 0x28($s0)
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    lhu $v0, 0x40($v1)
    nop
    sh $v0, 0x40($s0)
    lhu $v0, 0x4C($v1)
    nop
    sh $v0, 0x4C($s0)
    lhu $v0, 0x3C($v1)
    nop
    sh $v0, 0x3C($s0)
    lbu $v0, 0x51($s0)
    lhu $v1, 0x3E($v1)
    ori $v0, $v0, 0x2
    sb $v0, 0x51($s0)
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    lui $at, %hi(player_unit)
    sw $s0, %lo(player_unit)($at)
    sh $v1, 0x3E($s0)
    sw $zero, 0x8($v0)
.L800A8E0C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8E20 ReleaseActiveEntityRider
# WHAT IT DOES: Lets out the model the current one carries, and makes it the current one.
# HOW: The same as ReleasePlayerRider for the current model.
# Entry: nothing. Exit: the model let out is the current one.
.section .text.ReleaseActiveEntityRider, "ax", @progbits
.globl ReleaseActiveEntityRider
ReleaseActiveEntityRider:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    beq $a0, $zero, .L800A8F04
     sw $s0, 0x10($sp)
    lw $s0, 0x8($a0)
    nop
    beq $s0, $zero, .L800A8F04
     nop
    jal AttachWorldEntity
     addu $a0, $s0, $zero
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    sw $v0, 0x4($s0)
    lw $v1, 0xC($v0)
    lw $a0, 0x10($v0)
    lw $a1, 0x14($v0)
    lw $a2, 0x18($v0)
    sw $v1, 0xC($s0)
    sw $a0, 0x10($s0)
    sw $a1, 0x14($s0)
    sw $a2, 0x18($s0)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    lw $v1, 0x1C($v0)
    lw $a0, 0x20($v0)
    lw $a1, 0x24($v0)
    lw $a2, 0x28($v0)
    sw $v1, 0x1C($s0)
    sw $a0, 0x20($s0)
    sw $a1, 0x24($s0)
    sw $a2, 0x28($s0)
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lhu $v0, 0x40($v1)
    nop
    sh $v0, 0x40($s0)
    lhu $v0, 0x4C($v1)
    nop
    sh $v0, 0x4C($s0)
    lhu $v0, 0x3C($v1)
    nop
    sh $v0, 0x3C($s0)
    lbu $v0, 0x51($s0)
    lhu $v1, 0x3E($v1)
    ori $v0, $v0, 0x2
    sb $v0, 0x51($s0)
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    lui $at, %hi(current_unit)
    sw $s0, %lo(current_unit)($at)
    sh $v1, 0x3E($s0)
    sw $zero, 0x8($v0)
.L800A8F04:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8F18 HasActiveEntityRider
# WHAT IT DOES: Says whether the current model carries another.
# HOW: Tests its field carried.
# Entry: nothing. Exit: 1 or 0; 0 without a current model.
.section .text.HasActiveEntityRider, "ax", @progbits
.globl HasActiveEntityRider
HasActiveEntityRider:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A8F38
     nop
    lw $v0, 0x8($v0)
    j .L800A8F3C
     sltu $v0, $zero, $v0
.L800A8F38:
    addu $v0, $zero, $zero
.L800A8F3C:
    jr $ra
     nop

# @routine world 800A8F44 RemovePlayerEntity
# WHAT IT DOES: Removes the player's model from the map.
# HOW: Calls RemoveWorldEntity when there is one.
# Entry: nothing. Exit: nothing.
.section .text.RemovePlayerEntity, "ax", @progbits
.globl RemovePlayerEntity
RemovePlayerEntity:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800A8F60
     sw $ra, 0x10($sp)
    jal RemoveWorldEntity
     nop
.L800A8F60:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8F70 RemoveActiveWorldEntity
# WHAT IT DOES: Removes the current model from the map.
# HOW: Calls RemoveWorldEntity when there is one.
# Entry: nothing. Exit: nothing.
.section .text.RemoveActiveWorldEntity, "ax", @progbits
.globl RemoveActiveWorldEntity
RemoveActiveWorldEntity:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800A8F8C
     sw $ra, 0x10($sp)
    jal RemoveWorldEntity
     nop
.L800A8F8C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8F9C RemovePlayerEntityRider
# WHAT IT DOES: Removes the model the player's one carries.
# HOW: Frees its record and clears the link to it.
# Entry: nothing. Exit: nothing.
.section .text.RemovePlayerEntityRider, "ax", @progbits
.globl RemovePlayerEntityRider
RemovePlayerEntityRider:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800A8FD8
     sw $ra, 0x10($sp)
    lw $a0, 0x8($a0)
    nop
    beq $a0, $zero, .L800A8FD8
     nop
    jal RemoveWorldEntity
     nop
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    sw $zero, 0x8($v0)
.L800A8FD8:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A8FE8 RemoveActiveEntityRider
# WHAT IT DOES: Removes the model the current one carries. Nothing is known to call it.
# HOW: Frees its record and clears the link to it.
# Entry: nothing. Exit: nothing.
.section .text.RemoveActiveEntityRider, "ax", @progbits
.globl RemoveActiveEntityRider
RemoveActiveEntityRider:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $sp, $sp, -0x18
    beq $a0, $zero, .L800A9024
     sw $ra, 0x10($sp)
    lw $a0, 0x8($a0)
    nop
    beq $a0, $zero, .L800A9024
     nop
    jal RemoveWorldEntity
     nop
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    sw $zero, 0x8($v0)
.L800A9024:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A9034 ForgetWorldMeshGround
# WHAT IT DOES: Makes the models forget the ground of a block that leaves the memory.
# HOW: Clears the triangle in each of the six places a model keeps, where the block is that one.
# Entry: the block's column and row. Exit: nothing.
.section .text.ForgetWorldMeshGround, "ax", @progbits
.globl ForgetWorldMeshGround
ForgetWorldMeshGround:
    lui $a2, %hi(active_units)
    lw $a2, %lo(active_units)($a2)
    nop
    beq $a2, $zero, .L800A90B4
     sll $v0, $a0, 16
    sra $t0, $v0, 16
    sll $v0, $a1, 16
    sra $a3, $v0, 16
.L800A9054:
    addiu $v1, $a2, 0x60
    addiu $a0, $a2, 0x90
    sltu $v0, $v1, $a0
    beq $v0, $zero, .L800A90A4
     nop
    addu $a1, $a0, $zero
    addiu $a0, $a2, 0x66
.L800A9070:
    lh $v0, -0x2($a0)
    nop
    bne $v0, $t0, .L800A9094
     nop
    lh $v0, 0x0($a0)
    nop
    bne $v0, $a3, .L800A9094
     nop
    sw $zero, 0x0($v1)
.L800A9094:
    addiu $v1, $v1, 0x8
    sltu $v0, $v1, $a1
    bne $v0, $zero, .L800A9070
     addiu $a0, $a0, 0x8
.L800A90A4:
    lw $a2, 0x0($a2)
    nop
    bne $a2, $zero, .L800A9054
     nop
.L800A90B4:
    jr $ra
     nop

# @routine world 800A90BC SelectPlayerEntity
# WHAT IT DOES: Makes the player's model the current one.
# HOW: Only when there is one.
# Entry: nothing. Exit: nothing.
.section .text.SelectPlayerEntity, "ax", @progbits
.globl SelectPlayerEntity
SelectPlayerEntity:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A90D8
     nop
    lui $at, %hi(current_unit)
    sw $v0, %lo(current_unit)($at)
.L800A90D8:
    jr $ra
     nop

# @routine world 800A90E0 MakeActiveEntityPlayer
# WHAT IT DOES: Gives the current model to the player.
# HOW: Only when there is one.
# Entry: nothing. Exit: nothing.
.section .text.MakeActiveEntityPlayer, "ax", @progbits
.globl MakeActiveEntityPlayer
MakeActiveEntityPlayer:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A90FC
     nop
    lui $at, %hi(player_unit)
    sw $v0, %lo(player_unit)($at)
.L800A90FC:
    jr $ra
     nop

# @routine world 800A9104 GetPlayerGroundCache
# WHAT IT DOES: Gives the places on the ground the player's model keeps.
# HOW: The address of its field ground.
# Entry: nothing. Exit: the six places, NULL without a model.
.section .text.GetPlayerGroundCache, "ax", @progbits
.globl GetPlayerGroundCache
GetPlayerGroundCache:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800A911C
     addu $v0, $zero, $zero
    addiu $v0, $v1, 0x60
.L800A911C:
    jr $ra
     nop

# @routine world 800A9124 GetActiveEntityModel
# WHAT IT DOES: Gives the kind of the current model.
# HOW: Reads its field kind.
# Entry: nothing. Exit: the kind, 0 without a model.
.section .text.GetActiveEntityModel, "ax", @progbits
.globl GetActiveEntityModel
GetActiveEntityModel:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800A913C
     addu $v0, $zero, $zero
    lbu $v0, 0x50($v1)
.L800A913C:
    jr $ra
     nop

# @routine world 800A9144 GetPlayerEntityModel
# WHAT IT DOES: Gives the kind of the player's model.
# HOW: Reads its field kind.
# Entry: nothing. Exit: the kind, 0 without a model.
.section .text.GetPlayerEntityModel, "ax", @progbits
.globl GetPlayerEntityModel
GetPlayerEntityModel:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800A915C
     addu $v0, $zero, $zero
    lbu $v0, 0x50($v1)
.L800A915C:
    jr $ra
     nop

# @routine world 800A9164 GetActiveWorldEntity
# WHAT IT DOES: Gives the current model.
# HOW: Reads current_unit.
# Entry: nothing. Exit: the record or NULL.
.section .text.GetActiveWorldEntity, "ax", @progbits
.globl GetActiveWorldEntity
GetActiveWorldEntity:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    jr $ra
     nop

# @routine world 800A9174 IsPlayerModelInMask
# WHAT IT DOES: Says whether the player's model is of one of some kinds.
# HOW: The kind is the number of a bit; kinds from 32 on never are.
# Entry: a bit for each kind. Exit: 1 or 0.
.section .text.IsPlayerModelInMask, "ax", @progbits
.globl IsPlayerModelInMask
IsPlayerModelInMask:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A91A4
     nop
    lbu $v1, 0x50($v0)
    nop
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800A91A4
     srav $v0, $a0, $v1
    j .L800A91A8
     andi $v0, $v0, 0x1
.L800A91A4:
    addu $v0, $zero, $zero
.L800A91A8:
    jr $ra
     nop

# @routine world 800A91B0 IsActiveModelInMask
# WHAT IT DOES: Says whether the current model is of one of some kinds.
# HOW: The kind is the number of a bit; kinds from 32 on never are.
# Entry: a bit for each kind. Exit: 1 or 0.
.section .text.IsActiveModelInMask, "ax", @progbits
.globl IsActiveModelInMask
IsActiveModelInMask:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A91E0
     nop
    lbu $v1, 0x50($v0)
    nop
    sltiu $v0, $v1, 0x20
    beq $v0, $zero, .L800A91E0
     srav $v0, $a0, $v1
    j .L800A91E4
     andi $v0, $v0, 0x1
.L800A91E0:
    addu $v0, $zero, $zero
.L800A91E4:
    jr $ra
     nop

# @routine world 800A91EC IsWorldModelInMask
# WHAT IT DOES: Says whether a kind of model is one of some kinds.
# HOW: The kind is the number of a bit; kinds from 32 on never are.
# Entry: a bit for each kind, and the kind. Exit: 1 or 0.
.section .text.IsWorldModelInMask, "ax", @progbits
.globl IsWorldModelInMask
IsWorldModelInMask:
    andi $a1, $a1, 0xFF
    sltiu $v0, $a1, 0x20
    beq $v0, $zero, .L800A9204
     srav $v0, $a0, $a1
    j .L800A9208
     andi $v0, $v0, 0x1
.L800A9204:
    addu $v0, $zero, $zero
.L800A9208:
    jr $ra
     nop

# @routine world 800A9210 IsPlayerOnChocobo
# WHAT IT DOES: Says whether the player's model is of kind 4, 19, 41 or 42.
# HOW: Compares.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsPlayerOnChocobo, "ax", @progbits
.globl IsPlayerOnChocobo
IsPlayerOnChocobo:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800A9260
     nop
    lbu $a0, 0x50($v1)
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A9258
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x13
    beq $a0, $v0, .L800A9258
     nop
    lbu $v0, 0x50($v1)
    nop
    addiu $v0, $v0, -0x29
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A9264
     nop
.L800A9258:
    j .L800A9264
     ori $a1, $zero, 0x1
.L800A9260:
    addu $a1, $zero, $zero
.L800A9264:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800A926C IsActiveEntityChocobo
# WHAT IT DOES: Says whether the current model is of kind 4, 19, 41 or 42.
# HOW: Compares.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsActiveEntityChocobo, "ax", @progbits
.globl IsActiveEntityChocobo
IsActiveEntityChocobo:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800A92BC
     nop
    lbu $a0, 0x50($v1)
    ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A92B4
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x13
    beq $a0, $v0, .L800A92B4
     nop
    lbu $v0, 0x50($v1)
    nop
    addiu $v0, $v0, -0x29
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A92C0
     nop
.L800A92B4:
    j .L800A92C0
     ori $a1, $zero, 0x1
.L800A92BC:
    addu $a1, $zero, $zero
.L800A92C0:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800A92C8 IsChocoboModel
# WHAT IT DOES: Says whether a kind of model is 4, 19, 41 or 42.
# HOW: Compares.
# Entry: the kind. Exit: 1 or 0.
.section .text.IsChocoboModel, "ax", @progbits
.globl IsChocoboModel
IsChocoboModel:
    andi $v1, $a0, 0xFF
    ori $v0, $zero, 0x4
    beq $v1, $v0, .L800A92F8
     addu $a1, $zero, $zero
    ori $v0, $zero, 0x13
    beq $v1, $v0, .L800A92F8
     nop
    addiu $v0, $a0, -0x29
    andi $v0, $v0, 0xFF
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L800A92FC
     nop
.L800A92F8:
    ori $a1, $zero, 0x1
.L800A92FC:
    jr $ra
     addu $v0, $a1, $zero

# @routine world 800A9304 SetActiveEntityModel
# WHAT IT DOES: Makes the current model one of a given kind.
# HOW: Chooses the piece of the texture its shadow shows and its rate, both by the kind. Kind 3 also carries
#      the fixed model of kind 9, unless IsHighwindUpgraded says otherwise. Then fetches the place that is kept
#      for the kind in the save data.
# Entry: the kind. Exit: nothing.
.section .text.SetActiveEntityModel, "ax", @progbits
.globl SetActiveEntityModel
SetActiveEntityModel:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    addiu $sp, $sp, -0x20
    beq $v1, $zero, .L800A9440
     sw $ra, 0x18($sp)
    sb $a0, 0x50($v1)
    addiu $a0, $a0, -0x3
    sltiu $v0, $a0, 0x1A
    beq $v0, $zero, .L800A93F0
     sll $v0, $a0, 2
    lui $at, %hi(D_800A01F8)
    addiu $at, $at, %lo(D_800A01F8)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A9348:
    jal IsHighwindUpgraded
     nop
    bne $v0, $zero, .L800A9370
     ori $v0, $zero, 0x18
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    lui $v0, %hi(unit9_record)
    addiu $v0, $v0, %lo(unit9_record)
    sw $v0, 0x8($v1)
    ori $v0, $zero, 0x18
.L800A9370:
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x48
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0xE
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x1F
    j .L800A941C
     sh $v0, 0x16($sp)
.L800A9390:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    ori $v0, $zero, 0x90
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0xF
    sh $v0, 0x14($sp)
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0x80
    j .L800A9418
     sh $zero, 0x12($sp)
.L800A93B8:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    ori $v0, $zero, 0x38
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0x17
    sh $v0, 0x14($sp)
    ori $v0, $zero, 0x2F
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0x20
    j .L800A9418
     sh $zero, 0x10($sp)
.L800A93E4:
    ori $a0, $zero, 0x4
    jal SetWorldModelColour
     addu $a1, $zero, $zero
.L800A93F0:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    ori $v0, $zero, 0x18
    sh $v0, 0x10($sp)
    ori $v0, $zero, 0x38
    sh $v0, 0x12($sp)
    ori $v0, $zero, 0xF
    sh $v0, 0x14($sp)
    sh $v0, 0x16($sp)
    ori $v0, $zero, 0x20
.L800A9418:
    sb $v0, 0x58($v1)
.L800A941C:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $a1, $sp, 0x10
    jal GroundPictureMakeShadow
     addiu $a0, $a0, 0x90
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    jal RestoreWorldEntityPlace
     nop
.L800A9440:
    lw $ra, 0x18($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @table world 800A01F8 D_800A01F8
.section .rodata.D_800A01F8, "a", @progbits
.globl D_800A01F8
D_800A01F8:
    .word .L800A9348
    .word .L800A93E4
    .word .L800A941C
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A9390
    .word .L800A93B8
    .word .L800A93F0
    .word .L800A941C
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A93F0
    .word .L800A941C

# @routine world 800A9450 SetActiveEntityDirection
# WHAT IT DOES: Sets the way the current model is to look and move, and takes its lean away.
# HOW: Writes aim, course and lean.
# Entry: the angle. Exit: nothing.
.section .text.SetActiveEntityDirection, "ax", @progbits
.globl SetActiveEntityDirection
SetActiveEntityDirection:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A9470
     nop
    sh $a0, 0x40($v0)
    sh $a0, 0x4C($v0)
    sh $zero, 0x3E($v0)
.L800A9470:
    jr $ra
     nop

# @routine world 800A9478 SetPlayerEntityDirection
# WHAT IT DOES: Sets the way the player's model is to look and move, and takes its lean away.
# HOW: Writes aim, course and lean.
# Entry: the angle. Exit: nothing.
.section .text.SetPlayerEntityDirection, "ax", @progbits
.globl SetPlayerEntityDirection
SetPlayerEntityDirection:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9498
     nop
    sh $a0, 0x40($v0)
    sh $a0, 0x4C($v0)
    sh $zero, 0x3E($v0)
.L800A9498:
    jr $ra
     nop

# @routine world 800A94A0 TurnActiveEntity
# WHAT IT DOES: Sets the way the current model is to look and move.
# HOW: Writes aim and course.
# Entry: the angle. Exit: nothing.
.section .text.TurnActiveEntity, "ax", @progbits
.globl TurnActiveEntity
TurnActiveEntity:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A94BC
     nop
    sh $a0, 0x40($v0)
    sh $a0, 0x4C($v0)
.L800A94BC:
    jr $ra
     nop

# @routine world 800A94C4 FaceActiveEntity
# WHAT IT DOES: Turns the current model at once.
# HOW: Writes facing beside aim and course, and takes the lean away.
# Entry: the angle. Exit: nothing.
.section .text.FaceActiveEntity, "ax", @progbits
.globl FaceActiveEntity
FaceActiveEntity:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A94E8
     nop
    sh $a0, 0x40($v0)
    sh $a0, 0x3C($v0)
    sh $a0, 0x4C($v0)
    sh $zero, 0x3E($v0)
.L800A94E8:
    jr $ra
     nop

# @routine world 800A94F0 EaseWorldEntityTurn
# WHAT IT DOES: Turns a model some of the way to an angle.
# HOW: Of the angle and the same one a circle more or less, takes the nearest. Goes a quarter of the way,
#      or an eighth when a frame lasts one tick. Keeps the result within 0 to 0xFFF.
# Entry: the model, the angle. Exit: nothing.
.section .text.EaseWorldEntityTurn, "ax", @progbits
.globl EaseWorldEntityTurn
EaseWorldEntityTurn:
    addiu $sp, $sp, -0x10
    addu $a3, $a0, $zero
    beq $a3, $zero, .L800A963C
     addu $a2, $a1, $zero
    sll $v0, $a1, 16
    bgez $v0, .L800A9510
     nop
    addiu $a2, $a1, 0x1000
.L800A9510:
    lh $v1, 0x3C($a3)
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $a0, $v1, $zero
    subu $v1, $v1, $v0
    bgtz $v1, .L800A9530
     subu $v0, $a0, $a2
    subu $v0, $a2, $a0
.L800A9530:
    addu $a1, $v0, $zero
    lh $v0, 0x3C($a3)
    sll $v1, $a2, 16
    sra $v1, $v1, 16
    subu $v1, $v0, $v1
    addiu $a0, $v1, 0x1000
    bgez $a0, .L800A9554
     nop
    subu $a0, $zero, $a0
.L800A9554:
    addiu $v1, $v1, -0x1000
    blez $v1, .L800A956C
     subu $v1, $v0, $a2
    subu $v0, $v0, $a2
    j .L800A9574
     addiu $v1, $v0, -0x1000
.L800A956C:
    ori $v0, $zero, 0x1000
    subu $v1, $v0, $v1
.L800A9574:
    sll $v0, $a1, 16
    sra $a1, $v0, 16
    sll $v0, $a0, 16
    sra $a0, $v0, 16
    slt $v0, $a0, $a1
    beq $v0, $zero, .L800A95A8
     sll $v0, $v1, 16
    sra $v0, $v0, 16
    slt $v0, $v0, $a0
    bne $v0, $zero, .L800A95B8
     nop
    j .L800A95BC
     addiu $a2, $a2, -0x1000
.L800A95A8:
    sra $v0, $v0, 16
    slt $v0, $v0, $a1
    beq $v0, $zero, .L800A95BC
     nop
.L800A95B8:
    addiu $a2, $a2, 0x1000
.L800A95BC:
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A95F4
     nop
    lh $v0, 0x3C($a3)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    j .L800A9614
     srl $v1, $v1, 3
.L800A95F4:
    lh $v0, 0x3C($a3)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $a2, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    srl $v1, $v1, 2
.L800A9614:
    sll $v0, $v1, 16
    sra $v0, $v0, 16
    bgez $v0, .L800A962C
     sh $v1, 0x3C($a3)
    j .L800A9638
     addiu $v0, $v1, 0x1000
.L800A962C:
    slti $v0, $v0, 0x1000
    bne $v0, $zero, .L800A963C
     addiu $v0, $v1, -0x1000
.L800A9638:
    sh $v0, 0x3C($a3)
.L800A963C:
    addiu $sp, $sp, 0x10
    jr $ra
     nop

# @routine world 800A9648 EaseActiveEntityTurn
# WHAT IT DOES: Turns the current model some of the way to an angle.
# HOW: Calls EaseWorldEntityTurn.
# Entry: the angle. Exit: nothing.
.section .text.EaseActiveEntityTurn, "ax", @progbits
.globl EaseActiveEntityTurn
EaseActiveEntityTurn:
    addiu $sp, $sp, -0x18
    sll $a1, $a0, 16
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    sw $ra, 0x10($sp)
    jal EaseWorldEntityTurn
     sra $a1, $a1, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A9674 EasePlayerEntityTurn
# WHAT IT DOES: Turns the player's model some of the way to an angle. Nothing is known to call it.
# HOW: Calls EaseWorldEntityTurn.
# Entry: the angle. Exit: nothing.
.section .text.EasePlayerEntityTurn, "ax", @progbits
.globl EasePlayerEntityTurn
EasePlayerEntityTurn:
    addiu $sp, $sp, -0x18
    sll $a1, $a0, 16
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    sw $ra, 0x10($sp)
    jal EaseWorldEntityTurn
     sra $a1, $a1, 16
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A96A0 EaseActiveTurnOffset
# WHAT IT DOES: Leans the current model some of the way to an angle.
# HOW: Mixes the old lean and the new one. The step is smaller while the model moves, and when a frame
#      lasts one tick.
# Entry: the angle. Exit: nothing.
.section .text.EaseActiveTurnOffset, "ax", @progbits
.globl EaseActiveTurnOffset
EaseActiveTurnOffset:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A9770
     addu $a1, $v0, $zero
    lui $v1, %hi(worldFrameStep)
    lw $v1, %lo(worldFrameStep)($v1)
    ori $v0, $zero, 0x1
    bne $v1, $v0, .L800A9724
     nop
    lbu $v0, 0x51($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A9700
     nop
    lh $v0, 0x3E($a1)
    nop
    sll $v1, $v0, 4
    subu $v1, $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    j .L800A976C
     srl $v1, $v1, 4
.L800A9700:
    lh $v0, 0x3E($a1)
    nop
    sll $v1, $v0, 1
    addu $v1, $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    j .L800A976C
     srl $v1, $v1, 2
.L800A9724:
    lbu $v0, 0x51($a1)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A975C
     sll $v0, $a0, 16
    lh $v0, 0x3E($a1)
    nop
    sll $v1, $v0, 3
    subu $v1, $v1, $v0
    sll $v0, $a0, 16
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    j .L800A976C
     srl $v1, $v1, 3
.L800A975C:
    lh $v1, 0x3E($a1)
    sra $v0, $v0, 16
    addu $v1, $v1, $v0
    srl $v1, $v1, 1
.L800A976C:
    sh $v1, 0x3E($a1)
.L800A9770:
    jr $ra
     nop

# @routine world 800A9778 GetActiveEntityFacing
# WHAT IT DOES: Gives the way the current model looks.
# HOW: Adds its facing and its lean.
# Entry: nothing. Exit: the angle, 0 without a model.
.section .text.GetActiveEntityFacing, "ax", @progbits
.globl GetActiveEntityFacing
GetActiveEntityFacing:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800A97A8
     nop
    lhu $v0, 0x3C($v1)
    lhu $v1, 0x3E($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 16
    j .L800A97AC
     sra $v0, $v0, 16
.L800A97A8:
    addu $v0, $zero, $zero
.L800A97AC:
    jr $ra
     nop

# @routine world 800A97B4 GetPlayerEntityFacing
# WHAT IT DOES: Gives the way the player's model looks.
# HOW: Adds its facing and its lean.
# Entry: nothing. Exit: the angle, 0 without a model.
.section .text.GetPlayerEntityFacing, "ax", @progbits
.globl GetPlayerEntityFacing
GetPlayerEntityFacing:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800A97E4
     nop
    lhu $v0, 0x3C($v1)
    lhu $v1, 0x3E($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 16
    j .L800A97E8
     sra $v0, $v0, 16
.L800A97E4:
    addu $v0, $zero, $zero
.L800A97E8:
    jr $ra
     nop

# @routine world 800A97F0 RaiseActiveEntity
# WHAT IT DOES: Moves the current model up or down.
# HOW: Adds to its height.
# Entry: the step. Exit: nothing.
.section .text.RaiseActiveEntity, "ax", @progbits
.globl RaiseActiveEntity
RaiseActiveEntity:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800A9814
     nop
    lw $v0, 0x10($v1)
    nop
    addu $v0, $a0, $v0
    sw $v0, 0x10($v1)
.L800A9814:
    jr $ra
     nop

# @routine world 800A981C IsActiveEntityMoving
# WHAT IT DOES: Says whether the current model has moved.
# HOW: Tests its flag.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsActiveEntityMoving, "ax", @progbits
.globl IsActiveEntityMoving
IsActiveEntityMoving:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800A983C
     nop
    lbu $v0, 0x51($v0)
    j .L800A9840
     andi $v0, $v0, 0x1
.L800A983C:
    addu $v0, $zero, $zero
.L800A9840:
    jr $ra
     nop

# @routine world 800A9848 IsPlayerEntityMoving
# WHAT IT DOES: Says whether the player's model has moved. Nothing is known to call it.
# HOW: Tests its flag.
# Entry: nothing. Exit: 1 or 0.
.section .text.IsPlayerEntityMoving, "ax", @progbits
.globl IsPlayerEntityMoving
IsPlayerEntityMoving:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9868
     nop
    lbu $v0, 0x51($v0)
    j .L800A986C
     andi $v0, $v0, 0x1
.L800A9868:
    addu $v0, $zero, $zero
.L800A986C:
    jr $ra
     nop

# @routine world 800A9874 SetPlayerEntityFreeHeight
# WHAT IT DOES: Takes the player's model off the ground or puts it back.
# HOW: Sets or clears its flag. In the air its height does not follow the ground.
# Entry: 1 for the air, 0 for the ground. Exit: nothing.
.section .text.SetPlayerEntityFreeHeight, "ax", @progbits
.globl SetPlayerEntityFreeHeight
SetPlayerEntityFreeHeight:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800A98AC
     nop
    beq $a0, $zero, .L800A989C
     nop
    lbu $v0, 0x51($v1)
    j .L800A98A8
     ori $v0, $v0, 0x80
.L800A989C:
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0x7F
.L800A98A8:
    sb $v0, 0x51($v1)
.L800A98AC:
    jr $ra
     nop

# @routine world 800A98B4 HasPlayerEntityFreeHeight
# WHAT IT DOES: Says whether the player's model is off the ground.
# HOW: Tests its flag.
# Entry: nothing. Exit: 1 or 0.
.section .text.HasPlayerEntityFreeHeight, "ax", @progbits
.globl HasPlayerEntityFreeHeight
HasPlayerEntityFreeHeight:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A98D4
     nop
    lbu $v0, 0x51($v0)
    j .L800A98D8
     srl $v0, $v0, 7
.L800A98D4:
    addu $v0, $zero, $zero
.L800A98D8:
    jr $ra
     nop

# @routine world 800A98E0 GetPlayerGroundHeight
# WHAT IT DOES: Gives the height of the ground below the player's model.
# HOW: Reads its field floor.
# Entry: nothing. Exit: the height, 0 without a model.
.section .text.GetPlayerGroundHeight, "ax", @progbits
.globl GetPlayerGroundHeight
GetPlayerGroundHeight:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9900
     nop
    lh $v0, 0x42($v0)
    j .L800A9904
     nop
.L800A9900:
    addu $v0, $zero, $zero
.L800A9904:
    jr $ra
     nop

# @routine world 800A990C SelectEntityByModel
# WHAT IT DOES: Makes the model of a given kind the current one.
# HOW: Takes the first of that kind in the list. The current one stays when there is none.
# Entry: the kind. Exit: 1 when there is one, 0 when not.
.section .text.SelectEntityByModel, "ax", @progbits
.globl SelectEntityByModel
SelectEntityByModel:
    lui $v1, %hi(active_units)
    lw $v1, %lo(active_units)($v1)
    nop
    beq $v1, $zero, .L800A9950
     nop
.L800A9920:
    lbu $v0, 0x50($v1)
    nop
    beq $v0, $a0, .L800A9940
     nop
    lw $v1, 0x0($v1)
    nop
    bne $v1, $zero, .L800A9920
     nop
.L800A9940:
    beq $v1, $zero, .L800A9950
     nop
    lui $at, %hi(current_unit)
    sw $v1, %lo(current_unit)($at)
.L800A9950:
    jr $ra
     sltu $v0, $zero, $v1

# @routine world 800A9958 SelectTouchedEntity
# WHAT IT DOES: Makes the model the player ran into the current one. Nothing is known to call it.
# HOW: Reads the field touched of the player's model.
# Entry: nothing. Exit: nothing.
.section .text.SelectTouchedEntity, "ax", @progbits
.globl SelectTouchedEntity
SelectTouchedEntity:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9984
     nop
    lw $v0, 0x4($v0)
    nop
    beq $v0, $zero, .L800A9984
     nop
    lui $at, %hi(current_unit)
    sw $v0, %lo(current_unit)($at)
.L800A9984:
    jr $ra
     nop

# @routine world 800A998C CanPlayerBoardActiveEntity
# WHAT IT DOES: Says whether the player may enter the current model.
# HOW: It must be another than the player's and must not refuse to be touched.
# Entry: nothing. Exit: 1 or 0.
.section .text.CanPlayerBoardActiveEntity, "ax", @progbits
.globl CanPlayerBoardActiveEntity
CanPlayerBoardActiveEntity:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    nop
    beq $a0, $zero, .L800A99CC
     addu $v0, $zero, $zero
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800A99CC
     nop
    beq $a0, $v1, .L800A99CC
     nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0x10
    sltiu $v0, $v0, 0x1
.L800A99CC:
    jr $ra
     nop

# @routine world 800A99D4 SetPlayerEntityModel
# WHAT IT DOES: Changes the kind of the player's model.
# HOW: Writes its field kind and nothing else.
# Entry: the kind. Exit: nothing.
.section .text.SetPlayerEntityModel, "ax", @progbits
.globl SetPlayerEntityModel
SetPlayerEntityModel:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A99EC
     nop
    sb $a0, 0x50($v0)
.L800A99EC:
    jr $ra
     nop

# @routine world 800A99F4 SetPlayerGroundInfo
# WHAT IT DOES: Keeps what the ground below the player's model is.
# HOW: Writes its field terrain.
# Entry: the triangle's word. Exit: nothing.
.section .text.SetPlayerGroundInfo, "ax", @progbits
.globl SetPlayerGroundInfo
SetPlayerGroundInfo:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9A0C
     nop
    sh $a0, 0x4A($v0)
.L800A9A0C:
    jr $ra
     nop

# @routine world 800A9A14 GetPlayerTerrain
# WHAT IT DOES: Gives the kind of ground below the player's model.
# HOW: The low five bits of its field terrain.
# Entry: nothing. Exit: the kind, 0 without a model.
.section .text.GetPlayerTerrain, "ax", @progbits
.globl GetPlayerTerrain
GetPlayerTerrain:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9A34
     nop
    lhu $v0, 0x4A($v0)
    j .L800A9A38
     andi $v0, $v0, 0x1F
.L800A9A34:
    addu $v0, $zero, $zero
.L800A9A38:
    jr $ra
     nop

# @routine world 800A9A40 GetPlayerRegion
# WHAT IT DOES: Gives bits 9 to 13 of what the ground below the player's model is.
# HOW: Shifts its field terrain.
# Entry: nothing. Exit: the number, 0 without a model.
.section .text.GetPlayerRegion, "ax", @progbits
.globl GetPlayerRegion
GetPlayerRegion:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9A68
     nop
    lhu $v0, 0x4A($v0)
    nop
    srl $v0, $v0, 9
    j .L800A9A6C
     andi $v0, $v0, 0x1F
.L800A9A68:
    addu $v0, $zero, $zero
.L800A9A6C:
    jr $ra
     nop

# @routine world 800A9A74 IsPlayerOnChocoboTracks
# WHAT IT DOES: Gives the top bit of what the ground below the player's model is.
# HOW: Shifts its field terrain.
# Entry: nothing. Exit: 1 or 0; 0 without a model.
.section .text.IsPlayerOnChocoboTracks, "ax", @progbits
.globl IsPlayerOnChocoboTracks
IsPlayerOnChocoboTracks:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9A94
     nop
    lhu $v0, 0x4A($v0)
    j .L800A9A98
     srl $v0, $v0, 15
.L800A9A94:
    addu $v0, $zero, $zero
.L800A9A98:
    jr $ra
     nop

# @routine world 800A9AA0 GetPlayerGroundTrigger
# WHAT IT DOES: Gives the number of the script that belongs to the ground below the player's model.
# HOW: Bits 5 to 7 of its field terrain. From 3 on they name a script.
# Entry: nothing. Exit: the number, 0 without a model.
.section .text.GetPlayerGroundTrigger, "ax", @progbits
.globl GetPlayerGroundTrigger
GetPlayerGroundTrigger:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800A9AC8
     nop
    lhu $v0, 0x4A($v0)
    nop
    srl $v0, $v0, 5
    j .L800A9ACC
     andi $v0, $v0, 0x7
.L800A9AC8:
    addu $v0, $zero, $zero
.L800A9ACC:
    jr $ra
     nop

# @routine world 800A9AD4 GetTerrainHeightOffset
# WHAT IT DOES: Gives what is added to the height of a model for the ground it stands on.
# HOW: Kinds 8, 13 and 25 have a fixed value. Kind 19 sinks slowly into ground 3 to 6 and 26 while it stands
#      and comes out while it moves; unit19_sunk holds how deep. All others depend on the ground alone.
# Entry: the ground, of which five bits count, and the kind of model. Exit: the value, 0 or below.
.section .text.GetTerrainHeightOffset, "ax", @progbits
.globl GetTerrainHeightOffset
GetTerrainHeightOffset:
    andi $a1, $a1, 0xFF
    ori $v0, $zero, 0xD
    beq $a1, $v0, .L800A9B1C
     andi $a0, $a0, 0x1F
    slti $v0, $a1, 0xE
    beq $v0, $zero, .L800A9B00
     ori $v0, $zero, 0x8
    beq $a1, $v0, .L800A9C2C
     addiu $v0, $zero, -0xF
    j .L800A9C00
     ori $v0, $zero, 0x1
.L800A9B00:
    ori $v0, $zero, 0x13
    beq $a1, $v0, .L800A9B24
     ori $v0, $zero, 0x19
    beq $a1, $v0, .L800A9C2C
     addu $v0, $zero, $zero
    j .L800A9C00
     ori $v0, $zero, 0x1
.L800A9B1C:
    j .L800A9C2C
     addiu $v0, $zero, -0xF0
.L800A9B24:
    addiu $v0, $a0, -0x3
    sltiu $v0, $v0, 0x4
    bne $v0, $zero, .L800A9B3C
     ori $v0, $zero, 0x1A
    bne $a0, $v0, .L800A9BF8
     ori $v0, $zero, 0x1
.L800A9B3C:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lbu $v0, 0x51($v0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A9B94
     ori $v0, $zero, 0x4
    lui $v0, %hi(unit19_sunk)
    lw $v0, %lo(unit19_sunk)($v0)
    nop
    bgez $v0, .L800A9C2C
     nop
    addiu $v0, $v0, 0x14
    lui $at, %hi(unit19_sunk)
    sw $v0, %lo(unit19_sunk)($at)
    blez $v0, .L800A9BE8
     nop
    lui $at, %hi(unit19_sunk)
    sw $zero, %lo(unit19_sunk)($at)
    j .L800A9BE8
     nop
.L800A9B94:
    beq $a0, $v0, .L800A9BA4
     ori $v0, $zero, 0x6
    bne $a0, $v0, .L800A9BA8
     addiu $a0, $zero, -0xFA
.L800A9BA4:
    addiu $a0, $zero, -0x32
.L800A9BA8:
    lui $v1, %hi(unit19_sunk)
    lw $v1, %lo(unit19_sunk)($v1)
    nop
    slt $v0, $a0, $v1
    beq $v0, $zero, .L800A9BD0
     addiu $v0, $v1, -0xA
    lui $at, %hi(unit19_sunk)
    sw $v0, %lo(unit19_sunk)($at)
    j .L800A9BE8
     nop
.L800A9BD0:
    addiu $v0, $a0, -0x14
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800A9BE8
     nop
    lui $at, %hi(unit19_sunk)
    sw $a0, %lo(unit19_sunk)($at)
.L800A9BE8:
    lui $v0, %hi(unit19_sunk)
    lw $v0, %lo(unit19_sunk)($v0)
    j .L800A9C2C
     nop
.L800A9BF8:
    lui $at, %hi(unit19_sunk)
    sw $zero, %lo(unit19_sunk)($at)
.L800A9C00:
    beq $a0, $v0, .L800A9C28
     ori $v0, $zero, 0x19
    beq $a0, $v0, .L800A9C28
     ori $v0, $zero, 0x4
    beq $a0, $v0, .L800A9C20
     ori $v0, $zero, 0x7
    bne $a0, $v0, .L800A9C2C
     addu $v0, $zero, $zero
.L800A9C20:
    j .L800A9C2C
     addiu $v0, $zero, -0x40
.L800A9C28:
    addiu $v0, $zero, -0xC0
.L800A9C2C:
    jr $ra
     nop

# @routine world 800A9C34 PlaceWorldEntity
# WHAT IT DOES: Puts a model at a place on the map.
# HOW: Brings the place into the map's ring. In the air only the two level parts are taken; on the ground the
#      height is that of the place and what the ground adds. Sets the flag that says it has moved.
# Entry: the model, the place. Exit: nothing.
.section .text.PlaceWorldEntity, "ax", @progbits
.globl PlaceWorldEntity
PlaceWorldEntity:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    addu $s1, $a1, $zero
    beq $s1, $zero, .L800A9D14
     sw $ra, 0x18($sp)
    beq $s0, $zero, .L800A9D14
     nop
    jal WrapWorldPosition
     addu $a0, $s1, $zero
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x80
    beq $v0, $zero, .L800A9C8C
     nop
    lw $v0, 0x0($s1)
    nop
    sw $v0, 0xC($s0)
    lw $v0, 0x8($s1)
    j .L800A9CCC
     sw $v0, 0x14($s0)
.L800A9C8C:
    lw $v0, 0x0($s1)
    lw $v1, 0x4($s1)
    lw $a0, 0x8($s1)
    lw $a1, 0xC($s1)
    sw $v0, 0xC($s0)
    sw $v1, 0x10($s0)
    sw $a0, 0x14($s0)
    sw $a1, 0x18($s0)
    lh $a0, 0x4A($s0)
    lbu $a1, 0x50($s0)
    jal GetTerrainHeightOffset
     nop
    lw $v1, 0x10($s0)
    nop
    addu $v0, $v0, $v1
    sw $v0, 0x10($s0)
.L800A9CCC:
    lhu $v0, 0x4($s1)
    lw $a0, 0xC($s0)
    lw $v1, 0x1C($s0)
    nop
    bne $a0, $v1, .L800A9CF8
     sh $v0, 0x42($s0)
    lw $v1, 0x14($s0)
    lw $v0, 0x24($s0)
    nop
    beq $v1, $v0, .L800A9D04
     nop
.L800A9CF8:
    lbu $v0, 0x51($s0)
    j .L800A9D10
     ori $v0, $v0, 0x1
.L800A9D04:
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0xFE
.L800A9D10:
    sb $v0, 0x51($s0)
.L800A9D14:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A9D2C PlaceActiveEntity
# WHAT IT DOES: Puts the current model at a place on the map.
# HOW: Calls PlaceWorldEntity.
# Entry: the place. Exit: nothing.
.section .text.PlaceActiveEntity, "ax", @progbits
.globl PlaceActiveEntity
PlaceActiveEntity:
    addu $a1, $a0, $zero
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlaceWorldEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A9D58 PlacePlayerEntity
# WHAT IT DOES: Puts the player's model at a place on the map. Nothing is known to call it.
# HOW: Calls PlaceWorldEntity.
# Entry: the place. Exit: nothing.
.section .text.PlacePlayerEntity, "ax", @progbits
.globl PlacePlayerEntity
PlacePlayerEntity:
    addu $a1, $a0, $zero
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlaceWorldEntity
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A9D84 PlacePlayerEntityAtRest
# WHAT IT DOES: Puts the player's model at a place as if it had always been there.
# HOW: Sets the place of the last frame to the same.
# Entry: the place. Exit: nothing.
.section .text.PlacePlayerEntityAtRest, "ax", @progbits
.globl PlacePlayerEntityAtRest
PlacePlayerEntityAtRest:
    addu $a1, $a0, $zero
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal PlaceWorldEntity
     nop
    lui $a2, %hi(player_unit)
    lw $a2, %lo(player_unit)($a2)
    nop
    beq $a2, $zero, .L800A9DD4
     nop
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    lw $a0, 0x14($a2)
    lw $a1, 0x18($a2)
    sw $v0, 0x1C($a2)
    sw $v1, 0x20($a2)
    sw $a0, 0x24($a2)
    sw $a1, 0x28($a2)
.L800A9DD4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800A9DE4 MovePlayerEntitySmoothly
# WHAT IT DOES: Moves the player's model and softens its steps in height for a while.
# HOW: Ground 1 and 25 start the softening for 30 steps, ground 2 and 12 end it. A jump of more than 50 is
#      then held back, and the height follows by 1, 2, 4 and so on until it is reached or passed.
# Entry: the new place. Exit: nothing.
.section .text.MovePlayerEntitySmoothly, "ax", @progbits
.globl MovePlayerEntitySmoothly
MovePlayerEntitySmoothly:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x18($sp)
    jal GetPlayerTerrain
     sw $s1, 0x14($sp)
    addu $s1, $v0, $zero
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    jal PlaceWorldEntity
     addu $a1, $s0, $zero
    ori $v0, $zero, 0x1
    beq $s1, $v0, .L800A9E24
     ori $v0, $zero, 0x19
    bne $s1, $v0, .L800A9E38
     ori $v0, $zero, 0x2
.L800A9E24:
    ori $v0, $zero, 0x1E
    lui $at, %hi(player_soft_steps)
    sw $v0, %lo(player_soft_steps)($at)
    j .L800A9E50
     nop
.L800A9E38:
    beq $s1, $v0, .L800A9E48
     ori $v0, $zero, 0xC
    bne $s1, $v0, .L800A9E50
     nop
.L800A9E48:
    lui $at, %hi(player_soft_steps)
    sw $zero, %lo(player_soft_steps)($at)
.L800A9E50:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    nop
    lbu $a1, 0x51($a0)
    nop
    andi $v0, $a1, 0x80
    bne $v0, $zero, .L800A9FD4
     nop
    lui $v1, %hi(player_soft_steps)
    lw $v1, %lo(player_soft_steps)($v1)
    nop
    beq $v1, $zero, .L800A9FD4
     andi $v0, $a1, 0x1
    lui $a1, %hi(player_height_step)
    lw $a1, %lo(player_height_step)($a1)
    subu $v0, $v1, $v0
    lui $at, %hi(player_soft_steps)
    sw $v0, %lo(player_soft_steps)($at)
    beq $a1, $zero, .L800A9F98
     nop
    lw $v1, 0x10($a0)
    lw $v0, 0x20($a0)
    nop
    slt $v0, $v0, $v1
    blez $a1, .L800A9ECC
     addu $v1, $v0, $zero
    xori $v0, $v0, 0x1
    beq $v0, $zero, .L800A9EF4
     nop
    j .L800A9ED4
     nop
.L800A9ECC:
    beq $v1, $zero, .L800A9EF4
     nop
.L800A9ED4:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    lw $v1, 0x20($v0)
    lui $at, %hi(player_height_step)
    sw $zero, %lo(player_height_step)($at)
    j .L800A9FE4
     sw $v1, 0x10($v0)
.L800A9EF4:
    lui $a0, %hi(player_unit)
    lw $a0, %lo(player_unit)($a0)
    nop
    lbu $v0, 0x51($a0)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800A9F8C
     nop
    lw $a1, 0x10($a0)
    lw $a2, 0x20($a0)
    nop
    slt $v0, $a2, $a1
    beq $v0, $zero, .L800A9F4C
     subu $v0, $a1, $a2
    lui $v1, %hi(player_height_step)
    lw $v1, %lo(player_height_step)($v1)
    nop
    slt $v0, $v1, $v0
    bne $v0, $zero, .L800A9F64
     addu $v0, $a2, $v1
    j .L800A9F7C
     nop
.L800A9F4C:
    lui $v1, %hi(player_height_step)
    lw $v1, %lo(player_height_step)($v1)
    nop
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800A9F7C
     addu $v0, $a2, $v1
.L800A9F64:
    sw $v0, 0x10($a0)
    sll $v0, $v1, 1
    lui $at, %hi(player_height_step)
    sw $v0, %lo(player_height_step)($at)
    j .L800A9FE4
     nop
.L800A9F7C:
    lui $at, %hi(player_height_step)
    sw $zero, %lo(player_height_step)($at)
    j .L800A9FE4
     nop
.L800A9F8C:
    lw $v0, 0x20($a0)
    j .L800A9FE4
     sw $v0, 0x10($a0)
.L800A9F98:
    lw $v0, 0x10($a0)
    lw $v1, 0x20($a0)
    nop
    subu $a1, $v0, $v1
    slti $v0, $a1, -0x32
    bne $v0, $zero, .L800A9FC0
     addiu $v0, $zero, -0x1
    slti $v0, $a1, 0x33
    bne $v0, $zero, .L800A9FE4
     ori $v0, $zero, 0x1
.L800A9FC0:
    sw $v1, 0x10($a0)
    lui $at, %hi(player_height_step)
    sw $v0, %lo(player_height_step)($at)
    j .L800A9FE4
     nop
.L800A9FD4:
    lui $at, %hi(player_height_step)
    sw $zero, %lo(player_height_step)($at)
    lui $at, %hi(player_soft_steps)
    sw $zero, %lo(player_soft_steps)($at)
.L800A9FE4:
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800A9FFC SetPlayerEntityHeight
# WHAT IT DOES: Sets the height of the player's model.
# HOW: Writes it to the place.
# Entry: the height. Exit: nothing.
.section .text.SetPlayerEntityHeight, "ax", @progbits
.globl SetPlayerEntityHeight
SetPlayerEntityHeight:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800AA014
     nop
    sw $a0, 0x10($v0)
.L800AA014:
    jr $ra
     nop

# @routine world 800AA01C HoldPlayerEntityHeight
# WHAT IT DOES: Sets the height of the player's model and keeps it when the model is put back.
# HOW: Sets a flag beside the height, which RestoreActiveEntityPosition and RestorePlayerEntityPosition look at.
# Entry: the height. Exit: nothing.
.section .text.HoldPlayerEntityHeight, "ax", @progbits
.globl HoldPlayerEntityHeight
HoldPlayerEntityHeight:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800AA040
     nop
    lbu $v0, 0x51($v1)
    sw $a0, 0x10($v1)
    ori $v0, $v0, 0x4
    sb $v0, 0x51($v1)
.L800AA040:
    jr $ra
     nop

# @routine world 800AA048 SetPlayerEntityUnreadValue
# WHAT IT DOES: Writes a field of the player's model that nothing here reads. Nothing is known to call it.
# HOW: Writes unk4E.
# Entry: the value. Exit: nothing.
.section .text.SetPlayerEntityUnreadValue, "ax", @progbits
.globl SetPlayerEntityUnreadValue
SetPlayerEntityUnreadValue:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $v0, $zero, .L800AA060
     nop
    sh $a0, 0x4E($v0)
.L800AA060:
    jr $ra
     nop

# @routine world 800AA068 GetActiveEntityPosition
# WHAT IT DOES: Gives the place of the current model.
# HOW: Copies it.
# Entry: where to put it. Exit: nothing is written without a model.
.section .text.GetActiveEntityPosition, "ax", @progbits
.globl GetActiveEntityPosition
GetActiveEntityPosition:
    addu $a3, $a0, $zero
    beq $a3, $zero, .L800AA0A8
     nop
    lui $a2, %hi(current_unit)
    lw $a2, %lo(current_unit)($a2)
    nop
    beq $a2, $zero, .L800AA0A8
     nop
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    lw $a0, 0x14($a2)
    lw $a1, 0x18($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
.L800AA0A8:
    jr $ra
     nop

# @routine world 800AA0B0 GetPlayerEntityPosition
# WHAT IT DOES: Gives the place of the player's model.
# HOW: Copies it.
# Entry: where to put it. Exit: nothing is written without a model.
.section .text.GetPlayerEntityPosition, "ax", @progbits
.globl GetPlayerEntityPosition
GetPlayerEntityPosition:
    addu $a3, $a0, $zero
    beq $a3, $zero, .L800AA0F0
     nop
    lui $a2, %hi(player_unit)
    lw $a2, %lo(player_unit)($a2)
    nop
    beq $a2, $zero, .L800AA0F0
     nop
    lw $v0, 0xC($a2)
    lw $v1, 0x10($a2)
    lw $a0, 0x14($a2)
    lw $a1, 0x18($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
.L800AA0F0:
    jr $ra
     nop

# @routine world 800AA0F8 GetActiveEntityLastPosition
# WHAT IT DOES: Gives the place the current model had in the last frame.
# HOW: Copies it.
# Entry: where to put it. Exit: nothing is written without a model.
.section .text.GetActiveEntityLastPosition, "ax", @progbits
.globl GetActiveEntityLastPosition
GetActiveEntityLastPosition:
    addu $a3, $a0, $zero
    beq $a3, $zero, .L800AA138
     nop
    lui $a2, %hi(current_unit)
    lw $a2, %lo(current_unit)($a2)
    nop
    beq $a2, $zero, .L800AA138
     nop
    lw $v0, 0x1C($a2)
    lw $v1, 0x20($a2)
    lw $a0, 0x24($a2)
    lw $a1, 0x28($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
.L800AA138:
    jr $ra
     nop

# @routine world 800AA140 GetPlayerEntityLastPosition
# WHAT IT DOES: Gives the place the player's model had in the last frame.
# HOW: Copies it.
# Entry: where to put it. Exit: nothing is written without a model.
.section .text.GetPlayerEntityLastPosition, "ax", @progbits
.globl GetPlayerEntityLastPosition
GetPlayerEntityLastPosition:
    addu $a3, $a0, $zero
    beq $a3, $zero, .L800AA180
     nop
    lui $a2, %hi(player_unit)
    lw $a2, %lo(player_unit)($a2)
    nop
    beq $a2, $zero, .L800AA180
     nop
    lw $v0, 0x1C($a2)
    lw $v1, 0x20($a2)
    lw $a0, 0x24($a2)
    lw $a1, 0x28($a2)
    sw $v0, 0x0($a3)
    sw $v1, 0x4($a3)
    sw $a0, 0x8($a3)
    sw $a1, 0xC($a3)
.L800AA180:
    jr $ra
     nop

# @routine world 800AA188 RestoreActiveEntityPosition
# WHAT IT DOES: Puts the current model back where it was in the last frame.
# HOW: A flag can keep its height. The model then counts as not moved.
# Entry: nothing. Exit: nothing.
.section .text.RestoreActiveEntityPosition, "ax", @progbits
.globl RestoreActiveEntityPosition
RestoreActiveEntityPosition:
    lui $a2, %hi(current_unit)
    lw $a2, %lo(current_unit)($a2)
    nop
    beq $a2, $zero, .L800AA200
     nop
    lbu $v0, 0x51($a2)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AA1C4
     nop
    lw $v0, 0x1C($a2)
    lw $v1, 0x24($a2)
    sw $v0, 0xC($a2)
    j .L800AA1E4
     sw $v1, 0x14($a2)
.L800AA1C4:
    lw $v0, 0x1C($a2)
    lw $v1, 0x20($a2)
    lw $a0, 0x24($a2)
    lw $a1, 0x28($a2)
    sw $v0, 0xC($a2)
    sw $v1, 0x10($a2)
    sw $a0, 0x14($a2)
    sw $a1, 0x18($a2)
.L800AA1E4:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xFE
    sb $v0, 0x51($v1)
.L800AA200:
    jr $ra
     nop

# @routine world 800AA208 RestorePlayerEntityPosition
# WHAT IT DOES: Puts the player's model back where it was in the last frame.
# HOW: A flag can keep its height. The model then counts as not moved.
# Entry: nothing. Exit: nothing.
.section .text.RestorePlayerEntityPosition, "ax", @progbits
.globl RestorePlayerEntityPosition
RestorePlayerEntityPosition:
    lui $a2, %hi(player_unit)
    lw $a2, %lo(player_unit)($a2)
    nop
    beq $a2, $zero, .L800AA280
     nop
    lbu $v0, 0x51($a2)
    nop
    andi $v0, $v0, 0x4
    beq $v0, $zero, .L800AA244
     nop
    lw $v0, 0x1C($a2)
    lw $v1, 0x24($a2)
    sw $v0, 0xC($a2)
    j .L800AA264
     sw $v1, 0x14($a2)
.L800AA244:
    lw $v0, 0x1C($a2)
    lw $v1, 0x20($a2)
    lw $a0, 0x24($a2)
    lw $a1, 0x28($a2)
    sw $v0, 0xC($a2)
    sw $v1, 0x10($a2)
    sw $a0, 0x14($a2)
    sw $a1, 0x18($a2)
.L800AA264:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xFE
    sb $v0, 0x51($v1)
.L800AA280:
    jr $ra
     nop

# @routine world 800AA288 HidePlayerEntity
# WHAT IT DOES: Has the player's model not drawn in this frame.
# HOW: Clears its flag.
# Entry: nothing. Exit: nothing.
.section .text.HidePlayerEntity, "ax", @progbits
.globl HidePlayerEntity
HidePlayerEntity:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800AA2AC
     nop
    lbu $v0, 0x51($v1)
    nop
    andi $v0, $v0, 0xFD
    sb $v0, 0x51($v1)
.L800AA2AC:
    jr $ra
     nop

# @routine world 800AA2B4 SetActiveEntityAnimation
# WHAT IT DOES: Sets the pose of the current model.
# HOW: Writes its field pose. 0 lets the model choose by its movement.
# Entry: the pose. Exit: nothing.
.section .text.SetActiveEntityAnimation, "ax", @progbits
.globl SetActiveEntityAnimation
SetActiveEntityAnimation:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    beq $v0, $zero, .L800AA2CC
     nop
    sb $a0, 0x5D($v0)
.L800AA2CC:
    jr $ra
     nop

# @routine world 800AA2D4 GetWorldEntityContact
# WHAT IT DOES: Tests whether two models touch.
# HOW: Both must be on the ground, of a kind below 26, and the second not 21, 22 or 23. When they are nearer
#      than 0x400 in both directions, looks their distance up in the shape of each kind: eight rows of eight
#      bits. The second is looked up from the other side. If they touch and the first one's old place was not
#      nearer to the second, the result is 2.
# Entry: the model that moves, the other one. Exit: 0 not, 1 they touch, 2 they touch but it moves away.
.section .text.GetWorldEntityContact, "ax", @progbits
.globl GetWorldEntityContact
GetWorldEntityContact:
    addu $t0, $a0, $zero
    beq $t0, $zero, .L800AA548
     addu $t1, $zero, $zero
    beq $a1, $zero, .L800AA548
     nop
    beq $t0, $a1, .L800AA548
     nop
    lbu $v0, 0x51($t0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AA548
     nop
    lbu $v0, 0x51($a1)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AA548
     nop
    lbu $v0, 0x50($t0)
    nop
    sltiu $v0, $v0, 0x1A
    beq $v0, $zero, .L800AA548
     nop
    lbu $v1, 0x50($a1)
    nop
    sltiu $v0, $v1, 0x1A
    beq $v0, $zero, .L800AA548
     nop
    lbu $v0, 0x50($a1)
    nop
    addiu $v0, $v0, -0x15
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L800AA548
     nop
    ori $v0, $zero, 0x17
    beq $v1, $v0, .L800AA548
     nop
    lui $v0, 0x2
    lw $a0, 0xC($a1)
    lw $v1, 0xC($t0)
    ori $v0, $v0, 0x4000
    subu $a2, $a0, $v1
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800AA398
     lui $v0, 0xFFFB
    lui $v0, 0xFFFD
    ori $v0, $v0, 0xC000
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800AA3A0
     lui $v0, 0x4
.L800AA398:
    ori $v0, $v0, 0x8000
    addu $a2, $a2, $v0
.L800AA3A0:
    lui $v0, 0x1
    lw $a0, 0x14($a1)
    lw $v1, 0x14($t0)
    ori $v0, $v0, 0xC000
    subu $v1, $a0, $v1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AA3D4
     lui $v0, 0xFFFC
    lui $v0, 0xFFFE
    ori $v0, $v0, 0x4000
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AA3DC
     lui $v0, 0x3
.L800AA3D4:
    ori $v0, $v0, 0x8000
    addu $v1, $v1, $v0
.L800AA3DC:
    bgez $a2, .L800AA3E8
     addu $a3, $a2, $zero
    subu $a3, $zero, $a3
.L800AA3E8:
    slti $v0, $a3, 0x400
    beq $v0, $zero, .L800AA548
     nop
    bgez $v1, .L800AA400
     addu $a0, $v1, $zero
    subu $a0, $zero, $a0
.L800AA400:
    slti $v0, $a0, 0x400
    beq $v0, $zero, .L800AA548
     nop
    addiu $v0, $a2, 0x400
    sra $a2, $v0, 8
    addiu $v0, $v1, 0x400
    sra $v1, $v0, 8
    sltiu $v0, $a2, 0x8
    beq $v0, $zero, .L800AA548
     addu $a3, $a3, $a0
    sltiu $v0, $v1, 0x8
    beq $v0, $zero, .L800AA548
     nop
    lbu $v0, 0x50($t0)
    lui $a0, %hi(unit_shapes)
    addiu $a0, $a0, %lo(unit_shapes)
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    addu $v0, $v0, $v1
    lbu $v0, 0x0($v0)
    nop
    srav $v0, $v0, $a2
    andi $v0, $v0, 0x1
    bne $v0, $zero, .L800AA498
     addu $t1, $zero, $zero
    lbu $v0, 0x50($a1)
    nop
    sll $v0, $v0, 3
    addu $v0, $v0, $a0
    addiu $v0, $v0, 0x7
    subu $v0, $v0, $v1
    ori $v1, $zero, 0x7
    lbu $v0, 0x0($v0)
    subu $v1, $v1, $a2
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800AA49C
     nop
.L800AA498:
    ori $t1, $zero, 0x1
.L800AA49C:
    beq $t1, $zero, .L800AA548
     nop
    lui $v0, 0x2
    lw $a0, 0xC($a1)
    lw $v1, 0x1C($t0)
    ori $v0, $v0, 0x4000
    subu $a2, $a0, $v1
    slt $v0, $v0, $a2
    bne $v0, $zero, .L800AA4D8
     lui $v0, 0xFFFB
    lui $v0, 0xFFFD
    ori $v0, $v0, 0xC000
    slt $v0, $a2, $v0
    beq $v0, $zero, .L800AA4E0
     lui $v0, 0x4
.L800AA4D8:
    ori $v0, $v0, 0x8000
    addu $a2, $a2, $v0
.L800AA4E0:
    lui $v0, 0x1
    lw $a0, 0x14($a1)
    lw $v1, 0x24($t0)
    ori $v0, $v0, 0xC000
    subu $v1, $a0, $v1
    slt $v0, $v0, $v1
    bne $v0, $zero, .L800AA514
     lui $v0, 0xFFFC
    lui $v0, 0xFFFE
    ori $v0, $v0, 0x4000
    slt $v0, $v1, $v0
    beq $v0, $zero, .L800AA51C
     lui $v0, 0x3
.L800AA514:
    ori $v0, $v0, 0x8000
    addu $v1, $v1, $v0
.L800AA51C:
    bgez $a2, .L800AA528
     addu $v0, $a2, $zero
    subu $v0, $zero, $v0
.L800AA528:
    bgez $v1, .L800AA534
     nop
    subu $v1, $zero, $v1
.L800AA534:
    addu $v0, $v0, $v1
    slt $v0, $a3, $v0
    bne $v0, $zero, .L800AA548
     nop
    ori $t1, $zero, 0x2
.L800AA548:
    jr $ra
     addu $v0, $t1, $zero

# @routine world 800AA550 FindTouchedEntity
# WHAT IT DOES: Finds the model the current one runs into.
# HOW: Tests it against all in the list and keeps the first that is touched. Kind 13 is left out on map 0.
#      The parameter is not looked at.
# Entry: the current model. Exit: the model in the way, NULL for none or when the current one moves away from it.
.section .text.FindTouchedEntity, "ax", @progbits
.globl FindTouchedEntity
FindTouchedEntity:
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    addiu $sp, $sp, -0x20
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    beq $v0, $zero, .L800AA5EC
     sw $ra, 0x18($sp)
    lbu $v1, 0x50($v0)
    ori $v0, $zero, 0xD
    bne $v1, $v0, .L800AA594
     nop
    jal GetWorldMapKind
     nop
    beq $v0, $zero, .L800AA5F0
     slti $v0, $s1, 0x2
.L800AA594:
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    nop
    beq $s0, $zero, .L800AA5F0
     slti $v0, $s1, 0x2
.L800AA5A8:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    jal GetWorldEntityContact
     addu $a1, $s0, $zero
    addu $s1, $v0, $zero
    bne $s1, $zero, .L800AA5D4
     nop
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AA5A8
     nop
.L800AA5D4:
    beq $s0, $zero, .L800AA5F0
     slti $v0, $s1, 0x2
    lui $v0, %hi(current_unit)
    lw $v0, %lo(current_unit)($v0)
    nop
    sw $s0, 0x4($v0)
.L800AA5EC:
    slti $v0, $s1, 0x2
.L800AA5F0:
    subu $v0, $zero, $v0
    and $v0, $s0, $v0
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine world 800AA610 StopActiveEntityAtOthers
# WHAT IT DOES: Stops the current model when another is in its way.
# HOW: Looks for one and puts the current model back to its last place.
# Entry: nothing. Exit: the model in the way or NULL.
.section .text.StopActiveEntityAtOthers, "ax", @progbits
.globl StopActiveEntityAtOthers
StopActiveEntityAtOthers:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal FindTouchedEntity
     sw $s0, 0x10($sp)
    addu $s0, $v0, $zero
    beq $s0, $zero, .L800AA640
     addu $v0, $s0, $zero
    jal RestoreActiveEntityPosition
     nop
    addu $v0, $s0, $zero
.L800AA640:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine world 800AA654 GetTouchedEntity
# WHAT IT DOES: Gives the model the current one ran into. Nothing is known to call it.
# HOW: Reads its field touched.
# Entry: nothing. Exit: the model or NULL.
.section .text.GetTouchedEntity, "ax", @progbits
.globl GetTouchedEntity
GetTouchedEntity:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800AA66C
     addu $v0, $zero, $zero
    lw $v0, 0x4($v1)
.L800AA66C:
    jr $ra
     nop

# @routine world 800AA674 ShowPlayerEntity
# WHAT IT DOES: Has the player's model drawn in this frame.
# HOW: Sets its flag.
# Entry: nothing. Exit: nothing.
.section .text.ShowPlayerEntity, "ax", @progbits
.globl ShowPlayerEntity
ShowPlayerEntity:
    lui $v1, %hi(player_unit)
    lw $v1, %lo(player_unit)($v1)
    nop
    beq $v1, $zero, .L800AA698
     nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x51($v1)
.L800AA698:
    jr $ra
     nop

# @routine world 800AA6A0 PlaceEntitiesOnMesh
# WHAT IT DOES: Finds the ground below all models that stand on a block, but the player's.
# HOW: Has the block's triangles searched, which gives the height and what the ground is. A model that is not in
#      the air is set on it. All of them are drawn. Then does the same for two other kinds of things.
# Entry: the block. Exit: nothing.
.section .text.PlaceEntitiesOnMesh, "ax", @progbits
.globl PlaceEntitiesOnMesh
PlaceEntitiesOnMesh:
    addiu $sp, $sp, -0x40
    sw $s0, 0x30($sp)
    lui $s0, %hi(active_units)
    lw $s0, %lo(active_units)($s0)
    sw $s1, 0x34($sp)
    addu $s1, $a0, $zero
    beq $s0, $zero, .L800AA784
     sw $ra, 0x38($sp)
.L800AA6C0:
    lui $v0, %hi(player_unit)
    lw $v0, %lo(player_unit)($v0)
    nop
    beq $s0, $v0, .L800AA774
     addiu $a0, $s0, 0xC
    addiu $a1, $sp, 0x20
    addiu $a2, $sp, 0x28
    jal GetWorldMeshPlace
     addiu $a3, $sp, 0x2A
    lh $v1, 0x28($sp)
    lh $v0, 0x10($s1)
    nop
    bne $v1, $v0, .L800AA774
     nop
    lh $v1, 0x2A($sp)
    lh $v0, 0x12($s1)
    nop
    bne $v1, $v0, .L800AA774
     addu $a0, $s1, $zero
    addiu $a1, $sp, 0x20
    addiu $a2, $s0, 0x60
    addiu $v0, $s0, 0x4A
    sw $zero, 0x10($sp)
    sw $v0, 0x14($sp)
    lbu $v0, 0x50($s0)
    addiu $a3, $s0, 0x42
    jal FindWorldGround
     sw $v0, 0x18($sp)
    lbu $v0, 0x51($s0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800AA764
     nop
    lh $a0, 0x4A($s0)
    lbu $a1, 0x50($s0)
    jal GetTerrainHeightOffset
     nop
    lh $v1, 0x42($s0)
    nop
    addu $v1, $v1, $v0
    sw $v1, 0x10($s0)
.L800AA764:
    lbu $v0, 0x51($s0)
    nop
    ori $v0, $v0, 0x2
    sb $v0, 0x51($s0)
.L800AA774:
    lw $s0, 0x0($s0)
    nop
    bne $s0, $zero, .L800AA6C0
     nop
.L800AA784:
    jal PlaceMidgarZolom
     addu $a0, $s1, $zero
    jal ExtendChocoboPath
     addu $a0, $s1, $zero
    lw $ra, 0x38($sp)
    lw $s1, 0x34($sp)
    lw $s0, 0x30($sp)
    addiu $sp, $sp, 0x40
    jr $ra
     nop

# @routine world 800AA7AC MoveActiveEntity
# WHAT IT DOES: Moves the current model by a step.
# HOW: Adds it, brings the place back into the map's ring and marks the model as moved.
# Entry: the step in x and z. Exit: nothing.
.section .text.MoveActiveEntity, "ax", @progbits
.globl MoveActiveEntity
MoveActiveEntity:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    beq $v1, $zero, .L800AA8A0
     nop
    bne $a0, $zero, .L800AA7D0
     nop
    beq $a1, $zero, .L800AA8A0
     nop
.L800AA7D0:
    lw $v0, 0xC($v1)
    nop
    addu $v0, $a0, $v0
    sw $v0, 0xC($v1)
    lw $v0, 0x14($v1)
    lw $a0, 0xC($v1)
    addu $v0, $a1, $v0
    bgez $a0, .L800AA804
     sw $v0, 0x14($v1)
    lui $v0, 0x4
    ori $v0, $v0, 0x8000
    addu $v0, $a0, $v0
    sw $v0, 0xC($v1)
.L800AA804:
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    lui $v0, 0x4
    lw $v1, 0xC($a0)
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AA838
     lui $v0, 0xFFFB
    ori $v0, $v0, 0x8000
    addu $v0, $v1, $v0
    sw $v0, 0xC($a0)
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
.L800AA838:
    nop
    lw $v1, 0x14($a0)
    nop
    bgez $v1, .L800AA868
     lui $v0, 0x3
    ori $v0, $v0, 0x8000
    addu $v0, $v1, $v0
    sw $v0, 0x14($a0)
    lui $a0, %hi(current_unit)
    lw $a0, %lo(current_unit)($a0)
    lui $v0, 0x3
    lw $v1, 0x14($a0)
.L800AA868:
    ori $v0, $v0, 0x7FFF
    slt $v0, $v0, $v1
    beq $v0, $zero, .L800AA884
     lui $v0, 0xFFFC
    ori $v0, $v0, 0x8000
    addu $v0, $v1, $v0
    sw $v0, 0x14($a0)
.L800AA884:
    lui $v1, %hi(current_unit)
    lw $v1, %lo(current_unit)($v1)
    nop
    lbu $v0, 0x51($v1)
    nop
    ori $v0, $v0, 0x1
    sb $v0, 0x51($v1)
.L800AA8A0:
    jr $ra
     nop

# @routine world 800AA8A8 SetPlayerEntityTilt
# WHAT IT DOES: Sets how the player's model is turned while it is in the air.
# HOW: Keeps the three angles for the drawing.
# Entry: the angles about x, y and z. Exit: nothing.
.section .text.SetPlayerEntityTilt, "ax", @progbits
.globl SetPlayerEntityTilt
SetPlayerEntityTilt:
    lui $at, %hi(player_air_angle_x)
    sh $a0, %lo(player_air_angle_x)($at)
    lui $at, %hi(player_air_angle_y)
    sh $a1, %lo(player_air_angle_y)($at)
    lui $at, %hi(player_air_angle_z)
    sh $a2, %lo(player_air_angle_z)($at)
    jr $ra
     nop
