# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @routine battle 800BB804 StartVictoryMusic
# WHAT IT DOES: Starts the music of a won battle.
# HOW: Reads it from the disc; PlayBattleEndMusic plays it when it is there. A battle that ends without it only forgets
#      the request.
# Entry: nothing. Exit: nothing.
.section .text.StartVictoryMusic, "ax", @progbits
.globl StartVictoryMusic
StartVictoryMusic:
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    addiu $sp, $sp, -0x18
    andi $v0, $v0, 0x20
    bne $v0, $zero, .L800BB844
     sw $ra, 0x10($sp)
    ori $a0, $zero, 0x77E7
    ori $a1, $zero, 0x1000
    lui $a3, %hi(PlayBattleEndMusic)
    addiu $a3, $a3, %lo(PlayBattleEndMusic)
    jal DiscRead
     lui $a2, 0x801D
    jal CheckEffectThread
     nop
    j .L800BB854
     nop
.L800BB844:
    lui $at, %hi(battleEndMusicPending)
    sh $zero, %lo(battleEndMusicPending)($at)
    lui $at, %hi(victoryPosePending)
    sh $zero, %lo(victoryPosePending)($at)
.L800BB854:
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB864 StartEndMusic
# WHAT IT DOES: Starts the other music of a battle's end.
# HOW: Reads it from the disc; PlayBattleEndMusic plays it when it is there.
# Entry: nothing. Exit: nothing.
.section .text.StartEndMusic, "ax", @progbits
.globl StartEndMusic
StartEndMusic:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    ori $a0, $zero, 0x77E6
    ori $a1, $zero, 0x800
    lui $a3, %hi(PlayBattleEndMusic)
    addiu $a3, $a3, %lo(PlayBattleEndMusic)
    jal DiscRead
     lui $a2, 0x801D
    jal CheckEffectThread
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB89C PlayBattleEndMusic
# WHAT IT DOES: Plays the music that was read for the end of the battle.
# HOW: Two commands can start it. The second is used when flag 0x10 of the battle is not set and kept_music_voices is 0.
# Entry: nothing. Exit: nothing; the requests for music are done.
.section .text.PlayBattleEndMusic, "ax", @progbits
.globl PlayBattleEndMusic
PlayBattleEndMusic:
    lui $v0, %hi(D_8016376A)
    lhu $v0, %lo(D_8016376A)($v0)
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    lui $at, %hi(battleEndMusicPending)
    sh $zero, %lo(battleEndMusicPending)($at)
    lui $at, %hi(victoryPosePending)
    sh $zero, %lo(victoryPosePending)($at)
    andi $v0, $v0, 0x10
    bne $v0, $zero, .L800BB8E0
     ori $v0, $zero, 0x10
    lui $v0, %hi(kept_music_voices)
    lw $v0, %lo(kept_music_voices)($v0)
    nop
    bne $v0, $zero, .L800BB8E0
     ori $v0, $zero, 0x10
    ori $v0, $zero, 0x14
.L800BB8E0:
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    lui $v0, 0x801D
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB90C ResetBattleSoundVolume
# WHAT IT DOES: Sets the volume of the battle's sounds back to full.
# HOW: Command 0xA0 with 127.
# Entry: nothing. Exit: nothing.
.section .text.ResetBattleSoundVolume, "ax", @progbits
.globl ResetBattleSoundVolume
ResetBattleSoundVolume:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xA0
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x7F
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB944 StopBattleSounds
# WHAT IT DOES: Stops the sounds of the battle.
# HOW: Sets the volume back, then command 0xF1.
# Entry: nothing. Exit: nothing.
.section .text.StopBattleSounds, "ax", @progbits
.globl StopBattleSounds
StopBattleSounds:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    jal ResetBattleSoundVolume
     nop
    ori $v0, $zero, 0xF1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB978 FadeOutBattleMusic
