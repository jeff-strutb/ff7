# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine eqipmenu 801D6B74 RunMateriaMenu
# WHAT IT DOES: One picture of the materia menu: draws all of it and does what the buttons ask.
# HOW: materia_menu_step is the step. Each has its cursor in materia_cursors and its drawing in the routines above. In
#      the commands the cursor goes over those that open nothing. Sephiroth's materia cannot be touched,
#      a message says so. The loop that should fill the record of the materia with 255 writes the byte
#      behind it 128 times, a fault of the original.
# Entry: the number of the picture. Exit: no result, though it is declared with one.
.section .text.RunMateriaMenu, "ax", @progbits
.globl RunMateriaMenu
RunMateriaMenu:
    addiu $sp, $sp, -0x88
    sw $s0, 0x68($sp)
    addu $s0, $a0, $zero
    andi $v0, $s0, 0xFF
    sw $ra, 0x84($sp)
    sw $s6, 0x80($sp)
    sw $s5, 0x7C($sp)
    sw $s4, 0x78($sp)
    sw $s3, 0x74($sp)
    sw $s2, 0x70($sp)
    sw $s1, 0x6C($sp)
    lui $at, %hi(materia_menu_picture)
    sw $s0, %lo(materia_menu_picture)($at)
    bne $v0, $zero, .L801D6BB8
     addu $s2, $zero, $zero
    jal MateriaMenuEveryRound
     nop
.L801D6BB8:
    lui $v0, %hi(materia_info_buffer)
    addiu $v0, $v0, %lo(materia_info_buffer)
    addiu $a1, $v0, 0x80
    lui $v1, %hi(D_8009CB47)
    lbu $v1, %lo(D_8009CB47)($v1)
    ori $a0, $zero, 0xFF
    lui $at, %hi(materia_shown_info)
    sw $v0, %lo(materia_shown_info)($at)
    lui $at, %hi(materia_info)
    sw $v0, %lo(materia_info)($at)
    andi $s4, $v1, 0x1
.L801D6BE4:
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x80
    bne $v0, $zero, .L801D6BE4
     sb $a0, 0x0($a1)
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    lui $v1, %hi(D_8009CEE8)
    addiu $v1, $v1, %lo(D_8009CEE8)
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
    bne $v0, $zero, .L801D6F28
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
    ori $a1, $zero, 0x17
    lui $s0, %hi(materia_menu_texts)
    addiu $s0, $s0, %lo(materia_menu_texts)
    addu $a2, $s0, $zero
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0x9A
    ori $a1, $zero, 0x2F
    addiu $a2, $s0, 0x10
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x5
    ori $a0, $zero, 0xA2
    ori $a1, $zero, 0x23
    addiu $a2, $s0, 0x40
    jal DrawMenuSignsLow
     ori $a3, $zero, 0x7
    ori $a0, $zero, 0xA2
    ori $a1, $zero, 0x3B
    addiu $a2, $s0, 0x50
    sltiu $a3, $s4, 0x1
    subu $a3, $zero, $a3
    jal DrawMenuSignsLow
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
    lui $v0, %hi(D_80073724)
    addiu $v0, $v0, %lo(D_80073724)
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
    lui $v0, %hi(D_80071CB5)
    addiu $v0, $v0, %lo(D_80071CB5)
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
.L801D6E84:
    jal DrawMenuWindowLow
     addu $a0, $s3, $zero
    addiu $s2, $s2, 0x1
    slti $v0, $s2, 0x2
    bne $v0, $zero, .L801D6E84
     addiu $s3, $s3, 0x8
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    ori $v0, $zero, 0x3
    beq $v1, $v0, .L801D6EDC
     slti $v0, $v1, 0x4
    beq $v0, $zero, .L801D6EC8
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D6EDC
     nop
    j .L801D6EFC
     nop
