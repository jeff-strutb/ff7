# Written by psx/tools/asmgen.py from the original program: do not edit.
.set noreorder
.set noat
.set nomacro

# @data field 800A0000 D_800A0000
.section .data.D_800A0000, "aw", @progbits
.globl D_800A0000
D_800A0000:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x0, 0x8

# @data field 800A0024 D_800A0024
.section .data.D_800A0024, "aw", @progbits
.globl D_800A0024
D_800A0024:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x24, 0x8
.globl D_800A002C
D_800A002C:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x2C, 0x8
.globl D_800A0034
D_800A0034:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34, 0x8
.globl D_800A003C
D_800A003C:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x3C, 0x8
.globl D_800A0044
D_800A0044:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x44, 0x8
.globl D_800A004C
D_800A004C:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x4C, 0x8

# @data field 800A00BC D_800A00BC
.section .data.D_800A00BC, "aw", @progbits
.globl D_800A00BC
D_800A00BC:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0xBC, 0x8

# @data field 800A00DC D_800A00DC
.section .data.D_800A00DC, "aw", @progbits
.globl D_800A00DC
D_800A00DC:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0xDC, 0x4

# @data field 800A0204 D_800A0204
.section .data.D_800A0204, "aw", @progbits
.globl D_800A0204
D_800A0204:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x204, 0x4

# @data field 800A02B4 D_800A02B4
.section .data.D_800A02B4, "aw", @progbits
.globl D_800A02B4
D_800A02B4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x2B4, 0x4

# @data field 800A02F4 D_800A02F4
.section .data.D_800A02F4, "aw", @progbits
.globl D_800A02F4
D_800A02F4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x2F4, 0x4

# @data field 800A0334 D_800A0334
.section .data.D_800A0334, "aw", @progbits
.globl D_800A0334
D_800A0334:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x334, 0x4

# @data field 800A0374 D_800A0374
.section .data.D_800A0374, "aw", @progbits
.globl D_800A0374
D_800A0374:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x374, 0x4

# @data field 800A03A4 D_800A03A4
.section .data.D_800A03A4, "aw", @progbits
.globl D_800A03A4
D_800A03A4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x3A4, 0x4

# @data field 800A03D4 D_800A03D4
.section .data.D_800A03D4, "aw", @progbits
.globl D_800A03D4
D_800A03D4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x3D4, 0x4

# @data field 800A0404 D_800A0404
.section .data.D_800A0404, "aw", @progbits
.globl D_800A0404
D_800A0404:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x404, 0x4

# @data field 800A0434 D_800A0434
.section .data.D_800A0434, "aw", @progbits
.globl D_800A0434
D_800A0434:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x434, 0x4

# @data field 800A0464 D_800A0464
.section .data.D_800A0464, "aw", @progbits
.globl D_800A0464
D_800A0464:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x464, 0x4

# @data field 800A04C8 D_800A04C8
.section .data.D_800A04C8, "aw", @progbits
.globl D_800A04C8
D_800A04C8:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x4C8, 0x4

# @data field 800A0508 D_800A0508
.section .data.D_800A0508, "aw", @progbits
.globl D_800A0508
D_800A0508:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x508, 0x4

# @data field 800A0548 D_800A0548
.section .data.D_800A0548, "aw", @progbits
.globl D_800A0548
D_800A0548:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x548, 0x14

# @data field 800A05C0 D_800A05C0
.section .data.D_800A05C0, "aw", @progbits
.globl D_800A05C0
D_800A05C0:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x5C0, 0x4

# @data field 800D0258 field_file_places
.section .data.field_file_places, "aw", @progbits
.globl field_file_places
field_file_places:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x30258, 0x8
.globl field_picture_places
field_picture_places:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x30260, 0x4
.globl D_800D0264
D_800D0264:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x30264, 0x4
.globl field_files
field_files:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x30268, 0x49B8
.globl other_picture_sector
other_picture_sector:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34C20, 0x4
.globl other_picture_size
other_picture_size:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34C24, 0x4
.globl arctangent_table
arctangent_table:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34C28, 0x104
.globl character_files
character_files:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34D2C, 0x48
.globl model_pictures_file
model_pictures_file:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34D74, 0x8
    .word ModelFaceSet
    .word ModelSeeThroughSet
    .word ModelTint
    .word ModelLight
    .word ModelLimitTint
    .word ModelLampLight
    .word ModelTintFade
    .word ModelLightKeep
    .word ModelLimitTintFade
    .word ModelWaterStep
    .word ModelShowParts
    .word ModelMixByDepth
    .word ModelCutAtPlane
    .word ModelCirclingLight
.globl model_buffer
model_buffer:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34DB4, 0x4
.globl model_ot
model_ot:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34DB8, 0x4
.globl model_effect_routines
model_effect_routines:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34DBC, 0x4
.globl sine_table
sine_table:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34DC0, 0x2
.globl D_800D4DC2
D_800D4DC2:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x34DC2, 0x3FE
.globl model_normals
model_normals:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x351C0, 0x780
.globl model_pictures
model_pictures:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35940, 0x4
.globl model_eye_pictures
model_eye_pictures:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35944, 0xF0
.globl model_mouth_pictures
model_mouth_pictures:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35A34, 0x68
.globl model_effect_state
model_effect_state:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35A9C, 0x20
.globl D_800D5ABC
D_800D5ABC:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ABC, 0x1
.globl D_800D5ABD
D_800D5ABD:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ABD, 0x1
.globl D_800D5ABE
D_800D5ABE:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ABE, 0x1
.globl D_800D5ABF
D_800D5ABF:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ABF, 0x1
.globl D_800D5AC0
D_800D5AC0:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC0, 0x1
.globl D_800D5AC1
D_800D5AC1:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC1, 0x1
.globl D_800D5AC2
D_800D5AC2:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC2, 0x1
.globl D_800D5AC3
D_800D5AC3:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC3, 0x1
.globl D_800D5AC4
D_800D5AC4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC4, 0x1
.globl D_800D5AC5
D_800D5AC5:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC5, 0x1
.globl D_800D5AC6
D_800D5AC6:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC6, 0x1
.globl D_800D5AC7
D_800D5AC7:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC7, 0x1
.globl D_800D5AC8
D_800D5AC8:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC8, 0x1
.globl D_800D5AC9
D_800D5AC9:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AC9, 0x1
.globl D_800D5ACA
D_800D5ACA:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACA, 0x1
.globl D_800D5ACB
D_800D5ACB:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACB, 0x1
.globl D_800D5ACC
D_800D5ACC:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACC, 0x1
.globl D_800D5ACD
D_800D5ACD:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACD, 0x1
.globl D_800D5ACE
D_800D5ACE:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACE, 0x1
.globl D_800D5ACF
D_800D5ACF:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ACF, 0x1
.globl D_800D5AD0
D_800D5AD0:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD0, 0x1
.globl D_800D5AD1
D_800D5AD1:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD1, 0x1
.globl D_800D5AD2
D_800D5AD2:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD2, 0x1
.globl D_800D5AD3
D_800D5AD3:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD3, 0x1
.globl D_800D5AD4
D_800D5AD4:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD4, 0x1
.globl D_800D5AD5
D_800D5AD5:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD5, 0x1
.globl D_800D5AD6
D_800D5AD6:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD6, 0x1
.globl D_800D5AD7
D_800D5AD7:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD7, 0x1
.globl D_800D5AD8
D_800D5AD8:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD8, 0x1
.globl D_800D5AD9
D_800D5AD9:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35AD9, 0x3
.globl D_800D5ADC
D_800D5ADC:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35ADC, 0x3C0
.globl cut_points
cut_points:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35E9C, 0x4
.globl water_rings
water_rings:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35EA0, 0x4
.globl model_file_place
model_file_place:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x35EA4, 0x4
.globl opcode_handlers
opcode_handlers:
    .word EndScriptOpcode
    .word RequestScriptOpcode
    .word RequestScriptWaitStartOpcode
    .word RequestScriptWaitEndOpcode
    .word RequestPartyScriptOpcode
    .word RequestPartyScriptWaitStartOpcode
    .word RequestPartyScriptWaitEndOpcode
    .word ReturnToScriptOpcode
    .word GatherPartyOpcode
    .word SpreadPartyOpcode
    .word SetPartyFromVariablesOpcode
    .word GetPartyOpcode
    .word OpcodeBad
    .word OpcodeBad
    .word AskForDiscOpcode
    .word SpecialOpcode
    .word JumpAheadOpcode
    .word JumpAheadLongOpcode
    .word JumpBackOpcode
    .word JumpBackLongOpcode
    .word IfScriptByteOpcode
    .word IfScriptByteLongOpcode
    .word IfScriptWordOpcode
    .word IfScriptWordLongOpcode
    .word IfUnsignedScriptWordOpcode
    .word IfUnsignedScriptWordLongOpcode
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word OpcodeBad
    .word StartMinigameOpcode
    .word RunTutorialOpcode
    .word SetBattleModeWideOpcode
    .word GetBattleResultOpcode
    .word WaitFramesOpcode
    .word FadeToColourOpcode
    .word SwitchBlinkingOpcode
    .word SetBackgroundMovieOpcode
    .word StartModelEffectOpcode
    .word WaitForModelEffectOpcode
    .word WalkToPartyMemberOpcode
    .word SetLineSlideOpcode
    .word SetLayerDepthOpcode
    .word SetLayerSpeedOpcode
    .word CloseWindowOpcode
    .word ResizeWindowOpcode
    .word IfKeyHeldOpcode
    .word IfKeyPressedOpcode
    .word IfKeyReleasedOpcode
    .word LockPlayerOpcode
    .word FacePartyMemberOpcode
    .word TurnToPartyMemberOpcode
    .word AddWindowExtraOpcode
    .word SetWindowNumberOpcode
    .word SetCountdownOpcode
    .word AddGilOpcode
    .word TakeGilOpcode
    .word GetGilOpcode
    .word HealPartyOpcode
    .word HealPartyOpcode
    .word HealEverybodyOpcode
    .word HealPartyOpcode
    .word ShowMessageOpcode
    .word SetMessageVariableOpcode
    .word SetMessageVariableWideOpcode
    .word SetMapNameOpcode
    .word OpcodeBad
    .word AddMpOpcode
    .word OpcodeBad
    .word TakeMpOpcode
    .word AskQuestionOpcode
    .word OpenMenuOpcode
    .word SwitchMenuOpcode
    .word SetEncounterTableOpcode
    .word OpcodeBad
    .word AddHpOpcode
    .word OpcodeBad
    .word TakeHpOpcode
    .word SetWindowOpcode
    .word MoveWindowOpcode
    .word SetWindowModeOpcode
    .word ResetWindowOpcode
    .word RequestWindowCloseOpcode
    .word SetWindowRowsOpcode
    .word GetWindowColourOpcode
    .word SetWindowColourOpcode
    .word AddItemOpcode
    .word TakeItemOpcode
    .word CountItemOpcode
    .word AddMateriaOpcode
    .word TakeMateriaOpcode
    .word CountMateriaOpcode
    .word ShakeScreenOpcode
    .word NoOperationOpcode
    .word ChangeFieldOpcode
    .word SetScriptFlagOpcode
    .word ScrollToPlayerOpcode
    .word ScrollToEntityOpcode
    .word ScrollToPointOpcode
    .word EndScrollOpcode
    .word ScrollToPointSmoothOpcode
    .word WaitForScrollOpcode
    .word ScrollToPointEvenOpcode
    .word HideMapOpcode
    .word SetFocusHeightOpcode
    .word FadeScreenOpcode
    .word WaitForFadeOpcode
    .word LockTriangleOpcode
    .word GetPreviousFieldOpcode
    .word ScrollToPartyMemberOpcode
    .word StartBattleOpcode
    .word SwitchEncountersOpcode
    .word SetBattleModeOpcode
    .word GetPartyDirectionOpcode
    .word GetPartyCharacterOpcode
    .word GetPartyPositionOpcode
    .word AddByteCappedOpcode
    .word AddWordCappedOpcode
    .word SubtractByteCappedOpcode
    .word SubtractWordCappedOpcode
    .word IncreaseByteCappedOpcode
    .word IncreaseWordCappedOpcode
    .word DecreaseByteCappedOpcode
    .word DecreaseWordCappedOpcode
    .word SwitchTalkOpcode
    .word SeedRandomOpcode
    .word SetByteOpcode
    .word SetWordOpcode
    .word SetBitOpcode
    .word ClearBitOpcode
    .word ToggleBitOpcode
    .word AddByteOpcode
    .word AddWordOpcode
    .word SubtractByteOpcode
    .word SubtractWordOpcode
    .word MultiplyByteOpcode
    .word MultiplyWordOpcode
    .word DivideByteOpcode
    .word DivideWordOpcode
    .word RemainderByteOpcode
    .word RemainderWordOpcode
    .word AndByteOpcode
    .word AndWordOpcode
    .word OrByteOpcode
    .word OrWordOpcode
    .word ExclusiveOrByteOpcode
    .word ExclusiveOrWordOpcode
    .word IncreaseByteOpcode
    .word IncreaseWordOpcode
    .word DecreaseByteOpcode
    .word DecreaseWordOpcode
    .word RandomNumberOpcode
    .word GetLowByteOpcode
    .word GetHighByteOpcode
    .word JoinBytesOpcode
    .word SetArrayByteOpcode
    .word GetArrayByteOpcode
    .word FindArrayByteOpcode
    .word SetEntityCharacterOpcode
    .word TakeModelOpcode
    .word SetIdleAnimationOpcode
    .word PlayAnimationOpcode
    .word ShowModelOpcode
    .word PlaceModelOpcode
    .word PlaceModelKeepHeightOpcode
    .word PlaceModelKeepTriangleOpcode
    .word WalkToOpcode
    .word WalkToKeepFacingOpcode
    .word WalkToEntityOpcode
    .word TurnToEntityOpcode
    .word WaitForAnimationOpcode
    .word WalkToKeepAnimationOpcode
    .word PlayAnimationOpcode
    .word PlayAnimationHoldOpcode
    .word PlayAnimationPartOpcode
    .word PlayAnimationPartHoldOpcode
    .word SetWalkSpeedOpcode
    .word SetDirectionOpcode
    .word TurnToDirectionOpcode
    .word TurnToAngleOpcode
    .word FaceEntityOpcode
    .word GetEntityDirectionOpcode
    .word GetEntityPlaceOpcode
    .word GetEntityTriangleOpcode
    .word PlayAnimationHoldOpcode
    .word PlayAnimationPartOpcode
    .word PlayAnimationPartHoldOpcode
    .word SetAnimationSpeedOpcode
    .word OpcodeBad
    .word SetPlayerEntityOpcode
    .word JumpToOpcode
    .word GetEntityPositionOpcode
    .word ClimbLadderOpcode
    .word ShiftModelOpcode
    .word WaitForShiftOpcode
    .word SetTalkRadiusOpcode
    .word SetSolidRadiusOpcode
    .word SwitchSolidOpcode
    .word AddPartyMemberOpcode
    .word RemovePartyMemberOpcode
    .word SetPartyOpcode
    .word IfInPartyOpcode
    .word IfAvailableOpcode
    .word SetAvailableOpcode
    .word LockCharacterOpcode
    .word UnlockCharacterOpcode
    .word AddLineOpcode
    .word SwitchLineOpcode
    .word SwitchGatewaysOpcode
    .word MoveLineOpcode
    .word SineOpcode
    .word CosineOpcode
    .word SetTalkRadiusWideOpcode
    .word SetSolidRadiusWideOpcode
    .word PreloadFieldOpcode
    .word WaitForPreloadOpcode
    .word SoundCommandWideOpcode
    .word KeepFacingOpcode
    .word SetPlayerAnimationOpcode
    .word StopAnimationOpcode
    .word WaitForTurnOpcode
    .word MultiplyPalettePartColourOpcode
    .word ShowTileStateOpcode
    .word HideTileStateOpcode
    .word NextTileStateOpcode
    .word PreviousTileStateOpcode
    .word HideTileGroupOpcode
    .word StorePaletteOpcode
    .word LoadPaletteOpcode
    .word CopyPaletteOpcode
    .word RotatePaletteOpcode
    .word AddPaletteColourOpcode
    .word MultiplyPaletteColourOpcode
    .word StorePalettePartOpcode
    .word LoadPalettePartOpcode
    .word CopyPalettePartOpcode
    .word RotatePalettePartOpcode
    .word AddPalettePartColourOpcode
    .word PlayMusicOpcode
    .word PlaySoundOpcode
    .word SoundCommandOpcode
    .word PlayMusicSecondOpcode
    .word PlayMusicThirdOpcode
    .word LockMusicOpcode
    .word SetBattleMusicOpcode
    .word GetSoundStateOpcode
    .word PrepareMovieOpcode
    .word PlayMovieOpcode
    .word GetMovieFrameOpcode
    .word SwitchMovieCameraOpcode
    .word SetFieldMusicOpcode
    .word MusicCommandOpcode
    .word IsMusicPlayingOpcode
    .word GameOverOpcode
.globl random_numbers
random_numbers:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x362A8, 0x100
.globl number_letters
number_letters:
    .incbin "orig/psx-jp/img/FIELD.BIN", 0x363A8, 0x10
