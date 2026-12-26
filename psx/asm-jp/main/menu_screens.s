# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 80021024 MenuPicturesSetUp
# WHAT IT DOES: Sets up the two pictures that a menu draws in turn, and clears the screen.
# HOW: Clears the whole area once, puts the pictures one above the other, each shown while the other is
# drawn, both with a black ground. The page's kind depends on the graphics chip.
# Entry: two drawing records, two display records. Exit: the screen is on.
.section .text.MenuPicturesSetUp, "ax", @progbits
.globl MenuPicturesSetUp
MenuPicturesSetUp:
    addiu $sp, $sp, -0x30
    sw $s3, 0x24($sp)
    addu $s3, $a0, $zero
    sw $s4, 0x28($sp)
    addu $s4, $a1, $zero
    addu $a0, $zero, $zero
    sw $ra, 0x2C($sp)
    sw $s2, 0x20($sp)
    sw $s1, 0x1C($sp)
    jal VSync
     sw $s0, 0x18($sp)
    addu $a0, $s3, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x180
    ori $v0, $zero, 0x1D8
    jal SetDefDrawEnv
     sw $v0, 0x10($sp)
    addu $a0, $s3, $zero
    ori $s0, $zero, 0x1
    sb $s0, 0x17($s3)
    jal PutDrawEnv
     sb $s0, 0x18($s3)
    jal VSync
     addu $a0, $zero, $zero
    addu $a0, $s3, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x180
    ori $s1, $zero, 0xE0
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addiu $s2, $s3, 0x5C
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x180
    jal SetDefDrawEnv
     sw $s1, 0x10($sp)
    addu $a0, $s4, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE8
    ori $a3, $zero, 0x16C
    ori $s1, $zero, 0xF0
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    addiu $a0, $s4, 0x14
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x16C
    jal SetDefDispEnv
     sw $s1, 0x10($sp)
    sb $s0, 0x74($s3)
    sb $s0, 0x18($s3)
    sb $s0, 0x73($s3)
    sb $s0, 0x17($s3)
    sb $s0, 0x72($s3)
    sb $s0, 0x16($s3)
    sb $zero, 0x19($s3)
    sb $zero, 0x1A($s3)
    sb $zero, 0x1B($s3)
    sb $zero, 0x75($s3)
    sb $zero, 0x76($s3)
    jal GetGraphType
     sb $zero, 0x77($s3)
    ori $v1, $zero, 0x1
    beq $v0, $v1, .L8002114C
     ori $v0, $zero, 0xAF
    jal GetGraphType
     nop
    ori $v1, $zero, 0x2
    bne $v0, $v1, .L8002114C
     ori $v0, $zero, 0x3F
    ori $v0, $zero, 0xAF
.L8002114C:
    addu $a0, $zero, $zero
    sh $v0, 0x14($s2)
    jal VSync
     sh $v0, 0x14($s3)
    jal PutDispEnv
     addu $a0, $s4, $zero
    jal PutDrawEnv
     addu $a0, $s3, $zero
    jal SetDispMask
     ori $a0, $zero, 0x1
    lw $ra, 0x2C($sp)
    lw $s4, 0x28($sp)
    lw $s3, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x30
    jr $ra
     nop

# @routine main 80021198 MenuProgramSetPlace
# WHAT IT DOES: Says where in memory the menu programs are to be loaded.
# HOW: Keeps the address.
# Entry: the address. Exit: nothing.
.section .text.MenuProgramSetPlace, "ax", @progbits
.globl MenuProgramSetPlace
MenuProgramSetPlace:
    sw $a0, %gp_rel(menu_program_place)($gp)
    jr $ra
     nop

# @routine main 800211A4 MenuProgramLoad
# WHAT IT DOES: Loads a menu program.
# HOW: Asks for the file and looks once whether the disc is busy. The caller has to wait for the end.
# Entry: the program's number. Exit: nothing.
.section .text.MenuProgramLoad, "ax", @progbits
.globl MenuProgramLoad
MenuProgramLoad:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(menu_program_files)
    addiu $v0, $v0, %lo(menu_program_files)
    sll $a0, $a0, 3
    addu $v1, $a0, $v0
    addu $v0, $v0, $a0
    sw $ra, 0x10($sp)
    lw $a0, 0x0($v1)
    lw $a1, 0x4($v0)
    lw $a2, %gp_rel(menu_program_place)($gp)
    jal DiscRead
     addu $a3, $zero, $zero
    jal DiscStep
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800211EC SetMenuScreen
# WHAT IT DOES: Changes to another screen of the menu and loads its program.
# HOW: Keeps the old screen. The main menu itself has no program, and screens 3 and 4 share one, so
# nothing is loaded between these two.
# Entry: the screen's number. Exit: nothing.
.section .text.SetMenuScreen, "ax", @progbits
.globl SetMenuScreen
SetMenuScreen:
    lw $v0, %gp_rel(menu_screen)($gp)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sw $a0, %gp_rel(menu_screen)($gp)
    sw $v0, %gp_rel(last_menu_screen)($gp)
    beq $a0, $zero, .L80021228
     addiu $v0, $v0, -0x3
    sltiu $v0, $v0, 0x2
    beq $v0, $zero, .L80021220
     addiu $v0, $a0, -0x3
    sltiu $v0, $v0, 0x2
    bne $v0, $zero, .L80021228
     nop
.L80021220:
    jal MenuProgramLoad
     nop
.L80021228:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80021238 GetMateriaName
# WHAT IT DOES: Gives the name of a materia.
# HOW: Asks for the text of its kind.
# Entry: the materia's number. Exit: the name.
.section .text.GetMateriaName, "ax", @progbits
.globl GetMateriaName
GetMateriaName:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    ori $a0, $zero, 0xD
    jal GetKernelText
     ori $a2, $zero, 0x8
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80021260 GetItemName
# WHAT IT DOES: Gives the name of an item.
# HOW: Asks for the text of its kind.
# Entry: the item's number. Exit: the name.
.section .text.GetItemName, "ax", @progbits
.globl GetItemName
GetItemName:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    addu $a1, $a0, $zero
    ori $a0, $zero, 0x4
    jal GetKernelText
     ori $a2, $zero, 0x8
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