# WHAT IT DOES: Lets the battle's music fade away.
# HOW: Command 0xC1 with 300 and 0.
# Entry: nothing. Exit: nothing.
.section .text.FadeOutBattleMusic, "ax", @progbits
.globl FadeOutBattleMusic
FadeOutBattleMusic:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0xC1
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x12C
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $zero, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB9B8 SoundPlayBothSides
# WHAT IT DOES: Plays a sound of the battle menu.
# HOW: Hands the driver a record of its own, with the sound for both of its values.
# Entry: the sound. Exit: nothing.
.section .text.SoundPlayBothSides, "ax", @progbits
.globl SoundPlayBothSides
SoundPlayBothSides:
    addiu $sp, $sp, -0x18
    lui $v0, %hi(menu_sound_call)
    addiu $v0, $v0, %lo(menu_sound_call)
    ori $v1, $zero, 0x30
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    sh $v1, 0x0($v0)
    lui $at, %hi(D_800F4AD4)
    sw $a0, %lo(D_800F4AD4)($at)
    lui $at, %hi(D_800F4AD8)
    sw $a0, %lo(D_800F4AD8)($at)
    jal RunSoundCommandAtOnce
     addu $a0, $v0, $zero
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BB9FC PlayBattleSoundVoice4
# WHAT IT DOES: Plays a sound in the middle on voice 4.
# HOW: Command 0x2B with 64 for the side.
# Entry: the sound. Exit: nothing.
.section .text.PlayBattleSoundVoice4, "ax", @progbits
.globl PlayBattleSoundVoice4
PlayBattleSoundVoice4:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x2B
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BBA40 PlayBattleSoundCentred
# WHAT IT DOES: Plays a sound in the middle.
# HOW: Command 0x20 with 64 for the side.
# Entry: the sound. Exit: nothing.
.section .text.PlayBattleSoundCentred, "ax", @progbits
.globl PlayBattleSoundCentred
PlayBattleSoundCentred:
    addiu $sp, $sp, -0x18
    ori $v0, $zero, 0x20
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    ori $v0, $zero, 0x40
    andi $a0, $a0, 0xFFFF
    sw $ra, 0x10($sp)
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    lui $at, %hi(sound_second_value)
    sw $a0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop

# @routine battle 800BBA84 PlayBattleSoundAtActor
# WHAT IT DOES: Plays a sound from the side on which a unit stands.
# HOW: The unit's place across the screen, 0 to 319, becomes 0 to 126.
# Entry: the sound, the unit, or -1 for the side given last. Exit: nothing.
.section .text.PlayBattleSoundAtActor, "ax", @progbits
.globl PlayBattleSoundAtActor
PlayBattleSoundAtActor:
    addiu $sp, $sp, -0x18
    sw $ra, 0x10($sp)
    sll $a1, $a1, 16
    sra $a1, $a1, 16
    addiu $v0, $zero, -0x1
    bne $a1, $v0, .L800BBAA8
     addu $a3, $a0, $zero
    j .L800BBAE8
     andi $v0, $a2, 0xFF
.L800BBAA8:
    lui $a0, 0x6666
    sll $v0, $a1, 3
    lui $at, %hi(actorScreenPlaces)
    addiu $at, $at, %lo(actorScreenPlaces)
    addu $at, $at, $v0
    lhu $v1, 0x0($at)
    ori $a0, $a0, 0x6667
    sll $v1, $v1, 16
    sra $v0, $v1, 16
    mult $v0, $a0
    sra $v1, $v1, 31
    mfhi $v0
    sra $v0, $v0, 1
    subu $v0, $v0, $v1
    sll $v0, $v0, 1
    andi $v0, $v0, 0x7E
.L800BBAE8:
    lui $at, %hi(sound_first_value)
    sw $v0, %lo(sound_first_value)($at)
    ori $v0, $zero, 0x20
    lui $at, %hi(sound_command)
    sh $v0, %lo(sound_command)($at)
    andi $v0, $a3, 0xFFFF
    lui $at, %hi(sound_second_value)
    sw $v0, %lo(sound_second_value)($at)
    jal RunSoundCommand
     nop
    lw $ra, 0x10($sp)
    addiu $sp, $sp, 0x18
    jr $ra
     nop
