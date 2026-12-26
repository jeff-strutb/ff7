# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80025FE8 GetMateriaColour
# WHAT IT DOES: Gives the colour in which a materia is drawn.
# HOW: The low half of its type says the kind, and each kind has a colour.
# Entry: the materia's number. Exit: the colour.
.section .text.GetMateriaColour, "ax", @progbits
.globl GetMateriaColour
GetMateriaColour:
    andi $a0, $a0, 0xFF
    sll $v0, $a0, 2
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_80072F45)
    addiu $at, $at, %lo(D_80072F45)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xF
    lui $at, %hi(materia_type_kinds)
    addiu $at, $at, %lo(materia_type_kinds)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    nop
    lui $at, %hi(materia_kind_colours)
    addiu $at, $at, %lo(materia_kind_colours)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    jr $ra
     nop

# @routine main 8002603C UpdatePartyLimits
# WHAT IT DOES: Brings the limit breaks in memory in line with the party.
# HOW: Loads the program of the limit menu and runs a part of it.
# Entry: nothing. Exit: party_limits_stale is 0.
.section .text.UpdatePartyLimits, "ax", @progbits
.globl UpdatePartyLimits
UpdatePartyLimits:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
.L80026044:
    jal DiscStep
     nop
    bne $v0, $zero, .L80026044
     nop
    jal MenuProgramLoad
     ori $a0, $zero, 0x7
.L8002605C:
    jal DiscStep
     nop
    bne $v0, $zero, .L8002605C
     nop
    jal func_801D11CC
     nop
    sw $zero, %gp_rel(party_limits_stale)($gp)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80026088 ComputePartyStats
# WHAT IT DOES: Works out the values of the whole party and loads its portraits.
# HOW: The palettes go where other pictures have theirs, so these are kept and given back. Waits until
# the disc and the graphics chip are at rest.
# Entry: nothing. Exit: nothing.
.section .text.ComputePartyStats, "ax", @progbits
.globl ComputePartyStats
ComputePartyStats:
    addiu $sp, $sp, -0x2240
    sw $ra, 0x2238($sp)
    sw $s5, 0x2234($sp)
    sw $s4, 0x2230($sp)
    sw $s3, 0x222C($sp)
    sw $s2, 0x2228($sp)
    sw $s1, 0x2224($sp)
    sw $s0, 0x2220($sp)
.L800260A8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800260A8
     nop
    jal DrawSync
     addu $a0, $zero, $zero
    jal AllPalettesStore
     addiu $a0, $sp, 0x20
    jal DrawSync
     addu $a0, $zero, $zero
    addu $s0, $zero, $zero
    lui $s4, %hi(portrait_files)
    addiu $s4, $s4, %lo(portrait_files)
    addiu $s5, $s4, 0x4
    addiu $s3, $sp, 0x1220
    ori $s2, $zero, 0x138
