# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine main 8001117C SoundPlayMenu
# WHAT IT DOES: Plays a sound effect of the menu's kind.
# HOW: Sends the sound driver command 241 and then command 32, with 64 for the middle and the sound.
# Entry: the sound. Exit: sound_command holds the last command.
.section .text.SoundPlayMenu, "ax", @progbits
.globl SoundPlayMenu
SoundPlayMenu:
    addiu $sp, $sp, -0x20
    sw $s0, 0x10($sp)
    addu $s0, $a0, $zero
    sw $s1, 0x14($sp)
    lui $s1, %hi(sound_command)
    addiu $s1, $s1, %lo(sound_command)
    ori $v0, $zero, 0xF1
    sw $ra, 0x18($sp)
    jal RunSoundCommand
     sh $v0, 0x0($s1)
    ori $v0, $zero, 0x20
    sh $v0, 0x0($s1)
    ori $v0, $zero, 0x40
    andi $s0, $s0, 0xFFFF
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $s0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x18($sp)
    lw $s1, 0x14($sp)
    lw $s0, 0x10($sp)
    addiu $sp, $sp, 0x20
    jr $ra
     nop

# @routine main 800111E4 PrepareBattleStart
# WHAT IT DOES: Goes from the field or the world map into a battle, and comes back when it is over.
# HOW: Sends the sound driver command 244, plays sound 43 unless a setting of the saved game forbids
#      it, hands over which battle it is and its flags, and runs the battle.
# Entry: GameRequest.value and battleFlags, battle_request_flags. Exit: the battle's result in battleRequest.flags.
.section .text.PrepareBattleStart, "ax", @progbits
.globl PrepareBattleStart
PrepareBattleStart:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xF4
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    lui $v0, %hi(saved_battle_sound_flags)
    lbu $v0, %lo(saved_battle_sound_flags)($v0)
    nop
    andi $v0, $v0, 0x30
    bne $v0, $zero, .L80011220
     nop
    jal SoundPlayMenu
     ori $a0, $zero, 0x2B
.L80011220:
    lui $v1, %hi(D_8009A282)
    lhu $v1, %lo(D_8009A282)($v1)
    lui $v0, %hi(battle_request_flags)
    lbu $v0, %lo(battle_request_flags)($v0)
    lui $a0, %hi(D_8009A246)
    lhu $a0, %lo(D_8009A246)($a0)
    or $v0, $v0, $v1
    lui $at, %hi(battleRequest)
    sh $a0, %lo(battleRequest)($at)
    lui $at, %hi(battleExitFlags)
    sh $v1, %lo(battleExitFlags)($at)
    lui $at, %hi(battleExitFlags)
    sh $v0, %lo(battleExitFlags)($at)
    jal BattleRun
     nop
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80011274 SoundLoadAgain
# WHAT IT DOES: Loads the sound driver's effects again.
# HOW: Reads two files, waiting for each, and gives both to the driver.
# Entry: nothing. Exit: nothing.
.section .text.SoundLoadAgain, "ax", @progbits
.globl SoundLoadAgain
SoundLoadAgain:
    addiu $sp, $sp, -0x18
    lui $a2, 0x800E
    lui $a0, %hi(D_80048B54)
    lw $a0, %lo(D_80048B54)($a0)
    lui $a1, %hi(D_80048B58)
    lw $a1, %lo(D_80048B58)($a1)
    sw $ra, 0x10($sp)
    jal DiscRead
     addu $a3, $zero, $zero
.L80011298:
    jal DiscStep
     nop
    bne $v0, $zero, .L80011298
     lui $a2, 0x800A
    lui $a0, %hi(D_80048B4C)
    lw $a0, %lo(D_80048B4C)($a0)
    lui $a1, %hi(D_80048B50)
    lw $a1, %lo(D_80048B50)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800112C0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800112C0
     lui $a0, 0x800A
    jal InstrumentsLoadMore
     lui $a1, 0x800E
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800112E8 WorldMapRun
# WHAT IT DOES: Loads the world map's program and runs it.
# HOW: After a battle the program was read during the battle already. The program gets where the
#      party stands and says why it ended. When the field that was left is entered again its data
#      is still in memory, and the program is told so.
# Entry: the mode before in last_game_mode. Exit: world_map_state says why it ended, field_number is the map.
.section .text.WorldMapRun, "ax", @progbits
.globl WorldMapRun
WorldMapRun:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L80011320
     sw $ra, 0x10($sp)
.L80011308:
    jal DiscStep
     nop
    bne $v0, $zero, .L80011308
     lui $a0, 0x801C
    j .L80011358
     nop
.L80011320:
    jal DiscStep
     nop
    bne $v0, $zero, .L80011320
     lui $a2, 0x8018
    lui $a0, %hi(D_80048B64)
    lw $a0, %lo(D_80048B64)($a0)
    lui $a1, %hi(D_80048B68)
    lw $a1, %lo(D_80048B68)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80011348:
    jal DiscStep
     nop
    bne $v0, $zero, .L80011348
     lui $a0, 0x8018
.L80011358:
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    lui $v0, %hi(world_map_state)
    lw $v0, %lo(world_map_state)($v0)
    ori $v1, $zero, 0x2
    beq $v0, $v1, .L800113BC
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L800113A0
     ori $v0, $zero, 0x1
    lui $at, %hi(world_map_state)
    sw $v0, %lo(world_map_state)($at)
    j .L800113A8
     nop
.L800113A0:
    lui $at, %hi(world_map_state)
    sw $zero, %lo(world_map_state)($at)
.L800113A8:
    lui $v0, %hi(field_number)
    lh $v0, %lo(field_number)($v0)
    nop
    lui $at, %hi(world_place_number)
    sw $v0, %lo(world_place_number)($at)
.L800113BC:
    lui $v1, %hi(field_number)
    lh $v1, %lo(field_number)($v1)
    lui $v0, %hi(kept_field)
    lh $v0, %lo(kept_field)($v0)
    nop
    bne $v1, $v0, .L800113E0
     nop
    bne $v1, $zero, .L80011410
     nop
.L800113E0:
    lui $a0, %hi(world_map_state)
    addiu $a0, $a0, %lo(world_map_state)
    lui $a1, %hi(world_place_number)
    addiu $a1, $a1, %lo(world_place_number)
    lui $a2, %hi(world_battle_request)
    addiu $a2, $a2, %lo(world_battle_request)
    jal func_800A460C
     addu $a3, $zero, $zero
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    j .L80011448
     nop
.L80011410:
    lui $a0, %hi(world_map_state)
    addiu $a0, $a0, %lo(world_map_state)
    lui $a1, %hi(world_place_number)
    addiu $a1, $a1, %lo(world_place_number)
    lui $a2, %hi(world_battle_request)
    addiu $a2, $a2, %lo(world_battle_request)
    jal func_800A460C
     lui $a3, 0x801B
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    lui $at, %hi(kept_field)
    sh $zero, %lo(kept_field)($at)
    lui $at, %hi(preloadState)
    sh $zero, %lo(preloadState)($at)
.L80011448:
    lui $v0, %hi(D_8009A246)
    lhu $v0, %lo(D_8009A246)($v0)
    nop
    lui $at, %hi(field_number)
    sh $v0, %lo(field_number)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001146C LoadingFadeDraw
# WHAT IT DOES: Goes on fading the screen while the next program is loaded.
# HOW: Changes over the two pictures, works out the next step of the fade and draws it.
# Entry: loading_fade says whether there is a fade. Exit: screen_buffer is the other picture.
.section .text.LoadingFadeDraw, "ax", @progbits
.globl LoadingFadeDraw
LoadingFadeDraw:
    lui $v0, %hi(loading_fade)
    lbu $v0, %lo(loading_fade)($v0)
    addiu $sp, $sp, -0x18
    beq $v0, $zero, .L8001154C
     sw $ra, 0x10($sp)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    andi $v0, $v0, 0x1
    lui $at, %hi(screen_buffer)
    sh $v0, %lo(screen_buffer)($at)
    jal LoadingFadeStep
     nop
    lui $v0, %hi(screen_buffer)
    lhu $v0, %lo(screen_buffer)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    sll $a0, $v0, 2
    addu $a0, $a0, $v0
    sll $a0, $a0, 2
    lui $v0, %hi(display_settings)
    addiu $v0, $v0, %lo(display_settings)
    jal PutDispEnv
     addu $a0, $a0, $v0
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
    lui $a0, %hi(screen_buffer)
    lhu $a0, %lo(screen_buffer)($a0)
    lui $v0, %hi(fade_lists)
    addiu $v0, $v0, %lo(fade_lists)
    sll $a0, $a0, 16
    sra $a0, $a0, 14
    jal DrawOTag
     addu $a0, $a0, $v0
.L8001154C:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 8001155C ScreenBlankRun
# WHAT IT DOES: Runs at every blank of the screen: draws what must go on while the disc is read, and
#      moves the clocks.
# HOW: blank_picture says what is to be drawn. A blank is 1092 of 65536 parts of a second. The game's
#      clock goes up. The countdown goes down to 0, or up when a flag says so. Both stand still while
#      one of two bytes is set.
# Entry: nothing. Exit: the clocks in the saved game, screen_blank_passed is 1.
.section .text.ScreenBlankRun, "ax", @progbits
.globl ScreenBlankRun
ScreenBlankRun:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    addiu $sp, $sp, -0x18
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x5
    beq $v0, $zero, .L800115D4
     sw $ra, 0x10($sp)
    sll $v0, $v1, 2
    lui $at, %hi(D_80010000)
    addiu $at, $at, %lo(D_80010000)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L8001159C:
    jal LoadingFadeDraw
     nop
    j .L800115D4
     nop
.L800115AC:
    jal func_800D8D70
     nop
    j .L800115D4
     nop
.L800115BC:
    jal SwirlDraw
     nop
    j .L800115D4
     nop
.L800115CC:
    jal RunBattleResults
     nop
.L800115D4:
    lui $v0, %hi(battle_paused)
    lbu $v0, %lo(battle_paused)($v0)
    nop
    bne $v0, $zero, .L80011704
     ori $v0, $zero, 0x1
    lui $v0, %hi(isBattlePaused)
    lbu $v0, %lo(isBattlePaused)($v0)
    nop
    bne $v0, $zero, .L80011704
     ori $v0, $zero, 0x1
    lui $v1, %hi(game_time_fraction)
    addiu $v1, $v1, %lo(game_time_fraction)
    lw $v0, 0x0($v1)
    nop
    addiu $v0, $v0, 0x444
    sw $v0, 0x0($v1)
    lw $v0, 0x0($v1)
    nop
    srl $v0, $v0, 16
    beq $v0, $zero, .L8001165C
     nop
    lui $v0, %hi(play_seconds)
    lw $v0, %lo(play_seconds)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(play_seconds)
    sw $v0, %lo(play_seconds)($at)
    lui $v0, %hi(play_seconds)
    lw $v0, %lo(play_seconds)($v0)
    nop
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFFFF
    sw $v0, 0x0($v1)
.L8001165C:
    lui $v0, %hi(D_8009C8C0)
    lw $v0, %lo(D_8009C8C0)($v0)
    nop
    addiu $v0, $v0, 0x444
    lui $at, %hi(D_8009C8C0)
    sw $v0, %lo(D_8009C8C0)($at)
    lui $v0, %hi(D_8009C8C0)
    lw $v0, %lo(D_8009C8C0)($v0)
    nop
    srl $v0, $v0, 16
    beq $v0, $zero, .L80011704
     ori $v0, $zero, 0x1
    lui $v0, %hi(D_8009C937)
    lbu $v0, %lo(D_8009C937)($v0)
    nop
    andi $v0, $v0, 0x2
    bne $v0, $zero, .L800116C8
     nop
    lui $v0, %hi(countdownTime)
    lw $v0, %lo(countdownTime)($v0)
    nop
    beq $v0, $zero, .L800116E8
     nop
    lui $v0, %hi(countdownTime)
    lw $v0, %lo(countdownTime)($v0)
    j .L800116D8
     addiu $v0, $v0, -0x1
.L800116C8:
    lui $v0, %hi(countdownTime)
    lw $v0, %lo(countdownTime)($v0)
    nop
    addiu $v0, $v0, 0x1
.L800116D8:
    lui $at, %hi(countdownTime)
    sw $v0, %lo(countdownTime)($at)
    lui $v0, %hi(countdownTime)
    lw $v0, %lo(countdownTime)($v0)
.L800116E8:
    lui $v1, %hi(D_8009C8C0)
    addiu $v1, $v1, %lo(D_8009C8C0)
    lw $v0, 0x0($v1)
    nop
    andi $v0, $v0, 0xFFFF
    sw $v0, 0x0($v1)
    ori $v0, $zero, 0x1
.L80011704:
    lui $at, %hi(screen_blank_passed)
    sh $v0, %lo(screen_blank_passed)($at)
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @table main 80010000 D_80010000
.section .rodata.D_80010000, "a", @progbits
.globl D_80010000
D_80010000:
    .word .L800115D4
    .word .L8001159C
    .word .L800115AC
    .word .L800115BC
    .word .L800115CC

# @routine main 8001171C LibrariesStart
# WHAT IT DOES: Starts the libraries for the screen, the geometry, the sound and the buttons.
# HOW: Calls each one's start and sets the routine that runs at every blank of the screen.
# Entry: nothing. Exit: nothing.
.section .text.LibrariesStart, "ax", @progbits
.globl LibrariesStart
LibrariesStart:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal StopCallback
     nop
    jal ResetCallback
     nop
    jal ResetGraph
     addu $a0, $zero, $zero
    jal SpuInit
     nop
    lui $a0, %hi(ScreenBlankRun)
    addiu $a0, $a0, %lo(ScreenBlankRun)
    lui $at, %hi(blank_picture)
    sh $zero, %lo(blank_picture)($at)
    jal VSyncCallback
     nop
    jal SetGraphDebug
     addu $a0, $zero, $zero
    jal SetDispMask
     addu $a0, $zero, $zero
    jal InitGeom
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80011784 ScreenBuffersInit
# WHAT IT DOES: Sets up the two pictures that are drawn and shown in turn.
# HOW: Each is 320 wide. One is shown while the other is drawn. Both are drawn with dither and are not
#      cleared.
# Entry: nothing. Exit: display_settings and draw_settings; the first of each is in use.
.section .text.ScreenBuffersInit, "ax", @progbits
.globl ScreenBuffersInit
ScreenBuffersInit:
    addiu $sp, $sp, -0x28
    sw $s2, 0x20($sp)
    lui $s2, %hi(display_settings)
    addiu $s2, $s2, %lo(display_settings)
    addu $a0, $s2, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xE8
    ori $a3, $zero, 0x140
    sw $s0, 0x18($sp)
    ori $s0, $zero, 0xF0
    sw $ra, 0x24($sp)
    sw $s1, 0x1C($sp)
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s2, 0x14
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    ori $a3, $zero, 0x140
    jal SetDefDispEnv
     sw $s0, 0x10($sp)
    lui $s1, %hi(draw_settings)
    addiu $s1, $s1, %lo(draw_settings)
    addu $a0, $s1, $zero
    addu $a1, $zero, $zero
    ori $a2, $zero, 0x8
    ori $a3, $zero, 0x140
    ori $s0, $zero, 0xE0
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    addiu $a0, $s1, 0x5C
    addu $a1, $zero, $zero
    ori $a2, $zero, 0xF0
    ori $a3, $zero, 0x140
    jal SetDefDrawEnv
     sw $s0, 0x10($sp)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8007E126)
    sb $v0, %lo(D_8007E126)($at)
    lui $at, %hi(D_8007E182)
    sb $v0, %lo(D_8007E182)($at)
    lui $at, %hi(D_8007E128)
    sb $zero, %lo(D_8007E128)($at)
    lui $at, %hi(D_8007E184)
    sb $zero, %lo(D_8007E184)($at)
    jal PutDispEnv
     addu $a0, $s2, $zero
    jal PutDrawEnv
     addu $a0, $s1, $zero
    lw $ra, 0x24($sp)
    lw $s2, 0x20($sp)
    lw $s1, 0x1C($sp)
    lw $s0, 0x18($sp)
    addiu $sp, $sp, 0x28
    jr $ra
     nop

# @routine main 80011860 FieldRun
# WHAT IT DOES: Loads the field's program and runs it.
# HOW: After a menu it is still in memory. After a battle it was read during the battle already.
# Entry: the mode before in last_game_mode. Exit: nothing, when the field is left.
.section .text.FieldRun, "ax", @progbits
.globl FieldRun
FieldRun:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x5
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L80011900
     sw $ra, 0x10($sp)
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0xD
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L80011900
     nop
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    ori $v1, $zero, 0x2
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    beq $v0, $v1, .L800118E8
     lui $a2, 0x8018
    lui $a0, %hi(D_80048B5C)
    lw $a0, %lo(D_80048B5C)($a0)
    lui $a1, %hi(D_80048B60)
    lw $a1, %lo(D_80048B60)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800118D0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800118D0
     lui $a0, 0x8018
    j .L800118F8
     nop
.L800118E8:
    jal DiscStep
     nop
    bne $v0, $zero, .L800118E8
     lui $a0, 0x801C
.L800118F8:
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
.L80011900:
    jal func_800C90C4
     nop
    jal func_800A0A20
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 80011920 KeptFieldForget
# WHAT IT DOES: Forgets the field whose data was kept in memory.
# HOW: Sets its two numbers to 0.
# Entry: nothing. Exit: preloadState and kept_field are 0.
.section .text.KeptFieldForget, "ax", @progbits
.globl KeptFieldForget
KeptFieldForget:
    lui $at, %hi(preloadState)
    sh $zero, %lo(preloadState)($at)
    lui $at, %hi(kept_field)
    sh $zero, %lo(kept_field)($at)
    jr $ra
     nop

# @routine main 80011938 SoundLoadAtStart
# WHAT IT DOES: Loads the sound driver's instruments and effects when the game starts.
# HOW: Reads three files, waiting for each, and gives them to the driver.
# Entry: nothing. Exit: nothing.
.section .text.SoundLoadAtStart, "ax", @progbits
.globl SoundLoadAtStart
SoundLoadAtStart:
    addiu $sp, $sp, -0x18
    lui $a2, 0x800F
    lui $a0, %hi(program_files)
    lw $a0, %lo(program_files)($a0)
    lui $a1, %hi(D_80048B38)
    lw $a1, %lo(D_80048B38)($a1)
    sw $ra, 0x10($sp)
    jal DiscRead
     addu $a3, $zero, $zero
.L8001195C:
    jal DiscStep
     nop
    bne $v0, $zero, .L8001195C
     lui $a2, 0x801B
    lui $a0, %hi(D_80048B3C)
    lw $a0, %lo(D_80048B3C)($a0)
    lui $a1, %hi(D_80048B40)
    lw $a1, %lo(D_80048B40)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80011984:
    jal DiscStep
     nop
    bne $v0, $zero, .L80011984
     lui $a2, 0x801B
    ori $a2, $a2, 0xC800
    lui $a0, %hi(D_80048B44)
    lw $a0, %lo(D_80048B44)($a0)
    lui $a1, %hi(D_80048B48)
    lw $a1, %lo(D_80048B48)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800119B0:
    jal DiscStep
     nop
    bne $v0, $zero, .L800119B0
     lui $a0, 0x800F
    lui $a1, 0x801B
    jal SoundDriverStart
     ori $a1, $a1, 0xC800
    jal EffectScriptsLoad
     lui $a0, 0x801B
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine main 800119E4 SavePlaceWrite
# WHAT IT DOES: Writes into the saved game where the party stands.
# HOW: On the world map or in a field, the map's number, the place, the way the leader looks, and how
#      far the count of steps to the next battle is.
# Entry: nothing. Exit: the saved game.
.section .text.SavePlaceWrite, "ax", @progbits
.globl SavePlaceWrite
SavePlaceWrite:
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    ori $v1, $zero, 0x3
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $v1, .L80011A14
     ori $v1, $zero, 0x2
    lui $v0, %hi(D_8009C8C4)
    addiu $v0, $v0, %lo(D_8009C8C4)
    sw $v1, 0x0($v0)
    j .L80011A24
     ori $v0, $zero, 0x3
.L80011A14:
    lui $v0, %hi(D_8009C8C4)
    addiu $v0, $v0, %lo(D_8009C8C4)
    sw $zero, 0x0($v0)
    ori $v0, $zero, 0x1
.L80011A24:
    lui $at, %hi(D_8009C8C8)
    sh $v0, %lo(D_8009C8C8)($at)
    lui $v1, %hi(field_number)
    lhu $v1, %lo(field_number)($v1)
    lui $a0, %hi(player_model)
    lh $a0, %lo(player_model)($a0)
    lui $v0, %hi(D_8009C8CA)
    addiu $v0, $v0, %lo(D_8009C8CA)
    sh $v1, 0x0($v0)
    sll $v1, $a0, 5
    addu $v1, $v1, $a0
    sll $v1, $v1, 2
    lui $at, %hi(D_80074D18)
    addiu $at, $at, %lo(D_80074D18)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    nop
    sra $v0, $v0, 12
    lui $at, %hi(D_8009C8CE)
    sh $v0, %lo(D_8009C8CE)($at)
    lui $at, %hi(D_80074D1C)
    addiu $at, $at, %lo(D_80074D1C)
    addu $at, $at, $v1
    lw $v0, 0x0($at)
    lui $a0, %hi(encounter_shift)
    lbu $a0, %lo(encounter_shift)($a0)
    sra $v0, $v0, 12
    lui $at, %hi(D_8009C8D0)
    sh $v0, %lo(D_8009C8D0)($at)
    lui $at, %hi(D_80074D7E)
    addiu $at, $at, %lo(D_80074D7E)
    addu $at, $at, $v1
    lhu $v0, 0x0($at)
    nop
    lui $at, %hi(D_8009C8D2)
    sh $v0, %lo(D_8009C8D2)($at)
    lui $at, %hi(D_80074D42)
    addiu $at, $at, %lo(D_80074D42)
    addu $at, $at, $v1
    lbu $v0, 0x0($at)
    lui $v1, %hi(encounter_place)
    lbu $v1, %lo(encounter_place)($v1)
    lui $at, %hi(D_8009C8D4)
    sb $v0, %lo(D_8009C8D4)($at)
    lui $at, %hi(D_8009C8D5)
    sb $v1, %lo(D_8009C8D5)($at)
    lui $at, %hi(D_8009C8D6)
    sb $a0, %lo(D_8009C8D6)($at)
    jr $ra
     nop

# @routine main 80011AEC SavePlaceRead
# WHAT IT DOES: Puts the party where the saved game says.
# HOW: The reverse of the routine before it. A mode of 0 becomes the field.
# Entry: the saved game. Exit: world_map_state, game_mode, field_number and the field's request.
.section .text.SavePlaceRead, "ax", @progbits
.globl SavePlaceRead
SavePlaceRead:
    lui $v0, %hi(D_8009C8C4)
    addiu $v0, $v0, %lo(D_8009C8C4)
    lw $v1, 0x0($v0)
    lui $v0, %hi(D_8009C8C8)
    lhu $v0, %lo(D_8009C8C8)($v0)
    nop
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    lui $at, %hi(world_map_state)
    sw $v1, %lo(world_map_state)($at)
    bne $v0, $zero, .L80011B2C
     ori $v0, $zero, 0x1
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
.L80011B2C:
    lui $v0, %hi(D_8009C8CA)
    lhu $v0, %lo(D_8009C8CA)($v0)
    lui $v1, %hi(D_8009C8CA)
    lhu $v1, %lo(D_8009C8CA)($v1)
    lui $a0, %hi(D_8009C8CE)
    lhu $a0, %lo(D_8009C8CE)($a0)
    lui $a1, %hi(D_8009C8D0)
    lhu $a1, %lo(D_8009C8D0)($a1)
    lui $a2, %hi(D_8009C8D2)
    lhu $a2, %lo(D_8009C8D2)($a2)
    lui $a3, %hi(D_8009C8D4)
    lbu $a3, %lo(D_8009C8D4)($a3)
    lui $t0, %hi(D_8009C8D5)
    lbu $t0, %lo(D_8009C8D5)($t0)
    lui $t1, %hi(D_8009C8D6)
    lbu $t1, %lo(D_8009C8D6)($t1)
    lui $at, %hi(field_number)
    sh $v0, %lo(field_number)($at)
    lui $at, %hi(D_8009A2A8)
    sh $v1, %lo(D_8009A2A8)($at)
    lui $at, %hi(D_8009A248)
    sh $a0, %lo(D_8009A248)($at)
    lui $at, %hi(D_8009A24A)
    sh $a1, %lo(D_8009A24A)($at)
    lui $at, %hi(D_8009A266)
    sh $a2, %lo(D_8009A266)($at)
    lui $at, %hi(D_8009A268)
    sh $a3, %lo(D_8009A268)($at)
    lui $at, %hi(encounter_place)
    sb $t0, %lo(encounter_place)($at)
    lui $at, %hi(encounter_shift)
    sb $t1, %lo(encounter_shift)($at)
    jr $ra
     nop

# @routine main 80011BB4 SetNewGamePosition
# WHAT IT DOES: Sets the place a new game starts at.
# HOW: Disc 1, field 116, at the origin.
# Entry: nothing. Exit: the saved game.
.section .text.SetNewGamePosition, "ax", @progbits
.globl SetNewGamePosition
SetNewGamePosition:
    lui $v1, %hi(requiredDisc)
    addiu $v1, $v1, %lo(requiredDisc)
    ori $v0, $zero, 0x1
    sb $v0, 0x0($v1)
    ori $v0, $zero, 0x1
    lui $at, %hi(D_8009C8C4)
    sw $zero, %lo(D_8009C8C4)($at)
    lui $at, %hi(D_8009C8C8)
    sh $v0, %lo(D_8009C8C8)($at)
    ori $v0, $zero, 0x74
    lui $at, %hi(D_8009C8CA)
    sh $v0, %lo(D_8009C8CA)($at)
    lui $at, %hi(D_8009C8CE)
    sh $zero, %lo(D_8009C8CE)($at)
    lui $at, %hi(D_8009C8D0)
    sh $zero, %lo(D_8009C8D0)($at)
    lui $at, %hi(D_8009C8D2)
    sh $zero, %lo(D_8009C8D2)($at)
    lui $at, %hi(D_8009C8D4)
    sb $zero, %lo(D_8009C8D4)($at)
    lui $at, %hi(D_8009C8D5)
    sb $zero, %lo(D_8009C8D5)($at)
    lui $at, %hi(D_8009C8D6)
    sb $zero, %lo(D_8009C8D6)($at)
    jr $ra
     nop

# @routine main 80011C1C RunMainMode
# WHAT IT DOES: The game's main routine. It never ends.
# HOW: Starts the machine and shows the opening pictures. Then, for ever: the title's menu, a new or a
#      saved game, and the game itself. In the game the mode says which program runs next. The
#      program leaves a request, and the request and the mode before say what comes after it. During a
#      battle the program that follows is read from the disc. Request 5 shows the ending, 26 the
#      picture of the lost game, and 10 goes back to the title. The code that would leave the routine is
#      still there in the original, at 80012810, and nothing reaches it. In the Japanese release no
#      publisher's picture is shown when the console is switched on.
# Entry: nothing. Exit: never.
.section .text.RunMainMode, "ax", @progbits
.globl RunMainMode
RunMainMode:
    addiu $sp, $sp, -0x50
    sw $ra, 0x48($sp)
    sw $s7, 0x44($sp)
    sw $s6, 0x40($sp)
    sw $s5, 0x3C($sp)
    sw $s4, 0x38($sp)
    sw $s3, 0x34($sp)
    sw $s2, 0x30($sp)
    sw $s1, 0x2C($sp)
    jal StartNothing
     sw $s0, 0x28($sp)
    lui $a1, %hi(D_80010014)
    addiu $a1, $a1, %lo(D_80010014)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    lb $a0, 0x8($a1)
    swl $v0, 0x13($sp)
    swr $v0, 0x10($sp)
    swl $v1, 0x17($sp)
    swr $v1, 0x14($sp)
    sb $a0, 0x18($sp)
    lui $a1, %hi(D_80010020)
    addiu $a1, $a1, %lo(D_80010020)
    lwl $v0, 0x3($a1)
    lwr $v0, 0x0($a1)
    lwl $v1, 0x7($a1)
    lwr $v1, 0x4($a1)
    swl $v0, 0x23($sp)
    swr $v0, 0x20($sp)
    swl $v1, 0x27($sp)
    swr $v1, 0x24($sp)
    jal SetMem
     ori $a0, $zero, 0x8
    jal LibrariesStart
     ori $s1, $zero, 0x1
    jal DiscStart
     lui $s7, 0x2000
    jal KernelInit
     nop
    lui $s6, %hi(requiredDisc)
    addiu $s6, $s6, %lo(requiredDisc)
    addiu $s2, $s6, -0x2E8
    lui $s5, %hi(battleExitFlags)
    addiu $s5, $s5, %lo(battleExitFlags)
.L80011CD4:
    lui $s0, %hi(D_8009A282)
    addiu $s0, $s0, %lo(D_8009A282)
    sh $zero, 0x0($s0)
    lui $at, %hi(D_8009A27F)
    sb $zero, %lo(D_8009A27F)($at)
    jal BattleSettingsClear
     nop
    jal SoundLoadAtStart
     nop
    jal PadStart
     nop
    lui $a2, 0x800A
    lui $a0, %hi(D_80048B8C)
    lw $a0, %lo(D_80048B8C)($a0)
    lui $a1, %hi(D_80048B90)
    lw $a1, %lo(D_80048B90)($a1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    jal func_800A0000
     addu $a0, $zero, $zero
    ori $v0, $zero, 0xC0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    addiu $a0, $sp, 0x20
    addu $a1, $zero, $zero
    addu $a2, $zero, $zero
    jal ClearImage
     addu $a3, $zero, $zero
    jal ResetMenuSettings
     nop
    jal KeptFieldForget
     nop
    jal ResetSavedVars
     nop
    jal LoadMenuRun
     nop
    bne $v0, $s1, .L80011DA0
     addiu $s3, $s0, -0x3D
    jal SavedGameInit
     nop
    jal ResetMenuSettings
     nop
    jal ResetSavedVars
     nop
    jal SetNewGamePosition
     nop
.L80011DA0:
    jal UpdatePartyLimits
     addiu $s4, $s0, -0x3C
.L80011DA8:
    lbu $s0, 0x0($s6)
    jal GetDiscNumber
     andi $s0, $s0, 0xFF
    beq $s0, $v0, .L80011DE8
     lui $a2, 0x800A
    lui $a0, %hi(D_80048B84)
    lw $a0, %lo(D_80048B84)($a0)
    lui $a1, %hi(D_80048B88)
    lw $a1, %lo(D_80048B88)($a1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    lbu $a0, 0x0($s6)
    jal func_800A0000
     nop
    beq $v0, $s1, .L800127CC
     nop
.L80011DE8:
    jal ScreenBuffersInit
     nop
    lui $at, %hi(randomBattlePending)
    sb $zero, %lo(randomBattlePending)($at)
    lui $at, %hi(encounterStepCount)
    sb $zero, %lo(encounterStepCount)($at)
    lui $at, %hi(encounter_danger)
    sh $zero, %lo(encounter_danger)($at)
    jal SavePlaceRead
     nop
    lui $at, %hi(last_game_mode)
    sh $zero, %lo(last_game_mode)($at)
.L80011E18:
    lui $v0, %hi(game_mode)
    lhu $v0, %lo(game_mode)($v0)
    nop
    addiu $v0, $v0, -0x1
    sll $v0, $v0, 16
    sra $v1, $v0, 16
    sltiu $v0, $v1, 0x10
    beq $v0, $zero, .L80012714
     sll $v0, $v1, 2
    lui $at, %hi(D_80010028)
    addiu $at, $at, %lo(D_80010028)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80011E58:
    jal FieldRun
     nop
    j .L80012714
     nop
.L80011E68:
    lbu $v0, 0x0($s2)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x0($s2)
    lbu $v0, 0x0($s2)
    nop
    bne $v0, $zero, .L80011E98
     nop
    lbu $v0, 0x1($s2)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x1($s2)
.L80011E98:
    lui $v0, %hi(party_has_changed)
    lbu $v0, %lo(party_has_changed)($v0)
    nop
    bne $v0, $s1, .L80011EC4
     nop
    jal ComputePartyStats
     nop
    jal UpdatePartyLimits
     nop
    lui $at, %hi(party_has_changed)
    sb $zero, %lo(party_has_changed)($at)
.L80011EC4:
    lui $v0, %hi(last_game_mode)
    lhu $v0, %lo(last_game_mode)($v0)
    nop
    sll $v0, $v0, 16
    sra $v0, $v0, 16
    bne $v0, $s1, .L80011FD8
     nop
    lui $v0, %hi(battles_are_off)
    lbu $v0, %lo(battles_are_off)($v0)
    nop
    bne $v0, $zero, .L80011F9C
     nop
    lui $v1, %hi(D_8009A288)
    lw $v1, %lo(D_8009A288)($v1)
    nop
    beq $v1, $zero, .L80011F20
     ori $v0, $zero, 0x14
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $at, %hi(sound_first_value)
    sw $v1, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
.L80011F20:
    lui $v1, %hi(D_80048B5C)
    lw $v1, %lo(D_80048B5C)($v1)
    lui $a0, %hi(D_80048B60)
    lw $a0, %lo(D_80048B60)($a0)
    lui $v0, 0x801C
    lui $at, %hi(next_program_memory)
    sw $v0, %lo(next_program_memory)($at)
    lui $at, %hi(next_program_sector)
    sw $v1, %lo(next_program_sector)($at)
    lui $at, %hi(next_program_size)
    sw $a0, %lo(next_program_size)($at)
    jal PrepareBattleStart
     nop
    lui $v0, %hi(battleExitFlags)
    lhu $v0, %lo(battleExitFlags)($v0)
    nop
    andi $v0, $v0, 0x8
    beq $v0, $zero, .L80011F9C
     nop
    lbu $v0, 0x2($s2)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x2($s2)
    lbu $v0, 0x2($s2)
    nop
    bne $v0, $zero, .L80011F9C
     nop
    lbu $v0, 0x3($s2)
    nop
    addiu $v0, $v0, 0x1
    sb $v0, 0x3($s2)
.L80011F9C:
    lhu $v0, 0x0($s5)
    nop
    andi $v0, $v0, 0x1
    beq $v0, $zero, .L800124CC
     ori $v0, $zero, 0x2
    lui $v0, %hi(D_8009A281)
    lbu $v0, %lo(D_8009A281)($v0)
    nop
    bne $v0, $zero, .L80011FD0
     ori $v0, $zero, 0x1A
    lui $at, %hi(D_8009A245)
    sb $v0, %lo(D_8009A245)($at)
    sh $zero, 0x0($s5)
.L80011FD0:
    j .L800124CC
     ori $v0, $zero, 0x2
.L80011FD8:
    lui $v0, %hi(world_battle_request)
    lw $v0, %lo(world_battle_request)($v0)
    nop
    bgez $v0, .L80011FFC
     ori $v0, $zero, 0x4
    lui $at, %hi(battle_request_flags)
    sb $v0, %lo(battle_request_flags)($at)
    j .L80012004
     nop
.L80011FFC:
    lui $at, %hi(battle_request_flags)
    sb $zero, %lo(battle_request_flags)($at)
.L80012004:
    lui $v0, %hi(world_battle_request)
    lw $v0, %lo(world_battle_request)($v0)
    nop
    and $v0, $v0, $s7
    beq $v0, $zero, .L80012034
     nop
    lui $v0, %hi(battle_request_flags)
    lbu $v0, %lo(battle_request_flags)($v0)
    nop
    ori $v0, $v0, 0x2
    lui $at, %hi(battle_request_flags)
    sb $v0, %lo(battle_request_flags)($at)
.L80012034:
    lui $v1, %hi(world_battle_request)
    lhu $v1, %lo(world_battle_request)($v1)
    lui $a0, %hi(D_80048B64)
    lw $a0, %lo(D_80048B64)($a0)
    lui $a1, %hi(D_80048B68)
    lw $a1, %lo(D_80048B68)($a1)
    lui $v0, 0x801C
    lui $at, %hi(next_program_memory)
    sw $v0, %lo(next_program_memory)($at)
    sh $v1, 0x0($s4)
    lui $at, %hi(next_program_sector)
    sw $a0, %lo(next_program_sector)($at)
    lui $at, %hi(next_program_size)
    sw $a1, %lo(next_program_size)($at)
    jal PrepareBattleStart
     nop
    lhu $v1, 0x0($s5)
    nop
    andi $v0, $v1, 0x8
    beq $v0, $zero, .L800120D0
     andi $v0, $v1, 0x1
    lui $v0, %hi(D_8009C8F2)
    addiu $v0, $v0, %lo(D_8009C8F2)
    lbu $v1, 0x0($v0)
    nop
    addiu $v1, $v1, 0x1
    sb $v1, 0x0($v0)
    lbu $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L8001215C
     ori $v0, $zero, 0x2
    lui $v0, %hi(D_8009C8F3)
    lbu $v0, %lo(D_8009C8F3)($v0)
    nop
    addiu $v0, $v0, 0x1
    lui $at, %hi(D_8009C8F3)
    sb $v0, %lo(D_8009C8F3)($at)
    j .L8001215C
     ori $v0, $zero, 0x2
.L800120D0:
    bne $v0, $zero, .L80012108
     ori $v0, $zero, 0x1A
    lui $v0, %hi(countdownTime)
    addiu $v0, $v0, %lo(countdownTime)
    lw $v0, 0x0($v0)
    nop
    bne $v0, $zero, .L80012114
     nop
    lui $v0, %hi(world_battle_request)
    lw $v0, %lo(world_battle_request)($v0)
    nop
    and $v0, $v0, $s7
    beq $v0, $zero, .L80012114
     ori $v0, $zero, 0x1A
.L80012108:
    sh $zero, 0x0($s5)
    j .L80012158
     sb $v0, -0x1($s4)
.L80012114:
    lui $v1, %hi(world_battle_request)
    lw $v1, %lo(world_battle_request)($v1)
    lui $v0, 0x4000
    and $v1, $v1, $v0
    beq $v1, $zero, .L8001215C
     ori $v0, $zero, 0x2
.L8001212C:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L8001212C
     nop
    lui $at, %hi(last_game_mode)
    sh $s1, %lo(last_game_mode)($at)
    lui $at, %hi(game_mode)
    sh $s1, %lo(game_mode)($at)
    j .L80012714
     nop
.L80012158:
    ori $v0, $zero, 0x2
.L8001215C:
    lui $at, %hi(last_game_mode)
    sh $v0, %lo(last_game_mode)($at)
    ori $v0, $zero, 0x3
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L80012714
     nop
.L80012178:
    jal SavePlaceWrite
     nop
    jal WorldMapRun
     nop
    lui $v1, %hi(world_map_state)
    lw $v1, %lo(world_map_state)($v1)
    nop
    beq $v1, $s1, .L800121C8
     slti $v0, $v1, 0x2
    beq $v0, $zero, .L800121B4
     nop
    beq $v1, $zero, .L800124CC
     ori $v0, $zero, 0x3
    j .L80012714
     nop
.L800121B4:
    ori $v0, $zero, 0x2
    beq $v1, $v0, .L800124A4
     ori $v0, $zero, 0xA
    j .L80012714
     nop
.L800121C8:
    ori $v0, $zero, 0x3
    lui $at, %hi(last_game_mode)
    sh $v0, %lo(last_game_mode)($at)
    ori $v0, $zero, 0x2
    lui $at, %hi(game_mode)
    sh $v0, %lo(game_mode)($at)
    j .L80012714
     nop
.L800121E8:
    jal SoundLoadAgain
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009A26A)
    sh $v0, %lo(D_8009A26A)($at)
    j .L800124CC
     ori $v0, $zero, 0x10
.L80012204:
    lui $v0, %hi(blank_picture)
    lhu $v0, %lo(blank_picture)($v0)
    nop
    bne $v0, $zero, .L80012204
     nop
.L80012218:
    jal DrawSync
     ori $a0, $zero, 0x1
    bne $v0, $zero, .L80012218
     nop
    jal SavePlaceWrite
     nop
    lui $v0, %hi(party_has_changed)
    lbu $v0, %lo(party_has_changed)($v0)
    nop
    bne $v0, $s1, .L8001225C
     nop
    jal ComputePartyStats
     nop
    jal UpdatePartyLimits
     nop
    lui $at, %hi(party_has_changed)
    sb $zero, %lo(party_has_changed)($at)
.L8001225C:
    lui $v0, %hi(D_8009A245)
    lbu $v0, %lo(D_8009A245)($v0)
    nop
    addiu $v1, $v0, -0x6
    sltiu $v0, $v1, 0xE
    beq $v0, $zero, .L80012360
     nop
    sll $v0, $v1, 2
    lui $at, %hi(D_80010068)
    addiu $at, $at, %lo(D_80010068)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L80012298:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal NameMenuRun
     nop
    j .L80012360
     nop
.L800122B0:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal PartyMenuRun
     nop
    jal ComputePartyStats
     nop
    jal UpdatePartyLimits
     nop
    j .L80012360
     nop
.L800122D8:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal ShopMenuRun
     nop
    j .L80012360
     nop
.L800122F0:
    lh $v0, 0x0($s4)
    nop
    bne $v0, $s1, .L80012318
     nop
    lui $a0, %hi(fieldTutorialScript)
    lw $a0, %lo(fieldTutorialScript)($a0)
    jal RunMainMenu
     nop
    j .L80012360
     nop
.L80012318:
    jal RunMainMenu
     addu $a0, $zero, $zero
    j .L80012360
     sb $zero, -0x1($s4)
.L80012328:
    jal SaveMenuRun
     nop
    j .L80012360
     nop
.L80012338:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal FlashbackPartyStoreRun
     nop
    j .L80012360
     nop
.L80012350:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal FlashbackPartyRestoreRun
     nop
.L80012360:
    jal func_800C90C4
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009A26A)
    sh $v0, %lo(D_8009A26A)($at)
    j .L800124CC
     ori $v0, $zero, 0x5
.L8001237C:
    jal SavePlaceWrite
     nop
    lui $v0, %hi(D_8009A245)
    lbu $v0, %lo(D_8009A245)($v0)
    nop
    addiu $v1, $v0, -0xF
    sltiu $v0, $v1, 0xA
    beq $v0, $zero, .L8001243C
     sll $v0, $v1, 2
    lui $at, %hi(D_800100A0)
    addiu $at, $at, %lo(D_800100A0)
    addu $at, $at, $v0
    lw $v0, 0x0($at)
    nop
    jr $v0
     nop
.L800123BC:
    jal MateriaStealRun
     nop
    j .L8001243C
     nop
.L800123CC:
    jal MateriaReturnRun
     nop
    j .L8001243C
     nop
.L800123DC:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal CharacterUnequipRun
     nop
    j .L8001243C
     nop
.L800123F4:
    jal HitPointsScaleRun
     nop
    j .L8001243C
     nop
.L80012404:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal MasteredMateriaCheckRun
     nop
    j .L8001243C
     nop
.L8001241C:
    lui $a0, %hi(D_8009A246)
    lh $a0, %lo(D_8009A246)($a0)
    jal MasteredMateriaTradeRun
     nop
    j .L8001243C
     nop
.L80012434:
    jal StoreCharacterLevels
     nop
.L8001243C:
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0x19
    beq $v1, $v0, .L80012454
     nop
    jal func_800C90C4
     nop
.L80012454:
    ori $v0, $zero, 0x2
    sh $v0, 0x25($s3)
    j .L800124CC
     ori $v0, $zero, 0xD
.L80012464:
    lbu $s0, 0x0($s6)
    jal GetDiscNumber
     andi $s0, $s0, 0xFF
    beq $s0, $v0, .L800124B4
     lui $a2, 0x800A
    lui $a0, %hi(D_80048B84)
    lw $a0, %lo(D_80048B84)($a0)
    lui $a1, %hi(D_80048B88)
    lw $a1, %lo(D_80048B88)($a1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    lbu $a0, 0x0($s6)
    jal func_800A0000
     nop
    bne $v0, $s1, .L800124B4
     ori $v0, $zero, 0xA
.L800124A4:
    lui $at, %hi(D_8009A245)
    sb $v0, %lo(D_8009A245)($at)
    j .L80012714
     nop
.L800124B4:
    jal ScreenBuffersInit
     nop
    ori $v0, $zero, 0x2
    lui $at, %hi(D_8009A26A)
    sh $v0, %lo(D_8009A26A)($at)
    ori $v0, $zero, 0xC
.L800124CC:
    lui $at, %hi(last_game_mode)
    sh $v0, %lo(last_game_mode)($at)
    lui $at, %hi(game_mode)
    sh $s1, %lo(game_mode)($at)
    j .L80012714
     nop
.L800124E4:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048BAC)
    lw $a0, %lo(D_80048BAC)($a0)
    lui $a1, %hi(D_80048BB0)
    lw $a1, %lo(D_80048BB0)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80012500:
    jal DiscStep
     nop
    bne $v0, $zero, .L80012500
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800A00D0
     nop
    j .L800126FC
     ori $v0, $zero, 0x6
.L80012528:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048B94)
    lw $a0, %lo(D_80048B94)($a0)
    lui $a1, %hi(D_80048B98)
    lw $a1, %lo(D_80048B98)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80012544:
    jal DiscStep
     nop
    bne $v0, $zero, .L80012544
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800A02D0
     nop
    j .L800126FC
     ori $v0, $zero, 0x7
