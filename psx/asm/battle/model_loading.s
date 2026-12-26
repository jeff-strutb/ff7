# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B38E0 LoadEnemyModels
# WHAT IT DOES: Starts to load the model of the first kind of enemy.
# HOW: The routine that takes it in starts the next one.
# Entry: nothing. Exit: nothing.
.section .text.LoadEnemyModels, "ax", @progbits
.globl LoadEnemyModels
LoadEnemyModels:
    addiu $sp, $sp, -0x18
    lui $v1, %hi(enemyModelFiles)
    addiu $v1, $v1, %lo(enemyModelFiles)
    lui $v0, %hi(D_800F7DF8)
    lw $v0, %lo(D_800F7DF8)($v0)
    sw $ra, 0x10($sp)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    lui $a3, %hi(FinishFirstEnemyModel)
    addiu $a3, $a3, %lo(FinishFirstEnemyModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3934 FinishThirdEnemyModel
# WHAT IT DOES: Takes in the model of the third kind of enemy.
# HOW: First its textures, then the model.
# Entry: nothing. Exit: nothing; three models are ready. The disc's reader calls it.
.section .text.FinishThirdEnemyModel, "ax", @progbits
.globl FinishThirdEnemyModel
FinishThirdEnemyModel:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal LoadEnemyTextures
     ori $a0, $zero, 0x2
    jal UnpackEnemyModel
     ori $a0, $zero, 0x2
    ori $v0, $zero, 0x3
    lui $at, %hi(battleModelsReady)
    sb $v0, %lo(battleModelsReady)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3968 FinishSecondEnemyModel
# WHAT IT DOES: Takes in the model of the second kind of enemy and starts to load the third.
# HOW: The third model begins where the second ends.
# Entry: nothing. Exit: nothing; two models are ready. The disc's reader calls it.
.section .text.FinishSecondEnemyModel, "ax", @progbits
.globl FinishSecondEnemyModel
FinishSecondEnemyModel:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal LoadEnemyTextures
     ori $a0, $zero, 0x1
    jal UnpackEnemyModel
     ori $a0, $zero, 0x1
    lui $a0, %hi(D_800F8394)
    lw $a0, %lo(D_800F8394)($a0)
    ori $v1, $zero, 0x2
    lui $at, %hi(battleModelsReady)
    sb $v1, %lo(battleModelsReady)($at)
    lui $v1, %hi(formationShown)
    lbu $v1, %lo(formationShown)($v1)
    addu $v0, $v0, $a0
    sltiu $v1, $v1, 0x3
    lui $at, %hi(D_800F8398)
    sw $v0, %lo(D_800F8398)($at)
    bne $v1, $zero, .L800B39F4
     nop
    lui $a1, %hi(enemyModelFiles)
    addiu $a1, $a1, %lo(enemyModelFiles)
    lui $v0, %hi(D_800F7E00)
    lw $v0, %lo(D_800F7E00)($v0)
    nop
    sll $v0, $v0, 3
    addu $v1, $v0, $a1
    addu $a1, $a1, $v0
    lw $a0, 0x0($v1)
    lw $a1, 0x4($a1)
    lui $a3, %hi(FinishThirdEnemyModel)
    addiu $a3, $a3, %lo(FinishThirdEnemyModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
.L800B39F4:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3A04 FinishFirstEnemyModel
# WHAT IT DOES: Takes in the model of the first kind of enemy and starts to load the second.
# HOW: The second model begins where the first ends.
# Entry: nothing. Exit: nothing; one model is ready. The disc's reader calls it.
.section .text.FinishFirstEnemyModel, "ax", @progbits
.globl FinishFirstEnemyModel
FinishFirstEnemyModel:
    addiu $sp, $sp, -0x18
    addu $a0, $zero, $zero
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800F8390)
    addiu $s0, $s0, %lo(D_800F8390)
    lui $v0, %hi(enemyModelMemory)
    addiu $v0, $v0, %lo(enemyModelMemory)
    sw $ra, 0x14($sp)
    jal LoadEnemyTextures
     sw $v0, 0x0($s0)
    jal UnpackEnemyModel
     addu $a0, $zero, $zero
    lw $a0, 0x0($s0)
    ori $v1, $zero, 0x1
    lui $at, %hi(battleModelsReady)
    sb $v1, %lo(battleModelsReady)($at)
    lui $v1, %hi(formationShown)
    lbu $v1, %lo(formationShown)($v1)
    addu $v0, $v0, $a0
    sltiu $v1, $v1, 0x2
    lui $at, %hi(D_800F8394)
    sw $v0, %lo(D_800F8394)($at)
    bne $v1, $zero, .L800B3AA4
     nop
    lui $a1, %hi(enemyModelFiles)
    addiu $a1, $a1, %lo(enemyModelFiles)
    lui $v0, %hi(D_800F7DFC)
    lw $v0, %lo(D_800F7DFC)($v0)
    nop
    sll $v0, $v0, 3
    addu $v1, $v0, $a1
    addu $a1, $a1, $v0
    lw $a0, 0x0($v1)
    lw $a1, 0x4($a1)
    lui $a3, %hi(FinishSecondEnemyModel)
    addiu $a3, $a3, %lo(FinishSecondEnemyModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
.L800B3AA4:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3AB8 FinishFirstMemberModel
# WHAT IT DOES: Takes in the model of the first member of the party and starts to load the next.
# HOW: Each member has a place of its own in memory. When there is no next member, the party is ready.
# Entry: nothing. Exit: nothing. The disc's reader calls it.
.section .text.FinishFirstMemberModel, "ax", @progbits
.globl FinishFirstMemberModel
FinishFirstMemberModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800FA9C6)
    addiu $s0, $s0, %lo(D_800FA9C6)
    sw $ra, 0x14($sp)
    lh $v1, 0x0($s0)
    nop
    sll $a0, $v1, 2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(partyModelMemory)
    addiu $v1, $v1, %lo(partyModelMemory)
    addu $v0, $v0, $v1
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lh $a0, 0x0($s0)
    jal FinishPartyModel
     nop
    lh $a0, 0x0($s0)
    jal ReadMemberWeaponModel
     nop
    lui $a1, %hi(D_800FA9C8)
    lh $a1, %lo(D_800FA9C8)($a1)
    ori $v0, $zero, 0xC8
    beq $a1, $v0, .L800B3B64
     sll $a1, $a1, 3
    lui $v0, %hi(partyModelFiles)
    addiu $v0, $v0, %lo(partyModelFiles)
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    lui $a3, %hi(FinishSecondMemberModel)
    addiu $a3, $a3, %lo(FinishSecondMemberModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
    j .L800B3B70
     nop
.L800B3B64:
    ori $v0, $zero, 0x3
    lui $at, %hi(battleModelsReady)
    sb $v0, %lo(battleModelsReady)($at)
.L800B3B70:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3B84 FinishSecondMemberModel
# WHAT IT DOES: Takes in the model of the second member of the party and starts to load the next.
# HOW: Each member has a place of its own in memory. When there is no next member, the party is ready.
# Entry: nothing. Exit: nothing. The disc's reader calls it.
.section .text.FinishSecondMemberModel, "ax", @progbits
.globl FinishSecondMemberModel
FinishSecondMemberModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800FA9CA)
    addiu $s0, $s0, %lo(D_800FA9CA)
    sw $ra, 0x14($sp)
    lh $v1, 0x0($s0)
    nop
    sll $a0, $v1, 2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(partyModelMemory)
    addiu $v1, $v1, %lo(partyModelMemory)
    addu $v0, $v0, $v1
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lh $a0, 0x0($s0)
    jal FinishPartyModel
     nop
    lh $a0, 0x0($s0)
    jal ReadMemberWeaponModel
     nop
    lui $a1, %hi(D_800FA9CC)
    lh $a1, %lo(D_800FA9CC)($a1)
    ori $v0, $zero, 0xC8
    beq $a1, $v0, .L800B3C30
     sll $a1, $a1, 3
    lui $v0, %hi(partyModelFiles)
    addiu $v0, $v0, %lo(partyModelFiles)
    addu $v1, $a1, $v0
    addu $v0, $v0, $a1
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    lui $a3, %hi(FinishThirdMemberModel)
    addiu $a3, $a3, %lo(FinishThirdMemberModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
    j .L800B3C3C
     nop
.L800B3C30:
    ori $v0, $zero, 0x3
    lui $at, %hi(battleModelsReady)
    sb $v0, %lo(battleModelsReady)($at)
.L800B3C3C:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3C50 FinishThirdMemberModel
# WHAT IT DOES: Takes in the model of the third member of the party.
# HOW: Like the two before it, but nothing is left to load.
# Entry: nothing. Exit: nothing; the party is ready. The disc's reader calls it.
.section .text.FinishThirdMemberModel, "ax", @progbits
.globl FinishThirdMemberModel
FinishThirdMemberModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(D_800FA9CE)
    addiu $s0, $s0, %lo(D_800FA9CE)
    sw $ra, 0x14($sp)
    lh $v1, 0x0($s0)
    nop
    sll $a0, $v1, 2
    sll $v0, $v1, 4
    subu $v0, $v0, $v1
    sll $v0, $v0, 12
    lui $v1, %hi(partyModelMemory)
    addiu $v1, $v1, %lo(partyModelMemory)
    addu $v0, $v0, $v1
    lui $at, %hi(loadedModels)
    addiu $at, $at, %lo(loadedModels)
    addu $at, $at, $a0
    sw $v0, 0x0($at)
    lh $a0, 0x0($s0)
    jal FinishPartyModel
     nop
    lh $a0, 0x0($s0)
    jal ReadMemberWeaponModel
     nop
    ori $v0, $zero, 0x3
    lui $at, %hi(battleModelsReady)
    sb $v0, %lo(battleModelsReady)($at)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3CD0 FinishFrogTextures
# WHAT IT DOES: Takes in the textures of the frog and starts to load the first member of the party.
# HOW: The frog's model itself is part of the battle program.
# Entry: nothing. Exit: nothing. The disc's reader calls it.
.section .text.FinishFrogTextures, "ax", @progbits
.globl FinishFrogTextures
FinishFrogTextures:
    addiu $sp, $sp, -0x18
    lui $a0, 0x801B
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    sw $ra, 0x10($sp)
    jal EffectTexturesLoad
     addu $a3, $zero, $zero
    lui $v0, %hi(partyModelsToLoad)
    lh $v0, %lo(partyModelsToLoad)($v0)
    lui $v1, %hi(partyModelFiles)
    addiu $v1, $v1, %lo(partyModelFiles)
    sll $v0, $v0, 3
    addu $a0, $v0, $v1
    addu $v1, $v1, $v0
    lw $a0, 0x0($a0)
    lw $a1, 0x4($v1)
    lui $a3, %hi(FinishFirstMemberModel)
    addiu $a3, $a3, %lo(FinishFirstMemberModel)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B3D38 StartLoadingPartyModels
# WHAT IT DOES: Starts to load the models of the party.
# HOW: Chooses the model of each member, then loads the frog's textures; what follows is a chain of loads.
# Entry: nothing. Exit: nothing.
.section .text.StartLoadingPartyModels, "ax", @progbits
.globl StartLoadingPartyModels
StartLoadingPartyModels:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ChoosePlayerModels
     nop
    lui $v0, %hi(frogModelFile)
    addiu $v0, $v0, %lo(frogModelFile)
    ori $a0, $zero, 0x755E
    ori $a1, $zero, 0xA800
    lui $a3, %hi(FinishFrogTextures)
    addiu $a3, $a3, %lo(FinishFrogTextures)
    lui $at, %hi(frogModel)
    sw $v0, %lo(frogModel)($at)
    jal DiscReadPacked
     lui $a2, 0x801B
    jal CheckEffectThread
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