.L800260E8:
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $s0
    lbu $s1, 0x0($at)
    ori $v0, $zero, 0xFF
    beq $s1, $v0, .L8002615C
     nop
    jal ComputeMemberStats
     addu $a0, $s0, $zero
    jal UpdateCharacterStats
     andi $a0, $s0, 0xFF
    jal UpdatePartyWideBonuses
     nop
    addu $a2, $s3, $zero
    sll $v1, $s1, 3
    addu $v0, $v1, $s4
    addu $v1, $v1, $s5
    lw $a0, 0x0($v0)
    lw $a1, 0x0($v1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    addu $a0, $s3, $zero
    ori $a1, $zero, 0x3C0
    addu $a2, $s2, $zero
    ori $a3, $zero, 0x180
    jal PictureFileLoad
     sw $s0, 0x10($sp)
    jal DrawSync
     addu $a0, $zero, $zero
.L8002615C:
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0x3
    bne $v0, $zero, .L800260E8
     addiu $s2, $s2, 0x30
    addiu $a0, $sp, 0x18
    lui $a1, %hi(party_palettes)
    addiu $a1, $a1, %lo(party_palettes)
    ori $v0, $zero, 0x180
    sh $v0, 0x18($sp)
    ori $v0, $zero, 0x100
    sh $v0, 0x1C($sp)
    ori $v0, $zero, 0x3
    sh $zero, 0x1A($sp)
    jal StoreImage
     sh $v0, 0x1E($sp)
    jal DrawSync
     addu $a0, $zero, $zero
    jal AllPalettesLoad
     addiu $a0, $sp, 0x20
    jal DrawSync
     addu $a0, $zero, $zero
    jal VSync
     ori $a0, $zero, 0x6
    addiu $s0, $zero, -0x1
.L800261BC:
    jal BreakDraw
     nop
    beq $v0, $s0, .L800261BC
     nop
.L800261CC:
    jal IsIdleGPU
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800261CC
     nop
    lw $ra, 0x2238($sp)
    lw $s5, 0x2234($sp)
    lw $s4, 0x2230($sp)
    lw $s3, 0x222C($sp)
    lw $s2, 0x2228($sp)
    lw $s1, 0x2224($sp)
    lw $s0, 0x2220($sp)
    addiu $sp, $sp, 0x2240
    jr $ra
     nop

# @routine main 80026204 ResetMenuSettings
# WHAT IT DOES: Sets the party's values and the settings of a new game: speeds, options and buttons.
# HOW: All speeds in the middle, and each button does what its own place says.
# Entry: nothing. Exit: nothing.
.section .text.ResetMenuSettings, "ax", @progbits
.globl ResetMenuSettings
ResetMenuSettings:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sw $zero, %gp_rel(party_limits_stale)($gp)
    jal PadStart
     nop
    jal UpdatePartyLimits
     nop
    jal ItemMenuPictureRun
     nop
    jal ComputePartyStats
     nop
    ori $a0, $zero, 0xF
    lui $v0, %hi(game_settings)
    addiu $v0, $v0, %lo(game_settings)
    addiu $a1, $v0, 0x13
    ori $v1, $zero, 0x80
    sb $v1, 0x0($v0)
    ori $v0, $zero, 0x41
    lui $at, %hi(battleMessageSpeed)
    sb $v1, %lo(battleMessageSpeed)($at)
    lui $at, %hi(fieldMessageSpeed)
    sb $v1, %lo(fieldMessageSpeed)($at)
    lui $at, %hi(menu_settings)
    sh $v0, %lo(menu_settings)($at)
.L80026264:
    sb $a0, 0x0($a1)
    addiu $a0, $a0, -0x1
    bgez $a0, .L80026264
     addiu $a1, $a1, -0x1
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80026284 HealCatsBellWearers
# WHAT IT DOES: Gives HP to each member who wears the Cat's Bell, as each few steps do.
# HOW: Adds 3 and clears the lowest bit, unless the HP are full. The saved HP that are made even belong to
# the record with the character's own number, not to the one its table names.
# Entry: nothing. Exit: nothing.
.section .text.HealCatsBellWearers, "ax", @progbits
.globl HealCatsBellWearers
HealCatsBellWearers:
    addiu $sp, $sp, -0x30
    sw $s2, 0x20($sp)
    addu $s2, $zero, $zero
    sw $s3, 0x24($sp)
    lui $s3, %hi(characterRecordNumbers)
    addiu $s3, $s3, %lo(characterRecordNumbers)
    sw $s1, 0x1C($sp)
    lui $s1, %hi(party_members)
    addiu $s1, $s1, %lo(party_members)
    sw $s0, 0x18($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x28($sp)
.L800262B4:
    lbu $v1, 0x0($s1)
    ori $v0, $zero, 0xFF
    beq $v1, $v0, .L80026380
     sll $v0, $v1, 2
    addu $v0, $v0, $s3
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009BDA6)
    addiu $at, $at, %lo(D_8009BDA6)
    addu $at, $at, $v0
    lbu $v0, 0x0($at)
    ori $v1, $zero, 0x13B
    addiu $v0, $v0, 0x120
    bne $v0, $v1, .L80026380
     addu $a0, $s2, $zero
    jal HealMemberHp
     ori $a1, $zero, 0x3
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    lh $v1, 0x0($at)
    lui $at, %hi(D_8009CEAE)
    addiu $at, $at, %lo(D_8009CEAE)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    nop
    beq $v1, $v0, .L80026380
     addu $a0, $v1, $zero
    andi $v0, $a0, 0xFFFE
    lui $at, %hi(D_8009CEAC)
    addiu $at, $at, %lo(D_8009CEAC)
    addu $at, $at, $s0
    sh $v0, 0x0($at)
    lbu $v0, 0x0($s1)
    nop
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    andi $v0, $v0, 0xFFFE
    lui $at, %hi(D_8009BDB4)
    addiu $at, $at, %lo(D_8009BDB4)
    addu $at, $at, $v1
    sh $v0, 0x0($at)
.L80026380:
    addiu $s1, $s1, 0x1
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x3
    bne $v0, $zero, .L800262B4
     addiu $s0, $s0, 0x440
    lw $ra, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop
