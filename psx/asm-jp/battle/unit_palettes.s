# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800C610C WaitForEffectLoad
# WHAT IT DOES: Waits until a file that is being loaded is there, and shows pictures meanwhile.
# HOW: Asks after each picture.
# Entry: nothing. Exit: nothing.
.section .text.WaitForEffectLoad, "ax", @progbits
.globl WaitForEffectLoad
WaitForEffectLoad:
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L800C613C
     sw $ra, 0x10($sp)
.L800C6120:
    jal CheckEffectThread
     nop
    lui $v0, %hi(effectLoadRunning)
    lbu $v0, %lo(effectLoadRunning)($v0)
    nop
    bne $v0, $zero, .L800C6120
     nop
.L800C613C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C614C KeepActorPalettes
# WHAT IT DOES: Keeps the palettes of a unit's model.
# HOW: Copies the first 96 bytes of the palettes of its picture file.
# Entry: the picture file, the unit. Exit: nothing.
.section .text.KeepActorPalettes, "ax", @progbits
.globl KeepActorPalettes
KeepActorPalettes:
    addiu $sp, $sp, -0x30
    andi $a1, $a1, 0xFF
    sll $v0, $a1, 1
    addu $v0, $v0, $a1
    sll $v0, $v0, 5
    lui $v1, %hi(keptPalettes)
    addiu $v1, $v1, %lo(keptPalettes)
    sw $s0, 0x28($sp)
    sw $ra, 0x2C($sp)
    jal OpenTIM
     addu $s0, $v0, $v1
    jal ReadTIM
     addiu $a0, $sp, 0x10
    addu $a0, $zero, $zero
.L800C6184:
    lw $v1, 0x18($sp)
    nop
    addiu $v0, $v1, 0x4
    sw $v0, 0x18($sp)
    lw $v0, 0x0($v1)
    addiu $a0, $a0, 0x1
    sw $v0, 0x0($s0)
    slti $v0, $a0, 0x18
    bne $v0, $zero, .L800C6184
     addiu $s0, $s0, 0x4
    lw $ra, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine battle 800C61C0 LoadGuestPalettes
# WHAT IT DOES: Loads the palettes of one character's model beside those of the units.
# HOW: Only when character 6 is in the party.
# Entry: nothing. Exit: nothing.
.section .text.LoadGuestPalettes, "ax", @progbits
.globl LoadGuestPalettes
LoadGuestPalettes:
    addiu $sp, $sp, -0x30
    sw $s3, 0x1C($sp)
    addu $s3, $zero, $zero
    sw $s5, 0x24($sp)
    ori $s5, $zero, 0x6
    sw $s0, 0x10($sp)
    lui $s0, %hi(keptPaletteAreas)
    addiu $s0, $s0, %lo(keptPaletteAreas)
    sw $s4, 0x20($sp)
    ori $s4, $zero, 0x10
    sw $s2, 0x18($sp)
    addu $s2, $zero, $zero
    sw $s1, 0x14($sp)
    addu $s1, $zero, $zero
    sw $ra, 0x28($sp)
.L800C61FC:
    lui $at, %hi(shown_actors)
    addiu $at, $at, %lo(shown_actors)
    addu $at, $at, $s1
    lb $v0, 0x0($at)
    nop
    bne $v0, $s5, .L800C6244
     addiu $s1, $s1, 0x10
    ori $v0, $zero, 0x1E0
    sh $v0, 0x2($s0)
    ori $v0, $zero, 0x3
    lui $a1, %hi(keptPalettes)
    addiu $a1, $a1, %lo(keptPalettes)
    addu $a0, $s0, $zero
    addu $a1, $s2, $a1
    sh $s4, 0x0($s0)
    sh $s4, 0x4($s0)
    jal ImageQueueLoad
     sh $v0, 0x6($s0)
.L800C6244:
    addiu $s3, $s3, 0x1
    slti $v0, $s3, 0x3
    bne $v0, $zero, .L800C61FC
     addiu $s2, $s2, 0x60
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

# @routine battle 800C627C TintActorPalettes
# WHAT IT DOES: Tints the palettes of all units and loads them.
# HOW: 30 rows, three for each of the ten units.
# Entry: nothing. Exit: nothing.
.section .text.TintActorPalettes, "ax", @progbits
.globl TintActorPalettes
TintActorPalettes:
    addiu $sp, $sp, -0x18
    sw $s0, 0x10($sp)
    addu $s0, $zero, $zero
    sw $ra, 0x14($sp)
.L800C628C:
    jal TintOneActorPalettes
     andi $a0, $s0, 0xFF
    addiu $s0, $s0, 0x1
    slti $v0, $s0, 0xA
    bne $v0, $zero, .L800C628C
     ori $v0, $zero, 0x1E0
    lui $a0, %hi(tintedPaletteAreas)
    addiu $a0, $a0, %lo(tintedPaletteAreas)
    sh $zero, 0x0($a0)
    lui $at, %hi(D_800F4F22)
    sh $v0, %lo(D_800F4F22)($at)
    ori $v0, $zero, 0x10
    lui $at, %hi(D_800F4F24)
    sh $v0, %lo(D_800F4F24)($at)
    ori $v0, $zero, 0x1E
    lui $a1, %hi(tintedPalettes)
    addiu $a1, $a1, %lo(tintedPalettes)
    lui $at, %hi(D_800F4F26)
    sh $v0, %lo(D_800F4F26)($at)
    jal ImageQueueLoad
     nop
    lw $ra, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800C62F4 TintOneActorPalettes
# WHAT IT DOES: Works out a unit's palettes with its colour and how clear it is.
# HOW: Each colour but the first is moved towards the unit's colour by the geometry processor, and keeps the bit that lets
#      the picture behind shine through.
# Entry: the unit. Exit: tintedPalettes.
.section .text.TintOneActorPalettes, "ax", @progbits
.globl TintOneActorPalettes
TintOneActorPalettes:
    addiu $sp, $sp, -0x20
    sw $s2, 0x18($sp)
    lui $s2, 0x1F80
    andi $a0, $a0, 0xFF
    sw $s0, 0x10($sp)
    sll $s0, $a0, 1
    addu $s0, $s0, $a0
    sw $s1, 0x14($sp)
    sll $s1, $s0, 5
    subu $s0, $s1, $s0
    sll $s0, $s0, 3
    subu $s0, $s0, $a0
    sll $s0, $s0, 2
    sw $ra, 0x1C($sp)
    lui $at, %hi(D_80151D08)
    addiu $at, $at, %lo(D_80151D08)
    addu $at, $at, $s0
    lbu $a0, 0x0($at)
    lui $at, %hi(D_80151D09)
    addiu $at, $at, %lo(D_80151D09)
    addu $at, $at, $s0
    lbu $a1, 0x0($at)
    lui $at, %hi(D_80151D0A)
    addiu $at, $at, %lo(D_80151D0A)
    addu $at, $at, $s0
    lbu $a2, 0x0($at)
    jal SetFarColor
     ori $s2, $s2, 0x20
    addu $t0, $zero, $zero
    lui $at, %hi(D_80151CF4)
    addiu $at, $at, %lo(D_80151CF4)
    addu $at, $at, $s0
    lh $v0, 0x0($at)
    lui $t3, %hi(keptPalettes)
    addiu $t3, $t3, %lo(keptPalettes)
    lui $at, %hi(D_1F80002C)
    sw $v0, %lo(D_1F80002C)($at)
    ori $a3, $zero, 0x1
.L800C638C:
    sll $v1, $t0, 16
    sra $v1, $v1, 11
    addu $v0, $s1, $t3
    addu $t2, $v1, $v0
    lui $v0, %hi(tintedPalettes)
    addiu $v0, $v0, %lo(tintedPalettes)
    addu $v0, $s1, $v0
    addu $t1, $v1, $v0
.L800C63AC:
    sll $a2, $a3, 16
    sra $a2, $a2, 15
    addu $v0, $a2, $t2
    lhu $a0, 0x0($v0)
    addiu $v0, $zero, -0x8000
    sh $v0, 0x8($s2)
    andi $v1, $a0, 0x7C00
    srl $v1, $v1, 7
    andi $v0, $a0, 0x3E0
    srl $v0, $v0, 2
    andi $a0, $a0, 0x1F
    sll $a0, $a0, 3
    sb $v1, 0x2($s2)
    sb $v0, 0x1($s2)
    sb $a0, 0x0($s2)
    lwc2 $6, 0x0($s2)
    lw $t4, 0xC($s2)
    nop
    mtc2 $t4, $8
    nop
    nop
    .word 0x4A780010         # cop2 0x0780010
    addiu $v0, $s2, 0x4
    swc2 $22, 0x0($v0)
    addiu $a1, $a3, 0x1
    addu $a3, $a1, $zero
    addu $a2, $a2, $t1
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    slti $a1, $a1, 0x10
    lbu $v0, 0x6($s2)
    lbu $v1, 0x4($s2)
    srl $v0, $v0, 3
    sb $v0, 0x6($s2)
    lbu $v0, 0x5($s2)
    srl $v1, $v1, 3
    sb $v1, 0x4($s2)
    lbu $v1, 0x6($s2)
    srl $v0, $v0, 3
    sll $v1, $v1, 10
    sb $v0, 0x5($s2)
    lhu $v0, 0x8($s2)
    lbu $a0, 0x5($s2)
    addu $v0, $v0, $v1
    sll $a0, $a0, 5
    lbu $v1, 0x4($s2)
    addu $v0, $v0, $a0
    addu $v1, $v1, $v0
    bne $a1, $zero, .L800C63AC
     sh $v1, 0x0($a2)
    addiu $v0, $t0, 0x1
    addu $t0, $v0, $zero
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L800C638C
     ori $a3, $zero, 0x1
    lw $ra, 0x1C($sp)
    lw $s2, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop
