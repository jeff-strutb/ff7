# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D6C2C RunMateriaMenu
# WHAT IT DOES: One picture of the materia menu: draws all of it and does what the buttons ask.
# HOW: materia_menu_step is the step. Each has its cursor in materia_cursors and its drawing in the routines above. In
#      the commands the cursor goes over those that open nothing. Sephiroth's materia cannot be touched,
#      a message says so. The loop that should fill the record of the materia with 255 writes the byte
#      behind it 128 times, a fault of the original.
# Entry: the number of the picture. Exit: no result, though it is declared with one.
.section .text.RunMateriaMenu, "ax", @progbits
.globl RunMateriaMenu
RunMateriaMenu:
    addiu $sp, $sp, -0x90
    sw $s0, 0x70($sp)
    addu $s0, $a0, $zero
    andi $v0, $s0, 0xFF
    sw $ra, 0x8C($sp)
    sw $s6, 0x88($sp)
    sw $s5, 0x84($sp)
    sw $s4, 0x80($sp)
    sw $s3, 0x7C($sp)
    sw $s2, 0x78($sp)
    sw $s1, 0x74($sp)
    lui $at, %hi(materia_menu_picture)
    sw $s0, %lo(materia_menu_picture)($at)
    bne $v0, $zero, .L801D6C70
     addu $s2, $zero, $zero
    jal MateriaMenuEveryRound
     nop
.L801D6C70:
    lui $v0, %hi(materia_info_buffer)
    addiu $v0, $v0, %lo(materia_info_buffer)
    addiu $a1, $v0, 0x80
    lui $v1, %hi(D_8009D4F7)
    lbu $v1, %lo(D_8009D4F7)($v1)
    ori $a0, $zero, 0xFF
    lui $at, %hi(materia_shown_info)
    sw $v0, %lo(materia_shown_info)($at)
    lui $at, %hi(materia_info)
    sw $v0, %lo(materia_info)($at)
    andi $s4, $v1, 0x1
