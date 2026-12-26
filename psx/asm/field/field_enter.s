# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine field 800A16CC EnterField
# WHAT IT DOES: The field program: makes the drawing areas, then runs field after field until another program is due.
# HOW: Six areas for each of the two pictures: the scene, layers 3 and 4, and the scene again after each. last_game_mode
#      says what ran before. After the menu, number 5, and after 13 the field's data still lie in memory and are not
#      read again. A field that begins anew gets a fresh state and its scripts start. When the loop of one field
#      ends, the request in its state says what comes. Request 1 is another field, where numbers 1 to 64 stand for
#      the world map; request 12 is another game, which the state of the first group of tiles names.
# Entry: last_game_mode. Exit: game_mode names the program that is due: 3 the world map, 5 the menu, 6 to 11 and 14 the
#      other games, 13 and 16 as UpdateField left it.
.section .text.EnterField, "ax", @progbits
.globl EnterField
EnterField:
    addiu $sp, $sp, -0x48
    sw $ra, 0x44($sp)
    sw $fp, 0x40($sp)
    sw $s7, 0x3C($sp)
    sw $s6, 0x38($sp)
    sw $s5, 0x34($sp)
    sw $s4, 0x30($sp)
    sw $s3, 0x2C($sp)
    sw $s2, 0x28($sp)
    sw $s1, 0x24($sp)
    sw $s0, 0x20($sp)
    lui $a1, %hi(D_800A0000)
    addiu $a1, $a1, %lo(D_800A0000)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x1B($sp)
    swr $v0, 0x18($sp)
    swl $v1, 0x1F($sp)
    swr $v1, 0x1C($sp)
    lui $s4, %hi(D_800E8F7C)
    addiu $s4, $s4, %lo(D_800E8F7C)
    addu $a0, $s4, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    lui $s7, %hi(D_80100818)
    addiu $s7, $s7, %lo(D_80100818)
    addu $a0, $s7, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    addiu $s1, $s4, 0x8
    addu $a0, $s1, $zero
    lui $s0, %hi(draw_settings)
    addiu $s0, $s0, %lo(draw_settings)
    jal SetDrawEnv
     addu $a1, $s0, $zero
    lui $s3, %hi(D_80100820)
    addiu $s3, $s3, %lo(D_80100820)
    addu $a0, $s3, $zero
    jal SetDrawEnv
     addiu $a1, $s0, 0x5C
    lui $s2, 0xFF
    ori $s2, $s2, 0xFFFF
    lui $fp, %hi(scene_areas)
    addiu $fp, $fp, %lo(scene_areas)
    addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    ori $s6, $zero, 0xE0
    lui $s5, 0xFF00
    and $s1, $s1, $s2
    sw $s6, 0x10($sp)
    lw $t2, 0x8($s4)
    lw $t1, 0x0($s4)
    lw $t0, 0x0($s3)
    lw $v1, 0x0($s7)
    and $t2, $t2, $s5
    and $v0, $t1, $s2
    or $t2, $t2, $v0
    and $t1, $t1, $s5
    or $t1, $t1, $s1
    and $t0, $t0, $s5
    and $v0, $v1, $s2
    or $t0, $t0, $v0
    and $v1, $v1, $s5
    and $v0, $s3, $s2
    or $v1, $v1, $v0
    sw $t2, 0x8($s4)
    sw $t1, 0x0($s4)
    sw $t0, 0x0($s3)
    jal SetDefDrawEnv
     sw $v1, 0x0($s7)
    lui $a0, %hi(D_80113F88)
    addiu $a0, $a0, %lo(D_80113F88)
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    lui $s0, %hi(after_layer3_areas)
    addiu $s0, $s0, %lo(after_layer3_areas)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    addiu $a0, $s0, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    lui $s0, %hi(after_layer4_areas)
    addiu $s0, $s0, %lo(after_layer4_areas)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    addiu $a0, $s0, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    addiu $a0, $s4, 0x4
    ori $s1, $zero, 0x1
    lui $at, %hi(D_80113F42)
    sb $s1, %lo(D_80113F42)($at)
    lui $at, %hi(D_80113F9E)
    sb $s1, %lo(D_80113F9E)($at)
    lui $at, %hi(D_8011416A)
    sb $s1, %lo(D_8011416A)($at)
    lui $at, %hi(D_801141C6)
    sb $s1, %lo(D_801141C6)($at)
    lui $at, %hi(D_80114222)
    sb $s1, %lo(D_80114222)($at)
    lui $at, %hi(D_8011427E)
    sb $s1, %lo(D_8011427E)($at)
    lui $at, %hi(D_80113F44)
    sb $zero, %lo(D_80113F44)($at)
    lui $at, %hi(D_80113FA0)
    sb $zero, %lo(D_80113FA0)($at)
    lui $at, %hi(D_8011416C)
    sb $zero, %lo(D_8011416C)($at)
    lui $at, %hi(D_801141C8)
    sb $zero, %lo(D_801141C8)($at)
    lui $at, %hi(D_80114224)
    sb $zero, %lo(D_80114224)($at)
    lui $at, %hi(D_80114280)
    sb $zero, %lo(D_80114280)($at)
    jal ClearOTagR
     ori $a1, $zero, 0x1
    lui $s7, %hi(D_8010081C)
    addiu $s7, $s7, %lo(D_8010081C)
    addu $a0, $s7, $zero
    jal ClearOTagR
     ori $a1, $zero, 0x1
    addiu $s0, $s4, 0x48
    addu $a0, $s0, $zero
    jal SetDrawEnv
     addu $a1, $fp, $zero
    lui $s3, %hi(D_80100860)
    addiu $s3, $s3, %lo(D_80100860)
    lui $a1, %hi(D_80113F88)
    addiu $a1, $a1, %lo(D_80113F88)
    jal SetDrawEnv
     addu $a0, $s3, $zero
    lui $fp, %hi(layer3_areas)
    addiu $fp, $fp, %lo(layer3_areas)
    addu $a0, $fp, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    and $s0, $s0, $s2
    sw $s6, 0x10($sp)
    lw $t2, 0x48($s4)
    lw $t1, 0x4($s4)
    lw $t0, 0x0($s3)
    lw $v1, 0x0($s7)
    and $t2, $t2, $s5
    and $v0, $t1, $s2
    or $t2, $t2, $v0
    and $t1, $t1, $s5
    or $t1, $t1, $s0
    and $t0, $t0, $s5
    and $v0, $v1, $s2
    or $t0, $t0, $v0
    and $v1, $v1, $s5
    and $s2, $s3, $s2
    or $v1, $v1, $s2
    sw $t2, 0x48($s4)
    sw $t1, 0x4($s4)
    sw $t0, 0x0($s3)
    jal SetDefDrawEnv
     sw $v1, 0x0($s7)
    addiu $a0, $fp, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    lui $s0, %hi(layer4_areas)
    addiu $s0, $s0, %lo(layer4_areas)
    addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    lui $at, %hi(D_80113FFC)
    sb $zero, %lo(D_80113FFC)($at)
    lui $at, %hi(D_80114058)
    sb $zero, %lo(D_80114058)($at)
    lui $at, %hi(D_80113FFA)
    sb $s1, %lo(D_80113FFA)($at)
    lui $at, %hi(D_80114056)
    sb $s1, %lo(D_80114056)($at)
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    addiu $a0, $s0, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s6, 0x10($sp)
    lui $at, %hi(D_801140B4)
    sb $zero, %lo(D_801140B4)($at)
    lui $at, %hi(D_80114110)
    sb $zero, %lo(D_80114110)($at)
    lui $at, %hi(D_801140B2)
    sb $s1, %lo(D_801140B2)($at)
    lui $at, %hi(D_8011410E)
    sb $s1, %lo(D_8011410E)($at)
    jal FadeInit
     nop
    lui $v0, %hi(field_fade_mode)
    addiu $v0, $v0, %lo(field_fade_mode)
    addiu $s0, $sp, 0x18
    sh $zero, 0x0($v0)
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x1
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1AE0
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1AE0
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1AE0
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1AE0
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xD
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1AE0
     addu $a0, $s0, $zero
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
.L800A1AE0:
    ori $s2, $zero, 0x1
    ori $s5, $zero, 0x3
    ori $s4, $zero, 0xD
    lui $s3, %hi(field_fade_mode)
    addiu $s3, $s3, %lo(field_fade_mode)
    addiu $s1, $s3, -0x4B
.L800A1AF8:
    jal FieldModelsNothing
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    lui $at, %hi(kept_field)
    sh $zero, %lo(kept_field)($at)
    lui $at, %hi(preloadField)
    sh $zero, %lo(preloadField)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s2, .L800A1B44
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s5, .L800A1B7C
     nop
.L800A1B44:
    lhu $v0, 0x0($s3)
    nop
    bne $v0, $zero, .L800A1B7C
     nop
    jal ScreenCopyToOther
     nop
    sh $s5, 0x0($s3)
    lui $at, %hi(loading_fade)
    sb $s5, %lo(loading_fade)($at)
    sh $zero, 0x2($s3)
    lui $at, %hi(screen_blank_passed)
    sh $zero, %lo(screen_blank_passed)($at)
    lui $at, %hi(blank_picture)
    sh $s2, %lo(blank_picture)($at)
.L800A1B7C:
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1C28
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s4, .L800A1C28
     lui $t0, 0x8011
    ori $t0, $t0, 0x4FE4
    lui $a3, 0x8011
    ori $a3, $a3, 0x4FE8
    lui $a2, 0x8011
    ori $a2, $a2, 0x4FEC
    lui $a1, 0x8011
    ori $a1, $a1, 0x4FF0
    lui $a0, 0x8011
    ori $a0, $a0, 0x4FF4
    lui $v1, 0x8011
    ori $v1, $v1, 0x4FF8
    lui $v0, 0x8011
    ori $v0, $v0, 0x4FFC
    lui $at, %hi(script_section)
    sw $t0, %lo(script_section)($at)
    lui $at, %hi(walkmeshSection)
    sw $a3, %lo(walkmeshSection)($at)
    lui $at, %hi(tile_section)
    sw $a2, %lo(tile_section)($at)
    lui $at, %hi(fieldCameraSection)
    sw $a1, %lo(fieldCameraSection)($at)
    lui $at, %hi(trigger_section)
    sw $a0, %lo(trigger_section)($at)
    lui $at, %hi(encounter_section)
    sw $v1, %lo(encounter_section)($at)
    lui $at, %hi(model_section)
    sw $v0, %lo(model_section)($at)
    jal FieldFilesRead
     nop
.L800A1C28:
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A1C78
     nop
    lui $v0, %hi(randomBattlePending)
    lbu $v0, %lo(randomBattlePending)($v0)
    lui $at, %hi(closeWindowsPending)
    sb $s2, %lo(closeWindowsPending)($at)
    bne $v0, $s2, .L800A1C78
     nop
    lui $at, %hi(randomBattlePending)
    sb $zero, %lo(randomBattlePending)($at)
    lui $at, %hi(encounterStepCount)
    sb $zero, %lo(encounterStepCount)($at)
    lui $at, %hi(encounter_danger)
    sh $zero, %lo(encounter_danger)($at)
    sb $zero, 0x0($s1)
.L800A1C78:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L800A1C78
     nop
.L800A1C8C:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A1C8C
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s4, .L800A1CD4
     ori $v0, $zero, 0x10
    sh $s2, 0x0($s3)
    sh $v0, 0x4($s3)
    ori $v0, $zero, 0x100
    sh $v0, 0x2($s3)
    sh $zero, 0x6($s3)
    sh $zero, 0x8($s3)
    sh $zero, 0xA($s3)
.L800A1CD4:
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    beq $v0, $zero, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s2, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s5, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x6
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x8
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x7
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x9
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xB
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1DC8
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xA
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A1EE8
     ori $v0, $zero, 0x2
.L800A1DC8:
    lui $a0, %hi(D_8009AC9A)
    addiu $a0, $a0, %lo(D_8009AC9A)
    lui $v1, %hi(field_lines)
    lw $v1, %lo(field_lines)($v1)
    ori $v0, $zero, 0xFFF
    sh $zero, 0x0($a0)
    lui $at, %hi(D_8009AC9C)
    sh $zero, %lo(D_8009AC9C)($at)
    lui $at, %hi(D_8009AC9E)
    sh $zero, %lo(D_8009AC9E)($at)
    lui $at, %hi(D_8009ACA0)
    sh $zero, %lo(D_8009ACA0)($at)
    lui $at, %hi(D_8009ACA2)
    sh $s2, %lo(D_8009ACA2)($at)
    lui $at, %hi(D_8009ACA4)
    sh $v0, %lo(D_8009ACA4)($at)
    lhu $v0, 0xA($v1)
    lui $v1, %hi(script_section)
    lw $v1, %lo(script_section)($v1)
    lui $at, %hi(scriptScrolls)
    sh $zero, %lo(scriptScrolls)($at)
    lui $at, %hi(fieldScrollX)
    sh $zero, %lo(fieldScrollX)($at)
    lui $at, %hi(fieldScrollY)
    sh $zero, %lo(fieldScrollY)($at)
    lui $at, %hi(D_8009AC0A)
    sh $v0, %lo(D_8009AC0A)($at)
    lw $a2, 0x0($v1)
    lui $a1, %hi(field_models)
    addiu $a1, $a1, %lo(field_models)
    jal InitFieldEvents
     addiu $a0, $a0, -0xA6
    lui $v0, %hi(D_8009AC1E)
    lhu $v0, %lo(D_8009AC1E)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $v1, $v0, 5
    addu $v1, $v1, $v0
    lui $v0, %hi(D_8009AC18)
    lhu $v0, %lo(D_8009AC18)($v0)
    sll $v1, $v1, 2
    lui $at, %hi(D_80074EDC)
    addiu $at, $at, %lo(D_80074EDC)
    addu $at, $at, $v1
    sb $v0, 0x0($at)
    lui $v0, %hi(rainSetting)
    lbu $v0, %lo(rainSetting)($v0)
    nop
    andi $v0, $v0, 0x80
    bne $v0, $zero, .L800A1EA8
     addiu $a0, $zero, -0x1
    lui $at, %hi(rain_level)
    sb $zero, %lo(rain_level)($at)
    j .L800A1EB4
     nop
.L800A1EA8:
    ori $v0, $zero, 0xFF
    lui $at, %hi(rain_level)
    sb $v0, %lo(rain_level)($at)
.L800A1EB4:
    ori $v1, $zero, 0xF
    lui $v0, %hi(D_8009A057)
    addiu $v0, $v0, %lo(D_8009A057)
.L800A1EC0:
    sb $a0, 0x0($v0)
    addiu $v1, $v1, -0x1
    bgez $v1, .L800A1EC0
     addiu $v0, $v0, -0x1
    lui $a0, %hi(field_lines)
    lw $a0, %lo(field_lines)($a0)
    jal ResetBackgroundTriggers
     addiu $a0, $a0, 0x158
    j .L800A1EF4
     nop
.L800A1EE8:
    lui $v1, %hi(D_8009AC1A)
    addiu $v1, $v1, %lo(D_8009AC1A)
    sh $v0, 0x0($v1)
.L800A1EF4:
    jal RemoveUnusedModels
     nop
    lui $a0, %hi(watch_lines)
    addiu $a0, $a0, %lo(watch_lines)
    jal ClearFieldLineFacing
     nop
    lui $a0, %hi(D_800E8DF0)
    addiu $a0, $a0, %lo(D_800E8DF0)
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
    jal ArrowSpritesInit
     addiu $a1, $a0, 0x180
    lui $a0, %hi(D_8010068C)
    addiu $a0, $a0, %lo(D_8010068C)
    lui $a1, %hi(D_8010080C)
    addiu $a1, $a1, %lo(D_8010080C)
    jal ArrowSpritesInit
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A1F80
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s4, .L800A1F80
     addu $a0, $zero, $zero
    lui $a1, 0x8012
    jal FieldPicturesSend
     ori $a1, $a1, 0x8000
.L800A1F80:
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A1FDC
     ori $v0, $zero, 0xF5
    lui $s0, %hi(sound_command)
    addiu $s0, $s0, %lo(sound_command)
    jal RunSoundCommand
     sh $v0, 0x0($s0)
    ori $v0, $zero, 0x18
    sh $v0, 0x0($s0)
    lui $v0, %hi(D_8009AC3C)
    addiu $v0, $v0, %lo(D_8009AC3C)
    lw $v1, 0x0($v0)
    ori $v0, $zero, 0x4
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L800A1FDC:
    jal UpdateField
     nop
.L800A1FE4:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L800A1FE4
     nop
    jal VSync
     ori $a0, $zero, 0x1
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    lui $v1, %hi(D_8007EB79)
    addiu $v1, $v1, %lo(D_8007EB79)
    sb $zero, 0x0($v1)
    addiu $v1, $v1, -0x11
    lui $at, %hi(D_8007EB8D)
    sb $zero, %lo(D_8007EB8D)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    jal PutDispEnv
     addu $a0, $a0, $v1
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 1
    addu $a0, $a0, $v0
    sll $a0, $a0, 3
    subu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(draw_settings)
    addiu $v0, $v0, %lo(draw_settings)
    jal PutDrawEnv
     addu $a0, $a0, $v0
    lui $at, %hi(last_game_mode)
    sh $s2, %lo(last_game_mode)($at)
    lbu $v0, 0x0($s1)
    ori $v1, $zero, 0xA
    andi $v0, $v0, 0xFF
    beq $v0, $v1, .L800A22D8
     nop
    lbu $v0, 0x0($s1)
    ori $v1, $zero, 0x1A
    andi $v0, $v0, 0xFF
    beq $v0, $v1, .L800A22D8
     nop
    lbu $v0, 0x0($s1)
    ori $v1, $zero, 0x5
    andi $v0, $v0, 0xFF
    beq $v0, $v1, .L800A22D8
     nop
    lbu $v0, 0x0($s1)
    nop
    bne $v0, $s2, .L800A2140
     nop
    lui $v0, %hi(field_number)
    lhu $v0, %lo(field_number)($v0)
    lui $v1, %hi(kept_field)
    lh $v1, %lo(kept_field)($v1)
    sh $v0, 0x63($s1)
    lhu $v0, 0x1($s1)
    nop
    lui $at, %hi(field_number)
    sh $v0, %lo(field_number)($at)
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800A2100
     nop
    jal NextFieldDrop
     nop
