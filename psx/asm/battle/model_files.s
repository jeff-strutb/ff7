# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800B5C1C ReadMemberWeaponModel
# WHAT IT DOES: Copies the model of a member of the party and of its weapon out of the loaded file.
# HOW: The file holds all the weapons the character can carry. The member's record says which one is in its hand.
# Entry: the member. Exit: nothing.
.section .text.ReadMemberWeaponModel, "ax", @progbits
.globl ReadMemberWeaponModel
ReadMemberWeaponModel:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(StartLoadedProgram)
    sll $a0, $s0, 4
    subu $a0, $a0, $s0
    sll $a0, $a0, 12
    lui $v1, %hi(partyModelMemory)
    addiu $v1, $v1, %lo(partyModelMemory)
    sw $ra, 0x18($sp)
    lw $v0, %lo(StartLoadedProgram)($s1)
    addu $a0, $a0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801AFFC0)
    addu $at, $v0, $at
    lw $a2, %lo(D_801AFFC0)($at)
    jal MemoryCopyFast
     lui $a1, 0x801B
    jal GetMemberBattleRecord
     addu $a0, $s0, $zero
    sll $a0, $s0, 8
    addu $a0, $a0, $s0
    sll $a0, $a0, 2
    subu $a0, $a0, $s0
    sll $a0, $a0, 2
    lui $v1, %hi(partyWeaponModels)
    addiu $v1, $v1, %lo(partyWeaponModels)
    addu $a0, $a0, $v1
    lbu $v1, 0x411($v0)
    lw $v0, %lo(StartLoadedProgram)($s1)
    andi $v1, $v1, 0xF
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_801AFFC4)
    addu $at, $v0, $at
    lw $a1, %lo(D_801AFFC4)($at)
    ori $a2, $zero, 0x1000
    jal MemoryCopyFast
     addu $a1, $a1, $s1
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine battle 800B5CD4 UnpackEnemyModel
# WHAT IT DOES: Copies the model of an enemy out of the loaded file.
# HOW: The textures behind it stay out.
# Entry: the kind of enemy, 0 to 2. Exit: the size of the model.
.section .text.UnpackEnemyModel, "ax", @progbits
.globl UnpackEnemyModel
UnpackEnemyModel:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    lui $s0, %hi(StartLoadedProgram)
    sll $a0, $a0, 2
    sw $ra, 0x14($sp)
    lw $v0, %lo(StartLoadedProgram)($s0)
    lui $at, %hi(D_800F8390)
    addiu $at, $at, %lo(D_800F8390)
    addu $at, $at, $a0
    lw $a0, 0x0($at)
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $a2, 0x0($v0)
    jal MemoryCopyFast
     lui $a1, 0x801B
    lw $v0, %lo(StartLoadedProgram)($s0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s0
    lw $v0, 0x0($v0)
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800B5D38 LoadEnemyTextures
# WHAT IT DOES: Sends the textures of an enemy to the video memory and hands them to every enemy of that kind.
# HOW: Each kind has its own texture page; one stage needs other pages.
# Entry: the kind of enemy, 0 to 2. Exit: nothing.
.section .text.LoadEnemyTextures, "ax", @progbits
.globl LoadEnemyTextures
LoadEnemyTextures:
    addiu $sp, $sp, -0x28
    sw $s1, 0x14($sp)
    addu $s1, $a0, $zero
    sw $s2, 0x18($sp)
    lui $s2, %hi(StartLoadedProgram)
    lui $v1, %hi(battleSetup)
    lhu $v1, %lo(battleSetup)($v1)
    ori $v0, $zero, 0x4E
    sw $ra, 0x20($sp)
    sw $s3, 0x1C($sp)
    bne $v1, $v0, .L800B5D90
     sw $s0, 0x10($sp)
    addiu $a1, $s1, 0x13
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    lw $v0, %lo(StartLoadedProgram)($s2)
    addu $a2, $zero, $zero
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x0($v0)
    j .L800B5DC4
     addu $a3, $zero, $zero
.L800B5D90:
    addiu $a1, $s1, 0x12
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addu $a2, $zero, $zero
    addiu $v1, $s1, 0x3
    sll $a3, $v1, 1
    addu $a3, $a3, $v1
    lw $v0, %lo(StartLoadedProgram)($s2)
    sll $a3, $a3, 16
    sll $v0, $v0, 2
    addu $v0, $v0, $s2
    lw $a0, 0x0($v0)
    sra $a3, $a3, 16
.L800B5DC4:
    jal EffectTexturesLoad
     addu $a0, $a0, $s2
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    ori $s0, $zero, 0x4
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    beq $v0, $zero, .L800B5E44
     addiu $s3, $s1, 0x3
    addu $s1, $zero, $zero
.L800B5DEC:
    lui $at, %hi(picture_enemies)
    addiu $at, $at, %lo(picture_enemies)
    addu $at, $at, $s1
    lh $v0, 0x0($at)
    nop
    bne $v0, $s3, .L800B5E28
     addiu $s1, $s1, 0xC
    lw $v0, %lo(StartLoadedProgram)($s2)
    nop
    sll $v0, $v0, 2
    addu $v0, $s2, $v0
    lw $a0, 0x0($v0)
    addu $a1, $s0, $zero
    jal KeepActorPalettes
     addu $a0, $s2, $a0
.L800B5E28:
    lui $v0, %hi(picture_enemy_count)
    lbu $v0, %lo(picture_enemy_count)($v0)
    addiu $s0, $s0, 0x1
    addiu $v0, $v0, 0x4
    slt $v0, $s0, $v0
    bne $v0, $zero, .L800B5DEC
     nop
.L800B5E44:
    lw $ra, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine battle 800B5E64 FinishPartyModel
# WHAT IT DOES: Sends the textures of a member of the party to the video memory.
# HOW: Each of the three has its own texture page and palettes. The marks above the member hang on its root.
# Entry: the member. Exit: nothing.
.section .text.FinishPartyModel, "ax", @progbits
.globl FinishPartyModel
FinishPartyModel:
    addiu $sp, $sp, -0x28
    sw $s2, 0x18($sp)
    addu $s2, $a0, $zero
    ori $v0, $zero, 0x1
    sw $ra, 0x24($sp)
    sw $s4, 0x20($sp)
    sw $s3, 0x1C($sp)
    sw $s1, 0x14($sp)
    beq $s2, $v0, .L800B5ECC
     sw $s0, 0x10($sp)
    slti $v0, $s2, 0x2
    beq $v0, $zero, .L800B5EA8
     nop
    beq $s2, $zero, .L800B5EBC
     sll $v0, $s2, 4
    j .L800B5EEC
     nop
.L800B5EA8:
    ori $v0, $zero, 0x2
    beq $s2, $v0, .L800B5EDC
     sll $v0, $s2, 4
    j .L800B5EEC
     nop
.L800B5EBC:
    addu $a1, $zero, $zero
    addu $s3, $zero, $zero
    j .L800B5EE8
     addu $s4, $zero, $zero
.L800B5ECC:
    ori $a1, $zero, 0x10
    ori $s3, $zero, 0x1
    j .L800B5EE8
     ori $s4, $zero, 0xC0
.L800B5EDC:
    ori $a1, $zero, 0x11
    ori $s3, $zero, 0x2
    ori $s4, $zero, 0x180
.L800B5EE8:
    sll $v0, $s2, 4
.L800B5EEC:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $v0
    lb $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L800B5FA0
     lui $s1, %hi(StartLoadedProgram)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    sll $s0, $s2, 1
    addu $s0, $s0, $s2
    sll $a3, $s0, 16
    lw $v0, %lo(StartLoadedProgram)($s1)
    addu $a2, $zero, $zero
    sll $v0, $v0, 2
    lui $at, %hi(D_801AFFC0)
    addu $at, $v0, $at
    lw $a0, %lo(D_801AFFC0)($at)
    sra $a3, $a3, 16
    jal EffectTexturesLoad
     addu $a0, $a0, $s1
    lw $v0, %lo(StartLoadedProgram)($s1)
    nop
    sll $v0, $v0, 2
    lui $at, %hi(D_801AFFC0)
    addu $at, $v0, $at
    lw $a0, %lo(D_801AFFC0)($at)
    addu $a1, $s3, $zero
    jal KeepActorPalettes
     addu $a0, $a0, $s1
    sll $v0, $s0, 5
    subu $v0, $v0, $s0
    sll $v0, $v0, 3
    subu $v0, $v0, $s2
    sll $v0, $v0, 2
    lui $a1, %hi(D_80151A24)
    addiu $a1, $a1, %lo(D_80151A24)
    addu $a0, $v0, $a1
    addu $a1, $a1, $v0
    lui $at, %hi(D_801518FA)
    addiu $at, $at, %lo(D_801518FA)
    addu $at, $at, $v0
    sh $s4, 0x0($at)
    jal SetMatrixParent
     addiu $a1, $a1, 0xA28
.L800B5FA0:
    lw $ra, 0x24($sp)
    lw $s4, 0x20($sp)
    lw $s3, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop
