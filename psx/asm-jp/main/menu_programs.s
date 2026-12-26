# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80024D34 NameMenuRun
# WHAT IT DOES: Lets the player name a character.
# HOW: Loads the program, waits for its end and half a second, and runs it.
# Entry: the character. Exit: nothing.
.section .text.NameMenuRun, "ax", @progbits
.globl NameMenuRun
NameMenuRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xD
.L80024D4C:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024D4C
     nop
    jal VSync
     ori $a0, $zero, 0x1E
    jal func_801D12EC
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024D80 PartyMenuRun
# WHAT IT DOES: Lets the player choose the party.
# HOW: Loads the program, waits for its end and runs it.
# Entry: how the menu is opened. Exit: nothing.
.section .text.PartyMenuRun, "ax", @progbits
.globl PartyMenuRun
PartyMenuRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xE
.L80024D98:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024D98
     nop
    jal func_801D1A10
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024DC4 ShopMenuRun
# WHAT IT DOES: Opens a shop.
# HOW: Loads the program, waits for its end and runs it.
# Entry: the shop's number. Exit: nothing.
.section .text.ShopMenuRun, "ax", @progbits
.globl ShopMenuRun
ShopMenuRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xF
.L80024DDC:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024DDC
     nop
    jal func_801D3F30
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024E08 LoadMenuRun
# WHAT IT DOES: Lets the player load a saved game.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: what the program answers.
.section .text.LoadMenuRun, "ax", @progbits
.globl LoadMenuRun
LoadMenuRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x10
.L80024E18:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024E18
     nop
    jal func_801D4E5C
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024E40 SaveMenuRun
# WHAT IT DOES: Lets the player save the game.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: nothing.
.section .text.SaveMenuRun, "ax", @progbits
.globl SaveMenuRun
SaveMenuRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xA
.L80024E50:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024E50
     nop
    jal func_801D17D4
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024E78 MateriaStealRun
# WHAT IT DOES: Takes all materia away from the party, as Yuffie does.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: nothing.
.section .text.MateriaStealRun, "ax", @progbits
.globl MateriaStealRun
MateriaStealRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024E88:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024E88
     nop
    jal func_801D2EE4
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024EB0 MateriaReturnRun
# WHAT IT DOES: Gives the materia back that was taken.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: nothing.
.section .text.MateriaReturnRun, "ax", @progbits
.globl MateriaReturnRun
MateriaReturnRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024EC0:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024EC0
     nop
    jal func_801D2FF4
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024EE8 CharacterUnequipRun
# WHAT IT DOES: Takes the equipment of a character off.
# HOW: Loads the program, waits for its end and runs it.
# Entry: the character. Exit: nothing.
.section .text.CharacterUnequipRun, "ax", @progbits
.globl CharacterUnequipRun
CharacterUnequipRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024F00:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024F00
     nop
    jal func_801D3070
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024F2C FlashbackPartyRestoreRun
# WHAT IT DOES: Gives the party back that was kept for a flashback.
# HOW: Loads the program, waits for its end and runs it.
# Entry: a value for the program. Exit: nothing.
.section .text.FlashbackPartyRestoreRun, "ax", @progbits
.globl FlashbackPartyRestoreRun
FlashbackPartyRestoreRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024F44:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024F44
     nop
    jal func_801D32A8
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024F70 FlashbackPartyStoreRun
# WHAT IT DOES: Keeps the party while a flashback runs.
# HOW: Loads the program, waits for its end and runs it.
# Entry: a value for the program. Exit: nothing.
.section .text.FlashbackPartyStoreRun, "ax", @progbits
.globl FlashbackPartyStoreRun
FlashbackPartyStoreRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024F88:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024F88
     nop
    jal func_801D3188
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024FB4 ItemMenuPictureRun
# WHAT IT DOES: Runs a part of the equipment program that a new game needs.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: nothing.
.section .text.ItemMenuPictureRun, "ax", @progbits
.globl ItemMenuPictureRun
ItemMenuPictureRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0x1
.L80024FC4:
    jal DiscStep
     nop
    bne $v0, $zero, .L80024FC4
     nop
    jal func_801D3398
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80024FEC StoreCharacterLevels
# WHAT IT DOES: Writes the levels of the characters met so far where the field scripts read them.
# HOW: Goes through eight characters. The bits say who was met.
# Entry: nothing. Exit: nothing.
.section .text.StoreCharacterLevels, "ax", @progbits
.globl StoreCharacterLevels
StoreCharacterLevels:
    addu $a0, $zero, $zero
    lui $a2, %hi(available_characters)
    addiu $a2, $a2, %lo(available_characters)
    lui $a1, %hi(stored_level_characters)
    addiu $a1, $a1, %lo(stored_level_characters)
.L80025000:
    lhu $v0, 0x0($a2)
    lw $v1, 0x0($a1)
    nop
    srav $v0, $v0, $v1
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L80025048
     sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BD89)
    addiu $at, $at, %lo(D_8009BD89)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(stored_levels)
    addiu $at, $at, %lo(stored_levels)
    addu $at, $at, $a0
    sb $v0, 0x0($at)
.L80025048:
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x8
    bne $v0, $zero, .L80025000
     addiu $a1, $a1, 0x4
    jr $ra
     nop

# @routine main 80025060 HitPointsScaleRun
# WHAT IT DOES: Scales hit points.
# HOW: Loads the program, waits for its end and runs it.
# Entry: nothing. Exit: nothing.
.section .text.HitPointsScaleRun, "ax", @progbits
.globl HitPointsScaleRun
HitPointsScaleRun:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xC
.L80025070:
    jal DiscStep
     nop
    bne $v0, $zero, .L80025070
     nop
    jal func_801D027C
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80025098 MasteredMateriaCheckRun
# WHAT IT DOES: Looks for mastered materia.
# HOW: Loads the program, waits for its end and runs it.
# Entry: a value for the program. Exit: nothing.
.section .text.MasteredMateriaCheckRun, "ax", @progbits
.globl MasteredMateriaCheckRun
MasteredMateriaCheckRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xC
.L800250B0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800250B0
     nop
    jal func_801D05C4
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800250DC MasteredMateriaTradeRun
# WHAT IT DOES: Trades mastered materia.
# HOW: Loads the program, waits for its end and runs it.
# Entry: a value for the program. Exit: nothing.
.section .text.MasteredMateriaTradeRun, "ax", @progbits
.globl MasteredMateriaTradeRun
MasteredMateriaTradeRun:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $ra, 0x14($sp)
    jal MenuProgramLoad
     ori $a0, $zero, 0xC
.L800250F4:
    jal DiscStep
     nop
    bne $v0, $zero, .L800250F4
     nop
    jal func_801D0704
     addu $a0, $s0, $zero
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80025120 MenuTestStart
# WHAT IT DOES: A start for tests: opens a menu by the button that is held.
# HOW: L1 the first shop; R1 loads a game, puts 99 of six items into the last places of the stock and
# saves; L2 the party; R2 names all characters; no button the main menu with all its lines.
# Entry: nothing. Exit: nothing.
.section .text.MenuTestStart, "ax", @progbits
.globl MenuTestStart
MenuTestStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x14($sp)
    jal PadReadBoth
     sw $s0, 0x10($sp)
    addu $v1, $v0, $zero
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L80025150
     andi $v0, $v1, 0x8
    jal ShopMenuRun
     addu $a0, $zero, $zero
    j .L80025220
     nop
.L80025150:
    beq $v0, $zero, .L800251BC
     andi $v0, $v1, 0x1
    jal LoadMenuRun
     addu $s0, $zero, $zero
    lui $a3, %hi(item_stock)
    addiu $a3, $a3, %lo(item_stock)
    addiu $a2, $zero, -0x3A00
    ori $a1, $zero, 0x13F
.L80025170:
    addu $a0, $zero, $zero
    subu $v0, $a1, $a0
.L80025178:
    sll $v0, $v0, 1
    addu $v0, $v0, $a3
    addiu $v1, $a0, 0x47
    or $v1, $v1, $a2
    sh $v1, 0x0($v0)
    addiu $a0, $a0, 0x1
    slti $v0, $a0, 0x6
    bne $v0, $zero, .L80025178
     subu $v0, $a1, $a0
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x5
    bne $v0, $zero, .L80025170
     addiu $a1, $a1, -0x6
    jal SaveMenuRun
     nop
    j .L80025220
     nop
.L800251BC:
    beq $v0, $zero, .L800251D4
     andi $v0, $v1, 0x2
    jal PartyMenuRun
     addu $a0, $zero, $zero
    j .L80025220
     nop
.L800251D4:
    beq $v0, $zero, .L80025204
     addu $s0, $zero, $zero
.L800251DC:
    jal NameMenuRun
     addu $a0, $s0, $zero
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x9
    bne $v0, $zero, .L800251DC
     nop
    jal NameMenuRun
     ori $a0, $zero, 0x64
    j .L80025220
     nop
.L80025204:
    ori $v0, $zero, 0xFF
    lui $at, %hi(visible_menu_items_low)
    sb $v0, %lo(visible_menu_items_low)($at)
    lui $at, %hi(visible_menu_items_high)
    sb $v0, %lo(visible_menu_items_high)($at)
    jal RunMainMenu
     addu $a0, $zero, $zero
.L80025220:
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