.L801D6EC8:
    slti $v0, $v1, 0xA
    beq $v0, $zero, .L801D6EFC
     slti $v0, $v1, 0x8
    bne $v0, $zero, .L801D6EFC
     nop
.L801D6EDC:
    lui $s0, %hi(D_801D8680)
    addiu $s0, $s0, %lo(D_801D8680)
    jal DrawMenuWindowLow
     addu $a0, $s0, $zero
    jal DrawMenuWindowLow
     addiu $a0, $s0, 0x8
    j .L801D6F30
     nop
.L801D6EFC:
    lui $v0, %hi(D_801DF3A3)
    lb $v0, %lo(D_801DF3A3)($v0)
    nop
    bne $v0, $zero, .L801D6EDC
     nop
    lui $a0, %hi(D_801D8690)
    addiu $a0, $a0, %lo(D_801D8690)
    jal DrawMenuWindowLow
     nop
    j .L801D6F30
     nop
.L801D6F28:
    jal DrawMateriaExchangeLow
     addu $a0, $s0, $zero
.L801D6F30:
    jal GetMenuTransition
     nop
    bne $v0, $zero, .L801D7EDC
     nop
    jal IsMenuMessageOpen
     nop
    andi $v0, $v0, 0xFF
    bne $v0, $zero, .L801D7EDC
     nop
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    nop
    bltz $v1, .L801D7054
     slti $v0, $v1, 0x2
    bne $v0, $zero, .L801D6F78
     ori $v0, $zero, 0x8
    bne $v1, $v0, .L801D7058
     ori $v0, $zero, 0x4
.L801D6F78:
    lui $v1, %hi(menu_pad_repeated)
    lhu $v1, %lo(menu_pad_repeated)($v1)
    nop
    andi $v0, $v1, 0x4
    beq $v0, $zero, .L801D6FEC
     ori $a1, $zero, 0x2
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
    ori $v1, $zero, 0xFF
.L801D6F9C:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addiu $v0, $v0, -0x1
    lui $at, %hi(materia_member)
    sw $v0, %lo(materia_member)($at)
    bgez $v0, .L801D6FC4
     nop
    lui $at, %hi(materia_member)
    sw $a1, %lo(materia_member)($at)
.L801D6FC4:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D6F9C
     nop
    j .L801D704C
     nop
.L801D6FEC:
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L801D704C
     ori $v1, $zero, 0xFF
    lui $a0, %hi(party_members)
    addiu $a0, $a0, %lo(party_members)
.L801D7000:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(materia_member)
    sw $v0, %lo(materia_member)($at)
    slti $v0, $v0, 0x3
    bne $v0, $zero, .L801D702C
     nop
    lui $at, %hi(materia_member)
    sw $zero, %lo(materia_member)($at)
.L801D702C:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $v1, .L801D7000
     nop
.L801D704C:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
.L801D7054:
    ori $v0, $zero, 0x4
.L801D7058:
    beq $v1, $v0, .L801D70A0
     slti $v0, $v1, 0x5
    beq $v0, $zero, .L801D7078
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D708C
     nop
    j .L801D71CC
     nop
.L801D7078:
    ori $v0, $zero, 0xB
    beq $v1, $v0, .L801D71F8
     nop
    j .L801D71CC
     nop
.L801D708C:
    lui $a0, %hi(D_801DF3B4)
    addiu $a0, $a0, %lo(D_801DF3B4)
    lb $s6, 0x0($a0)
    j .L801D71F0
     addiu $a0, $a0, -0xA
.L801D70A0:
    lui $s0, %hi(D_801DF3EA)
    addiu $s0, $s0, %lo(D_801DF3EA)
    lb $s6, 0x0($s0)
    lui $s1, %hi(D_801DF3EB)
    lb $s1, %lo(D_801DF3EB)($s1)
    jal MenuCursorMove
     addiu $a0, $s0, -0xA
    addiu $a2, $s0, 0x1
    lb $v0, 0x0($s0)
    lui $t1, %hi(materia_commands)
    lw $t1, %lo(materia_commands)($t1)
    subu $t0, $v0, $s6
    lui $v0, %hi(D_801DF3EB)
    lb $v0, %lo(D_801DF3EB)($v0)
    lui $v1, %hi(materia_member)
    lw $v1, %lo(materia_member)($v1)
    subu $a3, $v0, $s1
    sll $v0, $v1, 4
    addu $v0, $v0, $v1
    sll $t2, $v0, 6
.L801D70F0:
    bne $a3, $zero, .L801D7138
     nop
    bne $t0, $zero, .L801D7138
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
    beq $v0, $zero, .L801D71F8
     nop
    sb $zero, 0x0($a2)
    sb $zero, -0x1($a2)
.L801D7138:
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
    beq $v0, $zero, .L801D71F8
     addu $v1, $a1, $a3
    addu $v0, $a0, $t0
    sb $v1, 0x0($a2)
    andi $v1, $v1, 0x3
    sb $v0, -0x1($a2)
    sll $v0, $v0, 24
    sb $v1, 0x0($a2)
    lui $at, %hi(D_8009CEBD)
    addiu $at, $at, %lo(D_8009CEBD)
    addu $at, $at, $t2
    lbu $v1, 0x0($at)
    sra $v0, $v0, 24
    div $zero, $v0, $v1
    bne $v1, $zero, .L801D71A8
     nop
    break 7
.L801D71A8:
    addiu $at, $zero, -0x1
    bne $v1, $at, .L801D71C0
     lui $at, 0x8000
    bne $v0, $at, .L801D71C0
     nop
    break 6
.L801D71C0:
    mfhi $v1
    j .L801D70F0
     sb $v1, -0x1($a2)
.L801D71CC:
    lui $v0, %hi(materia_menu_step)
    lw $v0, %lo(materia_menu_step)($v0)
    nop
    sll $a0, $v0, 3
    addu $a0, $a0, $v0
    sll $a0, $a0, 1
    lui $v0, %hi(materia_cursors)
    addiu $v0, $v0, %lo(materia_cursors)
    addu $a0, $a0, $v0
.L801D71F0:
    jal MenuCursorMove
     nop
.L801D71F8:
    lui $v1, %hi(materia_menu_step)
    lw $v1, %lo(materia_menu_step)($v1)
    nop
    sltiu $v0, $v1, 0xC
    beq $v0, $zero, .L801D7EDC
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D00D0)
    addiu $at, $at, %lo(D_801D00D0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D7230:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x2040
    beq $v0, $zero, .L801D7268
     ori $v0, $zero, 0x1
    lui $v1, %hi(D_801DF3A3)
    lbu $v1, %lo(D_801DF3A3)($v1)
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    lui $at, %hi(D_801DF3B5)
    sb $v1, %lo(D_801DF3B5)($at)
    j .L801D7EDC
     nop
.L801D7268:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x20
    beq $v0, $zero, .L801D7EDC
     nop
    lui $s1, %hi(D_801DF3A3)
    addiu $s1, $s1, %lo(D_801DF3A3)
    lb $v0, 0x0($s1)
    nop
    bne $v0, $zero, .L801D7324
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
    lui $at, %hi(D_8009CEBD)
    addiu $at, $at, %lo(D_8009CEBD)
    addu $at, $at, $v0
    lbu $a3, 0x0($at)
    addu $a2, $zero, $zero
    sw $t0, 0x10($sp)
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    lui $at, %hi(D_8009CEBD)
    addiu $at, $at, %lo(D_8009CEBD)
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
    j .L801D7EDC
     nop
.L801D7324:
    bne $s4, $zero, .L801D7E08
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
    j .L801D7A5C
     sw $zero, 0x2C($sp)
.L801D73C0:
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x8000
    beq $v0, $zero, .L801D7414
     nop
    lui $v0, %hi(D_801DF3B4)
    lb $v0, %lo(D_801DF3B4)($v0)
    nop
    bne $s6, $v0, .L801D7414
     nop
    bne $s6, $zero, .L801D7414
     nop
    lui $v0, %hi(D_801DF3B5)
    lbu $v0, %lo(D_801DF3B5)($v0)
    lui $at, %hi(materia_menu_step)
    sw $zero, %lo(materia_menu_step)($at)
    lui $at, %hi(D_801DF3A3)
    sb $v0, %lo(D_801DF3A3)($at)
    j .L801D7EDC
     nop
.L801D7414:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D74C0
     nop
    lui $v1, %hi(D_801DF3B5)
    lb $v1, %lo(D_801DF3B5)($v1)
    nop
    beq $v1, $zero, .L801D7450
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D7468
     nop
    j .L801D747C
     nop
.L801D7450:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetWeaponSlots
     nop
    j .L801D747C
     addu $s5, $v0, $zero
.L801D7468:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetArmorSlots
     nop
    addu $s5, $v0, $zero
.L801D747C:
    lui $v0, %hi(D_801DF3B4)
    lb $v0, %lo(D_801DF3B4)($v0)
    nop
    addu $v0, $s5, $v0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7690
     nop
    bne $s4, $zero, .L801D7698
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0x3
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D74C0:
    andi $v0, $v1, 0x10
    beq $v0, $zero, .L801D76D8
     nop
    lui $v1, %hi(D_801DF3B5)
    lb $v1, %lo(D_801DF3B5)($v1)
    nop
    beq $v1, $zero, .L801D74F0
     ori $v0, $zero, 0x1
    beq $v1, $v0, .L801D75C0
     nop
    j .L801D7EDC
     nop
.L801D74F0:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetWeaponSlots
     nop
    lui $a0, %hi(D_801DF3B4)
    lb $a0, %lo(D_801DF3B4)($a0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7690
     nop
    bne $s4, $zero, .L801D7698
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
    beq $a0, $s0, .L801D7E08
     nop
    jal AddMateria
     nop
    addu $s1, $v0, $zero
    bne $s1, $s0, .L801D7E08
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
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    j .L801D7CF4
     sw $s1, 0x40($v1)
.L801D75C0:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
    jal GetArmorSlots
     nop
    lui $a0, %hi(D_801DF3B4)
    lb $a0, %lo(D_801DF3B4)($a0)
    nop
    addu $v0, $v0, $a0
    lbu $v0, 0x0($v0)
    nop
    beq $v0, $zero, .L801D7690
     nop
    bne $s4, $zero, .L801D7698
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
    beq $a0, $s0, .L801D7E08
     nop
    jal AddMateria
     nop
    addu $s1, $v0, $zero
    bne $s1, $s0, .L801D7E08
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
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    addu $v0, $v0, $a1
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    j .L801D7CF4
     sw $s1, 0x60($v1)
.L801D7690:
    beq $s4, $zero, .L801D7E08
     nop
.L801D7698:
    lui $v0, %hi(materia_member)
    lw $v0, %lo(materia_member)($v0)
    nop
    lui $at, %hi(party_members)
    addiu $at, $at, %lo(party_members)
    addu $at, $at, $v0
    lbu $v1, 0x0($at)
    ori $v0, $zero, 0xA
    bne $v1, $v0, .L801D7E08
     nop
    lui $a0, %hi(materia_locked_text)
    addiu $a0, $a0, %lo(materia_locked_text)
    jal OpenMenuMessage
     ori $a1, $zero, 0x7
    j .L801D7E08
     nop
.L801D76D8:
    andi $v0, $v1, 0x40
    beq $v0, $zero, .L801D7710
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
    j .L801D7EDC
     nop
.L801D7710:
    beq $v0, $zero, .L801D7EDC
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
    j .L801D7EDC
     nop
.L801D7758:
    lui $v0, %hi(D_801DF3D6)
    lh $v0, %lo(D_801DF3D6)($v0)
    nop
    bne $v0, $zero, .L801D7EDC
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D78D8
     andi $v0, $v1, 0x40
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1BF
    lui $a1, %hi(D_801DF3B5)
    lb $a1, %lo(D_801DF3B5)($a1)
    nop
    beq $a1, $zero, .L801D77B4
     nop
    ori $v0, $zero, 0x1
    beq $a1, $v0, .L801D783C
     nop
    j .L801D7CEC
     nop
.L801D77B4:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    lui $a0, %hi(D_801DF3D9)
    lb $a0, %lo(D_801DF3D9)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801DF3D0)
    lh $v0, %lo(D_801DF3D0)($v0)
    lw $s0, 0x40($v1)
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    sw $v0, 0x40($v1)
    lui $v0, %hi(D_801DF3D0)
    lh $v0, %lo(D_801DF3D0)($v0)
    lui $a0, %hi(D_801DF3D9)
    lb $a0, %lo(D_801DF3D9)($a0)
    ori $v1, $zero, 0x1
    lui $at, %hi(materia_menu_step)
    sw $v1, %lo(materia_menu_step)($at)
    j .L801D78BC
     addu $v0, $v0, $a0
.L801D783C:
    lui $v1, %hi(materia_record_number)
    lw $v1, %lo(materia_record_number)($v1)
    lui $a0, %hi(materia_menu_records)
    lw $a0, %lo(materia_menu_records)($a0)
    sll $v0, $v1, 5
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    addu $v0, $v0, $a0
    lui $v1, %hi(D_801DF3B4)
    lb $v1, %lo(D_801DF3B4)($v1)
    lui $a0, %hi(D_801DF3D9)
    lb $a0, %lo(D_801DF3D9)($a0)
    sll $v1, $v1, 2
    addu $v1, $v1, $v0
    lui $v0, %hi(D_801DF3D0)
    lh $v0, %lo(D_801DF3D0)($v0)
    lw $s0, 0x60($v1)
    addu $v0, $v0, $a0
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    lui $at, %hi(materia_menu_step)
    sw $a1, %lo(materia_menu_step)($at)
    sw $v0, 0x60($v1)
    lui $v0, %hi(D_801DF3D0)
    lh $v0, %lo(D_801DF3D0)($v0)
    lui $v1, %hi(D_801DF3D9)
    lb $v1, %lo(D_801DF3D9)($v1)
    nop
    addu $v0, $v0, $v1
.L801D78BC:
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    sw $s0, 0x0($at)
    j .L801D7CEC
     nop
.L801D78D8:
    beq $v0, $zero, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x1
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D78FC:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7D20
     andi $v0, $v1, 0x40
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801DF3EA)
    lb $v1, %lo(D_801DF3EA)($v1)
    lui $v0, %hi(D_801DF3EB)
    lb $v0, %lo(D_801DF3EB)($v0)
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
    beq $v0, $zero, .L801D7EDC
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_801D0100)
    addiu $at, $at, %lo(D_801D0100)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L801D7984:
    jal ClearUselessAll
     nop
    lui $a0, %hi(D_801DF3F2)
    addiu $a0, $a0, %lo(D_801DF3F2)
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
    j .L801D7A5C
     sw $v0, 0x2C($sp)
.L801D79DC:
    lui $a0, %hi(D_801DF404)
    addiu $a0, $a0, %lo(D_801DF404)
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x2
    ori $v0, $zero, 0x6
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    ori $v0, $zero, 0x3
    ori $v1, $zero, 0x2
    sw $v0, 0x10($sp)
    j .L801D7A40
     ori $v0, $zero, 0x8
.L801D7A10:
    lui $a0, %hi(D_801DF416)
    addiu $a0, $a0, %lo(D_801DF416)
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
.L801D7A40:
    sw $zero, 0x14($sp)
    sw $zero, 0x18($sp)
    sw $v1, 0x1C($sp)
    sw $v0, 0x20($sp)
    sw $zero, 0x24($sp)
    sw $zero, 0x28($sp)
    sw $v1, 0x2C($sp)
.L801D7A5C:
    sw $zero, 0x30($sp)
    jal MenuCursorInit
     sw $zero, 0x34($sp)
    j .L801D7EDC
     nop
.L801D7A70:
    lui $v0, %hi(D_801DF3FA)
    lh $v0, %lo(D_801DF3FA)($v0)
    j .L801D7A98
     nop
.L801D7A80:
    lui $v0, %hi(D_801DF40C)
    lh $v0, %lo(D_801DF40C)($v0)
    j .L801D7A98
     nop
.L801D7A90:
    lui $v0, %hi(D_801DF41E)
    lh $v0, %lo(D_801DF41E)($v0)
.L801D7A98:
    nop
    bne $v0, $zero, .L801D7EDC
     nop
    lui $v0, %hi(menu_pad_pressed)
    lhu $v0, %lo(menu_pad_pressed)($v0)
    nop
    andi $v0, $v0, 0x40
    beq $v0, $zero, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x4
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D7AD8:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7D1C
     ori $v0, $zero, 0x1
    lui $s0, %hi(D_801DF433)
    lb $s0, %lo(D_801DF433)($s0)
    nop
    beq $s0, $v0, .L801D7B50
     slti $v0, $s0, 0x2
    beq $v0, $zero, .L801D7B1C
     nop
    beq $s0, $zero, .L801D7B38
     nop
    j .L801D7EDC
     nop
.L801D7B1C:
    ori $v0, $zero, 0x2
    beq $s0, $v0, .L801D7B7C
     ori $v0, $zero, 0x3
    beq $s0, $v0, .L801D7EB8
     ori $a0, $zero, 0x1
    j .L801D7EDC
     nop
.L801D7B38:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    jal SortMateriaStock
     addu $a0, $zero, $zero
    j .L801D7EDC
     nop
.L801D7B50:
    jal OpenMateriaExchange
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    ori $v0, $zero, 0xB
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    lui $at, %hi(exchange_is_open)
    sw $s0, %lo(exchange_is_open)($at)
    j .L801D7EDC
     nop
.L801D7B7C:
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
.L801D7BA4:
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
    beq $s0, $s3, .L801D7C40
     nop
    jal AddMateria
     addu $a0, $s0, $zero
    beq $s0, $v0, .L801D7C40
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
.L801D7C40:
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
    beq $s0, $s3, .L801D7CDC
     nop
    jal AddMateria
     addu $a0, $s0, $zero
    beq $s0, $v0, .L801D7CDC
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
.L801D7CDC:
    addiu $s1, $s1, 0x4
    slti $v0, $s1, 0x20
    bne $v0, $zero, .L801D7BA4
     nop
.L801D7CEC:
    lui $a0, %hi(materia_member)
    lw $a0, %lo(materia_member)($a0)
.L801D7CF4:
    jal ComputeMemberStats
     nop
    lui $a0, %hi(materia_member)
    lbu $a0, %lo(materia_member)($a0)
    jal UpdateCharacterStats
     nop
    jal UpdatePartyWideBonuses
     nop
    j .L801D7EDC
     nop
.L801D7D1C:
    andi $v0, $v1, 0x40
.L801D7D20:
    beq $v0, $zero, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    lui $at, %hi(materia_menu_step)
    sw $zero, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D7D40:
    lui $s0, %hi(D_801DF442)
    addiu $s0, $s0, %lo(D_801DF442)
    lh $v0, 0x0($s0)
    nop
    bne $v0, $zero, .L801D7EDC
     nop
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7E18
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801DF445)
    lb $v0, %lo(D_801DF445)($v0)
    lui $v1, %hi(D_801DF43C)
    lh $v1, %lo(D_801DF43C)($v1)
    nop
    addu $v0, $v0, $v1
    sll $v0, $v0, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v0
    lw $v1, 0x0($at)
    addiu $v0, $zero, -0x1
    beq $v1, $v0, .L801D7E08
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
    j .L801D7EDC
     nop