.L8001256C:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048B74)
    lw $a0, %lo(D_80048B74)($a0)
    lui $a1, %hi(D_80048B78)
    lw $a1, %lo(D_80048B78)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80012588:
    jal DiscStep
     nop
    bne $v0, $zero, .L80012588
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800A0390
     nop
    j .L800126FC
     ori $v0, $zero, 0x8
.L800125B0:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048B7C)
    lw $a0, %lo(D_80048B7C)($a0)
    lui $a1, %hi(D_80048B80)
    lw $a1, %lo(D_80048B80)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800125CC:
    jal DiscStep
     nop
    bne $v0, $zero, .L800125CC
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800A0448
     nop
    j .L800126FC
     ori $v0, $zero, 0xE
.L800125F4:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048B6C)
    lw $a0, %lo(D_80048B6C)($a0)
    lui $a1, %hi(D_80048B70)
    lw $a1, %lo(D_80048B70)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80012610:
    jal DiscStep
     nop
    bne $v0, $zero, .L80012610
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800B6B58
     nop
    j .L800126FC
     ori $v0, $zero, 0x9
.L80012638:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048B9C)
    lw $a0, %lo(D_80048B9C)($a0)
    lui $a1, %hi(D_80048BA0)
    lw $a1, %lo(D_80048BA0)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L80012654:
    jal DiscStep
     nop
    bne $v0, $zero, .L80012654
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    jal func_800A0450
     nop
    addu $a0, $v0, $zero
    srl $v0, $a0, 8
    lui $v1, %hi(D_8009CA3A)
    addiu $v1, $v1, %lo(D_8009CA3A)
    sb $a0, 0x0($v1)
    lui $at, %hi(D_8009CA3B)
    sb $v0, %lo(D_8009CA3B)($at)
    j .L800126FC
     ori $v0, $zero, 0xB
.L80012698:
    lui $a2, 0x8018
    lui $a0, %hi(D_80048BA4)
    lw $a0, %lo(D_80048BA4)($a0)
    lui $a1, %hi(D_80048BA8)
    lw $a1, %lo(D_80048BA8)($a1)
    jal DiscRead
     addu $a3, $zero, $zero
.L800126B4:
    jal DiscStep
     nop
    bne $v0, $zero, .L800126B4
     lui $a0, 0x8018
    jal UnpackBinWithClearedEnd
     lui $a1, 0x800A
    lui $v0, %hi(D_8009CC35)
    addiu $v0, $v0, %lo(D_8009CC35)
    lbu $a0, 0x0($v0)
    jal func_800A00BC
     nop
    addu $a0, $v0, $zero
    srl $v0, $a0, 8
    lui $at, %hi(D_8009CC36)
    sb $a0, %lo(D_8009CC36)($at)
    lui $at, %hi(D_8009CC37)
    sb $v0, %lo(D_8009CC37)($at)
    ori $v0, $zero, 0xA
.L800126FC:
    lui $at, %hi(last_game_mode)
    sh $v0, %lo(last_game_mode)($at)
    lui $at, %hi(game_mode)
    sh $s1, %lo(game_mode)($at)
    lui $at, %hi(D_8009A245)
    sb $s1, %lo(D_8009A245)($at)
.L80012714:
    lbu $v1, 0x0($s3)
    ori $v0, $zero, 0x5
    beq $v1, $v0, .L800127A4
     lui $a2, 0x800A
    ori $a0, $zero, 0x1A
    beq $v1, $a0, .L80012750
     ori $v0, $zero, 0xA
    bne $v1, $v0, .L80011E18
     nop
    beq $v1, $a0, .L80012750
     nop
    bne $v1, $v0, .L80011DA8
     nop
    j .L800127D4
     sb $zero, 0x0($s3)
.L80012750:
    jal RunSoundCommand
     sb $zero, 0x0($s3)
    lui $a2, 0x800A
    lui $a0, %hi(D_80048B84)
    lw $a0, %lo(D_80048B84)($a0)
    lui $a1, %hi(D_80048B88)
    lw $a1, %lo(D_80048B88)($a1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    jal func_800A0C58
     nop
    ori $v0, $zero, 0xC0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x7F
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    j .L800127D4
     nop
.L800127A4:
    lui $a0, %hi(D_80048B8C)
    lw $a0, %lo(D_80048B8C)($a0)
    lui $a1, %hi(D_80048B90)
    lw $a1, %lo(D_80048B90)($a1)
    jal DiscReadWait
     addu $a3, $zero, $zero
    jal func_800A0000
     ori $a0, $zero, 0x1
    j .L800127D4
     nop
.L800127CC:
    lui $at, %hi(D_8009A245)
    sb $zero, %lo(D_8009A245)($at)
.L800127D4:
    jal DiscReset
     nop
    jal SoundDriverStop
     nop
    j .L80011CD4
     nop
    lw $ra, 0x48($sp)
    lw $s7, 0x44($sp)
    lw $s6, 0x40($sp)
    lw $s5, 0x3C($sp)
    lw $s4, 0x38($sp)
    lw $s3, 0x34($sp)
    lw $s2, 0x30($sp)
    lw $s1, 0x2C($sp)
    lw $s0, 0x28($sp)
    addiu $sp, $sp, 0x50
    jr $ra
     nop

# @table main 80010028 D_80010028
.section .rodata.D_80010028, "a", @progbits
.globl D_80010028
D_80010028:
    .word .L80011E58
    .word .L80011E68
    .word .L80012178
    .word .L80011E68
    .word .L80012204
    .word .L800124E4
    .word .L80012528
    .word .L8001256C
    .word .L800125F4
    .word .L80012698
    .word .L80012638
    .word .L80012464
    .word .L8001237C
    .word .L800125B0
    .word .L80012714
    .word .L800121E8

# @table main 80010068 D_80010068
.section .rodata.D_80010068, "a", @progbits
.globl D_80010068
D_80010068:
    .word .L80012298
    .word .L800122B0
    .word .L800122D8
    .word .L800122F0
    .word .L80012360
    .word .L80012360
    .word .L80012360
    .word .L80012360
    .word .L80012328
    .word .L80012360
    .word .L80012360
    .word .L80012360
    .word .L80012338
    .word .L80012350

# @table main 800100A0 D_800100A0
.section .rodata.D_800100A0, "a", @progbits
.globl D_800100A0
D_800100A0:
    .word .L800123BC
    .word .L800123CC
    .word .L800123DC
    .word .L8001243C
    .word .L8001243C
    .word .L8001243C
    .word .L800123F4
    .word .L80012404
    .word .L8001241C
    .word .L80012434