.L800A2100:
    lui $v0, %hi(field_number)
    lhu $v0, %lo(field_number)($v0)
    nop
    addiu $v0, $v0, -0x1
    sltiu $v0, $v0, 0x40
    beq $v0, $zero, .L800A2140
     nop
    lui $at, %hi(game_mode)
    sh $s5, %lo(game_mode)($at)
    jal ScreenCopyToOther
     nop
    sh $s5, 0x4B($s1)
    lui $at, %hi(loading_fade)
    sb $s5, %lo(loading_fade)($at)
    j .L800A2284
     nop
.L800A2140:
    lbu $v0, 0x0($s1)
    ori $v1, $zero, 0xC
    andi $v0, $v0, 0xFF
    bne $v0, $v1, .L800A2230
     nop
    lui $v0, %hi(field_number)
    lhu $v0, %lo(field_number)($v0)
    nop
    sh $v0, 0x63($s1)
    lhu $v0, 0x1($s1)
    lbu $v1, 0xF1($s1)
    nop
    andi $v1, $v1, 0xFF
    lui $at, %hi(field_number)
    sh $v0, %lo(field_number)($at)
    sltiu $v0, $v1, 0x7
    beq $v0, $zero, .L800A22D8
     sll $v0, $v1, 2
    lui $at, %hi(D_800A0008)
    addiu $at, $at, %lo(D_800A0008)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800A21A4:
    ori $v0, $zero, 0x6
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A21B8:
    ori $v0, $zero, 0x7
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A21CC:
    ori $v0, $zero, 0x8
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A21E0:
    ori $v0, $zero, 0x9
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A21F4:
    ori $v0, $zero, 0xA
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A2208:
    ori $v0, $zero, 0xB
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A221C:
    ori $v0, $zero, 0xE
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L800A22D8
     nop
.L800A2230:
    lbu $v0, 0x0($s1)
    ori $v1, $zero, 0x2
    andi $v0, $v0, 0xFF
    beq $v0, $v1, .L800A22D8
     nop
    lbu $v0, 0x0($s1)
    nop
    beq $v0, $s4, .L800A22D8
     nop
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A22A0
     nop
    jal ScreenCopyToOther
     nop
    sh $s4, 0x4B($s1)
    lui $at, %hi(loading_fade)
    sb $s4, %lo(loading_fade)($at)
.L800A2284:
    sh $zero, 0x4D($s1)
    lui $at, %hi(screen_blank_passed)
    sh $zero, %lo(screen_blank_passed)($at)
    lui $at, %hi(blank_picture)
    sh $s2, %lo(blank_picture)($at)
    j .L800A22D8
     nop
.L800A22A0:
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $s4, .L800A22D8
     nop
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    ori $v1, $zero, 0x10
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800A1AF8
     nop
.L800A22D8:
    jal VSync
     addu $a0, $zero, $zero
    lw $ra, 0x44($sp)
    lw $fp, 0x40($sp)
    lw $s7, 0x3C($sp)
    lw $s6, 0x38($sp)
    lw $s5, 0x34($sp)
    lw $s4, 0x30($sp)
    lw $s3, 0x2C($sp)
    lw $s2, 0x28($sp)
    lw $s1, 0x24($sp)
    lw $s0, 0x20($sp)
    addiu $sp, $sp, 0x48
    jr $ra
     nop

# @table field 800A0008 D_800A0008
.section .rodata.D_800A0008, "a", @progbits
.globl D_800A0008
D_800A0008:
    .word .L800A21A4
    .word .L800A21B8
    .word .L800A21CC
    .word .L800A21E0
    .word .L800A21F4
    .word .L800A2208
    .word .L800A221C