.L801D7E08:
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x3
    j .L801D7EDC
     nop
.L801D7E18:
    beq $v0, $zero, .L801D7EDC
     nop
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x4
    ori $v0, $zero, 0x8
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D7E3C:
    lui $v1, %hi(menu_pad_pressed)
    lhu $v1, %lo(menu_pad_pressed)($v1)
    nop
    andi $v0, $v1, 0x20
    beq $v0, $zero, .L801D7EB0
     andi $v0, $v1, 0x40
    lui $v0, %hi(D_801DF457)
    lb $v0, %lo(D_801DF457)($v0)
    nop
    bne $v0, $zero, .L801D7EB8
     ori $a0, $zero, 0x1
    jal PlayMateriaMenuSound
     ori $a0, $zero, 0x1
    lui $v1, %hi(D_801DF445)
    lb $v1, %lo(D_801DF445)($v1)
    lui $a0, %hi(D_801DF43C)
    lh $a0, %lo(D_801DF43C)($a0)
    ori $v0, $zero, 0x9
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    addiu $v0, $zero, -0x1
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_8009C4B0)
    addiu $at, $at, %lo(D_8009C4B0)
    addu $at, $at, $v1
    sw $v0, 0x0($at)
    j .L801D7EC4
     ori $v0, $zero, 0x9
.L801D7EB0:
    beq $v0, $zero, .L801D7EDC
     ori $a0, $zero, 0x4
.L801D7EB8:
    jal PlayMateriaMenuSound
     nop
    ori $v0, $zero, 0x9
.L801D7EC4:
    lui $at, %hi(materia_menu_step)
    sw $v0, %lo(materia_menu_step)($at)
    j .L801D7EDC
     nop
.L801D7ED4:
    jal RunMateriaExchange
     nop
.L801D7EDC:
    lw $ra, 0x84($sp)
    lw $s6, 0x80($sp)
    lw $s5, 0x7C($sp)
    lw $s4, 0x78($sp)
    lw $s3, 0x74($sp)
    lw $s2, 0x70($sp)
    lw $s1, 0x6C($sp)
    lw $s0, 0x68($sp)
    addiu $sp, $sp, 0x88
    jr $ra
     nop

# @table eqipmenu 801D00D0 D_801D00D0
.section .rodata.D_801D00D0, "a", @progbits
.globl D_801D00D0
D_801D00D0:
    .word .L801D7230
    .word .L801D73C0
    .word .L801D7EDC
    .word .L801D7758
    .word .L801D78FC
    .word .L801D7A70
    .word .L801D7A80
    .word .L801D7A90
    .word .L801D7AD8
    .word .L801D7D40
    .word .L801D7E3C
    .word .L801D7ED4

# @table eqipmenu 801D0100 D_801D0100
.section .rodata.D_801D0100, "a", @progbits
.globl D_801D0100
D_801D0100:
    .word .L801D7984
    .word .L801D79DC
    .word .L801D7EDC
    .word .L801D7A10
    .word .L801D7EDC
    .word .L801D7EDC
    .word .L801D7EDC
    .word .L801D7984
    .word .L801D79DC

# @routine eqipmenu 801D7F08 MateriaMenuClose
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

# @routine eqipmenu 801D7F18 MateriaMenuEveryRound
# WHAT IT DOES: Nothing. The menu calls it at each 256th picture.
# HOW: It returns.
# Entry: nothing. Exit: nothing.
.section .text.MateriaMenuEveryRound, "ax", @progbits
.globl MateriaMenuEveryRound
MateriaMenuEveryRound:
    jr $ra
     nop