.L801D6C9C:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x80
    bne $v0, $zero, .L801D6C9C
     sb $a0, 0x0($a1)
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    lui $v1, %hi(D_8009D898)
    addiu $v1, $v1, %lo(D_8009D898)
    sll $v0, $a0, 4
    addu $v0, $v0, $a0
    sll $v0, $v0, 6
    addu $v0, $v0, $v1
    lui $at, %hi(materia_commands)
    sw $v0, %lo(materia_commands)($at)
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $a0
    lbu $v0, 0x0($at)
    lui $a0, %hi(menu_picture)
    lw $a0, %lo(menu_picture)($a0)
    sll $v0, $v0, 2
    lui $at, %hi(characterRecordNumbers)
    addiu $at, $at, %lo(characterRecordNumbers)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    lui $v0, %hi(character_records)
    addiu $v0, $v0, %lo(character_records)
    lui $at, %hi(materia_menu_records)
    sw $v0, %lo(materia_menu_records)($at)
    lui $at, %hi(materia_record_number)
    sw $v1, %lo(materia_record_number)($at)
    jal DrawMenuTitleLow
     nop
    lui $v0, %hi(exchange_is_open)
    lw $v0, %lo(exchange_is_open)($v0)
    nop
    bne $v0, $zero, .L801D6FE0
     nop
    lui $a0, %hi(materia_menu_picture)
    lw $a0, %lo(materia_menu_picture)($a0)
    jal DrawMateriaMenuCursorsLow
     ori $s1, $zero, 0xFF
    jal DrawMateriaHelpLow
     addu $s2, $zero, $zero
    jal DrawMateriaMenuBodyLow
     nop
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x38
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    sh $s1, 0x3C($sp)
    jal DrawModeAdd
     sh $s1, 0x3E($sp)
    jal DrawMateriaMenuHeaderLow
     nop
    jal MarkMenuPart
     ori $a0, $zero, 0xA
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_menu_records)
    lw $v1, %lo(materia_menu_records)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $a0, 0x1C($v0)
    jal GetItemName
     addiu $a0, $a0, 0x80
    ori $a0, $zero, 0xBA
    ori $a1, $zero, 0x14
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_menu_records)
    lw $v1, %lo(materia_menu_records)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    lbu $a0, 0x1D($v0)
    lui $s3, %hi(materia_menu_windows)
    addiu $s3, $s3, %lo(materia_menu_windows)
    jal GetItemName
     ori $a0, $a0, 0x100
    ori $a0, $zero, 0xBA
    ori $a1, $zero, 0x2C
    addu $a2, $v0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0x9A
    ori $a1, $zero, 0x14
    lui $s0, %hi(materia_menu_texts)
    addiu $s0, $s0, %lo(materia_menu_texts)
    addu $a2, $s0, $zero
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x9A
    ori $a1, $zero, 0x2C
    addiu $a2, $s0, 0x14
    jal DrawMenuTextLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0xA2
    ori $a1, $zero, 0x21
    addiu $a2, $s0, 0x50
    jal DrawMenuTextLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xA2
    ori $a1, $zero, 0x39
    addiu $a2, $s0, 0x64
    sltiu $a3, $s4, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuTextLow
     andi $a3, $a3, 0x7
    ori $a0, $zero, 0xD6
    lui $v0, %hi(materia_record_number)
    lw $v0, %lo(materia_record_number)($v0)
    ori $a1, $zero, 0x20
    sll $a3, $v0, 5
    addu $a3, $a3, $v0
    lui $v0, %hi(materia_menu_records)
    lw $v0, %lo(materia_menu_records)($v0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lbu $v0, 0x1C($a3)
    addiu $a3, $a3, 0x40
    sll $a2, $v0, 1
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    subu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_800738BC)
    addiu $v0, $v0, %lo(D_800738BC)
    jal DrawMateriaSlotsLow
     addu $a2, $a2, $v0
    ori $a0, $zero, 0xD6
    lui $v0, %hi(materia_record_number)
    lw $v0, %lo(materia_record_number)($v0)
    ori $a1, $zero, 0x38
    sll $a3, $v0, 5
    addu $a3, $a3, $v0
    lui $v0, %hi(materia_menu_records)
    lw $v0, %lo(materia_menu_records)($v0)
    sll $a3, $a3, 2
    addu $a3, $a3, $v0
    lbu $v0, 0x1D($a3)
    addiu $a3, $a3, 0x60
    sll $a2, $v0, 3
    addu $a2, $a2, $v0
    sll $a2, $a2, 2
    lui $v0, %hi(D_80071E4D)
    addiu $v0, $v0, %lo(D_80071E4D)
    jal DrawMateriaSlotsLow
     addu $a2, $a2, $v0
    addu $a0, $zero, $zero
    ori $a1, $zero, 0x1
    ori $a2, $zero, 0x7F
    addiu $a3, $sp, 0x38
    sh $zero, 0x38($sp)
    sh $zero, 0x3A($sp)
    sh $s1, 0x3C($sp)
    jal DrawModeAdd
     sh $s1, 0x3E($sp)
.L801D6F3C:
    jal DrawMenuWindowLow
     addu $a0, $s3, $zero
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D6F3C
     addiu $s3, $s3, 0x8
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D6F94
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L801D6F80
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D6F94
     nop
    j .L801D6FB4
     nop
.L801D6F80:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801D6FB4
     slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D6FB4
     nop
.L801D6F94:
    lui $s0, %hi(D_801D8878)
    addiu $s0, $s0, %lo(D_801D8878)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x8
    j .L801D6FE8
     nop
.L801D6FB4:
    lui $v0, %hi(D_801DF59B)
    lb $v0, %lo(D_801DF59B)($v0)
    nop
    bne $v0, $zero, .L801D6F94
     nop
    lui $a0, %hi(D_801D8888)
    addiu $a0, $a0, %lo(D_801D8888)
    jal DrawMenuWindowLow
     nop
    j .L801D6FE8
     nop
.L801D6FE0:
    jal DrawMateriaExchangeLow
     addu $a0, $s0, $zero
.L801D6FE8:
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D7FB0
     nop
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D7FB0
     nop
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    nop
    bltz $v1, .L801D710C
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L801D7030
     ori $v0, $zero, 0x8
    bne $v1, $v0, .L801D7110
     ori $v0, $zero, 0x4
.L801D7030:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D70A4
     ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D7054:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(materia_member)
    sw $v0, %lo(materia_member)($at)
    bgez $v0, .L801D707C
     nop
    lui $at, %hi(materia_member)
    sw $a1, %lo(materia_member)($at)
.L801D707C:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D7054
     nop
    j .L801D7104
     nop
.L801D70A4:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D7104
     ori $v1, $zero, 0xFF
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
.L801D70B8:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(materia_member)
    sw $v0, %lo(materia_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D70E4
     nop
    lui $at, %hi(materia_member)
    sw $zero, %lo(materia_member)($at)
.L801D70E4:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D70B8
     nop
.L801D7104:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
.L801D710C:
    ori $v0, $zero, 0x4
.L801D7110:
    beq $v1, $v0, .L801D7158
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L801D7130
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D7144
     nop
    j .L801D7284
     nop
.L801D7130:
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L801D72B0
     nop
    j .L801D7284
     nop
.L801D7144:
    lui $a0, %hi(D_801DF5AC)
    addiu $a0, $a0, %lo(D_801DF5AC)
    lb $s6, 0x0($a0)
    j .L801D72A8
     addiu $a0, $a0, -0xA
.L801D7158:
    lui $s0, %hi(D_801DF5E2)
    addiu $s0, $s0, %lo(D_801DF5E2)
    lb $s6, 0x0($s0)
    lui $s1, %hi(D_801DF5E3)
    lb $s1, %lo(D_801DF5E3)($s1)
    jal MenuCursorMove
     addiu $a0, $s0, -0xA
    addiu $a2, $s0, 0x1
    lb $v0, 0x0($s0)
    lui $t1, %hi(materia_commands)
    lw $t1, %lo(materia_commands)($t1)
    subu $t0, $v0, $s6
    lui $v0, %hi(D_801DF5E3)
    lb $v0, %lo(D_801DF5E3)($v0)
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    subu $a3, $v0, $s1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $t2, $v0, 6
.L801D71A8:
    bne $a3, $zero, .L801D71F0
     nop
    bne $t0, $zero, .L801D71F0
     nop
    lb $v1, -0x1($a2)
    lb $v0, 0x0($a2)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $t1
    lbu $v0, 0x3($v0)
    nop
    beq $v0, $zero, .L801D72B0
     nop
    sb $zero, 0x0($a2)
    sb $zero, -0x1($a2)
.L801D71F0:
    lb $v0, 0x0($a2)
    lb $a0, -0x1($a2)
    addu $a1, $v0, $zero
    sll $v1, $a0, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    sll $v0, $v0, 1
    addu $v0, $v0, $t1
    lbu $v0, 0x3($v0)
    nop
    beq $v0, $zero, .L801D72B0
     addu $v1, $a1, $a3
    addu $v0, $a0, $t0
    sb $v1, 0x0($a2)
    andi $v1, $v1, 0x3
    sb $v0, -0x1($a2)
    sll $v0, $v0, 24
    sb $v1, 0x0($a2)
    lui $at, %hi(D_8009D86D)
    addiu $at, $at, %lo(D_8009D86D)
    addu $at, $at, $t2
    lbu $v1, 0x0($at)
    sra $v0, $v0, 24
    div $zero, $v0, $v1
    bne $v1, $zero, .L801D7260
     nop
    break 7
.L801D7260:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801D7278
     lui $at, 0x8000
    bne $v0, $at, .L801D7278
     nop
    break 6
.L801D7278:
    mfhi $v1
    j .L801D71A8
     sb $v1, -0x1($a2)
.L801D7284:
    lui $v0, %hi(materia_menu_step)
    lw $v0, %lo(materia_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(materia_cursors)
    addiu $v0, $v0, %lo(materia_cursors)
    addu $a0, $a0, $v0
.L801D72A8:
    jal MenuCursorMove
     nop
.L801D72B0:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L801D7FB0
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D00D0)
    addiu $at, $at, %lo(D_801D00D0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D72E8:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x2040
    beq $v0, $zero, .L801D7320
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_801DF59B)
    lbu $v1, %lo(D_801DF59B)($v1)
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    lui $at, %hi(D_801DF5AD)
    sb $v1, %lo(D_801DF5AD)($at)
    j .L801D7FB0
     nop
.L801D7320:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D7FB0
     nop
    lui $s1, %hi(D_801DF59B)
    addiu $s1, $s1, %lo(D_801DF59B)
    lb $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L801D73DC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    addiu $a0, $s1, 0x3D
    ori $t0, $zero, 0x4
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    addu $a1, $zero, $zero
    lui $at, %hi(materia_menu_step)
    sw $t0, %lo(materia_menu_step)($at)
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $v0, $v0, 6
    lui $at, %hi(D_8009D86D)
    addiu $at, $at, %lo(D_8009D86D)
    addu $at, $at, $v0
    lbu $a3, 0x0($at)
    addu $a2, $zero, $zero
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    lui $at, %hi(D_8009D86D)
    addiu $at, $at, %lo(D_8009D86D)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0x1
    sw $t0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v0, 0x2C($sp)
    sw $v0, 0x30($sp)
    sw $zero, 0x34($sp)
    jal MenuCursorInit
     sw $v1, 0x1C($sp)
    j .L801D7FB0
     nop
.L801D73DC:
    bne $s4, $zero, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    addiu $a0, $s1, 0x85
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x8
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    ori $v0, $zero, 0x4
    ori $s0, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $s0, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    addiu $a0, $s1, 0x97
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0xA
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xC8
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $s0, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    j .L801D7B30
     sw $zero, 0x2C($sp)
.L801D7478:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D74CC
     nop
    lui $v0, %hi(D_801DF5AC)
    lb $v0, %lo(D_801DF5AC)($v0)
    nop
    bne $s6, $v0, .L801D74CC
     nop
    bne $s6, $zero, .L801D74CC
     nop
    lui $v0, %hi(D_801DF5AD)
    lbu $v0, %lo(D_801DF5AD)($v0)
    lui $at, %hi(materia_menu_step)
    sw $zero, %lo(materia_menu_step)($at)
    lui $at, %hi(D_801DF59B)
    sb $v0, %lo(D_801DF59B)($at)
    j .L801D7FB0
     nop
.L801D74CC:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7578
     nop
    lui $v1, %hi(D_801DF5AD)
    lb $v1, %lo(D_801DF5AD)($v1)
    nop
    beq $v1, $zero, .L801D7508
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D7520
     nop
    j .L801D7534
     nop
.L801D7508:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetWeaponSlots
     nop
    j .L801D7534
     addu $s5, $v0, $zero
.L801D7520:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetArmorSlots
     nop
    addu $s5, $v0, $zero
.L801D7534:
    lui $v0, %hi(D_801DF5AC)
    lb $v0, %lo(D_801DF5AC)($v0)
    nop
    addu $v0, $s5, $v0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7748
     nop
    bne $s4, $zero, .L801D7750
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x3
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7578:
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L801D7790
     nop
    lui $v1, %hi(D_801DF5AD)
    lb $v1, %lo(D_801DF5AD)($v1)
    nop
    beq $v1, $zero, .L801D75A8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D7678
     nop
    j .L801D7FB0
     nop
.L801D75A8:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetWeaponSlots
     nop
    lui $a0, %hi(D_801DF5AC)
    lb $a0, %lo(D_801DF5AC)($a0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7748
     nop
    bne $s4, $zero, .L801D7750
     addiu $s0, $zero, -0x1
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_menu_records)
    lw $v1, %lo(materia_menu_records)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $v0
    lw $a0, 0x40($v1)
    nop
    beq $a0, $s0, .L801D7EDC
     nop
    jal AddMateria
     nop
    addu $s1, $v0, $zero
    bne $s1, $s0, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    lui $a1, %hi(materia_menu_records)
    lw $a1, %lo(materia_menu_records)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF5AC)
    lb $v1, %lo(D_801DF5AC)($v1)
    addu $v0, $v0, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    j .L801D7DC8
     sw $s1, 0x40($v1)
.L801D7678:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetArmorSlots
     nop
    lui $a0, %hi(D_801DF5AC)
    lb $a0, %lo(D_801DF5AC)($a0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7748
     nop
    bne $s4, $zero, .L801D7750
     addiu $s0, $zero, -0x1
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_menu_records)
    lw $v1, %lo(materia_menu_records)($v1)
    sll $v0, $v0, 2
    addu $v0, $v0, $v1
    sll $v1, $a0, 2
    addu $v1, $v1, $v0
    lw $a0, 0x60($v1)
    nop
    beq $a0, $s0, .L801D7EDC
     nop
    jal AddMateria
     nop
    addu $s1, $v0, $zero
    bne $s1, $s0, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    lui $a1, %hi(materia_menu_records)
    lw $a1, %lo(materia_menu_records)($a1)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $v1, %hi(D_801DF5AC)
    lb $v1, %lo(D_801DF5AC)($v1)
    addu $v0, $v0, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    j .L801D7DC8
     sw $s1, 0x60($v1)
.L801D7748:
    beq $s4, $zero, .L801D7EDC
     nop
.L801D7750:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801D7EDC
     nop
    lui $a0, %hi(materia_locked_text)
    addiu $a0, $a0, %lo(materia_locked_text)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D7EDC
     nop
.L801D7790:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D77C8
     andi $v0, $v1, 0x80
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $a0, $zero, 0x5
    jal StartMenuTransition
     addu $a1, $zero, $zero
    jal SetMenuScreen
     addu $a0, $zero, $zero
    jal MateriaMenuClose
     nop
    j .L801D7FB0
     nop
.L801D77C8:
    beq $v0, $zero, .L801D7FB0
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $a0, $zero, 0x4
    jal StartMenuTransition
     ori $a1, $zero, 0x4
    jal SetMenuScreen
     ori $a0, $zero, 0x4
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    lui $at, %hi(menu_member)
    sw $v0, %lo(menu_member)($at)
    jal MateriaMenuClose
     nop
    j .L801D7FB0
     nop
.L801D7810:
    lui $v0, %hi(D_801DF5CE)
    lh $v0, %lo(D_801DF5CE)($v0)
    nop
    bne $v0, $zero, .L801D7FB0
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7990
     andi $v0, $v1, 0x40
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    lui $a1, %hi(D_801DF5AD)
    lb $a1, %lo(D_801DF5AD)($a1)
    nop
    beq $a1, $zero, .L801D786C
     nop
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L801D78F4
     nop
    j .L801D7DC0
     nop
.L801D786C:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(D_801DF5AC)
    lb $v1, %lo(D_801DF5AC)($v1)
    lui $a0, %hi(D_801DF5D1)
    lb $a0, %lo(D_801DF5D1)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801DF5C8)
    lh $v0, %lo(D_801DF5C8)($v0)
    lw $s0, 0x40($v1)
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x40($v1)
    lui $v0, %hi(D_801DF5C8)
    lh $v0, %lo(D_801DF5C8)($v0)
    lui $a0, %hi(D_801DF5D1)
    lb $a0, %lo(D_801DF5D1)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(materia_menu_step)
    sw $v1, %lo(materia_menu_step)($at)
    j .L801D7974
     addu $v0, $v0, $a0
.L801D78F4:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(D_801DF5AC)
    lb $v1, %lo(D_801DF5AC)($v1)
    lui $a0, %hi(D_801DF5D1)
    lb $a0, %lo(D_801DF5D1)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801DF5C8)
    lh $v0, %lo(D_801DF5C8)($v0)
    lw $s0, 0x60($v1)
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(materia_menu_step)
    sw $a1, %lo(materia_menu_step)($at)
    sw $v0, 0x60($v1)
    lui $v0, %hi(D_801DF5C8)
    lh $v0, %lo(D_801DF5C8)($v0)
    lui $v1, %hi(D_801DF5D1)
    lb $v1, %lo(D_801DF5D1)($v1)
    nop
    addu $v0, $v0, $v1
.L801D7974:
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    sw $s0, 0x0($at)
    j .L801D7DC0
     nop
.L801D7990:
    beq $v0, $zero, .L801D7FB0
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D79B4:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7DF4
     andi $v0, $v1, 0x40
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801DF5E2)
    lb $v1, %lo(D_801DF5E2)($v1)
    lui $v0, %hi(D_801DF5E3)
    lb $v0, %lo(D_801DF5E3)($v0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    sll $v0, $v1, 1
    addu $v0, $v0, $v1
    lui $v1, %hi(materia_commands)
    lw $v1, %lo(materia_commands)($v1)
    sll $v0, $v0, 1
    addu $v0, $v0, $v1
    lbu $v0, 0x1($v0)
    nop
    addiu $v1, $v0, -0x1
    sltiu $v0, $v1, 0x9
    beq $v0, $zero, .L801D7FB0
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0100)
    addiu $at, $at, %lo(D_801D0100)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D7A3C:
    jal ClearUselessAll
     nop
    lui $a0, %hi(D_801DF5EA)
    addiu $a0, $a0, %lo(D_801DF5EA)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x3
    ori $v0, $zero, 0x5
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    ori $v0, $zero, 0x3
    sw $v0, 0x10($sp)
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0x12
    sw $v0, 0x20($sp)
    ori $v0, $zero, 0x2
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    j .L801D7B30
     sw $v0, 0x2C($sp)
.L801D7A94:
    lui $a0, %hi(D_801DF5FC)
    addiu $a0, $a0, %lo(D_801DF5FC)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x6
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    ori $v0, $zero, 0x3
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0x1
    sw $v0, 0x1C($sp)
    ori $v0, $zero, 0x10
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    j .L801D7B30
     sw $zero, 0x2C($sp)
.L801D7AE4:
    lui $a0, %hi(D_801DF60E)
    addiu $a0, $a0, %lo(D_801DF60E)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x7
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    ori $v0, $zero, 0x3
    ori $v1, $zero, 0x2
    sw $v0, 0x10($sp)
    ori $v0, $zero, 0xC
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
.L801D7B30:
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D7FB0
     nop
.L801D7B44:
    lui $v0, %hi(D_801DF5F2)
    lh $v0, %lo(D_801DF5F2)($v0)
    j .L801D7B6C
     nop
.L801D7B54:
    lui $v0, %hi(D_801DF604)
    lh $v0, %lo(D_801DF604)($v0)
    j .L801D7B6C
     nop
.L801D7B64:
    lui $v0, %hi(D_801DF616)
    lh $v0, %lo(D_801DF616)($v0)
.L801D7B6C:
    nop
    bne $v0, $zero, .L801D7FB0
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D7FB0
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x4
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7BAC:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7DF0
     ori $v0, $zero, 0x1
    lui $s0, %hi(D_801DF62B)
    lb $s0, %lo(D_801DF62B)($s0)
    nop
    beq $s0, $v0, .L801D7C24
     slti $v0, $s0, 0x2
    beq $v0, $zero, .L801D7BF0
     nop
    beq $s0, $zero, .L801D7C0C
     nop
    j .L801D7FB0
     nop
.L801D7BF0:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L801D7C50
     ori $v0, $zero, 0x3
    beq $s0, $v0, .L801D7F8C
     ori $a0, $zero, 0x1
    j .L801D7FB0
     nop
.L801D7C0C:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    jal SortMateriaStock
     addu $a0, $zero, $zero
    j .L801D7FB0
     nop
.L801D7C24:
    jal OpenMateriaExchange
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0xB
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    lui $at, %hi(exchange_is_open)
    sw $s0, %lo(exchange_is_open)($at)
    j .L801D7FB0
     nop
.L801D7C50:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    lui $s4, %hi(characterRecordNumbers)
    addiu $s4, $s4, %lo(characterRecordNumbers)
    lui $s2, %hi(party_members)
    addiu $s2, $s2, %lo(party_members)
    addiu $s6, $s2, -0x464
    addiu $s3, $zero, -0x1
    addiu $s5, $s2, -0x444
    addu $s1, $zero, $zero
.L801D7C78:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    addu $v0, $s1, $v0
    lw $s0, 0x0($v0)
    nop
    beq $s0, $s3, .L801D7D14
     nop
    jal AddMateria
     addu $a0, $s0, $zero
    beq $s0, $v0, .L801D7D14
     nop
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s6
    addu $v0, $s1, $v0
    sw $s3, 0x0($v0)
.L801D7D14:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    addu $v0, $s1, $v0
    lw $s0, 0x0($v0)
    nop
    beq $s0, $s3, .L801D7DB0
     nop
    jal AddMateria
     addu $a0, $s0, $zero
    beq $s0, $v0, .L801D7DB0
     nop
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $s2
    lbu $v0, 0x0($v0)
    nop
    sll $v0, $v0, 2
    addu $v0, $v0, $s4
    lw $v1, 0x0($v0)
    nop
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $s5
    addu $v0, $s1, $v0
    sw $s3, 0x0($v0)
.L801D7DB0:
    addiu $s1, $s1, 0x4
    slti $v0, $s1, 0x20
    bne $v0, $zero, .L801D7C78
     nop
.L801D7DC0:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
.L801D7DC8:
    jal ComputeMemberStats
     nop
    lui $a0, %hi(materia_member)
    lbu $a0, %lo(materia_member)($a0)
    jal UpdateCharacterStats
     nop
    jal UpdatePartyWideBonuses
     nop
    j .L801D7FB0
     nop
.L801D7DF0:
    andi $v0, $v1, 0x40
.L801D7DF4:
    beq $v0, $zero, .L801D7FB0
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(materia_menu_step)
    sw $zero, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7E14:
    lui $s0, %hi(D_801DF63A)
    addiu $s0, $s0, %lo(D_801DF63A)
    lh $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L801D7FB0
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7EEC
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801DF63D)
    lb $v0, %lo(D_801DF63D)($v0)
    lui $v1, %hi(D_801DF634)
    lh $v1, %lo(D_801DF634)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    addiu $a0, $s0, 0xA
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x1
    ori $a3, $zero, 0x1
    ori $v0, $zero, 0x2
    ori $v1, $zero, 0x1
    sw $v0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $zero, 0x2C($sp)
    sw $v1, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    ori $v0, $zero, 0xA
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7EDC:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x3
    j .L801D7FB0
     nop
.L801D7EEC:
    beq $v0, $zero, .L801D7FB0
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x8
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7F10:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7F84
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801DF64F)
    lb $v0, %lo(D_801DF64F)($v0)
    nop
    bne $v0, $zero, .L801D7F8C
     ori $a0, $zero, 0x1
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801DF63D)
    lb $v1, %lo(D_801DF63D)($v1)
    lui $a0, %hi(D_801DF634)
    lh $a0, %lo(D_801DF634)($a0)
    ori $v0, $zero, 0x9
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    addiu $v0, $zero, -0x1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009CE60)
    addiu $at, $at, %lo(D_8009CE60)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    j .L801D7F98
     ori $v0, $zero, 0x9
.L801D7F84:
    beq $v0, $zero, .L801D7FB0
     ori $a0, $zero, 0x4
.L801D7F8C:
    jal PlayMateriaMenuSound
     nop
    ori $v0, $zero, 0x9
.L801D7F98:
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7FB0
     nop
.L801D7FA8:
    jal RunMateriaExchange
     nop
.L801D7FB0:
    lw $ra, 0x8C($sp)
    lw $s6, 0x88($sp)
    lw $s5, 0x84($sp)
    lw $s4, 0x80($sp)
    lw $s3, 0x7C($sp)
    lw $s2, 0x78($sp)
    lw $s1, 0x74($sp)
    lw $s0, 0x70($sp)
    addiu $sp, $sp, 0x90
    jr $ra
     nop

# @table eqipmenu 801D00D0 D_801D00D0
.section .rodata.D_801D00D0, "a", @progbits
.globl D_801D00D0
D_801D00D0:
    .word .L801D72E8
    .word .L801D7478
    .word .L801D7FB0
    .word .L801D7810
    .word .L801D79B4
    .word .L801D7B44
    .word .L801D7B54
    .word .L801D7B64
    .word .L801D7BAC
    .word .L801D7E14
    .word .L801D7F10
    .word .L801D7FA8

# @table eqipmenu 801D0100 D_801D0100
.section .rodata.D_801D0100, "a", @progbits
.globl D_801D0100
D_801D0100:
    .word .L801D7A3C
    .word .L801D7A94
    .word .L801D7FB0
    .word .L801D7AE4
    .word .L801D7FB0
    .word .L801D7FB0
    .word .L801D7FB0
    .word .L801D7A3C
    .word .L801D7A94

# @routine eqipmenu 801D7FDC MateriaMenuClose
# WHAT IT DOES: Leaves the materia menu.
# HOW: It clears the switch that opening the menu has set.
# Entry: nothing. Exit: materia_menu_is_open 0.
.section .text.MateriaMenuClose, "ax", @progbits
.globl MateriaMenuClose
MateriaMenuClose:
    lui $at, %hi(materia_menu_is_open)
    sw $zero, %lo(materia_menu_is_open)($at)
    jr $ra
     nop

# @routine eqipmenu 801D7FEC MateriaMenuEveryRound
# WHAT IT DOES: Nothing. The menu calls it at each 256th picture.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.MateriaMenuEveryRound, "ax", @progbits
.globl MateriaMenuEveryRound
MateriaMenuEveryRound:
    jr $ra
     nop
